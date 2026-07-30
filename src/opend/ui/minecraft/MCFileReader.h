#pragma once

#include <string>
#include <fstream>
#include <vector>
#include <functional>
#include <memory>
#include <libs/mc/rendering/Renderer.hpp>

/**
 * @brief ファイル読み込み用のユーティリティライブラリ
 * 
 * MEM2メモリを使用したファイル読み込み機能を提供します。
 * MCRoleManagerとMCCustomSkyで使用されているファイル読み込み処理を統一化したライブラリです。
 */
class MCFileReader {
public:
    /**
     * @brief ファイル読み込み結果を格納する構造体
     */
    struct FileData {
        void* buffer;           ///< 読み込んだデータのバッファ（MEM2メモリ）
        unsigned int size;      ///< データサイズ
        bool success;           ///< 読み込み成功フラグ
        
        FileData() : buffer(nullptr), size(0), success(false) {}
        
        /**
         * @brief デストラクタ - MEM2メモリを自動解放
         */
        ~FileData() {
            release();
        }
        
        // コピーコンストラクタとコピー代入演算子を削除（リソース管理のため）
        FileData(const FileData&) = delete;
        FileData& operator=(const FileData&) = delete;
        
        // ムーブコンストラクタとムーブ代入演算子
        FileData(FileData&& other) noexcept 
            : buffer(other.buffer), size(other.size), success(other.success) {
            other.buffer = nullptr;
            other.size = 0;
            other.success = false;
        }
        
        FileData& operator=(FileData&& other) noexcept {
            if (this != &other) {
                release();
                buffer = other.buffer;
                size = other.size;
                success = other.success;
                other.buffer = nullptr;
                other.size = 0;
                other.success = false;
            }
            return *this;
        }
        
        /**
         * @brief メモリを手動で解放
         */
        void release() {
            if (buffer) {
                mc::Renderer::instance->MemoryFreeMEM2(buffer);
                buffer = nullptr;
                size = 0;
                success = false;
            }
        }
        
        /**
         * @brief データが有効かチェック
         */
        bool isValid() const {
            return success && buffer != nullptr && size > 0;
        }
        
        /**
         * @brief バッファを指定の型にキャスト
         */
        template<typename T>
        T* as() const {
            return static_cast<T*>(buffer);
        }
    };
    
    /**
     * @brief ファイル読み込み完了時のコールバック関数型
     */
    using LoadCallback = std::function<void(const std::string& filepath, FileData&& data)>;
    
    /**
     * @brief ファイル読み込みエラー時のコールバック関数型
     */
    using ErrorCallback = std::function<void(const std::string& filepath, const std::string& error)>;

private:
    static constexpr unsigned int DEFAULT_ALIGNMENT = 64;  ///< デフォルトメモリアライメント

public:
    /**
     * @brief シングルトンインスタンス取得
     */
    static MCFileReader* getInstance();
    
    /**
     * @brief デストラクタ
     */
    ~MCFileReader() = default;
    
    /**
     * @brief 同期ファイル読み込み
     * 
     * @param filepath 読み込むファイルのパス
     * @param alignment メモリアライメント（デフォルト: 64）
     * @return FileData 読み込み結果
     */
    FileData loadFileSync(const std::string& filepath, unsigned int alignment = DEFAULT_ALIGNMENT);
    
    /**
     * @brief 非同期ファイル読み込み
     * 
     * @param filepath 読み込むファイルのパス
     * @param callback 読み込み完了時のコールバック
     * @param errorCallback エラー時のコールバック（オプション）
     * @param alignment メモリアライメント（デフォルト: 64）
     */
    void loadFileAsync(const std::string& filepath, 
                      LoadCallback callback,
                      ErrorCallback errorCallback = nullptr,
                      unsigned int alignment = DEFAULT_ALIGNMENT);
    
    /**
     * @brief ファイル存在チェック
     * 
     * @param filepath チェックするファイルのパス
     * @return bool ファイルが存在する場合true
     */
    static bool fileExists(const std::string& filepath);
    
    /**
     * @brief ファイルサイズ取得
     * 
     * @param filepath ファイルのパス
     * @return std::streamsize ファイルサイズ（失敗時は-1）
     */
    static std::streamsize getFileSize(const std::string& filepath);
    
    /**
     * @brief MEM2メモリの直接確保
     * 
     * @param size 確保するサイズ
     * @param alignment メモリアライメント
     * @return void* 確保されたメモリポインタ（失敗時はnullptr）
     */
    static void* allocateMEM2(unsigned int size, unsigned int alignment = DEFAULT_ALIGNMENT);
    
    /**
     * @brief MEM2メモリの解放
     * 
     * @param buffer 解放するメモリポインタ
     */
    static void freeMEM2(void* buffer);

private:
    
    /**
     * @brief コンストラクタ（プライベート - シングルトンパターン）
     */
    MCFileReader() = default;
    
    /**
     * @brief 内部的なファイル読み込み処理
     * 
     * @param filepath 読み込むファイルのパス
     * @param alignment メモリアライメント
     * @return FileData 読み込み結果
     */
    FileData loadFileInternal(const std::string& filepath, unsigned int alignment);
    
    // コピー禁止
    MCFileReader(const MCFileReader&) = delete;
    MCFileReader& operator=(const MCFileReader&) = delete;
};