#include "f4_common.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <cstdint>
#include "BSFixedString.h"

// @f4 0x140b10bc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b10bd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b10bd0

// @f4 0x140b10c10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b10c20 {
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
}   // namespace f4m_140b10c20

// @f4 0x140b127f0
// <lambda_3b0d8ec1e1f1319da2dfcbff0a9822ec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3b0d8ec1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12800

// @f4 0x140b12870
// <lambda_2e70fc3d1d3dd4aaa07cc4f7527d8d97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2e70fc3d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12880

// @f4 0x140b128f0
// <lambda_394636bec82404e0f3798b09c401a169>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b12900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_394636be_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b12900

// @f4 0x140b12ab0
// <lambda_2cedf3b0a6546d03f6c1e3b2b245adc0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12ac0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b12ac0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b12ac0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b12ac0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b12ac0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2cedf3b0_op_call(void* context, Entry140b12ac0** item)
{
    EntryManager140b12ac0* manager = DAT_1458cd0a0;
    Entry140b12ac0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b12ac0

// @f4 0x140b12b00
// <lambda_2cedf3b0a6546d03f6c1e3b2b245adc0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2cedf3b0(ManagedObject* const& object)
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
}   // namespace f4m_140b12b10

// @f4 0x140b12bb0
// <lambda_88f9193ef19dcacbd622679b2eb374cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b12bc0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_88f9193e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b12bc0

// @f4 0x140b12bd0
// <lambda_88f9193ef19dcacbd622679b2eb374cc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b12be0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_88f9193e(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b12be0

// @f4 0x140b13300
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<WorkbenchMenuBase::ModChoiceData const &>   bstarray.inl:1352
namespace f4m_140b13310 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor(ModChoice*, const ModChoice&);

template<> template<>
// src: PC_PDB_2019 0x140b13310
void BSTArray<ModChoice>::ConstructItems<const ModChoice&>(unsigned aiStartIndex, unsigned aiCount, const ModChoice& aP0)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor(next, aP0);
    }
}
}   // namespace f4m_140b13310

// @f4 0x140b13f60
// WorkbenchMenuBase::ModChoiceData::`scalar deleting destructor'
namespace f4m_140b13f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void WorkbenchMenuBase_ModChoiceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* WorkbenchMenuBase_ModChoiceData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    WorkbenchMenuBase_ModChoiceData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b13f70

// @f4 0x140b140f0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b14100 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* a_elem, const void* a_src);

struct Functor_140b14100 {
    void* vftable;
    void* m_allocator;
};

struct Array_140b14100 {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_Add_3(Array_140b14100* a_this, const void* a_src) {
    Functor_140b14100 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x38);
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace f4m_140b14100

// @f4 0x140b14230
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b14240 {
struct WorkbenchMenuBase_ModChoiceData;  // WorkbenchMenuBase::ModChoiceData

// BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>
struct WorkbenchMenuBase_ModChoiceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t WorkbenchMenuBase_ModChoiceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(WorkbenchMenuBase::ModChoiceData) */);
}
}   // namespace f4m_140b14240

// @f4 0x140b14300
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b14310 {
extern "C" void WorkbenchMenuBase_ModChoiceData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140b14310

// @f4 0x140b14470
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b14480 {
// The same machine code as BSTArray<BSPathingStart,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1411f5480); the declarations below are named after that copy's types.

// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void WorkbenchMenuBase_ModChoiceData_dtor();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->WorkbenchMenuBase_ModChoiceData_dtor();
        ++item;
    }
}
}   // namespace f4m_140b14480

// @f4 0x140b144c0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:105
namespace f4m_140b144d0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b144d0

// @f4 0x140b14820
// WorkbenchMenuBase::QWorkbenchRef   workbenchmenubase.h:161
namespace f4m_140b14830 {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* WorkbenchMenuBase_QWorkbenchRef(Obj* self) { return self->m_value; }
}   // namespace f4m_140b14830

// @f4 0x140b14940
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140b14950 {
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

struct Container
{
    void* m_pData;   // 0x00
};

void BSTArray_Swap_2(Container* self, uint32_t a2, uint32_t a3)
{
    char* base = (char*)self->m_pData;
    uint8_t buffer[0x38];
    BSTArrayInternal_SwapElements(base + 0x38 * (int64_t)a2, base + 0x38 * (int64_t)a3, buffer, 0x38);
}
}   // namespace f4m_140b14950

// @f4 0x140b149b0
// BSTArrayInternal::SwapItems<WorkbenchMenuBase::ModChoiceData,56>::Swap   bstarray.inl:1231
namespace f4m_140b149c0 {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x38-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_Swap_2(void* target, void* source)
{
    char scratch[0x38];
    BSTArrayInternal_SwapElements(target, source, scratch, 0x38);
}
}   // namespace f4m_140b149c0

// @f4 0x142a833e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a833f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a833f0

// @f4 0x142a833f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a83400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a83400

// @f4 0x142a83400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a83410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a83410

// @f4 0x142bcbeb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcbec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcbec0

// @f4 0x142bcbec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcbed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcbed0

// @f4 0x142bcbed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcbee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcbee0
