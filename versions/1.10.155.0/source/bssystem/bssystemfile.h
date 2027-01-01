#pragma once
#include <windows.h>

class BSSystemFile;
class BSSystemFileAsyncFunctor;

class BSSystemFile {
public:
    enum FileOperation {
        FO_OPEN,
        FO_READ,
        FO_WRITE,
        FO_SEEK,
    };
    enum AccessMode {
        AM_RDONLY,
        AM_RDWR,
        AM_WRONLY,
    };
    enum OpenMode {
        OM_NONE,
        OM_APPEND,
        OM_CREAT,
        OM_TRUNC,
        OM_EXCL,
    };
    enum SeekMode {
        SM_SET,
        SM_CUR,
        SM_END,
    };
    enum ErrorCode {
        EC_NONE,
        EC_INVALID_FILE,
        EC_NOT_EXIST,
        EC_ALREADY_EXISTS,
        EC_INVALID_PATH,
        EC_NO_PERMISSION,
        EC_FAILED,
    };
    struct Info {
        _FILETIME AccessTime;  // 0x0
        _FILETIME ModifyTime;  // 0x8
        _FILETIME CreateTime;  // 0x10
        unsigned __int64 uiFileSize;  // 0x18
    };
    typedef bool (*ErrorCallback)(const char *, BSSystemFile::FileOperation, int);
    BSSystemFile(BSSystemFile && aRhs);
    BSSystemFile(BSSystemFile & aRhs);
    BSSystemFile(const char * apName, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode, bool abAllowAsync, unsigned __int64 aInitialSizeHint, bool abAllowNoSystemCache);
    BSSystemFile();
    ~BSSystemFile();
    BSSystemFile & operator=(BSSystemFile && aRhs);
    BSSystemFile & operator=(BSSystemFile & aRhs);
private:
    static BSSystemFile::ErrorCode GetErrorCode(unsigned int auiFlags);
    static BSSystemFile::ErrorCode SetErrorCode(unsigned int & auiFlags, BSSystemFile::ErrorCode aeErrorCode);
public:
    BSSystemFile::ErrorCode Read(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiRead) const;
    BSSystemFile::ErrorCode ReadAt(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 & auiRead) const;
    BSSystemFile::ErrorCode Write(const void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiWrite) const;
    BSSystemFile::ErrorCode WriteAt(const void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    BSSystemFile::ErrorCode Seek(__int64 aiOffset, BSSystemFile::SeekMode aeWhence, unsigned __int64 & auiPos) const;
    BSSystemFile::ErrorCode SetEndOfFile() const;
    BSSystemFile::ErrorCode GetSize(unsigned __int64 & auiSize) const;
    BSSystemFile::ErrorCode GetInfo(BSSystemFile::Info & arResult) const;
    BSSystemFile::ErrorCode Flush() const;
    BSSystemFile::ErrorCode ReadAsync(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor & arFunctor) const;
    BSSystemFile::ErrorCode WriteAsync(const void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor & arFunctor) const;
    BSSystemFile::ErrorCode Truncate(unsigned __int64 auiBytes) const;
    BSSystemFile::ErrorCode QLastError() const;
    bool QAsyncEnabled() const;
    static BSSystemFile::ErrorCode GetSizeOfFile(const char * apcPath, unsigned __int64 & auiSize);
    static BSSystemFile::ErrorCode DeleteFileA(const char * apcPath);
    static BSSystemFile::ErrorCode CopyFileA(const char * apcOldPath, const char * apcNewPath, bool abFailIfExists);
    static BSSystemFile::ErrorCode RenameFile(const char * apcOldPath, const char * apcNewPath, bool abFailIfExists);
    static BSSystemFile::ErrorCode SetTime(const char * apcPath, const _FILETIME * apCreateTime, const _FILETIME * apAccessTime, const _FILETIME * apWriteTime);
    static void SetErrorCallback(bool (*apErrorCallback)(const char *, BSSystemFile::FileOperation, int));
    static bool InvokeErrorCallback(const char * apcMessage, BSSystemFile::FileOperation aeOperation, int aiNativeErrorCode);
private:
    BSSystemFile::ErrorCode DoOpen(const char * apcPath, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode, unsigned __int64 auiInitialSizeHint);
    BSSystemFile::ErrorCode DoRead(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiRead) const;
    BSSystemFile::ErrorCode DoReadAt(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 & auiRead) const;
    BSSystemFile::ErrorCode DoWrite(const void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 & auiWrite) const;
    BSSystemFile::ErrorCode DoWriteAt(const void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 & auiWrite) const;
    BSSystemFile::ErrorCode DoSeek(__int64 aiOffset, BSSystemFile::SeekMode aeWhence, unsigned __int64 & auiPos) const;
    BSSystemFile::ErrorCode DoSetEndOfFile() const;
    BSSystemFile::ErrorCode DoGetSize(unsigned __int64 & auiSize) const;
    BSSystemFile::ErrorCode DoFlush() const;
    BSSystemFile::ErrorCode DoReadAsync(void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor & arFunctor) const;
    BSSystemFile::ErrorCode DoWriteAsync(const void * apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor & arFunctor) const;
    BSSystemFile::ErrorCode DoTruncate(unsigned __int64 auiBytes) const;
    BSSystemFile::ErrorCode DoGetInfo(BSSystemFile::Info & arInfo) const;
    void DoClose();
    void InvalidateFile();
    void Invalidate();
    static const unsigned int ALLOW_ASYNC_SHIFT;
    static const unsigned int ALLOW_ASYNC_MASK;
    static const unsigned int ALLOW_NO_CACHE_SHIFT;
    static const unsigned int ALLOW_NO_CACHE_MASK;
    static const unsigned int EC_MASK;
    static bool (*spErrorCallback)(const char *, BSSystemFile::FileOperation, int);
    unsigned int uiFlags;  // 0x0
    void * hFile;  // 0x8
};

class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor();
private:
    virtual void operator()(BSSystemFile::ErrorCode, unsigned __int64);
public:
    BSSystemFileAsyncFunctor();
    void ExecuteUserCB(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 auiTransferred);
    bool Wait(bool abBlock);
    bool Test();
private:
    static const unsigned int uiAvailable;
    static const unsigned int uiBusy;
    static const unsigned int uiDone;
    volatile unsigned int uiState;  // 0x8
    unsigned int RequestingThread;  // 0xc
    _OVERLAPPED Data;  // 0x10
};
