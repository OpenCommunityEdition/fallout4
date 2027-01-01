#pragma once
#include <emmintrin.h>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bssafesleep.h"
#include "bscore/bstobjectarena.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsresource\\BSResourceEntryCache.h"

namespace BSResource {

// Where the tables of the caches are allocated.
struct DAP {
    static void *Allocate(unsigned int auiSize);
    static void Deallocate(void *apPtr);
};

enum EntryCacheTryReleaseResult {
    ECTRR_SUCCESS,
    ECTRR_NO_LOCK,
    ECTRR_NO_RELEASE,
    ECTRR_NOT_FOUND
};

template <class T, class Args, class AllocPolicy, int INITIAL_SIZE>
struct EntryCacheTraits {
    typedef Entry<T, Args> EntryType;
    typedef AllocPolicy AllocPol;
    typedef T RDataType;

    static const unsigned int InitialSizeC = INITIAL_SIZE;
};

// The entries of a database by their names: a hash table with open addressing. Ctrl is its lock: the number of readers, or WRITE_MARK.
// A removed entry leaves a tombstone, which a search steps over.
template <class Traits>
class REntryCache {
    typedef typename Traits::EntryType EntryType;

public:
    typedef typename Traits::AllocPol AllocPol;
    typedef typename Traits::RDataType RDataType;
    typedef BSTObjectArena<EntryType *, BSTObjectArenaScrapAlloc, 128> ArenaType;

private:
    static void NoOpFunctor(const EntryType &) {}

    static EntryType *QTombstone() {
        static unsigned char deadbeef[] = {0xde, 0xad, 0xbe, 0xef};
        return reinterpret_cast<EntryType *>(deadbeef);
    }

    void AcquireReadCtrl(BSSafeSleep &arSleeper) {
        unsigned int oldCount = Ctrl.Get() & COUNT_MASK;
        for (;;) {
            unsigned int uiSeen = Ctrl.CAS(oldCount, oldCount + 1);
            if (uiSeen == oldCount)
                break;
            if (uiSeen & WRITE_MARK) {
                arSleeper.Sleep();
                oldCount = Ctrl.Get() & COUNT_MASK;
            } else {
                oldCount = uiSeen & COUNT_MASK;
            }
        }
    }

    bool TryAcquireReadCtrl() {
        unsigned int uiExpect = Ctrl.Get() & COUNT_MASK;
        return Ctrl.CAS(uiExpect, uiExpect + 1) == uiExpect;
    }

    void ReleaseReadCtrl() {
        BSASSERT(118, Ctrl.Get() != 0 && Ctrl.Get() <= COUNT_MASK, "Bad control count.");
        --Ctrl;
    }

    // For the only reader: makes it the writer. If there are others it is no reader any more either.
    bool TryAcquireWriteOrResetCtrl() {
        BSASSERT(132, Ctrl.Get() != 0, "Bad control count.");
        bool bResult = Ctrl.CAS(1, WRITE_MARK) == 1;
        if (!bResult)
            --Ctrl;
        else
            _mm_mfence();
        return bResult;
    }

    bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
        bool bResult = TryAcquireWriteOrResetCtrl();
        if (!bResult)
            arSleeper.Sleep();
        return bResult;
    }

    void AcquireWriteCtrl(BSSafeSleep &arSleeper) {
        while (Ctrl.CAS(0, WRITE_MARK) != 0)
            arSleeper.Sleep();
        _mm_mfence();
    }

    void ReleaseWriteCtrl() {
        BSASSERT(177, Ctrl.Get() == WRITE_MARK, "Bad control value.");
        _mm_mfence();
        Ctrl.AtomicSet(0);
    }

    template <class FunctorType>
    void ForEachImpl(const FunctorType &arFunctor) const;
    EntryType *AcquireIfAvailImpl(const ID &arID) const;
    EntryType *AcquireIfAvailOrBusyImpl(const ID &arID) const;
    EntryType *AcquireIfExistImpl(const ID &arID) const;
    ResourceState PollStateImpl(const ID &arID) const;

public:
    REntryCache();
    ~REntryCache();

    unsigned int QSize() const { return Active; }

    template <class FunctorType>
    void ForEach(const FunctorType &arFunctor);

    // The entry with a reference for the caller. If there is none yet it is made, and arFunctor is called with it.
    template <class FunctorType>
    EntryType *Acquire(const ID &arID, const FunctorType &arFunctor);
    EntryType *Acquire(const ID &arID) { return Acquire(arID, NoOpFunctor); }
    EntryType *AcquireIfAvail(const ID &arID);
    EntryType *AcquireIfAvailOrBusy(const ID &arID);
    EntryType *AcquireIfExist(const ID &arID);
    // Puts a new entry, which its maker fills, into the place of the name.
    EntryType *AcquireFresh(const ID &arID);

    template <class FunctorType>
    EntryCacheTryReleaseResult TryRelease(EntryType *apEntry, const FunctorType &arIsReleasable, bool abWaitLock);
    void Remove(const EntryType *apEntry);
    void Remove(const ID &arID);
    ResourceState PollState(const ID &arID);
    void Clear();

    EntryType *Create(const ID &arID) { return new EntryType(arID); }
    EntryType *Create(const ID &arID, unsigned int auiInitialCtrl) { return new EntryType(arID, auiInitialCtrl); }
    void Destroy(EntryType *apEntry) { delete apEntry; }

private:
    EntryType **Search(const ID &arID, const EntryType *const apTombstone) const;
    static void AddToFreshTable(EntryType **appTable, unsigned int aTableSize, EntryType *apEntry);
    void RemoveTombstones();

    static const unsigned int COUNT_MASK = 0x7fffffff;
    static const unsigned int WRITE_MARK = 0x80000000;

    BSTAtomicValue<volatile unsigned int> Ctrl;
    EntryType **ppTable;
    unsigned int TableSize;
    unsigned int TombstoneCount;
    unsigned int Active;
    unsigned int MaxActive;
    unsigned int Misses;
};

template <class Traits>
template <class FunctorType>
void REntryCache<Traits>::ForEachImpl(const FunctorType &arFunctor) const {
    for (unsigned int i = 0; i < TableSize; ++i) {
        if (ppTable[i] && ppTable[i] != QTombstone() && ppTable[i]->ReplicateIfAvailable())
            arFunctor(ppTable[i]->QNameID(), ppTable[i]);
    }
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfAvailImpl(const ID &arID) const {
    EntryType *presult = 0;
    EntryType **ppresult = Search(arID, QTombstone());
    if (ppresult) {
        EntryType *pentry = *ppresult;
        if (pentry && pentry != QTombstone() && pentry->NameID == arID)
            presult = pentry->ReplicateIfAvailable();
    }
    return presult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfAvailOrBusyImpl(const ID &arID) const {
    EntryType *presult = 0;
    EntryType **ppresult = Search(arID, QTombstone());
    if (ppresult) {
        EntryType *pentry = *ppresult;
        if (pentry && pentry != QTombstone() && pentry->NameID == arID)
            presult = pentry->ReplicateIfAvailableOrBusy();
    }
    return presult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfExistImpl(const ID &arID) const {
    EntryType *presult = 0;
    EntryType **ppresult = Search(arID, QTombstone());
    if (ppresult) {
        EntryType *pentry = *ppresult;
        if (pentry && pentry != QTombstone() && pentry->NameID == arID) {
            presult = pentry->Replicate();
            _mm_mfence();
        }
    }
    return presult;
}

template <class Traits>
ResourceState REntryCache<Traits>::PollStateImpl(const ID &arID) const {
    ResourceState eresult = RS_NOT_SEEN;
    EntryType **ppresult = Search(arID, QTombstone());
    if (ppresult) {
        EntryType *pentry = *ppresult;
        if (pentry && pentry != QTombstone() && pentry->NameID == arID)
            eresult = static_cast<ResourceState>(pentry->QCtrl() & RS_MASK);
    }
    return eresult;
}

template <class Traits>
REntryCache<Traits>::REntryCache() :
    Ctrl(0),
    ppTable(static_cast<EntryType **>(AllocPol::Allocate(Traits::InitialSizeC *sizeof(EntryType *)))),
    TableSize(Traits::InitialSizeC),
    TombstoneCount(0),
    Active(0),
    MaxActive(16),
    Misses(0) {
    BSASSERT(342, ppTable, "Failed to allocate table.");
    memset(ppTable, 0, Traits::InitialSizeC *sizeof(EntryType *));
}

template <class Traits>
REntryCache<Traits>::~REntryCache() {
    Clear();
    AllocPol::Deallocate(ppTable);
}

template <class Traits>
template <class FunctorType>
void REntryCache<Traits>::ForEach(const FunctorType &arFunctor) {
    BSSafeSleep sleeper;
    AcquireReadCtrl(sleeper);
    ForEachImpl(arFunctor);
    ReleaseReadCtrl();
}

template <class Traits>
template <class FunctorType>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::Acquire(const ID &arID, const FunctorType &arFunctor) {
    EntryType *presult = 0;
    BSSafeSleep sleeper;
    do {
        AcquireReadCtrl(sleeper);
        EntryType **ppresult = Search(arID, QTombstone());
        if (ppresult) {
            EntryType *pentry = *ppresult;
            unsigned int uiistombstone = pentry == QTombstone();
            if (uiistombstone || !pentry) {
                if (Active + 1 < MaxActive) {
                    if (TryAcquireWriteOrResetCtrl(sleeper)) {
                        presult = Create(arID);
                        arFunctor(*presult);
                        if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                            RemoveTombstones();
                            AddToFreshTable(ppTable, TableSize, presult);
                        } else {
                            *ppresult = presult;
                            BSASSERT(453, TombstoneCount != 0 || uiistombstone == 0, "Tombstone count corrupted.");
                            TombstoneCount -= uiistombstone;
                        }
                        ++Active;
                        ++Misses;
                        ReleaseWriteCtrl();
                    }
                } else {
                    ppresult = 0;
                }
            } else {
                presult = pentry->Replicate();
                _mm_mfence();
                ReleaseReadCtrl();
            }
        }

        if (!ppresult) {
            if (TryAcquireWriteOrResetCtrl(sleeper)) {
                unsigned int uioldSize = TableSize;
                unsigned int uinewSize = uioldSize + uioldSize;
                EntryType **ppnewTable = static_cast<EntryType **>(AllocPol::Allocate(uinewSize * sizeof(EntryType *)));
                memset(ppnewTable, 0, uinewSize * sizeof(EntryType *));
                for (unsigned int ui = 0; ui < TableSize; ++ui) {
                    if (ppTable[ui] && ppTable[ui] != QTombstone())
                        AddToFreshTable(ppnewTable, uinewSize, ppTable[ui]);
                }
                presult = Create(arID);
                arFunctor(*presult);
                AddToFreshTable(ppnewTable, uinewSize, presult);
                AllocPol::Deallocate(ppTable);
                ppTable = ppnewTable;
                TableSize = uinewSize;
                unsigned int uinewMax = uinewSize * 2 / 3;
                MaxActive = uinewMax < 16 ? 16 : uinewMax;
                ++Active;
                ++Misses;
                TombstoneCount = 0;
                ReleaseWriteCtrl();
            }
        }
    } while (!presult);
    return presult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfAvail(const ID &arID) {
    BSSafeSleep sleeper;
    AcquireReadCtrl(sleeper);
    EntryType *pResult = AcquireIfAvailImpl(arID);
    ReleaseReadCtrl();
    return pResult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfAvailOrBusy(const ID &arID) {
    BSSafeSleep sleeper;
    AcquireReadCtrl(sleeper);
    EntryType *pResult = AcquireIfAvailOrBusyImpl(arID);
    ReleaseReadCtrl();
    return pResult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireIfExist(const ID &arID) {
    BSSafeSleep sleeper;
    AcquireReadCtrl(sleeper);
    EntryType *pResult = AcquireIfExistImpl(arID);
    ReleaseReadCtrl();
    return pResult;
}

template <class Traits>
typename REntryCache<Traits>::EntryType *REntryCache<Traits>::AcquireFresh(const ID &arID) {
    EntryType *presult = 0;
    BSSafeSleep sleeper;
    do {
        AcquireReadCtrl(sleeper);
        EntryType **ppresult = Search(arID, QTombstone());
        if (ppresult) {
            EntryType *pentry = *ppresult;
            unsigned int uiistombstone = pentry == QTombstone();
            if (TryAcquireWriteOrResetCtrl(sleeper)) {
                presult = Create(arID, static_cast<unsigned int>(RS_DATA_LOCKED) | RS_LOADING);
                *ppresult = presult;
                BSASSERT(593, TombstoneCount != 0 || uiistombstone == 0, "Tombstone count corrupted.");
                TombstoneCount -= uiistombstone;
                if (uiistombstone || !pentry)
                    ++Active;
                ReleaseWriteCtrl();
            }
        } else {
            if (TryAcquireWriteOrResetCtrl(sleeper)) {
                unsigned int uioldSize = TableSize;
                unsigned int uinewSize = uioldSize + uioldSize;
                EntryType **ppnewTable = static_cast<EntryType **>(AllocPol::Allocate(uinewSize * sizeof(EntryType *)));
                memset(ppnewTable, 0, uinewSize * sizeof(EntryType *));
                for (unsigned int ui = 0; ui < TableSize; ++ui) {
                    if (ppTable[ui] && ppTable[ui] != QTombstone())
                        AddToFreshTable(ppnewTable, uinewSize, ppTable[ui]);
                }
                presult = Create(arID, static_cast<unsigned int>(RS_DATA_LOCKED) | RS_LOADING);
                AddToFreshTable(ppnewTable, uinewSize, presult);
                AllocPol::Deallocate(ppTable);
                ppTable = ppnewTable;
                TableSize = uinewSize;
                ++Active;
                ++Misses;
                TombstoneCount = 0;
                ReleaseWriteCtrl();
            }
        }
    } while (!presult);
    return presult;
}

template <class Traits>
template <class FunctorType>
EntryCacheTryReleaseResult REntryCache<Traits>::TryRelease(EntryType *apEntry, const FunctorType &arIsReleasable, bool abWaitLock) {
    BSSafeSleep sleeper;
    EntryCacheTryReleaseResult eresult = ECTRR_NO_LOCK;
    do {
        if (Ctrl.CAS(0, WRITE_MARK) == 0) {
            _mm_mfence();
            eresult = ECTRR_NO_RELEASE;
            if (arIsReleasable(apEntry->QNameID(), apEntry->Data) &&
                apEntry->CASCtrl(RS_RELEASING, RS_DESTROYING) == RS_RELEASING) {
                unsigned int toexamine = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().QFile() & mask;
                eresult = ECTRR_NOT_FOUND;
                do {
                    if (ppTable[index] == apEntry) {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        eresult = ECTRR_SUCCESS;
                        break;
                    } else if (!ppTable[index]) {
                        toexamine = 1;
                    } else {
                        index = (index * 5 + 1) & mask;
                    }
                } while (--toexamine);
            }
            ReleaseWriteCtrl();
            abWaitLock = false;
        } else if (abWaitLock) {
            sleeper.Sleep();
        }
    } while (abWaitLock);
    return eresult;
}

template <class Traits>
void REntryCache<Traits>::Remove(const EntryType *apEntry) {
    BSSafeSleep sleeper;
    AcquireWriteCtrl(sleeper);
    EntryType **ppEntry = Search(apEntry->QNameID(), QTombstone());
    if (ppEntry && *ppEntry == apEntry) {
        *ppEntry = QTombstone();
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            RemoveTombstones();
    }
    ReleaseWriteCtrl();
}

template <class Traits>
ResourceState REntryCache<Traits>::PollState(const ID &arID) {
    BSSafeSleep sleeper;
    AcquireReadCtrl(sleeper);
    ResourceState eResult = PollStateImpl(arID);
    ReleaseReadCtrl();
    return eResult;
}

template <class Traits>
void REntryCache<Traits>::Clear() {
    BSSafeSleep sleeper;
    AcquireWriteCtrl(sleeper);
    for (unsigned int i = 0; i < TableSize; ++i)
        ppTable[i] = 0;
    TombstoneCount = 0;
    Active = 0;
    ReleaseWriteCtrl();
}

// The place of the entry with this name, or else the place where it can go; 0 if the table is full.
template <class Traits>
typename REntryCache<Traits>::EntryType **REntryCache<Traits>::Search(const ID &arID, const EntryType *const apTombstone) const {
    EntryType **ppresult = 0;
    unsigned int toexamine = TableSize;
    unsigned int mask = TableSize - 1;
    unsigned int index = arID.QFile() & mask;
    do {
        EntryType **ppentry = ppTable + index;
        if (!*ppentry) {
            if (!ppresult)
                ppresult = ppentry;
            toexamine = 1;
        } else if (*ppentry == apTombstone) {
            if (!ppresult)
                ppresult = ppentry;
            index = (index * 5 + 1) & mask;
        } else if ((*ppentry)->NameID == arID) {
            ppresult = ppentry;
            toexamine = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--toexamine);
    return ppresult;
}

template <class Traits>
void REntryCache<Traits>::AddToFreshTable(EntryType **appTable, unsigned int aTableSize, EntryType *apEntry) {
    unsigned int index = apEntry->NameID.QFile();
    unsigned int mask = aTableSize - 1;
    index &= mask;
    unsigned int toexamine = mask;
    do {
        if (!appTable[index]) {
            appTable[index] = apEntry;
            toexamine = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--toexamine);
}

template <class Traits>
void REntryCache<Traits>::RemoveTombstones() {
    if (Active) {
        ArenaType entries;
        for (unsigned int i = 0; i < TableSize; ++i) {
            if (ppTable[i] && ppTable[i] != QTombstone())
                entries.Add(ppTable[i]);
        }
        BSASSERT(897, entries.QSize() == Active, "Active count corrupted.");
        memset(ppTable, 0, TableSize * sizeof(EntryType *));
        TombstoneCount = 0;
        for (typename ArenaType::Iterator it = entries.Begin(); it != entries.End(); ++it)
            AddToFreshTable(ppTable, TableSize, *it);
    } else {
        memset(ppTable, 0, TableSize * sizeof(EntryType *));
        TombstoneCount = 0;
    }
}

}  // namespace BSResource
