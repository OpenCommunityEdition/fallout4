#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408223e0
// WeaponAnimationGraphManagerHolder::WeaponAnimationGraphManagerHolder   weaponanimationgraphmanagerholder.cpp:26
namespace f4m_1408223f0 {
struct WeaponAnimationGraphManagerHolder;

struct WeaponAnimationGraphManagerHolder
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[4];
    void* __restrict m18; // +0x18
    int m20; // +0x20
};

extern uint8_t DAT_142d06108[];
extern unsigned char DAT_142d061f0[];
void IAnimationGraphManagerHolder_ctor(void*);

void* WeaponAnimationGraphManagerHolder_ctor(WeaponAnimationGraphManagerHolder* apThis)
{
    IAnimationGraphManagerHolder_ctor(apThis);
    apThis->m10 = 0;
    (&apThis->m0)[0] = DAT_142d06108;
    apThis->m8 = DAT_142d061f0;
    (&apThis->m18)[0] = 0;
    (&apThis->m20)[0] = 0;
    return apThis;
}
}   // namespace f4m_1408223f0

// @f4 0x140822420
// WeaponAnimationGraphManagerHolder::~WeaponAnimationGraphManagerHolder   weaponanimationgraphmanagerholder.cpp:30
namespace f4m_140822430 {
extern "C" void* DAT_142d06108;
extern "C" void* DAT_142d061f0;
extern "C" void* DAT_142c879f0;
extern "C" void IAnimationGraphManagerHolder_dtor(void* self);

struct RefCounted_140822430 {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

struct WeaponAnimationGraphManagerHolder_140822430 {
    void* vtable;
    void* vtable08;
    uint64_t unk10;
    RefCounted_140822430* ptr18;
};

extern "C" void WeaponAnimationGraphManagerHolder_dtor(WeaponAnimationGraphManagerHolder_140822430* self)
{
    self->vtable = &DAT_142d06108;
    self->vtable08 = &DAT_142d061f0;
    RefCounted_140822430* p = self->ptr18;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*DtorFn)(void*, int);
            DtorFn fn = reinterpret_cast<DtorFn>(vt[0]);
            fn(p, 1);
        }
    }
    self->vtable08 = &DAT_142c879f0;
    IAnimationGraphManagerHolder_dtor(self);
}
}   // namespace f4m_140822430

// @f4 0x140822480
// WeaponAnimationGraphManagerHolder::CreateWeaponManager   weaponanimationgraphmanagerholder.cpp:39
namespace f4m_140822490 {
extern "C" bool IAnimationGraphManagerHolder_CreateAnimationGraphManager(void* self, void* arg);

struct Cls_140822490 {
    void* vtable;
    uint8_t unk08[0x18];
    uint32_t field20;
};

extern "C" bool WeaponAnimationGraphManagerHolder_CreateWeaponManager(Cls_140822490* self, void* arg2, void* arg3, uint32_t* arg4)
{
    self->field20 = *arg4;
    if (arg2 != nullptr) {
        if (IAnimationGraphManagerHolder_CreateAnimationGraphManager(self, arg2)) {
            void* vtable = self->vtable;
            typedef bool (*Fn)(Cls_140822490*, void*);
            Fn fn = *reinterpret_cast<Fn*>(reinterpret_cast<uint8_t*>(vtable) + 0xd0);
            fn(self, arg3);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140822490

// @f4 0x1408224e0
// WeaponAnimationGraphManagerHolder::TargetWeaponManager   weaponanimationgraphmanagerholder.cpp:53
namespace f4m_1408224f0 {
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(void*, void*, unsigned char);

void WeaponAnimationGraphManagerHolder_TargetWeaponManager(void* apArg1, void* apArg2)
{
    IAnimationGraphManagerHolder_SetAnimationGraphTargets(apArg1, apArg2, 1);
}
}   // namespace f4m_1408224f0

// @f4 0x1408224f0
// WeaponAnimationGraphManagerHolder::UpdateWeaponManager   weaponanimationgraphmanagerholder.cpp:60
namespace f4m_140822500 {
void IAnimationGraphManagerHolder_UpdateAnimationGraphManager();

void WeaponAnimationGraphManagerHolder_UpdateWeaponManager(void)
{
    IAnimationGraphManagerHolder_UpdateAnimationGraphManager();
    return;
}
}   // namespace f4m_140822500

// @f4 0x140822660
// WeaponAnimationGraphManagerHolder::GetAnimationGraphManagerImpl   weaponanimationgraphmanagerholder.cpp:100
namespace f4m_140822670 {
// src: reasoned name. A counted object (count at +8).
class OutCountedD {
public:
    virtual ~OutCountedD();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. A counted smart pointer.
struct OutCountedDPointer {
    OutCountedD* object;  // 00
};

// src: reasoned name. An owner with a counted member at +0x18.
struct OutCountedDOwner18 {
    char unk00[0x18];
    OutCountedD* member;  // 18
};

// src: reasoned name (one instance of a getter template). Copies the owner's member into the smart pointer (taking a
// reference, dropping the old one) and says whether there is one.
bool WeaponAnimationGraphManagerHolder_GetAnimationGraphManagerImpl(OutCountedDOwner18* owner, OutCountedDPointer* result)
{
    OutCountedD* object = owner->member;
    OutCountedD* old = result->object;
    if (object != old) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old) {
            old->DecRef();
        }
    }
    return result->object != 0;
}
}   // namespace f4m_140822670

// @f4 0x1408226b0
// WeaponAnimationGraphManagerHolder::SetAnimationGraphManagerImpl   weaponanimationgraphmanagerholder.cpp:108
namespace f4m_1408226c0 {
struct AnimationGraphManager_1408226c0 {
    virtual ~AnimationGraphManager_1408226c0();
    volatile long refCount;
};

struct WeaponAnimationGraphManagerHolder {
    char unknown[0x18];
    AnimationGraphManager_1408226c0* manager;

    bool WeaponAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(AnimationGraphManager_1408226c0* const& value);
};

bool WeaponAnimationGraphManagerHolder::WeaponAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(AnimationGraphManager_1408226c0* const& value)
{
    AnimationGraphManager_1408226c0* next = value;
    AnimationGraphManager_1408226c0* previous = manager;
    if (next != previous) {
        if (next) {
            _InterlockedIncrement(&next->refCount);
        }
        manager = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            delete previous;
        }
    }
    return true;
}
}   // namespace f4m_1408226c0

// @f4 0x140822700
// WeaponAnimationGraphManagerHolder::ConstructAnimationGraph   weaponanimationgraphmanagerholder.cpp:116
namespace f4m_140822710 {
struct AnimationGraph
{
    virtual void Destroy(uint32_t deletionFlags);

    volatile long references;
};

struct AnimationGraphPtr
{
    AnimationGraph* graph;

    void Assign(AnimationGraph* replacement)
    {
        AnimationGraph* previous = graph;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            graph = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                previous->Destroy(1);
        }
    }
};

struct MemoryManager;
struct WeaponAnimationGraphManagerHolder;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
AnimationGraph* BShkbAnimationGraph_ctor(void* storage, void* behavior, void* project);

bool WeaponAnimationGraphManagerHolder_ConstructAnimationGraph(WeaponAnimationGraphManagerHolder*, AnimationGraphPtr& output)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x3d0, 16, true);
    output.Assign(storage ? BShkbAnimationGraph_ctor(storage, 0, 0) : 0);
    return output.graph != 0;
}
}   // namespace f4m_140822710

// @f4 0x1408227a0
// WeaponAnimationGraphManagerHolder::SetupAnimEventSinks   weaponanimationgraphmanagerholder.cpp:123
namespace f4m_1408227b0 {
struct GraphUpdateState {
    char reserved[8];
};

struct AnimationGraph {
    char reserved[0x68];
    GraphUpdateState update;
};

struct WeaponAnimationGraphManagerHolder {
    char reserved[8];
    GraphUpdateState update;
    char reserved10[0x10];
    unsigned int context;
};

extern unsigned int BSUntypedPointerHandle_hNull;
void BSTEventSource_RegisterSink(GraphUpdateState* graphState, GraphUpdateState* managerState);

bool WeaponAnimationGraphManagerHolder_SetupAnimEventSinks(WeaponAnimationGraphManagerHolder* holder, AnimationGraph* const* graph) {
    if (*graph && holder->context != BSUntypedPointerHandle_hNull) {
        BSTEventSource_RegisterSink(&(*graph)->update, &holder->update);
    }
    return *graph != 0;
}
}   // namespace f4m_1408227b0

// @f4 0x1408227e0
// WeaponAnimationGraphManagerHolder::SetManagerAsDependent   weaponanimationgraphmanagerholder.cpp:132
namespace f4m_1408227f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj1408227f0 {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4(void*);
};

class Rel1408227f0 {
public:
    virtual void Slot0(int);
    virtual void Slot1();
    long refc;          // +0x08
};

extern void BSAnimationGraphManager_AddDependentManager(void*, void*, bool);

void WeaponAnimationGraphManagerHolder_SetManagerAsDependent(Obj1408227f0* p1, Obj1408227f0* p2)
{
    void* out1 = 0;
    void* out2 = 0;
    if (p2->Slot4(&out1)) {
        if (p1->Slot4(&out2)) {
            BSAnimationGraphManager_AddDependentManager(out1, &out2, true);
        }
    }
    void* a = out2;
    if (a != 0) {
        if (_InterlockedDecrement(&((Rel1408227f0*)a)->refc) == 0) {
            ((Rel1408227f0*)a)->Slot0(1);
        }
    }
    void* b = out1;
    if (b != 0) {
        if (_InterlockedDecrement(&((Rel1408227f0*)b)->refc) == 0) {
            ((Rel1408227f0*)b)->Slot0(1);
        }
    }
}
}   // namespace f4m_1408227f0

// @f4 0x140822870
// WeaponAnimationGraphManagerHolder::DetachWeaponManagerImpl   weaponanimationgraphmanagerholder.cpp:140
namespace f4m_140822880 {
extern "C" void BSAnimationGraphManager_RemoveDependentManager(void* a, void** b);

struct Cls_140822880 {
    void** vtbl;
};

struct RefCounted_140822880 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void WeaponAnimationGraphManagerHolder_DetachWeaponManagerImpl(Cls_140822880* self, Cls_140822880* other)
{
    void* local40 = nullptr;
    void* local38 = nullptr;
    void** vtbl = other->vtbl;
    if (reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(other, &local40)) {
        void** vtbl2 = self->vtbl;
        if (reinterpret_cast<bool(*)(void*, void**)>(vtbl2[4])(self, &local38)) {
            BSAnimationGraphManager_RemoveDependentManager(local40, &local38);
        }
    }
    if (local38 != nullptr) {
        RefCounted_140822880* rc = reinterpret_cast<RefCounted_140822880*>(local38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    if (local40 != nullptr) {
        RefCounted_140822880* rc = reinterpret_cast<RefCounted_140822880*>(local40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140822880

// @f4 0x140822910
// <lambda_44e762e244519ee96a5fa0d318eb68ef>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140822920 {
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

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_44e762e2_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140822920

// @f4 0x140822990
// <lambda_85ee85fedd9e28ebbcf11ae5526f9f17>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408229a0 {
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
bool lambda_85ee85fe_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408229a0

// @f4 0x140822a20
// <lambda_7e0992a25e1f8b3f44d4cf59b4e82436>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140822a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7e0992a2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140822a30

// @f4 0x140822a70
// <lambda_7e0992a25e1f8b3f44d4cf59b4e82436>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140822a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7e0992a2(ManagedObject* const& object)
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
}   // namespace f4m_140822a80

// @f4 0x140822af0
// <lambda_a9dbbb9fa4b746d87e8bc6fe44967a35>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140822b00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a9dbbb9f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140822b00

// @f4 0x140822b10
// <lambda_a9dbbb9fa4b746d87e8bc6fe44967a35>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140822b20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a9dbbb9f(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140822b20

// @f4 0x140822b50
// WeaponAnimationGraphManagerHolder::`scalar deleting destructor'
namespace f4m_140822b60 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member/base/delete workflow; target's secondary event-sink vptr transitions independently resolved.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142d06108[],DAT_142d061f0[],DAT_142c879f0[];
// src: original RTTI WeaponAnimationGraphManagerHolder and BSTEventSink<BSAnimationGraphEvent>.
struct WeaponAnimationGraphManagerHolder {const void* vtable0;const void* vtable8;void* field10;Child* child;void IAnimationGraphManagerHolder_dtor();WeaponAnimationGraphManagerHolder* WeaponAnimationGraphManagerHolder_scalar_deleting_destructor(unsigned);};
WeaponAnimationGraphManagerHolder* WeaponAnimationGraphManagerHolder::WeaponAnimationGraphManagerHolder_scalar_deleting_destructor(unsigned flags){vtable0=DAT_142d06108;vtable8=DAT_142d061f0;Release(child);vtable8=DAT_142c879f0;IAnimationGraphManagerHolder_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140822b60

// @f4 0x142a6cab0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6cac0 {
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
}   // namespace f4m_142a6cac0

// @f4 0x142a6cae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6caf0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6caf0

// @f4 0x142a6caf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6cb00 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6cb00

// @f4 0x142a6cb00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6cb10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6cb10

// @f4 0x142a6cb10
// `anonymous namespace'::`dynamic initializer for 'UncullBoneTagC''   weaponanimationgraphmanagerholder.cpp:65
namespace f4m_142a6cb20 {
struct BSFixedString;
extern BSFixedString UncullBoneTagC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_UncullBoneTagC();
int atexit_f(void (*function)());

// Builds the global "UncullBone" string and schedules its release.  src: STRING "UncullBone"
int init_UncullBoneTagC()
{
    BSFixedString_ctor(&UncullBoneTagC_f, "UncullBone");
    return atexit_f(destroy_UncullBoneTagC);
}
}   // namespace f4m_142a6cb20

// @f4 0x142bc2b20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc2b30 {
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
void DestroyNiPtrArray_142bc2b30() {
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
}   // namespace f4m_142bc2b30

// @f4 0x142bc2b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc2b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc2b90

// @f4 0x142bc2b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc2ba0

// @f4 0x142bc2ba0
// `anonymous namespace'::`dynamic atexit destructor for 'UncullBoneTagC''
namespace f4m_142bc2bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UncullBoneTagC_f;
void BSFixedString_dtor(void *object);

void destroy_UncullBoneTagC() { BSFixedString_dtor(&UncullBoneTagC_f); }
}   // namespace f4m_142bc2bb0
