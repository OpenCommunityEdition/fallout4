#pragma once
#include "bssystem/bsstorage.h"

class BSFixedString;

namespace BSScript {

class IStore : public BSStorage {
public:
    virtual bool Open(const char *) = 0;
    virtual void Close() = 0;
    virtual const BSFixedString &StoreName() const = 0;
    virtual bool GetIsOpen() const = 0;
    virtual bool GetIsGood() const = 0;
    virtual bool GetIsEOS() const = 0;
    IStore() {}
    virtual ~IStore() {  }
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *const) { return BSStorageDefs::NOTSUPPORTED; }
};

}  // namespace BSScript
