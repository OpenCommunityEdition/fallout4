#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14081c410
// BSLimbIKModifierUtilityCastInfo::SetCastInfo   bslimbikmodifierutility.cpp:44
namespace f4m_14081c420 {
struct Resource;

struct TypedObject
{
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x9d];
    Resource* resource;
};

struct SceneNode
{
    uint8_t unk00[0x380];
    TypedObject* object;
};

struct Holder
{
    uint8_t unk00[0x30];
    SceneNode* node;
};

struct Parent
{
    uint8_t unk00[0x80];
    Holder* holder;
};

struct Source
{
    Parent* parent;
    Holder* holder;
};

struct Description
{
    uint16_t unk00;
    uint16_t value;
};

struct ResourceBinding
{
    uint8_t unk00[8];
    uint32_t value;
    uint8_t unk0c[4];
    void* handle;

    bool BSLimbIKModifierUtilityCastInfo_SetCastInfo(Source* source);
};

Description* Actor_GetCollisionFilter(TypedObject* object, void** scratch);
void* TESObjectCELL_GetbhkWorld(Resource* resource);

// Looks up the typed object reachable from the source and loads its description value and resource handle.
bool ResourceBinding::BSLimbIKModifierUtilityCastInfo_SetCastInfo(Source* source)
{
    bool result = false;
    Holder* holder = source->holder ? source->holder : source->parent->holder;
    if (holder)
    {
        SceneNode* node = holder->node;
        if (node)
        {
            TypedObject* object = node->object;
            if (object)
            {
                TypedObject* typed = object->type == 0x41 ? object : 0;
                if (typed)
                {
                    void* scratch;
                    Resource* resource = typed->resource;
                    value = Actor_GetCollisionFilter(typed, &scratch)->value;
                    if (resource)
                    {
                        handle = TESObjectCELL_GetbhkWorld(resource);
                        if (handle)
                        {
                            result = true;
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14081c420

// @f4 0x14081c4e0
// BSLimbIKModifierUtility::BSLimbIKModifierUtility   bslimbikmodifierutility.cpp:89
namespace f4m_14081c4f0 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d05d38[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct BSLimbIKModifierUtility
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern BSLimbIKModifierUtility* DAT_145a58620;

void BSILimbIKModifierSingleton_ctor(UtilityBase* base);

BSLimbIKModifierUtility* BSLimbIKModifierUtility_ctor(BSLimbIKModifierUtility* object)
{
    BSILimbIKModifierSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    DAT_145a58620 = part ? (BSLimbIKModifierUtility*)(part - 1) : 0;
    object->base.vtable = DAT_142d05d38;
    return object;
}
}   // namespace f4m_14081c4f0

// @f4 0x14081c570
// BSLimbIKModifierUtility::ConstructPickCacheImpl   bslimbikmodifierutility.cpp:113
namespace f4m_14081c580 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for the cast-info base; its constructor is BSLimbIKModifierCastInfo_ctor.
class CastInfoBase_FUN_14171ea20
{
public:
    CastInfoBase_FUN_14171ea20() throw();
    virtual ~CastInfoBase_FUN_14171ea20();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);
};

// src: RTTI (vtable ??_7BSLimbIKModifierUtilityCastInfo@@6B@)
class BSLimbIKModifierUtilityCastInfo : public CastInfoBase_FUN_14171ea20
{
public:
    BSLimbIKModifierUtilityCastInfo() throw() : count(0), data(0) {}
    virtual ~BSLimbIKModifierUtilityCastInfo();

    uint32_t count;             // 0x08
    void* data;                 // 0x10
};

struct Status_14081c580
{
    explicit Status_14081c580(uint8_t code) : value(code) {}

    uint8_t value;
};

void BSLimbIKModifierUtilityCastInfo_SetCastInfo(BSLimbIKModifierUtilityCastInfo* info, void* source);

// src: RTTI (BSLimbIKModifierUtility, virtual slot 2)
class BSLimbIKModifierUtility
{
public:
    Status_14081c580 BSLimbIKModifierUtility_ConstructPickCacheImpl(BSLimbIKModifierUtilityCastInfo** info, void* source);
};

// Creates the cast info for the source and returns status 0.
Status_14081c580 BSLimbIKModifierUtility::BSLimbIKModifierUtility_ConstructPickCacheImpl(BSLimbIKModifierUtilityCastInfo** info, void* source)
{
    BSLimbIKModifierUtilityCastInfo* created = new BSLimbIKModifierUtilityCastInfo;
    BSLimbIKModifierUtilityCastInfo_SetCastInfo(created, source);
    *info = created;
    return Status_14081c580(0);
}
}   // namespace f4m_14081c580

// @f4 0x142a6c880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6c890 {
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
}   // namespace f4m_142a6c890

// @f4 0x142a6c8b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6c8c0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6c8c0

// @f4 0x142a6c8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6c900 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6c900

// @f4 0x142a6c900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6c910 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6c910

// @f4 0x142bc2a30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2a40 {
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
void DestroyNiPtrArray_142bc2a40() {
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
}   // namespace f4m_142bc2a40

// @f4 0x142bc2ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc2ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc2ad0

// @f4 0x142bc2ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc2ae0
