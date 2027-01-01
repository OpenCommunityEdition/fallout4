#include "f4_common.h"
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140d6a5a0
// GetDesiredDegradeLevel   texturemanager.cpp:402
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140d6a5b0 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct PlayerCharacter_140d6a5b0
{
    uint8_t pad00[0xe00];
    uint8_t flags; // 0xe00
};

struct PlayerSmartPtr_140d6a5b0
{
    PlayerCharacter_140d6a5b0* pPlayer;

    PlayerCharacter_140d6a5b0* operator->() const
    {
        return pPlayer;
    }

    operator bool() const
    {
        return pPlayer != 0;
    }
};

extern PlayerSmartPtr_140d6a5b0 pPlayer_f;
extern NiPoint3 TextureUpdateStage_WorldCenter;
extern float DAT_145ac65a8[2]; // fLevelDistancesDegrade

// src: PC_PDB_2019 0x140d6a5b0
unsigned int GetDesiredDegradeLevel(const NiPoint3& arLocation, float afAdditionalRadius)
{
    unsigned int uiLevel = 0;
    if (pPlayer_f && (pPlayer_f->flags & 0x10) != 0)
        return uiLevel + 2;

    float fDistance = (arLocation - TextureUpdateStage_WorldCenter).Length() - afAdditionalRadius;

    const float* pfThreshold = DAT_145ac65a8;
    do
    {
        if (!(fDistance > *pfThreshold))
            break;
        ++uiLevel;
        pfThreshold = pPlayer_f ? pfThreshold + 1 : pfThreshold + 1; // Q14:
    } while (uiLevel < 2);
    return uiLevel;
}
}   // namespace f4m_140d6a5b0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
