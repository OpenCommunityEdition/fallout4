#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140834e10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140834e20 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834e20

// @f4 0x140834e60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140834e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140834e70

// @f4 0x140834eb0
// AttractionObjectLOSManager::AttractionObjectLOSManager   attractionobjectlos.cpp:70
namespace f4m_140834ec0 {
class AttractionObjectLOSManager;
extern AttractionObjectLOSManager* DAT_145a59110;
extern unsigned char DAT_14374d014;
struct AttractionCacheEntry;
struct AttractionCacheMap
{
    unsigned char mapTraits[8];
    unsigned char tableTraits[4];
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    unsigned char allocator[8];
    AttractionCacheEntry* pTable;
    AttractionCacheMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14374d014), pTable(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AttractionCacheArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() { owningThread=0;lockCount=0; } };
struct AttractionSingleton
{
    unsigned char storage;
    AttractionSingleton() { DAT_145a59110 = reinterpret_cast<AttractionObjectLOSManager*>(this); }
};
class AttractionObjectLOSManager : public AttractionSingleton
{
    AttractionCacheMap CachedAttractionObjectLOSMap;
    AttractionCacheArray QueuedCachedAttractionObjectLOSArray;
    ConstructedSpinLock AttractionObjectLOSQueueLock;
public:
    AttractionObjectLOSManager();
    void Clear();
};
// src: PC_PDB_2019 0x140834ec0
AttractionObjectLOSManager::AttractionObjectLOSManager() : AttractionObjectLOSQueueLock(ConstructedSpinLock()) { Clear(); }
}   // namespace f4m_140834ec0

// @f4 0x140834f20
// AttractionObjectLOSManager::~AttractionObjectLOSManager   attractionobjectlos.cpp:76
namespace f4m_140834f30 {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member38_Object k38;
};

extern unsigned __int64 DAT_145a59110;
void AttractionObjectLOSManager_Clear();
unsigned __int64 BSTArray_dtor(void*);
unsigned __int64 BSTScatterTableBase_dtor(void*);

void AttractionObjectLOSManager_dtor(Object* apThis)
{
	AttractionObjectLOSManager_Clear();
	unsigned __int64 r1 = BSTArray_dtor(&apThis->k38);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = BSTScatterTableBase_dtor(&apThis->k10);
	unsigned __int64 v1 = r2;
	DAT_145a59110 = 0;
}
}   // namespace f4m_140834f30

// @f4 0x140834f60
// AttractionObjectLOSManager::Clear   attractionobjectlos.cpp:82
namespace f4m_140834f70 {
extern "C" {
    extern uint32_t DAT_145a590e0;
    extern uint32_t DAT_145a590e4;
}

struct RefObject_140834f70
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                       
};

struct TargetEntry_140834f70
{
    uint64_t unk00;                      
    RefObject_140834f70* ref;            
    uint64_t handle;                     
};

// src: PC_PDB_2019 0x140834f70
class AttractionObjectLOSManager
{
public:
    void Clear();

    uint8_t unk00[0x14];
    uint32_t count;
    uint32_t count18;
    uint32_t count1c;
    uint8_t unk20[0x10];
    TargetEntry_140834f70* entries;
    BSTArrayHeapAllocator items;
    uint32_t itemCount;
    uint32_t unk4c;
    BSSpinLock lock;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(TargetEntry_140834f70* entry, RefObject_140834f70** ref);

static inline void ReleaseRef_140834f70(RefObject_140834f70* ref)
{
    if (ref) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&ref->refCount);
        if (newRefCount == 0)
            ref->unk08();
    }
}

void AttractionObjectLOSManager::Clear()
{
    this->lock.Lock();

    RefObject_140834f70** items = static_cast<RefObject_140834f70**>(this->items.data);
    if (items)
    {
        uint32_t count = this->itemCount;
        if (count)
        {
            for (uint64_t index = count; index != 0; --index)
            {
                ReleaseRef_140834f70(*items);
                ++items;
            }
        }
        this->items.Deallocate();
        this->itemCount = 0;
    }
    this->lock.Unlock();

    uint32_t threadId = GetCurrentThreadId();
    if (DAT_145a590e0 == threadId)
    {
        _InterlockedIncrement((long*)&DAT_145a590e4);
    }
    else
    {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange((long*)&DAT_145a590e4, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_145a590e0 = threadId;
        _mm_mfence();
    }

    TargetEntry_140834f70* entry = this->entries;
    if (entry)
    {
        uint32_t count = this->count;
        while (count)
        {
            --count;
            if (entry->handle)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->ref);
                RefObject_140834f70* ref = entry->ref;
                entry->handle = 0;
                ReleaseRef_140834f70(ref);
            }
            ++entry;
        }
    }
    else
    {
        this->count = 0;
    }
    this->count18 = this->count;
    this->count1c = this->count;

    uint32_t lockCount = DAT_145a590e4;
    uint32_t remaining = lockCount - 1;
    if (remaining == 0)
    {
        DAT_145a590e0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a590e4, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a590e4);
    }
}
}   // namespace f4m_140834f70

// @f4 0x140835ae0
// <lambda_81dd6ffd22bdc50bf40637b114233cf7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140835af0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_81dd6ffd_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140835af0

// @f4 0x140835b60
// <lambda_248191deaf3a471fd041eee00d3cbc6e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140835b70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_248191de_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140835b70

// @f4 0x140835bf0
// <lambda_9182a2a1da1cb3969a362b237394e70d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140835c00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9182a2a1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140835c00

// @f4 0x140835c10
// <lambda_9182a2a1da1cb3969a362b237394e70d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140835c20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9182a2a1(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140835c20

// @f4 0x140835c60
// <lambda_21799a7cbfcd95b93cd8715b9a4e418c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140835c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140835c70

// @f4 0x140835cb0
// <lambda_21799a7cbfcd95b93cd8715b9a4e418c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140835cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c(ManagedObject* const& object)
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
}   // namespace f4m_140835cc0

// @f4 0x140835d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:606
namespace f4m_140835d60 {
struct RefObj_140835d60 {
    virtual ~RefObj_140835d60();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140835d60 {
    RefObj_140835d60* ptr;

    __forceinline ~NiPtr_140835d60() {
        RefObj_140835d60* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140835d60 {
    uint64_t key;
    NiPtr_140835d60 value;
    ScatterEntry_140835d60* next;

    __forceinline ~ScatterEntry_140835d60() {
        next = 0;
    }
};

struct AlwaysMatch_140835d60 {};

struct ScatterTable_140835d60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140835d60* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140835d60* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140835d60* pred);
};

// src: PC_PDB_2019 0x140835d60
bool ScatterTable_140835d60::ConditionalRemoveAt(ScatterEntry_140835d60* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140835d60* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140835d60* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140835d60* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140835d60* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140835d60();
                    } else {
                        cur->~ScatterEntry_140835d60();
                        memcpy_s(cur, sizeof(ScatterEntry_140835d60), next, sizeof(ScatterEntry_140835d60));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140835d60

// @f4 0x140836970
// AttractionObjectLOSUtils::CacheEntry::`scalar deleting destructor'
namespace f4m_140836980 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140836980 {
public:
    void* vtbl;         // +0x00

    Cls140836980* AttractionObjectLOSUtils_CacheEntry_scalar_deleting_destructor(int flags);
};

Cls140836980* Cls140836980::AttractionObjectLOSUtils_CacheEntry_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140836980

// @f4 0x140837300
// bhkPickData::SetStartEnd   bhkworld.h:772
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140837310 {
// hkMath::hkSse_floatTwo is the game's (2, 2, 2, 2) reciprocal constant; here it
// is bound under its address in the executable.
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
}; // src: PDB 1.10.155

class hknpRayCastQuery
{
public:
	hknpCollisionFilter* m_filter;
	unsigned int m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
	unsigned char m_levelOfDetail;
	unsigned char m_headerPad[7];
	hkcdRay m_ray;
}; // src: PDB 1.10.155

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd);
}; // src: PDB 1.10.155

// Sets the pick ray's origin and direction and the per-component reciprocal of
// the direction; the low 24 bits of the reciprocal's w lane carry the sign mask
// of the direction's components.
// src: PC_PDB_2019 0x140837310
void bhkPickData::SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
{
	hkVector4f dir;
	dir.setSub(arEnd, arStart);
	dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>()); // the (1, 1, 1, 1) constant
	dir.zeroIfTrue(dir.equalZero());

	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);

	const int signBits = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	invDir.setInt24W(signBits);

	npCastQuery.m_ray.m_direction = dir;
	npCastQuery.m_ray.m_invDirection = invDir;
	npCastQuery.m_ray.m_origin = arStart;
}
}   // namespace f4m_140837310
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142a6e490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e4a0 {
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
}   // namespace f4m_142a6e4a0

// @f4 0x142a6e4c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e4d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e4d0

// @f4 0x142a6e4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6e4e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6e4e0

// @f4 0x142a6e4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6e4f0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6e4f0

// @f4 0x142a6e4f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6e500 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6e500

// @f4 0x142a6e500
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6e510 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6e510

// @f4 0x142a6e510
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6e520 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6e520

// @f4 0x142a6e520
// `anonymous namespace'::`dynamic initializer for 'AttractMapLock''   attractionobjectlos.cpp:65
namespace f4m_142a6e530 {
extern uint32_t DAT_145a590e4;

void init_AttractMapLock()
{
    DAT_145a590e4 = 0;
}
}   // namespace f4m_142a6e530

// @f4 0x142a6e590
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6e5a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6e5a0

// @f4 0x142a6e5a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6e5b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6e5b0

// @f4 0x142a6e5c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6e5d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6e5d0

// @f4 0x142a6e5e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6e5f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6e5f0

// @f4 0x142a6e600
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6e610 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6e610

// @f4 0x142a6e620
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6e630 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a59104;
extern float DAT_145a59108;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a59104 = fBS2HkScaleSC_f;
    DAT_145a59108 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6e630

// @f4 0x142a6e650
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6e660 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a590f4;
extern float DAT_145a590f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a590f4 = fHk2BSScaleSC;
    DAT_145a590f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6e660

// @f4 0x142bc3690
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc36a0 {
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
void DestroyNiPtrArray_142bc36a0() {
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
}   // namespace f4m_142bc36a0

// @f4 0x142bc36f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc3700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc3700

// @f4 0x142bc3700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc3710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc3710

// @f4 0x142bc3710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc3720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc3720

// @f4 0x142bc3720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc3730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc3730

// @f4 0x142bc3730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc3740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc3740
