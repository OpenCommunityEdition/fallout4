#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1406a2c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a2c70 {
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
}   // namespace f4m_1406a2c70

// @f4 0x1406a2cb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a2cc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a2cc0

// @f4 0x1406a2d00
// BGSAIOperationsMeter::BGSAIOperationsMeter   bgsaiopsmeter.cpp:43
namespace f4m_1406a2d10 {
extern uint64_t DAT_145a01710;
extern uint32_t DAT_143734d38;
extern uint32_t DAT_143734d68;
extern uint32_t DAT_143734d80;

uint64_t BGSAIOperationsMeter_ctor(uint64_t arg1)
{
    DAT_145a01710 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    const uint32_t value3 = DAT_143734d38;
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0;
    const uint32_t value8 = DAT_143734d68;
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value11 = DAT_143734d80;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value11;
    *reinterpret_cast<uint64_t*>(arg1 + 0x34) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x3c) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1406a2d10

// @f4 0x1406a2d50
// BGSAIOperationsMeter::NewFrame   bgsaiopsmeter.cpp:70
namespace f4m_1406a2d60 {
extern uint32_t DAT_143734d38;

struct StreamState_1406a2d60
{
    uint32_t unk00;
    uint32_t position;
    uint32_t generation;
    uint32_t pending;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t highWater;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

void BGSAIOperationsMeter_NewFrame(StreamState_1406a2d60* state)
{
    uint32_t high = state->position;
    if (state->highWater > high)
        high = state->highWater;
    state->highWater = high;

    if (state->pending > 0)
        ++state->generation;
    else
        state->generation = DAT_143734d38;

    state->position = 0;
    state->pending = 0;
    state->unk1c = 0;
    state->unk24 = 0;
    state->unk2c = 0;
}
}   // namespace f4m_1406a2d60

// @f4 0x1406a2da0
// BGSAIOperationsMeter::CheckPermissionForPathing   bgsaiopsmeter.cpp:137
namespace f4m_1406a2db0 {
extern "C" void* pPlayer;
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);

struct FUN_1406a2db0_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BGSAIOperationsMeter_CheckPermissionForPathing(FUN_1406a2db0_Struct* self)
{
    uint32_t value = self->unk08;
    if (self->unk04 >= value) {
        if (!PlayerCharacter_IsSleepingorResting(pPlayer)) {
            ++self->unk0c;
            ++self->unk14;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406a2db0

// @f4 0x1406a2de0
// BGSAIOperationsMeter::LogPathing   bgsaiopsmeter.cpp:157
namespace f4m_1406a2df0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2df0 {
    uint8_t unknown0[4];
    int value;
};

// Updates the object's field in place.
void BGSAIOperationsMeter_LogPathing(Owner_1406a2df0* p) { p->value++; }
}   // namespace f4m_1406a2df0

// @f4 0x1406a2df0
// BGSAIOperationsMeter::CheckAndLogPermissionForPathing   bgsaiopsmeter.cpp:167
namespace f4m_1406a2e00 {
struct Counter {
    uint8_t pad0[0x4];
    uint32_t current;
    uint32_t limit;
    uint32_t overflowA;
    uint8_t pad10[0x4];
    uint32_t overflowB;
};

bool BGSAIOperationsMeter_CheckAndLogPermissionForPathing(Counter* obj)
{
    uint32_t cur = obj->current;
    bool ok = cur < obj->limit;
    if (ok) {
        obj->current = cur + 1;
    } else {
        obj->overflowA++;
        obj->overflowB++;
    }
    return ok;
}
}   // namespace f4m_1406a2e00

// @f4 0x1406a2e10
// BGSAIOperationsMeter::CheckPermissionForEnumRefs   bgsaiopsmeter.cpp:205
namespace f4m_1406a2e20 {
struct Counter
{
    uint8_t unknown000[0x1c];
    uint32_t limit;
    uint32_t value;
    uint32_t firstCount;
    uint32_t secondCount;
};

bool BGSAIOperationsMeter_CheckPermissionForEnumRefs(Counter* counter)
{
    bool limitExceeded = counter->limit < counter->value;
    if (!limitExceeded)
    {
        ++counter->firstCount;
        ++counter->secondCount;
    }
    return limitExceeded;
}
}   // namespace f4m_1406a2e20

// @f4 0x1406a2e30
// BGSAIOperationsMeter::LogEnumRefs   bgsaiopsmeter.cpp:222
namespace f4m_1406a2e40 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2e40 {
    uint8_t unknown0[28];
    int value;
};

// Updates the object's field in place.
void BGSAIOperationsMeter_LogEnumRefs(Owner_1406a2e40* p) { p->value++; }
}   // namespace f4m_1406a2e40

// @f4 0x1406a2e40
// BGSAIOperationsMeter::CheckAndLogPermissionForEnumRefs   bgsaiopsmeter.cpp:186
namespace f4m_1406a2e50 {
struct Obj
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned int a1C;
    unsigned int a20;
    int a24;
    int a28;
};

bool BGSAIOperationsMeter_CheckAndLogPermissionForEnumRefs(Obj* self)
{
    bool less = self->a1C < self->a20;
    if (less)
        self->a1C++;
    else
    {
        self->a24++;
        self->a28++;
    }
    return less;
}
}   // namespace f4m_1406a2e50

// @f4 0x1406a2e60
// BGSAIOperationsMeter::LogUpdateDetection   bgsaiopsmeter.cpp:240
namespace f4m_1406a2e70 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1406a2e70 {
    uint8_t unknown0[44];
    int value;
};

// Updates the object's field in place.
void BGSAIOperationsMeter_LogUpdateDetection(Owner_1406a2e70* p) { p->value++; }
}   // namespace f4m_1406a2e70

// @f4 0x1406a2e70
// BGSAIOperationsMeter::CheckPermissionForUpdateDetection   bgsaiopsmeter.cpp:231
namespace f4m_1406a2e80 {
bool BGSAIOperationsMeter_CheckPermissionForUpdateDetection(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint32_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x30);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2c) < value;
}
}   // namespace f4m_1406a2e80

// @f4 0x1406a2e80
// BGSAIOperationsMeter::LogWanderPointsTried   bgsaiopsmeter.cpp:248
namespace f4m_1406a2e90 {
struct TargetStruct {
    uint8_t unk00[0x34];
    uint32_t count;
    uint32_t unk38;
    uint32_t sum;
    uint32_t max_val;
};

extern "C" void BGSAIOperationsMeter_LogWanderPointsTried(TargetStruct* self, uint32_t val) {
    self->count++;
    self->sum += val;

    if (val > self->max_val) {
        self->max_val = val;
    }

    if (val * 2 > self->max_val) {
        self->unk38++;
    }
}
}   // namespace f4m_1406a2e90

// @f4 0x1406a2eb0
// <lambda_bb91451cbf7dd33e3e461206fe5b673b>::<lambda_bb91451cbf7dd33e3e461206fe5b673b>   bsqueuedresourcecollection.h:216
namespace f4m_1406a2ec0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_bb91451c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406a2ec0

// @f4 0x1406a2ec0
// <lambda_bb91451cbf7dd33e3e461206fe5b673b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a2ed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_bb91451c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2ed0

// @f4 0x1406a2f40
// <lambda_9b0161735195106abe515ef09332fc1b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a2f50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9b016173_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2f50

// @f4 0x1406a2fd0
// <lambda_5a2ac30a379efe9602f3f7f1fbb0ae57>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a2fe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5a2ac30a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406a2fe0

// @f4 0x1406a2ff0
// <lambda_5a2ac30a379efe9602f3f7f1fbb0ae57>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a3000 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5a2ac30a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a3000

// @f4 0x1406a3040
// <lambda_8d8294c79b9fdff644f06fbdc38284af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a3050 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_8d8294c7_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a3050

// @f4 0x1406a3090
// <lambda_8d8294c79b9fdff644f06fbdc38284af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a30a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8d8294c7(ManagedObject* const& object)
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
}   // namespace f4m_1406a30a0

// @f4 0x142a55c30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a55c40 {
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
}   // namespace f4m_142a55c40

// @f4 0x142a55c60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a55c70 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a55c70

// @f4 0x142a55c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a55c80 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a55c80

// @f4 0x142a55c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a55c90 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a55c90

// @f4 0x142a55c90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a55ca0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a55ca0

// @f4 0x142a55ca0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a55cb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a55cb0

// @f4 0x142a55cc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a55cd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a55cd0

// @f4 0x142a55ce0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a55cf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a55cf0

// @f4 0x142a55cf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a55d00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a55d00

// @f4 0x142a55d10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a55d20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a55d20

// @f4 0x142a55d30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a55d40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a55d40

// @f4 0x142a55d50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a55d60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a55d60

// @f4 0x142a55ef0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a55f00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a01704;
extern float DAT_145a01708;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a01704 = fBS2HkScaleSC_f;
	DAT_145a01708 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a55f00

// @f4 0x142a55f20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a55f30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a016f4;
extern float DAT_145a016f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a016f4 = fHk2BSScaleSC;
	DAT_145a016f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a55f30

// @f4 0x142bb81f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb8200 {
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
void DestroyNiPtrArray_142bb8200() {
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
}   // namespace f4m_142bb8200

// @f4 0x142bb8250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb8260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb8260

// @f4 0x142bb8260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb8270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb8270

// @f4 0x142bb8270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb8280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb8280
