#include "bsdevices/xprefsettings.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "game/ai/playercharacter.local.h"
#include "game/interface/menus/favoritesmenu.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"

namespace PerkUtilities { extern NiPointer<QueuedFile> spGrenadeTrajectoryPreload; }
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount;
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness;

SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
SettingT<INISettingCollection> iActorsDismemberedPerFrame("iActorsDismemberedPerFrame:GamePlay", 2);
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit("fPlayerHealthSaveOnPauseLimit:GamePlay", 0.25f);
SettingT<INISettingCollection> fPlayerDisableSprintingLoadingCellDistance("fPlayerDisableSprintingLoadingCellDistance:GamePlay", 4096.0f);
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);

namespace {

SettingT<INISettingCollection> fPlayerThirdAccelerationDampenTimeS("fPlayerThirdAccelerationDampenTime:Controls", 0.25f);
SettingT<INISettingCollection> fPlayerThirdDecelerationDampenTimeS("fPlayerThirdDecelerationDampenTime:Controls", 0.05f);

SettingT<INISettingCollection> fPlayerThirdPowerArmorAccelerationDampenTimeS("fPlayerThirdPowerArmorAccelerationDampenTime:Controls",
    0.35f);

SettingT<INISettingCollection> fPlayerThirdPowerArmorDecelerationDampenTimeS("fPlayerThirdPowerArmorDecelerationDampenTime:Controls", 0.1f);
SettingT<INISettingCollection> fPlayerFirstAccelerationDampenTimeS("fPlayerFirstAccelerationDampenTime:Controls", 0.25f);
SettingT<INISettingCollection> fPlayerFirstDecelerationDampenTimeS("fPlayerFirstDecelerationDampenTime:Controls", 0.05f);

SettingT<INISettingCollection> fPlayerFirstPowerArmorAccelerationDampenTimeS("fPlayerFirstPowerArmorAccelerationDampenTime:Controls",
    0.35f);

SettingT<INISettingCollection> fPlayerFirstPowerArmorDecelerationDampenTimeS("fPlayerFirstPowerArmorDecelerationDampenTime:Controls", 0.1f);
SettingT<INISettingCollection> bPlayDialogueRotationsS("bPlayDialogueRotations:Dialogue", true);
SettingT<INISettingCollection> fMaxDistanceToPathToFurnitureS("fMaxDistanceToPathToFurniture:Pathing", 500.0f);

}  // namespace

SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);
SettingT<INISettingCollection> bDialogueCameraDrawDebug("bDialogueCameraDrawDebug:Interface", false);
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);

namespace {

SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset("fFirstPersonLookAtVertOffset", 0.0f);

ResetJigglerWSModifiersFunctor::ResetJigglerWSModifiersFunctor() {}

SetIsFirstPersonActiveVarFunctor::SetIsFirstPersonActiveVarFunctor(bool abActive) : bFirstPersonActive(abActive) {}

}  // namespace

CheckGetMatchesPCLevelVisitor::CheckGetMatchesPCLevelVisitor() {}

Show1stPersonMagicCasterVisitor::Show1stPersonMagicCasterVisitor(bool abFirstPerson) : bFirstPerson(abFirstPerson) {}

namespace {

SettingT<INISettingCollection> bPlayerGrabThrowEnable("bPlayerGrabThrowEnable:Gameplay", true);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseBase("fPlayerGrabThrowImpulseBase:Gameplay", 250.0f);
SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult("fPlayerGrabThrowStrengthMult:Gameplay", 500.0f);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseMax("fPlayerGrabThrowImpulseMax:Gameplay", 1000.0f);

CombatingAGuardFunctor::CombatingAGuardFunctor() : bCombatingAGuard(false) {}

}  // namespace

SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);

namespace {

SettingT<INISettingCollection> bLowHealthIModEnabled("bLowHealthIModEnabled:Display", true);
SettingT<INISettingCollection> fLowHealthIModInterval("fLowHealthIModInterval:Display", 2.0f);
SettingT<INISettingCollection> fLowHealthIModStrengthMin("fLowHealthIModStrengthMin:Display", 0.8f);
SettingT<INISettingCollection> fLowHealthIModStrengthMax("fLowHealthIModStrengthMax:Display", 1.5f);

}  // namespace

AdjustFirstPersonLightMagicCasterVisitor::AdjustFirstPersonLightMagicCasterVisitor(const NiPoint3 &arAdjustPos) : AdjustPos(arAdjustPos) {}

FindReplacementSlotFunctor::FindReplacementSlotFunctor() : uiReplacementIndex(0xFFFFFFFF), fMaxAge(-1.0f) {}

SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
SettingT<INISettingCollection> fMaxCommandTravelShiftMult("fMaxCommandTravelShiftMult:Pathing", 1.5f);
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);

StatInventoryVisitor::StatInventoryVisitor() {}

SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);

namespace PerkUtilities {

bool CheckComponentRadarObject(const TESBoundObject &arObject) {
    return FavoritesManager::QInstance().DoesItemProvideComponentForFavoritedItem(&arObject);
}

void EnableObjectHighlighting(bool abEnable) {
    if (abEnable) {
        ImageSpaceEffectVatsTarget::fBurstAmount = fPerkComponentRadarVATSBurstAmount.Float();
        ImageSpaceEffectVatsTarget::fBrightness = fPerkComponentRadarVATSBrightness.Float();
        VatsEffectControl::Enable(false, true);
    } else {
        ImageSpaceEffectVatsTarget::fBurstAmount = 0.0f;
        ImageSpaceEffectVatsTarget::fBrightness = 1.0f;
        VatsEffectControl::Disable(true);
    }
}

void ClearGrenadeTrajectoryPreload() {
    spGrenadeTrajectoryPreload = 0;
}

}  // namespace PerkUtilities
