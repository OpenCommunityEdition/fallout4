#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x1407e62d0
// BGSKillActorEvent::BGSKillActorEvent   bgscombatevents.cpp:27
namespace f4m_1407e62e0 {
struct Reference_1407e6380;

struct Reference_1407e62e0;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e62e0
{
    uint8_t unk00[0x28];             
    uint32_t handleBits;             
};

struct HandlePair_1407e62e0
{
    uint32_t first;                  
    uint32_t second;                 
    void* context;                   
    uint32_t unk10;                  
    uint32_t unk14;                  
};

HandlePair_1407e62e0* BGSKillActorEvent_ctor(HandlePair_1407e62e0* out, Reference_1407e62e0* first,
                                    Reference_1407e62e0* second, void* context,
                                    uint32_t value1, uint32_t value2)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->unk10 = value1;
    out->unk14 = value2;
    return out;
}
}   // namespace f4m_1407e62e0

// @f4 0x1407e6370
// BGSAssualtActorEvent::BGSAssualtActorEvent   bgscombatevents.cpp:46
namespace f4m_1407e6380 {
struct Reference_1407e6380;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, Reference_1407e6380* reference);

// A reference object; only its handle bits are read here.
struct Reference_1407e6380
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair_1407e6380
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair_1407e6380* BGSAssualtActorEvent_ctor(HandlePair_1407e6380* out, Reference_1407e6380* first,
                                    Reference_1407e6380* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace f4m_1407e6380

// @f4 0x1407e6410
// BGSTriggerMineExplosionEvent::BGSTriggerMineExplosionEvent   bgscombatevents.cpp:61
namespace f4m_1407e6420 {
struct Reference_1407e6380;

struct Reference_1407e6420;

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e6420
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  
};

struct HandlePair_1407e6420
{
    uint32_t first;   
    uint32_t second;  
};

HandlePair_1407e6420* BGSTriggerMineExplosionEvent_ctor(HandlePair_1407e6420* out, Reference_1407e6420* first,
                                    Reference_1407e6420* second)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        out->second = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, (Reference_1407e6380*)second);
        out->second = resolved;
    }
    return out;
}
}   // namespace f4m_1407e6420

// @f4 0x1407e64b0
// <lambda_5ee54a067030b84c811e1cfb1aab29ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e64c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5ee54a06_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e64c0

// @f4 0x1407e6530
// <lambda_7af5899fcf5f460f9a3d17fdd8f413f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407e6540 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7af5899f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407e6540

// @f4 0x1407e65c0
// <lambda_8c45fc2adf031da6d2c728c3739d029c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e65d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c45fc2a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407e65d0

// @f4 0x1407e6610
// <lambda_8c45fc2adf031da6d2c728c3739d029c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e6620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8c45fc2a(ManagedObject* const& object)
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
}   // namespace f4m_1407e6620

// @f4 0x1407e6690
// <lambda_8e8cd4c285952b3a28b8b12f5a8b33f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407e66a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e8cd4c2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407e66a0

// @f4 0x1407e66b0
// <lambda_8e8cd4c285952b3a28b8b12f5a8b33f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407e66c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8e8cd4c2(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407e66c0

// @f4 0x1407e66e0
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::Add<enum BGSStoryEventMember::DATA_TYPE,char const *,char const *>   bstarray.inl:653
namespace f4m_1407e66f0 {
struct Functor_1407e66f0 {
    void* vftable;
    void* alloc;
};

struct Obj_1407e66f0 {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void BGSStoryEventMember_ctor(void* slot, uint32_t a2, void* a3, void* a4);

uint32_t BSTArray_Add(Obj_1407e66f0* self, uint32_t a2, void* a3, void* a4) {
    Functor_1407e66f0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.alloc = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x18);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x18;
        if (slot) {
            BGSStoryEventMember_ctor(slot, a2, a3, a4);
        }
    }
    return idx;
}
}   // namespace f4m_1407e66f0

// @f4 0x1407e6780
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::ConstructItems<enum BGSStoryEventMember::DATA_TYPE,char const *,char const *>   bstarray.inl:1380
namespace f4m_1407e6790 {
struct BSString {
    char* data;
    unsigned short length, capacity;
};

class BGSStoryEventMember {
public:
    enum DATA_TYPE : int {};
    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* tag) {
        BGSStoryEventMember_ctor(type, name, tag);
    }

private:
    DATA_TYPE dataType;
    unsigned tagCode;
    BSString memberName;
    void BGSStoryEventMember_ctor(DATA_TYPE type, const char* name, const char* tag) throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template <class T, class Allocator>
template <class P0, class P1, class P2>
// src: PC_PDB_2019 0x1407e6790
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1, aP2);
}

template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::ConstructItems(
    unsigned, unsigned, BGSStoryEventMember::DATA_TYPE, const char*, const char*);
}   // namespace f4m_1407e6790

// @f4 0x1407e6800
// BGSStoryEventAutoRegister<BGSAssualtActorEvent>::BGSStoryEventAutoRegister<BGSAssualtActorEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e6810 {
extern __declspec(thread) uint32_t etMemContextS;

extern int BGSAssualtActorEvent_uiIndex;
extern char BGSAssualtActorEvent_MemberArray[];
void BGSAssualtActorEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* manager, void* first, void* second, void* descriptor, bool flag);

// src: reasoned name (registers an entry with the manager under thread context 0x6c and keeps its handle)
void* RegisterManagedEntry_1407e6810(void* result, void* first, void* second, bool flag)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSAssualtActorEvent_CreateMembers();
    BGSAssualtActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, BGSAssualtActorEvent_MemberArray, flag);
    etMemContextS = savedContext;
    return result;
}
}   // namespace f4m_1407e6810

// @f4 0x1407e68a0
// BGSStoryEventAutoRegister<BGSKillActorEvent>::BGSStoryEventAutoRegister<BGSKillActorEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e68b0 {
extern __declspec(thread) int etMemContextS;
extern int BGSKillActorEvent_uiIndex;
extern char BGSKillActorEvent_MemberArray;

void BGSKillActorEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSKillActorEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e68b0

// @f4 0x1407e6940
// BGSStoryEventAutoRegister<BGSTriggerMineExplosionEvent>::BGSStoryEventAutoRegister<BGSTriggerMineExplosionEvent>   bgsstoryeventautoregister.h:26
namespace f4m_1407e6950 {
extern __declspec(thread) int etMemContextS;
extern int BGSTriggerMineExplosionEvent_uiIndex;
extern char BGSTriggerMineExplosionEvent_MemberArray;

void BGSTriggerMineExplosionEvent_CreateMembers();
void* BSTSingletonImplicit_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_ctor_2(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), first, second, &BGSTriggerMineExplosionEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}
}   // namespace f4m_1407e6950

// @f4 0x1407e69e0
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407e69f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407e69f0

// @f4 0x1407e6a00
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::~BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407e6a10 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1407e6a10

// @f4 0x1407e6a30
// BGSStoryEventMember::~BGSStoryEventMember
namespace f4m_1407e6a40 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

// The block holder.  src: reasoned name
struct BlockHolder
{
    char pad0[8];
    void* m_pBlock;  // +0x08
};

// Releases the held block.  src: reasoned name
void BGSStoryEventMember_dtor(BlockHolder* self)
{
    void* block = self->m_pBlock;
    if (!block)
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
    self->m_pBlock = NULL;
}
}   // namespace f4m_1407e6a40

// @f4 0x1407e6a90
// BGSStoryEventMember::`scalar deleting destructor'
namespace f4m_1407e6aa0 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// An object owning one heap block at 0x08.  src: reasoned name
struct OwnedObject {
    uint8_t m_pad00[0x08];
    void* m_pBlock;  // 0x08
};

// Releases the owned block and, when asked, the object itself.
// src: reasoned name (scalar deleting destructor shape)
void* BGSStoryEventMember_scalar_deleting_destructor(OwnedObject* self, uint32_t flags)
{
    if (self->m_pBlock != NULL) {
        FreeBlock(self->m_pBlock);
        self->m_pBlock = NULL;
    }
    if (flags & 1)
        FreeBlock(self);
    return self;
}
}   // namespace f4m_1407e6aa0

// @f4 0x1407e6b30
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407e6b40 {
struct BGSStoryEventMember;  // BGSStoryEventMember

// BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>
struct BGSStoryEventMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSStoryEventMember) */);
}
}   // namespace f4m_1407e6b40

// @f4 0x1407e6b70
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407e6b80 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      destination2 = (int64_t *)(*argument1 + 8);
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1407e6b80

// @f4 0x1407e6c20
// BGSAssualtActorEvent::CreateMembers   bgscombatevents.h:66
namespace f4m_1407e6c30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407e6c30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown1407e6c30Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown1407e6c30Entry* entry, uint32_t type, const char* name, const void* value);

extern const char DAT_142d02fdc[];
extern const char DAT_142d02fe0[];
extern const char DAT_142d02fec[];
extern const char DAT_142d02ff0[];

// A BSTArray of entries on the heap allocator.
struct Unknown1407e6c30Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown1407e6c30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1407e6c30Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1407e6c30Entry* slot = static_cast<Unknown1407e6c30Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown1407e6c30Array BGSAssualtActorEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSAssualtActorEvent_CreateMembers()
{
    BGSAssualtActorEvent_MemberArray.Add(0, "Victim", DAT_142d02fdc);
    BGSAssualtActorEvent_MemberArray.Add(0, "Attacker", DAT_142d02fe0);
    BGSAssualtActorEvent_MemberArray.Add(2, "Location", DAT_142d02fec);
    BGSAssualtActorEvent_MemberArray.Add(3, "Crime", DAT_142d02ff0);
}
}   // namespace f4m_1407e6c30

// @f4 0x1407e70d0
// BSTArray<BGSStoryEventMember,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1407e70e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, allocation, 0);
}

struct BufferEntry
{
    uint64_t key;
    void* allocation;
    size_t length;

    void Clear()
    {
        if (allocation)
        {
            ReleaseAllocation(allocation);
            allocation = 0;
        }
    }
};

struct BufferArray
{
    BufferEntry* entries;

    void BSTArray_DestructItems(uint32_t first, uint32_t count);
};

void BufferArray::BSTArray_DestructItems(uint32_t first, uint32_t count)
{
    BufferEntry* entry = entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Clear();
            ++entry;
        } while (--remaining);
    }
}
}   // namespace f4m_1407e70e0

// @f4 0x142a69610
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a69620 {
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
}   // namespace f4m_142a69620

// @f4 0x142a69640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a69650 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a69650

// @f4 0x142a69650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a69660 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a69660

// @f4 0x142a69660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a69670 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a69670

// @f4 0x142a69670
// `dynamic initializer for 'BGSAssualtActorEvent::MemberArray''   bgscombatevents.cpp:38
namespace f4m_142a69680 {
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern unsigned char DAT_145a57b80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray();

void init_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAssualtActorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b80);
    atexit_f(destroy_MemberArray);
}
}   // namespace f4m_142a69680

// @f4 0x142a696a0
// `dynamic initializer for 'BGSKillActorEvent::MemberArray''   bgscombatevents.cpp:17
namespace f4m_142a696b0 {
extern unsigned char BGSKillActorEvent_MemberArray[];
extern unsigned char DAT_145a57b60[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_2();

void init_MemberArray_2()
{
    BSTArrayHeapAllocator_ctor(BGSKillActorEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b60);
    atexit_f(destroy_MemberArray_2);
}
}   // namespace f4m_142a696b0

// @f4 0x142a696d0
// `dynamic initializer for 'BGSTriggerMineExplosionEvent::MemberArray''   bgscombatevents.cpp:55
namespace f4m_142a696e0 {
extern unsigned char BGSTriggerMineExplosionEvent_MemberArray[];
extern unsigned char DAT_145a57b98[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_MemberArray_3();

void init_MemberArray_3()
{
    BSTArrayHeapAllocator_ctor(BGSTriggerMineExplosionEvent_MemberArray);
    BSTArrayBase_ctor(DAT_145a57b98);
    atexit_f(destroy_MemberArray_3);
}
}   // namespace f4m_142a696e0

// @f4 0x142a69700
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a69710 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a69710

// @f4 0x142a69710
// `dynamic initializer for 'RegisterBGSAssualtActorEvent''   bgscombatevents.cpp:38
namespace f4m_142a69720 {
extern const char DAT_142d03064[];  // "ASSU"
extern const char DAT_142d03070[];  // "Assualt Actor Event"
extern unsigned int BGSAssualtActorEvent_uiIndex;
extern unsigned char BGSAssualtActorEvent_MemberArray[];
extern "C" __declspec(thread) int etMemContextS;

void BGSAssualtActorEvent_CreateMembers(); // BGSAssualtActorEvent::CreateMembers  // src: PDB 1.10.155
void* BSTSingletonImplicit_QInstance(); // BSTSingletonImplicit<BGSStoryEventManager>::QInstance  // src: PDB 1.10.155
unsigned int BGSStoryEventManager_RegisterEvent(void* manager, const char* eventName, const char* eventCode, void* memberArray, bool flag); // BGSStoryEventManager::RegisterEvent  // src: PDB 1.10.155

// dynamic initializer for 'RegisterBGSAssualtActorEvent'  // src: PDB 1.10.155
unsigned int init_RegisterBGSAssualtActorEvent()
{
    int savedGuard = etMemContextS;
    etMemContextS = 108;

    BGSAssualtActorEvent_CreateMembers();
    void* manager = BSTSingletonImplicit_QInstance();
    unsigned int result = BGSStoryEventManager_RegisterEvent(manager, DAT_142d03070, DAT_142d03064, BGSAssualtActorEvent_MemberArray, false);

    etMemContextS = savedGuard;
    BGSAssualtActorEvent_uiIndex = result;
    return result;
}
}   // namespace f4m_142a69720

// @f4 0x142a69780
// `dynamic initializer for 'RegisterBGSKillActorEvent''   bgscombatevents.cpp:17
namespace f4m_142a69790 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSKillActorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSKillActorEvent_uiIndex;

void BGSKillActorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Kill Actor Event", id "KILL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterKillActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSKillActorEvent_CreateMembers();
    BGSKillActorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Kill Actor Event", "KILL", BGSKillActorEvent_MemberArray, false);
}
}   // namespace f4m_142a69790

// @f4 0x142a697f0
// `dynamic initializer for 'RegisterBGSTriggerMineExplosionEvent''   bgscombatevents.cpp:55
namespace f4m_142a69800 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTriggerMineExplosionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

void BGSTriggerMineExplosionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trigger Mine Explosion Event", id "TMEE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTriggerMineExplosionEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTriggerMineExplosionEvent_CreateMembers();
    BGSTriggerMineExplosionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_QInstance(), "Trigger Mine Explosion Event", "TMEE", BGSTriggerMineExplosionEvent_MemberArray, false);
}
}   // namespace f4m_142a69800

// @f4 0x142bc00b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc00c0 {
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
}   // namespace f4m_142bc00c0

// @f4 0x142bc0110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc0120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc0120

// @f4 0x142bc0120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc0130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc0130

// @f4 0x142bc0130
// `dynamic atexit destructor for 'BGSAssualtActorEvent::MemberArray''
namespace f4m_142bc0140 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAssualtActorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray() {
    if (BGSAssualtActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAssualtActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAssualtActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAssualtActorEvent_MemberArray.allocator.Deallocate();
        BGSAssualtActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAssualtActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAssualtActorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0140

// @f4 0x142bc01f0
// `dynamic atexit destructor for 'BGSKillActorEvent::MemberArray''
namespace f4m_142bc0200 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSKillActorEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_2() {
    if (BGSKillActorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSKillActorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSKillActorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSKillActorEvent_MemberArray.allocator.Deallocate();
        BGSKillActorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSKillActorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSKillActorEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc0200

// @f4 0x142bc02b0
// `dynamic atexit destructor for 'BGSTriggerMineExplosionEvent::MemberArray''
namespace f4m_142bc02c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTriggerMineExplosionEvent_MemberArray;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void destroy_MemberArray_3() {
    if (BGSTriggerMineExplosionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTriggerMineExplosionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTriggerMineExplosionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTriggerMineExplosionEvent_MemberArray.allocator.Deallocate();
        BGSTriggerMineExplosionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTriggerMineExplosionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTriggerMineExplosionEvent_MemberArray.allocator);
}
}   // namespace f4m_142bc02c0
