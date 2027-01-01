#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1410599d0
// CombatMagicCasterScript::GetCategory   combatmagiccaster.cpp:159
namespace f4m_1410599e0 {
extern float DAT_143721d58; // the threshold

struct FUN_1410599e0_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 0 when the data's value (0x10) is below the threshold, else 4.
struct FUN_1410599e0_Owner
{
    int32_t CombatMagicCasterScript_GetCategory() const;

    uint8_t             unk00[0x10];
    FUN_1410599e0_Data* data; // 0x10
};

int32_t FUN_1410599e0_Owner::CombatMagicCasterScript_GetCategory() const
{
    int32_t result = 0;
    if (DAT_143721d58 <= data->value)
        result = 4;
    return result;
}
}   // namespace f4m_1410599e0
