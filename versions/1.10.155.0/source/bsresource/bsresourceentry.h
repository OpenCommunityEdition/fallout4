#pragma once
#include <intrin.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsresource\\BSResourceEntry.h"

namespace BSResource {

template <class Traits> class REntryCache;

// What all entries of the databases have. Ctrl has the state of the resource and the number of references.
struct EntryBase {
    template <class Traits> friend class REntryCache;

public:
    EntryBase();
    EntryBase(const ID &arID);
    EntryBase(const ID &arID, unsigned int auiInitialCtrl);

    unsigned int CASCtrl(unsigned int aCompare, unsigned int aVal) { return Ctrl.CAS(aCompare, aVal); }
    void LockData();
    void UnlockData();
    unsigned int QCtrl() const { return Ctrl.Get(); }
    const ID &QNameID() const { return NameID; }
    void SetNameID(const ID &arID) { NameID = arID; }
    unsigned __int64 QStreamKey() const { return pStream ? pStream->GetKey() : 0; }

protected:
    ~EntryBase();

    ID NameID;
    BSTAtomicValue<volatile unsigned int> Ctrl;

public:
    BSTSmartPointer<Stream> pStream;
};

template <class Traits> struct EntryDBBase;

template <class T, class Args>
class Entry : public EntryBase {
    template <class Traits> friend struct EntryDBBase;

    template <class Traits> friend class REntryCache;

public:
    typedef Entry<T, Args> MyType;
    typedef Args ArgsType;

    Entry() : pNext(0), Data(), UserFlags(0) {}
    Entry(const ID &arNameID) : EntryBase(arNameID), pNext(0), Data(), UserFlags(0) {}
    Entry(const ID &arNameID, unsigned int aInitialCtrl) : EntryBase(arNameID, aInitialCtrl), pNext(0), Data(), UserFlags(0) {}
    ~Entry() { BSASSERT(148, pNext == 0, "Entry still queued!"); }

    const T &QData() const {
        BSASSERT(153, (QCtrl() & RS_MASK) == RS_AVAILABLE || (QCtrl() & RS_MASK) == RS_RELEASING,
                 "Accessing Data on unavailable resource!");
        return Data;
    }

    void SetData(const T &aData) { Data = aData; }

    bool CASUserFlags(unsigned int &aruiWitness, unsigned int aCompare, unsigned int aVal) {
        if (!IsAvailable(QCtrl() & RS_MASK))
            return false;
        aruiWitness = _InterlockedCompareExchange(reinterpret_cast<volatile long *>(&UserFlags), aVal, aCompare);
        return true;
    }

    bool GetUserFlags(unsigned int &aruiFlags) const {
        bool bAvailable = IsAvailable(QCtrl() & RS_MASK);
        aruiFlags = bAvailable ? UserFlags : 0;
        return bAvailable;
    }

    MyType *Replicate() {
        ++Ctrl;
        return this;
    }

    MyType *ReplicateIfAvailable() {
        MyType *pResult = 0;
        unsigned int uiCtrl = QCtrl();
        unsigned int uiState = uiCtrl & RS_MASK;
        while (!pResult && IsAvailable(uiState)) {
            unsigned int uiSeen = CASCtrl(uiCtrl, uiCtrl + 1);
            if (uiSeen == uiCtrl)
                pResult = this;
            uiCtrl = uiSeen;
            uiState = uiCtrl & RS_MASK;
        }
        return pResult;
    }

    MyType *ReplicateIfAvailableOrBusy() {
        MyType *pResult = 0;
        unsigned int uiCtrl = QCtrl();
        unsigned int uiState = uiCtrl & RS_MASK;
        while (!pResult && IsAvailableOrBusy(uiState)) {
            unsigned int uiSeen = CASCtrl(uiCtrl, uiCtrl + 1);
            if (uiSeen == uiCtrl)
                pResult = this;
            uiCtrl = uiSeen;
            uiState = uiCtrl & RS_MASK;
        }
        return pResult;
    }

    MyType *pNext;

private:
    static bool IsAvailable(unsigned int auiState) { return auiState == RS_AVAILABLE || auiState == RS_RELEASING; }
    static bool IsAvailableOrBusy(unsigned int auiState) {
        return auiState == RS_SEARCHING || auiState == RS_LOADING || auiState == RS_AVAILABLE || auiState == RS_RELEASING;
    }

    T Data;
    unsigned int UserFlags;
};

}  // namespace BSResource
