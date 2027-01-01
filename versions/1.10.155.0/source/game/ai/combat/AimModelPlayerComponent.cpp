#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/aimmodelplayercomponent.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);

AimModelPlayerComponent::AimModelPlayerComponent(const AimModel &arAimModel) : AimModel::Component(arAimModel) {
    spSnapTarget = 0;
    NiPoint2 kZERO = NiPoint2::ZERO;
    fSnapTimer = 0.0f;
    SnapAimAdjustRad = kZERO;
    bPrevInIronSights = false;
}

void AimModelPlayerComponent::ApplyAimAdjust(NiPoint2 &arRecoilEulerRad) {
    arRecoilEulerRad.x += SnapAimAdjustRad.x;
    arRecoilEulerRad.y = SnapAimAdjustRad.y + arRecoilEulerRad.y;
    SnapAimAdjustRad = NiPoint2::ZERO;
}
