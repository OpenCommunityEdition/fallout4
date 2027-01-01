#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>
#include <stddef.h>
#include <cstring>
#include <windows.h>
#include "MemoryManager.h"
#include <stdarg.h>
#include "BSTArray.h"

// @f4 0x142114640
// BSScaleformFileOpener::BSScaleformFileOpener   bsscaleformfileopener.cpp:139
namespace f4m_142114650 {
extern "C" void* DAT_142d274a0;
extern "C" void* DAT_142eb9710;
extern "C" uint32_t GFx_Compile_with_SF_BUILD_DEBUG;

struct Cls_142114650 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Cls_142114650* BSScaleformFileOpener_ctor(Cls_142114650* self)
{
    void* vt1 = &DAT_142d274a0;
    void* vt2 = &DAT_142eb9710;
    self->unk10 = 0xc;
    self->vtable = vt1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    GFx_Compile_with_SF_BUILD_DEBUG = 0;
    self->vtable = vt2;
    return self;
}
}   // namespace f4m_142114650

// @f4 0x142114a90
// BSScaleformFileOpener::InitSDM   bsscaleformfileopener.cpp:205
namespace f4m_142114aa0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_142114aa0
{
    explicit ScopedMemoryContext_142114aa0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_142114aa0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace ScaleformFile { struct DBTraits; }

extern BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;   // EntryDB<DBTraits>::pinstance
extern char DAT_146577f80[0x108];                                    // cBuffer
extern unsigned int DAT_146577f5c;
extern unsigned int DAT_146577f6c;

class BSScaleformFileOpener
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x142114aa0
void BSScaleformFileOpener::InitSDM()
{
    ScopedMemoryContext_142114aa0 memoryContext(0x44);
    BSResource::Location* proot = 0;
    BSResource::GetLocationRoot(proot, false);
    if (!DAT_146577f78)
        DAT_146577f78 = new (DAT_146577f80) BSResource::EntryDB<ScaleformFile::DBTraits>();
    DAT_146577f78->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_146577f5c, DAT_146577f78);
    BSResource::RegisterDBForExtension(DAT_146577f6c, DAT_146577f78);
}
}   // namespace f4m_142114aa0

// @f4 0x142114b90
// BSScaleformFileOpener::KillSDM   bsscaleformfileopener.cpp:225
namespace f4m_142114ba0 {
// Extension ids registered for the Scaleform file database.
extern uint32_t DAT_146577f6c;
extern uint32_t DAT_146577f5c;
// The Scaleform file database instance.
extern uint8_t* DAT_146577f78;

struct IEntryDB;

bool BSResource_UnregisterDBExtension(uint32_t extensionId, IEntryDB*& removedDatabase);
void BSResource_EntryBucketQueue_Process(void* bucketQueue, uint8_t** releaseContext);

struct AllocationContextScope
{
    uint32_t previous;
    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Unregisters the Scaleform file database and flushes its pending entry queue.
void BSScaleformFileOpener_KillSDM()
{
    IEntryDB* removedDatabase;
    BSResource_UnregisterDBExtension(DAT_146577f6c, removedDatabase);
    BSResource_UnregisterDBExtension(DAT_146577f5c, removedDatabase);

    AllocationContextScope scope;
    scope.Enter(0x43);
    uint8_t* database = DAT_146577f78 + 0x100;
    void* bucketQueue = database + 0x880;
    for (size_t pass = 2; pass != 0; --pass)
        BSResource_EntryBucketQueue_Process(bucketQueue, &database);
    scope.Leave();
}
}   // namespace f4m_142114ba0

// @f4 0x142114c30
// BSScaleformFileOpener::ExistsIn   bsscaleformfileopener.cpp:199
namespace f4m_142114c40 {
extern uint64_t DAT_146577f78;
extern void BSResource_IEntryDB_ExistsIn(uint64_t, uint64_t);
extern uint64_t BSResource_ID_ctor(uint64_t, uint64_t);

void BSScaleformFileOpener_ExistsIn(uint64_t argument1)
{
  uint64_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  value1 = DAT_146577f78;
  value2 = BSResource_ID_ctor((uint64_t)(buffer18), (uint64_t)(argument1));
  BSResource_IEntryDB_ExistsIn((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_142114c40

// @f4 0x142114cb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:415
namespace f4m_142114cc0 {
namespace BSResource {

struct FileID_142114cc0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_142114cc0 : public FileID_142114cc0 {
    uint32_t uiDir;
};

struct Entry_142114cc0 {
    ID_142114cc0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_142114cc0 {
    volatile long v;
    explicit VolInt_142114cc0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1438676c0;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_142114cc0* BSResource_REntryCache_Create(void* self, const BSResource::ID_142114cc0& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_142114cc0** BSResource_REntryCache_Search(void* self, const BSResource::ID_142114cc0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_142114cc0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_142114cc0 {
    volatile long lock;
    uint32_t pad04;
    Entry_142114cc0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_142114cc0 expected(cur);
        VolInt_142114cc0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_142114cc0 exp2(cur);
            VolInt_142114cc0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_142114cc0 desired((long)0x80000000);
        VolInt_142114cc0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_142114cc0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_142114cc0** table, uint32_t cap, Entry_142114cc0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_142114cc0* Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry_142114cc0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x142114cc0
Entry_142114cc0* REntryCache_142114cc0::Acquire(const ID_142114cc0& arID, void (&arFunctor)(const Entry_142114cc0&)) {
    Entry_142114cc0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_142114cc0** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1438676c0);
        if (ppSlot) {
            Entry_142114cc0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_142114cc0*)&DAT_1438676c0);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_142114cc0** newTable = (Entry_142114cc0**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_142114cc0* e = pTable[i];
                if (e && e != (Entry_142114cc0*)&DAT_1438676c0) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_142114cc0* e = (Entry_142114cc0*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_142114cc0), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_142114cc0

// @f4 0x142115040
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:415
namespace f4m_142115050 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

namespace ScaleformFile { struct FileData; struct DBTraits {}; }


namespace anon_142115050 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor(BSResource::EntryBase* apThis, const BSResource::ID& arID);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_142115050::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;
    void RemoveTombstones();

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_142115050;

extern "C" CacheTraits_142115050::TEntry DAT_1438676c0;

namespace anon_142115050 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_142115050::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_142115050::TEntry** appTable, uint32_t auiTableSize, CacheTraits_142115050::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_142115050> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x142115050
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1438676c0);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1438676c0);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        RemoveTombstones();
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1438676c0) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_142115050
}   // namespace f4m_142115050

// @f4 0x142115560
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:547
namespace f4m_142115570 {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_2(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x142115570
bool BSTIntrusiveRBTree_RebalanceAfterRemove(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirLR>(arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_2(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_142115570

// @f4 0x1421156a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:547
namespace f4m_1421156b0 {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_2(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x1421156b0
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirRL>(arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_2(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_1421156b0

// @f4 0x142115f10
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile   bstlocklessqueue.h:386
namespace f4m_142115f20 {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile
namespace BSResource {
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Data, class Args>
class Entry;
template <class E, class DB>
class RHandleType;
template <class Handle, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        StreamRequest() {
            KeyHigh = ~0ULL;
            KeyLow = ~0ULL;
            pLeft = 0;
            pRight = 0;
            ppRoot = 0;
            ParentAndBlack = 0;
            ppTableSlot = 0;
            pEntry = 0;
        }
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};
}  // namespace BSResource
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142115f20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest, 4, 0>,
    BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest,
    2,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_142115f20

// @f4 0x142116350
// BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_142116360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor_2(void*);

void* EntryDBTraits_CArgs_ctor(Object* apArg1)
{
    BSFixedString_ctor_2(apArg1);
    BSFixedString_ctor_2(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_142116360

// @f4 0x1421164d0
// ScaleformFile::MemoryFile::MemoryFile   bsscaleformfileopener.cpp:128
namespace f4m_1421164e0 {
extern "C" {
char* BSFixedString_QString(void* str);
void Scaleform_MemoryFile_ctor(void* self, const char* name, const unsigned char* data, int size);
extern char DAT_142eb9778;
}

struct EntryInfo
{
    int count;
    int reserved;
    char name[8];
    unsigned char data[1];
};

struct HandleNode
{
    char pad[0x20];
    EntryInfo* info;
};

struct Handle
{
    HandleNode* node;
};

struct MemoryFile
{
    void* vptr;
    char base[0x28];
    HandleNode* handle;
};

MemoryFile* ScaleformFile_MemoryFile_ctor(MemoryFile* self, Handle* arHandle)
{
    HandleNode* node = arHandle->node;
    EntryInfo* info = node->info;
    const unsigned char* data;
    if (info->count != 0)
        data = (const unsigned char*)info + 0x10;
    else
        data = 0;
    char* name = BSFixedString_QString(info->name);
    Scaleform_MemoryFile_ctor(self, name, data, node->info->count);
    self->vptr = &DAT_142eb9778;
    HandleNode* moved = arHandle->node;
    arHandle->node = 0;
    self->handle = moved;
    return self;
}
}   // namespace f4m_1421164e0

// @f4 0x142116ab0
// ScaleformFile::FileData::operator new   bsscaleformfileopener.cpp:47
namespace f4m_142116ac0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void ScaleformFile_FileData_op_new(int64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)(argument1 + (uint64_t)argument2), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_142116ac0

// @f4 0x142116e40
// BSScaleformFileOpener::`scalar deleting destructor'
namespace f4m_142116e50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* BSScaleformFileOpener_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116e50

// @f4 0x142116f40
// ScaleformFile::FileData::`scalar deleting destructor'
namespace f4m_142116f50 {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedString_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* ScaleformFile_FileData_scalar_deleting_destructor(OwnerBlock* owner, int flags)
{
    BSFixedString_dtor(&owner->body);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, 0);
    }
    return owner;
}
}   // namespace f4m_142116f50

// @f4 0x142116fa0
// Scaleform::GFx::FileOpener::`scalar deleting destructor'
namespace f4m_142116fb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_FileOpener_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142116fb0

// @f4 0x142116ff0
// Scaleform::GFx::FileOpenerBase::`scalar deleting destructor'
namespace f4m_142117000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_FileOpenerBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142117000

// @f4 0x142117220
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:296
namespace f4m_142117230 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1438676c0;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1438676c0);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1438676c0 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_142117230

// @f4 0x142117850
// BSTObjectArena<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Cle   bstobjectarena.h:346
namespace f4m_142117860 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_142117860

// @f4 0x142117f20
// ScaleformFile::DBTraits::Destroy   bsscaleformfileopener.cpp:107
namespace f4m_142117f30 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern uint64_t ScaleformFile_FileData_QEmptyFileData(void);

void ScaleformFile_DBTraits_Destroy(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = *argument1;
  *argument1 = 0;
  value2 = ScaleformFile_FileData_QEmptyFileData();
  if (value1 == value2) {
    return;
  }
  if (value1 != 0) {
    BSFixedString_dtor((uint64_t)(value1 + 8));
  }
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace f4m_142117f30

// @f4 0x142118f60
// ScaleformFile::FileData::QEmptyFileData   bsscaleformfileopener.cpp:44
namespace f4m_142118f70 {
extern int DAT_1458d4178;
extern int DAT_146577f40;
extern int DAT_146577f50;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_146577f48[];
void BSFixedString_ctor(void*, void*);
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty();
void QEmptyFileData_2_destroy_instance();

void* ScaleformFile_FileData_QEmptyFileData()
{
    if ((DAT_146577f50 & 1) == 0)
    {
        DAT_146577f50 = DAT_146577f50 | 1;
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        DAT_146577f40 = 0;
        BSFixedString_ctor_3(DAT_146577f48, DAT_1458d4170);
        atexit_f(QEmptyFileData_2_destroy_instance);
    }
    return &DAT_146577f40;
}
}   // namespace f4m_142118f70

// @f4 0x1421192a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_1421192b0 {
extern "C" {
extern char FUN_1438676c0;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall ScaleformFile_DBTraits_IsReleasable(void* entry, void* data);
void* __fastcall ScaleformFile_FileData_QEmptyFileData();
void __fastcall BSFixedString_dtor(void* str);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1421192b0 {
    volatile long v;
    explicit VolInt_1421192b0(long x) : v(x) {}
};

struct Entry_1421192b0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1421192b0 uiState;
    uint8_t pad10[0x10];
    void* pData;
};

struct Queue_1421192b0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1421192b0 {
    uint8_t pad00[0x80];
    VolInt_1421192b0 kLock;
    uint32_t pad84;
    Entry_1421192b0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue_1421192b0 aQueues[0x2];

    void ReleaseEntry(Entry_1421192b0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1421192b0
void EntryDBBase_1421192b0::ReleaseEntry(Entry_1421192b0* apEntry, uint32_t auiSlot) {
    VolInt_1421192b0 desired((long)0x80000000);
    VolInt_1421192b0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (ScaleformFile_DBTraits_IsReleasable(apEntry, &apEntry->pData)) {
            VolInt_1421192b0 des2((long)0x70000000);
            VolInt_1421192b0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1421192b0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1421192b0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1421192b0*>(&FUN_1438676c0);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_1421192b0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        void* pData = apEntry->pData;
        apEntry->pData = 0;
        if (pData != ScaleformFile_FileData_QEmptyFileData()) {
            if (pData) {
                BSFixedString_dtor(static_cast<uint8_t*>(pData) + 8);
            }
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, pData, false);
        }
        BSResource_EntryBase_dtor(apEntry);
        if (FUN_1438cce00 != 2) {
            MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
        }
        MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
    } else {
        BSResource_EntryQueue_Push(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1421192b0

// @f4 0x142119860
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:881
namespace f4m_142119870 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1438676c0;

struct _142119870_Entry {
    uint32_t hash;
};

struct BSTScatterTable_142119870 {
    uint64_t f00;
    _142119870_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _142119870_Page {
    _142119870_Entry* items[128];
    _142119870_Page* next;
};

struct _142119870_Iter {
    _142119870_Entry** cur;
    _142119870_Page* page;

    _142119870_Iter(_142119870_Entry** c, _142119870_Page* p) : cur(c), page(p) {}
    bool operator!=(const _142119870_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _142119870_Alloc {
    uint64_t unk00;
    _142119870_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _142119870_ChunkQueue {
    _142119870_Alloc alloc;
    _142119870_Page* head;
    _142119870_Page** tailNext;
    _142119870_Page* tail;
    _142119870_Page* freeList;
    _142119870_Entry** tailEnd;
    _142119870_Entry** headPtr;
    uint32_t count;

    _142119870_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_142119870_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _142119870_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _142119870_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_142119870_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_142119870_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_142119870_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _142119870_Entry** EndPtr() const {
        _142119870_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _142119870_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _142119870_Iter(EndPtr(), NULL)
            : _142119870_Iter(head ? headPtr : NULL, head);
    }

    _142119870_Iter End() const {
        return _142119870_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: PC_PDB_2019 0x142119870
void BSTScatterTable_142119870::RehashClearTombstones() {
    if (count != 0) {
        _142119870_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _142119870_Entry* const* slot = &buckets[i];
            _142119870_Entry* e = *slot;
            if (e && e != (_142119870_Entry*)&DAT_1438676c0) {
                _142119870_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _142119870_Iter it = queue.Begin();
        _142119870_Iter end = queue.End();
        while (it != end) {
            _142119870_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _142119870_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_142119870

// @f4 0x142119ae0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:478
namespace f4m_142119af0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace f4m_142119af0

// @f4 0x14211a1d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:814
namespace f4m_14211a1e0 {
namespace BSResource {

struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    uint64_t FileID() const {
        return (static_cast<uint64_t>(ext) << 32) | file;
    }

    bool operator==(const ID& rhs) const {
        return (FileID() == rhs.FileID()) & (dir == rhs.dir);
    }
};

struct CacheEntry {
    ID id;
};

struct EntryCache {
    uint64_t reserved00;
    CacheEntry** entries;
    uint32_t capacity;

    CacheEntry** BSResource_REntryCache_Search(const ID& arID, const CacheEntry* const apTombstone) const;
};

CacheEntry** EntryCache::BSResource_REntryCache_Search(const ID& arID, const CacheEntry* const apTombstone) const
{
    CacheEntry** result = 0;
    uint32_t remaining = capacity;
    uint32_t mask = remaining - 1;
    uint32_t index = arID.file & mask;
    do {
        CacheEntry** slot = &entries[index];
        CacheEntry* entry = *slot;
        if (!entry) {
            if (!result) {
                result = slot;
            }
            remaining = 1;
        } else if (entry == apTombstone) {
            if (!result) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else if (entry->id == arID) {
            result = slot;
            remaining = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining != 0);
    return result;
}

}
}   // namespace f4m_14211a1e0

// @f4 0x142b15b50
// ScaleformFile::`dynamic initializer for 'GFXExt''   bsscaleformfileopener.cpp:135
namespace f4m_142b15b60 {
extern unsigned char GFXExt_f[];
void BSResource_ID_ctor(void*, const char*);

void ScaleformFile_init_GFXExt()
{
    BSResource_ID_ctor(GFXExt_f, ".gfx");
}
}   // namespace f4m_142b15b60

// @f4 0x142b15b70
// ScaleformFile::`dynamic initializer for 'SWFExt''   bsscaleformfileopener.cpp:134
namespace f4m_142b15b80 {
struct FixedString;
extern FixedString SWFExt_f;

FixedString* BSResource_ID_ctor(FixedString* string, const char* text);

void ScaleformFile_init_SWFExt()
{
    BSResource_ID_ctor(&SWFExt_f, ".swf");
}
}   // namespace f4m_142b15b80

// @f4 0x142c01560
// `ScaleformFile::FileData::QEmptyFileData'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142c01570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577f48;
void BSFixedString_dtor(void *object);

void QEmptyFileData_2_destroy_instance() { BSFixedString_dtor(&DAT_146577f48); }
}   // namespace f4m_142c01570
