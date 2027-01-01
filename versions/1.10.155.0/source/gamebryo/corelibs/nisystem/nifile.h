#pragma once
#include "bssystem/bssystemfile.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

class NiFile;

class NiFile : public NiBinaryStream {
public:
    enum OpenMode {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY,
        READWRITE,
    };
    typedef NiFile * (*FILECREATEFUNC)(const char *, NiFile::OpenMode, unsigned int);
    typedef bool (*FILEACCESSFUNC)(const char *, NiFile::OpenMode);
    typedef bool (*CREATEDIRFUNC)(const char *);
    typedef bool (*DIREXISTSFUNC)(const char *);
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
protected:
    NiFile();
public:
    NiFile(const char * pcName, NiFile::OpenMode eMode, unsigned __int64 auiBufferSize);
    virtual ~NiFile();
    static NiFile * GetFile(const char * pcName, NiFile::OpenMode eMode, unsigned int uiSize);
    static void SetFileCreateFunc(NiFile * (*pfnFunc)(const char *, NiFile::OpenMode, unsigned int));
    static bool Access(const char * pcName, NiFile::OpenMode eMode);
    static void SetFileAccessFunc(bool (*pfnFunc)(const char *, NiFile::OpenMode));
    static bool CreateDirectoryA(const char * pcDirName);
    static bool DirectoryExists(const char * pcDirName);
    static void SetCreateDirectoryFunc(bool (*pfnFunc)(const char *));
    static void SetDirectoryExistsFunc(bool (*pfnFunc)(const char *));
    static bool CreateDirectoryRecursive(const char * pcFullPath);
    virtual operator bool() const;
    virtual void Seek(__int64 iNumBytes);
protected:
    virtual unsigned __int64 DoRead(void * pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void * pBuffer, unsigned __int64 uiBytes);
public:
    char * GetBuffer();
    unsigned __int64 QPos();
    unsigned __int64 QBufferAllocSize();
    unsigned __int64 QBufferReadSize();
    void SetPos(unsigned __int64 aiPos);
    void SetBufferReadSize(unsigned __int64 aiReadSize);
    unsigned __int64 QCurrentFilePos();
    void SetCurrentFilePos(unsigned __int64);
    unsigned __int64 DiskRead(void * pBuffer, unsigned __int64 auiBytes);
    unsigned __int64 GetActualFilePosition();
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo & aInfo);
protected:
    bool Flush();
    unsigned __int64 DiskWrite(const void * pBuffer, unsigned __int64 auiBytes);
    static NiFile * DefaultFileCreateFunc(const char * pcName, NiFile::OpenMode eMode, unsigned int uiSize);
    static bool DefaultFileAccessFunc(const char * pcName, NiFile::OpenMode eMode);
    static bool DefaultCreateDirectoryFunc(const char * pcDirName);
    static bool DefaultDirectoryExistsFunc(const char * pcDirName);
public:
    static const int ms_iSeekSet;
    static const int ms_iSeekCur;
    static const int ms_iSeekEnd;
protected:
    static NiFile * (*ms_pfnFileCreateFunc)(const char *, NiFile::OpenMode, unsigned int);
    static bool (*ms_pfnFileAccessFunc)(const char *, NiFile::OpenMode);
    static bool (*ms_pfnCreateDirFunc)(const char *);
    static bool (*ms_pfnDirExistsFunc)(const char *);
    unsigned __int64 m_uiBufferAllocSize;  // 0x10
    unsigned __int64 m_uiBufferReadSize;  // 0x18
    unsigned __int64 m_uiPos;  // 0x20
    unsigned __int64 m_uiCurrentFilePos;  // 0x28
    char * m_pBuffer;  // 0x30
    BSSystemFile m_kSystemFile;  // 0x38
    NiFile::OpenMode m_eMode;  // 0x48
    bool m_bGood;  // 0x4c
};
