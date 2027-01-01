#include "game/ai/combat/aimmodel.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fAimModelRecoilRunawayExp("fAimModelRecoilRunawayExp", 3.0f);
SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs("uAimModelRecoilDecreaseDelayMs", 200u);
SettingT<GameSettingCollection> fAimModelRecoilMaxYawDeg("fAimModelRecoilMaxYawDeg", 5.0f);
SettingT<GameSettingCollection> fAimModelRecoilSpringForce("fAimModelRecoilSpringForce", 3000.0f);
SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs("uAimModelContinuousShotBreakMs", 200u);
SettingT<GameSettingCollection> bAimModelCrippledLimbsAffectPlayer("bAimModelCrippledLimbsAffectPlayer", true);
SettingT<GameSettingCollection> fAimModelAIIronSightsConeMult("fAimModelAIIronSightsConeMult", 0.3f);
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMin("fAimModelAIAccuracyConeMinExtentOffsetMin", 5.0f);
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMax("fAimModelAIAccuracyConeMinExtentOffsetMax", 0.0f);
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMin("fAimModelAIAccuracyConeMaxExtentOffsetMin", 10.0f);
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMax("fAimModelAIAccuracyConeMaxExtentOffsetMax", 0.0f);
SettingT<GameSettingCollection> fAimModelPlayer3rdSightsConeMultMin("fAimModelPlayer3rdSightsConeMultMin", 0.2f);
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMin("fAimModelFireConeAngleLimitMin", 20.0f);
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMax("fAimModelFireConeAngleLimitMax", 30.0f);

AimModel::Component::~Component() {}

void AimModel::Component::Update(float afValue) {}

void AimModel::Component::ApplyAimAdjust(NiPoint2 &arPoint2) {}

AimModel::~AimModel() {}

float AimModel::GetFireConeRadius() const {
    float fValue = 0.0f;
    float fValue2 = 0.0f;
    GetFireConeRadiusExtents(fValue, fValue2);
    return (fValue - fValue2) * fFireConeSize + fValue2;
}
