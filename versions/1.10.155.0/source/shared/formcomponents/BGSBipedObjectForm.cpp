#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140138920
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140138930 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138930

// @f4 0x140138970
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140138980 {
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
}   // namespace f4m_140138980

// @f4 0x1401389c0
// BGSBipedObjectForm::BGSBipedObjectForm   bgsbipedobjectform.cpp:40
namespace f4m_1401389d0 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
};
extern void* DAT_142c57da8[];

Object* BGSBipedObjectForm_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c57da8;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401389d0

// @f4 0x1401389e0
// BGSBipedObjectForm::~BGSBipedObjectForm   bgsbipedobjectform.cpp:46
namespace f4m_1401389f0 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_1401389f0(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_1401389f0

// @f4 0x140138a00
// BGSBipedObjectForm::InitializeDataComponent   bgsbipedobjectform.cpp:57
namespace f4m_140138a10 {
struct Object_140138a10
{
    void BGSBipedObjectForm_InitializeDataComponent();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_140138a10::BGSBipedObjectForm_InitializeDataComponent()
{
    value = 0;
}
}   // namespace f4m_140138a10

// @f4 0x140138a10
// BGSBipedObjectForm::ClearDataComponent   bgsbipedobjectform.cpp:65
namespace f4m_140138a20 {
// Does nothing (an empty override or callback).
void BGSBipedObjectForm_ClearDataComponent()
{
}
}   // namespace f4m_140138a20

// @f4 0x140138a20
// BGSBipedObjectForm::InitComponent   bgsbipedobjectform.cpp:81
namespace f4m_140138a30 {
// Does nothing (an empty override or callback).
void BGSBipedObjectForm_InitComponent()
{
}
}   // namespace f4m_140138a30

// @f4 0x140138a30
// BGSBipedObjectForm::CopyComponent   bgsbipedobjectform.cpp:88
namespace f4m_140138a40 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d5ca0[];
extern unsigned char DAT_1436cdee8[];

void BGSBipedObjectForm_CopyComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436d5ca0), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140138a40

// @f4 0x140138a80
// BGSBipedObjectForm::FillsMatchingBipedSlots   bgsbipedobjectform.cpp:123
namespace f4m_140138a90 {
// An object with a 32-bit mask at +0x8.
struct MaskHolder_140138a90
{
	void* unk00;          // 00
	unsigned int m_mask;  // 08

	bool BGSBipedObjectForm_FillsMatchingBipedSlots(const MaskHolder_140138a90& a_other) const;
};

// True when the two masks share a bit.
bool MaskHolder_140138a90::BGSBipedObjectForm_FillsMatchingBipedSlots(const MaskHolder_140138a90& a_other) const
{
	return (m_mask & a_other.m_mask) != 0;
}
}   // namespace f4m_140138a90

// @f4 0x140138a90
// BGSBipedObjectForm::FillsBipedSlot   bgsbipedobjectform.cpp:131
namespace f4m_140138aa0 {
// A 32-bit set at +0x08.  src: reasoned name
struct BitSet {
    char unknown000[8];
    uint32_t bits;

    bool BGSBipedObjectForm_FillsBipedSlot(int bit) const;
};

bool BitSet::BGSBipedObjectForm_FillsBipedSlot(int bit) const
{
    if (bit >= 32)
        return false;
    return (bits & (1 << bit)) ? true : false;
}
}   // namespace f4m_140138aa0

// @f4 0x140138ab0
// BGSBipedObjectForm::SetFillsBipedSlot   bgsbipedobjectform.cpp:143
namespace f4m_140138ac0 {
extern "C" void BGSBipedObjectForm_SetFillsBipedSlot(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x8];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace f4m_140138ac0

// @f4 0x140138ae0
// BGSBipedObjectForm::GetFormAsBipedObject   bgsbipedobjectform.cpp:153
namespace f4m_140138af0 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* SelectSubObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138af0

// @f4 0x140138b10
// BGSBipedObjectForm::GetFormAsBipedObject   bgsbipedobjectform.cpp:182
namespace f4m_140138b20 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* BGSBipedObjectForm_GetFormAsBipedObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138b20

// @f4 0x140138b40
// <lambda_feeadc0a8afdb47b96b0ad20729568a6>::<lambda_feeadc0a8afdb47b96b0ad20729568a6>   bsqueuedresourcecollection.h:216
namespace f4m_140138b50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_feeadc0a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140138b50

// @f4 0x140138b50
// <lambda_feeadc0a8afdb47b96b0ad20729568a6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140138b60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_feeadc0a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138b60

// @f4 0x140138bd0
// <lambda_b064ba2fdcc25ba59f3128959b90cfb8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140138be0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b064ba2f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138be0

// @f4 0x140138c60
// <lambda_a73f1771c073ea7ea3c74e360ee1b215>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140138c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a73f1771_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140138c70

// @f4 0x140138cb0
// <lambda_a73f1771c073ea7ea3c74e360ee1b215>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140138cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a73f1771(ManagedObject* const& object)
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
}   // namespace f4m_140138cc0

// @f4 0x140138d30
// <lambda_dbe5bc55cce6a706db2e44292954155c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140138d40 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_dbe5bc55_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140138d40

// @f4 0x140138d50
// <lambda_dbe5bc55cce6a706db2e44292954155c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140138d60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dbe5bc55(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140138d60

// @f4 0x140138d90
// BGSBipedObjectForm::`scalar deleting destructor'
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_140138da0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSBipedObjectForm_scalar_deleting_destructor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140138da0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429aa7b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aa7c0 {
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
}   // namespace f4m_1429aa7c0

// @f4 0x1429aa7e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aa7f0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aa7f0

// @f4 0x1429aa7f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aa800 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aa800

// @f4 0x1429aa800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aa810 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aa810

// @f4 0x1429aa810
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aa820 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aa820

// @f4 0x1429aa820
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aa830 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aa830

// @f4 0x1429aa840
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aa850 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aa850

// @f4 0x1429aa860
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aa870 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aa870

// @f4 0x1429aa870
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aa880 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aa880

// @f4 0x1429aa890
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aa8a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aa8a0

// @f4 0x1429aa8b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aa8c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aa8c0

// @f4 0x1429aa8d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aa8e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aa8e0

// @f4 0x1429aa8f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429aa900 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d33d4;
extern "C" float DAT_1458d33d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d33d4 = v;
    DAT_1458d33d8 = v;
}
}   // namespace f4m_1429aa900

// @f4 0x1429aa920
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429aa930 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d33c4;
extern "C" float DAT_1458d33c8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d33c4 = v;
    DAT_1458d33c8 = v;
}
}   // namespace f4m_1429aa930

// @f4 0x142b57100
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57110 {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct TheType {
    virtual void v0();
    virtual void Destroy();
    long field08;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    TheType* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot DAT_1458cd038;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void destroy_HandleEntries() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        TheType* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->field08) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace f4m_142b57110

// @f4 0x142b57160
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b57170

// @f4 0x142b57170
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b57180

// @f4 0x142b57180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57190
