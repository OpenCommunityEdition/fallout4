#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x1409cbf60
// PowerArmor::HandleActionPointsModified   powerarmor.cpp:1705
namespace f4m_1409cbf70 {
extern void* TESObjectREFR_pPlayerRefr;   // the object this applies to
extern float DAT_14372c5e8;   // the push scale

void PowerArmor_DrainPlayerBattery(float push);  // applies the push

// src: reasoned name. For that object only: when moving forward and the change is negative, applies a push against it.
void PowerArmor_HandleActionPointsModified(void* object, float forward, float change)
{
    if (object == TESObjectREFR_pPlayerRefr && forward > 0.0f && change < 0.0f) {
        PowerArmor_DrainPlayerBattery(-(DAT_14372c5e8 * change));
    }
}
}   // namespace f4m_1409cbf70

// @f4 0x1409d0690
// `anonymous namespace'::CalculateLimbArmorDamage   powerarmor.cpp:216
namespace f4m_1409d06a0 {
// addr: 0x1409d06a0

class ActorValueInfo_1409d06a0;

class ActorValueOwner_1409d06a0 {
public:
    virtual ~ActorValueOwner_1409d06a0();
    virtual float GetActorValue(const ActorValueInfo_1409d06a0& arInfo) const;
};

class ActorValue_1409d06a0 {
public:
    char pad000[0xa8];
    ActorValueInfo_1409d06a0* pDamageResistance;  // +0xa8
};

class Actor_1409d06a0 {
public:
    char pad000[0x58];
    ActorValueOwner_1409d06a0 kValueOwner;  // +0x58
};

class HitData_1409d06a0 {
public:
    char pad000[0x94];
    float fTotalDamage;  // +0x94
};

class TESObjectARMO_1409d06a0;
class ArmorInstanceData_1409d06a0;

extern ActorValue_1409d06a0& BSTSingletonImplicit_QInstance();
extern float GetArmorDamageResistance(const HitData_1409d06a0& arHitData, TESObjectARMO_1409d06a0& arArmorObj,
                           const ArmorInstanceData_1409d06a0& arArmorInstance);

extern SettingT<GameSettingCollection> DAT_143758948;
extern SettingT<GameSettingCollection> DAT_143758960;
extern SettingT<GameSettingCollection> DAT_143758978;
extern SettingT<GameSettingCollection> DAT_143758990;
extern SettingT<GameSettingCollection> DAT_1437589a8;
extern SettingT<GameSettingCollection> DAT_1437589c0;
extern SettingT<GameSettingCollection> DAT_1437589d8;

// src: public symbol name, PC_PDB_2019 0x1409d06a0
// CalculateLimbArmorDamage(arHitActor, arHitData, arArmorObj, arArmorInstance)
float CalculateLimbArmorDamage_f(Actor_1409d06a0& arHitActor, const HitData_1409d06a0& arHitData,
                    TESObjectARMO_1409d06a0& arArmorObj, const ArmorInstanceData_1409d06a0& arArmorInstance) {
    float fArmorResist = GetArmorDamageResistance(arHitData, arArmorObj, arArmorInstance);
    ActorValueInfo_1409d06a0* pValueInfo = BSTSingletonImplicit_QInstance().pDamageResistance;
    float fResist = arHitActor.kValueOwner.GetActorValue(*pValueInfo) + fArmorResist;

    float fDamage = arHitData.fTotalDamage;
    float fDenom = DAT_143758978.uValue.f * fResist + DAT_143758990.uValue.f;
    if (fDenom == 0.0f)
        fDenom = 1.0f;
    float fReduction =
        1.0f - powf((DAT_143758948.uValue.f * fDamage + DAT_143758960.uValue.f) / fDenom, DAT_1437589a8.uValue.f);
    if (fResist != 0.0f) {
        if (fReduction > DAT_1437589d8.uValue.f)
            fReduction = DAT_1437589d8.uValue.f;
        else if (fReduction < DAT_1437589c0.uValue.f)
            fReduction = DAT_1437589c0.uValue.f;
        return (1.0f - fReduction) * arHitData.fTotalDamage;
    }
    return arHitData.fTotalDamage;
}
}   // namespace f4m_1409d06a0
