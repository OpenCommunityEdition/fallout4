#pragma once
#include "bscore/bscoremath.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; }

namespace BSResource {

struct EntryBase {
    EntryBase(const BSResource::ID & arID, unsigned int auiInitialCtrl);
    EntryBase(const BSResource::ID & arID);
    EntryBase();
    unsigned int CASCtrl(unsigned int aCompare, unsigned int aVal);
    void LockData();
    void UnlockData();
    unsigned int QCtrl() const;
    const BSResource::ID & QNameID() const;
    void SetNameID(const BSResource::ID &);
    unsigned __int64 QStreamKey() const;
protected:
    ~EntryBase();
    BSResource::ID NameID;  // 0x0
    BSTAtomicValue<volatile unsigned int> Ctrl;  // 0xc
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> pStream;  // 0x10
};

template <class T, class U>
class Entry : public BSResource::EntryBase {
public:
    typedef BSResource::Entry<T, U> MyType;
    typedef U ArgsType;
    Entry(const BSResource::ID & arNameID, unsigned int aInitialCtrl);
    Entry(const BSResource::ID & arNameID);
    Entry();
    ~Entry();
    const T & QData() const;
    void SetData(const T & aData);
    bool CASUserFlags(unsigned int & aruiWitness, unsigned int aCompare, unsigned int aVal);
    bool GetUserFlags(unsigned int & aruiFlags) const;
    BSResource::Entry<T, U> * Replicate();
    BSResource::Entry<T, U> * ReplicateIfAvailable();
    BSResource::Entry<T, U> * ReplicateIfAvailableOrBusy();
private:
    BSResource::Entry<T, U> * pNext;
    T Data;
    unsigned int UserFlags;
};

}  // namespace BSResource
