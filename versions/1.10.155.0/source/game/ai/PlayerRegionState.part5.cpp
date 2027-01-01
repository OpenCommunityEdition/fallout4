#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>

// @f4 0x140f01860
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f01870 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f01870

// @f4 0x140f018b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f018c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f018c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f018c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f018c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f018c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f018c0** item)
{
    EntryManager140f018c0* manager = DAT_1458cd0a0;
    Entry140f018c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f018c0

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

// @f4 0x140f02390
// <lambda_fe015366ee560951397df2a86eda92e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f023a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fe015366_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f023a0

// @f4 0x140f02410
// <lambda_5475a809c55a6e8444430dda77c60d06>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f02420 {
extern "C" {
    extern void* DAT_1438ccfd0;
    void BSResource_Streamer_RescheduleEntry_3(void* queue, void* item, uint32_t id);
}

struct PendingItem {
    void* item;
};

struct Source {
    uint32_t id;
};

bool lambda_5475a809_op_call(Source* self, PendingItem* pending)
{
    void* item = pending->item;
    uint32_t id = self->id;
    if (!item) return false;
    BSResource_Streamer_RescheduleEntry_3(&((char*)DAT_1438ccfd0)[0x200], item, id);
    return false;
}
}   // namespace f4m_140f02420

// @f4 0x140f024a0
// <lambda_4afbf95bc53886cb39096576da45e331>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f024b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4afbf95b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f024b0

// @f4 0x140f024c0
// <lambda_4afbf95bc53886cb39096576da45e331>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f024d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_4afbf95b(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140f024d0

// @f4 0x140f02510
// <lambda_917d5d8422397090fbdf8b114d257e6f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f02520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_917d5d84_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f02520

// @f4 0x140f02560
// <lambda_917d5d8422397090fbdf8b114d257e6f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f02570 {
struct Asset
{
    void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct AssetRegistry;
struct AssetManager
{
    unsigned char managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->flags & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&manager->registry, asset);
        (void)asset->flags;
    }
}

bool lambda_917d5d84(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140f02570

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

// @f4 0x142aacf90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aacfa0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aacfa0

// @f4 0x142aacfa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aacfb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aacfb0

// @f4 0x142aacfb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aacfc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aacfc0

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

// @f4 0x142aad020
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aad030 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aad030

// @f4 0x142aad030
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aad040 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aad040

// @f4 0x142aad050
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aad060 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aad060

// @f4 0x142aad070
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aad080 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aad080

// @f4 0x142aad090
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aad0a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aad0a0

// @f4 0x142aad0b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aad0c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac8e04;
extern float DAT_145ac8e08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac8e04 = fBS2HkScaleSC_f;
	DAT_145ac8e08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aad0c0

// @f4 0x142aad0e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aad0f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac8df4;
extern float DAT_145ac8df8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac8df4 = fHk2BSScaleSC;
	DAT_145ac8df8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aad0f0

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

// @f4 0x142be4450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be4460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be4460

// @f4 0x142be4460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be4470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be4470

// @f4 0x142be4470
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be4480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be4480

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
