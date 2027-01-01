#include <float.h>
#include <math.h>
#include <string.h>
#include "bscore/bscoremath.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actorstate.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G;
extern SettingT<INISettingCollection> fFirstPersonSittingAngleLimit_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G;
extern SettingT<INISettingCollection> f1stPitchOffsetTarget_G;
namespace MovementUtils { float QuadraticSmoothing(float afCurrentValue, float afCurrentSpeed, float afTargetValue, float afTargetSpeed, float afTimeDelta, float afAcceleration, float afMaxSpeed, float afValueThreshold, float afSpeedThreshold); }
extern SettingT<INISettingCollection> f1stPitchOffsetMouseFollowSpeed;
extern SettingT<INISettingCollection> f1stPitchOffsetMouseMaxLag;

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

void FirstPersonState::Begin() {
    PlayerCamera::QInstance().RestoreCollidedActorFade();
    pPlayer->Show1stPerson(true);
    bCameraPitchOverride = false;
    memcpy(&LastPosition, &pPlayer->GetLocationOnReference(), 12);
    LastFrameSpringVelocity = NiPoint3::ZERO;
    DampeningWeight = 1.0f;
}

void FirstPersonState::End() {
    reinterpret_cast<PlayerCamera *>(&rCamera)->SetFOVAdjust(0.0f, 0.0f);
}

void FirstPersonState::CalculatePitchOffsetMult(float afTarget) {
    float fframeDelta = appTimer.QDeltaSeconds();
    float ftargetThresh = VATS::QInstance().GetPlayerUpdateMult();
    float fspeedThresh = ftargetThresh * fframeDelta;
    if (fspeedThresh < 1.1920929e-07f)
        return;
    float fmaxSpeed = fCurrPitchOffsetMult;
    float faccel = (fmaxSpeed - fPrevPitchOffsetMult) / fspeedThresh;
    fPrevPitchOffsetMult = fmaxSpeed;
    float acceleration;
    float maxSpeed;
    if (afTarget == 1.0f) {
        acceleration = f1stPitchOffsetMultOffAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOffMaxSpeed_G.uValue.f;
    } else {
        acceleration = f1stPitchOffsetMultOnAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOnMaxSpeed_G.uValue.f;
    }
    fCurrPitchOffsetMult = MovementUtils::QuadraticSmoothing(fmaxSpeed, faccel, afTarget, 0.0f, fspeedThresh, acceleration, maxSpeed,
        afTarget * 0.01f, maxSpeed * 0.01f);
    float minimum = f1stPitchOffsetTarget_G.uValue.f * 0.99f;
    if (fCurrPitchOffsetMult > 1.01f) {
        fCurrPitchOffsetMult = 1.01f;
    } else if (fCurrPitchOffsetMult < minimum)
        fCurrPitchOffsetMult = minimum;
}

void FirstPersonState::GetRotation(NiQuaternion &arRotation) const {
    if (p1stPersonCameraObj) {
        float froll = 0.0f;
        float fheading = 0.0f;
        float fpitch = 0.0f;
        p1stPersonCameraObj->GetWorldRotate().ToEulerAnglesZXY(fpitch, froll, fheading);
        fpitch += fSittingRotation;
        froll += fSittingPitch;
        NiMatrix3 tempRotMat;
        tempRotMat.FromEulerAnglesZXY(fpitch, froll, fheading);
        arRotation.FromRotation(tempRotMat);
    } else {
        arRotation = NiQuaternion::IDENTITY;
    }
}

void FirstPersonState::CalculatePitchOffsetChaseValue() {
    if (fCurrentPitchOffset != fTargetPitchOffset) {
        if (!BSInputDeviceManager::QInstance().QUsingGamepad()) {
            float fdelta = appTimer.QRealTimeDeltaSeconds() * f1stPitchOffsetMouseFollowSpeed.uValue.f;
            if (fabsf(fdelta) > fabsf(fTargetPitchOffset - fCurrentPitchOffset)) {
                fCurrentPitchOffset = fTargetPitchOffset;
            } else if (fTargetPitchOffset < fCurrentPitchOffset)
                fCurrentPitchOffset -= fdelta;
            else
                fCurrentPitchOffset += fdelta;
            float lag = f1stPitchOffsetMouseMaxLag.uValue.f;
            if (fCurrentPitchOffset - fTargetPitchOffset > lag) {
                fCurrentPitchOffset = fTargetPitchOffset + lag;
            } else if (fTargetPitchOffset - fCurrentPitchOffset > lag)
                fCurrentPitchOffset = fTargetPitchOffset - lag;
        } else {
            fCurrentPitchOffset = fTargetPitchOffset;
        }
    }
}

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

void FirstPersonState::UpdateSittingRotation() {
    if (!bCameraOverride && (pPlayer->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pPlayer->GetUnderAIControl())) {
        if (!BSInputEnableManager::QInstance().UserEventEnabled(2)) {
            float flimit = fSittingRotation;
            if (flimit != 0.0f) {
                if (flimit > 0.0f) {
                    fSittingRotation = flimit - fFirstPersonDisablePOVLerpDPS_G.uValue.f * appTimer.QDeltaSeconds();
                    if (fSittingRotation <= 0.0f)
                        fSittingRotation = 0.0f;
                } else {
                    fSittingRotation = flimit + fFirstPersonDisablePOVLerpDPS_G.uValue.f * appTimer.QDeltaSeconds();
                    if (fSittingRotation >= 0.0f)
                        fSittingRotation = 0.0f;
                }
            }
        } else {
            fSittingRotation += fFirstPersonSittingRotationSpeedX_G.uValue.f * PlayerControls::QInstance().QLookInputVec().x;
            fSittingPitch -= fFirstPersonSittingRotationSpeedY_G.uValue.f * PlayerControls::QInstance().QLookInputVec().y;
        }
        float maxYaw = fFirstPersonSittingAngleLimit_G.uValue.f;
        TESGlobal *pdoLimit = static_cast<TESGlobal *>(BGSDefaultObjectManager::GetDefaultObject(DO_SITTING_ANGLE_LIMIT));
        if (pdoLimit && pdoLimit->GetValue() > 0.0f)
            maxYaw = pdoLimit->GetValue();
        float minYaw = -maxYaw;
        if (fSittingRotation > maxYaw) {
            fSittingRotation = maxYaw;
        } else if (fSittingRotation < minYaw)
            fSittingRotation = minYaw;
        float maxDown = fSittingMaxLookingDown.uValue.f * DEG_TO_RAD;
        float maxUp = -(fPlayerMaxLookUp.uValue.f * DEG_TO_RAD);
        if (fSittingPitch > maxDown) {
            fSittingPitch = maxDown;
        } else if (fSittingPitch < maxUp)
            fSittingPitch = maxUp;
    } else {
        fSittingRotation = 0.0f;
        fSittingPitch = 0.0f;
    }
}

void FirstPersonState::Clear3D() {
    p1stPersonCameraObj = 0;
    p1stPersonFOVControl = 0;
}

void FirstPersonState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fSittingRotation, sizeof(fSittingRotation), 0);
    apSaveGameBuffer->SaveData(&fSittingPitch, sizeof(fSittingPitch), 0);
    apSaveGameBuffer->SaveData(&fCurrPitchOffsetMult, sizeof(fCurrPitchOffsetMult), 0);
    apSaveGameBuffer->SaveData(&fPrevPitchOffsetMult, sizeof(fPrevPitchOffsetMult), 0);
    apSaveGameBuffer->SaveData(&bCameraOverride, sizeof(bCameraOverride), 0);
    apSaveGameBuffer->SaveData(&bCameraPitchOverride, sizeof(bCameraPitchOverride), 0);
    apSaveGameBuffer->SaveData(&bIsOffsettingPitch, sizeof(bIsOffsettingPitch), 0);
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
