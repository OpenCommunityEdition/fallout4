#include "bscore/bstevent.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playercharacter.local.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/favoritesmenu.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagedefs.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"

namespace PerkUtilities { extern NiPointer<QueuedFile> spGrenadeTrajectoryPreload; }
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount;
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness;
namespace InterfaceStrings { const BSFixedString &QVATSMenu(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InterfaceStrings { const BSFixedString &QCookingMenu(); }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
namespace Workshop { bool QEnabled(); }
namespace CriticalHitEvent { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace BobbleheadCollected { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace Bounty { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ChestLooted { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace CorpseEaten { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace CustomMarkerUpdate { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace DaysJailed { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace FatmanDeaths { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace FinePaid { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace FusionCoreConsumed { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace FusionCoreEjected { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace HolotapeStateChanged { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace InvestmentMade { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ItemCrafted { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ItemPickpocketed { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ItemSteal { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace JailEscape { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace Jailing { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace JunkItemFound { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LevelIncrease { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocationMarkerArrayUpdate { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace MineDisarmed { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace MysteriousStrangerVisits { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace PlayerAddicted { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace PlayerDifficultySettingChanged { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace PlayerInDialogueChanged { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace PlayerLifeStateChanged { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace PoisonedWeapon { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace RelationshipChange { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace RicochetHit { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace SandmanKill { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace SpeechChallengeSucceeded { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace TerminalHacked { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace WeaponAttack { namespace { BSTEventSource<Event> &QEventSource(); } }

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

namespace CriticalHitEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace CriticalHitEvent

namespace {

SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset("fFirstPersonLookAtVertOffset", 0.0f);

}  // namespace

namespace BobbleheadCollected {

void NotifyOfBobbleheadCollected() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BobbleheadCollected

namespace Bounty {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Bounty

namespace ChestLooted {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ChestLooted

namespace CorpseEaten {

void NotifyOfCorpseEaten() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace CorpseEaten

namespace CustomMarkerUpdate {

void NotifyOfCustomMarkerUpdate() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace CustomMarkerUpdate

namespace DaysJailed {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DaysJailed

namespace FatmanDeaths {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FatmanDeaths

namespace FinePaid {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FinePaid

namespace FusionCoreConsumed {

void NotifyOfFusionCoreConsumed() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FusionCoreConsumed

namespace FusionCoreEjected {

void NotifyOfFusionCoreEjected() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FusionCoreEjected

namespace HolotapeStateChanged {

void NotifyOfHolotapeStateChanged() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace HolotapeStateChanged

namespace InvestmentMade {

void NotifyOfInvestmentMade() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace InvestmentMade

namespace ItemCrafted {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemCrafted

namespace ItemPickpocketed {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemPickpocketed

namespace ItemSteal {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemSteal

namespace JailEscape {

void NotifyOfJailEscape() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace JailEscape

namespace Jailing {

void NotifyOfJailing() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Jailing

namespace JunkItemFound {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace JunkItemFound

namespace LevelIncrease {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LevelIncrease

namespace LocationMarkerArrayUpdate {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LocationMarkerArrayUpdate

namespace MineDisarmed {

void NotifyOfMineDisarmed() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace MineDisarmed

namespace MysteriousStrangerVisits {

void NotifyOfMysteriousStrangerVisits() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace MysteriousStrangerVisits

namespace PlayerAddicted {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerAddicted

namespace PlayerDifficultySettingChanged {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerDifficultySettingChanged

namespace PlayerInDialogueChanged {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerInDialogueChanged

namespace PlayerLifeStateChanged {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerLifeStateChanged

namespace PoisonedWeapon {

void NotifyOfPoisonedWeapon() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PoisonedWeapon

namespace RelationshipChange {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace RelationshipChange

namespace RicochetHit {

void NotifyOfRicochetHit() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace RicochetHit

namespace SandmanKill {

void NotifyOfSandmanKill() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace SandmanKill

namespace SpeechChallengeSucceeded {

void NotifyOfSpeechChallengeSucceeded() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace SpeechChallengeSucceeded

namespace TerminalHacked {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace TerminalHacked

namespace WeaponAttack {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

}  // namespace WeaponAttack

namespace {

ResetJigglerWSModifiersFunctor::ResetJigglerWSModifiersFunctor() {}

SetIsFirstPersonActiveVarFunctor::SetIsFirstPersonActiveVarFunctor(bool abActive) : bFirstPersonActive(abActive) {}

}  // namespace

CheckGetMatchesPCLevelVisitor::CheckGetMatchesPCLevelVisitor() {}

Show1stPersonMagicCasterVisitor::Show1stPersonMagicCasterVisitor(bool abFirstPerson) : bFirstPerson(abFirstPerson) {}

bool PlayerCharacter::IsAlarmForPlayerCharacter() const {
    return ProcessLists::QInstance().IsActorTargetingREFinPackage(this, PTYPE_ALARM, false);
}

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

void PlayerCharacter::RemoveItemsInJail(bool abOnlyStolen) {}

AdjustFirstPersonLightMagicCasterVisitor::AdjustFirstPersonLightMagicCasterVisitor(const NiPoint3 &arAdjustPos) : AdjustPos(arAdjustPos) {}

FindReplacementSlotFunctor::FindReplacementSlotFunctor() : uiReplacementIndex(0xFFFFFFFF), fMaxAge(-1.0f) {}

unsigned int FindReplacementSlotFunctor::QReplacementIndex() const {
    return uiReplacementIndex;
}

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

bool CanHighlightObjects() {
    return !UI::QInstance().GetMenuOpen(InterfaceStrings::QVATSMenu()) && !UI::QInstance().GetMenuOpen(InterfaceStrings::QExamineMenu()) &&
        !UI::QInstance().GetMenuOpen(InterfaceStrings::QCookingMenu()) &&
        !UI::QInstance().GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()) && !Workshop::QEnabled();
}

void ClearGrenadeTrajectoryPreload() {
    spGrenadeTrajectoryPreload = 0;
}

}  // namespace PerkUtilities
