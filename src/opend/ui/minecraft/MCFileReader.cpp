#include "MCFileReader.h"
#include <libs/thread_pool.hpp>
#include <thread>
#include <iostream>

#ifdef __COMPILE_ELF__
extern bool gOpenDSdAvailable;
#endif

namespace {
bool IsFileReaderStorageAvailable() {
#ifdef __COMPILE_ELF__
    return gOpenDSdAvailable;
#else
    return true;
#endif
}
}

MCFileReader* MCFileReader::getInstance() {
    static MCFileReader instance;
    return &instance;
}

MCFileReader::FileData MCFileReader::loadFileSync(const std::string& filepath, unsigned int alignment) {
    try {
        return loadFileInternal(filepath, alignment);
    } catch (...) {
        return {};
    }
}

void MCFileReader::loadFileAsync(const std::string& filepath, 
                                LoadCallback callback,
                                ErrorCallback errorCallback,
                                unsigned int alignment) {
    if (!callback) {
        if (errorCallback) {
            errorCallback(filepath, "Invalid callback function provided");
        }
        return;
    }
    
    static stb::thread_pool loadPool(2);
    loadPool.detach_task([filepath, callback, errorCallback, alignment]() {
        MCFileReader* reader = MCFileReader::getInstance();
        FileData result;
        try {
            result = reader->loadFileInternal(filepath, alignment);
        } catch (...) {
            result = FileData{};
        }
        
        if (result.isValid()) {
            callback(filepath, std::move(result));
        } else {
            if (errorCallback) {
                errorCallback(filepath, "Failed to load file: " + filepath);
            }
        }
    });
}

bool MCFileReader::fileExists(const std::string& filepath) {
    if (!IsFileReaderStorageAvailable()) {
        return false;
    }
    try {
        std::ifstream file(filepath);
        return file.good();
    } catch (...) {
        return false;
    }
}

std::streamsize MCFileReader::getFileSize(const std::string& filepath) {
    if (!IsFileReaderStorageAvailable()) {
        return -1;
    }
    try {
        std::ifstream file(filepath, std::ios::binary | std::ios::ate);
        if (!file) {
            return -1;
        }
        return file.tellg();
    } catch (...) {
        return -1;
    }
}

void* MCFileReader::allocateMEM2(unsigned int size, unsigned int alignment) {
    mc::Renderer* renderer = mc::Renderer::instance;
    if (!renderer) {
        return nullptr;
    }
    
    return reinterpret_cast<void*>(renderer->MemoryAllocMEM2(size, alignment));
}

void MCFileReader::freeMEM2(void* buffer) {
    if (!buffer) {
        return;
    }
    
    mc::Renderer* renderer = mc::Renderer::instance;
    if (renderer) {
        renderer->MemoryFreeMEM2(buffer);
    }
}

MCFileReader::FileData MCFileReader::loadFileInternal(const std::string& filepath, unsigned int alignment) {
    FileData result;
    if (!IsFileReaderStorageAvailable()) {
        return result;
    }
    
    // ファイルを開いてサイズを取得
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file) {
        return result; // success = false のまま返す
    }
    
    std::streamsize fileSize = file.tellg();
    if (fileSize <= 0) {
        return result;
    }
    
    file.seekg(0, std::ios::beg);
    
    // MEM2からメモリを確保
    void* buffer = allocateMEM2(static_cast<unsigned int>(fileSize), alignment);
    if (!buffer) {
        return result;
    }
    
    // ファイルデータを読み込み
    file.read(static_cast<char*>(buffer), fileSize);
    if (!file) {
        // 読み込み失敗時はメモリを解放
        freeMEM2(buffer);
        return result;
    }
    
    // 結果を設定
    result.buffer = buffer;
    result.size = static_cast<unsigned int>(fileSize);
    result.success = true;
    
    return result;
}
