#pragma once
#include "bsresource/bsresourcestream.h"
#include "bsscript/bsscriptistore.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bstsmartpointer.h"

namespace GameScript {

class Store : public BSScript::IStore {
public:
    Store() : ulCurPos(0), bOpen(false), bGood(true) {}
    virtual ~Store();
    virtual bool Open(const char *asName);
    virtual void Close();
    virtual const BSFixedString &StoreName() const { return sResourceName; }
    virtual bool GetIsOpen() const { return bOpen; }
    virtual bool GetIsGood() const { return bGood; }
    virtual bool GetIsEOS() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char *const aucBytes) const;
private:
    mutable unsigned __int64 ulCurPos;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSFixedString sResourceName;
    bool bOpen;
    mutable bool bGood;
};

}  // namespace GameScript
