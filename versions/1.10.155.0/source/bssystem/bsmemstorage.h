#pragma once
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"

class BSMemStorage : public BSStorage {
public:
    BSMemStorage(unsigned __int64 auiBufferSize, unsigned char *apBuffer) : uiBufferSize(auiBufferSize), uiCurrentPos(0), pBuffer(apBuffer) {}
    virtual ~BSMemStorage();
    unsigned char *QBuffer() { return pBuffer; }
    const unsigned char *QBuffer() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char *aucBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char *aucBytes);
protected:
    unsigned __int64 uiBufferSize;
    unsigned __int64 uiCurrentPos;
    unsigned char *pBuffer;
};

template <class T>
class BSMemStorageAllocated : public BSMemStorage {
public:
    BSMemStorageAllocated(unsigned __int64 auiBufferSize) : BSMemStorage(auiBufferSize, nullptr) { pBuffer = T::Allocate(auiBufferSize); }
    virtual ~BSMemStorageAllocated() { T::Destroy(pBuffer); }
};

class BSMemStorageHeapAllocator {
public:
    static unsigned char *Allocate(unsigned __int64 auiBufferSize) { return new unsigned char[auiBufferSize]; }
    static void Destroy(unsigned char *const apBuffer) { delete[] apBuffer; }
};

class BSMemStorageScrapAllocator {
public:
    static unsigned char *Allocate(unsigned __int64 auiBufferSize) {
        return static_cast<unsigned char *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiBufferSize, 8));
    }
    static void Destroy(unsigned char *const apBuffer) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apBuffer); }
};

class BSCounterStorage : public BSStorage {
public:
    BSCounterStorage() : uiBufferSize(0), uiCurrentPos(0) {}
    void ResetCounts();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64, unsigned char *) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *);
protected:
    unsigned __int64 uiBufferSize;
    unsigned __int64 uiCurrentPos;
};
