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

// @f4 0x142114680
// BSScaleformFileOpener::~BSScaleformFileOpener   bsscaleformfileopener.cpp:143
namespace f4m_142114690 {
struct DispatchObject142114690 { const void* dispatch; };
extern const char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(DispatchObject142114690* self);

void BSScaleformFileOpener_dtor(DispatchObject142114690* self)
{
    self->dispatch = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_142114690

// @f4 0x1421146a0
// BSScaleformFileOpener::OpenFile   bsscaleformfileopener.cpp:152
namespace f4m_1421146b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, int, int, int);
};

extern __declspec(thread) int etMemContextS;

void BSScaleformFileOpener_OpenFile(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    int value = etMemContextS;
    etMemContextS = 0x43;
    apArg1->vf3(apArg2, 0, apArg3, apArg4);
    etMemContextS = value;
}
}   // namespace f4m_1421146b0

// @f4 0x142114700
// BSScaleformFileOpener::GetFileModifyTime   bsscaleformfileopener.cpp:158
namespace f4m_142114710 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int BSScaleformFileOpener_GetFileModifyTime();
};

int BGSActionData::BSScaleformFileOpener_GetFileModifyTime() {
    return 0;
}
}   // namespace f4m_142114710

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

// @f4 0x142114b40
// BSScaleformFileOpener::FlushReleases   bsscaleformfileopener.cpp:218
namespace f4m_142114b50 {
extern __declspec(thread) int etMemContextS;
extern void* DAT_146577f78;
void BSResource_EntryDB_FlushReleases(void*, int);

void BSScaleformFileOpener_FlushReleases(unsigned char apArg1)
{
    int value = etMemContextS;
    etMemContextS = 0x43;
    BSResource_EntryDB_FlushReleases(DAT_146577f78, apArg1);
    etMemContextS = value;
}
}   // namespace f4m_142114b50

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

// @f4 0x142115400
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:45
namespace f4m_142115410 {
namespace ScaleformFile { struct FileData {}; struct DBTraits {}; }
namespace BSResource {
template<class T> class EntryDB {};
template<class T, class D> struct EntryDBTraits { struct CArgs {}; };
template<class T, class Args> class Entry {};
template<class T1, class T2> class RHandleType {};
template<class H, unsigned int N> struct StreamerTraits {
  struct StreamRequest {
    void* m_pad00;
    void* m_pad08;
    StreamRequest* m_left;    // 0x10
    StreamRequest* m_right;   // 0x18
    void* m_pad20;
    StreamRequest* m_parent;  // 0x28 (color bit in low bit)
  };
  struct StreamRequestKey {};
  struct RBTNodeAccess {};
};
}

template<class K, class V, class A> class BSTIntrusiveRBTree {
  struct LeftRight {};
  template<class Op> static K* Iterate(K* apNode);
public:
  struct Force { static K* (*get())(K*) { return &BSTIntrusiveRBTree::Iterate<LeftRight>; } };
};

// src: PC_PDB_2019 0x142115410
template<class K, class V, class A>
template<class Op>
K* BSTIntrusiveRBTree<K, V, A>::Iterate(K* apNode)
{
    K* succ = 0;
    if (apNode)
    {
        K* right = apNode->m_right;
        if (right)
        {
            succ = right;
            K* n = right->m_left;
            while (n)
            {
                succ = n;
                n = n->m_left;
            }
        }
        else
        {
            K* p = (K*)((uintptr_t)apNode->m_parent & ~(uintptr_t)1);
            while (p && !succ)
            {
                if (p->m_left == apNode)
                    succ = p;
                else
                {
                    apNode = p;
                    p = (K*)((uintptr_t)p->m_parent & ~(uintptr_t)1);
                }
            }
        }
    }
    return succ;
}

typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2> ST;
typedef BSTIntrusiveRBTree<ST::StreamRequest, ST::StreamRequestKey, ST::RBTNodeAccess> TREE;

ST::StreamRequest* (*forceIter)(ST::StreamRequest*) = &TREE::Force::get();
}   // namespace f4m_142115410

// @f4 0x142115470
// BSResource::EntryBucketQueue<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,2>::Process<<lambda_01   bsresourceentryqueue.h:275
namespace f4m_142115480 {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock_140d54b60
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct Entry_140d54b60
{
    uint8_t pad00[0x18];
    Entry_140d54b60* pNext;
};

// BSResource::EntryDBBase
class EntryDBBase_140d54b60
{
public:
    // ReleaseEntry
    void BSResource_EntryDBBase_ReleaseEntry(Entry_140d54b60* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor_140d54b60
{
    EntryDBBase_140d54b60* pDB;

    void operator()(Entry_140d54b60* apEntry, uint32_t auiBucket) const
    {
        pDB->BSResource_EntryDBBase_ReleaseEntry(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct EntryQueue_140d54b60
{
    BSNonReentrantSpinLock_140d54b60 kLock;
    Entry_140d54b60* pHead;
    Entry_140d54b60** ppTail;

    bool Pop(Entry_140d54b60*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        Entry_140d54b60* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class EntryBucketQueue_140d54b60
{
public:
    void BSResource_EntryBucketQueue_Process(const Functor_140d54b60& aFunctor);

    EntryQueue_140d54b60 kQueues[2];
    volatile long uiCurrent;
};

void EntryBucketQueue_140d54b60::BSResource_EntryBucketQueue_Process(const Functor_140d54b60& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    EntryQueue_140d54b60& kQueue = kQueues[uiBucket];
    Entry_140d54b60* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace f4m_142115480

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

// @f4 0x1421157e0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:491
namespace f4m_1421157f0 {
// src: PC_PDB_2019 0x1421157f0

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target_1421157f0(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->right;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* r = p->right;
    if (*curPtr == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *root = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpLeft = gp->left;
    RBNode* gpLeftRight = gpLeft->right;
    gpLeft->right = gp;
    gp->setParent(gpLeft);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->left = gpLeftRight;
    if (gpLeftRight) {
        gpLeftRight->setParent(gp);
    }
    if (!ggp) {
        *root = gpLeft;
    } else if (ggp->right == gp) {
        ggp->right = gpLeft;
    } else {
        ggp->left = gpLeft;
    }
    gpLeft->setParent(ggp);
    return true;
}
}   // namespace f4m_1421157f0

// @f4 0x142115930
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:491
namespace f4m_142115940 {
// src: PC_PDB_2019 0x142115940

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target_142115940(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->left;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* l = p->left;
    if (*curPtr == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *root = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    uint64_t rawGgp = gp->parentAndColor & ~1ULL;
    gp->parentAndColor = rawGgp;
    RBNode* gpRight = gp->right;
    RBNode* gpRightLeft = gpRight->left;
    gpRight->left = gp;
    gp->setParent(gpRight);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    gp->right = gpRightLeft;
    if (gpRightLeft) {
        gpRightLeft->setParent(gp);
    }
    if (!ggp) {
        *root = gpRight;
    } else if (ggp->left == gp) {
        ggp->left = gpRight;
    } else {
        ggp->right = gpRight;
    }
    gpRight->setParent(ggp);
    return true;
}
}   // namespace f4m_142115940

// @f4 0x142115b60
// BSResource::REntryCache<BSResource::EntryCacheTraits<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,BSResource::DAP,6   bsresourceentrycache.h:646
namespace f4m_142115b70 {
// src: PC_PDB_2019 0x142115b70 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1438676c0[4];

namespace ScaleformFile
{
    struct DBTraits;
    struct FileData;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<ScaleformFile::FileData*,
                  EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>
        FileDataEntry;

    typedef EntryCacheTraits<ScaleformFile::FileData*,
                             EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs,
                             DAP, 64>
        FileDataCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<FileDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(FileDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static FileDataEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<FileDataEntry*>(DAT_1438676c0);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        FileDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<FileDataCacheTraits> FileDataCache;

    typedef bool FileDataIsReleasable(const ID& arID, ScaleformFile::FileData* const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x142115b70
    template <>
    EntryCacheTryReleaseResult FileDataCache::TryRelease<FileDataIsReleasable>(FileDataEntry* apEntry,
                                                                                FileDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    FileDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_142115b70

// @f4 0x142115da0
// BSResource::EntryDB<ScaleformFile::DBTraits>::EntryDB<ScaleformFile::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_142115db0 {
extern const void* const DAT_142eb9738[];

struct FileEntryDB_142115db0
{
    const void* const* vtable;   
    uint8_t unk08[0xf8];
    uint64_t unk100;             
    uint8_t unk108[0x8f8];
    uint64_t unkA00;             
};

extern FileEntryDB_142115db0* DAT_146577f78;

void BSResource_IEntryDB_ctor(FileEntryDB_142115db0* object);
void BSResource_EntryDBBase_ctor(void* object);

FileEntryDB_142115db0* BSResource_EntryDB_ctor(FileEntryDB_142115db0* object)
{
    BSResource_IEntryDB_ctor(object);
    BSResource_EntryDBBase_ctor(&object->unk100);
    uint64_t* tail = &object->unkA00;
    DAT_146577f78 = tail ? (FileEntryDB_142115db0*)((uint8_t*)tail - 0xa00) : 0;
    object->vtable = DAT_142eb9738;
    return object;
}
}   // namespace f4m_142115db0

// @f4 0x142115e10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::En   bsresourceentrydb.h:486
namespace f4m_142115e20 {
class ScaleformFile {public:struct FileData;struct DBTraits {};};
template<class T> struct BSTAtomicValue {T Value; BSTAtomicValue(T value):Value(value) {} operator T()const{return Value;} };
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T> class EntryDB;
template<class T,class DB> struct EntryDBTraits {struct CArgs;};
template<class T,class Args> class Entry;
template<class E,class DB> class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count> struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits> class __declspec(align(128)) REntryCache {
public:
// bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0) { ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N> class __declspec(align(128)) Streamer {unsigned char storage[1920];public:Streamer();};
template<class E> struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N> struct EntryBucketQueue {EntryQueue<E> Buckets[N];/* bsresource/bsresourceentryqueue.h:228 PC_PDB_2019 */ volatile unsigned int uiStep;EntryBucketQueue() {uiStep=0;} ~EntryBucketQueue();};
template<class Traits> struct EntryDBBase;
template<class T,class DB> struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<ScaleformFile::FileData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<ScaleformFile::FileData*,Args>,DB>,2> EStreamer;
 EntryBucketQueue<Entry<ScaleformFile::FileData*,Args>,2> ReleaseQueue;
 EntryDBBase();
};
// src: PC_PDB_2019 0x142115e20
template<> EntryDBBase<EntryDBTraits<ScaleformFile::DBTraits,EntryDB<ScaleformFile::DBTraits>>>::EntryDBBase() {}
}






}   // namespace f4m_142115e20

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

// @f4 0x142116310
// ScaleformFile::DBTraits::ArgsType::ArgsType   bsscaleformfileopener.cpp:67
namespace f4m_142116320 {
void BSFixedString_ctor(void*);

void* DBTraits_ArgsType_ctor(void* apArg1)
{
    BSFixedString_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_142116320

// @f4 0x142116330
// ScaleformFile::DBTraits::ArgsType::ArgsType   bsscaleformfileopener.cpp:62
namespace f4m_142116340 {
void BSFixedString_ctor_2(void*);

void* DBTraits_ArgsType_ctor_2(void* apArg1)
{
    BSFixedString_ctor_2(apArg1);
    return apArg1;
}
}   // namespace f4m_142116340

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

// @f4 0x142116390
// ScaleformFile::FileData::FileData   bsscaleformfileopener.cpp:32
namespace f4m_1421163a0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor_3(void*, void*, void*);

Object* ScaleformFile_FileData_ctor(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    BSFixedString_ctor_3(&apArg1->m8, apArg3, apArg3);
    return apArg1;
}
}   // namespace f4m_1421163a0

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

// @f4 0x142116730
// BSResource::EntryDB<ScaleformFile::DBTraits>::~EntryDB<ScaleformFile::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_142116740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x690];
    unsigned char m720;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_146577f78;
extern unsigned char DAT_142eb9738[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process(void*, void*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9738;
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_146577f78 = cur;
    Object4* cur2 = (Object4*)&sub2->m720;
    int cur3 = 1;
    do
    {
        --cur2;
        BSFixedString_dtor(&cur2->m8);
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_142116740

// @f4 0x1421167f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::E   bsresourceentrydb.h:488
namespace f4m_142116800 {
struct StringPair_142116920;

struct FixedStringHandle_142116800;
void BSFixedString_dtor(StringPair_142116920*);
void BSResource_REntryCache_Clear(void* obj);
void BSResource_DAP_Deallocate(void* ptr);

struct Object_142116800 {
    uint8_t unk000[0x80];
    uint8_t unk080[0x08];
    void* unk088;               
    uint8_t unk090[0x690];
    uint8_t unk720[0x10];       
};

void BSResource_EntryDBBase_dtor(Object_142116800* self)
{
    char* cursor = (char*)self + 0x720;
    int i = 1;
    do {
        cursor -= 0x10;
        BSFixedString_dtor((StringPair_142116920*)((FixedStringHandle_142116800*)(cursor + 8)));
        BSFixedString_dtor((StringPair_142116920*)((FixedStringHandle_142116800*)cursor));
        --i;
    } while (i >= 0);
    BSResource_REntryCache_Clear((char*)self + 0x80);
    BSResource_DAP_Deallocate(self->unk088);
}
}   // namespace f4m_142116800

// @f4 0x1421168a0
// BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSResource::EntryDB<Scalefo   bsresourceentrydb.h:351
namespace f4m_1421168b0 {
struct EntryNode_1421168b0 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1421168b0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1421168b0* apEntry);

struct QueueSlot_1421168b0 {
    EntryNode_1421168b0* pHead;
    EntryNode_1421168b0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1421168b0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1421168b0 {
    QueueSlot_1421168b0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1421168b0* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1421168b0 {
    uint64_t aHeader[304];
    BucketQueue_1421168b0 ReleaseQueue;
};

extern "C" EntryDBMgr_1421168b0* DAT_146577f78;

struct RHandle_1421168b0 {
    EntryNode_1421168b0* pEntry;
    ~RHandle_1421168b0();
};

// src: PC_PDB_2019 0x1421168b0
RHandle_1421168b0::~RHandle_1421168b0() {
    EntryNode_1421168b0* entry = pEntry;
    if (entry) {
        EntryDBMgr_1421168b0* db = DAT_146577f78;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1421168b0

// @f4 0x1421169d0
// Scaleform::MemoryFile::~MemoryFile
namespace f4m_1421169e0 {
struct RefCountedBlock_1421169e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1421169e0
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct Object_1421169e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421169e0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(Owner_1421169e0* owner);

void Scaleform_MemoryFile_dtor(Owner_1421169e0* owner)
{
    RefCountedBlock_1421169e0* block = (RefCountedBlock_1421169e0*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_1421169e0

// @f4 0x142116a10
// ScaleformFile::MemoryFile::~MemoryFile   bsscaleformfileopener.cpp:130
namespace f4m_142116a20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char DAT_142eb9778[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char DAT_146577f78[];
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);
void Scaleform_RefCountImplCore_dtor(__int64);
void BSResource_EntryQueue_Push(__int64, __int64);

void ScaleformFile_MemoryFile_dtor(__int64 a0)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1013;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1043;
    __int64 v1045;
    __int64 v1046;

    __int64 v1061;
    __int64 t4;
    __int64 t5;
    __int64 t8;
    __int64 t10;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1005 = (__int64)((__int64)DAT_142eb9778);
    v1006 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1005);
    if (v1004 != (__int64)0) {
        v1007 = (__int64)(v1004);
        v1008 = (__int64)((__int64)(*(__int64*)DAT_146577f78));
        v1013 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1007));
        if (v1013 != (unsigned char)0) {
            v1022 = (unsigned int)(*(int*)((char*)(v1008) + 2480));
            v1023 = (__int64)(v1004);
            v1024 = (unsigned int)(v1022 + (unsigned int)1);
            v1025 = (unsigned int)(v1024 & (unsigned int)1);
            t4 = (__int64)(v1025 << (int)1);
            v1026 = (__int64)(v1025 + t4);
            v1027 = (__int64)(v1026 + (__int64)304);
            t5 = (__int64)(v1027 << (int)3);
            v1028 = (__int64)(v1008 + t5);
            BSResource_EntryQueue_Push((__int64)(v1028), (__int64)(v1023));
        }
    }
    v1043 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1045 = (__int64)(v1043 & (__int64)(-4));
    t8 = (__int64)((__int64)&*(int*)((char*)(v1045) + 8));
    t10 = (int)_InterlockedDecrement((long*)(t8));
    if (t10 == (int)0) {
        v1046 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
        __assume(v1046 != 0);
        ((vc0*)(v1046))->s12((__int64)(v1045));
    }
    v1061 = (__int64)(v1006);
    Scaleform_RefCountImplCore_dtor((__int64)(v1061));
    return;
}
}   // namespace f4m_142116a20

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

// @f4 0x142116b00
// BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSResource::EntryDB<Scalefo   bsresourceentrydb.h:353
namespace f4m_142116b10 {
// src: PC_PDB_2019 0x142116b10

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<ScaleformFile::FileData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[136];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* DAT_146577f78;

namespace BSResource {

template <>
RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>& RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>::operator=(Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<ScaleformFile::DBTraits>* db = DAT_146577f78;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_142116b10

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

// @f4 0x142117040
// Scaleform::MemoryFile::`scalar deleting destructor'
namespace f4m_142117050 {
struct Object_1421169e0;
struct Owner_1421169e0;

struct RefObj_142117050
{
    uint64_t unk00;
    long refCount;           
};

struct AllocManager_142117050
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object); 
};

struct SmartPtr_142117050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;         
};

extern Object_1421169e0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Owner_1421169e0*);

SmartPtr_142117050* Scaleform_MemoryFile_scalar_deleting_destructor(SmartPtr_142117050* ptr, uint32_t flags)
{
    RefObj_142117050* object = (RefObj_142117050*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        AllocManager_142117050* manager = (*reinterpret_cast<AllocManager_142117050**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(object);
    }

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Owner_1421169e0*>(ptr));

    if (flags & 1)
    {
        AllocManager_142117050* manager = (*reinterpret_cast<AllocManager_142117050**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace f4m_142117050

// @f4 0x1421170a0
// ScaleformFile::MemoryFile::`scalar deleting destructor'
namespace f4m_1421170b0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void ScaleformFile_MemoryFile_dtor(void*, int);

void* ScaleformFile_MemoryFile_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ScaleformFile_MemoryFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421170b0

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

// @f4 0x142117550
// Scaleform::MemoryFile::BytesAvailable   sf_file.h:481
namespace f4m_142117560 {
namespace Scaleform {

class String {
public:
    char* ptr;
};

class MemoryFile {
public:
    // src: PC_PDB_2019 0x142117560
    virtual int BytesAvailable();

    int unk08;
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

int MemoryFile::BytesAvailable() {
    return FileSize - FileIndex;
}

} // namespace Scaleform
}   // namespace f4m_142117560

// @f4 0x1421175a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1421175b0 {
struct EntryNode_1421175b0 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1421175b0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1421175b0* apEntry);

struct QueueSlot_1421175b0 {
    EntryNode_1421175b0* pHead;
    EntryNode_1421175b0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1421175b0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1421175b0 {
    QueueSlot_1421175b0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1421175b0* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_1421175b0 {
    uint64_t aHeader[272];
    BucketQueue_1421175b0 Queue;

    void CancelEntry(EntryNode_1421175b0* apEntry);
};

// src: PC_PDB_2019 0x1421175b0
void EntryDBBase_1421175b0::CancelEntry(EntryNode_1421175b0* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_1421175b0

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

// @f4 0x142117dc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_142117dd0 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign(void* owner, Context* second);
void BSFixedString_ctor_2(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void ScaleformFile_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_2(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor_2(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        ScaleformFile_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_142117dd0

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

// @f4 0x1421180c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1421180d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x880];
    unsigned char m880; // +0x880
};

void BSResource_EntryBucketQueue_Process(void*, void*);

void BSResource_EntryDBBase_FlushReleaseQueue(Object* apArg1)
{
    void* tmp;
    tmp = apArg1;
    BSResource_EntryBucketQueue_Process(&apArg1->m880, &tmp);
}
}   // namespace f4m_1421180d0

// @f4 0x1421180e0
// BSResource::EntryDB<ScaleformFile::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1421180f0 {
void BSResource_EntryBucketQueue_Process(void* target, void** source);

void BSResource_EntryDB_FlushReleases(char* base, bool twice)
{
    if (twice)
    {
        char* target = base + 0x100;
        void* source = target;
        for (int i = 0; i < 2; ++i)
            BSResource_EntryBucketQueue_Process(target + 0x880, &source);
    }
    else
    {
        base += 0x100;
        void* source = base;
        BSResource_EntryBucketQueue_Process(base + 0x880, &source);
    }
}
}   // namespace f4m_1421180f0

// @f4 0x142118160
// BSResource::EntryDB<ScaleformFile::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_142118170 {
namespace BSResource
{
namespace ScaleformFile
{
struct DBTraits;
}

struct ReleaseRef
{
    void* pObject;                          // +0x00
};

void BSResource_EntryBucketQueue_Process(void* pObject, ReleaseRef* pRef);

template <class Traits>
class EntryDB
{
public:
    virtual void FlushReleases();

    unsigned char m_pad_0008[0xf8];         // +0x000
    void* m_releaseList;                    // +0x100
    unsigned char m_pad_0108[0x878];        // +0x108
    void* m_db;                             // +0x980
};

// src: PC_PDB_2019 0x142118170
template <class Traits>
void EntryDB<Traits>::FlushReleases()
{
    ReleaseRef ref;
    ref.pObject = &m_releaseList;
    BSResource_EntryBucketQueue_Process(static_cast<char*>(ref.pObject) + 0x880, &ref);
}

template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace f4m_142118170

// @f4 0x142118260
// Scaleform::MemoryFile::GetFilePath   sf_file.h:421
namespace f4m_142118270 {
namespace Scaleform
{
class MemoryHeap;

// Header of the character data a string points at.
struct StringData
{
    int RefCount;   // 0x00
    int Size;       // 0x04
    int Length;     // 0x08
    char Data[1];   // 0x0c
};

// Reference-counted string: the two low bits of the pointer carry its flags.
class String
{
public:
    const char* ToCStr() const
    {
        return &((StringData*)(m_ptr & ~(size_t)3))->Data[0];
    }

    size_t m_ptr;   // 0x00
};

// Base of every file object.
class File
{
public:
    virtual ~File();

    MemoryHeap* pHeap;   // 0x08
};

// File held entirely in memory.
class MemoryFile : public File
{
public:
    virtual const char* GetFilePath();

    String FilePath;                // 0x10
    const unsigned char* FileData;  // 0x18
    int FileSize;                   // 0x20
    int FileIndex;                  // 0x24
    bool Valid;                     // 0x28
};
}

// src: PC_PDB_2019 0x142118270
const char* Scaleform::MemoryFile::GetFilePath()
{
    return FilePath.ToCStr();
}
}   // namespace f4m_142118270

// @f4 0x1421182f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:94
namespace f4m_142118300 {
namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            ScaleformFile::FileData*,
            BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> Traits_142118300;

extern "C" const Traits_142118300::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_142118300::StreamRequestKey Traits_142118300::RBTNodeAccess::GetKey(const Traits_142118300::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x142118300
template <>
void BSTIntrusiveRBTree<
    Traits_142118300::StreamRequest,
    Traits_142118300::StreamRequestKey,
    Traits_142118300::RBTNodeAccess>::Insert(
    Traits_142118300::StreamRequest*& arpTreeRoot,
    Traits_142118300::StreamRequest* apInsertNode,
    Traits_142118300::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_142118300::StreamRequest* pparent;
    Traits_142118300::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_142118300::StreamRequestKey& insertKey = Traits_142118300::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_142118300::StreamRequestKey& curKey = Traits_142118300::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_142118300::StreamRequest* cur = apInsertNode;
        Traits_142118300::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_142118300::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_142118300::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_142118300::StreamRequest* grandParent = Traits_142118300::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_142118300

// @f4 0x142118500
// ScaleformFile::DBTraits::IsReleasable   bsscaleformfileopener.cpp:103
namespace f4m_142118510 {
// Constant affirmative answer for the interior-cell world location query.
bool ScaleformFile_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_142118510

// @f4 0x142118540
// Scaleform::MemoryFile::LSeek   sf_file.h:498
namespace f4m_142118550 {
typedef uint64_t (*Callback0R)(void);

int64_t Scaleform_MemoryFile_LSeek(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x70)))());
  return (int64_t)value1;
}
}   // namespace f4m_142118550

// @f4 0x142118d20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:273
namespace f4m_142118d30 {
// src: PC_PDB_2019 0x142118d30

namespace ScaleformFile {
struct FileData {};
struct DBTraits {};
}

namespace BSResource {
template <class T> class EntryDB {};
template <class T, class U> class Entry {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class DB> class RHandleType {};

template <class Handle, int N>
struct StreamerTraits {
    struct HandleObj {
        uint8_t unk00[0xc];
        uint32_t flags;
    };
    struct StreamRequest {
        uint8_t unk00[0x10];
        StreamRequest* left;
        StreamRequest* right;
        uint8_t unk20[8];
        uint64_t parentAndColor;
        StreamRequest** prevPtr;
        HandleObj* handle;

        inline StreamRequest* parent() const {
            return (StreamRequest*)(parentAndColor & ~1ULL);
        }
    };
    struct StreamRequestKey {};
    struct RBTNodeAccess {};
};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    static void Remove(T* node);
};

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> TraitsType;

typedef TraitsType::StreamRequest Req;
typedef BSTIntrusiveRBTree<Req, TraitsType::StreamRequestKey, TraitsType::RBTNodeAccess> TreeType;

struct StreamerObj {
    uint8_t unk00[0x710];
    Req* head;
    Req* freeList;
    uint32_t count;
};

Req* target_142118d30(StreamerObj* self, Req** outList) {
    Req* cur = self->head;
    while (cur) {
        TraitsType::HandleObj* h = cur->handle;
        if (h) {
            uint32_t st = h->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        Req* c = cur;
        Req* next = 0;
        if (cur->right) {
            next = cur->right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Req* p = c->parent();
            while (p && !next) {
                if (p->left == c) {
                    next = p;
                } else {
                    c = p;
                    p = p->parent();
                }
            }
        }
        if (cur == self->head) {
            self->head = next;
        }
        TreeType::Remove(cur);
        *cur->prevPtr = self->freeList;
        cur->prevPtr = 0;
        --self->count;
        cur->right = *outList;
        *outList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_142118d30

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

// @f4 0x1421191b0
// Scaleform::MemoryFile::Read   sf_file.h:452
namespace f4m_1421191c0 {
struct Object_1421191c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    char* data;        
    uint32_t capacity; 
    uint32_t position; 
};

int Scaleform_MemoryFile_Read(Object_1421191c0* self, void* src, int count)
{
    int position = self->position;
    int capacity = self->capacity;
    int available = capacity - position;

    if (position + count > capacity)
        count = available;

    if (count > 0) {
        memcpy(src, self->data + position, count);
        self->position += count;
    }

    return count;
}
}   // namespace f4m_1421191c0

// @f4 0x142119200
// BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_142119210 {
struct EntryNode_142119210 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_142119210* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_142119210* apEntry);

struct QueueSlot_142119210 {
    EntryNode_142119210* pHead;
    EntryNode_142119210** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_142119210* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_142119210 {
    QueueSlot_142119210 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_142119210* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_142119210 {
    uint64_t aHeader[272];
    BucketQueue_142119210 Queue;

    void Release(EntryNode_142119210* apEntry);
};

// src: PC_PDB_2019 0x142119210
void EntryDBBase_142119210::Release(EntryNode_142119210* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_142119210

// @f4 0x142119250
// BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSResource::EntryDB<Scalefo   bsresourceentrydb.h:315
namespace f4m_142119260 {
struct EntryNode_142119260 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_142119260* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_142119260* apEntry);

struct QueueSlot_142119260 {
    EntryNode_142119260* pHead;
    EntryNode_142119260** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_142119260* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_142119260 {
    QueueSlot_142119260 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_142119260* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_142119260 {
    uint64_t aHeader[304];
    BucketQueue_142119260 ReleaseQueue;
};

extern "C" EntryDBMgr_142119260* DAT_146577f78;

// src: PC_PDB_2019 0x142119260
void ReleaseHandle_142119260(EntryNode_142119260* apEntry) {
    if (apEntry) {
        EntryDBMgr_142119260* db = DAT_146577f78;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_142119260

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

// @f4 0x142119640
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::D   bstintrusiverbtree.h:204
namespace f4m_142119650 {
struct _142119650_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(_142119650_Node** root, _142119650_Node** fixNode, _142119650_Node** fixParent);

struct _142119650_Node {
    uint8_t pad_0[0x10];
    _142119650_Node* left;
    _142119650_Node* right;
    _142119650_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: PC_PDB_2019 0x142119650
void UnlinkRBNode_142119650(_142119650_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _142119650_Node** rootPtr = z->root;
    _142119650_Node* leftNode = z->left;
    _142119650_Node* y = z;
    _142119650_Node* fixNode;
    _142119650_Node* fixParent;
    _142119650_Node* fn;
    _142119650_Node* fp;
    _142119650_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_142119650_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _142119650_Node* zParent = (_142119650_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, &fixNode, &fixParent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_142119650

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

// @f4 0x142119f50
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:325
namespace f4m_142119f60 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x708];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_142119f60

// @f4 0x142119fe0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:311
namespace f4m_142119ff0 {
struct TreeNode_142119ff0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_142119ff0* next;
};

struct NodePtr_142119ff0 {
    TreeNode_142119ff0* p;
    NodePtr_142119ff0(TreeNode_142119ff0* x) : p(x) {}
    NodePtr_142119ff0(const NodePtr_142119ff0& o) : p(o.p) {}
};

extern TreeNode_142119ff0 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_142119ff0* node, TreeNode_142119ff0** outInserted);

struct Owner_142119ff0 {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode_142119ff0* minNode;
};

static inline bool KeyLess_142119ff0(const TreeNode_142119ff0* a, const TreeNode_142119ff0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree_142119ff0(Owner_142119ff0* owner, TreeNode_142119ff0** listHead) {
    TreeNode_142119ff0* node = *listHead;
    while (node != 0) {
        TreeNode_142119ff0* next = node->next;
        NodePtr_142119ff0 curMin = owner->minNode ? NodePtr_142119ff0(owner->minNode) : NodePtr_142119ff0(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_142119ff0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_142119ff0* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_142119ff0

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

// @f4 0x14211a290
// Scaleform::MemoryFile::Seek   sf_file.h:486
namespace f4m_14211a2a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryFile
{
    uint8_t unknown000[0x20];
    int currentPosition;
    int seekPosition;
};

int Scaleform_MemoryFile_Seek(MemoryFile* object, int offset, int origin)
{
    switch (origin)
    {
    case 0:
        object->seekPosition = offset;
        return offset;
    case 1:
        object->seekPosition += offset;
        break;
    case 2:
        object->seekPosition = object->currentPosition - offset;
        return object->seekPosition;
    }
    return object->seekPosition;
}
}   // namespace f4m_14211a2a0

// @f4 0x14211a2c0
// Scaleform::File::SeekToBegin   sf_file.h:190
namespace f4m_14211a2d0 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int, int);
};


void Scaleform_File_SeekToBegin(Object* apArg1)
{
    apArg1->vf14(0, 0);
}
}   // namespace f4m_14211a2d0

// @f4 0x14211a320
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,   bsresourcestreamer.h:55
namespace f4m_14211a330 {
// src: PC_PDB_2019 0x14211a330
//
// StreamRequest::SetPriority: the priority fills the high half of the request's
// 64-bit id/priority word, and the low half is set to all ones.

namespace ScaleformFile
{
struct FileData;
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB
{
};

template <class Traits, class TDB>
struct EntryDBTraits
{
	struct CArgs
	{
	};
};

template <class T, class Args, class TDB>
class Entry
{
};

template <class T, int N>
class RHandleType
{
};

template <class T, int N>
class StreamerTraits
{
public:
	class StreamRequest
	{
	public:
		void SetPriority(unsigned int aPriority);

		unsigned __int64 m_priority;   // +0
	};
};
}

void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>, 2>::StreamRequest::SetPriority(unsigned int aPriority)
{
	m_priority = (m_priority & 0xFFFFFFFFull) | ((unsigned __int64)aPriority << 32);
}
}   // namespace f4m_14211a330

// @f4 0x14211a340
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,   bsresourcestreamer.h:133
namespace f4m_14211a350 {
// src: REASONED 0x14211a350
//
// Sets or clears bit 0 of the 64-bit word at +0x28 according to the argument.
// Nothing in the executable names the class or the flag, so both are named for
// what the code does.

class FlagWord
{
public:
	void SetFlag(bool a_bValue);

private:
	unsigned char      m_reserved[0x28];
	unsigned long long m_flags;        // +0x28
};

void FlagWord::SetFlag(bool a_bValue)
{
	if (a_bValue)
		m_flags &= ~1ull;
	else
		m_flags |= 1ull;
}
}   // namespace f4m_14211a350

// @f4 0x14211a3a0
// Scaleform::MemoryFile::SkipBytes   sf_file.h:469
namespace f4m_14211a3b0 {
struct BufferState_14211a3b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t capacity;   
    uint32_t size;       
};

uint32_t Scaleform_MemoryFile_SkipBytes(BufferState_14211a3b0* state, uint32_t count)
{
    uint32_t size = state->size;
    uint32_t capacity = state->capacity;

    if ((int)(size + count) > (int)capacity)
        count = capacity - size;

    state->size = size + count;
    return count;
}
}   // namespace f4m_14211a3b0

// @f4 0x14211a3e0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:191
namespace f4m_14211a3f0 {
struct StreamEntry
{
    uint8_t unknown000[0x30];
    StreamEntry** slot;
    uint64_t unknown038;
};

struct StreamSlotArray
{
    StreamEntry* slots[4];
    uint8_t unknown020[0x6f8];
    StreamEntry* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert(StreamSlotArray* object, StreamEntry* entry)
{
    uint32_t chosen = 4;
    uint32_t index = (uint32_t)(entry->unknown038 >> 4) & 3;
    uint32_t remaining = 4;
    while (chosen == 4 && remaining != 0)
    {
        StreamEntry* current = object->slots[index];
        if (current == NULL || current == object->sentinel)
            chosen = index;
        index = (index + 1) & 3;
        --remaining;
    }
    StreamEntry** slot = &object->slots[chosen];
    entry->slot = slot;
    *slot = entry;
    ++object->count;
}
}   // namespace f4m_14211a3f0

// @f4 0x14211a440
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:211
namespace f4m_14211a450 {
void BSResource_Streamer_TableRemove(int64_t argument1,int64_t argument2)
{
  **(uint64_t **)(argument2 + 0x30) = *(uint64_t *)(argument1 + 0x718);
  *(uint64_t *)(argument2 + 0x30) = 0;
  *(int *)(argument1 + 0x720) = *(int *)(argument1 + 0x720) + -1;
  return;
}
}   // namespace f4m_14211a450

// @f4 0x14211a530
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,BSReso   bsresourcestreamer.h:352
namespace f4m_14211a540 {
struct Object;

struct Object
{
    uint8_t pad0[0x710];
    void* m710; // +0x710
};

void* BSTIntrusiveRBTree_Iterate(void*, void*);
void BSTIntrusiveRBTree_Remove(void*);

void BSResource_Streamer_UnscheduleRequest(Object* apArg1, void* apArg2)
{
    if (apArg2 == apArg1->m710)
    {
        apArg1->m710 = BSTIntrusiveRBTree_Iterate(apArg2, apArg2);
    }
    BSTIntrusiveRBTree_Remove(apArg2);
}
}   // namespace f4m_14211a540

// @f4 0x142b15b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<Scaleform   bsresourcestreamer.h:162
namespace f4m_142b15b50 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b15b50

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

// @f4 0x142c01550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<Sca
namespace f4m_142c01560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c01560

// @f4 0x142c01560
// `ScaleformFile::FileData::QEmptyFileData'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142c01570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577f48;
void BSFixedString_dtor(void *object);

void QEmptyFileData_2_destroy_instance() { BSFixedString_dtor(&DAT_146577f48); }
}   // namespace f4m_142c01570
