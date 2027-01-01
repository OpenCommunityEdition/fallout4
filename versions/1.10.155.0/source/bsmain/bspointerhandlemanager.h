#pragma once
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremessage.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSMain/BSPointerHandleManager.h"

class HandleManager;

#ifdef BETAVERSION
namespace BSCoreMessage {
void Warning(WARNING_TYPES aeType, const char *apFormat, ...);
}
#endif

// The array of all objects that have a handle. The entries that are not in use make a list, used from the head and returned to the
// tail, so that an index is used again as late as possible.
template <class GenericHandle>
class BSPointerHandleManager {
public:
    typedef GenericHandle GenericHandleType;

    static void InitSDM();
    static void KillSDM();

    class Entry {
    public:
        enum EntryBitfieldConstants {
            FREE_LIST_MASK = GenericHandle::H_ARRAY_MASK,
            AGE_INC = 1 << GenericHandle::H_AGE_OFFSET,
            IN_USE_BIT = 1 << (GenericHandle::H_AGE_OFFSET + GenericHandle::H_AGE_BITS)
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & GenericHandle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }
        void SetInUse() { iHandleEntryBits |= IN_USE_BIT; }
        void SetNotInUse() { iHandleEntryBits &= ~IN_USE_BIT; }
        void IncrementAge() {
            iHandleEntryBits = (iHandleEntryBits & ~GenericHandle::H_AGE_MASK) | ((iHandleEntryBits + AGE_INC) & GenericHandle::H_AGE_MASK);
        }
        unsigned int QNextFreeEntry() const { return iHandleEntryBits & FREE_LIST_MASK; }
        void SetNextFreeEntry(unsigned int aiNext) {
            iHandleEntryBits &= ~FREE_LIST_MASK;
            iHandleEntryBits |= aiNext & FREE_LIST_MASK;
        }

    private:
        unsigned int iHandleEntryBits;

    public:
        NiPointer<BSHandleRefObject> spPointer;
    };

protected:
    static const unsigned int BSPH_END_OF_LIST = 0xffffffff;
    static const unsigned int uiNUMENTRIES = 1 << GenericHandle::H_ARRAY_BITS;

    static volatile unsigned int iFreeListHead;
    static volatile unsigned int iFreeListTail;
    static BSReadWriteLock HandleManagerLock;
    static Entry HandleEntries[uiNUMENTRIES];
};

template <class GenericHandle>
void BSPointerHandleManager<GenericHandle>::InitSDM() {
    iFreeListHead = 0;
    memset(HandleEntries, 0, sizeof(HandleEntries));
    for (unsigned int i = 0; i < uiNUMENTRIES; ++i)
        HandleEntries[i].SetNextFreeEntry(i + 1 < uiNUMENTRIES ? i + 1 : i);
    iFreeListTail = uiNUMENTRIES - 1;
}

template <class GenericHandle>
void BSPointerHandleManager<GenericHandle>::KillSDM() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(HandleManagerLock);
    for (unsigned int i = 0; i < uiNUMENTRIES; ++i) {
        Entry &entry = HandleEntries[i];
        if (entry.IsInUse()) {
            entry.spPointer->ClearHandleEntryIndex();
            entry.spPointer = 0;
            entry.SetNotInUse();
            if (iFreeListTail == BSPH_END_OF_LIST)
                iFreeListHead = i;
            else
                HandleEntries[iFreeListTail].SetNextFreeEntry(i);
            entry.SetNextFreeEntry(i);
            iFreeListTail = i;
        }
    }
}

// What the game uses of a handle manager, for the objects of one class.
template <class T, class Manager>
class BSPointerHandleManagerInterface : private Manager {
public:
    typedef typename Manager::GenericHandleType GenericHandleType;
    typedef typename Manager::Entry EntryType;
    typedef Manager HandleManager;
    typedef T ObjectType;
    typedef BSPointerHandle<T, GenericHandleType> H;

    static H CreateHandle(T *apPtr);
    static void Destroy(const H &aHandle);
    static void Destroy(H &aHandle);
    static bool GetSmartPointer(const H &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool GetSmartPointer(H &aHandle, NiPointer<T> &spSmartPointerOut);
    static bool IsValid(const H &aHandle);
    static H GetHandle(T *apPtr);
    static H GetCurrentHandle(const T *apPtr);
};

template <class T, class Manager>
typename BSPointerHandleManagerInterface<T, Manager>::H BSPointerHandleManagerInterface<T, Manager>::CreateHandle(T *apPtr) {
    H hHandle;
    if (apPtr) {
        hHandle = GetCurrentHandle(apPtr);
        if (hHandle == GenericHandleType::hNull) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Manager::HandleManagerLock);
            hHandle = GetCurrentHandle(apPtr);
            if (hHandle == GenericHandleType::hNull) {
                if (Manager::iFreeListHead == Manager::BSPH_END_OF_LIST) {
                    hHandle.SetBitwiseNull();
#ifdef BETAVERSION
                    BSCoreMessage::Warning(WARN_DEFAULT, "OUT OF HANDLE ARRAY ENTRIES.  Null handle created for pointer %p.", apPtr);
#endif
                } else {
                    EntryType &entry = Manager::HandleEntries[Manager::iFreeListHead];
                    entry.IncrementAge();
                    entry.SetInUse();
                    hHandle.Set(Manager::iFreeListHead, entry.QAge());
                    entry.spPointer = apPtr;
                    apPtr->SetHandleEntryIndex(Manager::iFreeListHead);
                    unsigned int iNext = Manager::HandleEntries[Manager::iFreeListHead].QNextFreeEntry();
                    if (iNext == Manager::iFreeListHead) {
                        Manager::iFreeListHead = Manager::BSPH_END_OF_LIST;
                        Manager::iFreeListTail = Manager::BSPH_END_OF_LIST;
                    } else {
                        Manager::iFreeListHead = iNext;
                    }
                }
            }
        }
    }
    return hHandle;
}

template <class T, class Manager>
void BSPointerHandleManagerInterface<T, Manager>::Destroy(const H &aHandle) {
    if (!aHandle.IsBitwiseNull()) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Manager::HandleManagerLock);
        unsigned int iIndex = aHandle.QIndex();
        unsigned int iAge = aHandle.QAge();
        EntryType &entry = Manager::HandleEntries[iIndex];
        if (entry.IsValid(iAge)) {
            entry.SetNotInUse();
            entry.spPointer->ClearHandleEntryIndex();
            entry.spPointer = 0;
            if (Manager::iFreeListTail == Manager::BSPH_END_OF_LIST)
                Manager::iFreeListHead = iIndex;
            else
                Manager::HandleEntries[Manager::iFreeListTail].SetNextFreeEntry(iIndex);
            entry.SetNextFreeEntry(iIndex);
            Manager::iFreeListTail = iIndex;
        }
    }
}

template <class T, class Manager>
void BSPointerHandleManagerInterface<T, Manager>::Destroy(H &aHandle) {
    if (!aHandle.IsBitwiseNull()) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Manager::HandleManagerLock);
        unsigned int iIndex = aHandle.QIndex();
        unsigned int iAge = aHandle.QAge();
        EntryType &entry = Manager::HandleEntries[iIndex];
        if (entry.IsValid(iAge)) {
            entry.spPointer->ClearHandleEntryIndex();
            entry.spPointer = 0;
            entry.SetNotInUse();
            if (Manager::iFreeListTail == Manager::BSPH_END_OF_LIST)
                Manager::iFreeListHead = iIndex;
            else
                Manager::HandleEntries[Manager::iFreeListTail].SetNextFreeEntry(iIndex);
            entry.SetNextFreeEntry(iIndex);
            Manager::iFreeListTail = iIndex;
        }
        aHandle.SetBitwiseNull();
    }
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (!aHandle.IsBitwiseNull()) {
        unsigned int iIndex = aHandle.QIndex();
        unsigned int iAge = aHandle.QAge();
        EntryType &entry = Manager::HandleEntries[iIndex];
        // The reference is taken first: only then can the entry not change any more.
        spSmartPointerOut = static_cast<T *>(static_cast<BSHandleRefObject *>(entry.spPointer));
        if (!entry.IsValid(iAge) || spSmartPointerOut->QHandleEntryIndex() != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(H &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (!aHandle.IsBitwiseNull()) {
        unsigned int iIndex = aHandle.QIndex();
        unsigned int iAge = aHandle.QAge();
        EntryType &entry = Manager::HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(static_cast<BSHandleRefObject *>(entry.spPointer));
        if (!entry.IsValid(iAge) || spSmartPointerOut->QHandleEntryIndex() != iIndex) {
            aHandle.SetBitwiseNull();
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::IsValid(const H &aHandle) {
    bool bValid = false;
    unsigned int iIndex = aHandle.QIndex();
    const EntryType &entry = Manager::HandleEntries[iIndex];
    if (entry.IsValid(aHandle.QAge()))
        bValid = entry.spPointer->QHandleEntryIndex() == iIndex;
    return bValid;
}

template <class T, class Manager>
typename BSPointerHandleManagerInterface<T, Manager>::H BSPointerHandleManagerInterface<T, Manager>::GetHandle(T *apPtr) {
    if (apPtr && apPtr->QRefCount() == 0)
        return H(GenericHandleType::hNull);
    return CreateHandle(apPtr);
}

template <class T, class Manager>
typename BSPointerHandleManagerInterface<T, Manager>::H BSPointerHandleManagerInterface<T, Manager>::GetCurrentHandle(const T *apPtr) {
    H hHandle;
    if (apPtr && apPtr->IsHandleValid()) {
        unsigned int iIndex = apPtr->QHandleEntryIndex();
        const EntryType &entry = Manager::HandleEntries[iIndex];
        hHandle.Set(iIndex, entry.QAge());
        BSASSERT(560, entry.QAge() == hHandle.QAge(),
                 "BSPointerHandleManagerInterface::GetCurrentHandle - Handle already exists but has wrong age!");
    }
    return hHandle;
}

template <class GenericHandle>
volatile unsigned int BSPointerHandleManager<GenericHandle>::iFreeListHead = BSPH_END_OF_LIST;

template <class GenericHandle>
volatile unsigned int BSPointerHandleManager<GenericHandle>::iFreeListTail = BSPH_END_OF_LIST;

template <class GenericHandle>
BSReadWriteLock BSPointerHandleManager<GenericHandle>::HandleManagerLock;

template <class GenericHandle>
typename BSPointerHandleManager<GenericHandle>::Entry BSPointerHandleManager<GenericHandle>::HandleEntries[uiNUMENTRIES];

template <class T, class GenericHandle>
bool operator==(BSPointerHandle<T, GenericHandle> ahHandle, T *apPtr) {
    if (apPtr)
        return BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(apPtr) == ahHandle;
    return ahHandle == GenericHandle::hNull;
}
