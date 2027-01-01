#include <math.h>
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/interfacestrings.h"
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
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playercharacter.local.h"
#include "game/ai/powerarmor.h"
#include "game/ai/processlists.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/tutorialmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/activeeffect.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/misc/radiomanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsinstancedquestobjective.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "shared/misc/bgsinventoryitem.h"
#endif

extern SettingT<GameSettingCollection> iSecondsToSleepPerUpdate;
static unsigned int isecondsToSleepLow = 0;
namespace GamePlayFormulas { float GetRequiredExperiencePoints(unsigned int auiLevel); }
namespace MagicSystem { BGSSoundDescriptorForm *GetMagicFailureSound(MagicSystem::SpellType aeSpellType); }
extern SettingT<GameSettingCollection> fCrimeFavorMult;
extern SettingT<GameSettingCollection> iCrimeFavorBaseValue;
namespace { extern SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset; }
extern SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult;
extern SettingT<INISettingCollection> fPlayerMaxLookDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<INISettingCollection> iTerminalLockoutTime;
namespace PerkUtilities { extern NiPointer<QueuedFile> spGrenadeTrajectoryPreload; }
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount;
extern SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness;
namespace InterfaceStrings { const BSFixedString &QVATSMenu(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InterfaceStrings { const BSFixedString &QCookingMenu(); }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
namespace Workshop { bool QEnabled(); }
namespace PlayerActiveEffectChanged { void Notify(ActiveEffect *apActiveEffect, PlayerActiveEffectChanged::Status aeStatus); }
namespace CustomMarkerUpdate { void NotifyOfCustomMarkerUpdate(); }
namespace PlayerLifeStateChanged { void NotifyOfPlayerLifeStateChanged(ACTOR_LIFE_STATE aState); }
#undef BS_FILE
#define BS_FILE "AI\\PlayerCharacter.cpp"
static float fAiControlTimer = 0.0f;
namespace BShkbUtils { bool GraphInspection(const BShkbUtils::GraphInspectionConfiguration &arConfig, hkbCharacter &arCharacter, BShkbUtils::GraphInspectionFunctor &arInspect); }
extern SettingT<GameSettingCollection> fSkillUsageSneakHidden;
extern SettingT<INISettingCollection> bPlayerGraphFeedback;
extern BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor> DialogueRotationInterp;
extern SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility;
extern SettingT<GameSettingCollection> iPCStartSpellSkillLevel;
static bool bSleepInterruptedS = false;
static bool bsleep = true;
namespace TESObjectREFR_Events { void SendWaitStartEvent(float afStartTime, float afDesiredEndTime); }
namespace AnimationSystemUtils { bool GetPotentialFirstPersonProject(const char *apRaceFormProject, BSFixedString &arFirstPersonProject); }
namespace BGSAnimationSystemUtils { const char *GetProjectForActor(const Actor &arActorC); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
namespace PerkUtilities { void UpdateGrenadeTrajectory(); }
static bool bGodMode = false;
extern bool bImmortalMode;
namespace { void SetMapMarkerHelper(const NiPoint3 &arLocation, TESForm *apSpace, BSPointerHandle<TESObjectREFR> &arMapMarker, TeleportPath *&apMarkerPath); }
namespace TESAudio { void PushCategorySnapshot(const BGSSoundCategorySnapshot *apSnapshot, float afTransitionSecs); }
namespace TESAudio { void RemoveCategorySnapshot(const BGSSoundCategorySnapshot *apSnapshot); }
float ClampAngle(float afAngle);
static bool bShowDeathMessage = false;
extern BGSSaveLoadManager *pSaveLoadManager;
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
namespace MagicSystem { const char *GetCannotCastString(MagicSystem::CannotCastReason aeReason); }
extern SettingT<GameSettingCollection> fWarningTimer;
extern SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer;
extern TESImageSpaceModifier *pLowHealthIMod;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern bool bshouldPlayLowHealthIMod;
extern float fLowHealthIModTimer;
extern bool bShouldPlayConcussionIMod;
extern float fConcussionIModTimer;
extern SettingT<GameSettingCollection> iCrimeDaysInPrisonMod;
extern SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail;
namespace SendHUDMessage { void OnPlayerSetWeaponState(); }
extern SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit;
extern int iDeferredHitEffectCount;
namespace PerkUtilities { void PreloadGrenadeTrajectory(); }
extern SettingT<GameSettingCollection> fPowerAttackCoolDownTime;
extern SettingT<INIPrefSettingCollection> bSaveOnTravel;
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel); }
namespace BGSAnimationSystemUtils { bool IsAnimationSubGraphLoaded(const Actor &arActorC, const BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleAC, const IO_TASK_PRIORITY &arePriorityC); }
extern SettingT<GameSettingCollection> fVATSCriticalChargeLimit;
extern bool bBlendInFirstPersonRotation;
__declspec(thread) unsigned int PlayerCharacter::ScopedInventoryChangeMessageContext::SuppressMessageCounter = 0;
__declspec(thread) unsigned int PlayerCharacter::ScopedInventoryChangeMessageContext::SuppressAudioCounter = 0;
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
namespace MiscStatManager { int SetVal(const BSFixedString &astrID, int aiVal); }
namespace TESTrackedEvents { extern const BSFixedString strGameDifficulty; }
extern SettingT<INISettingCollection> bStroud;
namespace SpellExpiredFeedback { void Request(MagicItem *apSpell); }
namespace SpellExpiredFeedback { extern BSReadWriteLock RWLock; }
namespace SpellExpiredFeedback { extern BSTSmallArray<MagicItem *, 4> DataA; }
namespace SpellExpiredFeedback { void Process(); }
extern SettingT<GameSettingCollection> sChemsWornOff;
extern SettingT<GameSettingCollection> sMiscUnknownEffect;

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

namespace CriticalHitEvent { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace CriticalHitEvent

namespace CriticalHitEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfCriticalHitEvent(const Actor *apActor, const TESObjectWEAP *apWeapon, bool abSneakAttack) {
    if (apActor)
        QEventSource().Notify(Event(apActor, apWeapon, abSneakAttack));
}

}  // namespace CriticalHitEvent

namespace {

SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset("fFirstPersonLookAtVertOffset", 0.0f);
const BSFixedString NeckBoneNameG("Neck");

}  // namespace

namespace BobbleheadCollected { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace BobbleheadCollected

namespace BobbleheadCollected {

void NotifyOfBobbleheadCollected() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BobbleheadCollected

namespace Bounty { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace Bounty

namespace Bounty {

void NotifyOfBounty(const TESFaction *apInFaction, int aiCurrentBounty, int aiOldBounty) {
    QEventSource().Notify(Event(apInFaction, aiCurrentBounty, aiOldBounty));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Bounty

namespace ChestLooted { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ChestLooted

namespace ChestLooted {

void NotifyOfChestLooted(BSPointerHandle<TESObjectREFR> ahChest) {
    QEventSource().Notify(Event(ahChest));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ChestLooted

namespace CorpseEaten { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace CorpseEaten

namespace CorpseEaten {

void NotifyOfCorpseEaten() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace CorpseEaten

namespace CustomMarkerUpdate { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace CustomMarkerUpdate

namespace CustomMarkerUpdate {

void NotifyOfCustomMarkerUpdate() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace CustomMarkerUpdate

namespace DaysJailed { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace DaysJailed

namespace DaysJailed {

void NotifyOfDaysJailed(int aDays) {
    QEventSource().Notify(Event(aDays));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DaysJailed

namespace FatmanDeaths { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FatmanDeaths

namespace FatmanDeaths {

void NotifyOfFatmanDeaths(Actor *apVictim) {
    QEventSource().Notify(Event(apVictim));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FatmanDeaths

namespace FinePaid { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FinePaid

namespace FinePaid {

void NotifyOfFinePaid(unsigned int aFineAmount) {
    QEventSource().Notify(Event(aFineAmount));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FinePaid

namespace FusionCoreConsumed { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FusionCoreConsumed

namespace FusionCoreConsumed {

void NotifyOfFusionCoreConsumed() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FusionCoreConsumed

namespace FusionCoreEjected { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FusionCoreEjected

namespace FusionCoreEjected {

void NotifyOfFusionCoreEjected() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FusionCoreEjected

namespace HolotapeStateChanged { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace HolotapeStateChanged

namespace HolotapeStateChanged {

void NotifyOfHolotapeStateChanged() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace HolotapeStateChanged

namespace InvestmentMade { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace InvestmentMade

namespace InvestmentMade {

void NotifyOfInvestmentMade() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace InvestmentMade

namespace ItemCrafted { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ItemCrafted

namespace ItemCrafted {

void NotifyOfItemCrafted(const TESFurniture *apWorkbench, const BGSConstructibleObject *apRecipe) {
    QEventSource().Notify(Event(apWorkbench, apRecipe));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemCrafted

namespace ItemPickpocketed { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ItemPickpocketed

namespace ItemPickpocketed {

void NotifyOfItemPickpocketed(const Actor *apPickpocket, const Actor *apVictim, bool aFirstItemTaken) {
    QEventSource().Notify(Event(apPickpocket, apVictim, aFirstItemTaken));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemPickpocketed

namespace ItemSteal { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ItemSteal

namespace ItemSteal {

void NotifyOfItemSteal(unsigned int aNumStolen) {
    QEventSource().Notify(Event(aNumStolen));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ItemSteal

namespace JailEscape { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace JailEscape

namespace JailEscape {

void NotifyOfJailEscape() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace JailEscape

namespace Jailing { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace Jailing

namespace Jailing {

void NotifyOfJailing() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Jailing

namespace JunkItemFound { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace JunkItemFound

namespace JunkItemFound {

void NotifyOfJunkItemFound(unsigned int aAmount) {
    QEventSource().Notify(Event(aAmount));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace JunkItemFound

namespace LevelIncrease { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace LevelIncrease

namespace LevelIncrease {

void NotifyOfLevelIncrease(unsigned int aNewLevel) {
    QEventSource().Notify(Event(aNewLevel));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LevelIncrease

namespace LocationMarkerArrayUpdate { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace LocationMarkerArrayUpdate

namespace LocationMarkerArrayUpdate {

void NotifyOfLocationMarkerArrayUpdate(bool aShouldClearMapMarkers) {
    QEventSource().Notify(Event(aShouldClearMapMarkers));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LocationMarkerArrayUpdate

namespace MineDisarmed { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace MineDisarmed

namespace MineDisarmed {

void NotifyOfMineDisarmed() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace MineDisarmed

namespace MysteriousStrangerVisits { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace MysteriousStrangerVisits

namespace MysteriousStrangerVisits {

void NotifyOfMysteriousStrangerVisits() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace MysteriousStrangerVisits

namespace PlayerAddicted { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerAddicted

namespace PlayerAddicted {

void NotifyOfPlayerAddicted(const AlchemyItem *apChem) {
    QEventSource().Notify(Event(apChem));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerAddicted

namespace PlayerDifficultySettingChanged { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerDifficultySettingChanged

namespace PlayerDifficultySettingChanged {

void NotifyOfPlayerDifficultySettingChanged(int aaOldDifficulty, int aaNewDifficulty) {
    QEventSource().Notify(Event(aaOldDifficulty, aaNewDifficulty));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerDifficultySettingChanged

namespace PlayerInDialogueChanged { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerInDialogueChanged

namespace PlayerInDialogueChanged {

void NotifyOfPlayerInDialogueChanged(bool aIsPlayerInDialogue) {
    QEventSource().Notify(Event(aIsPlayerInDialogue));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerInDialogueChanged

namespace PlayerLifeStateChanged { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerLifeStateChanged

namespace PlayerLifeStateChanged {

void NotifyOfPlayerLifeStateChanged(ACTOR_LIFE_STATE aState) {
    QEventSource().Notify(Event(aState));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PlayerLifeStateChanged

namespace PoisonedWeapon { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PoisonedWeapon

namespace PoisonedWeapon {

void NotifyOfPoisonedWeapon() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PoisonedWeapon

namespace RelationshipChange { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace RelationshipChange

namespace RelationshipChange {

void NotifyOfRelationshipChange(const TESNPC *apWithThisNPC, int aiPrevious, int aiNew) {
    QEventSource().Notify(Event(apWithThisNPC, aiPrevious, aiNew));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace RelationshipChange

namespace RicochetHit { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace RicochetHit

namespace RicochetHit {

void NotifyOfRicochetHit() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace RicochetHit

namespace SandmanKill { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace SandmanKill

namespace SandmanKill {

void NotifyOfSandmanKill() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace SandmanKill

namespace SpeechChallengeSucceeded { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace SpeechChallengeSucceeded

namespace SpeechChallengeSucceeded {

void NotifyOfSpeechChallengeSucceeded() {
    QEventSource().Notify(Event());
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace SpeechChallengeSucceeded

namespace TerminalHacked { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace TerminalHacked

namespace TerminalHacked {

void NotifyOfTerminalHacked(const BSPointerHandle<TESObjectREFR> ahTerminal) {
    QEventSource().Notify(Event(ahTerminal));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace TerminalHacked

namespace WeaponAttack { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace WeaponAttack

namespace WeaponAttack {

void NotifyOfWeaponAttack(const TESObjectWEAP *apWeapon) {
    QEventSource().Notify(Event(apWeapon));
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace WeaponAttack

namespace TravelMarkerStateChange { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace TravelMarkerStateChange

namespace TravelMarkerStateChange {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfChange(const BSPointerHandle<TESObjectREFR> &ahMarkerRef, const MapMarkerData *apData, const unsigned int aSelectedMarkerIndex, const bool Discovered) {
    QEventSource().Notify(Event(ahMarkerRef, apData, aSelectedMarkerIndex, Discovered));
}

}  // namespace TravelMarkerStateChange

namespace PlayerCharacterQuestEvent { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerCharacterQuestEvent

namespace PlayerCharacterQuestEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void Notify(Type aChangeType, BGSInstancedQuestObjective *aQuestObjective) {
    QEventSource().Notify(Event(aChangeType, aQuestObjective));
}

}  // namespace PlayerCharacterQuestEvent

namespace FirstThirdPersonSwitch { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FirstThirdPersonSwitch

namespace FirstThirdPersonSwitch {

void RegisterForEvent(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterForEvent(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyPerspectiveChange(Perspective eFrom, Perspective eTo) {
    if (eFrom != eTo) {
        Event e = { eFrom, eTo };
        QEventSource().Notify(e);
    }
}

}  // namespace FirstThirdPersonSwitch

namespace PlayerActiveEffectChanged { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace PlayerActiveEffectChanged

namespace PlayerActiveEffectChanged {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void Notify(ActiveEffect *apEffect, Status aeStatus) {
    QEventSource().Notify(Event(apEffect, aeStatus));
}

}  // namespace PlayerActiveEffectChanged

namespace {

void UpdatePlayerScenegraph(float afTime, NiAVObject &ar3dRoot, NiCamera *apCamera, bool abWarpCollision) {
    AutoMemContext tempMemContext(MC_GAME_PLAYER, true, BS_FILE, 831);
    unsigned int uiupdateFlags = 1;
    if (!abWarpCollision)
        uiupdateFlags |= 0x100;
    NiUpdateData updateData(afTime, uiupdateFlags);
    updateData.SetCamera(apCamera);
    ar3dRoot.Update(updateData);
}

}  // namespace

void PlayerCharacter::CreateInventoryList(const TESContainer *apContainer) {
    TESObjectREFR::CreateInventoryList(apContainer);
    FavoritesManager::QInstance().RegisterPlayer();
}

void PlayerCharacter::DestroyInventoryList() {
    if (FavoritesManager::QInitialized())
        FavoritesManager::QInstance().UnregisterPlayer();
    TESObjectREFR::DestroyInventoryList();
}

bool PlayerCharacter::GetAIControlledToPosition() {
    return bAiControlledToPos;
}

void PlayerCharacter::SetActorStartingPosition() {}

void PlayerCharacter::SetLifeState(ACTOR_LIFE_STATE aeLifeState) {
    Actor::SetLifeState(aeLifeState);
    PlayerLifeStateChanged::NotifyOfPlayerLifeStateChanged(GetLifeState());
}

void PlayerCharacter::SetAIControlledToPosition(bool abTF) {
    if (bAiControlledToPos && !abTF)
        fAiControlTimer = 0.0f;
    else if (abTF)
        SetEVPBuffered(false);
    bAiControlledToPos = abTF;
    if (GetUnderAIControl())
        SetAvoidanceDisabled(false);
    else
        SetAvoidanceDisabled(true);
}

bool PlayerCharacter::GetAIControlledFromPosition() {
    return bAiControlledFromPos;
}

void PlayerCharacter::SetAIControlledFromPosition(bool abTF) {
    if (bAiControlledFromPos && !abTF)
        fAiControlTimer = 0.0f;
    bAiControlledFromPos = abTF;
    if (abTF)
        SetEVPBuffered(false);
    if (GetUnderAIControl())
        SetAvoidanceDisabled(false);
    else
        SetAvoidanceDisabled(true);
}

bool PlayerCharacter::GetUnderAIControl() {
    return bAiControlledFromPos || bAiControlledToPos || bAiControlledPackage;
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

bool ResetJigglerWSModifiersFunctor::operator()(const hkbContext &, hkbModifier &arModifier, BShkbUtils::RecursionParameters &) {
    if (arModifier.getType() == HKB_NODE_TYPE_JIGGLER_MODIFIER) {
        hkbJigglerModifier &jigglerModifier = static_cast<hkbJigglerModifier &>(arModifier);
        if (jigglerModifier.m_jiggleCoordinates == hkbJigglerModifier::JIGGLE_IN_WORLD_COORDINATES)
            jigglerModifier.m_initNextModify = true;
    }
    return true;
}

ResetGraphJigglerModifiersFunctor::ResetGraphJigglerModifiersFunctor() : JigglerInspectionConfig(false, false, false, 0.0f) {
    JigglerInspectionConfig.bCheckModifiers = true;
}

BSContainer::ForEachResult ResetGraphJigglerModifiersFunctor::operator()(BShkbAnimationGraph &arhkbGraph) {
    ResetJigglerWSModifiersFunctor resetWSJiggleFunctor;
    BShkbUtils::GraphInspection(JigglerInspectionConfig, arhkbGraph.QCharacter(), resetWSJiggleFunctor);
    return BSContainer::Continue;
}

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

void PlayerCharacter::StealthMeterChanged(bool abHidden) {
    if (IsInCombat() && abHidden)
        UseSkill(&ActorValue::QSNEAK(), fSkillUsageSneakHidden.Float(), nullptr);
}

bool PlayerCharacter::ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData &arData, float afDelta, ActorMotionFeedbackOutput &arRetData) {
    if (pCurrentProcess && bPlayerGraphFeedback.Bool())
        return pCurrentProcess->ComputeMotionFeedbackSpeedAndDirection(arData, afDelta, arRetData);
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

bool PlayerCharacter::ShouldPivotToFaceCamera() const {
    return (GetWeaponState() == WEAPON_DRAWING && !PlayerControls::QInstance().QTogglePOV()) || fPivotToFaceCamera > 0.0f;
}

void PlayerCharacter::UpdateAlpha() {
    Actor::UpdateAlpha();
    if (pCurrentProcess->GetFadeState() == AIProcess::FADE_NORMAL) {
        float falpha = GetAlpha();
        if (falpha < fMagicPlayerMinimumInvisibility.Float())
            falpha = fMagicPlayerMinimumInvisibility.Float();
        SetAlpha(falpha);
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

namespace {

BSContainer::ForEachResult SetStartSpellFunctor(TESForm *apForm) {
    SpellItem *pspell = static_cast<SpellItem *>(apForm);
    if (pspell->IsPCStartSpell()) {
        const ActorValueInfo *pinfo = pspell->GetAssociatedSkill();
        if (pinfo->QType() == ActorValue::SKILL) {
            int iskill = static_cast<int>(pPlayer->GetActorValue(*pinfo));
            if (iskill < iPCStartSpellSkillLevel.Int())
                return BSContainer::Continue;
        }
        pPlayer->AddSpell(pspell);
    }
    return BSContainer::Continue;
}

}  // namespace

bool PlayerCharacter::IsSleepingorResting() {
    return uiSleepSeconds ? true : false;
}

void PlayerCharacter::Wait(int aiHours) {
    float fdaysPassed = Calendar::QInstance().GetDaysPassedExact();
    TESObjectREFR_Events::SendWaitStartEvent(fdaysPassed, aiHours * (1.0f / 24.0f) + fdaysPassed);
    bSleepInterruptedS = false;
    bsleep = false;
    SetSleeping(aiHours);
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

NiAVObject *GetPlayerVoiceNode(NiAVObject *ap3D) {
    NiNode *pnode = ap3D ? ap3D->IsNode() : nullptr;
    NiAVObject *pchild0 = pnode ? pnode->GetAtChecked(0) : nullptr;
    return pchild0 ? pchild0 : ap3D;
}

}  // namespace

NiAVObject *PlayerCharacter::GetVoiceFollowNode() {
    return GetPlayerVoiceNode(Get3D());
}

namespace {

SetIsFirstPersonActiveVarFunctor::SetIsFirstPersonActiveVarFunctor(bool abActive) : bFirstPersonActive(abActive) {}

BSContainer::ForEachResult SetIsFirstPersonActiveVarFunctor::operator()(BShkbAnimationGraph &arhkbGraph) {
    hkbFootIkDriver *pfootIkDriver = arhkbGraph.QCharacter().getFootIkDriver();
    if (pfootIkDriver)
        pfootIkDriver->setDisabled(bFirstPersonActive);
    return BSContainer::Stop;
}

}  // namespace

bool PlayerCharacter::Get1stPersonGraphName(BSFixedString &arAnimationGraphName) const {
    return AnimationSystemUtils::GetPotentialFirstPersonProject(BGSAnimationSystemUtils::GetProjectForActor(*this), arAnimationGraphName);
}

bool PlayerCharacter::GetAnimationCanBeInterpolated() const {
    return false;
}

void PlayerCharacter::ModifyAnimationUpdateData(BSAnimationUpdateData &arUpdateData) {
    Actor::ModifyAnimationUpdateData(arUpdateData);
    arUpdateData.pOptionalEyePosition = nullptr;
}

bool PlayerCharacter::GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &arBehaviorRootA) const {
    AIProcess *pprocess = pCurrentProcess;
    return pprocess && pprocess->GetSubGraphIdleManagerRoots(!Is3rdPersonVisible(), arBehaviorRootA);
}

void PlayerCharacter::Setup3rdPerson3D(NiAVObject *ap3rdPerson3D, bool abCull3rdPerson3D) {
    if (ap3rdPerson3D) {
#ifdef BETAVERSION
        ap3rdPerson3D->SetName("Player");
#endif
        if (abCull3rdPerson3D)
            ap3rdPerson3D->SetAppCulled(true);
        PlayerCamera::QInstance().Init3rdPersonCamera3D(*ap3rdPerson3D);
    }
}

namespace {

#ifdef BETAVERSION
GatherProgressDataFunctor::GatherProgressDataFunctor(BSStringT<char, -1, DynamicMemoryManagementPol> &arInvString, bool abCountQuest,
                                                     bool abCountGold) : rInvString(arInvString), uiTotalValue(0),
                                                     bCountQuest(abCountQuest), bCountGold(abCountGold) {}

BSContainer::ForEachResult GatherProgressDataFunctor::operator()(const BGSInventoryItem &arItem) {
    BuildInvString(arItem);
    if (!bCountQuest) {
        if (!arItem.IsQuestObject(0) && (bCountGold || arItem.QObject()->GetFormID() != 15)) {
            int iTotalValue = arItem.GetTotalValue();
            uiTotalValue += iTotalValue < 0 ? 0 : iTotalValue;
        }
    } else if (bCountGold || arItem.QObject()->GetFormID() != 15) {
        int iTotalValue2 = arItem.GetTotalValue();
        uiTotalValue += iTotalValue2 < 0 ? 0 : iTotalValue2;
    }
    return BSContainer::Continue;
}

unsigned int GatherProgressDataFunctor::QTotalValue() const {
    return uiTotalValue;
}
#endif

}  // namespace

void PlayerCharacter::UseSkill(const ActorValueInfo *, float, TESForm *) {}

void PlayerCharacter::IncrementSkill(const ActorValueInfo *, unsigned int) {}

float PlayerCharacter::GetLevelProgress() const {
    return GetActorValue(ActorValue::QEXPERIENCE()) - GamePlayFormulas::GetRequiredExperiencePoints(GetLevel());
}

float PlayerCharacter::GetLevelThreshold() const {
    unsigned short uslevel = GetLevel();
    return GamePlayFormulas::GetRequiredExperiencePoints(uslevel + 1) - GamePlayFormulas::GetRequiredExperiencePoints(uslevel);
}

bool PlayerCharacter::IsReadyToLevelUp() const {
    return GetActorValue(ActorValue::QEXPERIENCE()) >= GamePlayFormulas::GetRequiredExperiencePoints(GetLevel() + 1);
}

void PlayerCharacter::SetLevel(unsigned short ausLevel) {
    GetActorBase()->SetLevel(ausLevel);
    AVStorage.RemoveBaseActorValue(ActorValue::QHEALTH());
}

CheckGetMatchesPCLevelVisitor::CheckGetMatchesPCLevelVisitor() {}

BSContainer::ForEachResult CheckGetMatchesPCLevelVisitor::operator()(const BSPointerHandle<Actor> &arHandle) const {
    ActorPtr spactor(arHandle);
    if (spactor) {
        TESNPC *pnpc = spactor->GetNPC();
        if (pnpc && pnpc->GetMatchesPCLevel())
            spactor->HandleUpdatePlayerLevel();
    }
    return BSContainer::Continue;
}

void PlayerCharacter::SetPerkCount(unsigned char aCount) {
    _PerkCount = aCount;
    BSTGlobalEvent::Notify(PerkPointIncreaseEvent(aCount));
}

void PlayerCharacter::UpdatePlayer3d() {
    pCurrentProcess->Update3dModel(this, true);
}

void PlayerCharacter::ResetInventory(bool abLeveledOnly) {
    ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    Actor::ResetInventory(abLeveledOnly);
}

void PlayerCharacter::UpdateMainThread() {
    PerkUtilities::UpdateGrenadeTrajectory();
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetBiped() const {
    if (Is3rdPersonVisible() || !sp1stPersonBipedAnim)
        return Actor::GetBiped();
    return sp1stPersonBipedAnim;
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetCurrentBiped() const {
    return GetBiped(!Is3rdPersonVisible());
}

const BSTSmartPointer<BipedAnim> &PlayerCharacter::GetBiped(bool abFirstPerson) const {
    if (abFirstPerson)
        return sp1stPersonBipedAnim;
    return Actor::GetBiped();
}

bool PlayerCharacter::Is1stPersonBiped(const BSTSmartPointer<BipedAnim> &aspBiped) {
    return sp1stPersonBipedAnim && sp1stPersonBipedAnim == aspBiped;
}

NiAVObject *PlayerCharacter::Get3D() const {
    if (Is3rdPersonVisible() || !sp1stPerson3D)
        return TESObjectREFR::Get3D();
    return sp1stPerson3D;
}

NiAVObject *PlayerCharacter::Get3D(bool abFirstPerson) const {
    if (abFirstPerson)
        return sp1stPerson3D;
    return TESObjectREFR::Get3D();
}

NiAVObject *PlayerCharacter::GetCurrent3D() const {
    if (!Is3rdPersonVisible())
        return sp1stPerson3D;
    return TESObjectREFR::Get3D();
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

void PlayerCharacter::SetGodMode(bool abGodMode) {
    bGodMode = abGodMode;
}

bool PlayerCharacter::IsGodMode() {
#ifdef BETAVERSION
    return bGodMode;
#else
    return bGodMode && (!pPlayer || pPlayer->GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL);
#endif
}

void PlayerCharacter::SetImmortal(bool abValue) {
    bImmortalMode = abValue;
}

bool PlayerCharacter::IsImmortal() {
#ifdef BETAVERSION
    return bImmortalMode;
#else
    return bImmortalMode && (!pPlayer || pPlayer->GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL);
#endif
}

bool PlayerCharacter::IsInvulnerable() const {
    return IsGodMode() || GetGhost() || QIsBusyActivatingTeleportDoor();
}

bool PlayerCharacter::GetQuestTargetArray(TESQuest *const &arQuest, QuestTargetArray *&arpOutArray) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> spinLock(QuestTargetLock);
    return QuestTargets.GetAt(arQuest, arpOutArray);
}

namespace {

CheckForQuestTargetsUpdateFunctor::CheckForQuestTargetsUpdateFunctor(TESObjectREFR *apCheckRef) : pMovingRef(apCheckRef) {
    eResult = pMovingRef ? BSContainer::Continue : BSContainer::Stop;
}

BSContainer::ForEachResult CheckForQuestTargetsUpdateFunctor::operator()(TESQuest *apQuest, QuestTargetArray *apTargetList) {
    ParamData.InitFromForm(apQuest);
    for (TESQuestTarget *ptarget : *apTargetList) {
        if (ptarget)
            ptarget->UpdateTargetRef(pMovingRef);
    }
    return eResult;
}

}  // namespace

BSPointerHandle<TESObjectREFR> PlayerCharacter::QPlayerMarkerTrackingRef() const {
    return pPlayerMarkerPath && pPlayerMarkerPath->Doors.QSize() > 0 ?
               BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pPlayerMarkerPath->Doors[0].pDoor) :
               hPlayerMapMarker;
}

void PlayerCharacter::SetPlayerMapMarker(const NiPoint3 &aLocation, TESForm *apSpace) {
    SetMapMarkerHelper(aLocation, apSpace, hPlayerMapMarker, pPlayerMarkerPath);
}

void PlayerCharacter::RemoveLastUsedPowerArmor() {
    hLastUsedPowerArmor = BSUntypedPointerHandle<>::hNull;
    pLastUsedPowerArmorMarkerPath->Clear();
    CustomMarkerUpdate::NotifyOfCustomMarkerUpdate();
}

void PlayerCharacter::EnablePowerArmorInteriorSounds() {
    BGSSoundCategorySnapshot *pinteriorCategory = PowerArmor::GetInteriorSoundCategorySnapshot();
    if (pinteriorCategory)
        TESAudio::PushCategorySnapshot(pinteriorCategory, 2.0f);
    BGSSoundDescriptorForm *pinteriorSound = PowerArmor::GetInteriorHumSound();
    if (pinteriorSound) {
        BSASSERT(7636, !hPowerArmorInteriorSoundHandle.IsValid(), "Enabling power armor interior sounds over top of already enabled power armor interior sounds.");
        BSAudioManager::QInstance().GetSoundHandle(hPowerArmorInteriorSoundHandle, *pinteriorSound, 0.0f, 16, nullptr);
        hPowerArmorInteriorSoundHandle.Play();
    }
}

void PlayerCharacter::DisablePowerArmorInteriorSounds() {
    BGSSoundCategorySnapshot *pinteriorCategory = PowerArmor::GetInteriorSoundCategorySnapshot();
    if (pinteriorCategory)
        TESAudio::RemoveCategorySnapshot(pinteriorCategory);
    hPowerArmorInteriorSoundHandle.Stop();
}

bool PlayerCharacter::IsAlarmForPlayerCharacter() const {
    return ProcessLists::QInstance().IsActorTargetingREFinPackage(this, PTYPE_ALARM, false);
}

void PlayerCharacter::ResetPlayerGreetFlag() {
    fGreetTimer = 0.0f;
    bGreetingPlayer = false;
}

void PlayerCharacter::CheckPlayerGreetFlag() {
    if (bGreetingPlayer && fGreetTimer > 5.0f)
        ResetPlayerGreetFlag();
}

void PlayerCharacter::ModPlayerGreetTimer() {
    if (bGreetingPlayer)
        fGreetTimer += appTimer.QDeltaSeconds();
}

bool PlayerCharacter::PutActorInChairBedQuick(TESObjectREFR *apFurniture, unsigned int aiIndex) {
    SetAIControlledToPosition(true);
    return Actor::PutActorInChairBedQuick(apFurniture, aiIndex);
}

void PlayerCharacter::InitiateGetUpPackage() {
    pPlayer->IsPathingComplete();
    SetAIControlledFromPosition(true);
    Actor::InitiateGetUpPackage();
}

float PlayerCharacter::GetHeading() const {
    float fheading = Actor::GetHeading() + fSitHeadingDelta;
    return ClampAngle(fheading);
}

bool PlayerCharacter::IsAMurderer() const {
    return cMurder != 0;
}

void PlayerCharacter::SetIsAMurderer() {
    cMurder = 1;
    IncNumCrimes(PackageNS::CRIME_TYPE_MURDER, 1);
}

bool PlayerCharacter::HasBeenAttacked() {
    return bBeenAttacked;
}

void PlayerCharacter::SetBeenAttacked(bool abFlag) {
    bBeenAttacked = abFlag;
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
    if (eGrabType != GRAB_NONE)
        DestroyMouseSprings();
}

namespace {

SettingT<INISettingCollection> bPlayerGrabThrowEnable("bPlayerGrabThrowEnable:Gameplay", true);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseBase("fPlayerGrabThrowImpulseBase:Gameplay", 250.0f);
SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult("fPlayerGrabThrowStrengthMult:Gameplay", 500.0f);
SettingT<INISettingCollection> fPlayerGrabThrowImpulseMax("fPlayerGrabThrowImpulseMax:Gameplay", 1000.0f);

}  // namespace

void PlayerCharacter::ModGrabUserRotation(const unsigned char ucAxis, const float aAngle) {
    BSASSERT(10075, ucAxis < 3, "Bad rotation axis passed");
    GrabUserRotation[ucAxis] = ClampAngle(GrabUserRotation[ucAxis] + aAngle);
}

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
    if (acButtonPressed == 1)
        pSaveLoadManager->LoadMostRecentSaveGame();
    else if (acButtonPressed == 2)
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

void PlayerCharacter::ShowInsufficientChargeMessage(BGSEquipIndex aEquipIndex) {
    MagicSystem::CastingSource esource = GetMagicCastingSource(aEquipIndex);
    if (esource == MagicSystem::LEFT_HAND) {
        if (bInsufficientChargeMessageShownL)
            return;
        bInsufficientChargeMessageShownL = true;
    } else {
        if (bInsufficientChargeMessageShownR)
            return;
        bInsufficientChargeMessageShownR = true;
    }
    SendHUDMessage::ShowHUDMessage(MagicSystem::GetCannotCastString(MagicSystem::NOCAST_ITEM_CHARGE), nullptr, true, true);
    TutorialMenu::OpenTutorialMenu(DO_HELP_WEAPON_CHARGE);
}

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
    if (apDoor)
        RandomDoorSpaceMap.SetAt(apDoor->GetFormID(), acSpaceIndex);
}

bool PlayerCharacter::IsActionInList(PLAYER_ACTION aeAction) const {
    return aeAction < PLAYER_ACTION_TOTAL && PlayerActionObjectsA[aeAction].eNext != 16;
}

float PlayerCharacter::GetTimerforAction(PLAYER_ACTION aeAction) const {
    if (PlayerActionObjectsA[aeAction].fTimer < 0.0f)
        return -1.0f;
    return PlayerActionObjectsA[aeAction].fTimer;
}

PLAYER_ACTION PlayerCharacter::GetRecentAction() const {
    return eMostRecentAction < PLAYER_ACTION_TOTAL ? eMostRecentAction : PLAYER_ACTION_NONE;
}

BSPointerHandle<TESObjectREFR> PlayerCharacter::GetRecentActionObject() const {
    return eMostRecentAction < PLAYER_ACTION_TOTAL ? PlayerActionObjectsA[eMostRecentAction].hRefObj : BSUntypedPointerHandle<>::hNull;
}

void PlayerCharacter::UpdateMotionDrivenState() {
    if (eQueuedSwitch != None) {
        switch (eQueuedSwitch) {
            case ToControlsDriven:
                QMovementControllerNPC()->SetControlsDriven();
                break;
            case ToAIDriven:
                QMovementControllerNPC()->SetAIDriven();
                ClearLookAtTarget();
                break;
        }
        eQueuedSwitch = None;
    }
    Actor::UpdateMotionDrivenState();
}

const BGSScene *PlayerCharacter::QHoloTapeScene() const {
    return pCurrHolotape ? pCurrHolotape->GetNoteScene() : nullptr;
}

void PlayerCharacter::AddNote(TESForm *apNote) {
    if (!apNote) {
        BSWARNING(WARN_SCRIPTS, "Attempt made to add a nullptr note to the player character.");
        return;
    }
    switch (apNote->GetFormType()) {
        case REFR_ID: {
            TESObjectREFR *pnoteRef = static_cast<TESObjectREFR *>(apNote);
            PickUpObject(pnoteRef, 1, true);
            BSASSERT(10874, pnoteRef->GetObjectReference()->GetFormType() == NOTE_ID, "AddNote is adding a non-note reference to the player.");
            break;
        }
        case NOTE_ID:
            AddInventoryItem(static_cast<BGSNote *>(apNote), nullptr, 1, nullptr, nullptr, nullptr);
            break;
        default:
            BSWARNING(WARN_SCRIPTS, "Attempt made to add a bad note to the player character.");
            break;
    }
}

void PlayerCharacter::ModStealWarning() {
    ++iNumberofStealWarnings;
    if (fStealWarningTimer == -1.0f)
        fStealWarningTimer = fWarningTimer.Float();
}

void PlayerCharacter::ModPickPocketWarning() {
    ++iNumberofPickpocketWarnings;
    if (fPickPocketWarningTimer == -1.0f)
        fPickPocketWarningTimer = fWarningTimer.Float();
}

bool PlayerCharacter::QWarnToLeave() const {
    return WarnToLeaveTimeStamp.RemainingTime() <= 0.0f;
}

bool PlayerCharacter::QIsBusyActivatingTeleportDoor() const {
    return UsingTeleportDoorTimeStamp.RemainingTime() > 0.0f;
}

void PlayerCharacter::SetBusyActivatingTeleportDoor() {
    UsingTeleportDoorTimeStamp.SetRemainingTime(fTeleportDoorActivatePlayerBusyTimer.Float());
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

void PlayerCharacter::SpeakDoneCallback(void *, bool) {
    pPlayer->SetSpeaking(false);
}

void PlayerCharacter::YieldRequest(bool abYield) {
    if (IsInCombat()) {
        if (abYield)
            AttemptYield(false);
        else if (bAttemptedYieldInCurrentCombat && pResistArrestCrime && pResistArrestCrime->QCrimeFaction())
            pResistArrestCrime->QCrimeFaction()->SetUpResistArrestTimeStamp();
    }
}

bool PlayerCharacter::GetVampireFeed() {
    if (GetUnderAIControl()) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (ppack && ppack->GetPackType() == PTYPE_VAMPIRE_FEED)
            return true;
    }
    return false;
}

bool PlayerCharacter::GetCannibal() {
    if (GetUnderAIControl()) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (ppack && ppack->GetPackType() == PTYPE_CANNIBAL)
            return true;
    }
    return false;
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
    ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetConcussion(), 1.5f, nullptr);
}

SettingT<INISettingCollection> fLowHealthIModInterval("fLowHealthIModInterval:Display", 2.0f);
SettingT<INISettingCollection> fLowHealthIModStrengthMin("fLowHealthIModStrengthMin:Display", 0.8f);
SettingT<INISettingCollection> fLowHealthIModStrengthMax("fLowHealthIModStrengthMax:Display", 1.5f);

}  // namespace

void PlayerCharacter::ClearLowHealthIMod() {
    pLowHealthIMod = nullptr;
}

BSPointerHandle<Actor> PlayerCharacter::GetAutoAimActorSimple() const {
    return hAutoAimActor.QValue();
}

void PlayerCharacter::UpdateLowHealthIMod(float afHealthPct) {
    bool btemp = bLowHealthIModEnabled.Bool() && afHealthPct <= fPlayerHealthHeartbeatSlow.Float();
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

void PlayerCharacter::ExpireAIControlTimer() {
    fAiControlTimer = static_cast<float>(UINT_MAX);
}

void PlayerCharacter::DoReparentWeapon(const TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, GetBiped(false));
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, GetBiped(true));
}

bool PlayerCharacter::ShouldHandleEquipNow() const {
    return Actor::ShouldHandleEquipNow() && !UI::QInstance().QMenuMode();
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

BSEventNotifyControl PlayerCharacter::ProcessEvent(const OtherEventEnabledEvent &arEvent, BSTEventSource<OtherEventEnabledEvent> *) {
    const bool brunningEnabled = (arEvent.QOtherEventFlag() & OtherInputEvents::OEF_RUNNING) ? true : false;
    if (brunningEnabled && !((arEvent.QOldOtherEventFlag() & OtherInputEvents::OEF_RUNNING) ? true : false))
        ForceUpdateCachedMovementType();
    return Continue;
}

namespace {

BSReadWriteLock CrimeGoldMapLock;

}  // namespace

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
    if (apFaction) {
        int icurrentvalue = GetStolenItemValueNoCrime(apFaction);
        icurrentvalue += aiValue;
        SetStolenItemValueNoCrime(apFaction, icurrentvalue);
    }
}

void PlayerCharacter::ModStolenItemValueCrime(TESFaction *apFaction, int aiValue) {
    if (apFaction) {
        int icurrentvalue = GetStolenItemValueCrime(apFaction);
        icurrentvalue += aiValue;
        SetStolenItemValueCrime(apFaction, icurrentvalue);
    }
}

void PlayerCharacter::ClearPrison() {
    if (pCurrentPrisonFaction) {
        pCurrentPrisonFaction->SetPCAnEnemy(false, false);
        iJailSentence = 0;
        ClearAllCrimeGold(pCurrentPrisonFaction);
        pCurrentPrisonFaction = nullptr;
        pCurrentProcess->SetEndAlarm(false);
    }
    bGoToJailQueued = false;
}

void PlayerCharacter::RemoveItemsInJail(bool abOnlyStolen) {}

void PlayerCharacter::SetLightPointer(BSLight *apLight, bool abFirstPerson) {
    if (abFirstPerson)
        sp1stPersonLight = apLight;
    else
        sp3rdPersonLight = apLight;
}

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

float PlayerCharacter::GetEyeHeading() const {
    return Is3rdPersonVisible() ? Actor::GetEyeHeading() : GetHeading();
}

void PlayerCharacter::GetEyeAngles(float &arfEyeHeading, float &arfEyeLooking) const {
    if (Is3rdPersonVisible()) {
        Actor::GetEyeAngles(arfEyeHeading, arfEyeLooking);
    } else {
        arfEyeHeading = GetHeading();
        arfEyeLooking = GetLooking();
    }
}

const BSFixedString &PlayerCharacter::GetResponseString() const {
    return FixedStrings::strPlayerResponse;
}

void PlayerCharacter::DoGetEulerAngles(NiPoint3 &arRetAngles) const {
    arRetAngles = GetAngleOnReference();
    arRetAngles.x = 0.0f;
}

unsigned int PlayerCharacter::CalculateDaysInJail(TESFaction *apFaction) {
    int ijailsentence = GetCrimeGoldValue(apFaction) / iCrimeDaysInPrisonMod.Int();
    BSClamp(ijailsentence, 1, iCrimeMaxNumberofDaysinJail.Int());
    return ijailsentence;
}

const Actor *PlayerCharacter::GetActorDoingPlayerCommand() const {
    ActorPtr spactor(hActorDoingPlayerCommand);
    return spactor;
}

Actor *PlayerCharacter::GetActorDoingPlayerCommand() {
    ActorPtr spactor(hActorDoingPlayerCommand);
    return spactor;
}

bool PlayerCharacter::SetWeaponState(WEAPON_STATE aeState) {
    const bool retVal = ActorState::SetWeaponState(aeState);
    SendHUDMessage::OnPlayerSetWeaponState();
    return retVal;
}

namespace {

BSSpinLock MapMarkerLock;

}  // namespace

void PlayerCharacter::ClearMapMarkerArray() {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(MapMarkerLock);
    CurrentMapMarkers.Clear(true);
}

void PlayerCharacter::GetMapMarkerArray(BSScrapArray<BSPointerHandle<TESObjectREFR> > &arMarkers) const {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(MapMarkerLock);
    CurrentMapMarkers.CopyTo(arMarkers);
}

FindReplacementSlotFunctor::FindReplacementSlotFunctor() : uiReplacementIndex(0xFFFFFFFF), fMaxAge(-1.0f) {}

unsigned int FindReplacementSlotFunctor::QReplacementIndex() const {
    return uiReplacementIndex;
}

void PlayerCharacter::SetCurrentAmmoCount(unsigned int auiCount, BGSEquipIndex aEquipIndex) {
    Actor::SetCurrentAmmoCount(aEquipIndex, auiCount);
}

void PlayerCharacter::SetTelekinesis(float afTelekinesisValue) {
    if (afTelekinesisValue > 0.0f) {
        fTelekinesisDistance = fMagicTelekinesisBaseDistance.Float();
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_TELEKINESIS_DISTANCE, this, &fTelekinesisDistance);
        fTelekinesisDistance *= fMagicUnitsPerFoot.Float();
    } else {
        fTelekinesisDistance = 0.0f;
    }
}

Actor *PlayerCharacter::GetAssumedIdentity() const {
    ActorPtr spactor(hAssumedIdentity);
    return spactor;
}

bool PlayerCharacter::GetIsPlayerOwner() const {
    return true;
}

BSSpinLock CurrentSayOnceInfosMapLock;

void PlayerCharacter::AddRumorInfo(TESTopicInfo *apInfo) {
    if (apInfo)
        RumorTopicInfoList.Add(apInfo->GetFormID());
}

void PlayerCharacter::ClearRumorInfos() {
    RumorTopicInfoList.Clear();
}

bool PlayerCharacter::HasRumorInfo(TESTopicInfo *apInfo) const {
    return apInfo && IsInArray(RumorTopicInfoList, apInfo->GetFormID());
}

SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
SettingT<INISettingCollection> fMaxCommandTravelShiftMult("fMaxCommandTravelShiftMult:Pathing", 1.5f);

void PlayerCharacter::RefreshMagicForUI() {
    if (UI::QInstance().QMenuMode() && !IsSleepingorResting() && !UI::QInstance().GetMenuOpen(InterfaceStrings::QConsole()))
        UpdateTarget(0.0f);
}

void PlayerCharacter::SetAIControlledPackage(bool abTF) {
    if (abTF) {
        QMovementControllerNPC()->SetAIDriven();
        StopSprinting();
        PlayerControls::QInstance().ClearAutoMove();
    } else {
        ReenableInputForPlayer();
        QMovementControllerNPC()->SetControlsDriven();
    }
    bAiControlledPackage = abTF;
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

void PlayerCharacter::SetReportCrime(bool abVal) {
    bCrimeReporting = abVal;
}

void PlayerCharacter::SetLightTarget(Actor *apTarget) {
    hLightTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apTarget);
}

SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);

bool PlayerCharacter::CanSaveOnPause() {
    return !IsInCombat() && GetHealthPercentage() > fPlayerHealthSaveOnPauseLimit.Float();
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

BSEventNotifyControl PlayerCharacter::ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent &, BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> *) {
    float fmaxCritCount = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_COUNT, pPlayer, &fmaxCritCount);
    uiMaxVATSCriticalCount = FloatToInt(fmaxCritCount);
    PerkUtilities::PreloadGrenadeTrajectory();
    return Continue;
}

bool PlayerCharacter::AllowHitEffects(const ActiveEffect &arEffect) {
    bool bresult = true;
    Actor *ptarget = arEffect.QTarget()->GetTargetAsActor();
    if (ptarget && ptarget->QIsPlayer() && UI::QInstance().QMenuMode() && iDeferredHitEffectCount >= 0) {
        bresult = iDeferredHitEffectCount == 0;
        ++iDeferredHitEffectCount;
    }
    return bresult;
}

void PlayerCharacter::StartPowerAttackCoolDown() {
    fPowerAttackTimer = fPowerAttackCoolDownTime.Float();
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

void PlayerCharacter::ToggleControllerSprint() {
    bSprintToggled = !bSprintToggled;
}

void PlayerCharacter::EffectRemoved(ActiveEffect *apEffect) {
    Actor::EffectRemoved(apEffect);
    PlayerActiveEffectChanged::Notify(apEffect, PlayerActiveEffectChanged::REMOVED);
}

void PlayerCharacter::EffectActiveStatusChanged(ActiveEffect *apEffect) {
    MagicTarget::EffectActiveStatusChanged(apEffect);
    PlayerActiveEffectChanged::Notify(apEffect, PlayerActiveEffectChanged::ACTIVE_STATUS_CHANGED);
}

void PlayerCharacter::RequestQueueDoorAutosave() {
    if (bSaveOnTravel.Bool() && GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL)
        bDoorAutosaveQueued = true;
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
    return Is3rdPersonVisible() && GetCharController() && GetCharController()->GetState() == hknpCharacterState::HK_CHARACTER_ON_GROUND;
}

bool PlayerCharacter::IsInCombatStance() const {
    return GetWeaponMagicDrawn();
}

bool PlayerCharacter::DampenRotationInput() const {
    return Is3rdPersonVisible() && UseScreenSpaceMovement() && !ShouldPivotToFaceCamera();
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
    return UseScreenSpaceMovement() && Is3rdPersonVisible();
}

float PlayerCharacter::GetNormalizedAngleAccelerationMultiplier() const {
    return GetNormalizedAngleAcceleration();
}

bool PlayerCharacter::IsInThirdPerson() const {
    return Is3rdPersonVisible();
}

void PlayerCharacter::TogglePipboyLight() {
    UIUtils::PlayMenuSound(IsPipboyLightOn() ? "UIPipBoyLightOff" : "UIPipBoyLightOn");
    ShowPipboyLight(!IsPipboyLightOn(), false);
    BSInputDeviceManager::QInstance().SetInputDeviceLightState(DEVICE_LIGHT_STATE_PIPBOY_LIGHT, IsPipboyLightOn());
}

bool PlayerCharacter::IsPipboyLightOn() const {
    return spPipboyLight != nullptr;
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

bool PlayerCharacter::IsHolotapePlaying(BGSNote *apHolotape) const {
    if (!apHolotape)
        apHolotape = pCurrHolotape;
    return apHolotape && apHolotape->GetNoteScene() && apHolotape->GetNoteScene()->QSceneActive() && !apHolotape->GetNoteScene()->QQueueSceneInactive();
}

void PlayerCharacter::EnableRadio(bool abEnable) {
    if (!abEnable) {
        if (RadioManager::QPlayerRadioEnabled()) {
            RadioManager::EnablePlayerRadio(false, true);
            bDisabledRadio = true;
        }
    } else {
        if (bDisabledRadio)
            RadioManager::EnablePlayerRadio(abEnable, true);
        bDisabledRadio = false;
    }
}

void PlayerCharacter::StartHolotapeSoundfile(BGSSoundDescriptorForm &apSound, const BGSSoundOutput *apOutputModel,
    const BGSSoundCategory *apCategory) {
    BSAudioManager::QInstance().GetSoundHandle(soundHand, *(&apSound ? &apSound : 0), 0.0f, 16, 0);
    soundHand.SetOutputModel(apOutputModel ? apOutputModel : 0);
    soundHand.SetSoundCategory(apCategory ? apCategory : 0, 1000);
    soundHand.Play();
}

StatInventoryVisitor::StatInventoryVisitor() {}

void PlayerCharacter::SetStimpakTarget(const ActorValueInfo *apInfo) {
    if (!apInfo || apInfo->QType() != ActorValue::CONDITION)
        pStimpakTarget = nullptr;
    else
        pStimpakTarget = apInfo;
}

bool PlayerCharacter::IsReadyForAttach(const IO_TASK_PRIORITY &arePriority) const {
    return Actor::IsReadyForAttach(arePriority) && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(*this, PipboyAnimSubGraph, arePriority);
}

void PlayerCharacter::SetVATSCriticalCharge(float afCharge) {
    fVATSCriticalCharge = BSLimit(afCharge, 0.0f, fVATSCriticalChargeLimit.Float());
}

void PlayerCharacter::SetVATSCriticalCount(const unsigned int auiCriticalCount) {
    uiVATSCriticalCount = auiCriticalCount;
}

void PlayerCharacter::SetBlendingOutFirstPersonRotationOffset(bool abEnable) {
    if (!IsOnMount()) {
        if (!bBlendOutFirstPersonOffset && !abEnable) {
            bBlendOutFirstPersonOffset = true;
            bBlendInFirstPersonRotation = true;
        } else {
            bBlendOutFirstPersonOffset = abEnable;
        }
    }
    fTimeBlendingOutFirstPersonOffset = 0.0f;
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
    return Is3rdPersonVisible() ? Actor::GetCurrentEyeLevel() : Main::WorldRootCamera()->GetWorldTranslate().z - GetLocationOnReference().z;
}

void PlayerCharacter::RemovePlayerLights() {
    PlayerLights.Clear(true);
}

void PlayerCharacter::CopyTintingDataFrom(const BGSCharacterTint::Entries &arEntries) {
    pTintingData->CopyFrom(arEntries);
}

void PlayerCharacter::FreeTintingData() {
    pTintingData->Clear();
}

void PlayerCharacter::SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor) {
    if (pCharGenRace) {
        const BGSCharacterTint::Template::Groups *pgroups = pCharGenRace->GetTintingTemplate(GetSex());
        if (pgroups)
            pTintingData->SetEntryData(*pgroups, ausID, afValue, auiColor);
    }
}

TESTopicInfo *PlayerCharacter::GetChallengeTestInfo() const {
    return TestChallangeInfoID ? static_cast<TESTopicInfo *>(TESForm::GetFormByNumericID(TestChallangeInfoID)) : nullptr;
}

void PlayerCharacter::SetChallengeTestInfo(TESTopicInfo *apInfo) {
    if (apInfo)
        TestChallangeInfoID = apInfo->GetFormID();
    else
        TestChallangeInfoID = 0;
    bSpeechChallengeReward = false;
}

void PlayerCharacter::SetOnElevator(bool abFlag) {
    bOnElevator = abFlag;
    ProcessLists::QInstance().UpdateFollowersPackages();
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

PlayerCharacter::ScopedInventoryChangeMessageContext::ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio)
    : SuppressMessages(aSuppressMessages), SuppressAudio(aSuppressAudio) {
    if (SuppressMessages)
        ++SuppressMessageCounter;
    if (SuppressAudio)
        ++SuppressAudioCounter;
}

PlayerCharacter::ScopedInventoryChangeMessageContext::~ScopedInventoryChangeMessageContext() {
    if (SuppressAudio)
        --SuppressAudioCounter;
    if (SuppressMessages)
        --SuppressMessageCounter;
}

bool PlayerCharacter::ScopedInventoryChangeMessageContext::IsMessageSuppressed() {
    return SuppressMessageCounter != 0;
}

bool PlayerCharacter::ScopedInventoryChangeMessageContext::IsAudioSuppressed() {
    return SuppressAudioCounter != 0;
}

namespace PerkUtilities {

BSTHashMap<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<VatsEffectTarget> > HighlightedObjectMap;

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

BSPointerHandle<TESObjectREFR> hGrenadeTrajectory(BSUntypedPointerHandle<>::hNull);
BGSEquipIndex GrenadeEquipIndex(BGSEquipIndex::INVALID);
NiPointer<ShaderReferenceEffect> spGrenadeTrajectoryEffect;
NiPointer<QueuedFile> spGrenadeTrajectoryPreload;
const BSFixedString GrenadeTrajectoryNameC("GrenadeTrajectory");

void ClearGrenadeTrajectoryPreload() {
    spGrenadeTrajectoryPreload = 0;
}

}  // namespace PerkUtilities

void PlayerCharacter::SetCurrentCommandTarget(TESObjectREFR *apTarget) {
    pCommandTarget = apTarget;
    if (apTarget)
        eCurrentCommand = EvaluateForCommandType(GetActorDoingPlayerCommand(), apTarget);
}

DifficultyLevel PlayerCharacter::GetDifficultyLevel() const {
    return ConstrainDifficultyLevel(static_cast<DifficultyLevel>(iDifficultySetting_G.Int()));
}

void PlayerCharacter::StoreGameDifficulty(const DifficultyLevel aDifficulty) {
    int level = ConstrainDifficultyLevel(aDifficulty);
    iDifficultySetting_G.IntR() = level;
    MiscStatManager::SetVal(TESTrackedEvents::strGameDifficulty, level + 1);
}

DifficultyLevel PlayerCharacter::ConstrainDifficultyLevel(DifficultyLevel aDifficulty) const {
    int level = BSLimit<int>(aDifficulty, DIFFICULTY_VERY_EASY, DIFFICULTY_TRUE_SURVIVAL);
    if (level >= DIFFICULTY_SURVIVAL)
        level = bStroud.Bool() ? DIFFICULTY_TRUE_SURVIVAL : DIFFICULTY_SURVIVAL;
    return static_cast<DifficultyLevel>(level);
}

void PlayerCharacter::OnMiscStatsLoaded() {
    LoadGameDifficultyLevel();
}

void PlayerCharacter::OnLoadGameCompleted() {
    UpdateHardcoreSettingsFormList();
}

namespace SpellExpiredFeedback {

BSTSmallArray<MagicItem *, 4> DataA;
BSReadWriteLock RWLock;

void Request(MagicItem *apSpell) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RWLock);
    if (apSpell)
        AddUnique(DataA, apSpell);
}

void Process() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RWLock);
    DataA.ConditionalRemove([](MagicItem *apSpell, bool &abRemove) -> BSContainer::ForEachResult {
        if (!pPlayer->IsSpellTarget(apSpell)) {
            UIUtils::PlayMenuSound("UIHealthChemsWearOff");
            BSString strmsg;
            const char *peffectName = TESFullName::GetFullName(apSpell);
            strmsg.SPrintF(sChemsWornOff.String(), !BSstrempty(peffectName) ? peffectName : sMiscUnknownEffect.String());
            SendHUDMessage::ShowHUDMessage(strmsg.QString(), nullptr, true, true);
            abRemove = true;
        }
        return BSContainer::Continue;
    });
}

void Clear() {
    DataA.Clear(true);
}

}  // namespace SpellExpiredFeedback

void PlayerCharacter::RequestSpellExpiredFeedback(MagicItem *apSpell) {
    SpellExpiredFeedback::Request(apSpell);
}

void PlayerCharacter::ProcessSpellExpiredFeedback() {
    SpellExpiredFeedback::Process();
}
