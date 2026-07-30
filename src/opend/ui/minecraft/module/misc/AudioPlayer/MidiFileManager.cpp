#include "MidiFileManager.h"

#include <algorithm>
#include <future>
#include <string>
#include <vector>
#include <filesystem>
#include <system_error>
#include <thread>

#ifdef __COMPILE_ELF__
extern bool gOpenDSdAvailable;
#endif

namespace MidiPlayer 
{
    namespace
    {
        bool IsFileAccessAvailable()
        {
#ifdef __COMPILE_ELF__
            return gOpenDSdAvailable;
#else
            return true;
#endif
        }
    }

    MidiFileManager::MidiFileManager(const std::string& audioDirectory)
        : audioDirectory_(audioDirectory), isScanning_(false)
    {
        // 初期化時のディレクトリチェックは削除
        // SDカードが後から挿入される可能性があるため
    }

    void MidiFileManager::startScan()
    {
        if (isScanning_) {
            return;
        }
        isScanning_ = true;
        scanFuture_ = std::async(std::launch::async, &MidiFileManager::performScan, this);
    }

    bool MidiFileManager::isScanInProgress() const
    {
        return isScanning_;
    }

    void MidiFileManager::clearFileList()
    {
        std::lock_guard<std::mutex> lock(fileNamesMutex_);
        fileNames_.clear();
    }

    void MidiFileManager::performScan()
    {
        clearFileList();
        if (!IsFileAccessAvailable()) {
            isScanning_ = false;
            return;
        }

        std::error_code ec;
        if (!std::filesystem::exists(audioDirectory_, ec) || ec) {
            isScanning_ = false;
            return; // SDカード未挿入時は静かに終了
        }

        if (!std::filesystem::is_directory(audioDirectory_, ec) || ec) {
            isScanning_ = false;
            return;
        }

        try {
            std::filesystem::directory_iterator dirIter(
                audioDirectory_,
                std::filesystem::directory_options::skip_permission_denied);
            std::filesystem::directory_iterator end_iter;

            for (auto it = dirIter; it != end_iter; ++it) {
                std::error_code entryEc;
                if (!it->is_regular_file(entryEc) || entryEc) {
                    continue;
                }
                auto filename = it->path().filename().string();
                if (isMidiFile(filename)) {
                    std::lock_guard<std::mutex> lock(fileNamesMutex_);
                    fileNames_.emplace_back(filename);
                }
            }
        } catch (const std::filesystem::filesystem_error&) {
            clearFileList();
            isScanning_ = false;
            return;
        } catch (...) {
            clearFileList();
            isScanning_ = false;
            return;
        }

        {
            std::lock_guard<std::mutex> lock(fileNamesMutex_);
            std::sort(fileNames_.begin(), fileNames_.end());
        }
        isScanning_ = false;
    }

    std::string MidiFileManager::getFilePath(size_t index) const
    {
        std::lock_guard<std::mutex> lock(fileNamesMutex_);
        if (index >= fileNames_.size()) {
            return "";
        }

        // パス結合を安全に実行（try-catch を使わない）
        std::filesystem::path fullPath = std::filesystem::path(audioDirectory_) / fileNames_[index];
        return fullPath.string();
    }

    std::vector<std::string> MidiFileManager::getFileNames() const
    {
        std::lock_guard<std::mutex> lock(fileNamesMutex_);
        return fileNames_;
    }

    size_t MidiFileManager::getFileCount() const
    {
        std::lock_guard<std::mutex> lock(fileNamesMutex_);
        return fileNames_.size();
    }

    bool MidiFileManager::ensureDirectoryExists()
    {
        if (!IsFileAccessAvailable()) {
            return false;
        }

        std::error_code ec;
        if (!std::filesystem::exists(audioDirectory_, ec)) {
            if (ec) {
                return false;
            }
            return std::filesystem::create_directories(audioDirectory_, ec) && !ec;
        }

        return !ec;
    }

    bool MidiFileManager::isDirectoryAccessible() const
    {
        if (!IsFileAccessAvailable()) {
            return false;
        }

        std::error_code ec;
        if (!std::filesystem::exists(audioDirectory_, ec) || ec) {
            return false;
        }

        return std::filesystem::is_directory(audioDirectory_, ec) && !ec;
    }

    bool MidiFileManager::isMidiFile(const std::string& filename)
    {
        if (filename.length() < 4) return false;

        std::string extension = filename.substr(filename.length() - 4);
        std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);

        return extension == ".mid" || 
               (filename.length() >= 5 && 
                [&filename]() {
                    std::string longExtension = filename.substr(filename.length() - 5);
                    std::transform(longExtension.begin(), longExtension.end(), longExtension.begin(), ::tolower);
                    return longExtension == ".midi";
                }());
    }
}
