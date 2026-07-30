#pragma once
#include <string>
#include <vector>
#include <filesystem>
#include <future>
#include <atomic>
#include <mutex>

namespace MidiPlayer 
{
    class MidiFileManager
    {
    public:
#ifdef __COMPILE_ELF__
        explicit MidiFileManager(const std::string& audioDirectory = "sd:/OpenDiamond/audio");
#else
        explicit MidiFileManager(const std::string& audioDirectory = "OpenDiamond/audio");
#endif
        // Start scanning directory for MIDI files asynchronously
        void startScan();
        
        // Check if a scan is currently in progress
        bool isScanInProgress() const;
        
        // Check if SD card/directory is accessible (for UI state management)
        bool isDirectoryAccessible() const;

        // Get list of available MIDI files
        std::vector<std::string> getFileNames() const;
        
        // Get full path for a file by index
        std::string getFilePath(size_t index) const;
        
        // Get file count
        size_t getFileCount() const;
        
        // Check if directory exists and create if needed
        bool ensureDirectoryExists();
        
        // Validate file extension
        static bool isMidiFile(const std::string& filename);
        
    private:
        void performScan();
        void clearFileList();

        std::string audioDirectory_;
        std::vector<std::string> fileNames_;
        mutable std::mutex fileNamesMutex_;
        std::future<void> scanFuture_;
        std::atomic<bool> isScanning_{false};
    };
}
