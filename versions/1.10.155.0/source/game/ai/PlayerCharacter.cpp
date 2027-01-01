#include <intrin.h>
#include <math.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ui.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bsshader/bslight.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actordef.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playercharacter.local.h"
#include "game/ai/processlists.h"
#include "game/dialogue/menutopic.h"
#include "game/gameenums.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magictarget.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/packagedefs.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace LocationMarkerArrayUpdate { namespace { BSTEventSource<LocationMarkerArrayUpdate::Event> &QEventSource(); } }
namespace PlayerAddicted { namespace { BSTEventSource<PlayerAddicted::Event> &QEventSource(); } }
namespace PlayerInDialogueChanged { namespace { BSTEventSource<PlayerInDialogueChanged::Event> &QEventSource(); } }
namespace PlayerLifeStateChanged { namespace { BSTEventSource<PlayerLifeStateChanged::Event> &QEventSource(); } }
namespace WeaponAttack { namespace { BSTEventSource<WeaponAttack::Event> &QEventSource(); } }
namespace TravelMarkerStateChange { namespace { BSTEventSource<TravelMarkerStateChange::Event> &QEventSource(); } }
namespace PlayerActiveEffectChanged { namespace { BSTEventSource<PlayerActiveEffectChanged::Event> &QEventSource(); } }
namespace PlayerCharacterQuestEvent { namespace { BSTEventSource<PlayerCharacterQuestEvent::Event> &QEventSource(); } }
static bool bSleepInterruptedS = false;
extern SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility;
namespace DaysJailed { namespace { BSTEventSource<DaysJailed::Event> &QEventSource(); } }
namespace FatmanDeaths { namespace { BSTEventSource<FatmanDeaths::Event> &QEventSource(); } }
namespace FinePaid { namespace { BSTEventSource<FinePaid::Event> &QEventSource(); } }
namespace ItemSteal { namespace { BSTEventSource<ItemSteal::Event> &QEventSource(); } }
namespace JunkItemFound { namespace { BSTEventSource<JunkItemFound::Event> &QEventSource(); } }
namespace LevelIncrease { namespace { BSTEventSource<LevelIncrease::Event> &QEventSource(); } }
namespace FirstThirdPersonSwitch { namespace { BSTEventSource<FirstThirdPersonSwitch::Event> &QEventSource(); } }
extern SettingT<GameSettingCollection> iSecondsToSleepPerUpdate;
static unsigned int isecondsToSleepLow = 0;
namespace GamePlayFormulas { float GetRequiredExperiencePoints(unsigned int auiLevel); }
namespace { extern BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor> DialogueRotationInterp; }
namespace PerkUtilities { void UpdateGrenadeTrajectory(); }
namespace AnimationSystemUtils { bool GetPotentialFirstPersonProject(const char *apRaceFormProject, BSFixedString &arFirstPersonProject); }
namespace BGSAnimationSystemUtils { const char *GetProjectForActor(const Actor &arActorC); }
namespace { void SetMapMarkerHelper(const NiPoint3 &arLocation, TESForm *apSpace, BSPointerHandle<TESObjectREFR> &arRefHandleToSet, TeleportPath *&arpMarkerPath); }
namespace PowerArmor { BGSSoundCategorySnapshot *GetInteriorSoundCategorySnapshot(); }
namespace PowerArmor { BGSSoundDescriptorForm *GetInteriorHumSound(); }
namespace TESAudio { void PushCategorySnapshot(const BGSSoundCategorySnapshot *apSnapshot, float afTransitionSecs); }
namespace TESAudio { void RemoveCategorySnapshot(const BGSSoundCategorySnapshot *apSnapshot); }
extern SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern BGSSaveLoadManager *pSaveLoadManager;
static bool bShowDeathMessage = false;
namespace MagicSystem { BGSSoundDescriptorForm *GetMagicFailureSound(MagicSystem::SpellType aeSpellType); }
extern SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer;
namespace { extern TESImageSpaceModifier *pLowHealthIMod; }
namespace { extern bool bshouldPlayLowHealthIMod; }
namespace { extern bool bShouldPlayConcussionIMod; }
namespace { extern float fConcussionIModTimer; }
extern SettingT<GameSettingCollection> fCrimeFavorMult;
extern SettingT<GameSettingCollection> iCrimeFavorBaseValue;
extern SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit;
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
extern SettingT<GameSettingCollection> fWarningTimer;
extern SettingT<GameSettingCollection> iCrimeDaysInPrisonMod;
extern SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail;
namespace { extern SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset; }
namespace { extern BSSpinLock MapMarkerLock; }
namespace InterfaceStrings { const BSFixedString &QConsole(); }
extern SettingT<GameSettingCollection> fPowerAttackCoolDownTime;
namespace BGSAnimationSystemUtils { bool IsAnimationSubGraphLoaded(const Actor &arActorC, const BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleAC, const IO_TASK_PRIORITY &arePriorityC); }
namespace SpellExpiredFeedback { void Request(MagicItem *apSpell); }
namespace { extern int iDeferredHitEffectCount; }
namespace PerkUtilities { void PreloadGrenadeTrajectory(); }
extern SettingT<INISettingCollection> bPlayerGraphFeedback;
extern SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult;
extern SettingT<INISettingCollection> fPlayerMaxLookDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
namespace { extern SettingT<INISettingCollection> bLowHealthIModEnabled; }
namespace { extern float fLowHealthIModTimer; }
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<GameSettingCollection> fVATSCriticalChargeLimit;
extern SettingT<INISettingCollection> iTerminalLockoutTime;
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
const BSFixedString NeckBoneNameG("Neck");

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

void NotifyOfDaysJailed(int aDays) {
    int iValue = aDays;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DaysJailed

namespace FatmanDeaths {

void NotifyOfFatmanDeaths(Actor *apVictim) {
    Actor *pValue = apVictim;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&pValue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FatmanDeaths

namespace FinePaid {

void NotifyOfFinePaid(unsigned int aFineAmount) {
    unsigned int iValue = aFineAmount;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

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

void NotifyOfItemSteal(unsigned int aNumStolen) {
    unsigned int iValue = aNumStolen;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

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

void NotifyOfJunkItemFound(unsigned int aAmount) {
    unsigned int iValue = aAmount;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace JunkItemFound

namespace LevelIncrease {

void NotifyOfLevelIncrease(unsigned int aNewLevel) {
    unsigned int iValue = aNewLevel;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LevelIncrease

namespace LocationMarkerArrayUpdate {

void NotifyOfLocationMarkerArrayUpdate(bool aShouldClearMapMarkers) {
    bool copy = aShouldClearMapMarkers;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&copy));
}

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

void NotifyOfPlayerAddicted(const AlchemyItem *apChem) {
    const AlchemyItem *pValue = apChem;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&pValue));
}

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

void NotifyOfPlayerInDialogueChanged(bool aIsPlayerInDialogue) {
    bool copy = aIsPlayerInDialogue;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&copy));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerInDialogueChanged

namespace PlayerLifeStateChanged {

void NotifyOfPlayerLifeStateChanged(ACTOR_LIFE_STATE aState) {
    ACTOR_LIFE_STATE iValue = aState;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&iValue));
}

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

void NotifyOfWeaponAttack(const TESObjectWEAP *apWeapon) {
    const TESObjectWEAP *pValue = apWeapon;
    QEventSource().Notify(*reinterpret_cast<const Event *>(&pValue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace WeaponAttack

namespace TravelMarkerStateChange {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace TravelMarkerStateChange

namespace PlayerCharacterQuestEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerCharacterQuestEvent

namespace FirstThirdPersonSwitch {

void RegisterForEvent(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterForEvent(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FirstThirdPersonSwitch

namespace PlayerActiveEffectChanged {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerActiveEffectChanged

void PlayerCharacter::CreateInventoryList(const TESContainer *apContainer) {
    TESObjectREFR::CreateInventoryList(apContainer);
    FavoritesManager::QInstance().RegisterPlayer();
}

void PlayerCharacter::DestroyInventoryList() {
    if (&FavoritesManager::QInstance())
        FavoritesManager::QInstance().UnregisterPlayer();
    TESObjectREFR::DestroyInventoryList();
}

bool PlayerCharacter::GetAIControlledToPosition() {
    return bAiControlledToPos;
}

void PlayerCharacter::SetActorStartingPosition() {
}

bool PlayerCharacter::GetAIControlledFromPosition() {
    return bAiControlledFromPos;
}

bool PlayerCharacter::GetUnderAIControl() {
    if (bAiControlledFromPos || bAiControlledToPos || bAiControlledPackage)
        return true;
    return false;
}

void PlayerCharacter::GetInventoryEncumbrance(float &afCurrentEncumbrance, float &afMaxEncumbrance) {
    afMaxEncumbrance = GetMaxCarryWeight();
    afCurrentEncumbrance = GetWeightInContainer();
}

bool PlayerCharacter::HasRequestedPositionPlayer() const {
    return kQueuedTargetLoc.QIsValid();
}

namespace {

ResetJigglerWSModifiersFunctor::ResetJigglerWSModifiersFunctor() {}

void SetZoneAttachDetachTimes(BGSEncounterZone *apNewZone) {
    BGSEncounterZone *pcurrzone = 0;
    if (pPlayer->GetParentCell()) {
        pcurrzone = pPlayer->GetParentCell()->GetEncounterZone();
    } else {
        TESWorldSpace *pWorldSpace = pPlayer->GetWorldSpace();
        if (pWorldSpace) {
            pWorldSpace = pPlayer->GetWorldSpace();
            pcurrzone = pWorldSpace->GetEncounterZone();
        }
    }
    if (pcurrzone != apNewZone) {
        unsigned int itime = Calendar::QInstance().GetHoursPassed();
        if (pcurrzone)
            pcurrzone->SetDetachTime(itime);
        if (apNewZone)
            apNewZone->SetAttachTime(itime);
    }
}

}  // namespace

bool PlayerCharacter::ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData &arData, float afDelta,
    ActorMotionFeedbackOutput &arRetData) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (!pAIProcess)
        return false;
    if (bPlayerGraphFeedback.uValue.b)
        return pAIProcess->ComputeMotionFeedbackSpeedAndDirection(arData, afDelta, arRetData);
    return false;
}

void PlayerCharacter::UpdateHeadingAndLooking() {
    VATS::QInstance().Update();
    TryDialogueCamera(false, false);
    UpdateDialogueRotation();
}

bool PlayerCharacter::QUpdatingDialogueRotation() const {
    return !DialogueRotationInterp.QFinished();
}

void PlayerCharacter::StartPivotToFaceCamera() {
    fPivotToFaceCamera = 0.5f;
}

void PlayerCharacter::UpdateAlpha() {
    Actor::UpdateAlpha();
    if (!pCurrentProcess->GetFadeState()) {
        float fupdatedAlpha = GetAlpha();
        if (fupdatedAlpha < fMagicPlayerMinimumInvisibility.uValue.f)
            fupdatedAlpha = fMagicPlayerMinimumInvisibility.uValue.f;
        SetAlpha(fupdatedAlpha);
    }
}

void PlayerCharacter::SetLastKnownGoodPosition() {
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;
    LastKnownGoodPosition = spactorToMove->GetLocationOnReference();
    if (spactorToMove->GetParentCell() && spactorToMove->GetParentCell()->GetWorldSpace())
        pLastKnownGoodLocation = spactorToMove->GetParentCell()->GetWorldSpace();
    else
        pLastKnownGoodLocation = spactorToMove->GetParentCell();
}

void PlayerCharacter::UpdateLastKnownGoodNavmeshPosition() {
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;
    BSPathingLocation pathingLoc;
    pCurrentProcess->GetCachedPathingLocation(*this, pathingLoc);
    if (pathingLoc.GetTriangle() != 65535)
        LastKnownGoodNavmeshPosition = pathingLoc.GetLocation();
}

bool PlayerCharacter::IsSleepingorResting() {
    return uiSleepSeconds ? true : false;
}

void PlayerCharacter::InterruptSleep() {
    bSleepInterruptedS = true;
    WakeUp();
}

void PlayerCharacter::PlayerSleep() {
    InterruptCast(false);
    int iValue = iSecondsToSleepPerUpdate.uValue.i;
    float fgameTimeToPass = static_cast<unsigned int>(iSecondsToSleepPerUpdate.uValue.i);
    float fValue = Calendar::QInstance().GetTimeScale();
    ProcessLists *pProcessLists = &ProcessLists::QInstance();
    fValue = fgameTimeToPass / fValue;
    pProcessLists->SetSystemTimeClock(ProcessLists::QInstance().GetSystemTimeClock() + fValue);
    ProcessLists::QInstance().UpdateLowProcessStaticGameTimeValues();
    Calendar::QInstance().Update(fValue);
    if (!bPositioning) {
        if (!(byCharGenFlag & 2)) {
            pProcessLists = &ProcessLists::QInstance();
            if (pProcessLists->QRunSchedules()) {
                ProcessLists::QInstance().UpdateLowProcessStaticGameTimeValues();
                pProcessLists->RunActorUpdates(fgameTimeToPass, true);
                pProcessLists->UpdateActorsMovementPlayerSleepWait(fgameTimeToPass);
                pProcessLists->UpdateNonHighActors(fgameTimeToPass, true, ProcessLists::MIDDLES);
                isecondsToSleepLow += iValue;
                if (isecondsToSleepLow >= 3600) {
                    pProcessLists->UpdateNonHighActors(isecondsToSleepLow, true, ProcessLists::LOW);
                    isecondsToSleepLow = 0;
                }
            }
        } else {
            UpdateTarget(fValue);
        }
        RestoreHealth(fValue);
        RestoreCondition(fValue);
    }
    tes->GetSky()->Update(appTimer.QDeltaSeconds());
    ProcessLists::QInstance().UpdateTheCrimeList();
    UpdateMagic(fValue);
    appMain->HandlePlayerWaitSleep(fValue);
    if (uiSleepSeconds > iValue)
        uiSleepSeconds -= iValue;
    else
        WakeUp();
}

namespace {

SetIsFirstPersonActiveVarFunctor::SetIsFirstPersonActiveVarFunctor(bool abActive) : bFirstPersonActive(abActive) {}

}  // namespace

bool PlayerCharacter::Get1stPersonGraphName(BSFixedString &arAnimationGraphName) const {
    return AnimationSystemUtils::GetPotentialFirstPersonProject(BGSAnimationSystemUtils::GetProjectForActor(*this), arAnimationGraphName);
}

bool PlayerCharacter::GetAnimationCanBeInterpolated() const {
    return false;
}

bool PlayerCharacter::GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &arBehaviorRootA) const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        if (pAIProcess->GetSubGraphIdleManagerRoots(!const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible(), arBehaviorRootA))
            return true;
    }
    return false;
}

void PlayerCharacter::Setup3rdPerson3D(NiAVObject *ap3rdPerson3D, bool abCull3rdPerson3D) {
    if (!ap3rdPerson3D)
        return;
    if (abCull3rdPerson3D)
        ap3rdPerson3D->SetAppCulled(true);
    PlayerCamera::QInstance().Init3rdPersonCamera3D(*ap3rdPerson3D);
}

void PlayerCharacter::UseSkill(const ActorValueInfo *, float, TESForm *) {
}

void PlayerCharacter::IncrementSkill(const ActorValueInfo *, unsigned int) {
}

float PlayerCharacter::GetLevelThreshold() const {
    unsigned short uslevel = GetLevel();
    return GamePlayFormulas::GetRequiredExperiencePoints(uslevel + 1) - GamePlayFormulas::GetRequiredExperiencePoints(uslevel);
}

CheckGetMatchesPCLevelVisitor::CheckGetMatchesPCLevelVisitor() {}

void PlayerCharacter::UpdatePlayer3d() {
    pCurrentProcess->Update3dModel(this, true);
}

void PlayerCharacter::UpdateMainThread() {
    PerkUtilities::UpdateGrenadeTrajectory();
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetBiped() const {
    if (!Is3rdPersonVisible() && sp1stPersonBipedAnim.GetPtr())
        return sp1stPersonBipedAnim;
    return Actor::GetBiped();
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetCurrentBiped() const {
    return const_cast<PlayerCharacter *>(this)->GetBiped(!const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible());
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetBiped(bool abFirstPerson) const {
    if (abFirstPerson)
        return sp1stPersonBipedAnim;
    return Actor::GetBiped();
}

bool PlayerCharacter::Is1stPersonBiped(const BSTSmartPointer<BipedAnim> &aspBiped) {
    BipedAnim *val = sp1stPersonBipedAnim.GetPtr();
    if (val) {
        if (sp1stPersonBipedAnim == aspBiped.GetPtr())
            return true;
    }
    return false;
}

NiAVObject *PlayerCharacter::Get3D() const {
    if (!const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible()) {
        if (sp1stPerson3D)
            return sp1stPerson3D;
    }
    return const_cast<PlayerCharacter *>(this)->TESObjectREFR::Get3D();
}

NiAVObject *PlayerCharacter::Get3D(bool abFirstPerson) const {
    if (abFirstPerson)
        return sp1stPerson3D;
    return TESObjectREFR::Get3D();
}

NiAVObject *PlayerCharacter::GetCurrent3D() const {
    if (!const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible())
        return sp1stPerson3D;
    return const_cast<PlayerCharacter *>(this)->TESObjectREFR::Get3D();
}

Show1stPersonMagicCasterVisitor::Show1stPersonMagicCasterVisitor(bool abFirstPerson) : bFirstPerson(abFirstPerson) {}

bool Show1stPersonMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->SwitchCastingNode();
    return true;
}

void PlayerCharacter::Show1stPerson(bool abFirstPerson) {
    TaskQueueInterface::GetInstance()->QueueShow1stPerson(abFirstPerson);
}

void PlayerCharacter::SetPlayerMapMarker(const NiPoint3 &aLocation, TESForm *apSpace) {
    SetMapMarkerHelper(aLocation, apSpace, hPlayerMapMarker, pPlayerMarkerPath);
}

void PlayerCharacter::EnablePowerArmorInteriorSounds() {
    BGSSoundCategorySnapshot *pinteriorCategory = PowerArmor::GetInteriorSoundCategorySnapshot();
    if (pinteriorCategory)
        TESAudio::PushCategorySnapshot(pinteriorCategory, 2.0f);
    BGSSoundDescriptorForm *pinteriorSound = PowerArmor::GetInteriorHumSound();
    if (pinteriorSound) {
        BSAudioManager::QInstance().GetSoundHandle(hPowerArmorInteriorSoundHandle, *pinteriorSound, 0.0f, 16, 0);
        hPowerArmorInteriorSoundHandle.Play();
    }
}

void PlayerCharacter::DisablePowerArmorInteriorSounds() {
    const BGSSoundCategorySnapshot *pinteriorCategory = PowerArmor::GetInteriorSoundCategorySnapshot();
    if (pinteriorCategory)
        TESAudio::RemoveCategorySnapshot(pinteriorCategory);
    hPowerArmorInteriorSoundHandle.Stop();
}

bool PlayerCharacter::IsAlarmForPlayerCharacter() const {
    return ProcessLists::QInstance().IsActorTargetingREFinPackage(this, PTYPE_ALARM, false);
}

void PlayerCharacter::ModPlayerGreetTimer() {
    if (bGreetingPlayer)
        fGreetTimer = appTimer.QDeltaSeconds() + fGreetTimer;
}

bool PlayerCharacter::IsAMurderer() const {
    return cMurder != 0;
}

void PlayerCharacter::SetIsAMurderer() {
    cMurder = 1;
    ++pCrimeCounts[4];
}

bool PlayerCharacter::HasBeenAttacked() {
    return bBeenAttacked;
}

void PlayerCharacter::PlayPickUpSound(TESBoundObject *apBoundObj, bool abPickUp, bool abUse) {
    if (apBoundObj && !iJailSentence) {
        BGSSoundDescriptorForm *psoundData = GetPickUpSound(apBoundObj, abPickUp, abUse);
        if (psoundData) {
            BSSoundHandle soundHand;
            BSAudioManager::QInstance().GetSoundHandle(soundHand, *psoundData, 0.0f, 16, 0);
            soundHand.SetObjectToFollow(Get3D());
            soundHand.Play();
        }
    }
}

void PlayerCharacter::SynchronizePlayerLevelAndExperience() {
    unsigned short level = GetLevel();
    float curExperience = GamePlayFormulas::GetRequiredExperiencePoints(level);
    float lowerBounds = GamePlayFormulas::GetRequiredExperiencePoints(level + 1);
    float upperBounds = GetActorValue(ActorValue::QEXPERIENCE());
    if (upperBounds < curExperience) {
        ModBaseActorValue(ActorValue::QEXPERIENCE(), curExperience - upperBounds + 1.0f);
    } else if (upperBounds >= lowerBounds)
        ModBaseActorValue(ActorValue::QEXPERIENCE(), 1.0f);
}

TESClass *PlayerCharacter::CalculateClassCharGen() {
    return pDefaultClass;
}

void PlayerCharacter::ForceRestart() {
    appMain->ResetGame();
}

void PlayerCharacter::EndGrabObject() {
    if (eGrabType)
        DestroyMouseSprings();
}

namespace {

SettingT<INISettingCollection> bPlayerGrabThrowEnable("bPlayerGrabThrowEnable:Gameplay", true);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseBase("fPlayerGrabThrowImpulseBase:Gameplay", 250.0f);
SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult("fPlayerGrabThrowStrengthMult:Gameplay", 500.0f);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseMax("fPlayerGrabThrowImpulseMax:Gameplay", 1000.0f);

}  // namespace

NiPoint3 PlayerCharacter::GetLookingAtLocation() const {
    NiPoint3 kPoint;
    kPoint = NiPoint3::ZERO;
    if (!Is3rdPersonVisible()) {
        if (PlayerCamera::QInstance().GetCameraPosition(kPoint, true)) {
            kPoint.z += fFirstPersonLookAtVertOffset.uValue.f;
            return kPoint;
        }
    }
    NiPoint3 *source = &Actor::GetLookingAtLocation();
    kPoint = *source;
    return kPoint;
}

void PlayerCharacter::SetRefraction(bool abEnable, float afRefractionPower) {
    float fpower = afRefractionPower;
    if (abEnable && afRefractionPower <= 0.0f && pCurrentProcess)
        fpower = pCurrentProcess->GetScriptRefractionPower();
    bool bEnable = abEnable;
    if (abEnable && fpower <= 0.0f)
        bEnable = false;
    BSLightingShaderProperty::SetRefractionRecurse(Get3D(true), bEnable, fpower, true);
    BSLightingShaderProperty::SetRefractionRecurse(Get3D(false), bEnable, fpower, true);
    spExtraList->SetRefractionPropertyExtra(bEnable, afRefractionPower);
    if (PipboyManager::QInstance().QPipboyActive())
        PipboyManager::QInstance().RefreshPipboyRenderSurface();
}

void PlayerCharacter::DeathMenu(char acButtonPressed) {
    bShowDeathMessage = false;
    if (acButtonPressed == 1) {
        pSaveLoadManager->LoadMostRecentSaveGame();
        return;
    }
    if (acButtonPressed == 2)
        appMain->ResetGame();
}

void PlayerCharacter::PlayMagicFailureSound(MagicSystem::SpellType aeSpellType) {
    if (MagicFailureSound.IsValid()) {
        MagicFailureSound.Stop();
        NiAVObject *form = Get3D();
        MagicFailureSound.SetObjectToFollow(form);
        MagicFailureSound.Play();
        return;
    }
    BGSSoundDescriptorForm *psound = MagicSystem::GetMagicFailureSound(aeSpellType);
    if (psound)
        MagicFailureSound = PlayASound(*psound, false);
}

namespace {

CombatingAGuardFunctor::CombatingAGuardFunctor() : bCombatingAGuard(false) {}

}  // namespace

void PlayerCharacter::ResetInsufficientChargeMessage(unsigned char acWhich) {
    if (acWhich & 1)
        bInsufficientChargeMessageShownL = false;
    if (acWhich & 2)
        bInsufficientChargeMessageShownR = false;
}

unsigned char PlayerCharacter::GetLastSpaceForDoor(TESObjectDOOR *apDoor) {
    unsigned char uiValue = 255;
    if (apDoor) {
        unsigned int uiIndex = apDoor->GetFormID();
        NiTMap<unsigned int, unsigned char> *map = &RandomDoorSpaceMap;
        unsigned int bucket = map->KeyToHashIndex(uiIndex);
        void *node = map->m_ppkHashTable[bucket];
        while (node) {
            if (map->IsKeysEqual(uiIndex, static_cast<NiTMapItem<unsigned int, unsigned char> *>(node)->m_key)) {
                uiValue = static_cast<NiTMapItem<unsigned int, unsigned char> *>(node)->m_val;
                break;
            }
            node = static_cast<NiTMapItem<unsigned int, unsigned char> *>(node)->m_pkNext;
        }
    }
    return uiValue;
}

void PlayerCharacter::SetLastSpaceForDoor(TESObjectDOOR *apDoor, unsigned char acSpaceIndex) {
    if (apDoor) {
        unsigned int val = apDoor->GetFormID();
        RandomDoorSpaceMap.SetAt(val, acSpaceIndex);
    }
}

bool PlayerCharacter::IsActionInList(PLAYER_ACTION aeAction) const {
    if (aeAction < PLAYER_ACTION_TOTAL && PlayerActionObjectsA[aeAction].eNext != PLAYER_ACTION_INVALID_MARKER)
        return true;
    return false;
}

float PlayerCharacter::GetTimerforAction(PLAYER_ACTION aeAction) const {
    float v = PlayerActionObjectsA[aeAction].fTimer;
    if (v < 0.0f)
        return -1.0f;
    return v;
}

PLAYER_ACTION PlayerCharacter::GetRecentAction() const {
    PLAYER_ACTION v = eMostRecentAction;
    return v < PLAYER_ACTION_TOTAL ? v : PLAYER_ACTION_NONE;
}

BSPointerHandle<TESObjectREFR> PlayerCharacter::GetRecentActionObject() const {
    PLAYER_ACTION idx = eMostRecentAction;
    return BSPointerHandle<TESObjectREFR>(idx < PLAYER_ACTION_TOTAL ? PlayerActionObjectsA[idx].hRefObj : BSUntypedPointerHandle<21,
        5>::hNull);
}

void PlayerCharacter::UpdateMotionDrivenState() {
    DialogueQueuedControlsSwitch state = eQueuedSwitch;
    if (state) {
        switch (state) {
        case ToAIDriven:
            QMovementControllerNPC()->SetAIDriven();
            ClearLookAtTarget();
            break;
        case ToControlsDriven:
            QMovementControllerNPC()->SetControlsDriven();
            break;
        }
        eQueuedSwitch = None;
    }
    Actor::UpdateMotionDrivenState();
}

const BGSScene *PlayerCharacter::QHoloTapeScene() const {
    return pCurrHolotape ? pCurrHolotape->GetNoteScene() : 0;
}

void PlayerCharacter::ModStealWarning() {
    float limit = -1.0f;
    ++iNumberofStealWarnings;
    if (limit == fStealWarningTimer)
        fStealWarningTimer = fWarningTimer.uValue.f;
}

void PlayerCharacter::ModPickPocketWarning() {
    float fValue = -1.0f;
    iNumberofPickpocketWarnings += 1;
    if (fValue != fPickPocketWarningTimer) {
        return;
    } else {
        fPickPocketWarningTimer = fWarningTimer.uValue.f;
        return;
    }
}

bool PlayerCharacter::QWarnToLeave() const {
    float val = WarnToLeaveTimeStamp;
    val -= AITimer::QTimer();
    if (val > 0.0f)
        return false;
    return true;
}

bool PlayerCharacter::QIsBusyActivatingTeleportDoor() const {
    float val = UsingTeleportDoorTimeStamp;
    float sub = AITimer::QTimer();
    val -= sub;
    if (val > 0.0f)
        return true;
    return false;
}

void PlayerCharacter::SetBusyActivatingTeleportDoor() {
    UsingTeleportDoorTimeStamp.SetRemainingTime(fTeleportDoorActivatePlayerBusyTimer.uValue.f);
}

TESObjectREFR *PlayerCharacter::GetBumpedRef() {
    TESObjectREFR *pObjectREFR = 0;
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        if (pcon->GetSupportBody() != pcon->GetBumpedBody()) {
            bhkNPCollisionObject *pcol = pcon->GetBumpedBody();
            NiAVObject *pav = pcol ? pcol->GetSceneGraphObject() : 0;
            if (pav) {
                TESObjectREFR *found = FindReferenceFor3D(pav);
                if (found) {
                    NiPointer<TESObjectREFR> spref(found);
                    pObjectREFR = found;
                }
            }
        }
    }
    return pObjectREFR;
}

SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);

bool PlayerCharacter::IsImportantConversationRunning() {
    bool bflag = false;
    if (pAIConversationRunning)
        bflag = true;
    return bflag;
}

namespace {

SettingT<INISettingCollection> bLowHealthIModEnabled("bLowHealthIModEnabled:Display", true);

void FireConcussionIMod() {
    ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetConcussion(), 1.5f, 0);
}

SettingT<INISettingCollection> fLowHealthIModInterval("fLowHealthIModInterval:Display", 2.0f);
SettingT<INISettingCollection> fLowHealthIModStrengthMin("fLowHealthIModStrengthMin:Display", 0.8f);
SettingT<INISettingCollection> fLowHealthIModStrengthMax("fLowHealthIModStrengthMax:Display", 1.5f);

}  // namespace

void PlayerCharacter::ClearLowHealthIMod() {
    pLowHealthIMod = 0;
}

void PlayerCharacter::UpdateLowHealthIMod(float afHealthPct) {
    bool btemp = bLowHealthIModEnabled.uValue.b && afHealthPct <= fPlayerHealthHeartbeatSlow.uValue.f;
    if (btemp != bshouldPlayLowHealthIMod) {
        bshouldPlayLowHealthIMod = btemp;
        if (btemp)
            fLowHealthIModTimer = -1.0f;
    }
}

void PlayerCharacter::StopLowHealthIMod() {
    bshouldPlayLowHealthIMod = false;
    ImageSpaceModifierInstanceForm::Stop(pLowHealthIMod);
}

void PlayerCharacter::UpdateConcussionIMod(bool abPlay) {
    bShouldPlayConcussionIMod = abPlay;
    if (!abPlay) {
        fConcussionIModTimer = -1.0f;
        ImageSpaceModifierInstanceForm::Stop(TESImageSpaceModifier::GetConcussion());
    }
}

bool PlayerCharacter::CalculateRelationshipShouldIgnoreCrime(const Actor *apActor, unsigned int aiCrimeGold) {
    bool bspentall = true;
    if (apActor) {
        TESNPC *pnpc = const_cast<Actor *>(apActor)->GetNPC();
        if (pnpc) {
            int ipointscost = static_cast<int>(aiCrimeGold * fCrimeFavorMult.uValue.f + iCrimeFavorBaseValue.uValue.i);
            BGSRelationship::RELATIONSHIP_LEVEL level = BGSRelationship::GetRelationshipLevel(GetNPC(), pnpc);
            if (ipointscost <= BGSRelationship::iNumericValueForRelationShip[level])
                bspentall = false;
        }
    }
    return bspentall;
}

int PlayerCharacter::GetRelationshipValue(Actor *apActor) {
    TESActorBase *payload = apActor->GetActorBase();
    if (apActor->GetIntimidatedbyPlayer())
        return BGSRelationship::GetRelationshipValue(BGSRelationship::FRIEND);
    if (payload && payload->QUnique())
        return BGSRelationship::GetRelationshipLevelValue(static_cast<const TESNPC *>(GetActorBase()),
            static_cast<const TESNPC *>(payload));
    return 0;
}

unsigned int PlayerCharacter::ModCrimeGoldValue(TESFaction *apFaction, bool abViolent, int aiValue) {
    unsigned int uiNewValue = 0;
    if (apFaction) {
        unsigned int iSum = (abViolent ? GetViolentCrimeGoldValue(apFaction) : GetNonViolentCrimeGoldValue(apFaction)) + aiValue;
        uiNewValue = static_cast<int>(iSum) > 0 ? iSum : 0;
        SetCrimeGoldValue(apFaction, abViolent, uiNewValue);
    }
    return uiNewValue;
}

void PlayerCharacter::ModStolenItemValueNoCrime(TESFaction *apFaction, int aiValue) {
    if (!apFaction)
        return;
    unsigned int uiCRC = GetStolenItemValueNoCrime(apFaction);
    int icurrentvalue = aiValue + uiCRC;
    SetStolenItemValueNoCrime(apFaction, icurrentvalue);
}

void PlayerCharacter::ModStolenItemValueCrime(TESFaction *apFaction, int aiValue) {
    if (apFaction)
        SetStolenItemValueCrime(apFaction, aiValue + GetStolenItemValueCrime(apFaction));
}

void PlayerCharacter::RemoveItemsInJail(bool abOnlyStolen) {}

AdjustFirstPersonLightMagicCasterVisitor::AdjustFirstPersonLightMagicCasterVisitor(const NiPoint3 &arAdjustPos) : AdjustPos(arAdjustPos) {}

bool AdjustFirstPersonLightMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->AdjustLight(AdjustPos);
    return true;
}

void PlayerCharacter::ModAwarePlayerTimer(float afValue) {
    pCurrentProcess->ModAwarePlayerTimer(afValue);
}

float PlayerCharacter::GetPlayerAwareTimer() const {
    return pCurrentProcess->GetAwarePlayerTimer();
}

void PlayerCharacter::GetEyeAngles(float &arfEyeHeading, float &arfEyeLooking) const {
    if (const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible()) {
        const_cast<PlayerCharacter *>(this)->Actor::GetEyeAngles(arfEyeHeading, arfEyeLooking);
    } else {
        arfEyeHeading = const_cast<PlayerCharacter *>(this)->GetHeading();
        arfEyeLooking = const_cast<PlayerCharacter *>(this)->GetLooking();
    }
}

const BSFixedString &PlayerCharacter::GetResponseString() const {
    return FixedStrings::strPlayerResponse;
}

unsigned int PlayerCharacter::CalculateDaysInJail(TESFaction *apFaction) {
    int ijailsentence = iCrimeDaysInPrisonMod.Int();
    unsigned int uiValue = GetCrimeGoldValue(apFaction);
    int limit = iCrimeMaxNumberofDaysinJail.Int();
    unsigned int quotient = uiValue / ijailsentence;
    if (static_cast<int>(quotient) > limit)
        return limit;
    if (static_cast<int>(quotient) < 1)
        quotient = 1;
    return quotient;
}

void PlayerCharacter::GetMapMarkerArray(BSScrapArray<BSPointerHandle<TESObjectREFR> > &arMarkers) const {
    BSAutoLock<BSSpinLock> lock(MapMarkerLock);
    CurrentMapMarkers.CopyTo<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>(arMarkers);
}

FindReplacementSlotFunctor::FindReplacementSlotFunctor() : uiReplacementIndex(0xFFFFFFFF), fMaxAge(-1.0f) {}

unsigned int FindReplacementSlotFunctor::QReplacementIndex() const {
    return uiReplacementIndex;
}

void PlayerCharacter::SetTelekinesis(float afTelekinesisValue) {
    if (afTelekinesisValue > 0.0f) {
        fTelekinesisDistance = fMagicTelekinesisBaseDistance.uValue.f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_TELEKINESIS_DISTANCE, this, &fTelekinesisDistance);
        fTelekinesisDistance = fMagicUnitsPerFoot.uValue.f * fTelekinesisDistance;
    } else {
        fTelekinesisDistance = 0.0f;
    }
}

Actor *PlayerCharacter::GetAssumedIdentity() const {
    Actor *pActor = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAssumedIdentity,
        *reinterpret_cast<NiPointer<Actor> *>(&pActor));
    if (pActor)
        pActor->DecRefCount();
    return pActor;
}

bool PlayerCharacter::GetIsPlayerOwner() const {
    return true;
}

SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
SettingT<INISettingCollection> fMaxCommandTravelShiftMult("fMaxCommandTravelShiftMult:Pathing", 1.5f);

void PlayerCharacter::RefreshMagicForUI() {
    UI *manager = &UI::QInstance();
    if (manager->QMenuMode()) {
        if (uiSleepSeconds)
            return;
        if (manager->GetMenuOpen(InterfaceStrings::QConsole()))
            return;
        UpdateTarget(0.0f);
    }
}

bool PlayerCharacter::IsFriendAnOwner(TESForm *apOwner, int aiValue) const {
    bool bowner = false;
    if (apOwner) {
        if (apOwner == pPlayer->GetNPC()) {
            bowner = true;
        } else if (apOwner->GetFormTypeAsChar() == FACT_ID) {
            int ivalue = GetOwnerFactionFriendshipValue(static_cast<TESFaction *>(apOwner));
            if (ivalue > 1 && aiValue <= ivalue)
                bowner = true;
            else
                bowner = IsInFaction(static_cast<const TESFaction *>(apOwner));
        } else {
            int iValue = BGSRelationship::GetRelationshipFavorPointsValue(pPlayer->GetNPC(), static_cast<const TESNPC *>(apOwner));
            int cmpValue = iValue;
            if (iValue > 1) {
                if (aiValue <= cmpValue)
                    bowner = true;
            }
        }
    }
    return bowner;
}

void PlayerCharacter::SetLightTarget(Actor *apTarget) {
    hLightTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apTarget);
}

SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);

bool PlayerCharacter::CanSaveOnPause() {
    if (!IsInCombat()) {
        if (GetHealthPercentage() > fPlayerHealthSaveOnPauseLimit.Float())
            return true;
    }
    return false;
}

BSEventNotifyControl PlayerCharacter::ProcessEvent(const MenuModeChangeEvent &arEvent, BSTEventSource<MenuModeChangeEvent> *) {
    if (arEvent.QEnteringMenuMode()) {
        iDeferredHitEffectCount = 0;
        ClearCachedActorValues(false);
    } else {
        iDeferredHitEffectCount = -1;
    }
    return Continue;
}

BSEventNotifyControl PlayerCharacter::ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &,
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *) {
    float fmaxCritCount = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_COUNT, pPlayer, &fmaxCritCount);
    uiMaxVATSCriticalCount = FloatToInt(fmaxCritCount);
    PerkUtilities::PreloadGrenadeTrajectory();
    return Continue;
}

void PlayerCharacter::StartPowerAttackCoolDown() {
    fPowerAttackTimer = fPowerAttackCoolDownTime.uValue.f;
}

bool PlayerCharacter::IsPowerAttackCoolingDown() const {
    return fPowerAttackTimer > 0.0f;
}

void PlayerCharacter::WornArmorChanged(const BGSObjectInstance &) {
    if (pInventoryList) {
        pInventoryList->SetCachedWeightDirty();
        GetWeightInContainer();
    }
}

bool PlayerCharacter::GetAllowPromoteToPersistent() const {
    return false;
}

bool PlayerCharacter::UpdateDialogueMenuFOV(bool abClose) {
    float frate = 0.0f;
    float fmax = fDialogueMenuFOV.uValue.f;
    float ffov = pPlayer->GetCurrentScene() ? pPlayer->GetCurrentScene()->GetMaxDialogueFOV(frate) : 0.0f;
    float fdefaultfov = BSSceneGraph::fDefaultWorldFOV.uValue.f;
    if (PlayerCamera::QInstance().QIsIn1stPerson())
        fdefaultfov = BSSceneGraph::fDefault1stPersonFOV.uValue.f;
    if (ffov != 0.0f) {
        fmax = ffov;
        if (frate > 0.0f)
            fDialogueCameraChangeRate = frate;
    }
    float fset = PlayerCamera::QInstance().QWorldFOV();
    if (!abClose) {
        if (fset != fmax) {
            if (fset < fmax) {
                fset += fDialogueCameraChangeRate;
                if (fset > fmax)
                    fset = fmax;
            } else {
                fset -= fDialogueCameraChangeRate;
                if (fset < fmax)
                    fset = fmax;
            }
            PlayerCamera::QInstance().SetWorldFOV(fset);
            return false;
        }
    } else {
        if (fset != fdefaultfov) {
            if (fset < fdefaultfov) {
                fset += fDialogueCameraChangeRate;
                if (fset > fdefaultfov)
                    fset = fdefaultfov;
            } else {
                fset -= fDialogueCameraChangeRate;
                if (fset < fdefaultfov)
                    fset = fdefaultfov;
            }
            PlayerCamera::QInstance().SetWorldFOV(fset);
            return false;
        }
        fDialogueCameraChangeRate = fDialogueChangeRateFOV.uValue.f;
        MenuTopicManager::QInstance().SetDialogueMenuFOVDone(true);
    }
    return true;
}

bool PlayerCharacter::ShouldPlayLargeDeltas() const {
    const PlayerCharacter *pActor = this;
    if (const_cast<PlayerCharacter *>(pActor)->Is3rdPersonVisible() && const_cast<PlayerCharacter *>(pActor)->GetCharController()
        && !const_cast<PlayerCharacter *>(pActor)->GetCharController()->GetState())
        return true;
    return false;
}

bool PlayerCharacter::IsInCombatStance() const {
    const PlayerCharacter *character = this;
    int state = character->nWeaponState;
    return state >= 3;
}

bool PlayerCharacter::DampenRotationInput() const {
    const PlayerCharacter *actor = this;
    if (const_cast<PlayerCharacter *>(actor)->Is3rdPersonVisible() && const_cast<PlayerCharacter *>(actor)->UseScreenSpaceMovement()
        && !const_cast<PlayerCharacter *>(actor)->ShouldPivotToFaceCamera())
        return true;
    return false;
}

void PlayerCharacter::FilterDampenedOutput(const MovementData &, MovementData &arInOutData) const {
    float lowestPitchDegrees = fPlayerMaxLookDown.uValue.f;
    float radiansPerDegree = 0.017453292f;
    float pitch = arInOutData.MovementRotation.x;
    float lowerPitch = lowestPitchDegrees * radiansPerDegree;
    float angleTolerance = 0.001f;
    bool atLowerLimit = pitch > lowerPitch ? pitch - lowerPitch < angleTolerance : lowerPitch - pitch < angleTolerance;
    if (atLowerLimit && arInOutData.RotationSpeed.x < 0.0f) {
        arInOutData.RotationSpeed.x = 0.0f;
    } else {
        float upperPitch = fPlayerMaxLookUp.uValue.f * radiansPerDegree;
        bool atUpperLimit = pitch > upperPitch ? pitch - upperPitch < angleTolerance : upperPitch - pitch < angleTolerance;
        if (atUpperLimit && 0.0f < arInOutData.RotationSpeed.x)
            arInOutData.RotationSpeed.x = 0.0f;
    }
    MenuTopicManager *topicManager = &MenuTopicManager::QInstance();
    if (topicManager->QDialogueMenuSlowDown() && arInOutData.fMovementSpeed > 0.0f)
        arInOutData.fMovementSpeed *= fDialogueMenuPlayerSlowDownMult.uValue.f;
}

bool PlayerCharacter::ForceWalkBeforeRun() const {
    if (UseScreenSpaceMovement()) {
        if (Is3rdPersonVisible())
            return true;
    }
    return false;
}

bool PlayerCharacter::IsInThirdPerson() const {
    return const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible();
}

void PlayerCharacter::TogglePipboyLight() {
    UIUtils::PlayMenuSound(spPipboyLight ? "UIPipBoyLightOff" : "UIPipBoyLightOn");
    ShowPipboyLight(!spPipboyLight, false);
    BSInputDeviceManager::QInstance().SetInputDeviceLightState(DEVICE_LIGHT_STATE_PIPBOY_LIGHT, spPipboyLight ? true : false);
}

bool PlayerCharacter::IsPipboyLightOn() const {
    return spPipboyLight != 0;
}

SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);

namespace {

void ChangeColorSaturation(NiColor &apColor, float afValue) {
    float g = apColor.g;
    float fValue = apColor.r;
    float b = apColor.b;
    float lum = sqrtf(g * g * 0.89f + fValue * fValue * 0.75f + b * b * 0.8f);
    apColor.r = (fValue - lum) * afValue + lum;
    apColor.g = (g - lum) * afValue + lum;
    apColor.b = (b - lum) * afValue + lum;
}

}  // namespace

void PlayerCharacter::StartHolotapeSoundfile(BGSSoundDescriptorForm &apSound, const BGSSoundOutput *apOutputModel,
    const BGSSoundCategory *apCategory) {
    BSAudioManager::QInstance().GetSoundHandle(soundHand, *(&apSound ? &apSound : 0), 0.0f, 16, 0);
    soundHand.SetOutputModel(apOutputModel ? apOutputModel : 0);
    soundHand.SetSoundCategory(apCategory ? apCategory : 0, 1000);
    soundHand.Play();
}

StatInventoryVisitor::StatInventoryVisitor() {}

void PlayerCharacter::SetStimpakTarget(const ActorValueInfo *apInfo) {
    if (apInfo) {
        if (apInfo->QType() == ActorValue::CONDITION) {
            pStimpakTarget = apInfo;
            return;
        }
    }
    pStimpakTarget = 0;
}

bool PlayerCharacter::IsReadyForAttach(const IO_TASK_PRIORITY &arePriority) const {
    if (Actor::IsReadyForAttach(arePriority) && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(*this, PipboyAnimSubGraph, arePriority))
        return true;
    return false;
}

void PlayerCharacter::SetVATSCriticalCharge(float afCharge) {
    float fMaxCharge = fVATSCriticalChargeLimit.uValue.f;
    if (afCharge > fMaxCharge) {
        afCharge = fMaxCharge;
    } else if (afCharge < 0.0f)
        afCharge = 0.0f;
    fVATSCriticalCharge = afCharge;
}

void PlayerCharacter::SetVATSCriticalCount(unsigned int auiCriticalCount) {
    uiVATSCriticalCount = auiCriticalCount;
}

SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);

void PlayerCharacter::LockOutOfTerminal(BSPointerHandle<TESObjectREFR> ahTerminal) {
    float flockoutTime = iTerminalLockoutTime.uValue.i;
    float limit = flockoutTime < 0.0f ? 0.0f : flockoutTime;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_TERMINAL_LOCKOUT_TIME, this, &limit);
    Calendar *global = &Calendar::QInstance();
    BSPointerHandle<TESObjectREFR> hRef = ahTerminal;
    LockedTerminalsA.Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>,
        float>(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&hRef),
        global->GetHoursPassedExact() + global->GetTimeScale() * limit * 0.000278f);
}

float PlayerCharacter::GetCurrentEyeLevel() const {
    if (const_cast<PlayerCharacter *>(this)->Is3rdPersonVisible())
        return const_cast<PlayerCharacter *>(this)->Actor::GetCurrentEyeLevel();
    NiCamera *other = Main::WorldRootCamera();
    return other->GetWorldTransform().m_Translate.z - data.Location.z;
}

void PlayerCharacter::CopyTintingDataFrom(const BGSCharacterTint::Entries &arEntries) {
    pTintingData->CopyFrom(arEntries);
}

void PlayerCharacter::SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor) {
    if (pCharGenRace) {
        BGSCharacterTint::Template::Groups *pgroups = pCharGenRace->GetTintingTemplate(GetSex());
        if (pgroups)
            pTintingData->SetEntryData(*pgroups, ausID, afValue, auiColor);
    }
}

TESTopicInfo *PlayerCharacter::GetChallengeTestInfo() const {
    unsigned int formId = TestChallangeInfoID;
    return static_cast<TESTopicInfo *>(formId ? GetFormByNumericID(formId) : 0);
}

void PLAYER_TARGET_LOC::LoadData(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&bIsValid, 1);
    if (bIsValid) {
        apLoadGameBuffer->LoadFormID(pWorld);
        apLoadGameBuffer->LoadData(&Location, 12);
        apLoadGameBuffer->LoadData(&Angle, 12);
        apLoadGameBuffer->LoadFormID(hFurnitureRef);
        apLoadGameBuffer->LoadFormID(hFastTravelMarker);
        apLoadGameBuffer->LoadData(&bResetWeather, 1);
        apLoadGameBuffer->LoadData(&bAllowAutoSave, 1);
        apLoadGameBuffer->LoadData(&bPreventLoadMenu, 1);
        apLoadGameBuffer->LoadData(&bSkyTransition, 1);
    }
}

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

const BSFixedString GrenadeTrajectoryNameC("GrenadeTrajectory");

void ClearGrenadeTrajectoryPreload() {
    spGrenadeTrajectoryPreload = 0;
}

}  // namespace PerkUtilities

void PlayerCharacter::OnMiscStatsLoaded() {
    LoadGameDifficultyLevel();
}

void PlayerCharacter::OnLoadGameCompleted() {
    UpdateHardcoreSettingsFormList();
}

void PlayerCharacter::RequestSpellExpiredFeedback(MagicItem *apSpell) {
    SpellExpiredFeedback::Request(apSpell);
}
