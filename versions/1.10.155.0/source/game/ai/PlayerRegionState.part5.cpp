#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>

// @f4 0x140f019f0
// PlayerRegionState::~PlayerRegionState   playerregionstate.cpp:63
namespace f4m_140f01a00 {
uint64_t BSTEventSource_UnregisterSink(uint64_t, uint64_t);
uint64_t PlayerRegionState_Data_dtor(uint64_t);
uint64_t BSTEventSource_UnregisterSink_2(uint64_t, uint64_t);

extern unsigned char DAT_142d46158[];
extern unsigned char DAT_142d46170[];
extern uint64_t DAT_1458cf080;
extern unsigned char DAT_142d33f18[];
extern uint64_t DAT_1458d3300;
extern unsigned char DAT_142d2a2a8[];

uint64_t PlayerRegionState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d46158);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d46170);
    const uint64_t value3 = DAT_1458cf080;
    BSTEventSource_UnregisterSink(value3, arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (value5 == 0) {
        const uint64_t callResult2 = PlayerRegionState_Data_dtor(arg1 + 0x18);
        DAT_1458d3300 = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d33f18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
        return reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
    }
    const uint64_t callResult2 = BSTEventSource_UnregisterSink_2(value5, arg1);
    PlayerRegionState_Data_dtor(arg1 + 0x18);
    DAT_1458d3300 = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d33f18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
    return reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
}
}   // namespace f4m_140f01a00

// @f4 0x140f01c10
// PlayerRegionState::GetRegionSoundsCopy   playerregionstate.cpp:343
namespace f4m_140f01c20 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_CopyTo(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x18 behind a reader/writer lock
// at +0x68 (the same shape as the locked entry list of the 0x140510000 block, other offsets).
class LockedEntryTable {
public:
    void PlayerRegionState_GetRegionSoundsCopy(TableVisitor& visitor);

    char unk00[0x18];
    TableEntryArray entries;  // 18
    char unk30[0x38];
    BSReadWriteLock lock;     // 68
};

// Visits every entry while holding the read lock.
void LockedEntryTable::PlayerRegionState_GetRegionSoundsCopy(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_CopyTo(visitor);
}
}   // namespace f4m_140f01c20

// @f4 0x140f027c0
// BSTArray<TESRegion *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::RegionSetIntersectTester>   bstarray.h:676
namespace f4m_140f027d0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct TESRegionPointList;  // src: PDB 1.10.155

// One entry in the region's point-list chain. src: PDB 1.10.155
struct RegionPointEntry {
    TESRegionPointList* pointList;  // +0x00
    RegionPointEntry* next;         // +0x08
};

// TESRegion  src: PDB 1.10.155
struct TESRegion {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    char pad0[0x10];
    uint32_t flags;  // +0x10
    char pad14[0x14];
    RegionPointEntry* pointLists;  // +0x28
};

// TESRegionPointList::IsInsideRegion  src: PDB 1.10.155
extern "C" bool TESRegionPointList_IsInsideRegion(TESRegionPointList* pointList, const void* testPoint);

// The array of regions to test. src: PDB 1.10.155
struct RegionArray {
    TESRegion** data;  // +0x00
    char pad08[8];     // +0x08
    uint32_t size;     // +0x10
};

// BSTArrayConstIterator<TESRegion*>  src: PDB 1.10.155
struct RegionIterator {
    TESRegion* operator*() const { return *p; }
    void operator++() { ++p; }
    bool operator!=(const RegionIterator& other) const { return p != other.p; }

    TESRegion** p;
};

// `anonymous namespace'::RegionSetIntersectTester  src: PDB 1.10.155
struct RegionSetIntersectTester {
    const void* testPoint;  // +0x00
    bool bInsideARegion;    // +0x08
};

// BSTArray<TESRegion*,BSTArrayHeapAllocator>::ForEach<RegionSetIntersectTester>  // src: PC_PDB_2019 0x140f027d0
BSContainer::ForEachResult BSTArray_ForEach(RegionArray* array, RegionSetIntersectTester* functor)
{
    RegionIterator it;
    TESRegion** end;
    if (array->size == 0)
        it.p = nullptr;
    else
        it.p = array->data;
    if (array->size == 0)
        end = nullptr;
    else
        end = array->data + array->size;
    if (it.p != end)
    {
        BSContainer::ForEachResult result;
        do
        {
            if (!(*it)->IsDeleted())
            {
                RegionPointEntry* entry = (*it)->pointLists;
                if (!functor->bInsideARegion)
                {
                    do
                    {
                        if (entry == nullptr)
                            break;
                        if (entry->next == nullptr && entry->pointList == nullptr)
                            break;
                        functor->bInsideARegion = TESRegionPointList_IsInsideRegion(entry->pointList, functor->testPoint);
                        entry = entry->next;
                    } while (!functor->bInsideARegion);
                }
            }
            result = (functor->bInsideARegion == false) ? BSContainer::kContinue : BSContainer::kStop;
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it.p != end);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f027d0

// @f4 0x140f02a30
// PlayerRegionState::`scalar deleting destructor'
namespace f4m_140f02a40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerRegionState;

void PlayerRegionState_dtor(PlayerRegionState* object);  // PlayerRegionState's destructor

// src: RTTI (slot 0 of PlayerRegionState's vtable, .?AVPlayerRegionState@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerRegionState* object, unsigned int flags)
{
    PlayerRegionState_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f02a40

// @f4 0x142aacf50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aacf60 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aacf60

// @f4 0x142aacf80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aacf90 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aacf90

// @f4 0x142aacfc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aacfd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aacfd0

// @f4 0x142aacfd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aacfe0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aacfe0

// @f4 0x142be43f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4400 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be4400() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be4400

// @f4 0x142be4480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be4490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be4490

// @f4 0x142be4490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be44a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be44a0
