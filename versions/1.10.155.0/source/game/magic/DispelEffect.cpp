#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x140c5bf70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c5bf80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c5bf80

// @f4 0x140c5bf90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c5bfa0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c5bfa0

// @f4 0x140c5bfd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c5bfe0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c5bfe0

// @f4 0x140c5bfe0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5bff0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5bff0

// @f4 0x140c5c030
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c040 {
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
}   // namespace f4m_140c5c040

// @f4 0x140c5c080
// DispelEffect::DispelEffect   dispeleffect.cpp:50
namespace f4m_140c5c090 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2ee18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DispelEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DispelEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = DAT_142d2ee18;
    return this;
}
}   // namespace f4m_140c5c090

// @f4 0x140c5c0b0
// DispelEffect::Instantiate   dispeleffect.cpp:101
namespace f4m_140c5c0c0 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2ee18[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c5c0c0_Tls {
    uint32_t prev;
    _140c5c0c0_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c5c0c0_Tls() { etMemContextS = prev; }
};

struct _140c5c0c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5c0c0(void* a, void* b, void* c) {
    _140c5c0c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5c0c0_Obj* obj = (_140c5c0c0_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d2ee18;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5c0c0

// @f4 0x140c5c310
// `anonymous namespace'::CheckDispelEffectTarget   dispeleffect.cpp:37
namespace f4m_140c5c320 {
char* RTDynamicCast(char*, uint32_t, char*, char*, uint32_t);
extern char DAT_1436cc750[];
extern char DAT_143786c08[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CheckDispelEffectTarget_f(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = RTDynamicCast(value1, 0, DAT_143786c08, DAT_1436cc750, 0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace f4m_140c5c320

// @f4 0x140c5c360
// <lambda_b78d31a62f707e01ce7c46b65490b71a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5c370 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b78d31a6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c370

// @f4 0x140c5c3e0
// <lambda_6eb83a359a128210cbfd00519acf9d6c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5c3f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6eb83a35_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c3f0

// @f4 0x140c5c460
// <lambda_c7ca29967c42b936fbedcfe8ab852431>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5c470 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c7ca2996_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c470

// @f4 0x140c5c4f0
// <lambda_d985c95ab24a14ca374e669fcb3a50af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d985c95a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5c500

// @f4 0x140c5c510
// <lambda_d985c95ab24a14ca374e669fcb3a50af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5c520 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d985c95a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5c520

// @f4 0x140c5c560
// <lambda_6d63c86e2990c09ff7ec87438481d2f7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c570 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5c570 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5c570 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5c570* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c5c570* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6d63c86e_op_call(void* context, Entry140c5c570** item)
{
    EntryManager140c5c570* manager = DAT_1438ccfd0;
    Entry140c5c570* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5c570

// @f4 0x140c5c5b0
// <lambda_6d63c86e2990c09ff7ec87438481d2f7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5c5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6d63c86e(ManagedObject* const& object)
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
}   // namespace f4m_140c5c5c0

// @f4 0x140c5c610
// <lambda_d8870181dddfb21f06f58bf74ffda2a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d8870181_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5c620

// @f4 0x140c5c660
// <lambda_d8870181dddfb21f06f58bf74ffda2a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5c670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d8870181(ManagedObject* const& object)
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
}   // namespace f4m_140c5c670

// @f4 0x140c5c6c0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::DispelAppropriateEffectsVisitor>   bstarray.h:676
namespace f4m_140c5c6d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int DispelAppropriateEffectsVisitor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = DispelAppropriateEffectsVisitor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c5c6d0

// @f4 0x140c5c730
// ActiveEffectList::ForEach<`anonymous namespace'::DispelAppropriateEffectsVisitor>   magictarget.h:62
namespace f4m_140c5c740 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c5c740

// @f4 0x140c5c750
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::DispelAppropriateEffectsVisitor>   magictarget.h:258
namespace f4m_140c5c760 {
struct UpdateArgs;

// Node whose processing depth is tracked in a byte at 0x18.
struct ProcessedNode
{
    uint8_t headerData[0x18];
    uint8_t depth;  // 0x18
};

// Object exposing its node through slot 7.
class NodeOwner
{
public:
    virtual ~NodeOwner();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ProcessedNode* GetNode();
};

void BSTArray_ForEach(ProcessedNode* node, UpdateArgs* args);

// Updates the owner's node, marking it as in progress for the duration.
void MagicTarget_ForEachActiveEffect(NodeOwner* owner, UpdateArgs* args)
{
    ProcessedNode* node = owner->GetNode();
    if (node)
    {
        ++node->depth;
        BSTArray_ForEach(node, args);
        --node->depth;
    }
}
}   // namespace f4m_140c5c760

// @f4 0x140c5c800
// `anonymous namespace'::DispelAppropriateEffectsVisitor::operator()   dispeleffect.cpp:61
namespace f4m_140c5c810 {
struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int v103();
};

struct Obj {
};

struct Holder {
    Obj* obj;
};

extern float DAT_14372dac0;

float MagicItem_GetCost(Sub* sub, void* target);
float ActiveEffect_GetMagnitude(Obj* obj);
void ActiveEffect_Dispel(Obj* obj, int flag);

struct Ctx {
    Obj* obj;
    void* target;

    int DispelAppropriateEffectsVisitor_op_call(Holder* holder);
};

int Ctx::DispelAppropriateEffectsVisitor_op_call(Holder* holder)
{
    Obj* obj = holder->obj;
    if (obj && obj != this->obj)
    {
        Sub* sub = *(Sub**)((uint8_t*)obj + 0x48);
        if (sub->v103() == 0 || sub->v103() == 0xd)
        {
            Obj* selfObj = this->obj;
            float scale = DAT_14372dac0;
            float dist = MagicItem_GetCost(sub, this->target);
            if (dist > ActiveEffect_GetMagnitude(selfObj) * scale)
                return 1;
            ActiveEffect_Dispel(holder->obj, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140c5c810

// @f4 0x140c5c8c0
// DispelEffect::`scalar deleting destructor'
namespace f4m_140c5c8d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DispelEffect;

void ActiveEffect_dtor(DispelEffect* object);  // DispelEffect's destructor

// src: RTTI (slot 0 of DispelEffect's vtable, .?AVDispelEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DispelEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5c8d0

// @f4 0x142a959f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a95a00 {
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
}   // namespace f4m_142a95a00

// @f4 0x142a95a20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a95a30 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a95a30

// @f4 0x142a95a30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a95a40 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a95a40

// @f4 0x142a95a40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a95a50 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a95a50

// @f4 0x142a95a50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95a60 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95a60

// @f4 0x142a95a60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a95a70 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a95a70

// @f4 0x142a95a80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a95a90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a95a90

// @f4 0x142a95aa0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a95ab0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a95ab0

// @f4 0x142a95ab0
// `anonymous namespace'::`dynamic initializer for 'dispelRegistrar''   dispeleffect.cpp:42
namespace f4m_142a95ac0 {
extern unsigned char DAT_145a6a280[];

void DispelEffect_Instantiate();
void CheckDispelEffectTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_dispelRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a280, 2, DispelEffect_Instantiate, 0, CheckDispelEffectTarget_f);
}
}   // namespace f4m_142a95ac0

// @f4 0x142a95ae0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a95af0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a95af0

// @f4 0x142a95b00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95b10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95b10

// @f4 0x142a95b20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95b30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95b30

// @f4 0x142a95b40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95b50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95b50

// @f4 0x142a95b60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a95b70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a2a4;
extern float DAT_145a6a2a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a2a4 = fBS2HkScaleSC_f;
	DAT_145a6a2a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a95b70

// @f4 0x142a95b90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a95ba0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a294;
extern float DAT_145a6a298;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a294 = fHk2BSScaleSC;
	DAT_145a6a298 = fHk2BSScaleSC;
}
}   // namespace f4m_142a95ba0

// @f4 0x142bd4f50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4f60 {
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
void DestroyNiPtrArray_142bd4f60() {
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
}   // namespace f4m_142bd4f60

// @f4 0x142bd4fb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4fc0

// @f4 0x142bd4fc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4fd0

// @f4 0x142bd4fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4fe0
