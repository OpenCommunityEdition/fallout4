#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x140f1e6b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f1e6c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e6c0

// @f4 0x140f1e700
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f1e710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f1e710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f1e710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f1e710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f1e710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f1e710** item)
{
    EntryManager140f1e710* manager = DAT_1458cd0a0;
    Entry140f1e710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f1e710

// @f4 0x140f1e810
// TESActionData::GetActorState   tesactiondata.cpp:30
namespace f4m_140f1e820 {
// The actor state of the action's reference at +8: when it is an actor (ACHR), its ActorState base; otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR); its bases and members up to +0x110 as one block
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xF0];
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    unsigned char unknown008[0x10];
};

// src: RTTI (ActorState; a base of Actor at +0x128)
class ActorState
{
public:
    virtual ~ActorState();
};

// src: RTTI (Actor; TESObjectREFR at +0, MagicTarget at +0x110, ActorState at +0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: RTTI (TESActionData; bases BGSActionData, ActionInput); the reference field is named by its offset
class TESActionData
{
public:
    virtual ~TESActionData();
    ActorState* TESActionData_GetActorState() const;

    TESObjectREFR* unknown008;   // 008
};

ActorState* TESActionData::TESActionData_GetActorState() const
{
    TESObjectREFR* reference = unknown008;
    Actor* actor = NULL;
    if (reference)
        actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return actor;
}
}   // namespace f4m_140f1e820

// @f4 0x140f1e840
// TESActionData::GetActionQueue   tesactiondata.cpp:39
namespace f4m_140f1e850 {
class TESActionData;

int TESActionData_GetActionQueue(const TESActionData*)
{
    return 0;
}
}   // namespace f4m_140f1e850

// @f4 0x140f1e850
// TESActionData::GetAnimationSequencer   tesactiondata.cpp:48
namespace f4m_140f1e860 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void* Get() = 0;  // vtable +0x2b8
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* TESActionData_GetAnimationSequencer();
};

// The part's value, or null when there is no part.
void* Owner::TESActionData_GetAnimationSequencer()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_140f1e860

// @f4 0x140f1e870
// TESActionData::DoIt   tesactiondata.cpp:69
namespace f4m_140f1e880 {
extern void* DAT_145aa4710;
void ActorMediator_DoAction(void*, void*);

void TESActionData_DoIt(void* apArg1)
{
    ActorMediator_DoAction(DAT_145aa4710, apArg1);
}
}   // namespace f4m_140f1e880

// @f4 0x140f1e890
// <lambda_c9b19c4aa7cda3a4dac3754b5c6568a4>::<lambda_c9b19c4aa7cda3a4dac3754b5c6568a4>   bsqueuedresourcecollection.h:216
namespace f4m_140f1e8a0 {
struct Pair140f1e8a0 { int value; };

Pair140f1e8a0* lambda_c9b19c4a_ctor(Pair140f1e8a0* self, Pair140f1e8a0* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f1e8a0

// @f4 0x140f1e8a0
// <lambda_c9b19c4aa7cda3a4dac3754b5c6568a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f1e8b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c9b19c4a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e8b0

// @f4 0x140f1e920
// <lambda_0cbff03c5eb1df824e31c8842a0400eb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f1e930 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0cbff03c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1e930

// @f4 0x140f1e9b0
// <lambda_379bbe1379ea2c7426da91971640aac7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f1e9c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_379bbe13_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f1e9c0

// @f4 0x140f1e9d0
// <lambda_379bbe1379ea2c7426da91971640aac7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f1e9e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_379bbe13(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f1e9e0

// @f4 0x140f1ea20
// <lambda_f3f84950b23cece7207a19c3c0f53eb4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f1ea30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f3f84950_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f1ea30

// @f4 0x140f1ea70
// <lambda_f3f84950b23cece7207a19c3c0f53eb4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f1ea80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f3f84950(ManagedObject* const& object)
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
}   // namespace f4m_140f1ea80

// @f4 0x140f1ead0
// TESActionData::TESActionData   tesactiondata.h:38
namespace f4m_140f1eae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BGSActionData_ctor(ConstructedObject* object);

extern const char DAT_142c4a2a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* TESActionData_ctor(ConstructedObject* object)
{
    BGSActionData_ctor(object);
    object->vtable = &DAT_142c4a2a8;
    return object;
}
}   // namespace f4m_140f1eae0

// @f4 0x140f1eb00
// TESActionData::CopyTo   tesactiondata.h:37
namespace f4m_140f1eb10 {
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);
private:
    BSStringPool::Entry* entry;
};

class ActionInput {
protected:
    virtual ~ActionInput();
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence, kSequence, kSequenceEnd };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;

    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }
};

class BGSActionData : public ActionInput, public ActionOutput {
    unsigned int flags;
};

class TESActionData : public BGSActionData {
protected:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140f1eb10
void TESActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace f4m_140f1eb10

// @f4 0x142aade40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aade50 {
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
}   // namespace f4m_142aade50

// @f4 0x142aade70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aade80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aade80

// @f4 0x142aade80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aade90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aade90

// @f4 0x142aade90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aadea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aadea0

// @f4 0x142aadea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aadeb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aadeb0

// @f4 0x142aadeb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aadec0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aadec0

// @f4 0x142aaded0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aadee0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aadee0

// @f4 0x142aadef0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aadf00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aadf00

// @f4 0x142aadf00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aadf10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aadf10

// @f4 0x142aadf20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aadf30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aadf30

// @f4 0x142aadf40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aadf50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aadf50

// @f4 0x142aadf60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aadf70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aadf70

// @f4 0x142aadf80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aadf90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad2884;
extern float DAT_145ad2888;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad2884 = fBS2HkScaleSC_f;
	DAT_145ad2888 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aadf90

// @f4 0x142aadfb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aadfc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad2874;
extern float DAT_145ad2878;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad2874 = fHk2BSScaleSC;
	DAT_145ad2878 = fHk2BSScaleSC;
}
}   // namespace f4m_142aadfc0

// @f4 0x142be4cc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4cd0 {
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
}   // namespace f4m_142be4cd0

// @f4 0x142be4d20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be4d30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be4d30

// @f4 0x142be4d30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be4d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be4d40

// @f4 0x142be4d40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be4d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be4d50
