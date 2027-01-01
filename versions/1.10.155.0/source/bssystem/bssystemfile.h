#pragma once
#include <windows.h>
#include <string.h>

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
    static ErrorCode GetErrorCode(unsigned int auiFlags) { return static_cast<ErrorCode>(auiFlags & EC_MASK); }
    static ErrorCode SetErrorCode(unsigned int &auiFlags, ErrorCode aeErrorCode) {
        auiFlags &= ~(EC_MASK | ALLOW_NO_CACHE_MASK);
        auiFlags |= aeErrorCode;
        return aeErrorCode;
    }
public:
    ErrorCode Read(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead) const { return SetErrorCode(uiFlags, DoRead(apvBuffer, auiBytes, auiRead)); }
    ErrorCode ReadAt(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiRead) const { return SetErrorCode(uiFlags, DoReadAt(apvBuffer, auiBytes, auiPos, auiRead)); }
    ErrorCode Write(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite) const { return SetErrorCode(uiFlags, DoWrite(apvBuffer, auiBytes, auiWrite)); }
    ErrorCode WriteAt(const void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    ErrorCode Seek(__int64 aiOffset, SeekMode aeWhence, unsigned __int64 &auiPos) const { return SetErrorCode(uiFlags, DoSeek(aiOffset, aeWhence, auiPos)); }
    ErrorCode SetEndOfFile() const { return SetErrorCode(uiFlags, DoSetEndOfFile()); }
    ErrorCode GetSize(unsigned __int64 &auiSize) const { return SetErrorCode(uiFlags, DoGetSize(auiSize)); }
    ErrorCode GetInfo(Info &arResult) const { return SetErrorCode(uiFlags, DoGetInfo(arResult)); }
    ErrorCode Flush() const { return SetErrorCode(uiFlags, DoFlush()); }
    ErrorCode ReadAsync(void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const { return SetErrorCode(uiFlags, DoReadAsync(apvBuffer, auiBytes, auiPos, arFunctor)); }
    ErrorCode WriteAsync(const void *apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, BSSystemFileAsyncFunctor &arFunctor) const { return SetErrorCode(uiFlags, DoWriteAsync(apvBuffer, auiBytes, auiPos, arFunctor)); }
    ErrorCode Truncate(unsigned __int64 auiBytes) const { return SetErrorCode(uiFlags, DoTruncate(auiBytes)); }
    ErrorCode QLastError() const { return GetErrorCode(uiFlags); }
    bool QAsyncEnabled() const { return (uiFlags & ALLOW_ASYNC_MASK) != 0; }
    static ErrorCode GetSizeOfFile(const char *apcPath, unsigned __int64 &auiSize) {
        BSSystemFile file(apcPath, AM_RDONLY, OM_NONE, false, 0, false);
        ErrorCode eResult = file.QLastError();
        if (eResult == EC_NONE)
            eResult = file.GetSize(auiSize);
        else
            auiSize = 0;
        return eResult;
    }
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
    static const unsigned int ALLOW_ASYNC_SHIFT = 31;
    static const unsigned int ALLOW_ASYNC_MASK = 1u << ALLOW_ASYNC_SHIFT;
    static const unsigned int ALLOW_NO_CACHE_SHIFT = 30;
    static const unsigned int ALLOW_NO_CACHE_MASK = 1u << ALLOW_NO_CACHE_SHIFT;
    static const unsigned int EC_MASK = ALLOW_NO_CACHE_MASK - 1;
#ifdef BETAVERSION
    static const unsigned int uiMaxFileNameS;
#endif
    static bool (*spErrorCallback)(const char *, FileOperation, int);
    // The last error, and in the highest two bits the settings.
    mutable unsigned int uiFlags;
    void *hFile;
#ifdef BETAVERSION
    char cFileNameA[256];
#endif
#ifdef BETAVERSION
public:
    void SetFileName(const char *apcFileName);
    const char *GetFileName() const;
#endif
};

class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor();
private:
    virtual void operator()(BSSystemFile::ErrorCode, unsigned __int64);
public:
    BSSystemFileAsyncFunctor() : uiState(uiAvailable) { memset(&Data, 0, sizeof(Data)); }
    void ExecuteUserCB(BSSystemFile::ErrorCode aeErrorCode, unsigned __int64 auiTransferred);
    bool Wait(bool abBlock);
    bool Test();
private:
    static const unsigned int uiAvailable = 0;
    static const unsigned int uiBusy = ~0u;
    static const unsigned int uiDone = 1;
    volatile unsigned int uiState;
    unsigned int RequestingThread;
    _OVERLAPPED Data;
};
