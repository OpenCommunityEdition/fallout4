#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x140e228c0
// ActorPackageData::~ActorPackageData   actorpackagedata.cpp:29
namespace f4m_140e228d0 {
// The destructor of ActorPackageData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

ActorPackageData::~ActorPackageData()
{
}
}   // namespace f4m_140e228d0

// @f4 0x140e229b0
// ActorPackageData::CreateActorPackageDataFromType   actorpackagedata.cpp:57
namespace f4m_140e229c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct Object_140e229c0;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

Object_140e229c0* CustomActorPackageData_ctor(void* memory, void* package);
Object_140e229c0* UseWeaponActorPackageData_ctor(void* memory);
Object_140e229c0* GuardActorPackageData_ctor(void* memory);
Object_140e229c0* PatrolActorPackageData_ctor(void* memory);
Object_140e229c0* EscortActorPackageData_ctor(void* memory);

Object_140e229c0* ActorPackageData_CreateActorPackageDataFromType(int type)
{
    Object_140e229c0* result = 0;

    switch (type)
    {
    case 2:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false))
            result = EscortActorPackageData_ctor(memory);
        break;

    case 13:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false))
            result = PatrolActorPackageData_ctor(memory);
        break;

    case 14:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x48, 0, false))
            result = GuardActorPackageData_ctor(memory);
        break;

    case 16:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false))
            result = UseWeaponActorPackageData_ctor(memory);
        break;

    case 18:
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        if (void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false))
            result = CustomActorPackageData_ctor(memory, 0);
        break;
    }

    return result;
}
}   // namespace f4m_140e229c0

// @f4 0x140e22b60
// ActorPackageLoadFormBuffer::ActorPackageLoadFormBuffer   actorpackagedata.cpp:93
namespace f4m_140e22b70 {
struct Link_140e22b70
{
    void* target;           // 0x00
    void* next;             // 0x08
};

Link_140e22b70* ActorPackageLoadFormBuffer_ctor(Link_140e22b70* self, void* target)
{
    self->target = target;
    self->next = 0;
    return self;
}
}   // namespace f4m_140e22b70

// @f4 0x140e22b80
// ActorPackageLoadFormBuffer::ActorPackageLoadFormBuffer   actorpackagedata.cpp:98
namespace f4m_140e22b90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ActorPackageLoadFormBuffer_ctor_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140e22b90

// @f4 0x140e22ba0
// <lambda_7a6b16ce578e517573a79ff482e1fb36>::<lambda_7a6b16ce578e517573a79ff482e1fb36>   bsqueuedresourcecollection.h:216
namespace f4m_140e22bb0 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* lambda_7a6b16ce_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140e22bb0

// @f4 0x140e22bb0
// <lambda_7a6b16ce578e517573a79ff482e1fb36>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e22bc0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7a6b16ce_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22bc0

// @f4 0x140e22c30
// <lambda_e6d13d006c2243d06d7bbebc34e9f211>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e22c40 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e6d13d00_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e22c40

// @f4 0x140e22cc0
// <lambda_d90f4651114b8e46f75a581d69a30c0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e22cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d90f4651_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e22cd0

// @f4 0x140e22d10
// <lambda_d90f4651114b8e46f75a581d69a30c0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e22d20 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool lambda_d90f4651(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140e22d20

// @f4 0x140e22d90
// <lambda_52b5ca249c8ef571c51c2ab874ebca15>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e22da0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_52b5ca24_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e22da0

// @f4 0x140e22db0
// <lambda_52b5ca249c8ef571c51c2ab874ebca15>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e22dc0 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;

bool BSResource_EntryDB_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool lambda_52b5ca24(const ResourceHandle& handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e22dc0

// @f4 0x142aa7880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7890 {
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
}   // namespace f4m_142aa7890

// @f4 0x142aa78b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa78c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa78c0

// @f4 0x142aa78c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa78d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa78d0

// @f4 0x142aa78d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa78e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa78e0

// @f4 0x142aa78e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa78f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa78f0

// @f4 0x142bdf1d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf1e0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdf1e0

// @f4 0x142bdf230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf240

// @f4 0x142bdf240
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf250
