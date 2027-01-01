#pragma once
#include "bsscript/bsscriptistore.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bstsmartpointer.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

namespace GameScript {

class Store : public BSScript::IStore {
public:
    Store();
    virtual ~Store();
    virtual bool Open(const char * asName);
    virtual void Close();
    virtual const BSFixedString & StoreName() const;
    virtual bool GetIsOpen() const;
    virtual bool GetIsGood() const;
    virtual bool GetIsEOS() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char * aucBytes) const;
private:
    unsigned __int64 ulCurPos;  // 0x20
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x28
    BSFixedString sResourceName;  // 0x30
    bool bOpen;  // 0x38
    bool bGood;  // 0x39
};

}  // namespace GameScript
