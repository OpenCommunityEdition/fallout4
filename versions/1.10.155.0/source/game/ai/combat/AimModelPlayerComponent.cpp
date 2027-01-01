#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/aimmodelplayercomponent.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/camera/tescamera.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);

namespace {

void GetPlayerAimPos(NiPoint3A &arAimPos) {
    NiPointer<NiNode> spcamRoot;
    PlayerCamera::QInstance().GetCameraRoot(spcamRoot);
    NiNode *node = spcamRoot;
    if (node)
        arAimPos = node->GetWorldTransform().m_Translate;
    else
        arAimPos = pPlayer->GetLocationOnReference();
}

}  // namespace

AimModelPlayerComponent::AimModelPlayerComponent(const AimModel &arAimModel) : AimModel::Component(arAimModel) {
    spSnapTarget = 0;
    NiPoint2 kZERO = NiPoint2::ZERO;
    fSnapTimer = 0.0f;
    SnapAimAdjustRad = kZERO;
    bPrevInIronSights = false;
}

int AimModelPlayerComponent::ActorTargetDistComparator(const AimModelPlayerComponent::ActorTarget &arTarget1,
    const AimModelPlayerComponent::ActorTarget &arTarget2) {
    float a = arTarget1.fAimDeviation;
    float b = arTarget2.fAimDeviation;
    int idistComparator = 0;
    if (b > a)
        idistComparator = -1;
    if (a > b)
        idistComparator = 1;
    return idistComparator;
}

void AimModelPlayerComponent::ApplyAimAdjust(NiPoint2 &arRecoilEulerRad) {
    arRecoilEulerRad.x += SnapAimAdjustRad.x;
    arRecoilEulerRad.y = SnapAimAdjustRad.y + arRecoilEulerRad.y;
    SnapAimAdjustRad = NiPoint2::ZERO;
}
