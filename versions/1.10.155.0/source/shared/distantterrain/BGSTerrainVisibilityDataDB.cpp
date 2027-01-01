#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <cstdint>

// @f4 0x1407cbc90
// BGSTerrainVisibilityDataDB::DBTraits::Destroy   bgsterrainvisibilitydatadb.cpp:92
namespace f4m_1407cbca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSTerrainVisibilityData_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSTerrainVisibilityDataDB_DBTraits_Destroy(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        BGSTerrainVisibilityData_dtor(obj);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
    else
    {
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1407cbca0

// @f4 0x1407cbd10
// BGSTerrainVisibilityDataDB::DBTraits::IsReleasable   bgsterrainvisibilitydatadb.cpp:98
namespace f4m_1407cbd20 {
// Returns a fixed byte-sized constant.
unsigned char BGSTerrainVisibilityDataDB_DBTraits_IsReleasable() { return 1; }
}   // namespace f4m_1407cbd20

// @f4 0x1407cbdc0
// BGSTerrainVisibilityDataDB::KillSDM   bgsterrainvisibilitydatadb.cpp:117
namespace f4m_1407cbdd0 {
namespace BSResource {
class IEntryDB;
bool UnregisterDBExtension(unsigned int auiExtension, IEntryDB*& arpDB);
}

struct TerrainVisibilityRecord;
struct TerrainVisibilityQueue;

void BSResource_EntryBucketQueue_Process(TerrainVisibilityQueue* apQueue, TerrainVisibilityRecord** appRecords);

struct TerrainVisibilityDataStore {
    virtual ~TerrainVisibilityDataStore();
    virtual void Shutdown();
};

extern TerrainVisibilityDataStore* DAT_145a545b8;
extern unsigned int DAT_145a545ac;

namespace BGSTerrainVisibilityDataDB {

// src: PC_PDB_2019 0x1407cbdd0
void KillSDM()
{
    DAT_145a545b8->Shutdown();

    TerrainVisibilityRecord* pRecords =
        reinterpret_cast<TerrainVisibilityRecord*>(reinterpret_cast<char*>(DAT_145a545b8) + 0x100);
    TerrainVisibilityQueue* pQueue =
        reinterpret_cast<TerrainVisibilityQueue*>(reinterpret_cast<char*>(pRecords) + 0x2600);
    for (int i = 0; i < 128; ++i) {
        BSResource_EntryBucketQueue_Process(pQueue, &pRecords);
    }

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(DAT_145a545ac, pDB);

    if (DAT_145a545b8) {
        DAT_145a545b8->~TerrainVisibilityDataStore();
        DAT_145a545b8 = 0;
    }
}

}
}   // namespace f4m_1407cbdd0

// @f4 0x1407cbe50
// BGSTerrainVisibilityDataDB::Request   bgsterrainvisibilitydatadb.cpp:130
namespace f4m_1407cbe60 {
// Loads a resource by name: builds the path under the "vis" folder, finds the entry in the
// resource table, releases the caller's previous reference if it is the same entry and asks the
// loader to load it. Returns 1 when no entry exists.

namespace BSResource {
struct ID {
    ID(const char* name);
    uint32_t file;
    uint32_t ext;
    uint64_t dir;
};
}

struct ResourceManager {
    uint8_t unk000[0x100];
    uint8_t loader[0x80];  // +0x100
    uint8_t table[0x80];   // +0x180
};

extern ResourceManager* DAT_145a545b8;
extern void (*DAT_1436d8c38)();

char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void* BSResource_REntryCache_Acquire(void* table, const BSResource::ID& id, void* callback);
void BSResource_REntryCache_NoOpFunctor();
void BSResource_RHandleType_op_assign(void** holder, int flag);
int BSResource_EntryDBBase_RequestEntry(void* loader, const char* name, void* entry, void** holder, int flag, void* arg);

// src: reasoned name from the "vis" folder string and the resource table calls
int BGSTerrainVisibilityDataDB_Request(const char* path, void** holder, void* arg)
{
    struct Scratch {
        char buffer[260];
        char* name;
    } s;
    char* name = s.name = BSResource_PrepareName(s.buffer, 260, path, "vis\\");
    ResourceManager* manager = DAT_145a545b8;
    int result;
    void* entry = BSResource_REntryCache_Acquire(manager->table, BSResource::ID(name), (void*)BSResource_REntryCache_NoOpFunctor);
    if (entry) {
        if (*holder == entry)
            BSResource_RHandleType_op_assign(holder, 0);
        result = BSResource_EntryDBBase_RequestEntry(manager->loader, name, entry, holder, 1, arg);
        if (result == 6)
            DAT_1436d8c38();
    } else
        result = 1;
    return result;
}
}   // namespace f4m_1407cbe60

// @f4 0x1407cbf40
// BGSTerrainVisibilityDataDB::Demand   bgsterrainvisibilitydatadb.cpp:149
namespace f4m_1407cbf50 {
extern unsigned char BSResource_REntryCache_NoOpFunctor_2[];
extern unsigned char DAT_142d023b0[];
extern __int64 DAT_145a545b8;
__int64 BSResource_REntryCache_Acquire(__int64, __int64, __int64);
void BSResource_RHandleType_op_assign(__int64, int);
__int64 BSResource_EntryDBBase_DemandEntry(__int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSResource_ID_ctor(__int64, __int64);
__int64 BSResource_PrepareName(__int64, int, __int64, __int64);

__int64 BGSTerrainVisibilityDataDB_Demand(__int64 value, __int64 obj, __int64 value2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 result;
    __int64 value3 = BSResource_PrepareName((__int64)&locals.third, 260, value, (__int64)DAT_142d023b0);
    __int64 value4 = DAT_145a545b8;
    __int64 value5 = (__int64)&locals;
    __int64 value6 = value3;
    __int64 value7 = value3;
    locals.item36 = value3;
    __int64 value8 = BSResource_REntryCache_Acquire(value4 + 384, BSResource_ID_ctor(value5, value6), (__int64)BSResource_REntryCache_NoOpFunctor_2);
    __int64 value9 = value8;
    if (value8 != 0) {
        if (*(__int64*)obj == value8) {
            BSResource_RHandleType_op_assign(obj, 0);
        }
        result = BSResource_EntryDBBase_DemandEntry(value4 + 256, value7, value9, obj, value2, 1);
    } else {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1407cbf50

// @f4 0x1407cc060
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:415
namespace f4m_1407cc070 {
namespace BSResource {

struct FileID_1407cc070 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1407cc070 : public FileID_1407cc070 {
    uint32_t uiDir;
};

struct Entry_1407cc070 {
    ID_1407cc070 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1407cc070 {
    volatile long v;
    explicit VolInt_1407cc070(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb104;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1407cc070* BSResource_REntryCache_Create(void* self, const BSResource::ID_1407cc070& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_1407cc070** BSResource_REntryCache_Search(void* self, const BSResource::ID_1407cc070& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_1407cc070& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_1407cc070 {
    volatile long lock;
    uint32_t pad04;
    Entry_1407cc070** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1407cc070 expected(cur);
        VolInt_1407cc070 desired(cur + 1);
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
            VolInt_1407cc070 exp2(cur);
            VolInt_1407cc070 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1407cc070 desired((long)0x80000000);
        VolInt_1407cc070 expected(1);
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
        VolInt_1407cc070 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1407cc070** table, uint32_t cap, Entry_1407cc070* entry) {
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

    Entry_1407cc070* Acquire(const ID_1407cc070& arID, void (&arFunctor)(const Entry_1407cc070&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407cc070
Entry_1407cc070* REntryCache_1407cc070::Acquire(const ID_1407cc070& arID, void (&arFunctor)(const Entry_1407cc070&)) {
    Entry_1407cc070* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1407cc070** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436cb104);
        if (ppSlot) {
            Entry_1407cc070* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1407cc070*)&DAT_1436cb104);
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
            Entry_1407cc070** newTable = (Entry_1407cc070**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1407cc070* e = pTable[i];
                if (e && e != (Entry_1407cc070*)&DAT_1436cb104) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1407cc070* e = (Entry_1407cc070*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_1407cc070), 0, false);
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
}   // namespace f4m_1407cc070

// @f4 0x1407cc3f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:415
namespace f4m_1407cc400 {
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

class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace anon_1407cc400 {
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
extern "C" void BSResource_REntryCache_RemoveTombstones(void* apThis);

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
    friend class anon_1407cc400::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSTerrainVisibilityData*,
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407cc400;

extern "C" CacheTraits_1407cc400::TEntry DAT_1436cb104;

namespace anon_1407cc400 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407cc400::TEntry* apEntry) const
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

static __forceinline void InsertFresh(CacheTraits_1407cc400::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407cc400::TEntry* apEntry)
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

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407cc400> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407cc400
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

        TEntry** ppSlot = Search(arID, &DAT_1436cb104);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436cb104);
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
                        BSResource_REntryCache_RemoveTombstones(this);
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
                if (pOld && pOld != &DAT_1436cb104) {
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

} // namespace anon_1407cc400
}   // namespace f4m_1407cc400

// @f4 0x1407cc7b0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:45
namespace f4m_1407cc7c0 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_1407cc7c0

// @f4 0x1407cc820
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CA   bsresourceentryqueue.h:275
namespace f4m_1407cc830 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_1407cc830

// @f4 0x1407cc910
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:547
namespace f4m_1407cc920 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407cc920

// @f4 0x1407cca50
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:547
namespace f4m_1407cca60 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1407cca60

// @f4 0x1407ccb90
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:491
namespace f4m_1407ccba0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407ccba0

// @f4 0x1407ccce0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:491
namespace f4m_1407cccf0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1407cccf0

// @f4 0x1407cce30
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:436
namespace f4m_1407cce40 {
struct TaggedTreeNode1407cce40 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1407cce40* left;
    TaggedTreeNode1407cce40* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1407cce40(TaggedTreeNode1407cce40*& root, TaggedTreeNode1407cce40* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1407cce40* pivot = node->right;
    TaggedTreeNode1407cce40* parent = reinterpret_cast<TaggedTreeNode1407cce40*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1407cce40* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_1407cce40

// @f4 0x1407ccea0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:436
namespace f4m_1407cceb0 {
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode_1407cceb0
{
	void* unk00;
	void* unk08;
	TreeNode_1407cceb0* left;
	TreeNode_1407cceb0* right;
	void* unk20;
	uintptr_t parentAndColor;

	TreeNode_1407cceb0* GetParent() const { return reinterpret_cast<TreeNode_1407cceb0*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode_1407cceb0* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree_1407cceb0
{
	TreeNode_1407cceb0* root;

	void BSTIntrusiveRBTree_Rotate(TreeNode_1407cceb0* a_node);
};

void Tree_1407cceb0::BSTIntrusiveRBTree_Rotate(TreeNode_1407cceb0* a_node)
{
	TreeNode_1407cceb0* pivot = a_node->left;
	TreeNode_1407cceb0* parent = a_node->GetParent();
	TreeNode_1407cceb0* inner = pivot->right;
	pivot->right = a_node;
	a_node->SetParent(pivot);
	a_node->left = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->right == a_node)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_1407cceb0

// @f4 0x1407ccf10
// BSResource::StreamRequestGetStreamKey<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTrai   bsresourcestreamer.h:24
namespace f4m_1407ccf20 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018();
};

struct Object
{
    uint8_t unknown000[0x10];
    SubObject* subObject;
};

void* BSResource_StreamRequestGetStreamKey(Object* object)
{
    SubObject* subObject = object->subObject;
    if (subObject != nullptr)
        return subObject->unknown018();
    return nullptr;
}
}   // namespace f4m_1407ccf20

// @f4 0x1407ccf30
// std::move<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainV   type_traits:1790
namespace f4m_1407ccf40 {
// Returns the object it is given unchanged.
void* std_move(void* self)
{
    return self;
}
}   // namespace f4m_1407ccf40

// @f4 0x1407ccf40
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:145
namespace f4m_1407ccf50 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1407ccf50

// @f4 0x1407ccff0
// BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>::Entry<BGSTerrainVisibil   bsresourceentry.h:140
namespace f4m_1407cd000 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407cd000

// @f4 0x1407cd050
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_1407cd060 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142d02380[];

struct _1407cd060_Derived;
extern "C" _1407cd060_Derived* DAT_145a545b8;

struct _1407cd060_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407cd060_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _1407cd060_Base1 {
    uint8_t pad[0x3280];
    _1407cd060_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _1407cd060_Base2 {
    uint64_t val;
};

struct _1407cd060_Derived : public _1407cd060_Base0, public _1407cd060_Base1, public _1407cd060_Base2 {
    // src: reasoned name
    _1407cd060_Derived();
};

_1407cd060_Derived::_1407cd060_Derived() {
    _1407cd060_Base2* b = (_1407cd060_Base2*)((char*)this + 0x3380);
    DAT_145a545b8 = b ? (_1407cd060_Derived*)((char*)b - 0x3380) : 0;
    vtbl = DAT_142d02380;
}
}   // namespace f4m_1407cd060

// @f4 0x1407cd0c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVi   bsresourceentrydb.h:486
namespace f4m_1407cd0d0 {
void* BSResource_DAP_Allocate(uint32_t size);

struct Atomic32_1407cd0d0
{
    volatile uint32_t v;
    Atomic32_1407cd0d0& operator=(const Atomic32_1407cd0d0& o) { v = o.v; return *this; }
};

struct Cell_1407cd0d0
{
    Cell_1407cd0d0() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_FUN_1407cd490
{
    Sub_FUN_1407cd490() throw();
    char storage[0x2500];
};

struct CellArray_1407cd0d0
{
    CellArray_1407cd0d0() throw() {}
    Cell_1407cd0d0 cells[128];
};

#pragma pack(push, 4)
struct Pool_1407cd0d0
{
    Pool_1407cd0d0* BSResource_EntryDBBase_ctor();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32_1407cd0d0 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_FUN_1407cd490 sub;        // 0x100
    CellArray_1407cd0d0 cells;      // 0x2600
    uint32_t tail;                  // 0x3200
};
#pragma pack(pop)

Pool_1407cd0d0* Pool_1407cd0d0::BSResource_EntryDBBase_ctor()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32_1407cd0d0 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = BSResource_DAP_Allocate(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_FUN_1407cd490::Sub_FUN_1407cd490();
    cells.CellArray_1407cd0d0::CellArray_1407cd0d0();
    tail = 0;
    return this;
}
}   // namespace f4m_1407cd0d0

// @f4 0x1407cd1a0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso
namespace f4m_1407cd1b0 {
// The callee initializes the object in place; this wrapper forwards it and returns the same object.
void BSTLocklessQueue_ObjQueueBase_ctor(void* self);

// src: reasoned name — forwards initialization to the callee and returns the same object.
void* InitAndReturnSelf(void* self) {
    BSTLocklessQueue_ObjQueueBase_ctor(self);
    return self;
}
}   // namespace f4m_1407cd1b0

// @f4 0x1407cd1c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVi   bstlocklessqueue.h:386
namespace f4m_1407cd1d0 {
namespace BGSTerrainVisibilityDataDB {

struct QueuedEntry {
    int64_t key0;
    int64_t key1;
    uint64_t data[6];

    QueuedEntry() {
        key0 = -1;
        key1 = -1;
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        data[3] = 0;
        data[4] = 0;
        data[5] = 0;
    }
};

__declspec(align(64)) struct PtrMultiProdCons {
    QueuedEntry* data[128];
    volatile uint32_t start;
    uint8_t padStart[0x7c];
    volatile uint32_t fetched;
    uint8_t padFetched[0x7c];
    volatile uint32_t end;
    uint8_t padEnd[0x7c];
    volatile uint32_t allocated;
    uint8_t padAllocated[0x7c];

    PtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

struct ObjQueueBase {
    QueuedEntry data[64];
    PtrMultiProdCons queued;
    PtrMultiProdCons free;

    ObjQueueBase();
};

} // namespace BGSTerrainVisibilityDataDB

extern void BSTLocklessQueue_PtrMultiProdCons_Add(
    BGSTerrainVisibilityDataDB::PtrMultiProdCons* queue,
    BGSTerrainVisibilityDataDB::QueuedEntry* entry);

// Initializes the lockless entry pool and free queue for terrain visibility data.
// src: RTTI (BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton)
BGSTerrainVisibilityDataDB::ObjQueueBase::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &data[i]);
    }
}
}   // namespace f4m_1407cd1d0

// @f4 0x1407cd3d0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso   bstlocklessqueue.h:193
namespace f4m_1407cd3e0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_1407cd3e0

// @f4 0x1407cd410
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:341
namespace f4m_1407cd420 {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* BSResource_DAP_Allocate(uint32_t size);

// src: reasoned name
struct AtomicValue_14066f5a0
{
    AtomicValue_14066f5a0(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066f5a0& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache_14066f5a0
{
    EntryCache_14066f5a0* BSResource_REntryCache_ctor();

    AtomicValue_14066f5a0 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache_14066f5a0* EntryCache_14066f5a0::BSResource_REntryCache_ctor()
{
    lock = AtomicValue_14066f5a0(0);
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_1407cd420

// @f4 0x1407cd480
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:441
namespace f4m_1407cd490 {
extern "C" unsigned char DAT_143749b00[];
void BSTLocklessQueue_ObjQueueBase_ctor(void*);
void BSFixedString_ctor(void*);

struct ObjQueueBase
{
    uint8_t data[0x1c00];
    ObjQueueBase()
    {
        BSTLocklessQueue_ObjQueueBase_ctor(this);
    }
};

struct BSFixedString
{
    void* data;
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }
};

struct Flag
{
    uint8_t v;
};

struct Entry
{
    Flag m0;
    BSFixedString m8;

    Entry()
        : m0()
        , m8()
    {
    }
};

struct Streamer
{
    uint8_t m0[0x400];
    ObjQueueBase m400;
    Entry m2000[64];
    int m2400;
    uint8_t pad2404[0x3c];
    __int64 m2440;
    __int64 m2448;
    void* m2450;
    void* m2458;
    void* m2460;
    void* m2468;
    void* m2470;
    void* m2478;
    int m2480;
    uint8_t pad2484[0x4];
    void* m2488;
    void* m2490;
    void* m2498;
    int m24a0;

    Streamer();
};

Streamer::Streamer()
    : m400()
{
    m2400 = 0;
    m2450 = 0;
    m2458 = 0;
    m2460 = 0;
    m2468 = 0;
    m2470 = 0;
    m2478 = 0;
    (&m2440)[0] = -1;
    (&m2448)[0] = -1;
    m2480 = 0;
    m2488 = 0;
    m2490 = 0;
    m24a0 = 0;
    (*(void**)&m2440) = 0;
    m2498 = DAT_143749b00;
    (*(void**)&m2448) = 0;
    memset(this, 0, 0x400);
}
}   // namespace f4m_1407cd490

// @f4 0x1407cd570
// BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_1407cd580 {
void BSFixedString_ctor_2(void*);

void* EntryDBTraits_CArgs_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1407cd580

// @f4 0x1407cd590
// BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_1407cd5a0 {
void BSFixedString_ctor_2(void*, void*);

void* EntryDBTraits_CArgs_ctor_2(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_ctor_2(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1407cd5a0

// @f4 0x1407cd5b0
// BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1407cd5c0 {
extern "C" void BSFixedString_ctor(void* string);

// A one-byte flag value.  src: reasoned name
struct Flag
{
    uint8_t m_uValue;
};

// src: reasoned name
struct Self
{
    Flag    m_kFlag;       // 0x00
    uint8_t m_auGap01[7];
    void*   m_pString;     // 0x08
};

// src: reasoned name — clears the flag and default-constructs the interned string.
Self* EntryDBTraits_CArgs_ctor_3(Self* self)
{
    self->m_kFlag = Flag();
    BSFixedString_ctor(&self->m_pString);
    return self;
}
}   // namespace f4m_1407cd5c0

// @f4 0x1407cd600
// BGSTerrainVisibilityDataDB::`anonymous namespace'::NameContext::NameContext   bgsterrainvisibilitydatadb.cpp:31
namespace f4m_1407cd610 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSTerrainVisibilityDataDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "vis\\");
	return apThis;
}
}   // namespace f4m_1407cd610

// @f4 0x1407cd670
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:149
namespace f4m_1407cd680 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_1407cd680

// @f4 0x1407cd7d0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::~EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_1407cd7e0 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern void* DAT_145a545b8;
extern unsigned char DAT_142d02380[];
void BSResource_EntryBucketQueue_Process(void*, void*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d02380;
    Object2* sub2 = (Object2*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            BSResource_EntryBucketQueue_Process(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145a545b8 = (void*)cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_1407cd7e0

// @f4 0x1407cd890
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BGSTerrainV   bsresourceentrydb.h:488
namespace f4m_1407cd8a0 {
// src: PC_PDB_2019 0x1407cd8a0
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Slot_1407cd8a0
{
    BSFixedString_FUN_141b41e60 name;       // 0x00
    void* extra;                            // 0x08
};

void BSResource_REntryCache_Clear(void* cache) throw();    // REntryCache::Clear
void BSResource_DAP_Deallocate(void* memory) throw();   // DAP::Deallocate

class EntryDB_1407cd8a0
{
public:
    void BSResource_EntryDBBase_dtor() throw();

    char pad00[0x80];
    char cache[8];                          // 0x80
    void* cacheBlock;                       // 0x88
    char pad90[0x2108 - 0x90];
    Slot_1407cd8a0 slots[64];               // 0x2108
};

void EntryDB_1407cd8a0::BSResource_EntryDBBase_dtor() throw()
{
    int i = 63;
    Slot_1407cd8a0* slot = slots + 64;
    do
    {
        --slot;
        slot->name.~BSFixedString_FUN_141b41e60();
    } while (--i >= 0);
    BSResource_REntryCache_Clear(cache);
    BSResource_DAP_Deallocate(cacheBlock);
}
}   // namespace f4m_1407cd8a0

// @f4 0x1407cd920
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:346
namespace f4m_1407cd930 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1407cd930

// @f4 0x1407cd940
// BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,   bsresourceentrydb.h:351
namespace f4m_1407cd950 {
struct EntryNode_1407cd950 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_1407cd950* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407cd950* apEntry);

struct QueueSlot_1407cd950 {
    EntryNode_1407cd950* pHead;
    EntryNode_1407cd950** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407cd950* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407cd950 {
    QueueSlot_1407cd950 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407cd950* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_1407cd950 {
    uint64_t aHeader[1248];
    BucketQueue_1407cd950 ReleaseQueue;
};

extern "C" EntryDBMgr_1407cd950* DAT_145a545b8;

struct RHandle_1407cd950 {
    EntryNode_1407cd950* pEntry;
    ~RHandle_1407cd950();
};

// src: PC_PDB_2019 0x1407cd950
RHandle_1407cd950::~RHandle_1407cd950() {
    EntryNode_1407cd950* entry = pEntry;
    if (entry) {
        EntryDBMgr_1407cd950* db = DAT_145a545b8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1407cd950

// @f4 0x1407cd9a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:449
namespace f4m_1407cd9b0 {
// addr: 0x1407cd9b0
// src: reasoned name (symbol map: ??1BSFixedString@@QEAA@XZ at 0x141b41e60)

struct Self_1407cd9b0
{
    char pad000[0x2408];
    char m_a2408[0x10];  // 0x2408
};

extern void BSFixedString_dtor(void* p);

void BSResource_Streamer_dtor(Self_1407cd9b0* self)
{
    int i = 0x3f;
    char* p = (char*)self + 0x2408;
    for (; i >= 0; --i)
    {
        p -= 0x10;
        BSFixedString_dtor(p);
    }
}
}   // namespace f4m_1407cd9b0

// @f4 0x1407cda00
// BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,   bsresourceentrydb.h:353
namespace f4m_1407cda10 {
// src: PC_PDB_2019 0x1407cda10

class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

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
    typedef Entry<BGSTerrainVisibilityData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>::operator=(Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* db = DAT_145a545b8;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407cda10

// @f4 0x1407cda80
// BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1407cda90 {
void BSFixedString_op_assign(void*, void*);

void* EntryDBTraits_CArgs_op_assign(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_op_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1407cda90

// @f4 0x1407cdc00
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1407cdc10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407cdc10

// @f4 0x1407cdc60
// BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1407cdc70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407cdc70

// @f4 0x1407cdce0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:365
namespace f4m_1407cdcf0 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_op_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    BSFixedString_op_assign(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1407cdcf0

// @f4 0x1407cdd30
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:562
namespace f4m_1407cdd40 {
struct _1407cdd40_VolInt {
    volatile long v;
    _1407cdd40_VolInt() {}
    explicit _1407cdd40_VolInt(long x) : v(x) {}
};

static __forceinline long _1407cdd40_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1407cdd40_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1407cdd40_Lock* self, void* arg);
}


struct _1407cdd40_Lock {
    _1407cdd40_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1407cdd40_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1407cdd40_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1407cdd40
    void WithReadLock_1407cdd40(void* arg);
};


void _1407cdd40_Lock::WithReadLock_1407cdd40(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1407cdd40

// @f4 0x1407cdde0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:296
namespace f4m_1407cddf0 {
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

extern Entry DAT_1436cb104;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436cb104);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb104 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1407cddf0

// @f4 0x1407cde60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:92
namespace f4m_1407cde70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1407cde70

// @f4 0x1407cdef0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:167
namespace f4m_1407cdf00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1407cdf00

// @f4 0x1407cdf70
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:176
namespace f4m_1407cdf80 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_1407cdf80

// @f4 0x1407cdfa0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso   bstlocklessqueue.h:218
namespace f4m_1407cdfb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1407cdfb0 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1407cdfb0(LockFreePointerRing1407cdfb0* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1407cdfb0

// @f4 0x1407ce0b0
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:554
namespace f4m_1407ce0c0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407ce0c0

// @f4 0x1407ce120
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::CallFactoryCreate   bsresourceentrydb.h:615
namespace f4m_1407ce130 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BGSTerrainVisibilityDataDB_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    BGSTerrainVisibilityDataDB_DBTraits_Create(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace f4m_1407ce130

// @f4 0x1407ce160
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_1407ce170 {
struct EntryNode_1407ce170 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1407ce170* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1407ce170* apEntry);

struct QueueSlot_1407ce170 {
    EntryNode_1407ce170* pHead;
    EntryNode_1407ce170** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407ce170* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1407ce170 {
    QueueSlot_1407ce170 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407ce170* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407ce170 {
    uint64_t aHeader[1216];
    BucketQueue_1407ce170 CancelQueue;

    void CancelEntry(EntryNode_1407ce170* apEntry);
};

// src: PC_PDB_2019 0x1407ce170
void EntryDBBase_1407ce170::CancelEntry(EntryNode_1407ce170* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407ce170

// @f4 0x1407ce1b0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1407ce1c0 {
// src: PC_PDB_2019 0x1407ce1c0
namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits;
}

namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
    };

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <class Traits>
    class __declspec(align(256)) EntryDBBase
    {
    protected:
        void EmptyLoadQueue();
    };

    template <class Traits>
    class EntryDB :
        public IEntryDB,
        public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        virtual void CancelLoads();
    };

    // src: PC_PDB_2019 0x1407ce1c0
    template <>
    void EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::CancelLoads()
    {
        EmptyLoadQueue();
    }
}
}   // namespace f4m_1407ce1c0

// @f4 0x1407ce1c0
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:367
namespace f4m_1407ce1d0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1407ce1d0

// @f4 0x1407ce310
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso   bstlocklessqueue.h:202
namespace f4m_1407ce320 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1407ce320

// @f4 0x1407ce350
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:756
namespace f4m_1407ce360 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1407ce360

// @f4 0x1407ce410
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:346
namespace f4m_1407ce420 {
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
}   // namespace f4m_1407ce420

// @f4 0x1407ce630
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:770
namespace f4m_1407ce640 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1407ce640

// @f4 0x1407ce6b0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_1407ce6c0 {
extern "C" void* BSResource_ID_ctor(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407ce6c0(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407ce6c0[2];
    return BSResource_EntryDBBase_Demand(static_cast<char*>(a0) + 0x100, a1,
                 BSResource_ID_ctor(&resolved_1407ce6c0[0]), a2, a3, a4);
}
}   // namespace f4m_1407ce6c0

// @f4 0x1407ce720
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_1407ce730 {
struct FUN_1407ce730_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_1407ce730_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_1407ce730_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1407ce730

// @f4 0x1407ce830
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_1407ce840 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_2(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand(target, arg2, BSResource_ID_ctor(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1407ce840

// @f4 0x1407ce890
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_1407ce8a0 {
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
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BGSTerrainVisibilityDataDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        BGSTerrainVisibilityDataDB_DBTraits_Create(&found, name, extra, &second->field_20);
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
}   // namespace f4m_1407ce8a0

// @f4 0x1407ce9b0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_1407ce9c0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_1407ce9c0

// @f4 0x1407ce9c0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_1407ce9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_1407ce9d0

// @f4 0x1407cead0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_1407ceae0 {
void BSResource_EntryBucketQueue_Process(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_1407ceae0

// @f4 0x1407ceaf0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_1407ceb00 {
extern "C" void BSResource_EntryBucketQueue_Process(void* target, void** pptr);

struct _1407ceb00_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _1407ceb00_Obj {
    uint8_t pad00[0x100];
    _1407ceb00_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407ceb00(_1407ceb00_Obj* self, bool all) {
    if (all) {
        _1407ceb00_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process(&p->target, &ptr);
        }
    } else {
        _1407ceb00_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process(&p->target, &ptr);
    }
}
}   // namespace f4m_1407ceb00

// @f4 0x1407ceb70
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_1407ceb80 {
void BSResource_EntryBucketQueue_Process(void* arg0, void* arg1);

void BSResource_EntryDB_FlushReleases(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process((char*)p + 0x2600, &local);
}
}   // namespace f4m_1407ceb80

// @f4 0x1407cebb0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_1407cebc0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407cebc0

// @f4 0x1407cec70
// BSTSingletonSDM<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1407cec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a545b8;
extern SingletonSource DAT_145a545c0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a545b8)
        DAT_145a545b8 = BSResource_EntryDB_ctor(&DAT_145a545c0);
}
}   // namespace f4m_1407cec80

// @f4 0x1407ceca0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_1407cecb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a545b8;
extern SingletonSource DAT_145a545c0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_145a545b8)
        DAT_145a545b8 = BSResource_EntryDB_ctor(&DAT_145a545c0);
}
}   // namespace f4m_1407cecb0

// @f4 0x1407cecd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:94
namespace f4m_1407cece0 {
class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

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
            BGSTerrainVisibilityData*,
            BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1407cece0
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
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
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_1407cece0

// @f4 0x1407ceee0
// BSTSingletonSDM<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1407ceef0 {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* g_145a545b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a545b8) {
        g_145a545b8->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        g_145a545b8 = nullptr;
    }
}
}   // namespace f4m_1407ceef0

// @f4 0x1407cef10
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1407cef20 {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* g_145a545b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>>>>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a545b8) {
        g_145a545b8->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        g_145a545b8 = nullptr;
    }
}
}   // namespace f4m_1407cef20

// @f4 0x1407cf0e0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSReso   bstlocklessqueue.h:289
namespace f4m_1407cf0f0 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1407cf0f0 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1407cf0f0(LockFreePointerRing1407cf0f0* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1407cf0f0

// @f4 0x1407cf190
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:69
namespace f4m_1407cf1a0 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSResource_REntryCache_NoOpFunctor() {}
}   // namespace f4m_1407cf1a0

// @f4 0x1407cf1a0
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:66
namespace f4m_1407cf1b0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407cf1b0

// @f4 0x1407cf1b0
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:68
namespace f4m_1407cf1c0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1407cf1c0

// @f4 0x1407cf1c0
// BSResource::EntryQueue<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> >   bsresourceentryqueue.h:71
namespace f4m_1407cf1d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1407cf1d0

// @f4 0x1407cf6e0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:273
namespace f4m_1407cf6f0 {
// src: PC_PDB_2019 0x1407cf6f0

struct TerrainVisibilityEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct TerrainStreamRequest {
    uint8_t unk00[0x10];
    TerrainStreamRequest* left;      // +0x10
    TerrainStreamRequest* right;     // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;                // +0x28
    void** unk30;                    // +0x30
    TerrainVisibilityEntry* pEntry;  // +0x38
};

extern "C" void BSTIntrusiveRBTree_Remove(TerrainStreamRequest* pReq);

struct TerrainVisibilityStreamer {
    uint8_t unk00[0x2490];
    TerrainStreamRequest* root; // +0x2490
    void* unk2498;              // +0x2498
    uint32_t count;             // +0x24a0

    TerrainStreamRequest* PruneHeadProcessed(TerrainStreamRequest** ppOut);
};

TerrainStreamRequest* TerrainVisibilityStreamer::PruneHeadProcessed(TerrainStreamRequest** ppOut) {
    TerrainStreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        TerrainStreamRequest* c = cur;
        TerrainStreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                TerrainStreamRequest* pNode = reinterpret_cast<TerrainStreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *ppOut;
        *ppOut = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1407cf6f0

// @f4 0x1407cfa00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_1407cfa10 {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};

class BGSTerrainVisibilityData;

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 64> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BGSTerrainVisibilityDataDB)
namespace BGSTerrainVisibilityDataDB {

struct DBTraits
{
    typedef BGSTerrainVisibilityData* T;

    struct ArgsType
    {
    };
};

}   // namespace BGSTerrainVisibilityDataDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,
                                  BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TerrainVisibilityEntryDBTraits;

// src: PC_PDB_2019 0x1407cfa10
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<TerrainVisibilityEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const BGSTerrainVisibilityDataDB::DBTraits::ArgsType& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1407cfa10

// @f4 0x1407cfaf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_1407cfb00 {
// BSResource::EntryDBBase<...>::BSResource_EntryDBBase_Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0xc00
};

struct EntryDBBase
{
    char             m_pad00[0x2600];
    EntryBucketQueue ReleaseQueue;      // +0x2600

    void BSResource_EntryDBBase_Release(Entry *apEntry);
};

void EntryDBBase::BSResource_EntryDBBase_Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push(bucket, apEntry);
}
}   // namespace f4m_1407cfb00

// @f4 0x1407cfb40
// BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,   bsresourceentrydb.h:315
namespace f4m_1407cfb50 {
class TESForm;

struct HistoryEntry {
    void* unk00;
    void* unk08;
    void* unk10;

    void BSResource_EntryQueue_Push(TESForm* form);
};

// 128-entry ring of history entries followed by the current frame index.
struct HistoryRing {
    HistoryEntry entries[128];
    uint32_t frame;   // +0xC00
};

struct HistoryManager {
    // The ring lives at +0x2700 of the manager.
    HistoryRing& GetRing() { return *reinterpret_cast<HistoryRing*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern HistoryManager* DAT_145a545b8;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TESForm* form);

// Records the form in the previous frame's history entry when it qualifies.
void BSResource_RHandleType_Release(TESForm* form)
{
    if (form) {
        HistoryManager* manager = DAT_145a545b8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(form)) {
            HistoryRing& ring = manager->GetRing();
            uint32_t previous = ring.frame + 127;
            const uint32_t* index = &previous;
            ring.entries[*index & 127].BSResource_EntryQueue_Push(form);
        }
    }
}
}   // namespace f4m_1407cfb50

// @f4 0x1407cfd50
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:204
namespace f4m_1407cfd60 {
struct _1407cfd60_Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove(_1407cfd60_Node** root, _1407cfd60_Node** fixNode, _1407cfd60_Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(_1407cfd60_Node** root, _1407cfd60_Node** fixNode, _1407cfd60_Node** fixParent);

struct _1407cfd60_Node {
    uint8_t pad_0[0x10];
    _1407cfd60_Node* left;
    _1407cfd60_Node* right;
    _1407cfd60_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1407cfd60(_1407cfd60_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1407cfd60_Node** rootPtr = z->root;
    _1407cfd60_Node* leftNode = z->left;
    _1407cfd60_Node* y = z;
    _1407cfd60_Node* fixNode;
    _1407cfd60_Node* fixParent;
    _1407cfd60_Node* fn;
    _1407cfd60_Node* fp;
    _1407cfd60_Node* nRight;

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
        fp = (_1407cfd60_Node*)(z->parentColor & ~(uintptr_t)1);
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
            fp = (_1407cfd60_Node*)(y->parentColor & ~(uintptr_t)1);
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
        _1407cfd60_Node* zParent = (_1407cfd60_Node*)(z->parentColor & ~(uintptr_t)1);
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
}   // namespace f4m_1407cfd60

// @f4 0x1407cfef0
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:105
namespace f4m_1407cff00 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_1407cff00

// @f4 0x1407cff70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:881
namespace f4m_1407cff80 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436cb104;

struct _1407cff80_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1407cff80 {
    uint64_t f00;
    _1407cff80_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1407cff80_Page {
    _1407cff80_Entry* items[128];
    _1407cff80_Page* next;
};

struct _1407cff80_Iter {
    _1407cff80_Entry** cur;
    _1407cff80_Page* page;

    _1407cff80_Iter(_1407cff80_Entry** c, _1407cff80_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1407cff80_Iter& o) const { return cur != o.cur; }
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

struct _1407cff80_Alloc {
    uint64_t unk00;
    _1407cff80_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _1407cff80_ChunkQueue {
    _1407cff80_Alloc alloc;
    _1407cff80_Page* head;
    _1407cff80_Page** tailNext;
    _1407cff80_Page* tail;
    _1407cff80_Page* freeList;
    _1407cff80_Entry** tailEnd;
    _1407cff80_Entry** headPtr;
    uint32_t count;

    _1407cff80_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1407cff80_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _1407cff80_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1407cff80_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1407cff80_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_1407cff80_Page));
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
                headPtr = (_1407cff80_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1407cff80_Entry** EndPtr() const {
        _1407cff80_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1407cff80_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1407cff80_Iter(EndPtr(), NULL)
            : _1407cff80_Iter(head ? headPtr : NULL, head);
    }

    _1407cff80_Iter End() const {
        return _1407cff80_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1407cff80::RehashClearTombstones() {
    if (count != 0) {
        _1407cff80_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1407cff80_Entry* const* slot = &buckets[i];
            _1407cff80_Entry* e = *slot;
            if (e && e != (_1407cff80_Entry*)&DAT_1436cb104) {
                _1407cff80_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1407cff80_Iter it = queue.Begin();
        _1407cff80_Iter end = queue.End();
        while (it != end) {
            _1407cff80_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1407cff80_Entry** b = buckets;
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
}   // namespace f4m_1407cff80

// @f4 0x1407d01f0
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_1407d0200 {
struct Token_1407d0200 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407d0200 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407d0200* BSResource_ID_ctor(Token_1407d0200* output);
int BSResource_EntryDBBase_Request(void* inner, void* first, Token_1407d0200* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_Request(Owner_1407d0200* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407d0200 token;
    int result = BSResource_EntryDBBase_Request(owner->inner, first, BSResource_ID_ctor(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407d0200

// @f4 0x1407d0280
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_1407d0290 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407d0290

// @f4 0x1407d0380
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_1407d0390 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Request(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_2(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Request(object, source, BSResource_ID_ctor(&local), context, flag, value, extra);
}
}   // namespace f4m_1407d0390

// @f4 0x1407d03f0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:460
namespace f4m_1407d0400 {
// Provider with a virtual query in slot 3.
struct Provider {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t field_00;
    uint64_t field_08;
    Provider* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add(Table* table, Entry* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &name->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = binding->provider != nullptr ? binding->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(kind) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = binding;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    BSTLocklessQueue_PtrMultiProdCons_Add(&registry->table, entry);
    return true;
}
}   // namespace f4m_1407d0400

// @f4 0x1407d04e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_1407d04f0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1407d04f0

// @f4 0x1407d0570
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:478
namespace f4m_1407d0580 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TerrainVisibilityStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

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
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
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

// src: RTTI and modding community. The BGSTerrainVisibilityDataDB entry database forwards its load-priority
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

} // namespace TerrainVisibilityStreaming
}   // namespace f4m_1407d0580

// @f4 0x1407d0960
// BSTObjectArena<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> *,BSTObje   bstobjectarena.h:72
namespace f4m_1407d0970 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1407d0970

// @f4 0x1407d09f0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:325
namespace f4m_1407d0a00 {
// Ordered key of a tree node: compared by major, then by minor.
struct TreeKey
{
    uint64_t major;
    uint64_t minor;
};

struct TreeNode
{
    TreeKey key;
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    int64_t balance;
};

// Shared node used in place of a null node when reading keys.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue;

struct Tree
{
    TreeNode* root;
    TreeNode* first;
    void BSTIntrusiveRBTree_Insert(TreeNode* node, TreeNode*& result);
};

struct TreeOwner
{
    void BSResource_Streamer_ScheduleRequest(TreeNode* node);
};

struct NodeRef
{
    TreeNode* node;
    NodeRef(TreeNode* n) : node(n) {}
};

inline const TreeKey& KeyOf(TreeNode* node)
{
    const NodeRef& ref = node ? NodeRef(node) : NodeRef(&BSResource_StreamerTraits_MaxKeyValue);
    return ref.node->key;
}

inline bool Less(const TreeKey& lhs, const TreeKey& rhs)
{
    return ((lhs.major == rhs.major) & (lhs.minor < rhs.minor)) | (lhs.major < rhs.major);
}

// Inserts a node into the owner's tree, keeping the cached smallest node up to date.
void TreeOwner::BSResource_Streamer_ScheduleRequest(TreeNode* node)
{
    TreeNode*& first = *reinterpret_cast<TreeNode**>(reinterpret_cast<char*>(this) + 0x2490);
    if (Less(KeyOf(node), KeyOf(first)))
        first = node;
    TreeNode* result;
    reinterpret_cast<Tree*>(reinterpret_cast<char*>(this) + 0x2488)->BSTIntrusiveRBTree_Insert(node, result);
}
}   // namespace f4m_1407d0a00

// @f4 0x1407d0a80
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:311
namespace f4m_1407d0a90 {
struct TreeNode_1407d0a90 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1407d0a90* next;
};

struct NodePtr_1407d0a90 {
    TreeNode_1407d0a90* p;
    NodePtr_1407d0a90(TreeNode_1407d0a90* x) : p(x) {}
    NodePtr_1407d0a90(const NodePtr_1407d0a90& o) : p(o.p) {}
};

extern TreeNode_1407d0a90 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1407d0a90* node, TreeNode_1407d0a90** outInserted);

struct Owner_1407d0a90 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1407d0a90* minNode;
};

static inline bool KeyLess_1407d0a90(const TreeNode_1407d0a90* a, const TreeNode_1407d0a90* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1407d0a90(Owner_1407d0a90* owner, TreeNode_1407d0a90** listHead) {
    TreeNode_1407d0a90* node = *listHead;
    while (node != 0) {
        TreeNode_1407d0a90* next = node->next;
        NodePtr_1407d0a90 curMin = owner->minNode ? NodePtr_1407d0a90(owner->minNode) : NodePtr_1407d0a90(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1407d0a90(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1407d0a90* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1407d0a90

// @f4 0x1407d0b40
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BG   bstintrusiverbtree.h:349
namespace f4m_1407d0b50 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_1407d0b50

// @f4 0x1407d0c70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:814
namespace f4m_1407d0c80 {
struct HashKey_1407d0c80
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407d0c80** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407d0c80* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407d0c80** BSResource_REntryCache_Search(HashTable* table, const HashKey_1407d0c80* key, HashKey_1407d0c80* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407d0c80** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407d0c80** slot = &table->entries[index];
        HashKey_1407d0c80* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_1407d0c80

// @f4 0x1407d0ed0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>   bsresourceentrycache.h:156
namespace f4m_1407d0ee0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1407d0ee0 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_1407d0ee0* lockVal, uint32_t* spinCount) {
    LockVal_1407d0ee0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1407d0ee0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1407d0ee0

// @f4 0x1407d0f90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB:   bsresourcestreamer.h:352
namespace f4m_1407d0fa0 {
struct Object;

struct Object
{
	char pad00[0x2490];
	unsigned __int64 u2490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate(unsigned __int64);
void BSTIntrusiveRBTree_Remove(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u2490)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate(auiArg1);
	apThis->u2490 = r0;
	}
	BSTIntrusiveRBTree_Remove(auiArg1);
}
}   // namespace f4m_1407d0fa0

// @f4 0x1407d1000
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1407d1010 {
// Returns the null value.
int32_t BSResource_EntryDB_UserFlush()
{
    return 0;
}
}   // namespace f4m_1407d1010

// @f4 0x142a67e10
// BGSTerrainVisibilityDataDB::`anonymous namespace'::`dynamic initializer for 'ExtensionID''   bgsterrainvisibilitydatadb.cpp:40
namespace f4m_142a67e20 {
extern unsigned char DAT_145a545a8[];
void BSResource_ID_ctor(void*, const char*);

void BGSTerrainVisibilityDataDB_init_ExtensionID()
{
    BSResource_ID_ctor(DAT_145a545a8, ".vis");
}
}   // namespace f4m_142a67e20
