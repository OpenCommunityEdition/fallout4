#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bssystemfile.h"

class BGSSaveLoadBuffer;
class BGSSaveLoadPagedBufferManager;
class BGSSaveLoadScrapBuffer;
class BSTArrayHeapAllocator;
class ScrapHeap;

class BGSSaveLoadBuffer {
public:
    BGSSaveLoadBuffer();
    void CopyBuffer(const char * apBuffer, unsigned int auiSize);
    void AllocateBuffer(unsigned int auiSize);
    void DeleteBuffer();
    void ReleaseBuffer();
    bool QEmpty() const;
protected:
    char * pBuffer;  // 0x0
};

class BGSSaveLoadScrapBuffer {
public:
    BGSSaveLoadScrapBuffer();
    void CopyBuffer(const char * apBuffer, unsigned int auiSize);
    void SetBufferSize(unsigned int auiSize);
    char * QBufferPtr() const;
    void AllocateBuffer(unsigned int auiSize);
    void DeleteBuffer();
    void ReleaseBuffer();
    bool QEmpty() const;
    unsigned int QSize() const;
protected:
    char * pBuffer;  // 0x0
    ScrapHeap * pScrapHeap;  // 0x8
    unsigned int uiSize;  // 0x10
};

class BGSSaveLoadBufferPointer {
public:
    BGSSaveLoadBufferPointer(const BGSSaveLoadScrapBuffer & arBuffer);
    BGSSaveLoadBufferPointer(const BGSSaveLoadBuffer & arBuffer);
    operator char *();
    char * QBuffer();
protected:
    char * pBuffer;  // 0x0
};

class BGSSaveLoadPagedBuffer : public BGSSaveLoadBuffer {
public:
    void DeleteBuffer();
    bool QPaged() const;
    unsigned __int64 QOffset() const;
    void SetOffet(unsigned __int64);
};

class BGSSaveLoadPagedBufferManager : public BSTSingletonImplicit<BGSSaveLoadPagedBufferManager> {
public:
    BGSSaveLoadPagedBufferManager();
    ~BGSSaveLoadPagedBufferManager();
    char * AcquireBuffer(unsigned int);
    void ReleaseBuffer(unsigned int);
    void DeleteBuffer(unsigned int);
    unsigned int PageBuffer(const char *, unsigned int);
    void Flush();
    void Clear();
    unsigned int QSize() const;
protected:
    bool WriteBuffer(const char *, unsigned int, bool);
    bool ExpandFile(unsigned int);
    BSTArray<BGSSaveLoadPagedBufferManager::PagedBuffer, BSTArrayHeapAllocator> BufferArray;  // 0x0
    BSSystemFile PageFile;  // 0x18
    char * pWriteBuffer;  // 0x28
    unsigned int uiWriteBufferSize;  // 0x30
    unsigned int uiFileSize;  // 0x34
    unsigned int uiPhysicalFileSize;  // 0x38
    char * pReadBuffer;  // 0x40
    unsigned int uiReadBufferStart;  // 0x48
    unsigned int uiReadBufferEnd;  // 0x4c
    BSSpinLock Lock;  // 0x50
};
