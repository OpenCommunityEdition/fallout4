#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b17610
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b17620 {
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
}   // namespace f4m_140b17620

// @f4 0x140b17660
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b17670 {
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
}   // namespace f4m_140b17670

// @f4 0x140b27cd0
// <lambda_62da51822ea405a7ca1199384f897bf1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_62da5182_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27ce0

// @f4 0x140b27d50
// <lambda_a8a1aecf5d873e91afa6b62b239b7cc7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a8a1aecf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27d60

// @f4 0x140b27dd0
// <lambda_1820dcb144597cd190c709a586bba0c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1820dcb1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27de0

// @f4 0x140b27f90
// <lambda_ad6b0286bbfe9ac433797083f355ab05>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b27fa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b27fa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b27fa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b27fa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b27fa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ad6b0286_op_call(void* context, Entry140b27fa0** item)
{
    EntryManager140b27fa0* manager = DAT_1458cd0a0;
    Entry140b27fa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b27fa0

// @f4 0x140b27fe0
// <lambda_ad6b0286bbfe9ac433797083f355ab05>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b27ff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad6b0286(ManagedObject* const& object)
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
}   // namespace f4m_140b27ff0

// @f4 0x140b28090
// <lambda_484e29d598b289e581303f25bad23fcc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b280a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_484e29d5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b280a0

// @f4 0x140b280b0
// <lambda_484e29d598b289e581303f25bad23fcc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b280c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_484e29d5(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b280c0

// @f4 0x140b29910
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<std::nullptr_t,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:653
namespace f4m_140b29920 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* pElem, unsigned int arg2, void* arg3, unsigned char arg4);

struct Struct_140b29920 {
    char* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140b29920 {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add(Struct_140b29920* pThis, void* arg2, void* arg3, unsigned char arg4) {
    Functor_140b29920 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = pThis->m_o00 + (unsigned long long)idx * 0x38;
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor(elem, 0, arg3, arg4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29920

// @f4 0x140b29a10
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:653
namespace f4m_140b29a20 {
struct Functor_140b29a20 {
    void* vftable;
    void* alloc;
};

struct Obj_140b29a20 {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* slot, void* a2, void* a3, uint8_t a4);

uint32_t BSTArray_Add_5(Obj_140b29a20* self, void* a2, void* a3, uint8_t a4) {
    Functor_140b29a20 functor;
    functor.vftable = &DAT_142c4a948;
    functor.alloc = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x38;
        if (slot) {
            WorkbenchMenuBase_ModChoiceData_ctor(slot, a2, a3, a4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29a20

// @f4 0x140b29ab0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Add<BGSInventoryItem *,int>   bstarray.inl:641
namespace f4m_140b29ac0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140b29ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_6(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140b29ac0::BSTArray_Add_6(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140b29ac0

// @f4 0x140b29fe0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<std::nullptr_t,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:1380
namespace f4m_140b29ff0 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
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
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor(ModChoice*, const BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char);

template<> template<>
// src: PC_PDB_2019 0x140b29ff0
void BSTArray<ModChoice>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, std::nullptr_t aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor(next, aP0, aP1, aP2);
    }
}
}   // namespace f4m_140b29ff0

// @f4 0x140b2a140
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:1380
namespace f4m_140b2a150 {
class BGSConstructibleObject;
class TESBoundObject;
class TESForm;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class A, class B> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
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

        void WorkbenchMenuBase_ModChoiceData_ctor(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char) throw();
        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod, unsigned char rank) {
            WorkbenchMenuBase_ModChoiceData_ctor(recipe, mod, rank);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140b2a150
void BSTArray<WorkbenchMenuBase::ModChoiceData>::ConstructItems<BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2);
}
}   // namespace f4m_140b2a150

// @f4 0x140b30ab0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:104
namespace f4m_140b30ac0 {
void IMenu_HandleEvent();

void WorkbenchMenuBase_HandleEvent(void)
{
    IMenu_HandleEvent();
    return;
}
}   // namespace f4m_140b30ac0

// @f4 0x140b30ac0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:103
namespace f4m_140b30ad0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent_2(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b30ad0
