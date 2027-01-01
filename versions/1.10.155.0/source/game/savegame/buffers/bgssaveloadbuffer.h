#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bssystemfile.h"
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\savegame\\buffers\\BGSSaveLoadBuffer.h"

class BGSSaveLoadBuffer {
    friend class BGSSaveLoadBufferPointer;

public:
    BGSSaveLoadBuffer() : pBuffer(nullptr) {}

    void CopyBuffer(const char *apBuffer, unsigned int auiSize) {
        AllocateBuffer(auiSize);
        memcpy_s(pBuffer, auiSize, apBuffer, auiSize);
    }

    void AllocateBuffer(unsigned int auiSize) {
        AutoMemContext context(MC_GAME_SAVELOAD, true, BS_FILE, 35);
        pBuffer = new char[auiSize];
    }

    void DeleteBuffer() {
        delete[] pBuffer;
        pBuffer = nullptr;
    }

    void ReleaseBuffer() { pBuffer = nullptr; }
    bool QEmpty() const { return pBuffer == nullptr; }

protected:
    char *pBuffer;
};

class BGSSaveLoadScrapBuffer {
public:
    BGSSaveLoadScrapBuffer() : pBuffer(nullptr), pScrapHeap(nullptr), uiSize(0) {}

    void CopyBuffer(const char *apBuffer, unsigned int auiSize) {
        SetBufferSize(auiSize);
        memcpy_s(pBuffer, auiSize, apBuffer, auiSize);
    }

    void SetBufferSize(unsigned int auiSize) {
        if (uiSize < auiSize) {
            if (pBuffer)
                DeleteBuffer();
            AllocateBuffer(auiSize);
        }
    }

    char *QBufferPtr() const { return pBuffer; }

    void AllocateBuffer(unsigned int auiSize) {
        uiSize = auiSize;
        AutoMemContext context(MC_GAME_SAVELOAD, true, BS_FILE, 85);
        pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        pBuffer = static_cast<char *>(pScrapHeap->Allocate(auiSize, 8));
    }

    void DeleteBuffer() {
        pScrapHeap->Deallocate(pBuffer);
        ReleaseBuffer();
    }

    void ReleaseBuffer() {
        pBuffer = nullptr;
        pScrapHeap = nullptr;
        uiSize = 0;
    }

    bool QEmpty() const { return pBuffer == nullptr; }
    unsigned int QSize() const { return uiSize; }

protected:
    char *pBuffer;
    ScrapHeap *pScrapHeap;
    unsigned int uiSize;
};

class BGSSaveLoadBufferPointer {
public:
    BGSSaveLoadBufferPointer(const BGSSaveLoadScrapBuffer &arBuffer) { pBuffer = arBuffer.QBufferPtr(); }
    BGSSaveLoadBufferPointer(const BGSSaveLoadBuffer &arBuffer) { pBuffer = arBuffer.pBuffer; }

    operator char *() { return pBuffer; }
    char *QBuffer() { return pBuffer; }

protected:
    char *pBuffer;
};

class BGSSaveLoadPagedBuffer : public BGSSaveLoadBuffer {
public:
    void DeleteBuffer();
    bool QPaged() const;
    unsigned __int64 QOffset() const;
    void SetOffet(unsigned __int64);
};

class BGSSaveLoadPagedBufferManager : public BSTSingletonImplicit<BGSSaveLoadPagedBufferManager> {
    struct PagedBuffer;

public:
    BGSSaveLoadPagedBufferManager();
    ~BGSSaveLoadPagedBufferManager();
    char *AcquireBuffer(unsigned int);
    void ReleaseBuffer(unsigned int);
    void DeleteBuffer(unsigned int);
    unsigned int PageBuffer(const char *, unsigned int);
    void Flush();
    void Clear();
    unsigned int QSize() const;
protected:
    bool WriteBuffer(const char *, unsigned int, bool);
    bool ExpandFile(unsigned int);
    BSTArray<PagedBuffer> BufferArray;
    BSSystemFile PageFile;
    char *pWriteBuffer;
    unsigned int uiWriteBufferSize;
    unsigned int uiFileSize;
    unsigned int uiPhysicalFileSize;
    char *pReadBuffer;
    unsigned int uiReadBufferStart;
    unsigned int uiReadBufferEnd;
    BSSpinLock Lock;
};
