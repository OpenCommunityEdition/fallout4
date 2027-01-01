#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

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
