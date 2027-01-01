#include <float.h>
#include <math.h>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bspathfinding/movementmessageanimationgraphcontrol.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bspathfinding/movementmessagejump.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementmessageplayidle.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bspathfinding/movementmessagewarptomultiple.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor.local.h"
#include "game/ai/actordef.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bssimplescalecontroller.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/vats.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/movement/actormover.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementmessageactorcollision.h"
#include "game/ai/perks.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/gameenums.h"
#include "game/magic/magiccaster.h"
#include "game/misc/actorutils.h"
#include "game/misc/calendar.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packagelocation.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formulas/aiformulas.h"
#include "shared/havok/testraplistener.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesanimgroupdef.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace { bool RemoveCollisionFromChildren(const bhkWorld *apWorld, NiNode &arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb); }
extern BSPointerHandle<Actor> hPlayer;
extern SettingT<GameSettingCollection> fActorAlertSoundTimer;
namespace BGSAudio { BGSSoundDescriptorForm *GetSoundDescriptor(const char *apFormName); }
extern SettingT<GameSettingCollection> fHorseMaxUpwardPitch;
extern SettingT<GameSettingCollection> fMountedMaxLookingDown;
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fPlayerMaxLookDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;
extern SettingT<INISettingCollection> bUseScreenSpaceControlsSC;
namespace PowerArmor { bool IsLimbCoveredByPowerArmor(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arLimb); }
extern BGSDefaultObject KeywordActorTypeDogDO_SC;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistance;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar;
extern SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance;
extern SettingT<GameSettingCollection> fWaterKnockdownVelocity;
namespace { hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor &arActorC); }
namespace TESObjectREFR_Events { void SendOnPlayerFallLongDistance(float afDamage); }
namespace { float CalcFallingDamage(Actor &arActor, float afFallDistance, float afMinFallHeightMult); }
namespace DeferredDeleter { void Add(const BSTSmartPointer<BipedAnim> &aspBiped); }
extern SettingT<GameSettingCollection> fAIMaxRangeOverrideMod;
extern SettingT<GameSettingCollection> fAIMinRangeOverrideMod;
namespace BGSAnimationSystemUtils { const char *GetProjectForActor(const Actor &arActorC); }
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fActorLookingHeightMult;
namespace GamePlayFormulas { float SwimBreathTime(TESObjectREFR &arRef); }
extern BGSDefaultObject NoPathFailureWarpingKeyword_SC;
extern SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated;
namespace TESObjectREFR_Events { void SendObjectLoaded(unsigned int auiFormID, bool abLoaded); }
extern SettingT<GameSettingCollection> fAIGreetingTimer;
extern SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC;
extern SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer;
extern float fCellAppTime;
namespace AnimationSystemUtils { bool GetStoredClipInfoFromEvent(const SubgraphIdentifier &arSubGraphIdentifier, const BSFixedString &arEventName, const BSFixedString &arGraphName, BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData); }
namespace MovementTweenerAnimationUtils { bool GetAnimationMovementData(const TESObjectREFR &arObjectToCheckC, unsigned int aIdleFormIDC, const BSFixedString &arDynamicAnimationFilenameC, const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipDataC, IdleResultMovementData &arOutMovementData, bool abRequireTweenability); }
namespace ActorItemEquipped { namespace { BSTEventSource<ActorItemEquipped::Event> &QEventSource(); } }
namespace ActorKill { namespace { BSTEventSource<ActorKill::Event> &QEventSource(); } }
namespace AssaultCrime { namespace { BSTEventSource<AssaultCrime::Event> &QEventSource(); } }
namespace MurderCrime { namespace { BSTEventSource<MurderCrime::Event> &QEventSource(); } }
namespace GrandTheftHorse { namespace { BSTEventSource<GrandTheftHorse::Event> &QEventSource(); } }
namespace DisarmedEvent { namespace { BSTEventSource<DisarmedEvent::Event> &QEventSource(); } }
namespace FactionRankChange { namespace { BSTEventSource<FactionRankChange::Event> &QEventSource(); } }
namespace AttachReference { extern BSTEventSource<AttachReference::Event> BGSAttachReferenceEventSource; }
namespace RadioManager { void UnregisterRadioReceiver(TESObjectREFR &arReceiver); }
extern SettingT<GameSettingCollection> iAINumberDaysToStayBribed;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC;
namespace { extern SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS; }
extern SettingT<INISettingCollection> uiAnimationVariableCacheSizeS;
extern SettingT<GameSettingCollection> iPartialCrippleAV;
namespace InteractionUtils { bool GetInteractionDataForIdle(const TESObjectREFR &arActorC, const TESIdleForm &arIdleForm, const BSFixedString &arDynamicAnimationName, BSScrapArray<InteractionUtils::InteractionData> &arIdleDataA); }
namespace ActorUtils { bool FixupCollisionForLandedFlyingActor(Actor &arActor); }
extern MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> bActorSelfShadowing("bActorSelfShadowing:Display", false);
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);

SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding",
    0.05f);

SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);

namespace CachedUtils {

float GetCachedDPS(const Actor &arOwner) {
    CachedValues *pcachedValues;
    pcachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (!(static_cast<unsigned char>(~static_cast<int>(static_cast<unsigned char>(pcachedValues->iFlags >> 3))) & 1))
            return pcachedValues->fCachedDPS;
        return arOwner.CalculateCachedDPS();
    }
    return arOwner.CalculateCachedDPS();
}

float GetCachedEyeLevel(const Actor &arOwner) {
    CachedValues *pcachedValues;
    pcachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (!(static_cast<unsigned char>(~static_cast<int>(static_cast<unsigned char>(pcachedValues->iFlags >> 9))) & 1))
            return pcachedValues->fCachedEyeLevel;
        return arOwner.CalculateCachedEyeLevel();
    }
    return arOwner.CalculateCachedEyeLevel();
}

void SetCachedRadius(const Actor &arOwner, float afRadius) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        pcachedValues->SetUpToDate(CachedValues::CVF_RADIUS);
        pcachedValues->fCachedRadius = afRadius;
    }
}

void SetCachedWidth(const Actor &arOwner, float afWidth) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        pcachedValues->SetUpToDate(CachedValues::CVF_WIDTH);
        pcachedValues->fCachedWidth = afWidth;
    }
}

void SetCachedLength(const Actor &arOwner, float afLength) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        pcachedValues->SetUpToDate(CachedValues::CVF_LENGTH);
        pcachedValues->fCachedLength = afLength;
    }
}

void SetCachedForwardLength(const Actor &arOwner, float afLength) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        pcachedValues->SetUpToDate(CachedValues::CVF_FORWARD_LENGTH);
        pcachedValues->fCachedForwardLength = afLength;
    }
}

void SetCachedEyeLevel(const Actor &arOwner, float afEyeLevel) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        pcachedValues->SetUpToDate(CachedValues::CVF_EYE_LEVEL);
        pcachedValues->fCachedEyeLevel = afEyeLevel;
    }
}

void SetCachedOwnerIsNPC(const Actor &arOwner, bool abVal) {
    CachedValues *pcachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (abVal) {
            pcachedValues->uiBooleanValues |= 2;
            pcachedValues->SetUpToDate(static_cast<CachedValues::Flags>(0x2000000));
        } else {
            pcachedValues->uiBooleanValues &= ~0x2;
            pcachedValues->SetUpToDate(static_cast<CachedValues::Flags>(0x2000000));
        }
    }
}

void SetCachedOwnerIsUndead(const Actor &arOwner, bool abVal) {
    CachedValues *pcachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (abVal) {
            pcachedValues->uiBooleanValues |= 4;
            pcachedValues->SetUpToDate(CachedValues::CVF_OWNER_IS_UNDEAD);
            return;
        } else {
            pcachedValues->uiBooleanValues &= 0xFFFFFFFB;
            pcachedValues->SetUpToDate(CachedValues::CVF_OWNER_IS_UNDEAD);
            return;
        }
    } else {
        return;
    }
}

}  // namespace CachedUtils

SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
SettingT<INISettingCollection> bForceJumpingFromGraph("bForceJumpingFromGraph:HAVOK", false);
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
SettingT<INISettingCollection> bVATSSmartCameraCheckDebug("bVATSSmartCameraCheckDebug:VATS", false);
SettingT<INISettingCollection> bDismemberOneLimb("bDismemberOneLimb:Combat", true);
SettingT<INISettingCollection> bDismemberRedressLimb("bDismemberRedressLimb:GamePlay", false);
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
SettingT<INISettingCollection> iMaxHiPerfCombatCount("iMaxHiPerfCombatCount:Combat", 4);
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
SettingT<INISettingCollection> bPlayStaggers("bPlayStaggers:Combat", true);
SettingT<INISettingCollection> bPlayHitLocationIdles("bPlayHitLocationIdles:Combat", true);
SettingT<INISettingCollection> bDisableNPCAttacks("bDisableNPCAttacks:Combat", false);
SettingT<INISettingCollection> bDisableAllGore("bDisableAllGore:General", false);
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
SettingT<INISettingCollection> bUseHitLocationAnim("bUseHitLocationAnim:Combat", true);
SettingT<INISettingCollection> bUseMovementBlockedPackage("bUseMovementBlockedPackage:General", false);
SettingT<INISettingCollection> bUseVelocityObstaclesSC("bUseVelocityObstacles:Pathfinding", true);
SettingT<INISettingCollection> bUseScreenSpaceControlsSC("bUseScreenSpaceMovement:Controls", true);
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:HeadTracking", false);
SettingT<INISettingCollection> iUpdateActorsPerFrame("iUpdateActorsPerFrame:HeadTracking", 10);
SettingT<INISettingCollection> fUpdateDelaySecondsMin("fUpdateDelaySecondsMin:HeadTracking", 1.0f);
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
SettingT<INISettingCollection> uiAnimationVariableCacheSizeS("uVariableCacheSize:Animation", 64u);

namespace {

SettingT<INISettingCollection> bAnimInterpEnableS("bAnimInterpEnable:Animation", true);
SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS("bFeedbackToGraphFromCharacterController:Animation", true);
SettingT<INISettingCollection> bHumanoidFootIKEnableS("bHumanoidFootIKEnable:Animation", true);
SettingT<INISettingCollection> bAllowGraphDrivenS("bAllowGraphDriven:Animation", true);

}  // namespace

SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
SettingT<INISettingCollection> uAwakeSoundTransitionTimeMS("uAwakeSoundTransitionTimeMS:Audio", 500u);
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);

SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation",
    0.06666667f);

namespace {

SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS("iMinBonesToGenerateWhileSitting:Animation", 5);
SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS("iMinBonesForForceMinimalBoneUpdate:Animation", 3);
SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph("bAssertOnBadMovementAngle:Animation", false);
SettingT<INISettingCollection> bUseAnimationBoneLOD("bUseAnimationBoneLOD:Animation", true);
SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC("fFollowerTeleportOffsetFudge:Pathfinding", 30.0f);

}  // namespace

namespace ActorItemEquipped {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ActorItemEquipped

namespace ActorKill {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ActorKill

namespace DisarmedEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace DisarmedEvent

namespace FactionRankChange {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace FactionRankChange

namespace AttachReference {

void RegisterSink(BSTEventSink<Event> *apSink) {
    BGSAttachReferenceEventSource.RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    BGSAttachReferenceEventSource.UnregisterSink(apSink);
}

void SendEvent(Event &arEvt) {
    BGSAttachReferenceEventSource.Notify(arEvt);
}

}  // namespace AttachReference

namespace AssaultCrime {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace AssaultCrime

namespace MurderCrime {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace MurderCrime

namespace GrandTheftHorse {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace GrandTheftHorse

namespace ActorSounds {

void ReleaseLivingSounds(Actor &arActor) {
    arActor.QExtra().EndCreatureAwakeSound();
    TESObjectACTIDefs::RadioReceiverData receiverData;
    if (arActor.GetCurrentReceiverData(receiverData))
        RadioManager::UnregisterRadioReceiver(arActor);
}

}  // namespace ActorSounds

namespace {

bool AliasAddPackagesToListFunc::QFoundAlias() {
    return bFoundAlias;
}

float CalcVelocityMult(TESRace *apRace) {
    if (apRace) {
        RACE_SIZE etargetSize = apRace->QRaceSize();
        float fmult = AiFormulas::GetWaterKnockdownMult(etargetSize);
        float fValue = fWaterKnockdownVelocity.uValue.f;
        return fValue * fmult;
    }
    float fOtherValue = AiFormulas::GetWaterKnockdownMult(RACE_SIZE_MEDIUM);
    float fNewValue = fWaterKnockdownVelocity.uValue.f;
    return fNewValue * fOtherValue;
}

}  // namespace

TESActorBase *Actor::GetActorBase() const {
    return static_cast<TESActorBase *>(data.pObjectReference);
}

void Actor::SetObjectReference(TESBoundObject *apObject) {
    TESObjectREFR::SetObjectReference(apObject);
    pRace = reinterpret_cast<TESRace *>(static_cast<TESObjectLIGH *>(data.pObjectReference)->QGodRays());
}

char Actor::GetLastTurn() {
    if (pCurrentProcess)
        return pCurrentProcess->GetLastTurn();
    return 0;
}

void Actor::SetLastTurn(char acVal) {
    if (pCurrentProcess)
        pCurrentProcess->SetLastTurn(acVal);
}

namespace {

DeathItemAdder::DeathItemAdder(Actor &arActor) : rActor(arActor), bAdded(false) {}

bool DeathItemAdder::QAdded() const {
    return bAdded;
}

}  // namespace

bool Actor::UsesLargeActorPathing() const {
    return pRace->QUsesLargeActorPathing();
}

bool Actor::QSupportsMountDirectControl() const {
    bool bResult = false;
    TESRace *data = pRace;
    if (data)
        bResult = data->QMountSupportsDirectControl();
    return bResult;
}

bool Actor::GetInjured() const {
    bool binjured = false;
    GetGraphVariable(FixedStrings::strInjured, binjured);
    return binjured;
}

bool Actor::GetRequiresIdleStop() const {
    bool bstop = 0 ? true : false;
    GetGraphVariable(19, bstop);
    return bstop;
}

void Actor::CalculateEssentialProtected() {
    bool bessential = false;
    bool bprotected = false;
    if (nLifeState != 4) {
        bool protectedOverridden = spExtraList->GetEssentialOverridden(bessential);
        bool essentialOverridden = spExtraList->GetProtectedOverridden(bprotected);
        if (!protectedOverridden || !essentialOverridden) {
            TESActorBase *pbase = spExtraList->GetLevCreaOriginalBase();
            if (!pbase)
                pbase = static_cast<TESActorBase *>(data.pObjectReference);
            if (pbase) {
                if (!protectedOverridden)
                    bessential = pbase->GetEssential();
                if (!essentialOverridden)
                    bprotected = pbase->GetProtected();
            }
            if (!bessential && !protectedOverridden)
                bessential = spExtraList->IsEssentialFromAlias();
            if (!bprotected && !essentialOverridden)
                bprotected = spExtraList->IsProtectedFromAlias();
        }
    }
    if (bessential)
        uiFlags |= 0x40000;
    else
        uiFlags &= ~0x40000;
    if (bprotected)
        uiFlags |= 0x80000;
    else
        uiFlags &= ~0x80000;
}

void Actor::SetProtected(bool abProtected) {
    if (abProtected)
        uiFlags |= 0x80000;
    else
        uiFlags &= ~0x80000;
}

void Actor::SetSceneRotationHeadTrack(bool abSceneHeadTrackRotation) {
    if (abSceneHeadTrackRotation)
        uiFlags |= 0x400000;
    else
        uiFlags &= ~0x400000;
}

void Actor::SetCrimeSearch(bool abCrimeSearch) {
    if (abCrimeSearch)
        uiFlags |= 0x1000000;
    else
        uiFlags &= ~0x1000000;
}

void Actor::SetMovingIntoLoadedArea(bool abMoving) {
    if (abMoving)
        uiFlags |= 0x2000000;
    else
        uiFlags &= ~0x2000000;
}

void Actor::SetNotShowOnStealthMeter(bool abShow) {
    if (abShow)
        uiFlags |= 0x4000000;
    else
        uiFlags &= ~0x4000000;
}

SEX Actor::GetSex() const {
    return static_cast<TESActorBase *>(data.pObjectReference)->GetSex();
}

bool Actor::IsAutoCalc() {
    return GetObjectReference()->IsAutoCalc();
}

bool Actor::CheckBreathTimer() {
    bool bretval = true;
    float ffullbreathtime = GamePlayFormulas::SwimBreathTime(*this);
    if (pCurrentProcess) {
        if (ffullbreathtime > pCurrentProcess->GetBreathTimer())
            bretval = false;
    }
    return bretval;
}

bool Actor::TryChangeSkyCellActorsProcessLevel() {
    TESObjectCELL *pparentCell = GetParentCell();
    if (Get3D() && (!pparentCell || !tes->IsCellLoaded(pparentCell, true) || OutsideSkyCellRange())) {
        Set3D(0, true);
        TESObjectREFR_Events::SendObjectLoaded(GetFormID(), false);
        ProcessLists::QInstance().AddActorToTempChangeList(GetFormTypeAsChar() == ACHR_ID ? this : 0);
        return true;
    }
    if (!Get3D() && !ModelLoader::QInstance().IsReferenceQueued(this) && pparentCell && tes->IsCellLoaded(pparentCell, true)
        && TESObjectCELL::CheckRefWants3D(pparentCell, this)) {
        ModelLoader::QInstance().QueueReference(this, tes->GetCellPriority(pparentCell, 0), true);
        ProcessLists::QInstance().AddActorToTempChangeList(GetFormTypeAsChar() == ACHR_ID ? this : 0);
        return true;
    }
    return false;
}

void Actor::DoMoveToHigh() {
    MovetoHigh();
    ProcessLists::QInstance().RemoveActorFromTempChangeList(this);
}

bool Actor::ShouldActorReset(unsigned int auiCurrentTime, bool abAllowHigh) {
    return ShouldReset(auiCurrentTime, abAllowHigh);
}

const char *Actor::GetRaceFullName() {
    TESRace *prace = GetRace();
    if (prace) {
        unsigned int result = prace->GetFullNameLength();
        if (result)
            return prace->GetFullName();
        return "";
    }
    return "";
}

TESWorldSpace *Actor::GetEditorLocationWorld() {
    TESForm *rdx = pEditorLocForm;
    TESWorldSpace *pworld = 0;
    if (rdx) {
        if (rdx->GetFormTypeAsChar() == WRLD_ID)
            pworld = static_cast<TESWorldSpace *>(rdx);
    }
    return pworld;
}

void Actor::SetEditorLocation() {
    TESObjectCELL *pcell = GetParentCell();
    EditorLocCoord = data.Location;
    EditorLocRot = data.Angle;
    TESWorldSpace *pworld = 0;
    if (pcell && pcell->GetInterior()) {
        pEditorLocForm = pcell;
    } else {
        pworld = GetWorldSpace();
        pEditorLocForm = pworld;
    }
    if (pcell) {
        pEditorLocation = pcell->GetLocation();
    } else if (pworld)
        pEditorLocation = pworld->GetLocationForWorldCoord(EditorLocCoord);
}

void Actor::SetEditorLocationForm(TESForm *apSpace) {
    Actor *obj = this;
    obj->pEditorLocForm = apSpace;
    TESForm *pForm = apSpace;
    if (apSpace) {
        if (apSpace->GetFormTypeAsChar() == CELL_ID)
            pForm = static_cast<TESObjectCELL *>(apSpace)->GetLocation();
        else
            pForm = static_cast<TESWorldSpace *>(apSpace)->GetLocationForWorldCoord(obj->EditorLocCoord);
        obj->pEditorLocation = static_cast<BGSLocation *>(pForm);
    }
}

bool Actor::HasEditorLocation() {
    return pEditorLocForm ? true : false;
}

bool Actor::GetEditorLocation(NiPoint3 &arOriginalLocation, NiPoint3 &arOriginalAngle, TESForm *&arpLocationForm, TESForm *apLocationForm) {
    if (!pEditorLocForm)
        return false;
    arOriginalLocation = EditorLocCoord;
    bool keepFullRotation;
    if (GetEditorDead()) {
        keepFullRotation = true;
    } else if (GetRace())
        keepFullRotation = GetRace()->IsImmobile();
    else
        keepFullRotation = false;
    arOriginalAngle = keepFullRotation ? NiPoint3(EditorLocRot.x, EditorLocRot.y, EditorLocRot.z) : NiPoint3(0.0f, 0.0f, EditorLocRot.z);
    arpLocationForm = pEditorLocForm;
    return true;
}

float Actor::GetAnimationMult() const {
    float fresult = fabsf(GetActorValue(ActorValue::QANIMATION_MULT())) * 0.01f;
    return fresult != 0.0f ? fresult : 1.0f;
}

int Actor::GetCurrentPackageProcedure() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcedureIndexRunning();
    return 0;
}

void Actor::SetActionComplete(bool abValue) {
    AIProcess *obj = pCurrentProcess;
    if (obj) {
        obj->SetCurrentActionComplete(abValue);
        pCurrentProcess->ClearMovementStopped();
    }
}

namespace {

QualifyAsCurrentPackage::QualifyAsCurrentPackage(Actor *apActor) : pActor(apActor), pResult(0) {}

}  // namespace

TESPackage *Actor::GetCurrentEditorPackage() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        TESPackage *ppack = pAIProcess->GetActorPackage().GetTESPackage();
        if (!ppack || ppack->IsInterruptPackage())
            return spExtraList->GetPackageExtra();
        return ppack;
    }
    return 0;
}

TESPackage *Actor::GetPackageSetAsPcurrent() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        TESPackage *ppack = pAIProcess->GetActorPackage().GetTESPackage();
        if (ppack) {
            bool r = ppack->IsInterruptPackage();
            if (r)
                return spExtraList->GetPackageExtra();
        }
        return ppack;
    }
    return 0;
}

bool Actor::IsRunningRunOnce() {
    return pCurrentProcess->IsRunningRunOnce();
}

BSPointerHandle<TESObjectREFR> Actor::GetCurrentPackageTarget() {
    BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle<21, 5>::hNull);
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        hRef = pAIProcess->GetActorPackage().GetTarget();
    return hRef;
}

bool Actor::GetLocationCleared() const {
    if (pEditorLocation)
        return pEditorLocation->QLocationCleared();
    return false;
}

void Actor::SetLastSeenTime(unsigned int auiForcedTime) {
    if (auiForcedTime == -1)
        iLastSeenTime = Calendar::QInstance().GetHoursPassed();
    else
        iLastSeenTime = auiForcedTime;
    if (HasLocationRefType(0)) {
        unsigned int uilastSeenTime = iLastSeenTime;
        BGSEncounterZone *pzone = GetEncounterZone();
        if ((pzone && pzone->QNeverReset()) || !GetRefRespawns())
            uilastSeenTime = -1;
        BGSLocation::SetRefMetaDataSeenTime(GetFormID(), uilastSeenTime);
    }
}

void Actor::SyncAIProcessToInventory() {}

void Actor::RemoveMiddleHighExtra() {
    spExtraList->SetBoneScaleMap(0);
}

TESClass *Actor::GetClass() {
    return static_cast<TESNPC *>(data.pObjectReference)->GetClass();
}

bool Actor::IsDead(bool abNotEssential) const {
    unsigned int state = nLifeState;
    if (abNotEssential) {
        switch (state) {
        case 1:
        case 2:
        case 5:
            return true;
        }
    } else {
        switch (state) {
        case 1:
        case 2:
        case 5:
        case 7:
            return true;
        }
    }
    return false;
}

bool Actor::IsKnockedOut() const {
    unsigned int extracted = nKnockState;
    if (extracted && extracted != 7)
        return true;
    return false;
}

bool Actor::IsKnockedDown() const {
    return nKnockState == 7;
}

bool Actor::IsAnimationDriven() const {
    bool bgraphVariableValue = false;
    bool bresult = false;
    if (GetGraphVariable(1, bresult) && bresult) {
        bgraphVariableValue = true;
    } else if (GetGraphVariable(0, bresult) && bresult)
        bgraphVariableValue = true;
    return bgraphVariableValue;
}

bool Actor::CalculateCachedOwnerIsUndead() const {
    TESForm *pkwUndead = BGSDefaultObjectManager::GetDefaultObject(DO_UNDEAD_KEYWORD);
    bool bresult = pkwUndead && pkwUndead->GetFormTypeAsChar() == KYWD_ID && HasKeywordDirect(static_cast<const BGSKeyword *>(pkwUndead));
    CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (bresult)
            pcachedValues->uiBooleanValues |= 4;
        else
            pcachedValues->uiBooleanValues &= ~0x4;
        pcachedValues->SetUpToDate(static_cast<CachedValues::Flags>(0x4000000));
    }
    return bresult;
}

void Actor::StopSneaking() {
    if (nStance == 1)
        PerformAction(48, 0);
}

void Actor::ClearMoveModeAll() {
    StopMoving(1.0f);
}

float Actor::GetRunSpeed() const {
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 28; ++i)
        maxSpeeds.Speeds[0][i] = 0.0f;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return maxSpeeds.Speeds[2][2];
    return 0.0f;
}

float Actor::CalculateCachedWidth() const {
    NiPoint3 boundMax = const_cast<Actor *>(this)->GetBoundMax();
    NiPoint3 boundMin = const_cast<Actor *>(this)->GetBoundMin();
    float fwidth = -boundMin.x;
    float fresult = BSMAX(boundMax.x, fwidth);
    fresult *= 2.0f;
    float fValue = 32.0f;
    if (fresult > 0.0f) {
        fValue = const_cast<Actor *>(this)->GetScale() * fresult;
        if (fValue <= 32.0f)
            fValue = 32.0f;
        AIProcess *pprocess = GetCurrentAIProcess();
        CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
        if (pcachedValues) {
            pcachedValues->fCachedWidth = fValue;
            pcachedValues->SetUpToDate(CachedValues::CVF_WIDTH);
        }
    }
    return fValue;
}

float Actor::CalculateCachedLength() const {
    NiPoint3 boundMax = GetBoundMax();
    NiPoint3 boundMin = GetBoundMin();
    float flength = -boundMin.y;
    float fresult = BSMAX(boundMax.y, flength);
    fresult *= 2.0f;
    float fValue = 32.0f;
    if (fresult > 0.0f) {
        fValue = GetScale() * fresult;
        if (fValue <= 32.0f)
            fValue = 32.0f;
        AIProcess *pprocess;
        pprocess = GetCurrentAIProcess();
        CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
        if (pcachedValues) {
            pcachedValues->fCachedLength = fValue;
            pcachedValues->SetUpToDate(CachedValues::CVF_LENGTH);
        }
    }
    return fValue;
}

float Actor::CalculateCachedForwardLength() const {
    NiPoint3 boundMax = GetBoundMax();
    NiPoint3 boundMin = GetBoundMin();
    float fresult;
    float length = boundMax.y;
    if (length - boundMin.y > 0.0f) {
        length *= GetScale();
        CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
        fresult = length;
        if (pcachedValues) {
            pcachedValues->fCachedForwardLength = length;
            pcachedValues->SetUpToDate(static_cast<CachedValues::Flags>(0x8000));
        }
    } else {
        fresult = 16.0f;
    }
    return fresult;
}

float Actor::GetStanceLookingHeight(const ActorStance &arStance) const {
    float fdirectAtHeight = const_cast<Actor *>(this)->GetStanceLocationHeight(STANCE_LOCATION_DIRECT_AT, arStance);
    if (fdirectAtHeight <= 0.0f) {
        AIProcess *holder = pCurrentProcess;
        if (holder) {
            fdirectAtHeight = holder->GetStanceHeight(arStance);
            if (fdirectAtHeight == 0.0f)
                fdirectAtHeight = const_cast<Actor *>(this)->GetHeight();
        } else {
            fdirectAtHeight = const_cast<Actor *>(this)->GetHeight();
        }
        fdirectAtHeight *= fActorLookingHeightMult.uValue.f;
    }
    return fdirectAtHeight;
}

bool Actor::IsPointSubmergedMoreThan(const NiPoint3 &aPoint, TESObjectCELL *apCell, float afHeight) const {
    return const_cast<Actor *>(this)->IsPointDeepUnderWater(aPoint, apCell, 0) >= afHeight;
}

float Actor::IsPointDeepUnderWater(const NiPoint3 &arPoint, TESObjectCELL *apCell,
    BSPointerHandle<TESObjectREFR> *aphOutWaterHandle) const {
    float fwaterHeight = 0.0f;
    if (apCell)
        apCell->GetWaterHeight(arPoint, fwaterHeight, aphOutWaterHandle);
    else
        fwaterHeight = GetRelevantWaterHeight();
    if (fwaterHeight > arPoint.z) {
        float factorHeight = const_cast<Actor *>(this)->GetHeight();
        if (factorHeight == 0.0f)
            return 0.0f;
        return (fwaterHeight - arPoint.z) / factorHeight;
    }
    return 0.0f;
}

PackageLocation *Actor::GetCurrentPackageLocation() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        TESPackage *ppack = pAIProcess->GetPackageThatIsRunning();
        if (ppack) {
            PackageLocation *pPackageLocation = ppack->GetPackageLocation();
            return pPackageLocation;
        }
        return 0;
    }
    return 0;
}

void Actor::ProcessMovementControllerMessages() {
    MovementControllerNPC *pMovementControllerNPC = spMovementController.GetPtr();
    if (pMovementControllerNPC) {
        MEM_CONTEXT eValue = etMemContextS;
        etMemContextS = MC_NM_MOVEMENT;
        MovementControllerNPC *pOtherMovementControllerNPC = spMovementController.GetPtr();
        pOtherMovementControllerNPC->ProcessMessages();
        etMemContextS = eValue;
    }
}

void Actor::UpdateMovement_ResetBumpTimer() {
    AIProcess *pAIProcess = pCurrentProcess;
    BUMP_TYPE result = pAIProcess->GetBumped();
    if (result == BUMP_TYPE_NONE) {
        AIProcess *pOtherAIProcess = pCurrentProcess;
        pOtherAIProcess->EndBumpTimer();
    }
}

void Actor::UpdateCombatControllerSettings() {
    if (IsInCombat())
        CheckInCombat();
}

bool Actor::ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData &arData, float afDelta,
    ActorMotionFeedbackOutput &arRetData) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (!pAIProcess)
        return false;
    if (bFeedbackToGraphFromCharacterControllerS.uValue.b)
        return pAIProcess->ComputeMotionFeedbackSpeedAndDirection(arData, afDelta, arRetData);
    return false;
}

bool Actor::UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput &arData) {
    AIProcess *pAIProcess = pCurrentProcess;
    bool bret = pAIProcess ? true : false;
    if (bret) {
        pAIProcess->SetDesiredSpeed(arData.fSpeed);
        pCurrentProcess->SetDirection(arData.fDirection);
    }
    return bret;
}

float Actor::GetDesiredSpeed() const {
    if (pCurrentProcess) {
        if (!IsOnMount())
            return pCurrentProcess->GetDesiredSpeed();
        return 0.0f;
    }
    return 0.0f;
}

float Actor::GetDirection() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetDirection();
    return 0.0f;
}

float Actor::GetPitch() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetPitch();
    return 0.0f;
}

float Actor::GetRoll() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetRoll();
    return 0.0f;
}

void Actor::DoGetRotationSpeed(NiPoint3 &arOutRotationSpeed) const {
    arOutRotationSpeed = NiPoint3::ZERO;
    if (pCurrentProcess) {
        arOutRotationSpeed.x = pCurrentProcess->GetPitchRotationSpeed();
        arOutRotationSpeed.y = pCurrentProcess->GetRollRotationSpeed();
        arOutRotationSpeed.z = pCurrentProcess->GetHeadingRotationSpeed();
    }
}

float Actor::GetPitchSpeed() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetPitchRotationSpeed();
    return 0.0f;
}

bool Actor::GetLookAt() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetLookAt();
    return false;
}

const NiPoint3 &Actor::GetLookAtLocation() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetLookAtLocation();
    return NiPoint3::ZERO;
}

unsigned int Actor::DoGetNumericID() const {
    return GetFormID();
}

bool Actor::GetWantSprinting() const {
    int iwantSprint = 0;
    GetGraphVariable(14, iwantSprint);
    return iwantSprint > 0;
}

void Actor::DoGetLocation(NiPoint3 &arRetLocation) const {
    arRetLocation = data.Location;
}

void Actor::DoGetEulerAngles(NiPoint3 &arRetAngles) const {
    float fValue = data.Angle.x;
    float fOtherValue = FLT_MAX;
    arRetAngles.x = fValue;
    float fNewValue = data.Angle.y;
    float fNextValue = arRetAngles.x;
    arRetAngles.y = fNewValue;
    float fLastValue = data.Angle.z;
    arRetAngles.z = fLastValue;
    if (fOtherValue == fNextValue)
        arRetAngles.x = 0.0f;
}

float Actor::DoGetMovementSpeed() const {
    const Actor *view = this;
    if (pCurrentProcess && !const_cast<Actor *>(view)->IsOnMount())
        return view->pCurrentProcess->GetDesiredSpeed();
    return 0.0f;
}

void Actor::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
    AIProcess *process = pCurrentProcess;
    arRetMovementRotation = process ? process->GetMovementRotation() : NiPoint3::ZERO;
}

IMovementState::CHARACTER_STATE Actor::DoGetCharacterState() const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bhkCharacterController *pcon = pAIProcess->GetCharController();
        if (pcon)
            return static_cast<IMovementState::CHARACTER_STATE>(pcon->GetState());
        return CS_ON_GROUND;
    }
    return CS_ON_GROUND;
}

bool Actor::ComputeCurrentMovementType(Movement::TypeData &arRetMovementTypeData) const {
    const BGSMovementType *pmoveType = GetMovementType();
    if (pmoveType) {
        TESRace *prace = GetRace();
        if (prace) {
            if (prace->GetMovementTypeDataForMovementType(pmoveType, arRetMovementTypeData)) {
                const_cast<Actor *>(this)->ModifyMovementTypeBasedOnCurrentState(arRetMovementTypeData);
                return true;
            }
            return false;
        }
    }
    return false;
}

float Actor::DoGetMovementRadius() const {
    const Actor *state = this;
    AIProcess *pprocess = GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues) {
        unsigned char flag = ~static_cast<int>(static_cast<unsigned char>(pcachedValues->iFlags));
        if (!(flag & 1))
            return pcachedValues->fCachedRadius;
    }
    return const_cast<Actor *>(state)->CalculateCachedRadius();
}

float Actor::DoGetMovementWidth() const {
    const Actor *state = this;
    AIProcess *pprocess = GetCurrentAIProcess();
    CachedValues *pcachedValues = static_cast<CachedValues *>(pprocess ? pprocess->QCachedValues() : 0);
    if (pcachedValues && !(static_cast<unsigned char>(~(pcachedValues->iFlags >> 1)) & 1))
        return pcachedValues->fCachedWidth;
    return const_cast<Actor *>(state)->CalculateCachedWidth();
}

float Actor::DoGetMovementLength() const {
    const Actor *state = this;
    AIProcess *pprocess = GetCurrentAIProcess();
    CachedValues *pcachedValues = static_cast<CachedValues *>(pprocess ? pprocess->QCachedValues() : 0);
    if (pcachedValues && !(static_cast<unsigned char>(~(pcachedValues->iFlags >> 2)) & 1))
        return pcachedValues->fCachedLength;
    return const_cast<Actor *>(state)->CalculateCachedLength();
}

float Actor::DoGetMovementPitch() const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bhkCharacterController *pcon = pAIProcess->GetCharController();
        if (pcon)
            return pcon->QPitchAngle();
        return 0.0f;
    }
    return 0.0f;
}

void Actor::DoGetLookingLocation(NiPoint3 &arLocation) const {
    arLocation = data.Location;
    arLocation.z = GetLookingHeight() + arLocation.z;
}

float Actor::DoGetPathingRadius() const {
    const Actor *actor = this;
    CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
    float radius;
    if (pcachedValues && !(static_cast<unsigned char>(~(pcachedValues->iFlags >> 1)) & 1))
        radius = pcachedValues->fCachedWidth;
    else
        radius = const_cast<Actor *>(actor)->CalculateCachedWidth();
    return radius * 0.5f + 5.0f;
}

bool Actor::DoGetFaceTargetAllowRoll() const {
    unsigned int extracted = nFlyState;
    if (extracted && extracted != 5)
        return true;
    return false;
}

bool Actor::DoIsHovering() const {
    return nFlyState == 3;
}

bool Actor::GetBlocking() const {
    bool bblocking = 0 ? true : false;
    GetGraphVariable(12, bblocking);
    return bblocking;
}

bool Actor::GetGraphSprinting() const {
    bool bsprinting = 0 ? true : false;
    GetGraphVariable(11, bsprinting);
    return bsprinting;
}

bool Actor::PopulateGraphProjectsToLoad(const NiAVObject *, BSScrapArray<BSStaticStringT<260> > &arProjectFilenameA) const {
    const char *pfilename = BGSAnimationSystemUtils::GetProjectForActor(*this);
    if (pfilename) {
        if (static_cast<unsigned char>(*pfilename)) {
            arProjectFilenameA.Add<char const *>(pfilename);
            return true;
        }
        return false;
    }
    return false;
}

bool Actor::GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &arBehaviorRootA) const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bool r = pAIProcess->GetSubGraphIdleManagerRoots(false, arBehaviorRootA);
        unsigned __int64 uiValue = r;
        if (static_cast<unsigned char>(uiValue))
            return true;
    }
    return false;
}

bool Actor::GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> &arBehaviorRootA) const {
    if (const_cast<Actor *>(this)->TESObjectREFR::GetBehaviorRootData(abOnlyCollectActiveRoots, arBehaviorRootA)) {
        AIProcess *process = pCurrentProcess;
        if (process && process->GetSubGraphRootData(abOnlyCollectActiveRoots, arBehaviorRootA, false))
            return true;
    }
    return false;
}

void Actor::ValidateNewPath(const MovementMessageNewPath &) {
}

bool Actor::ShouldSaveAnimationOnUnloading() const {
    return false;
}

bool Actor::ShouldPerformRevert() const {
    if (!tes->IsHandleInQueuedRefArray(const_cast<Actor *>(this)->GetHandle())) {
        if (!const_cast<Actor *>(this)->ShouldBeRagdolled())
            return true;
    }
    return false;
}

const BSFixedString &Actor::GetResponseString() const {
    return FixedStrings::strActorResponse;
}

bool Actor::ShouldUpdateAnimation() const {
    return uiFlags & 0x100 ? true : false;
}

bool Actor::GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspAnimGraphMgr) const {
    if (pCurrentProcess)
        return pCurrentProcess->GetAnimationGraphManager(arspAnimGraphMgr);
    return false;
}

namespace {

RemoveSinksVisitor::RemoveSinksVisitor(Actor &arActor) : rActor(arActor) {}

}  // namespace

void Actor::EventSuccessfullyProcessed() {
}

unsigned int Actor::GetGraphVariableCacheSize() const {
    return uiAnimationVariableCacheSizeS.uValue.i;
}

bool Actor::GetGraphVariableImpl(const BSFixedString &arVariable, bool &arbOut) const {
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(arVariable, arbOut))
            return true;
    }
    return false;
}

bool Actor::GetGraphVariableImpl(const BSFixedString &arVariable, int &ariOut) const {
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(arVariable, ariOut))
            return true;
    }
    return false;
}

bool Actor::GetGraphVariableImpl(const BSFixedString &arVariable, float &arfOut) const {
    AIProcess *process = pCurrentProcess;
    if (process) {
        BSAnimationGraphVariableCache *pvariableCache = process->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(arVariable, arfOut))
            return true;
    }
    return false;
}

bool Actor::GetGraphVariableImpl(unsigned int aGraphVarId, float &arOut) const {
    AIProcess *manager = pCurrentProcess;
    BSAnimationGraphVariableCache *pvariableCache = manager ? manager->GetVariableCache() : 0;
    return manager && pvariableCache && pvariableCache->GetGraphVariable(aGraphVarId, arOut);
}

bool Actor::GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pAIProcess->GetVariableCache();
        if (pvariableCache) {
            if (pvariableCache->GetGraphVariable(aGraphVarId, arOut))
                return true;
        }
    }
    return false;
}

bool Actor::GetGraphVariableImpl(unsigned int aGraphVarId, int &arOut) const {
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(aGraphVarId, arOut))
            return true;
    }
    return false;
}

void Actor::PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgrC) const {
    BSAnimationGraphManager *pAnimationGraphManager = aspAnimGraphMgrC.GetPtr();
    if (pAnimationGraphManager) {
        AnimationFileManagerSingleton *pAnimationFileManagerSingleton = &AnimationFileManagerSingleton::QInstance();
        if (pAnimationFileManagerSingleton)
            pAnimationFileManagerSingleton->UpdateForManager(aspAnimGraphMgrC);
        BSBehaviorGraphSwapSingleton *pBehaviorGraphSwapSingleton = &BSBehaviorGraphSwapSingleton::QInstance();
        if (pBehaviorGraphSwapSingleton)
            pBehaviorGraphSwapSingleton->UpdateForManager(*aspAnimGraphMgrC);
    }
}

void Actor::PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgrC) {
    if (!aspAnimGraphMgrC.GetPtr())
        return;
    BSBehaviorGraphSwapSingleton *dispatcher = &BSBehaviorGraphSwapSingleton::QInstance();
    if (dispatcher)
        dispatcher->UpdateForManager(*aspAnimGraphMgrC.GetPtr());
}

void Actor::PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgrC) {
    BSAnimationGraphManager *current = aspAnimGraphMgrC.GetPtr();
    if (current && &AnimationFileManagerSingleton::QInstance())
        AnimationFileManagerSingleton::QInstance().ClearAllUnclaimedLoadedIdlesForGraphManager(*current);
}

BSEventNotifyControl Actor::ProcessEvent(const BSActiveGraphIfInactiveEvent &, BSTEventSource<BSActiveGraphIfInactiveEvent> *) {
    return Continue;
}

BSEventNotifyControl Actor::ProcessEvent(const BGSInventoryListEvent::Event &arEvtC, BSTEventSource<BGSInventoryListEvent::Event> *apSrc) {
    return reinterpret_cast<TESObjectREFR *>(this)->TESObjectREFR::ProcessEvent(arEvtC, apSrc);
}

BSEventNotifyControl Actor::ProcessEvent(const BSMovementDataChangedEvent &, BSTEventSource<BSMovementDataChangedEvent> *) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (!pAIProcess)
        return Continue;
    pAIProcess->QueueUpdateMovmentTypeCache(true);
    return Continue;
}

BSEventNotifyControl Actor::ProcessEvent(const BSSubGraphActivationUpdate &arEventC, BSTEventSource<BSSubGraphActivationUpdate> *) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        if (arEventC.bActivatedC) {
            pAIProcess->ActivateSubGraphIdleManagerRoot(*this, arEventC.IdentifierC);
            return Continue;
        }
        pAIProcess->DeactivateSubGraphIdleManagerRoot(*this, arEventC.IdentifierC);
        return Continue;
    }
    return Continue;
}

void Actor::ReparentWeapon(const TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    if (apWeapon) {
        TaskQueueInterface *pTaskQueueInterface = TaskQueueInterface::GetInstance();
        pTaskQueueInterface->QueueReparentWeapon(this, apWeapon, aEquipIndex, abWeaponDrawn);
    }
}

void Actor::DoPostAnimationChannelUpdate() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        pAIProcess->RunQueuedAnimationActionAndAdjustments(*this);
}

bool Actor::IsCurrentPackage(TESPackage *apPack) {
    return (apPack == pCurrentProcess->GetActorPackage().GetTESPackage()) ? true : false;
}

void Actor::QueueUnequipObject(TESBoundObject *apObject, ObjectEquipParams &arParams) {
    if (pCurrentProcess && ShouldQueueEquipObject(apObject))
        pCurrentProcess->AddQueuedItem(this, false, apObject, arParams);
    else
        UnequipObject(apObject, arParams);
}

void Actor::SetEquipStateLocked(TESBoundObject *apObject, bool abLock) {
    TESObjectREFR::SetEquipStateLocked(apObject, abLock);
    if (pCombatController)
        pCombatController->SetInventoryDirty(true);
}

EquipActorOutfitItemsFunctor::EquipActorOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR &arInventoryOwner,
    bool abQueueItem) : TESObjectREFR::HandleOutfitItemsFunctor(auiOutfitID, arInventoryOwner), bQueueItem(abQueueItem) {
}

void Actor::DoTrap(TrapData &arTrapData) {
    HitData data;
    data.InitializeHitData(arTrapData, this);
    HitMe(data);
}

UnequipObjectFunctor::UnequipObjectFunctor(Actor *apActor) : pActor(apActor) {}

void UnequipObjectFunctor::operator()(const BGSObjectInstance &arObject, const BGSEquipSlot *apEquipSlot) {
    ActorEquipManager::QInstance().UnequipObject(pActor, arObject, 1, apEquipSlot, 0xFFFFFFFF, false, false, true, false, 0);
}

GetBestFoodItemFunctor::GetBestFoodItemFunctor() : pObj(0) {}

BSContainer::ForEachResult GetBestFoodItemFunctor::operator()(const BGSInventoryItem &arItem) {
    TESBoundObject *pBoundObject = arItem.QObject();
    if (pBoundObject) {
        if (pBoundObject->IsMagicItem()) {
            if (static_cast<MagicItem *>(arItem.QObject())->IsFood()) {
                pObj = arItem.QObject();
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        }
    }
    return BSContainer::Continue;
}

TESBoundObject *GetBestFoodItemFunctor::QObj() const {
    return pObj;
}

bool Actor::Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const {
    return pCurrentProcess && pCurrentProcess->Get3DUpdateFlag(aeFlag);
}

void Actor::Set3DUpdateFlag(RESET_3D_FLAGS aeFlag) {
    if (pCurrentProcess)
        pCurrentProcess->Set3DUpdateFlag(aeFlag);
}

void Actor::ClearAll3DUpdateFlags() {
    if (pCurrentProcess)
        pCurrentProcess->ClearAll3DUpdateFlags();
}

HasObjectsFunctor::HasObjectsFunctor(TESBoundObject *apObj, PACKAGE_OBJECT_TYPE aeObjectType, int aiNumber, AIProcess *apProcess,
                                     PACKAGE_OBJECT_TYPE aeMatchID) : pObj(apObj), eObjectType(aeObjectType), iNumber(aiNumber),
                                     pProcess(apProcess), eMatchID(aeMatchID), iAmount(0) {}

bool HasObjectsFunctor::QHasObjects() const {
    return iAmount >= iNumber;
}

PACKAGE_OBJECT_TYPE HasObjectsFunctor::QMatchID() const {
    return eMatchID;
}

void Actor::ClearFromEquippedItems(TESForm *apForm) {
    AIProcess *pproc = GetCurrentAIProcess();
    if (pproc)
        pproc->ClearEquippedItem(this, apForm, 0);
}

PutItemInReferenceFunctor::PutItemInReferenceFunctor(TESObjectREFR &arSourceRef, TESObjectREFR *apTargetRef, TESBoundObject *apObj,
                                                     int aiNumber) : rSourceRef(arSourceRef), pTargetRef(apTargetRef), pObj(apObj),
                                                     iNumber(aiNumber) {}

bool Actor::ShouldSteal(TESObjectREFR *apRef, TESBoundObject *apObj) {
    return false;
}

bool Actor::ShouldExamine(TESObjectREFR *apRef) {
    return false;
}

void Actor::InitPackageLocations(bool abUseInitialPackage) {
    InitPackageLocations(abUseInitialPackage, 0);
}

float Actor::GetActorValuePercentage(const ActorValueInfo &arInfo) const {
    float fbaseval = GetPermanentActorValue(arInfo);
    if (fbaseval != 0.0f)
        return GetActorValue(arInfo) / fbaseval;
    return 1.0f;
}

float Actor::GetActorValuePercentage(const ActorValueInfo &arInfo, float afValue) const {
    float fbaseval = GetPermanentActorValue(arInfo);
    if (fbaseval != 0.0f)
        return afValue / fbaseval;
    return 1.0f;
}

ANIM_GROUP_ENUM Actor::Dodge(unsigned char acMoveDir) {
    return ANIM_GROUP_NONE;
}

void Actor::ClearProcessAcquireList() {
    if (pCurrentProcess)
        pCurrentProcess->ClearAcquireList();
}

bool Actor::GetKillQueued() const {
    AIProcess *pointer = pCurrentProcess;
    if (pointer && pointer->GetKillQueued())
        return true;
    return false;
}

void Actor::SetKillQueued(bool abValue) {
    if (pCurrentProcess)
        pCurrentProcess->SetKillQueued(abValue);
}

bool Actor::GetRagdollInstant() const {
    AIProcess *ptr = pCurrentProcess;
    if (ptr) {
        if (ptr->GetRagdollInstant())
            return true;
    }
    return false;
}

void Actor::SetRagdollInstant(bool abValue) {
    if (pCurrentProcess)
        pCurrentProcess->SetRagdollInstant(abValue);
}

float Actor::GetSpeedBaseFromMoveMode(bool abForceFast, bool abForceSlow) const {
    return DenormalizeSpeed(const_cast<Actor *>(this)->GetNormalizedSpeedFromMoveMode(abForceFast, abForceSlow));
}

float Actor::GetPathGoalSpeed() const {
    return DenormalizeSpeed(const_cast<Actor *>(this)->GetNormalizedSpeedFromMoveMode(false, false));
}

float Actor::GetNormalizedAcceleration() const {
    float fValue = 1.0f;
    TESRace *prace = GetRace();
    if (prace) {
        if (prace->QAccelerateRate() != 0.0f)
            fValue /= prace->QAccelerateRate();
    }
    return fValue;
}

float Actor::GetNormalizedDeceleration() const {
    float fValue = 1.0f;
    TESRace *prace = GetRace();
    if (prace && prace->QDecelerateRate() != 0.0f)
        fValue /= prace->QDecelerateRate();
    return fValue;
}

float Actor::GetNormalizedAngleAcceleration() const {
    float fValue = 1.0f;
    TESRace *prace = GetRace();
    if (prace) {
        float divisor = prace->QAngleAccelerateRate();
        if (divisor != 0.0f)
            fValue /= divisor;
    }
    return fValue;
}

float Actor::GetMaxCarryWeight() {
    float fresult = GetActorValue(ActorValue::QCARRY_WEIGHT());
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::GET_MAX_CARRY_WEIGHT, this, &fresult);
    return fresult;
}

CalcEquippedWeightFunctor::CalcEquippedWeightFunctor(Actor *apOwner) : pOwner(apOwner), fTotal(0.0f) {}

float CalcEquippedWeightFunctor::QTotal() const {
    return fTotal;
}

void Actor::SetCriticalStage(ACTOR_CRITICAL_STAGE aeStage) {
    eCriticalStage = aeStage;
}

void Actor::ApplyCriticalStage() {
    if (Get3D())
        TaskQueueInterface::GetInstance()->QueueActorApplyCriticalStage(this);
}

void Actor::SetSpeakingAnimArchType(BGSKeyword *apAnimArchType) {
    if (pSpeakingAnimArchType != apAnimArchType) {
        if (!apAnimArchType)
            SetFaceToArchetypeExpression();
        pSpeakingAnimArchType = apAnimArchType;
    }
}

FindObjRefIDFunctor::FindObjRefIDFunctor(TESBoundObject *apObject, unsigned int aiID) : pObject(apObject), iID(aiID), bFound(false) {}

bool FindObjRefIDFunctor::QFound() const {
    return bFound;
}

float Actor::GetMaxHeadTrackDistance() const {
    const BGSKeyword *pkeywordDog = static_cast<const BGSKeyword *>(KeywordActorTypeDogDO_SC.QForm());
    if (pkeywordDog) {
        if (HasKeyword(pkeywordDog, GetInstanceData()))
            return fAIMaxHeadTrackDistanceFar.uValue.f;
    }
    if (pRace->QRaceSize() == RACE_SIZE_EXTRA_LARGE)
        return fAIMaxLargeCreatureHeadTrackDistance.uValue.f;
    return fAIMaxHeadTrackDistance.uValue.f;
}

float Actor::GetMaxHeadTrackDistanceFromPC() const {
    if (pRace->QRaceSize() == RACE_SIZE_EXTRA_LARGE)
        return fAIMaxLargeCreatureHeadTrackDistance.Float();
    return fAIMaxHeadTrackDistanceFromPC.Float();
}

float Actor::GetPercentVoiceDone() {
    Actor *pActor = this;
    float fper = pActor->fVoiceLengthTotal;
    float zero = 0.0f;
    if (fper > zero) {
        float b = pActor->fVoiceTimer;
        if (b > zero && b < fper)
            return (fper - b) / fper * 100.0f;
    }
    return zero;
}

void Actor::UpdateCommandState() {
    bool abstate;
    bool bResult;
    COMMAND_TYPE CVar;
    TESPackage *pPackage;
    unsigned __int64 uiValue;
    if ((!pCurrentProcess || (abstate = pCurrentProcess->GetCommandState(), !abstate))
        && (pPackage = pCurrentProcess->GetCommandPackage(), !pPackage))
        return;
    abstate = IsFollowing(pPlayer);
    if (abstate)
        pPlayer->UpdateCommandTimer();
    float fValue = pCurrentProcess->GetAwarePlayerTimer();
    if (fValue > 0.0f) {
        bResult = IsInCombat();
        if (!(!bResult || (CVar = pCurrentProcess->QCommandType(), !CVar)))
            pCurrentProcess->SetAwarePlayerTimer(0.0f);
        else
            pCurrentProcess->ModAwarePlayerTimer(appTimer.QDeltaSeconds() * -1.0f);
        fValue = pCurrentProcess->GetAwarePlayerTimer();
        if (0.0f >= fValue) {
            pCurrentProcess->SetCommandPackage(0);
            pCurrentProcess->SetCommandType(COMMAND_NONE);
            pCurrentProcess->SetDoingCommand(false);
            pCurrentProcess->ClearCurrentDataforProcess(this);
            pCurrentProcess->SetCurrentActionComplete(true);
            abstate = pCurrentProcess->CheckforNewPackage(this, true);
            if (!abstate)
                pCurrentProcess->SetProcedureEvalTimer(0.0f);
        }
    }
    CVar = pCurrentProcess->QCommandType();
    if (CVar == COMMAND_ATTACK && (uiValue = pPlayer->IsInCombat(), !uiValue) && (bResult = IsInCombat(), !bResult))
        pCurrentProcess->SetCommandType(COMMAND_NONE);
}

void Actor::SetAlert(bool abflag) {
    if (pCurrentProcess)
        pCurrentProcess->SetAlert(abflag);
}

bool Actor::GetAlert() {
    if (pCurrentProcess)
        return pCurrentProcess->GetAlert();
    return false;
}

namespace NavMeshMovement {

SettingT<INISettingCollection> bUseNavMeshForMovement("bUseNavMeshForMovement:Actor", true);
SettingT<INISettingCollection> fNotVisibleNavmeshMoveDist("fNotVisibleNavmeshMoveDist:Actor", 2048.0f);
SettingT<INISettingCollection> fVisibleNavmeshMoveDist("fVisibleNavmeshMoveDist:Actor", 4096.0f);

}  // namespace NavMeshMovement

bool Actor::IsContinuingPackageforPC() {
    if (pCurrentProcess)
        return pCurrentProcess->ContinuingPackageforPC();
    return false;
}

void Actor::SetIsContinuingPackage(bool abflag) {
    if (pCurrentProcess)
        pCurrentProcess->SetContinuingPackage(abflag);
}

void Actor::TriggerPain(bool abVoice, bool abBlur) {
    TaskQueueInterface::GetInstance()->QueueActorTriggerPain(this, abVoice, abBlur);
}

NiPoint3 Actor::GetStartingAngle() {
    NiPoint3 kPoint;
    kPoint.x = 0.0f;
    kPoint.y = 0.0f;
    kPoint.z = EditorLocRot.z;
    return kPoint;
}

NiPoint3 Actor::GetStartingLocation() {
    NiPoint3 kPoint;
    kPoint = EditorLocCoord;
    return kPoint;
}

void Actor::SetActorStartingPosition() {
    SetEditorLocation();
}

void Actor::WaitforPlayerAtJailMarker(TESObjectREFR *apPrisonMarker, bool abSetWaiting) {
    if (apPrisonMarker) {
        DoorTeleportData *ptel = apPrisonMarker->GetTeleport();
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spinsideprison(ptel->QLinkedDoor());
        if (spinsideprison) {
            DoorTeleportData *pinside = spinsideprison->GetTeleport();
            if (pinside) {
                TESObjectCELL *ptelcell = pinside->GetTeleportCell();
                TESWorldSpace *ptelworld = pinside->GetTeleportWorldSpace();
                const NiPoint3 &rRotation = pinside->GetTeleportRotation();
                const NiPoint3 &rPosition = pinside->GetTeleportPosition();
                WarpTo(rPosition, rRotation.z, 0.0f, ptelcell, ptelworld, true, false, false);
                TESPackage *pPackage = GetCurrentAIProcess()->GetActorPackage().GetTESPackage();
                if (pPackage) {
                    if (abSetWaiting)
                        pPackage->SetWaiting(true);
                    else
                        pPackage->SetWaiting(false);
                }
            }
        }
    }
}

SaveLoadMagicCasterVisitor::SaveLoadMagicCasterVisitor(Actor *apCastersOwner) : pCastersOwner(apCastersOwner), ucActiveCasters(0) {}

unsigned char SaveLoadMagicCasterVisitor::QActiveCasters() const {
    return ucActiveCasters;
}

bool SaveGameMagicCasterVisitor::operator()(MagicSystem::CastingSource aeCastingSource) {
    if (bTrackMode) {
        if (!pCastersOwner->GetMagicCasterAt(aeCastingSource))
            return true;
        ucActiveCasters |= static_cast<unsigned char>(1 << aeCastingSource);
        return true;
    }
    if (!(ucActiveCasters & 1 << aeCastingSource))
        return true;
    pCastersOwner->GetMagicCasterAt(aeCastingSource)->SaveGame(pBuffer);
    return true;
}

void SaveGameMagicCasterVisitor::TriggerSaveMode() {
    bTrackMode = false;
}

bool LoadGameMagicCasterVisitor::operator()(MagicSystem::CastingSource aeCastingSource) {
    if (ucActiveCasters & 1 << aeCastingSource)
        pCastersOwner->GetMagicCaster(aeCastingSource)->LoadGame(pBuffer);
    return true;
}

FinishLoadGameMagicCasterVisitor::FinishLoadGameMagicCasterVisitor(BGSLoadFormBuffer *apLoadGameBuffer) :
                                                                   pLoadGameBuffer(apLoadGameBuffer) {}

bool FinishLoadGameMagicCasterVisitor::operator()(MagicCaster *apCaster) {
    if (apCaster)
        apCaster->FinishLoadGame(pLoadGameBuffer);
    return true;
}

bool RevertSelectedSpellFunctor::operator()(MagicSystem::CastingSource aeCastingSource) {
    pCastersOwner->SetSelectedSpell(aeCastingSource, 0);
    return true;
}

void Actor::AddDynamicIdleCRC(unsigned int auiCRC) {
    if (pCurrentProcess)
        pCurrentProcess->AddDynamicIdleCRCImpl(auiCRC);
}

void Actor::GetPreviousDynamicIdleCRCS(unsigned int *apCRCA, unsigned int auiRequestSize) const {
    if (pCurrentProcess)
        pCurrentProcess->GetPreviousDynamicIdleCRCSImpl(apCRCA, auiRequestSize);
}

bool Actor::CalculateOffersServices() {
    CalculateCurrentVendorFaction();
    TESFaction *pFaction = pVendorFaction;
    bool bResult = false;
    if (pFaction) {
        if (pFaction->QHasItemsForSale())
            bResult = true;
    }
    return bResult;
}

bool Actor::GetOfferBarter() {
    CalculateCurrentVendorFaction();
    bool bResult = false;
    if (pVendorFaction && pVendorFaction->QHasItemsForSale())
        bResult = true;
    return bResult;
}

void Actor::SetReanimated(bool abFlag) {
    if (abFlag) {
        SetLifeState(ACTOR_LIFE_STATE_REANIMATE);
        return;
    }
    SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

void Actor::WarpActorAndFollowers(TESObjectREFR *apMarker, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible,
    bool abUpdateData) {
    TESObjectCELL *pObjectCELL = apMarker->GetParentCell();
    TESWorldSpace *r = apMarker->GetWorldSpace();
    TESWorldSpace *pWorldSpace = r;
    WarpActorAndFollowers(apMarker->GetLocationOnReference(), apMarker->GetAngleOnReference().z, 0.0f, pObjectCELL, pWorldSpace,
        abUseFollowerSpacing, abMoveFollowersEvenIfVisible, abUpdateData);
}

void Actor::WarpActorAndFollowers(const NiPoint3 &aLocation, float afAngle, float afPitch, TESObjectCELL *apCell,
    TESWorldSpace *apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData) {
    if (apCell || apWorldspace) {
        WarpTo(aLocation, afAngle, afPitch, apCell, apWorldspace, abUpdateData, false, false);
        WarpFollowers(aLocation, afAngle, afPitch, apCell, apWorldspace, abUseFollowerSpacing, abMoveFollowersEvenIfVisible);
    }
}

void Actor::ClearProcessItems() {
    AIProcess *target = pCurrentProcess;
    if (target)
        target->ClearEquippedItems(this);
}

void Actor::SetFaceGenGeomHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > &arhHandle) {
    pCurrentProcess->SetFaceGenGeomHandle(arhHandle);
}

const NiPoint3 &Actor::GetLocationOnActor() const {
    if (GetSwimming()) {
        if (const_cast<Actor *>(this)->GetRelevantWaterHeight() != -FLT_MAX) {
            AIProcess *pAIProcess = pCurrentProcess;
            if (pAIProcess)
                return pAIProcess->GetLocationOffsetByWaterLevel(*this);
            return GetLocationOnReference();
        }
        return GetLocationOnReference();
    }
    return GetLocationOnReference();
}

void Actor::OffsetLocationByWaterLevel(NiPoint3 &arLocation) const {
    arLocation = data.Location;
    if (GetParentCell() && GetParentCell()->HasWater()) {
        float fwaterHeight = GetRelevantWaterHeight() - 5.0f;
        float fheightDelta = GetHeight() * 0.75f + arLocation.z;
        if (!(fheightDelta >= fwaterHeight))
            arLocation.z = fheightDelta;
        else
            arLocation.z = fwaterHeight;
    }
}

NiMatrix3 &Actor::GetActorOrientation(const NiPoint3 &arRotation, NiMatrix3 &arOrientation) {
    float fValue = arRotation.y;
    float fOtherValue = arRotation.x;
    float fNewValue = arRotation.z;
    arOrientation.FromEulerAnglesZXY(fNewValue, fOtherValue, fValue);
    return arOrientation;
}

bool Actor::QDoubleGravity() {
    return pCurrentProcess ? (GetMoveMode() & 0x481) == 129 : false;
}

BSTSmallArray<IDLE_REPLAY_DELAY, 1> *Actor::GetReplayDelayArray() {
    if (pCurrentProcess)
        return pCurrentProcess->GetReplayDelayArray();
    return 0;
}

const BSTSmartPointer<MovementControllerNPC> &Actor::QMovementControllerNPC() const {
    return spMovementController;
}

void Actor::ForceMovementControllerToHigh() {
    ForceMovementControllerActive(true);
}

void Actor::ForceMovementControllerToNotHigh() {
    ForceMovementControllerActive(false);
}

ActorMover *Actor::GetCurrentActorMover() const {
    NiPointer<Actor> spmount;
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (GetInteraction(spinteraction) && spinteraction.GetPtr() && spinteraction->QInteractMethod() != RefrInteraction::PASSENGER_MOUNT)
        spinteraction->GetTargetAsActor(spmount);
    if (spmount && spmount != this)
        return spmount->GetCurrentActorMover();
    return pActorMover;
}

bool Actor::SetPathfindingGoal(BSPathingLocation &aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext memContext(MC_NM_PATH, true, __FILE__, __LINE__);
    BSPathingCell *pCell = &*aGoalLocation.GetCell();
    TESWorldSpace *pWorldSpace = static_cast<PathingCell *>(pCell)->GetWorldSpace();
    TESObjectCELL *pCell2 = static_cast<PathingCell *>(pCell)->GetCell();
    bool bSetGoal = GetCurrentActorMover()->SetGoal(aGoalLocation.GetLocation(), pCell2, pWorldSpace, afTargetRadius, apAvoidNodes);
    return bSetGoal;
}

bool Actor::SetPathfindingGoal(const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, float afTargetRadius,
    BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    return GetCurrentActorMover()->SetGoal(aGoalLocation, apCell, apWorldSpace, afTargetRadius, apAvoidNodes);
}

bool Actor::SetPathfindingGoal(TESObjectREFR *apReference, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    return GetCurrentActorMover()->SetGoal(apReference, afTargetRadius, apAvoidNodes);
}

bool Actor::SetPathfindingGoalAndAngle(const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace,
    float afAngleToFace, float afTargetRadius, float afAngleTolerance, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    return GetCurrentActorMover()->SetGoalAndAngle(aGoalLocation, apCell, apWorldSpace, afAngleToFace, afTargetRadius, afAngleTolerance,
        apAvoidNodes);
}

bool Actor::SetPathfindingGoalAndAngle(TESObjectREFR *apReference, float afTargetRadius, float afAngleTolerance,
    BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    return GetCurrentActorMover()->SetGoalAndAngle(apReference, afTargetRadius, afAngleTolerance, apAvoidNodes);
}

bool Actor::ComputeDistanceFromPathAndGoal(const BSPathingLocation &arLocation, DistanceFromPointToPathInfo &arRetDistanceInfo) const {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    return const_cast<Actor *>(this)->GetCurrentActorMover()->ComputeDistanceFromPathAndGoal(arLocation, arRetDistanceInfo);
}

bool Actor::GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest> &aspRetPathingRequest) const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->GetCurrentRequest(aspRetPathingRequest);
}

bool Actor::GetCurrentPathingSolution(BSTSmartPointer<BSPathingSolution> &aspRetPathingSolution) const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->GetCurrentSolution(aspRetPathingSolution);
}

bool Actor::GetCurrentPathfindingGoal(NiPoint3 &arRetLocation) {
    return GetCurrentActorMover()->GetCurrentGoal(arRetLocation);
}

bool Actor::GetCurrentPathfindingGoal(BSPathingLocation &arRetLocation) {
    return GetCurrentActorMover()->GetCurrentGoal(arRetLocation);
}

void Actor::BuildRequestForAnalysisOnly(const BSTSmartPointer<BSPathingRequest> &aspRequest, BSPathingLocation &aGoalLocation,
    float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    NiPointer<Actor> spactor;
    GetControllingActor(spactor);
    ActorMover::BuildRequest(spactor, aspRequest, aGoalLocation, afTargetRadius, apAvoidNodes, false);
}

void Actor::BuildRequest(const BSTSmartPointer<BSPathingRequest> &aspRequest, const NiPoint3 &aGoalLocation, TESForm *apSpace,
    float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool abWalkingExitsOnly) {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    TESObjectCELL *pcell = 0;
    TESWorldSpace *pworldSpace = 0;
    if (!apSpace) {
        pcell = GetParentCell();
        pworldSpace = GetWorldSpace();
    } else if (apSpace->GetFormTypeAsChar() == CELL_ID) {
        pcell = static_cast<TESObjectCELL *>(apSpace);
    } else if (apSpace->GetFormTypeAsChar() == WRLD_ID)
        pworldSpace = static_cast<TESWorldSpace *>(apSpace);
    NiPointer<Actor> spactor;
    GetControllingActor(spactor);
    spactor->BuildRequest(aspRequest, aGoalLocation, pcell, pworldSpace, afTargetRadius, apAvoidNodes, abWalkingExitsOnly);
}

bool Actor::IsPathValid() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->IsPathValid();
}

NiPoint3 Actor::GetNextNodeLocation() {
    GetCurrentActorMover();
    NiPoint3 kPoint;
    kPoint = NiPoint3::INFINITY_POINT3;
    return kPoint;
}

unsigned int Actor::GetCurrentNodeIndex() {
    GetCurrentActorMover();
    return 0;
}

bool Actor::GetNodeLocation(unsigned int aiIndex, NiPoint3 &arLocation) {
    GetCurrentActorMover();
    return false;
}

BSPathingLocation *Actor::GetFailedPathDestination() {
    GetCurrentActorMover();
    return 0;
}

void Actor::ClearPath() {
    AutoMemContext tempMemContext(MC_NM_PATH, false, __FILE__, __LINE__);
    GetCurrentActorMover()->ClearPath();
}

bool Actor::DidPathingFail() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->DidPathingFail();
}

bool Actor::IsPathingComplete() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->IsPathingComplete();
}

bool Actor::IsPathing() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->IsPathing();
}

bool Actor::IsStopping() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->IsStopping();
}

bool Actor::IsWaitingOnPath() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->IsWaitingOnPath();
}

bool Actor::IsWaitingForAvoidance() const {
    GetCurrentActorMover();
    return 0 != 0;
}

bool Actor::HasActivePath() const {
    ActorMover *pactorMover = GetCurrentActorMover();
    if (pactorMover->IsPathValid()) {
        if (!pactorMover->IsStopping())
            return true;
    }
    return false;
}

void Actor::SetLookAtTarget(const NiPoint3 &arPoint, float afAngleTolerance, float afNormalizedRotationSpeed,
    float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(arPoint, afAngleTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

void Actor::SetLookAtTarget(float afAngleToleranceCCW, float afAngleToleranceCW, const NiPoint3 &arPoint,
    float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(arPoint, afAngleToleranceCCW, afAngleToleranceCW, afNormalizedRotationSpeed,
        afNormalizedRotationAcceleration);
}

void Actor::SetLookAtTarget(float afAngle, float afAngleTolerance, float afNormalizedRotationSpeed,
    float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(afAngle, afAngleTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

bool Actor::HasLookAtTarget() const {
    return const_cast<Actor *>(this)->GetCurrentActorMover()->HasLookAtTarget();
}

void Actor::ClearLookAtTarget() {
    GetCurrentActorMover()->ClearLookAtTarget();
}

bool Actor::UseScreenSpaceMovement() const {
    if (PlayerCamera::QInstance().IsInFurnitureMode())
        return false;
    bool buseScreenSpace = static_cast<int>(nWeaponState) < 2 || static_cast<int>(nWeaponState) > 5;
    bool bit = uiFlags & 2 ? true : false;
    if (bit || buseScreenSpace) {
        if (bUseScreenSpaceControlsSC.uValue.b)
            return true;
    }
    return false;
}

bool Actor::ShouldPivotToFaceCamera() const {
    return false;
}

void Actor::ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject *apOldLimb, const NiTransform &aTrans) {
    BGSBodyPartData *pretVal = 0;
    if (BGSBodyPartData::pPlayerBodyPartData && QIsPlayer())
        pretVal = BGSBodyPartData::pPlayerBodyPartData;
    TESRace *prace = GetVisualsRace();
    if (!pretVal) {
        if (prace)
            pretVal = prace->GetBodyPartData();
        if (!pretVal)
            pretVal = BGSBodyPartData::pDefaultBodyPartData;
    }
    prace = GetVisualsRace();
    if (!pretVal || !GetParentCell())
        return;
    BGSBodyPart *pbodyPart = pretVal->GetBodyPart(aeLimbIndex);
    if (!pbodyPart || !pbodyPart->IsExplodablePart())
        return;
    if (prace->GetExplosion(pbodyPart)) {
        SpawnExplosionData data;
        data.pExplosionBase = prace->GetExplosion(pbodyPart);
        data.pCell = GetParentCell();
        data.Origin = aTrans.m_Translate;
        data.Rotation = apOldLimb->GetWorldTransform().m_Rotate;
        Explosion::SpawnExplosion(data);
    }
    if (prace->GetExplosionGenericDebris(pbodyPart) && prace->GetExplosionGenericDebrisCount(pbodyPart)) {
        TESObjectCELL *cell = GetParentCell();
        float scale = GetScale() * prace->GetExplosionGenericDebrisScale(pbodyPart);
        const_cast<BGSDebris *>(prace->GetExplosionGenericDebris(pbodyPart))->SpawnDebris(cell, aTrans.m_Translate,
            prace->GetExplosionGenericDebrisCount(pbodyPart), scale, this);
    }
}

bool Actor::RemoveDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRetarget) {
    SetLimbRemoved(aeLimb, true);
    NiNode *plimbRoot = pCurrentProcess->GetDamageNode(aeLimb);
    if (!plimbRoot)
        return false;
    plimbRoot->SetAppCulled(true);
    unsigned char registered = pLoadedData ? static_cast<unsigned char>(pLoadedData->iFlags) & 1 : 0;
    if (registered) {
        bhkWorld *world = pParentCell ? pParentCell->GetbhkWorld() : 0;
        RemoveCollisionFromChildren(world, *plimbRoot, aeLimb);
    }
    ProcessLists::QInstance().RemoveParticleTempEffectsFor3D(plimbRoot);
    if (abRetarget)
        Retarget3D(false);
    return true;
}

bool Actor::RestoreDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) {
    SetLimbRemoved(aeLimb, false);
    bool bResult = false;
    NiNode *plimbRoot = pCurrentProcess->GetDamageNode(aeLimb);
    if (plimbRoot) {
        plimbRoot->SetAppCulled(false);
        bhkWorld *phw = pParentCell->GetbhkWorld();
        if (phw)
            phw->AddObjects(plimbRoot, true, false, 0, true, 0);
        bResult = true;
    }
    return bResult;
}

bool Actor::HasFactionThatCaresAboutCrime(TESFaction *apFaction) {
    TESFaction *pmycrimefaction = GetCrimeTrackingFaction();
    if (pmycrimefaction) {
        if (pmycrimefaction == apFaction)
            return true;
        return pmycrimefaction->IsFactionInCrimeGroup(apFaction);
    }
    return false;
}

void Actor::ModFactionRank(TESFaction *apFaction, char acModify, bool abPC) {
    int iCurrRank;
    if (apFaction && (iCurrRank = GetFactionRank(apFaction, abPC), iCurrRank > -1)) {
        iCurrRank += acModify;
        if (iCurrRank < 0)
            iCurrRank = 0;
        SetFactionRank(apFaction, iCurrRank);
    }
}

ClearActorCachedFightReactionFunctor::ClearActorCachedFightReactionFunctor(Actor *apActor) : pActor(apActor) {}

FindHorsetoRideFunctor::FindHorsetoRideFunctor(Actor *apActor) : pActor(apActor), pHorse(0), bSteal(false) {}

void Actor::AddFaction(TESFaction *apFaction, int aiRank) {
    TESNPC *pnpc = static_cast<TESNPC *>(data.pObjectReference);
    if (pnpc->QUnique() && !pnpc->GetUsesLeveledTemplate(-1)) {
        pnpc->SetFactionRank(apFaction, aiRank);
    } else {
        AddChange(-2147483648);
        ExtraFactionChanges *pextra = spExtraList->GetFactionChangesExtra();
        if (!pextra) {
            spExtraList->AddFactionChangesExtra();
            pextra = spExtraList->GetFactionChangesExtra();
        }
        if (pextra)
            pextra->AddToFaction(apFaction, aiRank);
    }
    UpdateCachedFactionData();
}

void Actor::RemoveFaction(TESFaction *apFaction) {
    TESNPC *pnpc = static_cast<TESNPC *>(data.pObjectReference);
    bool bOwnFactionRanks = pnpc->QUnique();
    if (bOwnFactionRanks && !pnpc->GetUsesLeveledTemplate(0xFFFFFFFF)) {
        pnpc->SetFactionRank(apFaction, -1);
        if (pnpc->QCrimeFaction() == apFaction)
            pnpc->SetCrimeFaction(0);
    } else {
        AddChange(-2147483648);
        ExtraFactionChanges *pextra = spExtraList->GetFactionChangesExtra();
        if (!pextra) {
            spExtraList->AddFactionChangesExtra();
            pextra = spExtraList->GetFactionChangesExtra();
        }
        if (pextra) {
            pextra->ExpelFromFaction(apFaction);
            if (pextra->QCrimeFaction() == apFaction)
                pextra->SetCrimeFaction(0);
        }
    }
    if (apFaction == GetCrimeTrackingFaction())
        spExtraList->AddCrimeFaction(0);
    UpdateCachedFactionData();
}

namespace {

ProcessDamageImpactsVisitor::ProcessDamageImpactsVisitor(Actor *apActor) : pActor(apActor) {}

}  // namespace

bool Actor::SetPathfindingFlee(const BSTSmartPointer<PathingRequestFlee> &aspRequest) {
    return GetCurrentActorMover()->SetFlee(aspRequest);
}

bool Actor::SetPathfindingHide(const BSTSmartPointer<PathingRequestHide> &aspRequest) {
    return GetCurrentActorMover()->SetHide(aspRequest);
}

bool Actor::SetPathfindingLOSGoal(const BSTSmartPointer<PathingRequestLOS> &aspRequest) {
    return GetCurrentActorMover()->SetGoalFromLOSRequest(aspRequest);
}

bool Actor::SetPathfindingSafeStraightLine(const BSTSmartPointer<PathingRequestSafeStraightLine> &aspRequest) {
    return GetCurrentActorMover()->SetSafeStraightLine(aspRequest);
}

void Actor::SetActionSoundValue(int aiValue) {
    iActionValue = aiValue;
    fTimeronAction = fActorAlertSoundTimer.uValue.f;
}

void Actor::SetAttackOnSight(bool abAttack) {
    if (abAttack)
        uiFlags |= 0x8000;
    else
        uiFlags &= ~0x8000;
}

void Actor::SetEssential(bool abEssential) {
    if (abEssential)
        uiFlags |= 0x40000;
    else
        uiFlags &= ~0x40000;
}

void Actor::AddBackCrime(Crime *apCrime) {
    if (apCrime->QCrimeFaction())
        apCrime->QCrimeFaction()->SetPCAnEnemy(true, true);
    ProcessLists::QInstance().AddtoGlobalCrimeList(apCrime);
    if (apCrime->GetCriminal() == hPlayer) {
        ExtraDataList *object = &QExtra();
        float amount = Calendar::QInstance().GetHour();
        object->AddToPlayerCrimeList(apCrime, amount);
    }
}

void Actor::FadeIn() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        pAIProcess->FadeIn(this, false);
}

void Actor::FadeOut() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        pAIProcess->FadeOut(this, 0, false);
}

float Actor::GetHeading() const {
    return data.Angle.z;
}

float Actor::GetRadius() const {
    AIProcess *pprocess = GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    if (pcachedValues && !(static_cast<unsigned char>(~pcachedValues->iFlags) & 1))
        return pcachedValues->fCachedRadius;
    return CalculateCachedRadius();
}

float Actor::GetPathingRadius() const {
    AIProcess *pprocess = GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : 0;
    bool widthCached = pcachedValues && !(static_cast<unsigned char>(~(pcachedValues->iFlags >> 1)) & 1);
    float width = widthCached ? pcachedValues->fCachedWidth : CalculateCachedWidth();
    return width * 0.5f + 5.0f;
}

float Actor::GetFlightRadius() const {
    TESRace *prace = GetRace();
    if (prace) {
        float fretRadius = prace->QFlightRadius();
        return const_cast<Actor *>(this)->GetScale() * fretRadius;
    }
    return 0.0f;
}

float Actor::GetActorWidthOrRefDiameter() const {
    CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (!(static_cast<unsigned char>(~static_cast<int>(static_cast<unsigned char>(pcachedValues->iFlags >> 1))) & 1))
            return pcachedValues->fCachedWidth;
        return const_cast<Actor *>(this)->CalculateCachedWidth();
    }
    return const_cast<Actor *>(this)->CalculateCachedWidth();
}

float Actor::GetActorHeightOrRefBound() const {
    return GetHeight();
}

float Actor::GetWidth() const {
    CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
    if (pcachedValues) {
        if (!(static_cast<unsigned char>(~static_cast<int>(static_cast<unsigned char>(pcachedValues->iFlags >> 1))) & 1))
            return pcachedValues->fCachedWidth;
        return const_cast<Actor *>(this)->CalculateCachedWidth();
    }
    return const_cast<Actor *>(this)->CalculateCachedWidth();
}

float Actor::GetLength() const {
    CachedValues *pcachedValues = GetCurrentAIProcess() ? GetCurrentAIProcess()->QCachedValues() : 0;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_LENGTH) ? pcachedValues->fCachedLength : CalculateCachedLength();
}

FindNPCActorInFactionFunctor::FindNPCActorInFactionFunctor(TESFaction *apFaction) : pNPC(0), pActor(0), pFaction(apFaction) {}

bool Actor::IsTryingToEnterFurniture() const {
    return !(nInteractingState - 1 & 0xFFFFFFFD);
}

bhkCharacterController *Actor::GetCharController() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetCharController();
    return 0;
}

void Actor::StartFloating() const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bhkCharacterController *pcon = pAIProcess->GetCharController();
        if (pcon)
            pcon->SetTrueState(hknpCharacterState::HK_CHARACTER_USER_STATE_1);
    }
}

void Actor::StopFloating() const {
    AIProcess *obj = pCurrentProcess;
    if (obj) {
        bhkCharacterController *pcon = obj->GetCharController();
        if (pcon)
            pcon->SetTrueState(GetCCWantState(*this));
    }
}

void Actor::SetAvoidanceDisabled(bool abTF) {
}

unsigned int Actor::CheckHighDetail() {
    float fdistSq = GetDistanceSqFromPoint(pPlayer->GetLocationOnReference());
    float fmaxheadSq = pRace->QRaceSize() == RACE_SIZE_EXTRA_LARGE ? fAIMaxLargeCreatureHeadTrackDistance.uValue.f : fAIMaxHeadTrackDistanceFromPC.uValue.f;
    return fmaxheadSq * fmaxheadSq >= fdistSq;
}

int Actor::GetLastDayProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedDay();
    return -1;
}

int Actor::GetLastMonthProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedMonth();
    return -1;
}

int Actor::GetLastYearProcessed() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcessedYear();
    return -1;
}

float Actor::GetLastDateProcessed() {
    if (pCurrentProcess)
        return static_cast<float>(pCurrentProcess->GetLastDateProcessed());
    return -1.0f;
}

PROCESS_TYPE Actor::GetCurrentProcessType() const {
    AIProcess *rax = pCurrentProcess;
    if (rax)
        return rax->GetProcessLevelType();
    else
        return PROCESS_TYPE_NONE;
}

void Actor::InitLastTimeProcessed() {
    if (pCurrentProcess)
        pCurrentProcess->ComputeLastTimeProcessed();
}

void Actor::SetDelete(bool abDeleted) {
    TESObjectREFR::SetDelete(abDeleted);
    if (abDeleted)
        ProcessLists::QInstance().AddActorToTempChangeList(this);
}

bool Actor::DetachCharController() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bhkCharacterController *pcon = pAIProcess->GetCharController();
        if (pcon) {
            pcon->SetWorld(0);
            return true;
        }
        return false;
    }
    return false;
}

void Actor::GetLinearVelocity(NiPoint3 &arVelocity) const {
    AIProcess *obj = pCurrentProcess;
    if (obj) {
        bhkCharacterController *pcon = obj->GetCharController();
        if (pcon) {
            if (pcon->GetWorld()) {
                if (!const_cast<Actor *>(this)->IsDead(true)) {
                    arVelocity = pcon->CachedLinearVelocity;
                    return;
                }
            }
        }
    }
    const_cast<Actor *>(this)->TESObjectREFR::GetLinearVelocity(arVelocity);
}

bool Actor::IsInPlayerFollowerWarpRestrictedArea() const {
    bool retValue = false;
    TESObjectCELL *pCurrentCell = GetParentCell();
    if (pCurrentCell)
        retValue = pCurrentCell->PlayerFollowersCantWarpHere();
    TESWorldSpace *pCurrentWorldSpace = const_cast<Actor *>(this)->GetWorldSpace();
    if (pCurrentWorldSpace && !retValue)
        return pCurrentWorldSpace->PlayerFollowersCantWarpHere();
    return retValue;
}

void Actor::ModHeading(float afModAngle) {
    SetHeading(GetHeading() + afModAngle);
}

void Actor::SetLooking(float afAngle) {
    float fmaxLookingDown = (GetRace() ? GetRace()->QMaxPitch() : 90.0f) * DEG_TO_RAD;
    float fmaxLookingUp = -((GetRace() ? GetRace()->QMaxPitch() : 90.0f) * DEG_TO_RAD);
    NiPointer<Actor> sprider;
    if (GetRider(sprider)) {
        unsigned int type = sprider->nWeaponState;
        if (type - 3 <= 2)
            fmaxLookingDown = fMountedMaxLookingDown.uValue.f * DEG_1;
        fmaxLookingUp = -(fHorseMaxUpwardPitch.uValue.f * DEG_1);
    } else if (!PlayerCamera::QInstance().IsCameraDrivingLooking()) {
        SIT_SLEEP_STATE state = GetSitSleepState();
        if (state >= SIT_SLEEP_IS_SITTING && state <= SIT_SLEEP_WANT_TO_STAND)
            fmaxLookingDown = fSittingMaxLookingDown.uValue.f * DEG_1;
    }
    if (afAngle > fmaxLookingDown) {
        afAngle = fmaxLookingDown;
    } else if (afAngle < fmaxLookingUp)
        afAngle = fmaxLookingUp;
    if (QIsPlayer()) {
        float playerDown = -(fPlayerMaxLookDown.uValue.f * DEG_TO_RAD);
        float playerUp = -(fPlayerMaxLookUp.uValue.f * DEG_TO_RAD);
        if (afAngle > playerDown) {
            afAngle = playerDown;
        } else if (afAngle < playerUp)
            afAngle = playerUp;
    }
    SetAngleOnReferenceX(afAngle);
    if (QIsPlayer() || (sprider && sprider == pPlayer))
        pCurrentProcess->SetPitch(-data.Angle.x);
}

void Actor::ModLooking(float afModAngle) {
    SetLooking(afModAngle + data.Angle.x);
}

float Actor::GetBanking() const {
    return data.Angle.y;
}

void Actor::ModBanking(float afModAngleC) {
    TESRace *praceC = GetRace();
    afModAngleC += data.Angle.y;
    float fmaxBankingC;
    if (praceC)
        fmaxBankingC = praceC->QMaxRoll();
    else
        fmaxBankingC = 90.0f;
    fmaxBankingC *= DEG_TO_RAD;
    float negLimit = -fmaxBankingC;
    if (afModAngleC > fmaxBankingC) {
        afModAngleC = fmaxBankingC;
    } else if (afModAngleC < negLimit)
        afModAngleC = negLimit;
    SetAngleOnReferenceY(afModAngleC);
}

TESPackage *Actor::GetCurrentPackage() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetPackageThatIsRunning();
    return 0;
}

unsigned int Actor::GetChangeFlagsForPackage(TESPackage *apPackage) {
    return 0;
}

void Actor::AddChangeFlagsForPackage(TESPackage *apPackage) {
}

BSSoundHandle Actor::PlaySoundByEditorName(const char *apEditorName, bool abLoop, unsigned int aiSoundType, bool abAllowCopy) {
    BSSoundHandle kSoundHandle;
    kSoundHandle.Clear();
    BGSSoundDescriptorForm *psndDesc = BGSAudio::GetSoundDescriptor(apEditorName);
    if (psndDesc) {
        bool bhasObjToFollow;
        float fdistance;
        if (Get3D(false) && !(aiSoundType & 2)) {
            bhasObjToFollow = true;
            fdistance = BSAudioManager::QInstance().GetListenerDistance(data.Location);
        } else {
            bhasObjToFollow = false;
            fdistance = 0.0f;
        }
        BSAudioManager::QInstance().GetSoundHandle(kSoundHandle, *psndDesc, fdistance, aiSoundType, 0);
        if (bhasObjToFollow)
            kSoundHandle.SetObjectToFollow(Get3D());
        kSoundHandle.Play();
    }
    return kSoundHandle;
}

void Actor::DisplaySubTitleCallback(void *apContext, int) {
    TESForm *pform = GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
    if (pform) {
        unsigned char uiValue = pform->GetFormTypeAsChar();
        void *pData = uiValue == 65 ? pform : 0;
        if (pData)
            pform->IsActor()->SetSoundCallBack(3);
    }
}

void Actor::UpdatePackageStartLocation() {
    if (spExtraList->GetPackageStartLocation() && pCurrentProcess) {
        if (pCurrentProcess->GetPackageThatIsRunning())
            SetPackageStartLocation(GetWorldSpace(), GetParentCell(), data.Location, data.Angle.z);
    }
}

ActorKnowledge *Actor::GetActorKnowledge(Actor *apTarget) {
    if (pCurrentProcess)
        return pCurrentProcess->GetActorKnowledge(apTarget);
    return 0;
}

DetectionState *Actor::GetDetectionState(Actor *apTarget) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        ActorKnowledge *pknowledge = pAIProcess->GetActorKnowledge(apTarget);
        if (pknowledge)
            return pknowledge->QDetectionState();
        return 0;
    }
    return 0;
}

DetectionState *Actor::RequestDetectionState(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    if (apTarget && !GetCurrentProcessType()) {
        ActorKnowledge *pknowledge = pCurrentProcess->CreateActorKnowledge(this, apTarget);
        if (pknowledge)
            return pknowledge->RequestDetectionState(aePriority);
    }
    return 0;
}

bool Actor::AddDetectionListener(Actor *apTarget, DetectionListener *apListener, DETECTION_PRIORITY aePriority) {
    AIProcess *rax = pCurrentProcess;
    ActorKnowledge *pactorKnowledge;
    if (rax) {
        pactorKnowledge = rax->CreateActorKnowledge(this, apTarget);
        if (pactorKnowledge)
            pactorKnowledge->AddDetectionListener(apListener, aePriority);
    } else {
        pactorKnowledge = 0;
    }
    return pactorKnowledge != 0;
}

void Actor::RemoveDetectionListener(Actor *apTarget, DetectionListener *apListener) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        ActorKnowledge *pactorKnowledge = pAIProcess->GetActorKnowledge(apTarget);
        if (pactorKnowledge)
            pactorKnowledge->RemoveDetectionListener(apListener);
    }
}

bool Actor::CalculateLOS(TESObjectREFR *apTarget, float afFOV) {
    if (apTarget) {
        const Actor *ptargetActor = apTarget->IsActor();
        if (ptargetActor)
            return CalculateLOS(const_cast<Actor *>(ptargetActor), afFOV) ? true : false;
        NiPoint3 center;
        NiPoint3 hitLocation;
        NiPoint3 &rCenter = apTarget->GetObjectCenter(center);
        bool bresult = false;
        NiAVObject *phitObject = CalculateLOS(rCenter, hitLocation, afFOV);
        if (!phitObject || FindReferenceFor3D(phitObject) == apTarget)
            bresult = true;
        return bresult;
    }
    return false;
}

bool Actor::CalculateLOS(TESObjectREFR *apTarget, const NiPoint3 &arLOSLocation, float afFOV) {
    bool visible = false;
    if (apTarget) {
        NiPoint3 hitLocation;
        NiAVObject *phitObject = CalculateLOS(arLOSLocation, hitLocation, afFOV);
        if (!phitObject || FindReferenceFor3D(phitObject) == apTarget)
            visible = true;
    }
    return visible;
}

bool Actor::CalculateLOS(const NiPoint3 &arTargetLocation, float afFOV) {
    NiPoint3 hitLocation;
    bool bresult = true;
    if (CalculateLOS(arTargetLocation, hitLocation, afFOV)) {
        float dx = hitLocation.x - arTargetLocation.x;
        float dy = hitLocation.y - arTargetLocation.y;
        float dz = hitLocation.z - arTargetLocation.z;
        bresult = !(dx * dx + dy * dy + dz * dz >= 25.0f);
    }
    return bresult;
}

float Actor::CalculateViewDelta(const NiPoint3 &arPoint) const {
    NiPoint3 vec = arPoint - data.Location;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    float heading = vec.GetZAngleFromVector();
    float orientation = const_cast<Actor *>(this)->GetEyeHeading();
    return fabsf(GetAngleDelta(orientation, heading));
}

bool Actor::CanAimAtPoint(const NiPoint3 &arPoint, float afMaxRotation) const {
    if (CalculateAimDelta(arPoint) < afMaxRotation * 2.0f * 0.5f) {
        if (!GetHeadingFixed() || IsPointInCurrentAimCone(arPoint))
            return true;
    }
    return false;
}

float Actor::CalculateNormalizedLightLevel() const {
    float flightLevel = 0.0f;
    if (pCurrentProcess) {
        flightLevel = pCurrentProcess->GetActorLightLevel();
        pCurrentProcess->SetShouldCalculateLight();
        bool exterior;
        if (pParentCell && pParentCell->GetInterior()) {
            exterior = false;
        } else {
            exterior = true;
            TESWorldSpace *pworld = GetWorldSpace();
            if (pworld && pworld->QLightingTemplate())
                exterior = false;
        }
        float flightMult = iLightLevelMax.uValue.i;
        if (flightLevel >= flightMult)
            flightLevel = flightMult;
        float lightMultiplier = exterior ? fSneakLightExteriorMult.uValue.f : fSneakLightMult.uValue.f;
        flightLevel *= lightMultiplier;
    }
    return flightLevel;
}

TESPackage *Actor::CheckForCurrentAliasPackage() {
    bool bResult = IsDead(true);
    if (!bResult) {
        if (nLifeState != 4)
            return spExtraList->GetCurrentAliasPackage(this);
    }
    return 0;
}

void Actor::RequestStopHover() {
    RequestFlight();
}

bool Actor::HasRequestedStopHover() {
    return HasRequestedFlight();
}

void Actor::SetFlying(bool abFlying) {
    if (pCurrentProcess) {
        bhkCharacterController *pcon = pCurrentProcess->GetCharController();
        if (pcon) {
            bool wasFlying = pcon->GetState() == hknpCharacterState::HK_CHARACTER_FLYING;
            int state = abFlying ? 4 : 0;
            pcon->SetWantState(static_cast<hknpCharacterState::hknpCharacterStateType>(state));
            pcon->SetTrueState(static_cast<hknpCharacterState::hknpCharacterStateType>(state));
            if (wasFlying && !abFlying)
                ActorUtils::FixupCollisionForLandedFlyingActor(*this);
        }
    }
    spMovementController->SetFlying(abFlying);
}

BGSAnimationSequencer *Actor::GetSequencer() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetAnimationSequencer();
    return 0;
}

bool ClearMagicNodeVisitor::operator()(MagicCaster *apCaster) {
    if (apCaster)
        apCaster->ClearMagicNode();
    return true;
}

void Actor::SetCrimeGoldValue(TESFaction *apFaction, bool, unsigned int aiValue) {
    if (apFaction) {
        TESNPC *pNPC = static_cast<TESNPC *>(data.pObjectReference);
        apFaction->SetCrimeGoldValue(pNPC, aiValue);
    }
}

unsigned int Actor::ModCrimeGoldValue(TESFaction *apFaction, bool, int aiValue) {
    if (apFaction) {
        TESNPC *pNPC = static_cast<TESNPC *>(data.pObjectReference);
        apFaction->ModCrimeGoldValue(pNPC, aiValue);
    }
    return aiValue;
}

void Actor::RemoveCrimeGoldValue(TESFaction *apFaction, bool, int aiValue) {
    if (apFaction)
        apFaction->ModCrimeGoldValue(static_cast<TESNPC *>(data.pObjectReference), aiValue);
}

unsigned int Actor::GetCrimeGoldValue(const TESFaction *apFaction) const {
    if (apFaction)
        return const_cast<TESFaction *>(apFaction)->GetCrimeGoldValue(static_cast<const TESNPC *>(data.pObjectReference));
    return 0;
}

TESFaction *Actor::GetCrimeTrackingFaction() const {
    const TESFaction *pfaction = 0;
    if (!(uiFlags >> 16 & 1)) {
        ExtraFactionChanges *pmyextraFactions = spExtraList->GetFactionChangesExtra();
        if (pmyextraFactions)
            pfaction = pmyextraFactions->QCrimeFaction();
        if (!pfaction && !(pmyextraFactions && pmyextraFactions->bRemoveCrimeFaction)) {
            TESNPC *pnpc = static_cast<TESNPC *>(data.pObjectReference);
            if (pnpc)
                pfaction = pnpc->QCrimeFaction();
        }
        if (pfaction && GetFactionRank(pfaction, false) < 0)
            pfaction = 0;
    }
    return const_cast<TESFaction *>(pfaction);
}

void Actor::ResetGreetingTimer() {
    AIProcess *pAIProcess = pCurrentProcess;
    float fValue = fAIGreetingTimer.uValue.f;
    pAIProcess->SetGreetingTimer(fValue);
}

bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm &arIdle, const SubgraphIdentifier &arSubGraphID,
    const NiPoint3 &arTargetLocation, const NiPoint3 &arTargetOrient) {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clipData;
    IdleResultMovementData idleData;
    return AnimationSystemUtils::GetStoredClipInfoFromEvent(arSubGraphID, arIdle.QAnimEventName(), arIdle.QBehaviorGraphName(),
        clipData) && MovementTweenerAnimationUtils::GetAnimationMovementData(*this, arIdle.GetFormID(), arIdle.QAnimFileName(),
        clipData, idleData, true) && SetupTweenerForNextIdleTargetLocAndOrient(&idleData, arTargetLocation, arTargetOrient);
}

bool Actor::SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm &arIdle, const NiPoint3 &arTargetLocation,
    const NiPoint3 &arTargetOrient) {
    IdleResultMovementData idleData;
    BSScrapArray<InteractionUtils::InteractionData> interactionDataA;
    return InteractionUtils::GetInteractionDataForIdle(*this, arIdle, BSFixedString::QEmptyString(), interactionDataA)
        && MovementTweenerAnimationUtils::GetAnimationMovementData(*this, arIdle.GetFormID(), arIdle.QAnimFileName(),
        interactionDataA[0].ClipData, idleData, true) && SetupTweenerForNextIdleTargetLocAndOrient(&idleData, arTargetLocation,
        arTargetOrient);
}

TESNPC *Actor::GetNPC() const {
    return static_cast<TESNPC *>(data.pObjectReference);
}

bool Actor::IsUnique() const {
    TESNPC *pnpc = static_cast<TESNPC *>(GetOriginalObjectReference());
    if (pnpc) {
        if (pnpc->QUnique())
            return true;
    }
    return false;
}

BGSBodyPartData *Actor::GetBodyPartData() const {
    BGSBodyPartData *pretVal = BGSBodyPartData::pPlayerBodyPartData;
    BGSBodyPartData *sel = 0;
    if (pretVal && QIsPlayer())
        sel = pretVal;
    TESRace *prace = GetVisualsRace();
    if (!sel) {
        sel = 0;
        if (prace)
            sel = prace->GetBodyPartData();
        if (!sel)
            sel = BGSBodyPartData::pDefaultBodyPartData;
    }
    return sel;
}

void Actor::ComputenewRangeDistance() {
    float fmaxdist = pPlayer->GetDistanceFromReference(this, false, false);
    spExtraList->AddOverrideRangeExtra(fAIMinRangeOverrideMod.uValue.f * fmaxdist, fAIMaxRangeOverrideMod.uValue.f * fmaxdist);
    AddChange(-2147483648);
}

bool Actor::GetCommandState() {
    if (pCurrentProcess)
        return pCurrentProcess->GetCommandState();
    return false;
}

bool Actor::GetCommandWorkshopState() {
    if (pCurrentProcess)
        return pCurrentProcess->GetCommandWorkShopState();
    return false;
}

bool Actor::WouldDoPlayerAFavor(TESObjectREFR *apRef) {
    if (apRef) {
        if (apRef->CalculateWouldDoFavor(this))
            return false;
    }
    return true;
}

BSContainer::ForEachResult Actor::OnSetStaticPath(const MovementMessageSetStaticPath &arSetStaticPathMessage) {
    MovementControllerNPC *pMovementControllerNPC = spMovementController.GetPtr();
    if (pMovementControllerNPC)
        pMovementControllerNPC->SetStaticPathingState(arSetStaticPathMessage.QStaticPath());
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnJump(const MovementMessageJump &arJumpMessage) {
    Jump(arJumpMessage.QJumpHeight());
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnPathCleared(const MovementMessagePathCleared &) {
    if (!GetCurrentProcessType() && pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT
        && pCurrentProcess->GetApproachingAutoTeleportDoor())
        pCurrentProcess->ForceFadeToNormal(this);
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnCombatPathMovementMessage(const CombatPathMovementMessage &arMessage) {
    arMessage.ProcessMessage(this);
    return BSContainer::Continue;
}

namespace {

OnWarpToMultipleAdapter::OnWarpToMultipleAdapter(Actor &arActor) : rActor(arActor) {}

BSContainer::ForEachResult OnWarpToMultipleAdapter::operator()(const MovementMessageWarpToLocation &arMessage) {
    return rActor.OnWarpActor(arMessage);
}

}  // namespace

bool Actor::IsInSittingSleepingState(bool abIncludeMount) {
    bool bflag = false;
    if (abIncludeMount || !IsOnMount()) {
        unsigned int state = nInteractingState;
        if (state != 1 && state != 3) {
            if (GetSitSleepState())
                bflag = true;
        }
    }
    return bflag;
}

void Actor::SetPlayerResistingArrest(bool abChase, TESFaction *apFaction) {
    if (apFaction) {
        if (abChase) {
            apFaction->SetPCAnEnemy(true, true);
            pPlayer->pCurrentProcess->SetEndAlarm(false);
            pPlayer->pCurrentProcess->SetArrested(false);
            apFaction->SetUpResistArrestTimeStamp();
            return;
        }
        apFaction->RemoveResistArrestTimeStamp();
    }
}

bool Actor::CalculateBribeSuccess() {
    return pPlayer->GetGoldAmount() >= CalculateBribeAmount();
}

void Actor::MoveMountToMarker(Actor &arMount, TESObjectREFR &arMarker) {
    arMount.WarpTo(arMarker.GetLocationOnReference(), arMarker.GetAngleOnReference().z, 0.0f, arMarker.GetParentCell(),
        arMarker.GetWorldSpace(), true, false, false);
    arMount.InitiateDoNothingPackage();
}

void Actor::TakeRagdollFallDamage() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (!pAIProcess)
        return;
    bhkCharacterController *pcon = pAIProcess->GetCharController();
    if (!pcon)
        return;
    float ffallingDamage = CalcFallingDamage(*this, pcon->GetFallDistance(), 0.25f);
    if (ffallingDamage > 0.0f) {
        DoDamage(ffallingDamage, 0);
        if (QIsPlayer())
            TESObjectREFR_Events::SendOnPlayerFallLongDistance(ffallingDamage);
    }
}

void Actor::DeletePerks() {
    Perks *ptr = pPerks;
    if (ptr) {
        delete ptr;
        pPerks = 0;
        return;
    }
    pPerks = 0;
}

void Actor::AddPerkEntry(BGSPerkEntry *apPerkEntry) {
    if (pCurrentProcess)
        pCurrentProcess->AddPerkEntry(apPerkEntry);
}

void Actor::RemovePerkEntry(BGSPerkEntry *apPerkEntry) {
    if (pCurrentProcess)
        pCurrentProcess->RemovePerkEntry(apPerkEntry);
}

bool Actor::HasPerkEntries(unsigned char acEntryPoint) const {
    AIProcess *ptr = pCurrentProcess;
    if (ptr) {
        if (ptr->HasPerkEntries(acEntryPoint))
            return true;
    }
    return false;
}

void Actor::ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor &arVisitor) const {
    AIProcess *nested = pCurrentProcess;
    if (nested)
        nested->ForEachPerkEntry(acEntryPoint, arVisitor);
}

void Actor::UseSkill(const ActorValueInfo *, float, TESForm *) {
}

void Actor::ForceEditorLocation(BGSLocation *apLocation) {
    pEditorLocation = apLocation;
}

void Actor::InitValues() {
    static_cast<TESNPC *>(data.pObjectReference)->InitValues(false);
    ClearCachedActorValues(false);
    ClearBaseSkillsAndAttributes();
}

void Actor::SetHasChargenSkeleton(bool abChargen, bool abSetUpdateFlag) {
    unsigned int flags = uiMoreFlags;
    if (abChargen == static_cast<unsigned char>(flags >> 5 & 1))
        return;
    if (abChargen)
        flags |= 0x20;
    else
        flags &= ~0x20;
    uiMoreFlags = flags;
    if (!abSetUpdateFlag)
        return;
    AIProcess *target = pCurrentProcess;
    if (!target)
        return;
    target->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(55));
}

bool Actor::IsAimModifierActive() const {
    bool baimActive = false;
    bool baimEnabled = true;
    GetGraphVariable(31, baimActive);
    GetGraphVariable(32, baimEnabled);
    return baimActive && baimEnabled;
}

float Actor::GetAimHeading() const {
    float fresult = 0.0f;
    NiPoint3 actorRotation;
    GetActorRotation(actorRotation);
    if (actorRotation.x == 0.0f && actorRotation.y == 0.0f) {
        GetGraphVariable(22, fresult);
        return actorRotation.z - fresult;
    }
    float faimLooking = 0.0f;
    float faimHeading = 0.0f;
    if (QIsPlayer() && !pPlayer->Is3rdPersonVisible()) {
        faimLooking = 0.0f;
        faimHeading = GetLooking();
    } else if (GetGraphVariable(22, faimLooking) && GetGraphVariable(23, faimHeading)) {
        faimLooking = -faimLooking;
        faimHeading = -faimHeading;
    } else {
        return actorRotation.z;
    }
    NiPoint3 aimVector;
    CombatUtilities::CalculateHeadingVector(faimLooking, faimHeading, actorRotation, aimVector);
    return aimVector.GetZAngleFromVector();
}

float Actor::GetAimLooking() const {
    float fresult = 0.0f;
    if (QIsPlayer() && !pPlayer->Is3rdPersonVisible())
        return GetLooking();
    NiPoint3 actorRotation;
    GetActorRotation(actorRotation);
    if (actorRotation.x == 0.0f && actorRotation.y == 0.0f) {
        GetGraphVariable(23, fresult);
        return actorRotation.x - fresult;
    }
    float faimHeading = 0.0f;
    float faimLooking = 0.0f;
    if (QIsPlayer() && !pPlayer->Is3rdPersonVisible()) {
        faimHeading = 0.0f;
        faimLooking = GetLooking();
    } else {
        if (!GetGraphVariable(22, faimHeading) || !GetGraphVariable(23, faimLooking))
            return actorRotation.x;
        faimHeading = -faimHeading;
        faimLooking = -faimLooking;
    }
    NiPoint3 aimVector;
    CombatUtilities::CalculateHeadingVector(faimHeading, faimLooking, actorRotation, aimVector);
    return -(aimVector.z > -1.0f ? aimVector.z < 1.0f ? asinf(aimVector.z) : NI_HALF_PI : -NI_HALF_PI);
}

void Actor::SetMaximumAimHeadingAngles(float afHeadingMaxLeft, float afHeadingMaxRight) {
    SetGraphVariable(FixedStrings::strAimHeadingMaxLeft, afHeadingMaxLeft);
    SetGraphVariable(FixedStrings::strAimHeadingMaxRight, afHeadingMaxRight);
}

bool Actor::GetMaximumAimHeadingAngles(float &arfHeadingMaxLeft, float &arfHeadingMaxRight) const {
    bool baimActive = false;
    bool baimEnabled = true;
    GetGraphVariable(31, baimActive);
    GetGraphVariable(32, baimEnabled);
    bool bResult = false;
    if (baimActive && baimEnabled && GetGraphVariable(29, arfHeadingMaxLeft) && GetGraphVariable(30, arfHeadingMaxRight)) {
        float fDegreesToRadians = DEG_TO_RAD;
        arfHeadingMaxLeft *= fDegreesToRadians;
        arfHeadingMaxRight *= fDegreesToRadians;
        bResult = true;
    } else {
        arfHeadingMaxRight = 0.0f;
        arfHeadingMaxLeft = 0.0f;
    }
    return bResult;
}

bool Actor::GetMaximumAimLookingAngles(float &arfLookingMaxDown, float &arfLookingMaxUp) const {
    bool baimActive = false;
    bool baimEnabled = true;
    GetGraphVariable(31, baimActive);
    GetGraphVariable(32, baimEnabled);
    bool bResult = false;
    if (baimActive && baimEnabled && GetGraphVariable(FixedStrings::strAimLookingMaxDown, arfLookingMaxDown)
        && GetGraphVariable(FixedStrings::strAimLookingMaxUp, arfLookingMaxUp)) {
        float fDegToRad = DEG_1;
        arfLookingMaxDown *= fDegToRad;
        arfLookingMaxUp *= fDegToRad;
        bResult = true;
    } else {
        arfLookingMaxDown = arfLookingMaxUp = 0.0f;
    }
    return bResult;
}

bool Actor::GetMaximumAimAngles(float &arfHeadingMaxLeft, float &arfHeadingMaxRight, float &arfLookingMaxDown,
    float &arfLookingMaxUp) const {
    bool baimActive = false;
    bool baimEnabled = true;
    GetGraphVariable(31, baimActive);
    GetGraphVariable(32, baimEnabled);
    bool valid = false;
    if (baimActive && baimEnabled && GetGraphVariable(29, arfHeadingMaxLeft) && GetGraphVariable(30, arfHeadingMaxRight)
        && GetGraphVariable(FixedStrings::strAimLookingMaxDown, arfLookingMaxDown) && GetGraphVariable(FixedStrings::strAimLookingMaxUp,
        arfLookingMaxUp)) {
        float degreesToRadians = DEG_TO_RAD;
        arfHeadingMaxLeft = degreesToRadians * arfHeadingMaxLeft;
        arfHeadingMaxRight = degreesToRadians * arfHeadingMaxRight;
        arfLookingMaxDown = degreesToRadians * arfLookingMaxDown;
        arfLookingMaxUp = degreesToRadians * arfLookingMaxUp;
        valid = true;
    } else {
        arfHeadingMaxLeft = arfHeadingMaxRight = arfLookingMaxDown = arfLookingMaxUp = 0.0f;
    }
    return valid;
}

bool Actor::GetFreezeGraphLocomotionChannel() const {
    AIProcess *ptr = pCurrentProcess;
    if (ptr) {
        if (ptr->GetFreezeGraphLocomotionChannel())
            return true;
    }
    return false;
}

void Actor::FreezeGraphLocomotionChannel(bool abFreeze) {
    if (pCurrentProcess)
        pCurrentProcess->FreezeGraphLocomotionChannel(abFreeze);
}

bool Actor::GetFreezeGraphLocomotionEvents() const {
    AIProcess *ptr = pCurrentProcess;
    if (ptr) {
        if (ptr->GetFreezeGraphLocomotionEvents())
            return true;
    }
    return false;
}

void Actor::FreezeGraphLocomotionEvents(bool abFreeze) {
    if (pCurrentProcess)
        pCurrentProcess->FreezeGraphLocomotionEvents(abFreeze);
}

void Actor::StopAlarmOnActor() {
    EndInterruptPackage(false);
    AIProcess *pAIProcess = pCurrentProcess;
    pAIProcess->ClearActionHeadTrackTarget(this, true);
}

void Actor::ClearFurniture() {
    AIProcess *pproc = GetCurrentAIProcess();
    if (pproc)
        pproc->ClearFurniture(*this, SIT_SLEEP_COUNT);
}

bool Actor::EnterFurniture() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bool r = pAIProcess->SitOrSleep(*this);
        unsigned __int64 uiValue = r;
        if (static_cast<unsigned char>(uiValue))
            return true;
    }
    return false;
}

void Actor::SetIntimidatedbyPlayer(bool abIntimidate) {
    Actor *pActor = this;
    pActor->uiFlags &= ~0x400;
    if (abIntimidate) {
        unsigned int iday = AIProcess::QCurrentGameYear();
        int eax = AIProcess::QCurrentGameDay();
        eax += iAINumberDaysToStayIntimidated.uValue.i;
        iday <<= 4;
        iday |= AIProcess::QCurrentGameMonth();
        iday <<= 9;
        iday |= eax;
        pActor->iIntimidateBribeDayStamp = iday;
    } else {
        pActor->iIntimidateBribeDayStamp = 0x7FFFFFFF;
    }
}

void Actor::SetBribedbyPlayer(bool abBribe) {
    if (abBribe) {
        uiFlags |= 0x400;
        unsigned int iday = AIProcess::QCurrentGameYear();
        int eax = AIProcess::QCurrentGameDay();
        eax += iAINumberDaysToStayBribed.uValue.i;
        iday <<= 4;
        iday |= AIProcess::QCurrentGameMonth();
        iday <<= 9;
        iday |= eax;
        iIntimidateBribeDayStamp = iday;
    } else {
        uiFlags &= ~0x400;
        iIntimidateBribeDayStamp = 0x7FFFFFFF;
    }
}

namespace {

SettingT<INISettingCollection> fDecapInitialSpeed("fDecapInitialSpeed:Combat", 250.0f);

}  // namespace

void Actor::Disable() {
    if (QIsPlayer())
        return;
    unsigned int flags = GetFormFlags();
    unsigned char bit = flags >> 11;
    if (bit & 1)
        return;
    TaskQueueInterface::GetInstance()->QueueDisableReference(this);
    uiMoreFlags |= 0x400;
}

PROCESS_TYPE Actor::GetProcessLevel() const {
    AIProcess *rax = pCurrentProcess;
    if (rax)
        return rax->GetProcessLevelType();
    return PROCESS_TYPE_NONE;
}

void Actor::StartFurnitureScaleAnim(float afNewScale) {
    NiAVObject *p3D = Get3D();
    if (!p3D)
        return;
    NiTimeController *pcon = p3D->GetController(&BSSimpleScaleController::ms_RTTI);
    if (!pcon) {
        pcon = new BSSimpleScaleController;
        pcon->SetTarget(p3D);
    }
    static_cast<BSSimpleScaleController *>(pcon)->SetStartScale(Get3D()->GetLocalTransform().m_fScale);
    static_cast<BSSimpleScaleController *>(pcon)->SetEndScale(afNewScale);
    pcon->SetBeginKeyTime(fCellAppTime);
    static_cast<BSSimpleScaleController *>(pcon)->SetEndTime(fCellAppTime + (this == pPlayer ? fFurnitureScaleAnimDurationPlayer.uValue.f : fFurnitureScaleAnimDurationNPC.uValue.f));
    pcon->Start(fCellAppTime);
}

void Actor::ClearPerks() {
    if (pCurrentProcess)
        pCurrentProcess->ClearPerks();
}

void Actor::CombatStateActiveChange(bool abActive) {
    if (abActive) {
        BGSScene *pscene = GetCurrentScene();
        if (pscene)
            pscene->EvaluateOutsideActorAction(this, ACTOR_ACTION_COMBAT, false);
    }
}

namespace ActorSounds {

void StopAwakeSound(Actor &arActor) {
    BGSAwakeSoundData localData;
    if (arActor.QExtra().GetCreatureAwakeSound(localData) && !localData.eState)
        localData.hSound.Stop();
    localData.eState = BGSAwakeSoundData::ASD_STOPPED;
    arActor.AddChange(-2147483648);
    arActor.QExtra().SetCreatureAwakeSound(&localData);
}

}  // namespace ActorSounds

void Actor::SetAngryAtPlayer(bool abFlag) {
    unsigned int bit = uiFlags >> 11 & 1;
    if (abFlag != static_cast<unsigned char>(bit))
        pPlayer->ClearCachedFactionFightReaction(true);
    if (abFlag)
        uiFlags |= 0x800;
    else
        uiFlags &= ~0x800;
}

void Actor::CancelTeleportPathFadeOut() {
    if (!GetProcessLevel() && pCurrentProcess->GetFadeState() == AIProcess::FADE_OUT && pCurrentProcess->GetApproachingAutoTeleportDoor())
        pCurrentProcess->ForceFadeToNormal(this);
}

bool Actor::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen) const {
    if (pCurrentProcess)
        return pCurrentProcess->GetRagdollPenetrationUtil(arRagdollPen);
    return false;
}

bool Actor::IsMirrored() const {
    bool bmirrored = 0 ? true : false;
    GetGraphVariable(34, bmirrored);
    return bmirrored;
}

float Actor::CalcArmorRating(const BGSInventoryItem &arItem, unsigned int auiStackID) const {
    ActorUtils::ArmorRatingVisitorBase visitor(*this, true);
    visitor(arItem, auiStackID);
    return visitor.QArmorRating();
}

const BSTSmartPointer<BipedAnim> &Actor::GetBiped() const {
    return spBiped;
}

void Actor::SetBiped(const BSTSmartPointer<BipedAnim> &aspBiped) {
    BipedAnim *ptmp = spBiped.GetPtr();
    if (ptmp && spBiped != aspBiped.GetPtr()) {
        ptmp->Revert();
        DeferredDeleter::Add(spBiped);
    }
    spBiped = aspBiped;
}

namespace {

GetClothingValueVisitor::GetClothingValueVisitor(float afArmorScale, float afArmorBase) : fTotal(0.0f), fArmorScale(afArmorScale),
                                                 fArmorBase(afArmorBase) {}

}  // namespace

bool Actor::IsPlayingPathingInterruptibleIdle() const {
    bool bpathingInterruptibleIdle = 0 ? true : false;
    GetGraphVariable(8, bpathingInterruptibleIdle);
    return bpathingInterruptibleIdle;
}

void Actor::GetActorTransform(NiTransform &arOutTransform) const {
    NiPoint3 eulerAngles;
    const_cast<Actor *>(this)->GetActorRotation(eulerAngles);
    arOutTransform.m_Rotate.FromEulerAnglesZXY(eulerAngles.z, eulerAngles.x, eulerAngles.y);
    arOutTransform.m_Translate = data.Location;
    arOutTransform.m_fScale = const_cast<Actor *>(this)->GetScale();
}

bool Actor::GetPlayerActivated() {
    if (pCurrentProcess)
        return pCurrentProcess->GetPlayerActivated();
    return false;
}

bool Actor::IsReadyForAttach(const IO_TASK_PRIORITY &arePriority) const {
    AIProcess *pprocess = GetCurrentAIProcess();
    if (pprocess) {
        bool r = pprocess->AreInitialSubGraphsLoaded(*this, arePriority);
        if (!r)
            return r;
    }
    return true;
}

namespace {

const BSFixedString ManualGraphChange("bManualGraphChange");

}  // namespace

bool Actor::IsQuadruped() const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess) {
        bhkCharacterController *pcon = pAIProcess->GetCharController();
        if (pcon) {
            if (pcon->IsFlagSet(1))
                return true;
        }
    }
    return false;
}

bool Actor::ShouldApplyHelmetAudioEffect() const {
    BGSBodyPartDefs::LIMB_ENUM out;
    if (PowerArmor::QActorInPowerArmor(*this)) {
        out = BGSBodyPartDefs::LIMB_HEAD_1;
        return PowerArmor::IsLimbCoveredByPowerArmor(*this, out);
    }
    return false;
}

void Actor::OnArchetypeChanged(const BSFixedString &arNewArchetype) {
    AIProcess *target = pCurrentProcess;
    if (target)
        target->TransitionToExpression(*this, arNewArchetype);
}

void Actor::OnHeadInitialized() {
    SetFaceToArchetypeExpression();
    bool result = IsDead(false);
    if (result) {
        AIProcess *pAIProcess = pCurrentProcess;
        if (pAIProcess)
            pAIProcess->CloseEyesInstantly(*this);
    }
}

void Actor::GetWeight(NiPoint3 &arkWeight) const {
    static_cast<TESNPC *>(data.pObjectReference)->GetWeight(*this, arkWeight);
}

BGSMaterialType *Actor::GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb) {
    BGSMaterialType *pimpactedMaterial = 0;
    if (aeDamagedLimb != BGSBodyPartDefs::LIMB_NONE) {
        BGSBodyPartData *pretVal = GetBodyPartData();
        if (pretVal) {
            BGSBodyPart *ppart = pretVal->GetBodyPart(aeDamagedLimb);
            if (ppart && ppart->IsOnCripplePart() && ppart->QOnCrippleBloodImpactMaterial()) {
                TESRace *prace = GetVisualsRace();
                float fthreshhold = prace && prace->QUseSubsegmentDamage() ? static_cast<unsigned int>(iPartialCrippleAV.uValue.i) : 0.0f;
                if (GetActorValue(*ppart->QActorValue()) <= fthreshhold)
                    pimpactedMaterial = ppart->QOnCrippleBloodImpactMaterial();
            }
        }
    }
    if (!pimpactedMaterial) {
        TESRace *race = GetRace();
        if (PowerArmor::IsLimbCoveredByPowerArmor(*this, aeDamagedLimb))
            race = GetVisualsRace();
        if (race)
            return race->GetBloodImpactMaterial(aeDamagedLimb);
    }
    return pimpactedMaterial;
}

bool Actor::CanWarpOnPathFailure() const {
    const BGSKeyword *pKeyword = static_cast<const BGSKeyword *>(NoPathFailureWarpingKeyword_SC.QForm());
    bool result = HasKeywordDirect(pKeyword);
    bool bResult = !result;
    return bResult;
}

BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *Actor::GetBoneScaleMap(bool abRecreate, NiAVObject *apAlternate3D) {
    if (pCurrentProcess)
        return pCurrentProcess->GetBoneScaleMap(*this, abRecreate, apAlternate3D);
    return 0;
}

static const BSFixedString FXPickBoneBaseName("FXPickNode");
static const BSFixedString FXPickEndBaseName("FXPickEndNode");
static const BSFixedString FXPickBoneVariableName("FXPickNodeBlend");
static const BSFixedString FXPickBoneVariableType("FXPickNodeBlendWater");
SettingT<INISettingCollection> fFXPickMaxDistance("fFXPickMaxDistance:Display", 1000.0f);

void Actor::SetCanDoFavor(bool abCanDoFavor) {
    if (abCanDoFavor) {
        uiFlags |= 0x80;
        return;
    }
    uiFlags &= ~0x80;
    if (pPlayer->GetActorDoingPlayerCommand() == this) {
        SetCommandState(false, false);
        pPlayer->SetActorDoingPlayerCommand(0);
    }
}
