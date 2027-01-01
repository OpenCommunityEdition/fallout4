#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/movement/playercontrols.local.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

namespace PlayerControlsUtils { void ProcessLookControls(PlayerControlsData &); }

SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
SettingT<INIPrefSettingCollection> bAlwaysRunByDefault_G("bAlwaysRunByDefault:Controls", true);
SettingT<INISettingCollection> fGamepadHeadingSensitivityDefault("fGamepadHeadingSensitivityDefault:Controls", 0.66672f);
SettingT<INIPrefSettingCollection> fGamepadHeadingSensitivity_G("fGamepadHeadingSensitivity:Controls", 0.0f);
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);
SettingT<INIPrefSettingCollection> fMouseHeadingSensitivity_G("fMouseHeadingSensitivity:Controls", 0.03f);
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);

void PlayerControls::HandleLookingInput() {
    PlayerControlsUtils::ProcessLookControls(Data);
}

void AttackBlockHandler::ResetRightAttackHeldSeconds() {
    fRightAttackHeldSeconds = -1.0f;
}

float AttackBlockHandler::QRightAttackHeldSeconds() const {
    return fRightAttackHeldSeconds;
}

float AttackBlockHandler::QRightAttackLastHeldSeconds() const {
    return fRightAttackLastHeldSeconds;
}

bool AttackBlockHandler::QRightAttackHeld() const {
    return bRightAttackButtonHeld;
}

bool AttackBlockHandler::QLeftAttackHeld() const {
    return bLeftAttackButtonHeld;
}

void TogglePOVHandler::DebounceTogglePOV() {
    bPressRegistered = false;
    NearbyWorkshop = false;
}

void PlayerControls::PerFrameReset() {
    Data.MoveInputVec = NiPoint2::ZERO;
    Data.LookInputVec = NiPoint2::ZERO;
    if (pActivateHandler)
        pActivateHandler->ReenableInput();
}
