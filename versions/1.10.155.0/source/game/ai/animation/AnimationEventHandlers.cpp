#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bscoremath.inl"
#include "bscore/memorycontexttracker.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/usereventdefines.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharactercontrollerdefs.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/animationeventhandlers.local.h"
#include "game/ai/animation/animationobjects.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/vats.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/ai/tesactiondata.h"
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/menus/genericmenu.h"
#include "game/interface/menus/sitwaitmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/magic/magiccaster.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/extradata/extradatalist.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobjectanio.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectcell.h"

namespace ActorSounds { void PauseAwakeSound(Actor &); }
namespace ActorSounds { void ResumeAwakeSound(Actor &); }
namespace BSAnimationGraphEventUtils { const BSFixedString &QStateEnterPayload(); }
namespace BSAnimationGraphEventUtils { const BSFixedString &QStateExitPayload(); }
typedef BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> AnimationHandlerFactory;
namespace WeaponHandlerHelper { void WeaponDrawHandler(Actor &arActor); }
namespace WeaponHandlerHelper { void WeaponSheatheHandler(Actor &arActor); }
namespace BGSAudio { void PlayOneShot(const BGSSoundDescriptorForm *apDescriptor, const unsigned int aiOtherFlags, const NiPoint3 *apPosition, NiAVObject *apToFollow); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace PowerArmor { BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor &arWearer); }
namespace PowerArmor { BGSKeyword *GetFurnitureKeyword(); }
namespace PowerArmor { void SwitchToPowerArmor(Actor &arWearer, TESObjectREFR *apArmorFurniture, bool abFromFurnitureEnter); }
extern NiPointer<PlayerCharacter> pPlayer;
extern BGSDefaultObject FurnitureAllowPerspectiveSwitchAfterSitting_DO;
namespace PowerArmor { void FinalizePowerArmorExit(Actor &arWearer); }
namespace InterfaceStrings { const BSFixedString &QPipboyOpeningSequenceMenu(); }
namespace UIUtils { void ShowCraftingMenu(TESObjectREFR *apFurniture); }
namespace ActorUtils { Actor *GetSynchronizedAnimationPartner(Actor &arActor); }
namespace bhkUtilFunctions { bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *apObject); }
static const float fConstraintTargetDynamicMassScaleInv = 1.0f / 0.0001f;
extern SettingT<GameSettingCollection> sDragonCrashEffectModel;
namespace TESObjectREFR_Events { void SendPickNewIdleEvent(const NiPointer<TESObjectREFR> &aspActor); }
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);
#undef BS_FILE
#define BS_FILE "AI\\Animation\\AnimationEventHandlers.cpp"
namespace TESHavokUtilities { bool NotifyReferenceOfDynamicMovement(const TESObjectREFR &arRefr, const bool abEnable); }
namespace InteractionUtils { const BGSKeyword *GetStayInFurnitureOnDeathKeyword(); }
namespace TESObjectREFR_Events { void SendOnPlayerSwimming(); }
extern BGSSaveLoadGame *pSaveLoadGame;
namespace TESObjectREFRSync { bool Add(TESObjectREFR *apTarget, TESObjectREFR *apSource, NiAVObject *apSourceObject, const NiTransform &arOffset, bool abSyncWithRigidBody); }
namespace TESObjectREFRSync { void Remove(TESObjectREFR *apRef); }
extern SettingT<GameSettingCollection> fJumpHeightMin;
extern SettingT<GameSettingCollection> fJumpSwimmingMult;
namespace NVFlex { void SpawnDebrisFromCreature(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, Actor &arActor, BGSEquipIndex aEquipIndex); }
namespace AnimationSystemUtils { BGSAction *GetDefaultObjectForActionInitializeToBaseState(); }
namespace AnimationSystemUtils { BGSAction *GetDefaultObjectForActionIdleFlavor(); }
namespace BGSAnimationSystemUtils { bool RunActionOnActor(Actor &arActor, TESActionData &arActionData, const bool abAllowActiveButReleasedRoots); }
namespace AttachReference { void SendEvent(AttachReference::Event &arEvent); }
extern BGSDefaultObject DogmeatCanNotCarryKeyword;
namespace ActorUtils { bool HasStimpaks(const TESObjectREFR &arActor); }
extern BGSDefaultObject StimpakObject;
extern BGSDefaultObject StealthBoyObject;
namespace ActorSounds { void FadeAwakeSound(Actor &arActor, float afVolume, unsigned short auiFadeMS); }
namespace ActorSounds { void StopAwakeSound(Actor &arActor); }
extern SettingT<INISettingCollection> fKnockdownTargetMagnitude;

SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);

namespace {

const BSFixedString FlavorIdleFilterIndexStrSC("iFlavorIdleFilterIndex");

}  // namespace

namespace AnimationEventHandlers {

void InitSDM() {
    static AutoRegisterCreator<WeaponSwingHandler, AnimationHandlerFactory> registerWeaponSwingHandler(BSFixedString("WeaponSwingHandler"));
    static AutoRegisterCreator<AttackWinStartHandler, AnimationHandlerFactory> registerAttackWinStartHandler(BSFixedString("AttackWinStartHandler"));
    static AutoRegisterCreator<AttackWinEndHandler, AnimationHandlerFactory> registerAttackWinEndHandler(BSFixedString("AttackWinEndHandler"));
    static AutoRegisterCreator<AttackStopHandler, AnimationHandlerFactory> registerAttackStopHandler(BSFixedString("AttackStopHandler"));
    static AutoRegisterCreator<RecoilStopHandler, AnimationHandlerFactory> registerRecoilStopHandler(BSFixedString("RecoilStopHandler"));
    static AutoRegisterCreator<LeftHandSpellFireHandler, AnimationHandlerFactory> registerLeftHandSpellFireHandler(BSFixedString("LeftHandSpellFireHandler"));
    static AutoRegisterCreator<RightHandSpellFireHandler, AnimationHandlerFactory> registerRightHandSpellFireHandler(BSFixedString("RightHandSpellFireHandler"));
    static AutoRegisterCreator<VoiceSpellFireHandler, AnimationHandlerFactory> registerVoiceSpellFireHandler(BSFixedString("VoiceSpellFireHandler"));
    static AutoRegisterCreator<LeftHandSpellCastHandler, AnimationHandlerFactory> registerLeftHandSpellCastHandler(BSFixedString("LeftHandSpellCastHandler"));
    static AutoRegisterCreator<RightHandSpellCastHandler, AnimationHandlerFactory> registerRightHandSpellCastHandler(BSFixedString("RightHandSpellCastHandler"));
    static AutoRegisterCreator<VoiceSpellCastHandler, AnimationHandlerFactory> registerVoiceSpellCastHandler(BSFixedString("VoiceSpellCastHandler"));
    static AutoRegisterCreator<WeaponBeginDrawHandler, AnimationHandlerFactory> registerWeaponBeginDrawHandler(BSFixedString("WeaponBeginDrawHandler"));
    static AutoRegisterCreator<WeaponBeginSheatheHandler, AnimationHandlerFactory> registerWeaponBeginSheatheHandler(BSFixedString("WeaponBeginSheatheHandler"));
    static AutoRegisterCreator<WeaponDrawHandler, AnimationHandlerFactory> registerWeaponDrawHandler(BSFixedString("WeaponDrawHandler"));
    static AutoRegisterCreator<WeaponSheatheHandler, AnimationHandlerFactory> registerWeaponSheatheHandler(BSFixedString("WeaponSheatheHandler"));
    static AutoRegisterCreator<CameraOverrideStartHandler, AnimationHandlerFactory> registerCameraOverrideStartHandler(BSFixedString("CameraOverrideStartHandler"));
    static AutoRegisterCreator<CameraOverrideStopHandler, AnimationHandlerFactory> registerCameraOverrideStopHandler(BSFixedString("CameraOverrideStopHandler"));
    static AutoRegisterCreator<HitFrameHandler, AnimationHandlerFactory> registerHitFrameHandler(BSFixedString("HitFrameHandler"));
    static AutoRegisterCreator<AnticipateAttackHandler, AnimationHandlerFactory> registerAnticipateAttackHandler(BSFixedString("AnticipateAttackHandler"));
    static AutoRegisterCreator<StaggeredStopHandler, AnimationHandlerFactory> registerStaggeredStopHandler(BSFixedString("StaggeredStopHandler"));
    static AutoRegisterCreator<ChairEnterHandler, AnimationHandlerFactory> registerChairEnterHandler(BSFixedString("ChairEnterHandler"));
    static AutoRegisterCreator<BedEnterHandler, AnimationHandlerFactory> registerBedEnterHandler(BSFixedString("BedEnterHandler"));
    static AutoRegisterCreator<ChairFurnitureExitHandler, AnimationHandlerFactory> registerChairFurnitureExitHandler(BSFixedString("ChairFurnitureExitHandler"));
    static AutoRegisterCreator<BedFurnitureExitHandler, AnimationHandlerFactory> registerBedFurnitureExitHandler(BSFixedString("BedFurnitureExitHandler"));
    static AutoRegisterCreator<PlayerChairEnterHandler, AnimationHandlerFactory> registerPlayerChairEnterHandler(BSFixedString("PlayerChairEnterHandler"));
    static AutoRegisterCreator<PlayerTerminalEnterHandler, AnimationHandlerFactory> registerPlayerTerminalEnterHandler(BSFixedString("PlayerTerminalEnterHandler"));
    static AutoRegisterCreator<PlayerBedEnterHandler, AnimationHandlerFactory> registerPlayerBedEnterHandler(BSFixedString("PlayerBedEnterHandler"));
    static AutoRegisterCreator<PlayerFurnitureExitHandler, AnimationHandlerFactory> registerPlayerFurnitureExitHandler(BSFixedString("PlayerFurnitureExitHandler"));
    static AutoRegisterCreator<KillActorHandler, AnimationHandlerFactory> registerKillActorHandler(BSFixedString("KillActorHandler"));
    static AutoRegisterCreator<FlightTakeOffHandler, AnimationHandlerFactory> registerFlightTakeOffHandler(BSFixedString("FlightTakeOffHandler"));
    static AutoRegisterCreator<FlightCruisingHandler, AnimationHandlerFactory> registerFlightCruisingHandler(BSFixedString("FlightCruisingHandler"));
    static AutoRegisterCreator<FlightHoveringHandler, AnimationHandlerFactory> registerFlightHoveringHandler(BSFixedString("FlightHoveringHandler"));
    static AutoRegisterCreator<FlightLandingHandler, AnimationHandlerFactory> registerFlightLandingHandler(BSFixedString("FlightLandingHandler"));
    static AutoRegisterCreator<FlightPerchingHandler, AnimationHandlerFactory> registerFlightPerchingHandler(BSFixedString("FlightPerchingHandler"));
    static AutoRegisterCreator<FlightLandHandler, AnimationHandlerFactory> registerFlightLandHandler(BSFixedString("FlightLandHandler"));
    static AutoRegisterCreator<FlightLandEndHandler, AnimationHandlerFactory> registerFlightLandEndHandler(BSFixedString("FlightLandEndHandler"));
    static AutoRegisterCreator<FlightActionHandler, AnimationHandlerFactory> registerFlightActionHandler(BSFixedString("FlightActionHandler"));
    static AutoRegisterCreator<FlightActionEntryEndHandler, AnimationHandlerFactory> registerFlightActionEntryEndHandler(BSFixedString("FlightActionEntryEndHandler"));
    static AutoRegisterCreator<FlightActionEndHandler, AnimationHandlerFactory> registerFlightActionEndHandler(BSFixedString("FlightActionEndHandler"));
    static AutoRegisterCreator<FlightActionGrabHandler, AnimationHandlerFactory> registerFlightActionGrabHandler(BSFixedString("FlightActionGrabHandler"));
    static AutoRegisterCreator<FlightActionReleaseHandler, AnimationHandlerFactory> registerFlightActionReleaseHandler(BSFixedString("FlightActionReleaseHandler"));
    static AutoRegisterCreator<FlightCrashLandStartHandler, AnimationHandlerFactory> registerFlightCrashLandStartHandler(BSFixedString("FlightCrashLandStartHandler"));
    static AutoRegisterCreator<HeadTrackingOnHandler, AnimationHandlerFactory> registerHeadTrackingOnHandler(BSFixedString("HeadTrackingOnHandler"));
    static AutoRegisterCreator<HeadTrackingOffHandler, AnimationHandlerFactory> registerHeadTrackingOffHandler(BSFixedString("HeadTrackingOffHandler"));
    static AutoRegisterCreator<BowDrawnHandler, AnimationHandlerFactory> registerBowDrawnHandler(BSFixedString("BowDrawnHandler"));
    static AutoRegisterCreator<BowReleaseHandler, AnimationHandlerFactory> registerBowReleaseHandler(BSFixedString("BowReleaseHandler"));
    static AutoRegisterCreator<ArrowAttachHandler, AnimationHandlerFactory> registerArrowAttachHandler(BSFixedString("arrowAttachHandler"));
    static AutoRegisterCreator<ArrowDetachHandler, AnimationHandlerFactory> registerArrowDetachHandler(BSFixedString("arrowDetachHandler"));
    static AutoRegisterCreator<BowZoomStartHandler, AnimationHandlerFactory> registerBowZoomStartHandler(BSFixedString("BowZoomStartHandler"));
    static AutoRegisterCreator<BowZoomStopHandler, AnimationHandlerFactory> registerBowZoomStopHandler(BSFixedString("BowZoomStopHandler"));
    static AutoRegisterCreator<InterruptCastHandler, AnimationHandlerFactory> registerInterruptCastHandler(BSFixedString("InterruptCastHandler"));
    static AutoRegisterCreator<EndSummonAnimationHandler, AnimationHandlerFactory> registerEndSummonAnimationHandler(BSFixedString("EndSummonAnimationHandler"));
    static AutoRegisterCreator<PickNewIdleHandler, AnimationHandlerFactory> registerPickNewIdleHandler(BSFixedString("PickNewIdleHandler"));
    static AutoRegisterCreator<DeathStopHandler, AnimationHandlerFactory> registerDeathStopHandler(BSFixedString("DeathStopHandler"));
    static AutoRegisterCreator<ActionActivateDoneHandler, AnimationHandlerFactory> registerActionActivateDoneHandler(BSFixedString("ActionActivateDoneHandler"));
    static AutoRegisterCreator<StopMountCameraHandler, AnimationHandlerFactory> registerStopMountCameraHandler(BSFixedString("StopHorseCameraHandler"));
    static AutoRegisterCreator<KillMoveStartHandler, AnimationHandlerFactory> registerKillMoveStartHandler(BSFixedString("KillMoveStartHandler"));
    static AutoRegisterCreator<KillMoveEndHandler, AnimationHandlerFactory> registerKillMoveEndHandler(BSFixedString("KillMoveEndHandler"));
    static AutoRegisterCreator<PairedStopHandler, AnimationHandlerFactory> registerPairedStopHandler(BSFixedString("PairedStopHandler"));
    static AutoRegisterCreator<CameraShakeHandler, AnimationHandlerFactory> registerCameraShakeHandler(BSFixedString("CameraShakeHandler"));
    static AutoRegisterCreator<DeathEmoteHandler, AnimationHandlerFactory> registerDeathEmoteHandler(BSFixedString("DeathEmoteHandler"));
    static AutoRegisterCreator<MotionDrivenHandler, AnimationHandlerFactory> registerMotionDrivenHandler(BSFixedString("MotionDrivenHandler"));
    static AutoRegisterCreator<AnimationDrivenHandler, AnimationHandlerFactory> registerAnimationDrivenHandler(BSFixedString("AnimationDrivenHandler"));
    static AutoRegisterCreator<AllowRotationHandler, AnimationHandlerFactory> registerAllowRotationHandler(BSFixedString("AllowRotationHandler"));
    static AutoRegisterCreator<AddRagdollHandler, AnimationHandlerFactory> registerAddRagdollHandler(BSFixedString("AddRagdollHandler"));
    static AutoRegisterCreator<RemoveRagdollHandler, AnimationHandlerFactory> registerRemRagdollHandler(BSFixedString("RemoveRagdollHandler"));
    static AutoRegisterCreator<RagdollStartHandler, AnimationHandlerFactory> registerRemCharConHandler(BSFixedString("RemoveCharacterControllerHandler"));
    static AutoRegisterCreator<GetUpStartHandler, AnimationHandlerFactory> registerGetUpStartHandler(BSFixedString("GetUpStartHandler"));
    static AutoRegisterCreator<GetUpEndHandler, AnimationHandlerFactory> registerGetUpEndHandler(BSFixedString("GetUpEndHandler"));
    static AutoRegisterCreator<RagdollAndGetUpHandler, AnimationHandlerFactory> registerRagdollAndGetUpHandler(BSFixedString("RagdollAndGetUpHandler"));
    static AutoRegisterCreator<MountDismountEndHandler, AnimationHandlerFactory> registerMountDismountEndHandler(BSFixedString("MountDismountEndHandler"));
    static AutoRegisterCreator<EnableCharacterBumperHandler, AnimationHandlerFactory> registerEnableCharacterBumperHandler(BSFixedString("EnableCharacterBumperHandler"));
    static AutoRegisterCreator<DisableCharacterBumperHandler, AnimationHandlerFactory> registerDisableCharacterBumperHandler(BSFixedString("DisableCharacterBumperHandler"));
    static AutoRegisterCreator<EnableCollisionHandler, AnimationHandlerFactory> registerEnableCollisionHandler(BSFixedString("EnableCollisionHandler"));
    static AutoRegisterCreator<DisableCollisionHandler, AnimationHandlerFactory> registerDisableCollisionHandler(BSFixedString("DisableCollisionHandler"));
    static AutoRegisterCreator<StartFloatingHandler, AnimationHandlerFactory> registerStartFloatingHandler(BSFixedString("StartFloatingHandler"));
    static AutoRegisterCreator<StopFloatingHandler, AnimationHandlerFactory> registerStopFloatingHandler(BSFixedString("StopFloatingHandler"));
    static AutoRegisterCreator<AnimationObjectLoadHandler, AnimationHandlerFactory> registerAnimationObjectLoadHandler(BSFixedString("AnimationObjectLoadHandler"));
    static AutoRegisterCreator<AnimationObjectDrawHandler, AnimationHandlerFactory> registerAnimationObjectDrawHandler(BSFixedString("AnimationObjectDrawHandler"));
    static AutoRegisterCreator<EnableCharacterPitchHandler, AnimationHandlerFactory> registerEnableCharacterPitchHandlerr(BSFixedString("EnableCharacterPitchHandler"));
    static AutoRegisterCreator<DisableCharacterPitchHandler, AnimationHandlerFactory> registerDisableCharacterPitchHandlerr(BSFixedString("DisableCharacterPitchHandler"));
    static AutoRegisterCreator<JumpAnimEventHandler, AnimationHandlerFactory> registerJumpHandler(BSFixedString("JumpAnimEventHandler"));
    static AutoRegisterCreator<IdleDialogueEnterHandler, AnimationHandlerFactory> registerIdleDialogueEnterHandler(BSFixedString("IdleDialogueEnterHandler"));
    static AutoRegisterCreator<IdleDialogueExitHandler, AnimationHandlerFactory> registerDialogueExitHandler(BSFixedString("IdleDialogueExitHandler"));
    static AutoRegisterCreator<AnimatedCameraStartHandler, AnimationHandlerFactory> registerAnimatedCameraStartHandler(BSFixedString("AnimatedCameraStartHandler"));
    static AutoRegisterCreator<AnimatedCameraDeltaStartHandler, AnimationHandlerFactory> registerAnimatedCameraDeltaStartHandler(BSFixedString("AnimatedCameraDeltaStartHandler"));
    static AutoRegisterCreator<AnimatedCameraEndHandler, AnimationHandlerFactory> registerAnimatedCameraEndHandler(BSFixedString("AnimatedCameraEndHandler"));
    static AutoRegisterCreator<NPCAttachHandler, AnimationHandlerFactory> registerNPCAttachHandler(BSFixedString("NPCAttachHandler"));
    static AutoRegisterCreator<NPCDetachHandler, AnimationHandlerFactory> registerNPCDetachHandler(BSFixedString("NPCDetachHandler"));
    static AutoRegisterCreator<PitchOverrideStartHandler, AnimationHandlerFactory> registerPitchOverrideStartHandler(BSFixedString("PitchOverrideStartHandler"));
    static AutoRegisterCreator<PitchOverrideEndHandler, AnimationHandlerFactory> registerPitchOverrideEndHandler(BSFixedString("PitchOverrideEndHandler"));
    static AutoRegisterCreator<ZeroPitchHandler, AnimationHandlerFactory> registerZeroPitchHandler(BSFixedString("ZeroPitchHandler"));
    static AutoRegisterCreator<WeaponFireHandler, AnimationHandlerFactory> weaponFireHandler(BSFixedString("WeaponFireHandler"));
    static AutoRegisterCreator<ReloadStateChangeHandler, AnimationHandlerFactory> reloadStateChangeHandler(BSFixedString("ReloadStateChangeHandler"));
    static AutoRegisterCreator<ReloadCompleteHandler, AnimationHandlerFactory> reloadCompleteHandler(BSFixedString("ReloadCompleteHandler"));
    static AutoRegisterCreator<SightedStateChangeHandler, AnimationHandlerFactory> sightedStateChangeHandler(BSFixedString("SightedStateChangeHandler"));
    static AutoRegisterCreator<PlayerSightedStateChangeHandler, AnimationHandlerFactory> PlayerSightedStateChangeHandler(BSFixedString("PlayerSightedStateChangeHandler"));
    static AutoRegisterCreator<AttackStateChangeHandler, AnimationHandlerFactory> attackStateChangeHandler(BSFixedString("AttackStateHandler"));
    static AutoRegisterCreator<AttackStateChangeHandler0, AnimationHandlerFactory> attackStateChangeHandler0(BSFixedString("AttackStateHandler0"));
    static AutoRegisterCreator<AttackStateChangeHandler1, AnimationHandlerFactory> attackStateChangeHandler1(BSFixedString("AttackStateHandler1"));
    static AutoRegisterCreator<AttackStateChangeHandler2, AnimationHandlerFactory> attackStateChangeHandler2(BSFixedString("AttackStateHandler2"));
    static AutoRegisterCreator<AttackStateChangeHandler3, AnimationHandlerFactory> attackStateChangeHandler3(BSFixedString("AttackStateHandler3"));
    static AutoRegisterCreator<AttackStateChangeHandler4, AnimationHandlerFactory> attackStateChangeHandler4(BSFixedString("AttackStateHandler4"));
    static AutoRegisterCreator<RelaxedStateChangeHandler, AnimationHandlerFactory> relaxedStateChangeHandler(BSFixedString("RelaxedStateChangeHandler"));
    static AutoRegisterCreator<AlertStateChangeHandler, AnimationHandlerFactory> alertStateChangeHandler(BSFixedString("AlertStateChangeHandler"));
    static AutoRegisterCreator<ReadyStateChangeHandler, AnimationHandlerFactory> readyStateChangeHandler(BSFixedString("ReadyStateChangeHandler"));
    static AutoRegisterCreator<GunDownStateChangeHandler, AnimationHandlerFactory> gunDownStateChangeHandler(BSFixedString("GunDownStateChangeHandler"));
    static AutoRegisterCreator<SneakStateChangeHandler, AnimationHandlerFactory> sneakStateChangeHandler(BSFixedString("SneakStateChangeHandler"));
    static AutoRegisterCreator<PlayerSneakStateChangeHandler, AnimationHandlerFactory> playerSneakStateChangeHandler(BSFixedString("PlayerSneakStateChangeHandler"));
    static AutoRegisterCreator<LoopingActivateHandler, AnimationHandlerFactory> registerLoopingActivateHandler(BSFixedString("LoopingActivateHandler"));
    static AutoRegisterCreator<ReevaluateGraphStateHandler, AnimationHandlerFactory> registerReevaluateGraphStateHandler(BSFixedString("ReevaluateGraphStateHandler"));
    static AutoRegisterCreator<UncullBoneHandler, AnimationHandlerFactory> registerUncullBoneHandler(BSFixedString("UncullBoneHandler"));
    static AutoRegisterCreator<CullFurnitureBoneHandler, AnimationHandlerFactory> registerCullFurnitureBoneHandler(BSFixedString("CullFurnitureBoneHandler"));
    static AutoRegisterCreator<UncullFurnitureBoneHandler, AnimationHandlerFactory> registerUncullFurnitureBoneHandler(BSFixedString("UncullFurnitureBoneHandler"));
    static AutoRegisterCreator<CullWeaponsHandler, AnimationHandlerFactory> registerCullWeaponsHandler(BSFixedString("CullWeaponsHandler"));
    static AutoRegisterCreator<UncullWeaponsHandler, AnimationHandlerFactory> registerUncullWeaponsHandler(BSFixedString("UncullWeaponsHandler"));
    static AutoRegisterCreator<HeadTrackingRotationOnHandler, AnimationHandlerFactory> registerHeadTrackingRotationOnHandler(BSFixedString("HeadTrackingRotationOnHandler"));
    static AutoRegisterCreator<HeadTrackingRotationOffHandler, AnimationHandlerFactory> registerHeadTrackingRotationOffHandler(BSFixedString("HeadTrackingRotationOffHandler"));
    static AutoRegisterCreator<IdleFlavorHandler, AnimationHandlerFactory> registerIdleFlavorHandler(BSFixedString("IdleFlavorHandler"));
    static AutoRegisterCreator<PerformActivationHandler, AnimationHandlerFactory> registerPerformActivationHandler(BSFixedString("PerformActivationHandler"));
    static AutoRegisterCreator<AttachReferenceHandler, AnimationHandlerFactory> registerAttachReferenceHandler(BSFixedString("AttachReferenceHandler"));
    static AutoRegisterCreator<PipboyBootSequenceHandler, AnimationHandlerFactory> registerPipboyBootSequenceHandler(BSFixedString("PipboyBootSequenceHandler"));
    static AutoRegisterCreator<HolotapeLoadedHandler, AnimationHandlerFactory> registerHolotapeLoadedHandler(BSFixedString("HolotapeLoadedHandler"));
    static AutoRegisterCreator<FaceEmotionalIdleHandler, AnimationHandlerFactory> registerFaceEmotionalIdleHandler(BSFixedString("FaceEmotionalIdleHandler"));
    static AutoRegisterCreator<UseStimpakHandler, AnimationHandlerFactory> registerUseStimpakHandler(BSFixedString("UseStimpakHandler"));
    static AutoRegisterCreator<UseStealthBoyHandler, AnimationHandlerFactory> registerUseStealthBoyHandler(BSFixedString("UseStealthBoyHandler"));
    static AutoRegisterCreator<AwakeSoundFadeHandler, AnimationHandlerFactory> registerAwakeSoundFadeHandler(BSFixedString("AwakeSoundFadeHandler"));
    static AutoRegisterCreator<AwakeSoundStopHandler, AnimationHandlerFactory> registerAwakeSoundStopHandler(BSFixedString("AwakeSoundStopHandler"));
    static AutoRegisterCreator<AwakeSoundPauseHandler, AnimationHandlerFactory> registerAwakeSoundPauseHandler(BSFixedString("AwakeSoundPauseHandler"));
    static AutoRegisterCreator<AwakeSoundResumeHandler, AnimationHandlerFactory> registerAwakeSoundResumeHandler(BSFixedString("AwakeSoundResumeHandler"));
    static AutoRegisterCreator<PairedAttackDialogueHandler, AnimationHandlerFactory> registerPairedAttackDialogueHandler(BSFixedString("PairedAttackDialogueHandler"));
    static AutoRegisterCreator<WeaponAttachHandler, AnimationHandlerFactory> registerWeaponAttachHandler(BSFixedString("WeaponAttachHandler"));
    static AutoRegisterCreator<WeaponDetachHandler, AnimationHandlerFactory> registerWeaponDetachHandler(BSFixedString("WeaponDetachHandler"));
    static AutoRegisterCreator<StartPCapVoiceHandler, AnimationHandlerFactory> registerStartPCapVoiceHandler(BSFixedString("StartPCapVoiceHandler"));
    static AutoRegisterCreator<EjectShellCasingHandler, AnimationHandlerFactory> registerEjectShellCasingHandler(BSFixedString("EjectShellCasingHandler"));
    static AutoRegisterCreator<SandManKillHandler, AnimationHandlerFactory> registerSandManKillHandler(BSFixedString("SandManKillHandler"));
    static AutoRegisterCreator<KnockdownHandler, AnimationHandlerFactory> registerKnockdownHandler(BSFixedString("KnockdownHandler"));
    static AutoRegisterCreator<KnockdownTargetHandler, AnimationHandlerFactory> registerKnockdownTargetHandler(BSFixedString("KnockdownTargetHandler"));
    static AutoRegisterCreator<SyncDeferDeathHandler, AnimationHandlerFactory> registerSyncDeferDeathHandler(BSFixedString("SyncDeferDeathHandler"));
    static AutoRegisterCreator<SyncEarlyExitHandler, AnimationHandlerFactory> registerSyncEarlyExitHandler(BSFixedString("SyncEarlyExitHandler"));
    static AutoRegisterCreator<DoNotInterruptAnimationHandler, AnimationHandlerFactory> registerDoNotInterruptAnimationHandler(BSFixedString("DoNotInterruptAnimationHandler"));
    static AutoRegisterCreator<PlayerFastEquipSoundHandler, AnimationHandlerFactory> registerPlayerFastEquipSoundHandler(BSFixedString("PlayerFastEquipSoundHandler"));
    static AutoRegisterCreator<DesyncInteractionHandler, AnimationHandlerFactory> registerDesyncInteractionHandler(BSFixedString("DesyncInteractionHandler"));
    static AutoRegisterCreator<UpdateSightedHandler, AnimationHandlerFactory> registerUpdateSightedHandler(BSFixedString("UpdateSightedHandler"));
}

}  // namespace AnimationEventHandlers

static BGSEquipIndex GetEquipIndexFromPayload(const Actor &arActor, const BSFixedString &arPayload) {
    return arPayload.QEmpty() ? arActor.GetWeaponEquipIndex(nullptr) : BGSEquipIndex(atoi(arPayload));
}

static BGSEquipIndex GetMeleeEquipIndexFromPayload(const Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = arPayload.QEmpty() ? arActor.GetCurrentMeleeAttackEquipIndex() : BGSEquipIndex(atoi(arPayload));
    return equipIndex != BGSEquipIndex::INVALID ? equipIndex : arActor.GetWeaponEquipIndex(nullptr);
}

bool AttackWinStartHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload(arActor, arPayload);
    arActor.SetAttackState(equipIndex, arActor.GetAttackState(equipIndex) > ATTACK_STATE_BOW_DRAW ? ATTACK_STATE_BOW_NEXT_ATTACK : ATTACK_STATE_NEXT_ATTACK);
    return true;
}

bool AttackWinEndHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload(arActor, arPayload);
    ATTACK_STATE_ENUM eattackState = arActor.GetAttackState(equipIndex);
    if (eattackState != ATTACK_STATE_NONE)
        arActor.SetAttackState(equipIndex, eattackState > ATTACK_STATE_BOW_DRAW ? ATTACK_STATE_BOW_FOLLOW_THROUGH : ATTACK_STATE_FOLLOW_THROUGH);
    return true;
}

bool AttackStopHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arActor.GetCurrentAIProcess())
        arActor.GetCurrentAIProcess()->ClearAttackData();
    arActor.SetAttackState(GetMeleeEquipIndexFromPayload(arActor, arPayload), ATTACK_STATE_NONE);
    return true;
}

bool RecoilStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.SetRecoil(RECOIL_NONE);
    return true;
}

namespace MagicEventHelper {

bool ReleaseCastForActor(Actor &arActor, const MagicSystem::CastingSource &areSource) {
    MagicCaster *pMagicCaster = arActor.GetMagicCaster(areSource);
    return pMagicCaster && pMagicCaster->QCurrentSpell() && pMagicCaster->ReleaseCast(0, true);
}

bool StartCastForActor(Actor &arActor, const MagicSystem::CastingSource &areSource) {
    bool breturnVal = false;
    MagicCaster *pcaster = arActor.GetMagicCaster(areSource);
    if (pcaster && pcaster->QMagicCasterState() == MagicCaster::REQUEST) {
        pcaster->StartCharge();
        breturnVal = pcaster->QIsCasting();
    }
    return breturnVal;
}

}  // namespace MagicEventHelper

bool LeftHandSpellFireHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return MagicEventHelper::ReleaseCastForActor(arActor, MagicSystem::LEFT_HAND);
}

bool RightHandSpellFireHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return MagicEventHelper::ReleaseCastForActor(arActor, MagicSystem::RIGHT_HAND);
}

bool VoiceSpellFireHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    bool breturnVal = false;
    if (pprocess && pprocess->GetCurrentVoiceState() == VOICE_PRECAST) {
        if (MagicEventHelper::ReleaseCastForActor(arActor, MagicSystem::OTHER)) {
            pprocess->SetCurrentVoiceState(VOICE_POSTCAST);
            TESShout::VariationID evariation = pprocess->GetCurrentShoutVariation();
            pprocess->SetVoiceRecoveryTime(pprocess->GetCurrentShout()->GetRecoveryTime(evariation) *
                                           arActor.GetActorValue(ActorValue::QSHOUT_RECOVERY_MULT()));
            if (arActor.QIsPlayer())
                TESShout::Rumble(evariation);
            breturnVal = true;
        } else {
            pprocess->FinishCurrentShout(false, "VoiceSpellFireHandler::executeHandler - MagicEventHelper::ReleaseCastForActor failed.");
        }
    }
    return breturnVal;
}

bool LeftHandSpellCastHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return MagicEventHelper::StartCastForActor(arActor, MagicSystem::LEFT_HAND);
}

bool RightHandSpellCastHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return MagicEventHelper::StartCastForActor(arActor, MagicSystem::RIGHT_HAND);
}

bool VoiceSpellCastHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool breturnVal = MagicEventHelper::StartCastForActor(arActor, MagicSystem::OTHER);
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess) {
        if (breturnVal)
            pprocess->SetCurrentVoiceState(VOICE_START);
    } else {
        breturnVal = false;
    }
    return breturnVal;
}

bool WeaponSwingHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload(arActor, arPayload);
    arActor.SetAttackState(equipIndex, ATTACK_STATE_SWING);
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    if (weapon.QObject() && weapon.QObject()->GetAttackSound(weapon.QInstanceData()))
        BGSAudio::PlayOneShot(weapon.QObject()->GetAttackSound(weapon.QInstanceData()), 0, &arActor.GetLocationOnReference(), arActor.Get3D());
    arActor.WeaponSwingCallBack(equipIndex);
    return true;
}

bool WeaponBeginDrawHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
        const BGSObjectInstanceT<TESObjectWEAP> &weapon = arEquippedWeapon.QWeapon();
        if (weapon.QObject() && weapon.QObject()->GetEquipSound(weapon.QInstanceData()))
            BGSAudio::PlayOneShot(weapon.QObject()->GetEquipSound(weapon.QInstanceData()), 0, &arActor.GetLocationOnReference(), arActor.Get3D());
        return BSContainer::Continue;
    });

    if (!arActor.GetWeaponMagicDrawn() && (PlayerCamera::QInstance().IsCameraTarget(arActor.GetActorHandle()) || arActor.IsOnMount()))
        PlayerCamera::QInstance().ProcessWeaponDrawnChange(true);
    return true;
}

bool WeaponBeginSheatheHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
        const BGSObjectInstanceT<TESObjectWEAP> &weapon = arEquippedWeapon.QWeapon();
        if (weapon.QObject() && weapon.QObject()->GetUnEquipSound(weapon.QInstanceData()))
            BGSAudio::PlayOneShot(weapon.QObject()->GetUnEquipSound(weapon.QInstanceData()), 0, &arActor.GetLocationOnReference(), arActor.Get3D());
        return BSContainer::Continue;
    });
    return true;
}

bool CameraOverrideStartHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (PlayerCamera::QInstance().IsCameraTarget(arActor.GetActorHandle()))
        PlayerCamera::QInstance().SetCameraOverride(true);
    return true;
}

bool CameraOverrideStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (PlayerCamera::QInstance().IsCameraTarget(arActor.GetActorHandle()))
        PlayerCamera::QInstance().SetCameraOverride(false);
    return true;
}

bool WeaponDrawHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    WeaponHandlerHelper::WeaponDrawHandler(arActor);
    return true;
}

bool WeaponSheatheHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    WeaponHandlerHelper::WeaponSheatheHandler(arActor);
    return true;
}

bool HitFrameHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    bool breturnVal = false;
    if (!arActor.IsDead(false)) {
        BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload(arActor, arPayload);
        arActor.MeleeAttack(equipIndex, true);
        if (arActor.GetAttackState(equipIndex) == ATTACK_STATE_SWING) {
            arActor.SetAttackState(equipIndex, ATTACK_STATE_HIT);
            breturnVal = true;
        }
    }
    return breturnVal;
}

bool AnticipateAttackHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    arActor.AnticipateMeleeAttack(GetMeleeEquipIndexFromPayload(arActor, arPayload));
    return true;
}

bool StaggeredStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.SetStaggered(false);
    return true;
}

namespace SitSleepIdleHandlerHelper {

bool SetActorSitSleepState(Actor &arActor, const SIT_SLEEP_STATE &areSitSleepState) {
    bool breturnVal = true;
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess && arActor.GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH)
        pprocess->SetSitSleepState(&arActor, areSitSleepState);
    else
        breturnVal = arActor.SetSitSleepState(areSitSleepState);
    return breturnVal;
}

}  // namespace SitSleepIdleHandlerHelper

bool ChairEnterHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool breturnVal = true;
    if (arActor.QInteractingState() == IS_WAITING_TO_INTERACT || arActor.GetFlyState() != FLY_STATE_NONE) {
        breturnVal = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_IS_SITTING);

        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        BSPointerHandle<TESObjectREFR> hoccupiedFurniture(pprocess ? pprocess->GetOccupiedFurniture() : BSUntypedPointerHandle<>::hNull);
        TESObjectREFRPtr spfurptr(hoccupiedFurniture);

        BSTSmartPointer<RefrInteraction> spint;
        BSPointerHandle<TESObjectREFR> htarget(BSUntypedPointerHandle<>::hNull);
        if (arActor.GetInteraction(spint))
            htarget = spint->QTargetHandle();
        if (htarget == hoccupiedFurniture)
            RefrInteraction::BeginInteractionFinalize(arActor);

        if (spfurptr && spfurptr->HasKeywordDirect(PowerArmor::GetFurnitureKeyword()) &&
            PowerArmor::GetArmorFurnitureHandle(arActor) == BSUntypedPointerHandle<>::hNull)
            PowerArmor::SwitchToPowerArmor(arActor, spfurptr, true);

        if (arActor.QIsPlayer())
            pPlayer->SetAIControlledPackage(false);
    } else if (arActor.QInteractingState() == IS_NOT_INTERACTING && !arActor.IsDead(false)) {
        BSWARNING(WARN_ANIMATION, "Actor %s (%08x) recieved a chair enter event but ignored it because they were not interacting with anything",
                  arActor.GetFormEditorID(), arActor.GetFormID());
    }
    return breturnVal;
}

bool PlayerChairEnterHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arActor.QInteractingState() == IS_WAITING_TO_INTERACT) {
        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        BSPointerHandle<TESObjectREFR> curFur(pprocess ? pprocess->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull);
        TESObjectREFRPtr spfurptr(curFur);
        if (!spfurptr || !spfurptr->HasKeywordDirect(PowerArmor::GetFurnitureKeyword()))
            PlayerCamera::QInstance().StopFurnitureMode(true);

        TESObjectREFRPtr spfurniture(BSPointerHandle<TESObjectREFR>(arActor.GetCurrentAIProcess() ? arActor.GetCurrentAIProcess()->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull));
        if (spfurniture && spfurniture->GetObjectReference() && spfurniture->GetObjectReference()->GetFormType() != TERM_ID) {
            SitWaitMenu::OnEnterFurniture(spfurniture->GetHandle());

            BSTSmartPointer<BSInputEnableLayer> penableLayer;
            spfurniture->QExtra().GetInputEnableLayer(penableLayer);
            if (penableLayer != nullptr) {
                BGSKeyword *p3PCamKeyword = static_cast<BGSKeyword *>(FurnitureAllowPerspectiveSwitchAfterSitting_DO.QForm());
                unsigned int uiuserEventFlag = UserEvents::UEF_MOVEMENT | UserEvents::UEF_ACTIVATE | UserEvents::UEF_FIGHTING |
                                               UserEvents::UEF_MAIN_FOUR | UserEvents::UEF_VATS;
                if ((!TESFurniture::IsFirstOnly(*spfurptr) && !TESFurniture::IsThirdOnly(*spfurptr)) ||
                    (p3PCamKeyword && spfurniture->HasKeywordDirect(p3PCamKeyword)))
                    uiuserEventFlag |= UserEvents::UEF_POV_SWITCH;
                penableLayer->EnableUserEvent(uiuserEventFlag, true, UserEvents::SENDER_GAMEPLAY);
            }

            if (!TESFurniture::CanUseForCombat(*spfurniture))
                spfurniture->DisableInputForPlayer("ChairEnterHandler", UserEvents::UEF_FIGHTING);
        }
    }
    return ChairEnterHandler::executeHandler(arActor, arPayload);
}

bool PlayerTerminalEnterHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.QInteractingState() == IS_WAITING_TO_INTERACT) {
        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        BSPointerHandle<TESObjectREFR> curFur(pprocess ? pprocess->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull);
        TESObjectREFRPtr spfurptr(curFur);
        TESObjectREFRPtr spfurniture(BSPointerHandle<TESObjectREFR>(arActor.GetCurrentAIProcess() ? arActor.GetCurrentAIProcess()->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull));
        if (arActor.QIsPlayer() && spfurniture != nullptr) {
            TESBoundObject *pobject = spfurniture->GetObjectReference();
            BGSTerminal *pterm = pobject && pobject->GetFormType() == TERM_ID ? static_cast<BGSTerminal *>(pobject) : nullptr;
            if (pterm)
                pterm->Show(spfurniture);
        }
    }
    return false;
}

bool BedEnterHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool breturnVal = true;
    if (arActor.QInteractingState() == IS_WAITING_TO_INTERACT)
        breturnVal = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_IS_SLEEPING);
    return breturnVal;
}

bool PlayerBedEnterHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arActor.QInteractingState() == IS_WAITING_TO_INTERACT)
        PlayerCamera::QInstance().StopFurnitureMode(true);
    return BedEnterHandler::executeHandler(arActor, arPayload);
}

namespace {

void FurnitureExitHelper(Actor &arActor) {
    BSTSmartPointer<RefrInteraction> spint;
    BSPointerHandle<TESObjectREFR> htarget(BSUntypedPointerHandle<>::hNull);
    if (arActor.GetInteraction(spint))
        htarget = spint->QTargetHandle();
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess && pprocess->GetOccupiedFurniture() == htarget)
        RefrInteraction::EndInteractionFinalize(arActor);

    TESObjectREFRPtr spoccupiedFurniture(BSPointerHandle<TESObjectREFR>(arActor.GetCurrentAIProcess() ? arActor.GetCurrentAIProcess()->GetOccupiedFurniture() : BSUntypedPointerHandle<>::hNull));
    if (spoccupiedFurniture != nullptr && spoccupiedFurniture->HasKeyword(PowerArmor::GetFurnitureKeyword(), nullptr))
        PowerArmor::FinalizePowerArmorExit(arActor);
}

}  // namespace

bool ChairFurnitureExitHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool breturnVal = false;
    SIT_SLEEP_STATE estate = arActor.GetSitSleepState();
    FurnitureExitHelper(arActor);
    if (estate >= SIT_SLEEP_WANT_TO_SIT && estate <= SIT_SLEEP_WANT_TO_WAKE)
        breturnVal = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_NORMAL);
    return breturnVal;
}

bool BedFurnitureExitHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool breturnVal = false;
    SIT_SLEEP_STATE estate = arActor.GetSitSleepState();
    if (estate >= SIT_SLEEP_WANT_TO_SLEEP && estate <= SIT_SLEEP_WANT_TO_WAKE)
        breturnVal = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_NORMAL);
    return breturnVal;
}

bool PlayerFurnitureExitHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESObjectREFRPtr spref(BSPointerHandle<TESObjectREFR>(arActor.GetCurrentAIProcess() ? arActor.GetCurrentAIProcess()->GetOccupiedFurniture() : BSUntypedPointerHandle<>::hNull));
    if (spref) {
        spref->ReenableInputForPlayer();

        bool bfirstOnly = TESFurniture::IsFirstOnly(*spref);
        if (bfirstOnly) {
            if (!UI::QInstance().GetMenuOpen(InterfaceStrings::QPipboyOpeningSequenceMenu()))
                PlayerCamera::QInstance().ReturnToLastTempState();
            else
                PlayerCamera::QInstance().SetPipboyMode(true);
        }
    }
    PlayerCamera::QInstance().StopFurnitureMode(false);
    UIUtils::ShowCraftingMenu(nullptr);

    FurnitureExitHelper(arActor);
    return SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_NORMAL);
}

bool KillActorHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    Actor *pkiller = ActorUtils::GetSynchronizedAnimationPartner(arActor);
    if (arActor.IsDeferredKill() && arActor.GetCurrentAIProcess())
        arActor.GetCurrentAIProcess()->ResetDeferredKillStatus();
    arActor.Kill(pkiller, 0.0f, true, pkiller != nullptr);
    return true;
}

bool HeadTrackingOnHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.SetHeadTracking(true);
    return true;
}

bool HeadTrackingOffHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.TurnOffHeadtracking();
    return true;
}

bool HeadTrackingRotationOnHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.SetHeadTrackingRotation(true);
    return true;
}

bool HeadTrackingRotationOffHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.SetHeadTrackingRotation(false);
    return true;
}

bool FlightTakeOffHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_TAKEOFF);
    return true;
}

bool FlightCruisingHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_CRUISING);
    return true;
}

bool FlightHoveringHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_HOVERING);
    return true;
}

bool FlightLandingHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_LANDING);
    return true;
}

bool FlightPerchingHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_PERCHING);
    return true;
}

bool FlightLandHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_NONE);
    return true;
}

bool FlightLandEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.EndDeferredKill(false);
    return true;
}

namespace FlightActionHelper {

void ConfigureCollisionGroups(Actor &arActor, bool abSetting) {
    TaskQueueInterface::GetInstance()->QueueHavokCollisionGroupChangeForFlyActionRequest(&arActor, abSetting);
}

bool ConfigureConstraint(Actor &arActor, const BSFixedString &arPayload, bool abAdd) {
    BSTSmartPointer<BSPathingRequest> sprequest;
    arActor.GetCurrentPathingRequest(sprequest);
    if (sprequest && sprequest->GetType() == PathingRequestFlyAction::GetClassType()) {
        PathingRequestFlyAction *pflyActionRequest = static_cast<PathingRequestFlyAction *>(GetPtr(sprequest));
        TESObjectREFRPtr sptarget(pflyActionRequest->QTarget());
        if (sptarget) {
            NiAVObject *p3Da = arActor.TESObjectREFR::Get3D();
            NiAVObject *p3Db = sptarget->TESObjectREFR::Get3D();
            NiAVObject *pattachNodeA = p3Da ? p3Da->GetObjectByName(BSFixedString(arPayload)) : nullptr;
            bhkNPCollisionObject *pcolObjA = pattachNodeA ? bhkNPCollisionObject::GetbhkNPCollisionObject(pattachNodeA) : nullptr;
            TESObjectCELL *pcell = arActor.GetParentCell();
            bhkWorld *pworld = pcell ? pcell->GetbhkWorld() : nullptr;

            NiAVObject *pattachNodeB = nullptr;
            bhkNPCollisionObject *pcolObjB = nullptr;
            Actor *ptargetActor = sptarget->IsActor();
            if (ptargetActor) {
                pattachNodeB = ptargetActor->GetNodeFromBodyPart(BGSBodyPartDefs::LIMB_FLY_GRAB);
                if (pattachNodeB)
                    pcolObjB = bhkNPCollisionObject::GetbhkNPCollisionObject(pattachNodeB);
            }
            if (!pcolObjB) {
                pcolObjB = p3Db ? bhkUtilFunctions::FindFirstCollisionObject(p3Db) : nullptr;
                pattachNodeB = pcolObjB ? pcolObjB->GetSceneGraphObject() : nullptr;
            }

            if (pattachNodeA && pattachNodeB && pcolObjA && pcolObjB && pworld) {
                if (abAdd && ptargetActor) {
                    if (ptargetActor->IsDeferredKill())
                        ptargetActor->EndDeferredKill(false);
                    ptargetActor->Kill(&arActor, 0.0f, true, true);
                }

                NiPoint3 constraintOffsetA(NiPoint3::ZERO);
                NiPoint3 constraintOffsetB(NiPoint3::ZERO);
                arActor.GetGraphVariable(FixedStrings::QConstraintOffset(), constraintOffsetA);
                TaskQueueInterface::GetInstance()->QueueHavokConstrainObjectsAndAdd(
                    0, &arActor, sptarget, pattachNodeA, pattachNodeB, constraintOffsetA, constraintOffsetB,
                    pflyActionRequest->QTargetCollisionGroup(), abAdd ? 0.0001f : fConstraintTargetDynamicMassScaleInv, abAdd);
            }
        }
    }
    return true;
}

}  // namespace FlightActionHelper

bool FlightActionHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    FlightActionHelper::ConfigureCollisionGroups(arActor, true);
    TaskQueueInterface::GetInstance()->QueueActorSetFlyState(&arActor, FLY_STATE_ACTION);
    return true;
}

bool FlightActionEntryEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.StartFlightAction();
    return true;
}

bool FlightActionEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    FlightActionHelper::ConfigureCollisionGroups(arActor, false);
    return true;
}

bool FlightActionGrabHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    return FlightActionHelper::ConfigureConstraint(arActor, arPayload, true);
}

bool FlightActionReleaseHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    return FlightActionHelper::ConfigureConstraint(arActor, arPayload, false);
}

bool FlightCrashLandStartHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    BSTSmartPointer<BSPathingRequest> sprequest;
    arActor.GetCurrentPathingRequest(sprequest);
    if (sprequest && sprequest->GetType() == PathingRequestFlyLand::GetClassType()) {
        PathingRequestFlyLand *pflyRequest = static_cast<PathingRequestFlyLand *>(GetPtr(sprequest));
        arActor.SetLocationOnReference(pflyRequest->QGroundLocation());
        arActor.SetAngleOnReference(NiPoint3(0.0f, 0.0f, pflyRequest->GetGoalAngleToFace(FLT_MAX)));

        TESObjectREFRPtr splandingRef(pflyRequest->QLandingRef());
        if (splandingRef && splandingRef->IsDragonCrashMarker())
            splandingRef->SetInGameFormFlags(16, true);
    }

    BSTerrainEffect *peffect = new BSTerrainEffect();
    if (peffect->SetupTerrainEffect(sDragonCrashEffectModel.String(), arActor.GetHandle(), arActor.GetCollisionFilter().GetGroup())) {
        NiPointer<NiAVObject> spfollowNode;
        if (peffect->QModel())
            spfollowNode = BSUtilities::GetObjectByName(peffect->QModel(), BSFixedString("dragonMoveBone"), true, true);
        if (spfollowNode)
            peffect->SetFollowNode(spfollowNode);
        ProcessLists::QInstance().AddTempEffect(peffect);
    } else {
        delete peffect;
    }
    return true;
}

bool BowDrawnHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    arActor.SetAttackState(GetEquipIndexFromPayload(arActor, arPayload), ATTACK_STATE_BOW_DRAWN);
    return true;
}

bool BowReleaseHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    arActor.SetAttackState(GetEquipIndexFromPayload(arActor, arPayload), ATTACK_STATE_BOW_RELEASING);
    return true;
}

bool ArrowAttachHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    arActor.AttachArrow(arActor.GetBiped(), equipIndex);
    arActor.SetAttackState(equipIndex, ATTACK_STATE_BOW_ATTACHED);
    return true;
}

bool ArrowDetachHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    if (arActor.GetAttackState(equipIndex) >= ATTACK_STATE_BOW_ATTACHED) {
        arActor.DetachArrow(arActor.GetBiped(), equipIndex);
        arActor.SetAttackState(equipIndex, ATTACK_STATE_NONE);
    }
    return true;
}

bool BowZoomStartHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (!VATS::QInstance().IsInVats() && VATS::QInstance().QMagicTimeSlowdown() == 0.0f) {
        appTimer.SetGlobalTimeMultiplier(arActor.GetActorValue(ActorValue::QBOW_SPEED_BONUS()), false);

        float fbowZoom = 0.0f;
        BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(GetEquipIndexFromPayload(arActor, arPayload));
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MODIFY_BOW_ZOOM, &arActor, &weapon, &fbowZoom);
        if (fbowZoom != 0.0f) {
            PlayerCamera::QInstance().SetBowZoom(true);
            arActor.HeavyBreath(DST_MISC_BREATH_ENTER_BOW_ZOOM_SOUND, false);
            if (arActor.QIsPlayer())
                pPlayer->AddPlayerAction(PLAYER_ACTION_IRON_SIGHTS, nullptr);
        }
    }
    return true;
}

bool BowZoomStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (!VATS::QInstance().IsInVats() && VATS::QInstance().QMagicTimeSlowdown() == 0.0f)
        appTimer.SetGlobalTimeMultiplier(1.0f, false);
    if (PlayerCamera::QInstance().QBowZoom())
        arActor.HeavyBreath(DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND, false);
    PlayerCamera::QInstance().SetBowZoom(false);
    pPlayer->RemovePlayerAction(PLAYER_ACTION_IRON_SIGHTS, nullptr);
    return true;
}

bool InterruptCastHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.InterruptCast(!arActor.IsStaggered());
    return true;
}

bool EndSummonAnimationHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.BeginSummonBehavior();
    return true;
}

bool PickNewIdleHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool bshouldPickIdle = true;
    if (arActor.GetCurrentAIProcess() != nullptr) {
        if (arActor.IsInSittingSleepingState(false)) {
            TESObjectREFRPtr spfurnRef(arActor.GetCurrentAIProcess()->GetCurrentFurniture());
            TESFurniture *pfurn = spfurnRef ? static_cast<TESFurniture *>(spfurnRef->GetObjectReference()) : nullptr;
            if (pfurn && pfurn->QPlayAnimWhenFull() && !spfurnRef->HasFreeMarker(true)) {
                BSPointerHandle<Actor> hfirstUser(BSUntypedPointerHandle<>::hNull);
                for (unsigned int ui = 0; ui < pfurn->QNumMarkers() && hfirstUser == BSUntypedPointerHandle<>::hNull; ++ui)
                    hfirstUser = spfurnRef->GetMarkerUser(ui, true);
                bshouldPickIdle = arActor.GetActorHandle() == hfirstUser;
            }
        }
        if (bshouldPickIdle) {
            arActor.GetCurrentAIProcess()->SetPickNewIdle(true);
            NiPointer<TESObjectREFR> spActorRef(&arActor);
            TESObjectREFR_Events::SendPickNewIdleEvent(spActorRef);
        }
    }
    return true;
}

bool DoNotInterruptAnimationHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetCurrentAIProcess()) {
        arActor.GetCurrentAIProcess()->ToggleDonotInterruptAnimation();
        if (!arActor.GetCurrentAIProcess()->GetDonotInterruptAnimation() && arActor.GetCurrentAIProcess()->IsQueueDialogueInterrupt())
            MenuTopicManager::QInstance().TryToInterruptDialogueLine(DST_MISC_IMPATIENT_POSITIVE);
    }
    return true;
}

bool DeathStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.KillDying();
    return true;
}

bool ActionActivateDoneHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetCurrentAIProcess()) {
        TESObjectREFRPtr spdoor(arActor.GetCurrentAIProcess()->GetDoorActivated());
        arActor.GetCurrentAIProcess()->SetDoorActivated(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull), false);
        if (spdoor)
            spdoor->ActivateRef(&arActor, nullptr, 1, false, false, false);
        arActor.GetCurrentAIProcess()->SetPickNewIdle(true);
    }
    return true;
}

bool StopMountCameraHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetSitSleepState() == SIT_SLEEP_WANT_TO_STAND)
        SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_NORMAL);
    RefrInteraction::EndInteractionFinalize(arActor);
    return true;
}

bool PairedStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetSitSleepState() == SIT_SLEEP_WAITING_FOR_SIT_ANIM) {
        SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_IS_SITTING);
        RefrInteraction::BeginInteractionFinalize(arActor);
    }
    BGSSynchronizedAnimationManager::QInstance().RemoveScenesContainingReference(arActor.GetHandle());
    return true;
}

bool CameraShakeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload.QLength()) {
        float fmult = static_cast<float>(atof(arPayload));
        float fduration = 0.0f;
        float fdisanceMult = 1.0f;
        const char *pcomma = strchr(arPayload, ',');
        if (pcomma) {
            fduration = static_cast<float>(atof(++pcomma));
            pcomma = strchr(pcomma, ',');
            if (pcomma)
                fdisanceMult = static_cast<float>(atof(++pcomma));
        }
        if (fmult > 0.0f)
            ShakeCamera(fmult, arActor.GetLocationOnReference(), fduration, fdisanceMult);
    }
    return true;
}

bool KillMoveStartHandler::executeHandler(Actor &, const BSFixedString &) {
    return true;
}

bool KillMoveEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.EndKillMove();
    return true;
}

bool DeathEmoteHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetCurrentAIProcess())
        arActor.GetCurrentAIProcess()->QueueDeathDialogue(&arActor);
    return true;
}

namespace {

IMovementMotionDrivenControl *GetControlFromActor(const Actor &arActor) {
    BSTSmartPointer<MovementControllerNPC> spmovementControllerNPC(arActor.QMovementControllerNPC());
    return spmovementControllerNPC != nullptr ? static_cast<IMovementMotionDrivenControl *>(spmovementControllerNPC->GetInterface(IMovementMotionDrivenControl::TypeString)) : nullptr;
}

}  // namespace

bool MotionDrivenHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AutoMemContext memContext(MC_NM_MOVEMENT, true, BS_FILE, 2488);
    IMovementMotionDrivenControl *pcontrol = GetControlFromActor(arActor);
    if (pcontrol) {
        if (arActor.QCombatController() != nullptr && !pcontrol->GetMotionDriven())
            arActor.QCombatController()->Notify(CombatMotionStateChangeEvent(
                arActor, pcontrol->GetAllowRotation() ? CombatMotionStateChangeEvent::ALLOW_ROTATION : CombatMotionStateChangeEvent::ANIMATION_DRIVEN,
                CombatMotionStateChangeEvent::MOTION_DRIVEN));
        pcontrol->SetMotionDriven();
    }
    return true;
}

bool AnimationDrivenHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AutoMemContext memContext(MC_NM_MOVEMENT, true, BS_FILE, 2507);
    IMovementMotionDrivenControl *pcontrol = GetControlFromActor(arActor);
    if (pcontrol) {
        if (arActor.QCombatController() != nullptr && !pcontrol->GetAnimationDriven())
            arActor.QCombatController()->Notify(CombatMotionStateChangeEvent(
                arActor, pcontrol->GetAllowRotation() ? CombatMotionStateChangeEvent::ALLOW_ROTATION : CombatMotionStateChangeEvent::MOTION_DRIVEN,
                CombatMotionStateChangeEvent::ANIMATION_DRIVEN));
        pcontrol->SetAnimationDriven();
    }
    return true;
}

bool AllowRotationHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AutoMemContext memContext(MC_NM_MOVEMENT, true, BS_FILE, 2526);
    IMovementMotionDrivenControl *pcontrol = GetControlFromActor(arActor);
    if (pcontrol) {
        if (arActor.QCombatController() != nullptr && !pcontrol->GetAllowRotation())
            arActor.QCombatController()->Notify(CombatMotionStateChangeEvent(
                arActor, pcontrol->GetAnimationDriven() ? CombatMotionStateChangeEvent::ANIMATION_DRIVEN : CombatMotionStateChangeEvent::MOTION_DRIVEN,
                CombatMotionStateChangeEvent::ALLOW_ROTATION));
        pcontrol->SetAnimationDrivenAllowRotation();
    }
    return true;
}

bool AddRagdollHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESObjectCELL *pcell = arActor.GetParentCell();
    bhkWorld *pw = pcell ? pcell->GetbhkWorld() : nullptr;
    bhkCharacterController *pcon = arActor.GetCharController();
    unsigned int uicollisionGroup = pcon ? pcon->GetCollisionGroup() : 0;
    NiAVObject *p3d = arActor.Get3D();
    if (pw && p3d) {
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        arActor.ForEachAnimationGraph(getRagdollWorldFunc);

        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        if (pprocess)
            pprocess->SetAllowDeathForce(false);

        if (!getRagdollWorldFunc.pWorld) {
            RagdollSystemUtils::ResetRagdollFunctor resetRagdollFunc;
            arActor.ForEachAnimationGraph(resetRagdollFunc);
            TaskQueueInterface::GetInstance()->QueueAddRagdollToWorld(&arActor);
            TaskQueueInterface::GetInstance()->QueueHavokAdd(p3d, pw, uicollisionGroup, NUMFILTERPARTS);

            RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
            arActor.ForEachAnimationGraph(hasRagdollFunct);
            if (!hasRagdollFunct.bSuccess && !arActor.IsAnimationUpdating())
                TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        }
    }
    return true;
}

bool RemoveRagdollHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESObjectCELL *pcell = arActor.GetParentCell();
    bhkWorld *pw = pcell ? pcell->GetbhkWorld() : nullptr;
    NiAVObject *p3d = arActor.GetRoot3D();
    if (pw && p3d)
        TaskQueueInterface::GetInstance()->QueueHavokRemove(p3d);
    return true;
}

bool RagdollStartHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    arActor.ForEachAnimationGraph(hasRagdollFunct);
    if (hasRagdollFunct.bSuccess) {
        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        if (pprocess)
            pprocess->SetAllowDeathForce(true);

        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        arActor.ForEachAnimationGraph(getRagdollWorldFunc);

        TESObjectCELL *pcell = arActor.GetParentCell();
        bhkWorld *pw = pcell ? pcell->GetbhkWorld() : nullptr;
        if (getRagdollWorldFunc.bSuccess && !getRagdollWorldFunc.pbhkWorld) {
            RagdollSystemUtils::SetPhysicsWorldFunctor setRagdollWorldFunc(pw);
            arActor.ForEachAnimationGraph(setRagdollWorldFunc);
        }

        {
            bhkAutoWorldMark writeMark(pw, bhkAutoWorldMark::Write);
            RagdollSystemUtils::EaseInRagdollConstraints easeInRagdollFunc(3.0f);
            arActor.ForEachAnimationGraph(easeInRagdollFunc);
        }

        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncRagdollFunc(true);
        arActor.ForEachAnimationGraph(syncRagdollFunc);

        arActor.SetShouldForceAnimGraphUpdate(false);

        if (arActor.QInteractingState() == IS_INTERACTING && arActor.HasKeyword(InteractionUtils::GetStayInFurnitureOnDeathKeyword(), nullptr))
            TaskQueueInterface::GetInstance()->QueueStopInteractingQuick(arActor.GetActorHandle(), true, false);
        TaskQueueInterface::GetInstance()->QueueActorSetWorldCharController(&arActor, nullptr);
    } else {
        NiAVObject *p3dObj = arActor.Get3D();
        arActor.SetShouldAnimGraphUpdate(false);
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);

        bhkNPCollisionObject *pcol = bhkUtilFunctions::FindFirstCollisionObject(p3dObj);
        bhkAutoWorldMark writeMark(pcol ? pcol->GetWorld() : nullptr, bhkAutoWorldMark::Write);
        bhkWorld::SetMotion(p3dObj, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, true);
    }
    return true;
}

namespace {

bool GetUpStartImpl(Actor &arActor) {
    int igetupType;
    arActor.GetGraphVariable(FixedStrings::QGetUpType(), igetupType);

    TESObjectCELL *pcell = arActor.GetParentCell();
    bhkWorld *pw = pcell ? pcell->GetbhkWorld() : nullptr;
    bhkCharacterController *pcon = arActor.GetCharController();
    if (pcon) {
        pcon->SetPitchAngle(0.0f);
        pcon->SetRollAngle(0.0f);
        NiQuaternion niRot;
        niRot.FromAngleAxisZ(-arActor.GetAngleOnReference().z);
        hkQuaternionf rot;
        NI2HK(rot, niRot);
        pcon->ApplyRotation(rot, true);
        pcon->SetPosition(arActor.GetLocationOnReference());

        hknpCharacterState::hknpCharacterStateType etype = hknpCharacterState::HK_CHARACTER_IN_AIR;
        if (pw) {
            bhkAutoWorldMark writeMark(pw, bhkAutoWorldMark::Write);
            pcon->SetAngularVelocity(hkVector4f::getZero());
            if (pcon->GetSupportBody())
                arActor.SetGraphVariable(FixedStrings::QSyncJumpState(), 0);
        }
        pcon->ResetCalculatePitchTimer();

        if (!PowerArmor::QActorInPowerArmor(arActor)) {
            if (arActor.GetRace() && arActor.GetRace()->DoesFloat()) {
                etype = hknpCharacterState::HK_CHARACTER_USER_STATE_1;
                pcon->SetTrueState(etype);
            } else if (igetupType == 2) {
                if (arActor.QIsPlayer())
                    TESObjectREFR_Events::SendOnPlayerSwimming();
                etype = hknpCharacterState::HK_CHARACTER_USER_STATE_0;
            }
        }
        pcon->SetWantState(etype);
        TaskQueueInterface::GetInstance()->QueueActorSetWorldCharController(&arActor, pw);
    }

    switch (igetupType) {
    case 0:
        arActor.SetReanimating(true);
        break;
    case 1:
        arActor.SetKnockState(KNOCK_STATE_GET_UP);
        break;
    case 2:
        arActor.SetKnockState(KNOCK_STATE_GET_UP);
        break;
    default:
        BSWARNING(WARN_ANIMATION, "Actor %s received GetUpStart event with unexpected iGetUpType value of %i.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), igetupType);
        break;
    }
    return true;
}

bool GetUpEndImpl(Actor &arActor) {
    if (!pSaveLoadGame->GetLoadingSaveData()) {
        BSASSERT(2779, arActor.GetKnockState() == KNOCK_STATE_GET_UP || arActor.GetReanimating(),
                 "Actor handling GetUpEnd without a GetUpStart call?");
        if (arActor.GetKnockState() != KNOCK_STATE_GET_UP && !arActor.GetReanimating())
            GetUpStartImpl(arActor);

        int igetupType;
        arActor.GetGraphVariable(FixedStrings::QGetUpType(), igetupType);

        if (arActor.DoesFloat()) {
            bhkCharacterController *pcon = arActor.GetCharController();
            if (pcon)
                pcon->SetPosition(arActor.GetLocationOnReference());
        }

        NiAVObject *proot3D = arActor.GetRoot3D();
        TaskQueueInterface::GetInstance()->QueueHavokRemove(proot3D);
        switch (igetupType) {
        case 0:
            arActor.PostReanimate();
            TaskQueueInterface::GetInstance()->QueueHavokCollisionLayerChange(proot3D, 8);
            TaskQueueInterface::GetInstance()->QueueHavokMotionChange(proot3D, hknpMotionPropertiesId::PRESET_KEYFRAMED, false);
            break;
        case 1:
        case 2:
            TaskQueueInterface::GetInstance()->QueueActorClearKnock(&arActor, true);
            break;
        default:
            BSWARNING(WARN_ANIMATION, "Actor %s received GetUpEnd event with unexpected iGetUpType value of %i.",
                      arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), igetupType);
            break;
        }
    }
    return true;
}

}  // namespace

bool GetUpStartHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return GetUpStartImpl(arActor);
}

bool GetUpEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return GetUpEndImpl(arActor);
}

bool RagdollAndGetUpHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    return arPayload == BSAnimationGraphEventUtils::QStateExitPayload() ? GetUpEndImpl(arActor) : true;
}

bool MountDismountEndHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    NiPointer<Actor> spmount;
    if (arActor.GetMount(spmount)) {
        arActor.SetMountDismount(false);
        spmount->SetMountDismount(false);
    }
    return true;
}

bool NPCAttachHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    TESObjectREFRPtr spfurniture(arActor.GetCurrentAIProcess()->GetCurrentFurniture());
    if (spfurniture) {
        NiAVObject *p3d = spfurniture->Get3D();
        if (p3d) {
            NiAVObject *pattach = BSUtilities::GetObjectByName(p3d, arPayload, true, true);
            if (pattach)
                TESObjectREFRSync::Add(&arActor, spfurniture, pattach, NiTransform::IDENTITY, true);
            else
                BSWARNING(WARN_ANIMATION, "NPCAttach failed to find attach object %s on %s", arPayload.QString(), p3d->GetName().QString());
        }
    } else {
        BSWARNING(WARN_ANIMATION, "NPCAttach - actor %s has no furniture to attach to.", arActor.GetDisplayFullName());
    }
    return true;
}

bool NPCDetachHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESObjectREFRSync::Remove(&arActor);
    return true;
}

bool EnableCharacterBumperHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueCharConBumperState(arActor, true);
    return true;
}

bool DisableCharacterBumperHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TaskQueueInterface::GetInstance()->QueueCharConBumperState(arActor, false);
    return true;
}

bool EnableCollisionHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.EnableCollision();
    return true;
}

bool DisableCollisionHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.DisableCollision();
    return true;
}

bool StartFloatingHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.StartFloating();
    return true;
}

bool StopFloatingHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.StopFloating();
    return true;
}

bool AnimationObjectLoadHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    TESForm *pform = TESForm::GetFormByEditorID(arPayload);
    if (pform && pform->GetFormType() == ANIO_ID)
        AnimationObjects::QInstance().QueueAnimationObject(arActor.GetHandle(), static_cast<TESObjectANIO *>(pform));
    else if (!arPayload.QLength())
        BSWARNING(WARN_ANIMATION, "Missing payload for AnimObjLoad event on '%s' %08X.", arActor.GetFormEditorID(), arActor.GetFormID());
    return true;
}

bool AnimationObjectDrawHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    TESForm *pform = TESForm::GetFormByEditorID(arPayload);
    if (pform && pform->GetFormType() == ANIO_ID)
        AnimationObjects::QInstance().DrawAnimationObject(arActor.GetHandle(), static_cast<TESObjectANIO *>(pform));
    else if (!arPayload.QLength())
        BSWARNING(WARN_ANIMATION, "Missing payload for AnimObjLoad event on '%s' %08X.", arActor.GetFormEditorID(), arActor.GetFormID());
    return true;
}

bool EnableCharacterPitchHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bhkCharacterController *pcon = arActor.GetCharController();
    if (pcon)
        pcon->SetFlag(CC_CAN_PITCH, true);
    return true;
}

bool DisableCharacterPitchHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bhkCharacterController *pcon = arActor.GetCharController();
    if (pcon) {
        pcon->SetFlag(CC_CAN_PITCH, false);
        pcon->SetPitchAngle(0.0f);
    }
    return true;
}

bool JumpAnimEventHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bhkCharacterController *pcon = arActor.GetCharController();
    if (pcon && pcon->GetWorld() && !arActor.IsOnMount()) {
        float fjumpHeight = fJumpHeightMin.Float() * arActor.GetScale();
        if (pcon->QIsSwimming() && !arActor.IsMount())
            fjumpHeight *= fJumpSwimmingMult.Float();
        pcon->Jump(fjumpHeight);
    }
    return true;
}

bool IdleDialogueEnterHandler::executeHandler(Actor &, const BSFixedString &) {
    return true;
}

bool IdleDialogueExitHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AIProcess *pproc = arActor.GetCurrentAIProcess();
    if (pproc) {
        TESIdleForm *pidle = pproc->GetCurrentProcessIdle();
        TESObjectREFRPtr sptarget(pproc->GetCurrentProcessIdleTarget());
        if (pidle)
            pproc->SetupSpecialIdle(arActor, DO_ACTION_IDLE, pidle, true, sptarget);
    }
    return true;
}

bool AnimatedCameraStartHandler::executeHandler(Actor &, const BSFixedString &arPayload) {
    TaskQueueInterface::GetInstance()->QueueStartAnimatedCamera(arPayload, false);
    return true;
}

bool AnimatedCameraDeltaStartHandler::executeHandler(Actor &, const BSFixedString &arPayload) {
    TaskQueueInterface::GetInstance()->QueueStartAnimatedCamera(arPayload, true);
    return true;
}

bool AnimatedCameraEndHandler::executeHandler(Actor &, const BSFixedString &) {
    PlayerCamera::QInstance().StopAnimatedMode();
    return true;
}

bool PitchOverrideStartHandler::executeHandler(Actor &, const BSFixedString &) {
    if (PlayerCamera::QInstance().QIsIn1stPerson())
        PlayerCamera::QInstance().Set1stPersonCameraPitchOverride(true);
    return true;
}

bool PitchOverrideEndHandler::executeHandler(Actor &, const BSFixedString &) {
    if (PlayerCamera::QInstance().QIsIn1stPerson())
        PlayerCamera::QInstance().Set1stPersonCameraPitchOverride(false);
    return true;
}

bool ZeroPitchHandler::executeHandler(Actor &, const BSFixedString &) {
    PlayerCamera::QInstance().SetZeroOutPitch(true);
    return true;
}

bool WeaponFireHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eattackState = arActor.GetAttackState(equipIndex);
    if (weapon.QObject() && eattackState >= ATTACK_STATE_FIRE && eattackState <= ATTACK_STATE_FIRED) {
        if (eattackState == ATTACK_STATE_FIRE)
            arActor.SetAttackState(equipIndex, weapon->IsAutomaticWeapon(weapon.QInstanceData()) ? ATTACK_STATE_FIRING : ATTACK_STATE_FIRED);
        TESObjectWEAP::Fire(weapon, &arActor, equipIndex, nullptr, nullptr);
    }
    if (weapon.QObject())
        NVFlex::SpawnDebrisFromCreature(weapon, arActor, equipIndex);
    return true;
}

bool ReloadStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetReloading(true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetReloading(false);
    else
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s reload state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    return true;
}

bool ReloadCompleteHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    arActor.ReloadWeapon(arActor.GetCurrentWeapon(equipIndex), equipIndex);
    return true;
}

namespace {

void HandleSightedStageChangeEvent(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload()) {
        arActor.SetInIronSights(true);
        if (arActor.QIsPlayer()) {
            arActor.StopCurrentDialogue(false);
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(pPlayer->GetAutoAimActorSimple());
            if (spactor) {
                BGSIronSights ironsight(spactor, pPlayer->GetCurrentWeapon().QObject());
                BGSStoryEventManager::QInstance().AddEvent(ironsight);
            }
        }
    } else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload()) {
        arActor.SetInIronSights(false);
    } else {
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s sighted state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    }
}

}  // namespace

bool SightedStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleSightedStageChangeEvent(arActor, arPayload);
    return true;
}

bool PlayerSightedStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (!pPlayer->QSwichingPerspectives() || pPlayer->Is3rdPersonVisible() || arPayload != BSAnimationGraphEventUtils::QStateExitPayload())
        HandleSightedStageChangeEvent(arActor, arPayload);
    return true;
}

void AttackStateChangeHandler::HandleAttackStateChange(Actor &arActor, const BSFixedString &arPayload, BGSEquipIndex aEquipIndex) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload()) {
        arActor.SetAttackState(aEquipIndex, ATTACK_STATE_FIRE);
        arActor.SetGunState(GUN_STATE_FIRING, true);
    } else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload()) {
        if (arActor.IsRangedAttacking(BGSEquipIndex::INVALID))
            arActor.SetAttackState(aEquipIndex, ATTACK_STATE_NONE);
        BSContainer::ForEachResult eresult = arActor.ForEachAttackState(
            [](ATTACK_STATE_ENUM aeAttackState, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                return aeAttackState >= ATTACK_STATE_FIRE && aeAttackState <= ATTACK_STATE_FIRED ? BSContainer::Stop : BSContainer::Continue;
            });
        if (eresult != BSContainer::Stop)
            arActor.SetGunState(GUN_STATE_FIRING, false);
    } else {
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s attack state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    }
}

bool AttackStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, arActor.GetWeaponEquipIndex(nullptr));
    return true;
}

bool AttackStateChangeHandler0::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, BGSEquipIndex(0));
    return true;
}

bool AttackStateChangeHandler1::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, BGSEquipIndex(1));
    return true;
}

bool AttackStateChangeHandler2::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, BGSEquipIndex(2));
    return true;
}

bool AttackStateChangeHandler3::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, BGSEquipIndex(3));
    return true;
}

bool AttackStateChangeHandler4::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleAttackStateChange(arActor, arPayload, BGSEquipIndex(4));
    return true;
}

bool RelaxedStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetGunState(GUN_STATE_RELAXED, true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetGunState(GUN_STATE_RELAXED, false);
    else
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s relaxed state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    return true;
}

bool AlertStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetGunState(GUN_STATE_ALERT, true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetGunState(GUN_STATE_ALERT, false);
    else
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s alert state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    return true;
}

bool ReadyStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetGunState(GUN_STATE_READY, true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetGunState(GUN_STATE_READY, false);
    else
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s ready state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    return true;
}

bool GunDownStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetGunState(GUN_STATE_DOWN, true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetGunState(GUN_STATE_DOWN, false);
    else
        BSWARNING(WARN_ANIMATION, "%s (%08x)'s gun down state change payload %s was not recognized.",
                  arActor.GetFormEditorIDLength() ? arActor.GetFormEditorID() : arActor.GetBaseFullName(), arActor.GetFormID(), arPayload.QString());
    return true;
}

namespace {

void HandleSneakingEvent(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.SetSneaking(true);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.SetSneaking(false);
}

}  // namespace

bool SneakStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    HandleSneakingEvent(arActor, arPayload);
    return true;
}

bool PlayerSneakStateChangeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (!pPlayer->QSwichingPerspectives())
        HandleSneakingEvent(arActor, arPayload);
    return true;
}

bool LoopingActivateHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.QIsPlayer())
        pPlayer->DoLoopingActivate();
    return true;
}

bool ReevaluateGraphStateHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESActionData actionData(ActionInput::AP_TRY, &arActor, AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState());
    bool breturnVal = actionData.DoIt();
    if (!breturnVal)
        BSWARNING(WARN_ANIMATION, "Reevaluate graph state failed to initialize into another state.");
    return breturnVal;
}

bool IdleFlavorHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (!arPayload.QEmpty())
        arActor.SetGraphVariable(FlavorIdleFilterIndexStrSC, atoi(arPayload));
    TESActionData actionData(ActionInput::AP_TRY, &arActor, AnimationSystemUtils::GetDefaultObjectForActionIdleFlavor());
    bool bsuccess = BGSAnimationSystemUtils::RunActionOnActor(arActor, actionData, false);
    arActor.SetGraphVariable(FlavorIdleFilterIndexStrSC, -1);
    return bsuccess;
}

bool PerformActivationHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetCurrentAIProcess())
        arActor.GetCurrentAIProcess()->SetActivateReady(true);
    return true;
}

bool AttachReferenceHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    AIProcess *pproc = arActor.GetCurrentAIProcess();
    TESObjectREFR *pref = pproc && pproc->GetCurrentRetrieveTarget() ? pproc->GetCurrentRetrieveTarget()->IsReference() : nullptr;
    if (pref) {
        BGSKeyword *pdogmeatCanNotCarry = static_cast<BGSKeyword *>(DogmeatCanNotCarryKeyword.QForm());
        BGSKeywordForm *pkeywordForm = BGSKeywordForm::GetFormAsKeywordForm(pref->GetObjectReference());
        BGSObjectInstance refInstance(pref, pref->GetInstanceData());
        if (pPlayer->HasInventoryItem(refInstance)) {
            pproc->SetCurrentRetrieveTarget(nullptr, &arActor);
        } else if (!pdogmeatCanNotCarry || !pkeywordForm || !pkeywordForm->HasKeyword(pdogmeatCanNotCarry, pref->GetInstanceData())) {
            NiAVObject *pobj = pref->Get3D();
            unsigned int icount = pref->GetCount();
            if (pobj)
                arActor.QueueAttachDogObject(static_cast<ENUM_FORM_ID>(pref->GetObjectReference()->GetFormType()), pobj, pref->GetObjectReference());
            pref->ActivateRef(&arActor, nullptr, icount, false, false, false);
        }
    } else {
        AttachReference::Event event(arActor);
        AttachReference::SendEvent(event);
    }
    return true;
}

bool UncullBoneHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    return arActor.SetBoneCulled(arPayload, false);
}

bool CullFurnitureBoneHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    BSPointerHandle<TESObjectREFR> curFur(pprocess ? pprocess->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull);
    TESObjectREFRPtr spfurptr(curFur);
    return spfurptr ? spfurptr->SetBoneCulled(arPayload, true) : false;
}

bool UncullFurnitureBoneHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    BSPointerHandle<TESObjectREFR> curFur(pprocess ? pprocess->GetCurrentFurniture() : BSUntypedPointerHandle<>::hNull);
    TESObjectREFRPtr spfurptr(curFur);
    return spfurptr ? spfurptr->SetBoneCulled(arPayload, false) : false;
}

bool CullWeaponsHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return arActor.GetCurrentAIProcess() && arActor.GetCurrentAIProcess()->SetWeaponBonesCulled(arActor, true, WEAPON_CULL_ANIMATION);
}

bool UncullWeaponsHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    return arActor.GetCurrentAIProcess() && arActor.GetCurrentAIProcess()->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_ANIMATION);
}

bool PipboyBootSequenceHandler::executeHandler(Actor &, const BSFixedString &) {
    GenericMenu::ShowPipboyBootSequence(BSFixedString::QEmptyString());
    return true;
}

bool FaceEmotionalIdleHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess) {
        pprocess->TransitionToExpression(arActor, arPayload);
        return true;
    }
    return false;
}

bool UseStimpakHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool bresult = false;
    if (arActor.QIsPlayer() && pPlayer->GetCurrentAIProcess()->QCommandType() == COMMAND_HEAL && pPlayer->GetActorDoingPlayerCommand()) {
        bresult = pPlayer->FinishCommandHealTarget();
    } else {
        if (ActorUtils::HasStimpaks(arActor)) {
            TESForm *pstimpak = StimpakObject.QForm();
            if (!arActor.QIsPlayer() || PipboyManager::QInstance().GetItemAnimOnClose() != pstimpak)
                ActorEquipManager::QInstance().EquipObject(&arActor, pstimpak, 0, 1, nullptr, false, true, true, false, false);
        }
        if (arActor.QIsPlayer())
            PipboyManager::QInstance().ClearItemAnimOnClose();
        bresult = true;
    }
    return bresult;
}

bool UseStealthBoyHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    TESForm *pstealthBoy = StealthBoyObject.QForm();
    Actor *pactor = arActor.QIsPlayer() ? pPlayer->GetActorDoingPlayerCommand() : nullptr;
    if (!pstealthBoy || !pstealthBoy->IsBoundObject())
        return false;

    if (pactor && pactor->HasObjectId(pstealthBoy->GetFormID(), false)) {
        ActorEquipManager::QInstance().EquipObject(pactor, pstealthBoy, 0, 1, nullptr, false, true, true, false, false);
        pPlayer->SetActorDoingPlayerCommand(nullptr);
    } else {
        if (arActor.HasObjectId(pstealthBoy->GetFormID(), false))
            ActorEquipManager::QInstance().EquipObject(&arActor, pstealthBoy, 0, 1, nullptr, false, true, true, false,
                                                       false);
        if (arActor.QIsPlayer())
            PipboyManager::QInstance().ClearItemAnimOnClose();
    }
    return true;
}

bool HolotapeLoadedHandler::executeHandler(Actor &, const BSFixedString &) {
    pPlayer->PlayHolotape(nullptr);
    return true;
}

bool AwakeSoundFadeHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    bool bfoundParams = false;
    if (!arPayload.QEmpty()) {
        unsigned short usfadeTimeMilli = 0;
        float fvolumePercent = 1.0f;
        const char *p = arPayload;
        const char *pcurParam = arPayload;
        unsigned int uiparam = 0;
        char ptmpBuf[260];
        while (!bfoundParams) {
            if (!p)
                break;
            char curr = *p++;
            if (curr == ' ' || curr == '\0') {
                unsigned int uilen = static_cast<unsigned int>(p - pcurParam);
                BSClamp<unsigned int>(uilen, 0, sizeof(ptmpBuf) - 1);
                BSstrncpy(ptmpBuf, pcurParam, uilen);
                ptmpBuf[uilen] = '\0';
                if (uiparam == 0) {
                    fvolumePercent = static_cast<float>(atof(ptmpBuf));
                    uiparam = 1;
                } else {
                    bfoundParams = true;
                    usfadeTimeMilli = static_cast<unsigned short>(atoi(ptmpBuf));
                }
                pcurParam = p;
            }
        }
        if (bfoundParams)
            ActorSounds::FadeAwakeSound(arActor, fvolumePercent, usfadeTimeMilli);
    }
    if (!bfoundParams)
        BSWARNING(WARN_ANIMATION, "Trying to fade awake sound for actor (%X) without valid parameters.", arActor.GetFormID());
    return true;
}

bool AwakeSoundStopHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    ActorSounds::StopAwakeSound(arActor);
    return true;
}

bool AwakeSoundPauseHandler::executeHandler(Actor &arActor, const BSFixedString &arFixedString) {
    ActorSounds::PauseAwakeSound(arActor);
    return true;
}

bool AwakeSoundResumeHandler::executeHandler(Actor &arActor, const BSFixedString &arFixedString) {
    ActorSounds::ResumeAwakeSound(arActor);
    return true;
}

bool PairedAttackDialogueHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    arActor.StopCurrentDialogue(false);
    BSPointerHandle<TESObjectREFR> hthis = arActor.GetHandle();
    BSScrapArray<BSPointerHandle<TESObjectREFR> > sceneCharacterArray;
    Actor *pattacker = nullptr;
    if (BGSSynchronizedAnimationManager::QInstance().FindSceneCharacters(hthis, sceneCharacterArray)) {
        for (unsigned int i = 0; i < sceneCharacterArray.QSize() && !pattacker; ++i) {
            if (sceneCharacterArray[i] != hthis) {
                TESObjectREFRPtr spattacker(sceneCharacterArray[i]);
                if (spattacker)
                    pattacker = spattacker->IsActor();
            }
        }
    }
    arActor.GetCurrentAIProcess()->ProcessGreet(&arActor, DT_COMBAT, DST_COMBAT_PAIRED_ATTACK, pattacker, nullptr, false, false, false, false);
    return true;
}

bool WeaponAttachHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    if (weapon.QObject() != nullptr)
        TaskQueueInterface::GetInstance()->QueueAttachWeapon(&arActor, weapon, equipIndex);
    return true;
}

bool WeaponDetachHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eattackState = arActor.GetAttackState(equipIndex);
    if (weapon.QObject() && (eattackState == ATTACK_STATE_FIRE || eattackState == ATTACK_STATE_FIRING))
        TaskQueueInterface::GetInstance()->QueueRemoveWeapon(&arActor, weapon.QObject(), equipIndex);
    return true;
}

bool StartPCapVoiceHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.GetCurrentAIProcess()) {
        if (arActor.QVoiceTimer() <= 0.0f) {
            DialogueItem *pitem = arActor.GetCurrentAIProcess()->GetGreetingInfo();
            if (pitem) {
                DialogueResponse *presponse = pitem->GetCurrentResponse();
                if (presponse) {
                    BGSSoundOutput *poutput = nullptr;
                    if (pitem->GetInfo()->QHasCustomOutputModel())
                        poutput = pitem->GetInfo()->GetSoundOutputModel();
                    arActor.GetCurrentAIProcess()->StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
                    arActor.GetCurrentAIProcess()->PlayVoiceFile(presponse, &arActor, poutput, true);
                }
            }
        }
        arActor.GetCurrentAIProcess()->SetPCapLineFired(true);
        arActor.GetCurrentAIProcess()->SetPCapLineFailed(false);
    }
    return true;
}

bool EjectShellCasingHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    BGSEquipIndex equipIndex = GetEquipIndexFromPayload(arActor, arPayload);
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    if (weapon.QObject() != nullptr)
        TESObjectWEAP::EjectShellCasing(arActor, weapon, equipIndex);
    return true;
}

bool SandManKillHandler::executeHandler(Actor &arActor, const BSFixedString &arFixedString) {
    if (arActor.GetCurrentAIProcess())
        arActor.GetCurrentAIProcess()->CallVampireFeedAttack(&arActor);
    return true;
}

bool KnockdownHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    if (arActor.CanKnockDown(false)) {
        AIProcess *pprocess = arActor.GetCurrentAIProcess();
        if (pprocess && arActor.GetProcessLevel() == PROCESS_TYPE_HIGH) {
            pprocess->KnockExplosion(&arActor, arActor.GetLocationOnReference(), 0.0f);
            BGSSynchronizedAnimationManager::QInstance().DisableSynchronizationForReference(arActor.GetHandle());
        }
    } else if (arActor.IsDead(true)) {
        TESActionData actionData(ActionInput::AP_TRY, &arActor, AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState());
        actionData.DoIt();
    } else {
        BSWARNING(WARN_ANIMATION, "Knockdown event did not result in sending a ragdoll event");
    }
    return true;
}

bool KnockdownTargetHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcombatTarget(arActor.GetCurrentCombatTarget());
    if (spcombatTarget != nullptr && spcombatTarget->CanKnockDown(false)) {
        AIProcess *pprocess = spcombatTarget->GetCurrentAIProcess();
        if (pprocess && spcombatTarget->GetProcessLevel() == PROCESS_TYPE_HIGH) {
            pprocess->KnockExplosion(spcombatTarget, arActor.GetLocationOnReference(), fKnockdownTargetMagnitude.Float());
            BGSSynchronizedAnimationManager::QInstance().DisableSynchronizationForReference(spcombatTarget->GetHandle());
        }
    }
    return true;
}

bool SyncDeferDeathHandler::executeHandler(Actor &arActor, const BSFixedString &arPayload) {
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
        arActor.StartDeferredKill(false);
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
        arActor.EndDeferredKill(false);
    return true;
}

bool SyncEarlyExitHandler::executeHandler(Actor &arActor, const BSFixedString &arFixedString) {
    BGSSynchronizedAnimationManager::QInstance().FlagActorForEarlyExit(arActor);
    return true;
}

bool PlayerFastEquipSoundHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(BGSEquipIndex::DEFAULT);
    if (weapon.QObject()) {
        BGSSoundDescriptorForm *psound = weapon->GetFastEquipSound(weapon.QInstanceData());
        if (psound)
            BGSAudio::PlayOneShot(psound, 0, &arActor.GetLocationOnReference(), arActor.Get3D());
    }
    return true;
}

bool DesyncInteractionHandler::executeHandler(Actor &arActor, const BSFixedString &arFixedString) {
    RefrInteraction::Desync(arActor, true);
    return true;
}

bool UpdateSightedHandler::executeHandler(Actor &arActor, const BSFixedString &) {
    bool isSighted;
    if (arActor.GetGraphVariable(FixedStrings::QSyncSightedState(), isSighted) && arActor.GetInIronSights() != isSighted) {
        if (isSighted)
            arActor.PerformAction(DO_ACTION_SIGHTED, nullptr);
        else
            arActor.PerformAction(DO_ACTION_SIGHTEDRELEASE, nullptr);
    }
    return true;
}
