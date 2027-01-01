#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"

// @f4 0x14016a870
// ActionInput::~ActionInput   bgsactiondata.cpp:35
namespace f4m_14016a880 {
struct RefCount {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

struct PackedReference {
    char fields[0x20];
    RefCount handle;
};

struct HandleRef_14016a880 {
    PackedReference* ref;

    ~HandleRef_14016a880() throw()
    {
        if (ref) {
            RefCount* c = &ref->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
};

// src: RTTI
class ActionInput {
public:
    virtual ~ActionInput() throw();
    virtual void Execute() throw();
    HandleRef_14016a880 actor;      // 0x08
    HandleRef_14016a880 target;     // 0x10
    void* action;
    int priority;
    int value;
};

ActionInput::~ActionInput() throw()
{
}
}   // namespace f4m_14016a880

// @f4 0x14016a8e0
// ActionInput::SetRef   bgsactiondata.cpp:41
namespace f4m_14016a8f0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Holder
{
    uint8_t unknown000[0x8];
    Object* object;
};

void ActionInput_SetRef(Holder* holder, Object* object)
{
    Object* previous = holder->object;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->counted.refCount);
        holder->object = object;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedExchangeAdd(&oldCounted->refCount, -1) - 1;
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
}
}   // namespace f4m_14016a8f0

// @f4 0x14016a930
// ActionInput::SetTargetRef   bgsactiondata.cpp:48
namespace f4m_14016a940 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    uint8_t unknown000[0x10];
    Object* object;
};

void ActionInput_SetTargetRef(RefPtr* reference, Object* object)
{
    Object* oldObject = reference->object;
    if (oldObject != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->counted.refCount);
        reference->object = object;
        if (oldObject != NULL)
        {
            Counted* counted = &oldObject->counted;
            long newCount = _InterlockedExchangeAdd(&counted->refCount, -1) - 1;
            if ((newCount & 0x3ff) == 0)
                counted->unknown008();
        }
    }
}
}   // namespace f4m_14016a940

// @f4 0x14016a980
// ActionInput::ActionInput   bgsactiondata.cpp:31
namespace f4m_14016a990 {
extern uint8_t DAT_142c5a648[];

uint64_t *
ActionInput_ctor(uint64_t *argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,
             int64_t argument5,uint32_t argument6)

{
  *argument1 = (uint64_t)DAT_142c5a648;
  argument1[1] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 0x28)));
  }
  argument1[2] = argument5;
  if (argument5 != 0) {
        _InterlockedIncrement((long *)((int *)(argument5 + 0x28)));
  }
  argument1[3] = argument4;
  *(uint32_t *)(argument1 + 4) = argument2;
  *(uint32_t *)((int64_t)argument1 + 0x24) = argument6;
  return argument1;
}
}   // namespace f4m_14016a990

// @f4 0x14016a9d0
// ActionInput::CopyTo   bgsactiondata.cpp:53
namespace f4m_14016a9e0 {
struct BSHandleRefObject; // src: PDB 1.10.155

struct RefCountVtbl // src: PDB 1.10.155
{
    void (*dtr)(BSHandleRefObject* self);        // +0 dtr_NiRefObject
    void (*deleteThis)(BSHandleRefObject* self); // +8 DeleteThis
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    RefCountVtbl* vftable;      // +0x00
    volatile long m_uiRefCount; // +0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad_0[0x20];
    BSHandleRefObject handleRef; // +0x20
};

struct NiPointerRef // src: PDB 1.10.155
{
    TESObjectREFR* object; // +0
};

struct ActionInput // src: PDB 1.10.155
{
    void* vftable;            // +0x00
    NiPointerRef spRef;       // +0x08
    NiPointerRef spTargetRef; // +0x10
    void* pAction;            // +0x18
    int ePriority;            // +0x20

    // Copy one action input into another, sharing the referenced objects. // src: PDB 1.10.155
    void CopyTo(ActionInput* arDest);
};

void ActionInput::CopyTo(ActionInput* arDest)
{
    TESObjectREFR* newRef = this->spRef.object;
    TESObjectREFR* oldRef = arDest->spRef.object;
    if (oldRef != newRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->handleRef.m_uiRefCount);
        arDest->spRef.object = newRef;
        if (oldRef)
        {
            BSHandleRefObject* handle = &oldRef->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    TESObjectREFR* newTarget = this->spTargetRef.object;
    TESObjectREFR* oldTarget = arDest->spTargetRef.object;
    if (oldTarget != newTarget)
    {
        if (newTarget)
            _InterlockedIncrement(&newTarget->handleRef.m_uiRefCount);
        arDest->spTargetRef.object = newTarget;
        if (oldTarget)
        {
            BSHandleRefObject* handle = &oldTarget->handleRef;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3FF) == 0)
                handle->vftable->deleteThis(handle);
        }
    }

    arDest->pAction = this->pAction;
    arDest->ePriority = this->ePriority;
}
}   // namespace f4m_14016a9e0

// @f4 0x14016aa90
// <lambda_4a4f1d0d426024aa6947521e224e1b76>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016aaa0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a4f1d0d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016aaa0

// @f4 0x14016ab10
// <lambda_0634ee8ad5348bebbad32593b3b3652d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016ab20 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0634ee8a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016ab20

// @f4 0x14016aba0
// <lambda_4e72473c73e5fad0a80b3e538624ff61>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016abb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4e72473c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14016abb0

// @f4 0x14016abf0
// <lambda_4e72473c73e5fad0a80b3e538624ff61>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016ac00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4e72473c(ManagedObject* const& object)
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
}   // namespace f4m_14016ac00

// @f4 0x14016ac70
// <lambda_fb49100f2490d5a08c2aca4ef82b7b9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016ac80 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fb49100f_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14016ac80

// @f4 0x14016ac90
// <lambda_fb49100f2490d5a08c2aca4ef82b7b9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016aca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fb49100f(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14016aca0

// @f4 0x14016acc0
// ActionInput::`scalar deleting destructor'
namespace f4m_14016acd0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void ActionInput_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ActionInput_scalar_deleting_destructor(void* object, uint32_t flags)
{
    ActionInput_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14016acd0

// @f4 0x1429ad080
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ad090 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ad090

// @f4 0x1429ad090
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ad0a0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ad0a0

// @f4 0x1429ad0a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ad0b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ad0b0

// @f4 0x142b58570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b58580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b58580

// @f4 0x142b58580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b58590
