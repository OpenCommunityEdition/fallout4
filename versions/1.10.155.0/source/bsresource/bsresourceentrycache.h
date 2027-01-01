#pragma once
#include "bscore/bscoremath.h"
#include "bsresource/bsresourceconstants.h"

class BSSafeSleep;
namespace BSResource { struct DAP; struct ID; template <class T, class U> class Entry; }

namespace BSResource {

struct DAP {
    static void * Allocate(unsigned int auiSize);
    static void Deallocate(void * apPtr);
};

enum EntryCacheTryReleaseResult {
    ECTRR_SUCCESS,
    ECTRR_NO_LOCK,
    ECTRR_NO_RELEASE,
    ECTRR_NOT_FOUND,
};

template <class T, class U, class V, int W>
struct EntryCacheTraits {
    typedef BSResource::Entry<T, U> EntryType;
    typedef BSResource::DAP AllocPol;
    typedef T RDataType;
};

template <class T>
class REntryCache {
    // TODO typedef BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> EntryType
public:
    typedef BSResource::DAP AllocPol;
    // TODO typedef DEPENDENT RDataType
    // TODO typedef BSTObjectArena<BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> *, BSTObjectArenaScrapAlloc, 128> ArenaType
    // TODO NoOpFunctor: void NoOpFunctor(const BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> &)
    // TODO QTombstone: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * QTombstone()
private:
    void AcquireReadCtrl(BSSafeSleep & arSleeper);
    bool TryAcquireReadCtrl();
    void ReleaseReadCtrl();
    bool TryAcquireWriteOrResetCtrl(BSSafeSleep & arSleeper);
    bool TryAcquireWriteOrResetCtrl();
    void AcquireWriteCtrl(BSSafeSleep & arSleeper);
    void ReleaseWriteCtrl();
    // TODO AcquireIfAvailImpl: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfAvailImpl(const BSResource::ID &)
    // TODO AcquireIfAvailOrBusyImpl: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfAvailOrBusyImpl(const BSResource::ID &)
    // TODO AcquireIfExistImpl: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfExistImpl(const BSResource::ID &)
    BSResource::ResourceState PollStateImpl(const BSResource::ID & arID) const;
public:
    REntryCache();
    ~REntryCache();
    unsigned int QSize() const;
    // TODO Acquire: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * Acquire(const BSResource::ID &)
    // TODO AcquireIfAvail: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfAvail(const BSResource::ID &)
    // TODO AcquireIfAvailOrBusy: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfAvailOrBusy(const BSResource::ID &)
    // TODO AcquireIfExist: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireIfExist(const BSResource::ID &)
    // TODO AcquireFresh: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * AcquireFresh(const BSResource::ID &)
    // TODO Remove: void Remove(const BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> *)
    void Remove(const BSResource::ID & apEntry);
    BSResource::ResourceState PollState(const BSResource::ID & arID);
    void Clear();
    // TODO Create: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * Create(const BSResource::ID &, unsigned int)
    // TODO Create: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * Create(const BSResource::ID &)
    // TODO Destroy: void Destroy(BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> *)
    // TODO Search: BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> ** Search(const BSResource::ID &, const BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> * const)
    // TODO AddToFreshTable: void AddToFreshTable(BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> **, unsigned int, BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs> *)
private:
    void RemoveTombstones();
    static const unsigned int COUNT_MASK;
    static const unsigned int WRITE_MARK;
    // TODO ppTable: its type differs between instantiations, such as ?
    BSTAtomicValue<volatile unsigned int> Ctrl;
    unsigned int TableSize;
    unsigned int TombstoneCount;
    unsigned int Active;
    unsigned int MaxActive;
    unsigned int Misses;
};

}  // namespace BSResource
