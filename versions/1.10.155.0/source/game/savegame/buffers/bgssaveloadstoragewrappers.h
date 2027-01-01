#pragma once
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"

class BGSSaveLoadFile;
class LoadStorageWrapper;
class SaveStorageWrapper;

class SaveStorageWrapper : public BSStorage {
    SaveStorageWrapper(const SaveStorageWrapper & arFile);
public:
    SaveStorageWrapper(BGSSaveLoadFile & arFile);
    virtual ~SaveStorageWrapper();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64, unsigned char *) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char * aucBytes);
private:
    SaveStorageWrapper & operator=(const SaveStorageWrapper &);
    BGSSaveLoadFile & rFile;  // 0x20
    unsigned int uiStartingFilePosition;  // 0x28
};

class LoadStorageWrapper : public BSStorage {
    LoadStorageWrapper(const LoadStorageWrapper & arFile);
public:
    LoadStorageWrapper(BGSSaveLoadFile & arFile);
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char * aucBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *);
private:
    LoadStorageWrapper & operator=(const LoadStorageWrapper &);
    BGSSaveLoadFile & rFile;  // 0x20
    unsigned int uiStartingFilePosition;  // 0x28
};
