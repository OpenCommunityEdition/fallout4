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
