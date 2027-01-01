#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include "BSSpinLock.h"
#include <cstring>
#include <atomic>
#include "MemoryManager.h"
#include <new>

// @f4 0x141055450
// CombatMagicCasterWard::GetCategory   combatmagiccaster.cpp:130
namespace f4m_141055460 {
extern float DAT_143721d70; // the threshold

struct FUN_141055460_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 3 when the data's value (0x10) is below the threshold, else 2.
struct FUN_141055460_Owner
{
    int32_t CombatMagicCasterWard_GetCategory() const;

    uint8_t             unk00[0x10];
    FUN_141055460_Data* data; // 0x10
};

int32_t FUN_141055460_Owner::CombatMagicCasterWard_GetCategory() const
{
    return (DAT_143721d70 > data->value) + 2;
}
}   // namespace f4m_141055460

// @f4 0x141056930
// CombatMagicCasterSummon::GetCategory   combatmagiccaster.cpp:134
namespace f4m_141056940 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterSummon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056940

// @f4 0x141056ca0
// CombatMagicCasterStagger::GetCategory   combatmagiccaster.cpp:136
namespace f4m_141056cb0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterStagger_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056cb0

// @f4 0x141057460
// CombatMagicCasterCloak::GetCategory   combatmagiccaster.cpp:140
namespace f4m_141057470 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterCloak_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057470

// @f4 0x141057bd0
// CombatMagicCasterInvisibility::GetCategory   combatmagiccaster.cpp:144
namespace f4m_141057be0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterInvisibility_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057be0

// @f4 0x141057df0
// CombatMagicCasterChameleon::GetCategory   combatmagiccaster.cpp:146
namespace f4m_141057e00 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterChameleon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057e00

// @f4 0x141057fd0
// CombatMagicCasterBoundItem::GetCategory   combatmagiccaster.cpp:148
namespace f4m_141057fe0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterBoundItem_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057fe0

// @f4 0x141058390
// CombatMagicCasterArmor::GetCategory   combatmagiccaster.cpp:150
namespace f4m_1410583a0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterArmor_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_1410583a0

// @f4 0x141059620
// CombatMagicCasterParalyze::GetCategory   combatmagiccaster.cpp:157
namespace f4m_141059630 {
extern float DAT_143722298;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterParalyze_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143722298 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141059630
