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
        _FILETIME AccessTime;
        _FILETIME ModifyTime;
        _FILETIME CreateTime;
        unsigned __int64 uiFileSize;
    };
    typedef bool (*ErrorCallback)(const char *, FileOperation, int);
    BSSystemFile(BSSystemFile &&aRhs);
    BSSystemFile(BSSystemFile &aRhs);
    BSSystemFile(const char *apName, AccessMode aeAccessMode, OpenMode aeOpenMode, bool abAllowAsync, unsigned __int64 aInitialSizeHint, bool abAllowNoSystemCache);
    BSSystemFile();
    ~BSSystemFile();
    BSSystemFile &operator=(BSSystemFile &&aRhs);
    BSSystemFile &operator=(BSSystemFile &aRhs);
private:
    static ErrorCode GetErrorCode(unsigned int auiFlags);
    static ErrorCode SetErrorCode(unsigned int &auiFlags, ErrorCode aeErrorCode);
public:
    ErrorCode Read(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead) const;
    ErrorCode ReadAt(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiRead) const;
    ErrorCode Write(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite) const;
    ErrorCode WriteAt(const void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    ErrorCode Seek(__int64 aiOffset, SeekMode aeWhence, unsigned __int64 &auiPos) const;
    ErrorCode SetEndOfFile() const;
    ErrorCode GetSize(unsigned __int64 &auiSize) const;
    ErrorCode GetInfo(Info &arResult) const;
    ErrorCode Flush() const;
    ErrorCode ReadAsync(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const;
    ErrorCode WriteAsync(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const;
    ErrorCode Truncate(unsigned __int64 auiBytes) const;
    ErrorCode QLastError() const;
    bool QAsyncEnabled() const;
    static ErrorCode GetSizeOfFile(const char *apcPath, unsigned __int64 &auiSize);
    static ErrorCode DeleteFileA(const char *apcPath);
    static ErrorCode CopyFileA(const char *apcOldPath, const char *apcNewPath, bool abFailIfExists);
    static ErrorCode RenameFile(const char *apcOldPath, const char *apcNewPath, bool abFailIfExists);
    static ErrorCode SetTime(const char *apcPath, const _FILETIME *apCreateTime, const _FILETIME *apAccessTime, const _FILETIME *apWriteTime);
    static void SetErrorCallback(bool (*apErrorCallback)(const char *, FileOperation, int));
    static bool InvokeErrorCallback(const char *apcMessage, FileOperation aeOperation, int aiNativeErrorCode);
private:
    ErrorCode DoOpen(const char *apcPath, AccessMode aeAccessMode, OpenMode aeOpenMode, unsigned __int64 auiInitialSizeHint);
    ErrorCode DoRead(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead) const;
    ErrorCode DoReadAt(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiRead) const;
    ErrorCode DoWrite(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite) const;
    ErrorCode DoWriteAt(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiWrite) const;
    ErrorCode DoSeek(__int64 aiOffset, SeekMode aeWhence, unsigned __int64 &auiPos) const;
    ErrorCode DoSetEndOfFile() const;
    ErrorCode DoGetSize(unsigned __int64 &auiSize) const;
    ErrorCode DoFlush() const;
    ErrorCode DoReadAsync(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const;
    ErrorCode DoWriteAsync(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const;
    ErrorCode DoTruncate(unsigned __int64 auiBytes) const;
    ErrorCode DoGetInfo(Info &arInfo) const;
    void DoClose();
    void InvalidateFile();
    void Invalidate();
    static const unsigned int ALLOW_ASYNC_SHIFT;
    static const unsigned int ALLOW_ASYNC_MASK;
    static const unsigned int ALLOW_NO_CACHE_SHIFT;
    static const unsigned int ALLOW_NO_CACHE_MASK;
    static const unsigned int EC_MASK;
    static bool (*spErrorCallback)(const char *, FileOperation, int);
    unsigned int uiFlags;
    void *hFile;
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
    volatile unsigned int uiState;
    unsigned int RequestingThread;
    _OVERLAPPED Data;
};
