#pragma once
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"

class BSMemStorage : public BSStorage {
public:
    BSMemStorage(unsigned __int64 auiBufferSize, unsigned char * apBuffer);
    virtual ~BSMemStorage();
    unsigned char * QBuffer();
    const unsigned char * QBuffer() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char * aucBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char * aucBytes);
protected:
    unsigned __int64 uiBufferSize;  // 0x20
    unsigned __int64 uiCurrentPos;  // 0x28
    unsigned char * pBuffer;  // 0x30
};

template <class T>
class BSMemStorageAllocated : public BSMemStorage {
public:
    BSMemStorageAllocated(unsigned __int64 auiBufferSize);
    virtual ~BSMemStorageAllocated();
};

class BSMemStorageHeapAllocator {
public:
    static unsigned char * Allocate(unsigned __int64 auiBufferSize);
    static void Destroy(unsigned char * apBuffer);
};

class BSMemStorageScrapAllocator {
public:
    static unsigned char * Allocate(unsigned __int64 auiBufferSize);
    static void Destroy(unsigned char * apBuffer);
};

class BSCounterStorage : public BSStorage {
public:
    BSCounterStorage();
    void ResetCounts();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64, unsigned char *) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *);
protected:
    unsigned __int64 uiBufferSize;  // 0x20
    unsigned __int64 uiCurrentPos;  // 0x28
};
