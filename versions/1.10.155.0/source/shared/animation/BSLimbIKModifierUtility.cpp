#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14081c320
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14081c330 {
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
}   // namespace f4m_14081c330

// @f4 0x14081c370
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14081c380 {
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
}   // namespace f4m_14081c380

// @f4 0x14081c3c0
// BSLimbIKModifierUtilityCastInfo::BSLimbIKModifierUtilityCastInfo   bslimbikmodifierutility.cpp:30
namespace f4m_14081c3d0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};
extern void* DAT_142d05d28[];
void BSLimbIKModifierCastInfo_ctor(Object* apThis);

Object* BSLimbIKModifierUtilityCastInfo_ctor(Object* apThis)
{
	BSLimbIKModifierCastInfo_ctor(apThis);
	apThis->pVtable = DAT_142d05d28;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14081c3d0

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

// @f4 0x14081c560
// BSLimbIKModifierUtility::GetConversionScaleImpl   bslimbikmodifierutility.cpp:100
namespace f4m_14081c570 {
extern float fHk2BSScaleSC;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BSLimbIKModifierUtility_GetConversionScaleImpl()
{
    return fHk2BSScaleSC;
}
}   // namespace f4m_14081c570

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

// @f4 0x14081c890
// <lambda_962ca6bc35e02b11f22bffe2ecc09a08>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14081c8a0 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_962ca6bc_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081c8a0

// @f4 0x14081c910
// <lambda_fa563f56cba37591a925134e21d212c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14081c920 {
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

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_fa563f56_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14081c920

// @f4 0x14081c9e0
// <lambda_81b1d30cbc8ccaa689814935736d35b1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14081c9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_81b1d30c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14081c9f0

// @f4 0x14081ca30
// <lambda_81b1d30cbc8ccaa689814935736d35b1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14081ca40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_81b1d30c(ManagedObject* const& object)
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
}   // namespace f4m_14081ca40

// @f4 0x14081cab0
// <lambda_654da1c945241193e6759b20a8c092f5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14081cac0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_654da1c9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14081cac0

// @f4 0x14081cad0
// <lambda_654da1c945241193e6759b20a8c092f5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14081cae0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_654da1c9(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14081cae0

// @f4 0x14081cbb0
// BSLimbIKModifierUtility::`scalar deleting destructor'
namespace f4m_14081cbc0 {
struct MemoryManager;
class BSLimbIKModifierUtility;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern BSLimbIKModifierUtility* DAT_145a58620; // the shared utility instance

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment) throw();
void BSILimbIKModifierSingleton_dtor(BSLimbIKModifierUtility* utility) throw();

class BSLimbIKModifierUtility
{
public:
    virtual ~BSLimbIKModifierUtility() throw()
    {
        DAT_145a58620 = 0;
        BSILimbIKModifierSingleton_dtor(this);
    }

    BSLimbIKModifierUtility* BSLimbIKModifierUtility_scalar_deleting_destructor(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: tears the utility down and frees it when bit 0 of the flags is set.
BSLimbIKModifierUtility* BSLimbIKModifierUtility::BSLimbIKModifierUtility_scalar_deleting_destructor(uint32_t flags)
{
    this->BSLimbIKModifierUtility::~BSLimbIKModifierUtility();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_14081cbc0

// @f4 0x14081cc20
// BSLimbIKModifierUtilityCastInfo::`scalar deleting destructor'
namespace f4m_14081cc30 {
// The v stamped on this object.  src: RTTI (??_7BSLimbIKModifierUtilityCastInfo@@6B@)
extern "C" char DAT_142d05d28;
// The shared scrap heap and its one-time initialisation state.  src: reasoned name
// (the lazy singleton and heap helpers used across this family).
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void BSLimbIKModifierCastInfo_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* self, uint32_t zero);

// BSLimbIKModifierUtilityCastInfo.  src: RTTI
struct BSLimbIKModifierUtilityCastInfo {
    void* vtable;
};

// Virtual slot 0 / construction: stamp the vtable, run the base set-up, and
// register with the scrap heap when the flags ask for it.  src: RTTI (slot 0)
void* BSLimbIKModifierUtilityCastInfo_scalar_deleting_destructor(BSLimbIKModifierUtilityCastInfo* self, uint32_t flags)
{
    self->vtable = &DAT_142d05d28;
    BSLimbIKModifierCastInfo_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14081cc30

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

// @f4 0x142a6c8c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6c8d0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6c8d0

// @f4 0x142a6c8d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6c8e0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6c8e0

// @f4 0x142a6c8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6c8f0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6c8f0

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

// @f4 0x142a6c910
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6c920 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6c920

// @f4 0x142a6c930
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6c940 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6c940

// @f4 0x142a6c950
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6c960 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6c960

// @f4 0x142a6c960
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6c970 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6c970

// @f4 0x142a6c980
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6c990 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6c990

// @f4 0x142a6c9a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6c9b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6c9b0

// @f4 0x142a6c9c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6c9d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6c9d0

// @f4 0x142a6c9e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6c9f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a58934;
extern float DAT_145a58938;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a58934 = fBS2HkScaleSC_f;
    DAT_145a58938 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6c9f0

// @f4 0x142a6ca10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6ca20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a58924;
extern float DAT_145a58928;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a58924 = fHk2BSScaleSC;
    DAT_145a58928 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6ca20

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

// @f4 0x142bc2a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc2aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc2aa0

// @f4 0x142bc2aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc2ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc2ab0

// @f4 0x142bc2ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc2ac0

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
