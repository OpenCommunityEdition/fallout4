#include <float.h>
#include "bsmain/xinisetting.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G("fFirstPersonDisablePOVLerpDPS:Camera", 2.0f);
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G("fFirstPersonSittingRotationSpeedX:Camera", 0.1f);
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G("fFirstPersonSittingRotationSpeedY:Camera", 0.05f);
SettingT<INISettingCollection> fFirstPersonSittingAngleLimit_G("fFirstPersonSittingAngleLimit:Camera", 0.0f);
SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G("f1stVertDampeningSpringConstant:Camera", 0.001f);
SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G("f1stVertDampeningVelocityDampening:Camera", 0.6f);
SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G("f1stHorzDampeningSpringConstant:Camera", 0.0001f);
SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G("f1stHorzDampeningVelocityDampening:Camera", 0.4f);
SettingT<INISettingCollection> f1st3rdSwitchDelay_G("f1st3rdSwitchDelay:Camera", 0.25f);
SettingT<INISettingCollection> f1stPitchOffsetTarget_G("f1stPitchOffsetTarget:Camera", 0.75f);
SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G("f1stPitchOffsetMultOnAccel:Camera", 0.5f);
SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G("f1stPitchOffsetMultOnMaxSpeed:Camera", 0.6f);
SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G("f1stPitchOffsetMultOffAccel:Camera", 1.0f);
SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G("f1stPitchOffsetMultOffMaxSpeed:Camera", 1.0f);
SettingT<INISettingCollection> f1stPitchOffsetMouseFollowSpeed("f1stPitchOffsetMouseFollowSpeed:Camera", 15.0f);
SettingT<INISettingCollection> f1stPitchOffsetMouseMaxLag("f1stPitchOffsetMouseMaxLag:Camera", 4.0f);
SettingT<GameSettingCollection> fIronSightsAnimSec("fIronSightsAnimSec", 0.25f);
SettingT<GameSettingCollection> fVATS1stPersonOffset("fVATS1stPersonOffset", -2.0f);

namespace {

const BSFixedString strPitchOffset("PitchOffset");

}  // namespace

FirstPersonState::~FirstPersonState() {}

void FirstPersonState::GetTranslation(NiPoint3 &arTranslation) const {
    NiAVObject *pP1stPersonCameraObj = p1stPersonCameraObj;
    if (pP1stPersonCameraObj) {
        arTranslation = pP1stPersonCameraObj->GetWorldTransform().m_Translate;
        NiPoint3 kPoint3;
        GetGeometryOffset(kPoint3);
        arTranslation.x -= kPoint3.x;
        arTranslation.y -= kPoint3.y;
        arTranslation.z -= kPoint3.z;
    } else {
        arTranslation = NiPoint3::ZERO;
    }
}

void FirstPersonState::Clear3D() {
    p1stPersonCameraObj = 0;
    p1stPersonFOVControl = 0;
}

void FirstPersonState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&fSittingRotation, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fSittingPitch, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fCurrPitchOffsetMult, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fPrevPitchOffsetMult, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bCameraOverride, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bCameraPitchOverride, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bIsOffsettingPitch, 1, 1);
}

void FirstPersonState::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    fCurrPitchOffsetMult = 1.0f;
    fPrevPitchOffsetMult = 1.0f;
    fCurrentPitchOffset = 0.0f;
    fSittingRotation = 0.0f;
    fSittingPitch = 0.0f;
    fTargetPitchOffset = 0.0f;
    LastFrameSpringVelocity = NiPoint3::ZERO;
    DampeningWeight = 1.0f;
    LastPosition.x = FLT_MAX;
    LastPosition.y = FLT_MAX;
    LastPosition.z = FLT_MAX;
    bCameraOverride = false;
    bCameraPitchOverride = false;
    bIsOffsettingPitch = true;
}
