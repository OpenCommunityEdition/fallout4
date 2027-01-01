#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x1406990b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406990c0 {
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
}   // namespace f4m_1406990c0

// @f4 0x140699100
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140699110 {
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
}   // namespace f4m_140699110

// @f4 0x140699170
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140699180 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140699180

// @f4 0x1406991d0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1406991e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1406991e0

// @f4 0x140699210
// ActionPoints::GetAttackAction   actionpoints.cpp:80
namespace f4m_140699220 {
// Maps 0 to 0, 5-6 to 2, 7 and 9 to 4, the other values up to 11 to 1, and anything above 11 to 12.
// src: reasoned name
// What the values stand for is not known yet.
int MapCategoryToGroup(int value)
{
    if ((unsigned int)value <= 11) {
        switch (value) {
        case 0:
            return 0;
        case 5:
        case 6:
            return 2;
        case 7:
        case 9:
            return 4;
        default:
            return 1;
        }
    }
    return 12;
}
}   // namespace f4m_140699220

// @f4 0x140699250
// ActionPoints::GetBaseActionPoints   actionpoints.cpp:112
namespace f4m_140699260 {
struct FUN_140699260_Entry
{
    uint64_t unk00;
    float    value; // 0x08
};

extern FUN_140699260_Entry* pActionPointsMap[12];

// Reasoned: the value of one of the 12 table entries, 0 when out of range.
float ActionPoints_GetBaseActionPoints(int32_t index)
{
    if ((uint32_t)index <= 11)
        return pActionPointsMap[index]->value;
    return 0.0f;
}
}   // namespace f4m_140699260

// @f4 0x140699280
// ActionPoints::GetActionPoints   actionpoints.cpp:135
namespace f4m_140699290 {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

extern Entry* pActionPointsMap[];

void ActionPoints_AdjustActionPoints(int32_t index, float scale, uint32_t a, uint32_t b);

void ActionPoints_GetActionPoints(int32_t index, uint8_t a, uint8_t b)
{
    float scale = 0.0f;
    if ((uint32_t)index <= 0xb)
    {
        scale = pActionPointsMap[index]->scale;
    }
    ActionPoints_AdjustActionPoints(index, scale, a, b);
}
}   // namespace f4m_140699290

// @f4 0x1406992b0
// ActionPoints::GetWeaponAttackActionPoints   actionpoints.cpp:149
namespace f4m_1406992c0 {
// The reference-counted instance data at +0x08.  src: PDB 1.10.155
struct InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0x00
    uint32_t     refCount; // +0x08
    uint8_t      pad00c[0xe8];
    float        actionPoints; // +0xf4
};

// The object at +0x00.  src: reasoned name
struct WeaponInstance
{
    uint8_t pad000[0x28c];
    float   actionPoints; // +0x28c
    uint8_t pad290[0x3f];
    int8_t  action; // +0x2cf
};

// The weapon with its two nodes.  src: reasoned name
struct Weapon
{
    WeaponInstance* object;       // +0x00
    InstanceData*   instanceData; // +0x08
};

extern "C" float DAT_143734560;

extern "C" float ActionPoints_AdjustActionPoints(int mode, float value, int vats, int special);

// Returns the action points for the selected weapon action and releases the instance data.  src: PDB 1.10.155
float GetWeaponAttackActionPoints(Weapon* self, uint8_t vats, uint8_t special)
{
    WeaponInstance* object = self->object;

    float value;
    if (object != nullptr)
    {
        InstanceData* data = self->instanceData;
        if (data != nullptr)
            value = data->actionPoints;
        else
            value = object->actionPoints;
    }
    else
        value = DAT_143734560;

    int32_t kind = self->object != nullptr ? self->object->action : 0;
    int32_t mode = 12;

    if ((uint32_t)kind <= 11)
    {
        if (kind != 0)
        {
            if (kind <= 4 || (kind > 6 && ((kind - 7) & ~2) != 0))
                mode = 1;
            else if (kind <= 6)
                mode = 2;
            else
                mode = 4;
        }
        else
            mode = 0;
    }

    float result = ActionPoints_AdjustActionPoints(mode, value, vats, special);

    InstanceData* data = self->instanceData;
    if (data != nullptr)
    {
        if (_InterlockedDecrement((long*)&data->refCount) == 0)
            data->dtr_TBO_InstanceData(1);
    }

    return result;
}
}   // namespace f4m_1406992c0

// @f4 0x140699510
// ActionPoints::IsAttackAction   actionpoints.cpp:241
namespace f4m_140699520 {
bool ActionPoints_IsAttackAction(unsigned int value)
{
    return value <= 0x4u;
}
}   // namespace f4m_140699520

// @f4 0x140699520
// ActionPoints::IsMeleeAttackAction   actionpoints.cpp:258
namespace f4m_140699530 {
bool ActionPoints_IsMeleeAttackAction(unsigned int value)
{
    return value <= 0x2u;
}
}   // namespace f4m_140699530

// @f4 0x140699530
// <lambda_2d731dcda77895b890a836e15a78f99a>::<lambda_2d731dcda77895b890a836e15a78f99a>   bsqueuedresourcecollection.h:216
namespace f4m_140699540 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_2d731dcd_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140699540

// @f4 0x140699540
// <lambda_2d731dcda77895b890a836e15a78f99a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140699550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d731dcd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140699550

// @f4 0x1406995c0
// <lambda_6826f20dd479778f55653569ba12fcbd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406995d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6826f20d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406995d0

// @f4 0x140699650
// <lambda_beb25cb60b1b6bce455c0f2a4d26589e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140699660 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_beb25cb6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140699660

// @f4 0x140699670
// <lambda_beb25cb60b1b6bce455c0f2a4d26589e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140699680 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_beb25cb6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140699680

// @f4 0x1406996c0
// <lambda_f4dc0614d83ce45f1a3148245d54fb50>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406996d0 {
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

bool lambda_f4dc0614_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406996d0

// @f4 0x140699710
// <lambda_f4dc0614d83ce45f1a3148245d54fb50>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140699720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4dc0614(ManagedObject* const& object)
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
}   // namespace f4m_140699720

// @f4 0x142a54d00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a54d10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a54d10

// @f4 0x142a54d20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a54d30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a54d30

// @f4 0x142a54d40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a54d50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a54d50

// @f4 0x142a55300
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a55310 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a55310

// @f4 0x142a55320
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a55330 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a55330

// @f4 0x142a55340
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a55350 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a55350

// @f4 0x142a55360
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a55370 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a55370

// @f4 0x142a55380
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a55390 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a01354;
extern float DAT_145a01358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a01354 = fBS2HkScaleSC_f;
	DAT_145a01358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a55390

// @f4 0x142a553b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a553c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a01344;
extern float DAT_145a01348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a01344 = fHk2BSScaleSC;
	DAT_145a01348 = fHk2BSScaleSC;
}
}   // namespace f4m_142a553c0

// @f4 0x142bb7b00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb7b10 {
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
}   // namespace f4m_142bb7b10
