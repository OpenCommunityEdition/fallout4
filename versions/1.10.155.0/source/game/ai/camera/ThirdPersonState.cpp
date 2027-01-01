#include "bscore/bstimer.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/tescamerastate.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &ar3D, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget); }
extern SettingT<INISettingCollection> fMinCurrentZoom_G;
extern SettingT<INIPrefSettingCollection> bInvertYValues_G;
extern SettingT<INISettingCollection> fFreeRotationSpeed_G;
extern SettingT<INISettingCollection> fThumbstickZoomSpeed_G;

SettingT<INISettingCollection> fVanityModeMinDist_G("fVanityModeMinDist:Camera", 0.0f);
SettingT<INISettingCollection> fVanityModeMaxDist_G("fVanityModeMaxDist:Camera", 150.0f);
SettingT<INISettingCollection> fMinCurrentZoom_G("fMinCurrentZoom:Camera", 0.0f);
SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G("fVertibirdVanityModeMinDist:Camera", 975.0f);
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
SettingT<INISettingCollection> fFreeRotationSpeed_G("fFreeRotationSpeed:Camera", 3.0f);
SettingT<INISettingCollection> fFreeRotationDialogueSpeed_G("fFreeRotationDialogueSpeed:Camera", 0.1f);
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
SettingT<INISettingCollection> fMouseWheelZoomIncrement_G("fMouseWheelZoomIncrement:Camera", 0.075f);
SettingT<INISettingCollection> fMouseWheelZoomSpeed_G("fMouseWheelZoomSpeed:Camera", 3.0f);
SettingT<INISettingCollection> fMouseWheelZoomMinDelta_G("fMouseWheelZoomMinDelta:Camera", 0.005f);
SettingT<INISettingCollection> fOverShoulderPosX_G("fOverShoulderPosX:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderPosZ_G("fOverShoulderPosZ:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderCombatPosX_G("fOverShoulderCombatPosX:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderCombatPosZ_G("fOverShoulderCombatPosZ:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderCombatAddY_G("fOverShoulderCombatAddY:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosX_G("fOverShoulderMeleeCombatPosX:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosZ_G("fOverShoulderMeleeCombatPosZ:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderMeleeCombatAddY_G("fOverShoulderMeleeCombatAddY:Camera", 0.0f);
SettingT<INISettingCollection> fShoulderDollySpeed_G("fShoulderDollySpeed:Camera", 3.0f);
SettingT<INISettingCollection> fOverShoulderOffsetCollisionScalar_G("fOverShoulderOffsetCollisionScalar:Camera", 0.3f);
SettingT<INISettingCollection> fCameraRecoveryMult_G("fCameraRecoveryMult:Camera", 0.9f);
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
SettingT<INISettingCollection> f3rdPersonPowerArmorCameraAdjust("f3rdPersonPowerArmorCameraAdjust:Camera", -6.0f);
SettingT<INISettingCollection> fPitchZoomOutMaxDist_G("fPitchZoomOutMaxDist:Camera", 100.0f);
SettingT<INISettingCollection> fCollisionRecoverySpeed_G("fCollisionRecoverySpeed:Camera", 3.0f);
SettingT<INISettingCollection> fChaseCameraSpeed_G("fChaseCameraSpeed:Camera", 10.0f);
SettingT<INISettingCollection> fChaseCameraMaxAngle_G("fChaseCameraMaxAngle:Camera", 30.0f);
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
SettingT<INISettingCollection> f3rdPersonAimFOV("f3rdPersonAimFOV:Camera", 50.0f);
SettingT<INISettingCollection> f3rdPersonAimFOVAnimateSec("f3rdPersonAimFOVAnimateSec:Camera", 0.15f);
SettingT<INISettingCollection> f3rdPersonAimDist("f3rdPersonAimDist:Camera", 30.0f);
SettingT<INISettingCollection> f3rdPersonAimDollySpeed("f3rdPersonAimDollySpeed:Camera", 6.0f);

bool ThirdPersonState::GetFreeRotationMode() const {
    return bAnimatorMode || bFreeRotationEnabled || PlayerControls::QInstance().QTogglePOV();
}

void ThirdPersonState::InitTransition(bool abDolly) {
    CurrentShoulderOffset = TargetShoulderOffset;
    fTargetZoomOffset = fSavedZoomOffset;
    fCurrentZoomOffset = fMinCurrentZoom_G.uValue.f;
    if (!abDolly)
        fTargetZoomOffset = fCurrentZoomOffset;
}

void ThirdPersonState::UpdateTranslation() {
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 rotMatrix;
    rotation.ToRotation(rotMatrix);
    Translation = NiPoint3::ZERO;
    UpdateTranslation(rotMatrix, 0);
}

void ThirdPersonState::GetRootOffset(NiPoint3 &arOffset) {
    arOffset = RootOffset;
}

void ThirdPersonState::GetRotation(NiQuaternion &arRotation) const {
    arRotation = Rotation;
}

void ThirdPersonState::GetTranslation(NiPoint3 &arTranslation) const {
    arTranslation = Translation;
}

void ThirdPersonState::Init3D(NiAVObject &ar3DRoot) {
    BGSBodyPartDefs::LIMB_ENUM local = BGSBodyPartDefs::LIMB_CAMERA;
    NiAVObject *pcameraControlObj = ActorUtils::GetBodyPart3D(*pPlayer, ar3DRoot, local, false);
    p3rdPersonCameraObj = pcameraControlObj;
    NiAVObject *found = BSUtilities::GetObjectByName(&ar3DRoot, FixedStrings::strCameraControlNode);
    if (found)
        p3rdPersonFOVControl = found->IsNode();
    else
        p3rdPersonFOVControl = 0;
}

void ThirdPersonState::HandleFreeRotationInput(const NiPoint2 &arInput) {
    if (PlayerControls::QInstance().QTogglePOV()) {
        float zoomdelta = fThumbstickZoomSpeed_G.uValue.f * arInput.y;
        if (bInvertYValues_G.uValue.b)
            zoomdelta *= -1.0f;
        fTargetZoomOffset -= zoomdelta;
        if (fTargetZoomOffset > 1.0f) {
            fTargetZoomOffset = 1.0f;
        } else if (fTargetZoomOffset < fMinCurrentZoom_G.uValue.f)
            fTargetZoomOffset = fMinCurrentZoom_G.uValue.f;
        float change = fTargetZoomOffset - fCurrentZoomOffset;
        fZoomChange += change < 0.0f ? -change : change;
        fCurrentZoomOffset = fTargetZoomOffset;
    }
    FreeRotation.x += fFreeRotationSpeed_G.uValue.f * arInput.x * appTimer.QRealTimeDeltaSeconds();
}

void ThirdPersonState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&TargetShoulderOffset, 12);
    CurrentShoulderOffset = TargetShoulderOffset;
    apLoadGameBuffer->LoadData(&fTargetZoomOffset, 4);
    fCurrentZoomOffset = fTargetZoomOffset;
    apLoadGameBuffer->LoadData(&FreeRotation, 8);
    apLoadGameBuffer->LoadData(&bFreeRotationEnabled, 1);
    apLoadGameBuffer->LoadData(&fSavedZoomOffset, 4);
    apLoadGameBuffer->LoadStringA(AnimatedBoneName);
    apLoadGameBuffer->LoadData(&bWasUsingScreenSpaceLastFrame, 1);
}

float ThirdPersonState::GetTargetYawHelper(NiPointer<Actor> &arspTarget) {
    Actor *obj = arspTarget;
    if (obj->ShouldPivotToFaceCamera())
        return fCurrentYaw;
    if (arspTarget->UseScreenSpaceMovement() && uiID != 5)
        return 0.0f;
    Actor *pActor = arspTarget;
    return pActor->GetHeading();
}
