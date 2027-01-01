#pragma once
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bssystemfile.h"

class BSSystemFileStorage;

class BSSystemFileStorage : public BSStorage {
    BSSystemFileStorage(const BSSystemFileStorage &);
public:
    BSSystemFileStorage(const char * apFilename, BSSystemFile::AccessMode aAccessMode, BSSystemFile::OpenMode aOpenMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 aNumBytes, unsigned char * apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aNumBytes, const unsigned char * apBytes);
private:
    BSSystemFileStorage & operator=(const BSSystemFileStorage &);
    BSSystemFile TheFile;  // 0x20
    const bool ReadSupported;  // 0x30
    const bool WriteSupported;  // 0x31
    bool FileIsGood;  // 0x32
};
