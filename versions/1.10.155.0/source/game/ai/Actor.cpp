#include <math.h>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkutilfunctions.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspatheventmanager.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingspace.h"
#include "bspathfinding/bspathmanager.local.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementsetgoal.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/imovementstaticavoider.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bspathfinding/movementmessagejump.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bspathfinding/movementparameters.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor.local.h"
#include "game/ai/actordef.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actormediator.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/animationeventhandlers.local.h"
#include "game/ai/bssimplescalecontroller.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/muzzleflash.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/movement/actormover.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementplanneragentwarp.h"
#include "game/ai/perks.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.h"
#include "game/ai/procedure.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/ai/tesactiondata.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "game/gameenums.h"
#include "game/magic/magiccaster.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/actorutils.h"
#include "game/misc/bgsmovieplayer.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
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
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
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
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesaiform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formulas/aiformulas.h"
#include "shared/havok/testraplistener.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bsclonepool.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"
#include "shared/sharedenums.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesanimgroupdef.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace { bool RemoveCollisionFromChildren(const bhkWorld *apWorld, NiNode &arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb); }
namespace BGSAudio { BGSSoundDescriptorForm *GetSoundDescriptor(const char *apFormName); }
extern SettingT<GameSettingCollection> fHorseMaxUpwardPitch;
extern SettingT<GameSettingCollection> fMountedMaxLookingDown;
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fPlayerMaxLookDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;
namespace DeferredDeleter { void Add(const BSTSmartPointer<BipedAnim> &aspBiped); }
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> iLightLevelMax;
extern BGSDefaultObject NoPathFailureWarpingKeyword_SC;
namespace TESObjectREFR_Events { void SendObjectLoaded(unsigned int auiFormID, bool abLoaded); }
extern SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC;
extern SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer;
extern float fCellAppTime;
namespace AnimationSystemUtils { bool GetStoredClipInfoFromEvent(const SubgraphIdentifier &arSubGraphIdentifier, const BSFixedString &arEventName, const BSFixedString &arGraphName, BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData); }
namespace MovementTweenerAnimationUtils { bool GetAnimationMovementData(const TESObjectREFR &arObjectToCheckC, unsigned int aIdleFormIDC, const BSFixedString &arDynamicAnimationFilenameC, const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipDataC, IdleResultMovementData &arOutMovementData, bool abRequireTweenability); }
extern SettingT<GameSettingCollection> iPartialCrippleAV;
namespace PowerArmor { bool IsLimbCoveredByPowerArmor(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arLimb); }
namespace InteractionUtils { bool GetInteractionDataForIdle(const TESObjectREFR &arActorC, const TESIdleForm &arIdleForm, const BSFixedString &arDynamicAnimationName, BSScrapArray<InteractionUtils::InteractionData> &arIdleDataA); }
namespace ActorUtils { bool FixupCollisionForLandedFlyingActor(Actor &arActor); }
extern MEM_CONTEXT etMemContextS;
extern SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC;
namespace CachedUtils { float GetCachedEyeLevel(const Actor &arOwner); }
namespace CachedUtils { void SetCachedWidth(const Actor &arOwner, float afWidth); }
namespace CachedUtils { void SetCachedLength(const Actor &arOwner, float afLength); }
namespace CachedUtils { void SetCachedForwardLength(const Actor &arOwner, float afLength); }
namespace AttachReference { extern BSTEventSource<AttachReference::Event> BGSAttachReferenceEventSource; }
namespace ActorSounds { void PlayWeaponIdleSound(const Actor &arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm &arIdleDesc); }
namespace RadioManager { void UnregisterRadioReceiver(TESObjectREFR &hrefToKill); }
namespace BGSAudio { BGSReverbParameters *QPlayerVoiceHelmetReverb(); }
namespace BGSAudio { const BGSAudioEffectChain *QPowerArmorHelmetEffectFP(); }
namespace BGSAudio { const BGSAudioEffectChain *QPowerArmorHelmetEffect(); }
extern SettingT<GameSettingCollection> fWaterKnockdownVelocity;
static const NiPoint3 DefaultMaxRotationSpeedMultS = NiPoint3(1.0f, 1.0f, 1.0f);
#undef BS_FILE
#define BS_FILE "AI\\Actor.cpp"
extern SettingT<INISettingCollection> bDisableAllGore;
namespace MovementUtils { bool CanStrafe(const Movement::MaxSpeeds &arCurrentMaxSpeeds); }
namespace InteractionUtils { const BGSKeyword *GetPassengerMountKeyword(); }
unsigned int SetFlag(unsigned int aFlag, unsigned int aSet, bool abTF);
namespace GamePlayFormulas { float SwimBreathTime(TESObjectREFR &arRef); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace GamePlayFormulas { float GetDifficultyMultiplier(DifficultyLevel aeDifficulty, const ActorValueInfo &arInfo, bool abToPC); }
extern unsigned int uiNumLegsToConsiderFullyCrippledSC;
Actor *GetControllingActor(Actor *apActor);
extern SettingT<GameSettingCollection> fActorLookingHeightMult;
namespace GamePlayFormulas { float GetActorFlyWalkSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking); }
namespace GamePlayFormulas { float GetActorFlyRunSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking, bool abSprinting); }
extern SettingT<INISettingCollection> bUseVelocityObstaclesSC;
extern SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch;
extern SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll;
extern const float fSmallAngleSpeedS;
namespace BGSAnimationSystemUtils { const char *GetProjectForActor(const Actor &arActorC); }
namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR> &spref); }
namespace DeferredDeleter { void Add(TESBoundObject *apObject); }
namespace DeferredDeleter { void Add(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraph); }
namespace DeferredDeleter { void Add(const NiPointer<NiAVObject> &aspActor3D); }
namespace DeferredDeleter { void Add(const NiPointer<BSTempEffect> &aspEffect); }
namespace DeferredDeleter { void Add(const NiPointer<QueuedFile> &aspQueuedFile); }
namespace DeferredDeleter { void Add(const NiPointer<BSCloneReserver> &aspCloneReserver); }
namespace DeferredDeleter { void Add(const MuzzleFlash *apFlash); }
namespace DeferredDeleter { void Add(const MovieResource &arResource); }
extern SettingT<INISettingCollection> uiAnimationVariableCacheSizeS;
extern BGSSaveLoadGame *pSaveLoadGame;
extern const char *PackageTypeNames[45];
BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon(TESForm *apActorForm);
bool BSCloseTo(float aA, float aB, float aEpsilon);
extern SettingT<GameSettingCollection> fFlyingActorDefaultTurningSpeed;
extern SettingT<GameSettingCollection> fActorDefaultTurningSpeed;
extern BGSDefaultObject KeywordActorTypeDogDO_SC;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar;
extern SettingT<GameSettingCollection> fAIMaxHeadTrackDistance;
extern PROCEDURE *Procedure_Action[];
namespace AIProcessUtils { bool UnLockDoorsatLocation(TESObjectREFR *apRef, __int64 aiFilterData); }
namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst, bool abTarget); }
namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &arActor, NiAVObject &ar3D, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget); }
namespace ActorUtils { NiAVObject *GetBodyPart3D(const BGSBodyPartData *apPartData, NiAVObject &arRoot, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget); }
namespace ActorUtils { NiAVObject *GetBodyPart3D(const TESObject &arObject, NiAVObject &arRoot, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abTarget); }
extern SettingT<INISettingCollection> bUseScreenSpaceControlsSC;
namespace FactionUtil { void IntegrateFactionArrays(BSTSmallArray<TESFaction *, 128> &arOutArray, const BSTArray<FACTION_RANK> &arFactions1, const BSTArray<FACTION_RANK> &arFactions2); }
namespace FactionUtil { void CopyFactionArray(BSTSmallArray<TESFaction *, 128> &arDest, const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &arFactionsA); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
extern SettingT<GameSettingCollection> fAIHorseSearchDistance;
extern SettingT<GameSettingCollection> fActorAlertSoundTimer;
extern SettingT<GameSettingCollection> fSubtitleSpeechDelay;
extern BSPointerHandle<Actor> hPlayer;
extern TESFaction *pFaction;
namespace bhkUtilFunctions { bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *apObject); }
extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
extern SettingT<GameSettingCollection> fAIForceGreetingTimer;
extern SettingT<GameSettingCollection> fAIGreetingTimer;
extern SettingT<GameSettingCollection> fAIMinRangeOverrideMod;
extern SettingT<GameSettingCollection> fAIMaxRangeOverrideMod;
PathingRequestFly *GetPtr(const BSTSmartPointer<PathingRequestFly> &aPtr);
PathingRequestFlyAction *GetPtr(const BSTSmartPointer<PathingRequestFlyAction> &aPtr);
PathingRequestFlyHover *GetPtr(const BSTSmartPointer<PathingRequestFlyHover> &aPtr);
PathingRequestFlyLand *GetPtr(const BSTSmartPointer<PathingRequestFlyLand> &aPtr);
PathingRequestFlyOrbit *GetPtr(const BSTSmartPointer<PathingRequestFlyOrbit> &aPtr);
CombatNavmeshSearch *GetPtr(const BSTSmartPointer<CombatNavmeshSearch> &aPtr);
IMovementPlayIdleResult *GetPtr(const BSTSmartPointer<IMovementPlayIdleResult> &aPtr);
MovementAgent *GetPtr(const BSTSmartPointer<MovementAgent> &aPtr);
MovementMessage *GetPtr(const BSTSmartPointer<MovementMessage> &aPtr);
BSResource::ICacheDriveOp *GetPtr(const BSTSmartPointer<BSResource::ICacheDriveOp> &aPtr);
CombatPathingRequest *GetPtr(const BSTSmartPointer<CombatPathingRequest> &aPtr);
BSPathingLOSMap *GetPtr(const BSTSmartPointer<BSPathingLOSMap> &aPtr);
BSPathingSolution *GetPtr(const BSTSmartPointer<BSPathingSolution> &aPtr);
BSPathingSpace *GetPtr(const BSTSmartPointer<BSPathingSpace> &aPtr);
const BSPathingDoor *GetPtr(const BSTSmartPointer<BSPathingDoor const > &aPtr);
BSNavmesh *GetPtr(const BSTSmartPointer<BSNavmesh> &aPtr);
BSPathingDoor *GetPtr(const BSTSmartPointer<BSPathingDoor> &aPtr);
PathingRequest *GetPtr(const BSTSmartPointer<PathingRequest> &aPtr);
BShkbAnimationGraph *GetPtr(const BSTSmartPointer<BShkbAnimationGraph> &aPtr);
BSPathingCell *GetPtr(const BSTSmartPointer<BSPathingCell> &aPtr);
BSPathingLockData *GetPtr(const BSTSmartPointer<BSPathingLockData> &aPtr);
BSPathingRequest *GetPtr(const BSTSmartPointer<BSPathingRequest> &aPtr);
BSMultiStreamInstanceTriShape *GetPtr(const BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount> &aPtr);
TBO_InstanceData *GetPtr(const BSTSmartPointer<TBO_InstanceData> &aPtr);
NavMesh *GetPtr(const BSTSmartPointer<NavMesh> &aPtr);
QueuedFile *GetPtr(const BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> &aPtr);
BSResource::SDirectory2::Cursor *GetPtr(const BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> &aPtr);
IMovementParameters *GetPtr(const BSTSmartPointer<IMovementParameters> &aPtr);
hkbAnimationBindingWithTriggers *GetPtr(const BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> &aPtr);
hkbBehaviorGraph *GetPtr(const BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> &aPtr);
BSResource::SDirectory2::Cursor *GetPtr(const BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &aPtr);
NiBinaryStream *GetPtr(const BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr> &aPtr);
PathingTaskData *GetPtr(const BSTSmartPointer<PathingTaskData> &aPtr);
extern SettingT<GameSettingCollection> fShouldersUnderwaterThreshold;
extern SettingT<GameSettingCollection> fJumpFallHeightMin;
extern SettingT<GameSettingCollection> fJumpFallHeightMult;
extern SettingT<GameSettingCollection> fJumpFallHeightExponent;
extern SettingT<GameSettingCollection> fJumpFallHeightMinNPC;
extern SettingT<GameSettingCollection> fJumpFallHeightMultNPC;
extern SettingT<GameSettingCollection> fJumpFallHeightExponentNPC;
namespace TESObjectREFR_Events { void SendOnPlayerFallLongDistance(float afDamage); }
extern SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated;
extern SettingT<GameSettingCollection> iAINumberDaysToStayBribed;
extern SettingT<GameSettingCollection> fZKeyHeavyWeight;
extern SettingT<GameSettingCollection> fArmorBaseFactor;

SettingT<INISettingCollection> bActorSelfShadowing("bActorSelfShadowing:Display", false);
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);

SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding",
    0.05f);

SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);

namespace {

BSSpinLock ChangeProcessLock;
const hkVector4f GetUpDownwardVelocity(0.0f, 0.0f, -1.0f, 0.0f);

}  // namespace

namespace CachedUtils {

float GetCachedRadius(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_RADIUS) ? pcachedValues->fCachedRadius : arOwner.CalculateCachedRadius();
}

float GetCachedWidth(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_WIDTH) ? pcachedValues->fCachedWidth : arOwner.CalculateCachedWidth();
}

float GetCachedLength(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_LENGTH) ? pcachedValues->fCachedLength : arOwner.CalculateCachedLength();
}

float GetCachedForwardLength(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_FORWARD_LENGTH) ? pcachedValues->fCachedForwardLength : arOwner.CalculateCachedForwardLength();
}

float GetCachedDPS(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_DPS) ? pcachedValues->fCachedDPS : arOwner.CalculateCachedDPS();
}

float GetCachedEyeLevel(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_EYE_LEVEL) ? pcachedValues->fCachedEyeLevel : arOwner.CalculateCachedEyeLevel();
}

bool GetCachedOwnerIsNPC(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_OWNER_IS_NPC) ? pcachedValues->QBooleanValue(CachedValues::BCV_OWNER_IS_NPC) : arOwner.CalculateCachedOwnerIsNPC();
}

bool GetCachedOwnerIsUndead(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_OWNER_IS_UNDEAD) ? pcachedValues->QBooleanValue(CachedValues::BCV_OWNER_IS_UNDEAD) : arOwner.CalculateCachedOwnerIsUndead();
}

void SetCachedRadius(const Actor &arOwner, float afRadius) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->fCachedRadius = afRadius;
        pcachedValues->SetUpToDate(CachedValues::CVF_RADIUS);
    }
}

void SetCachedWidth(const Actor &arOwner, float afWidth) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->fCachedWidth = afWidth;
        pcachedValues->SetUpToDate(CachedValues::CVF_WIDTH);
    }
}

void SetCachedLength(const Actor &arOwner, float afLength) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->fCachedLength = afLength;
        pcachedValues->SetUpToDate(CachedValues::CVF_LENGTH);
    }
}

void SetCachedForwardLength(const Actor &arOwner, float afLength) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->fCachedForwardLength = afLength;
        pcachedValues->SetUpToDate(CachedValues::CVF_FORWARD_LENGTH);
    }
}

void SetCachedEyeLevel(const Actor &arOwner, float afEyeLevel) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->fCachedEyeLevel = afEyeLevel;
        pcachedValues->SetUpToDate(CachedValues::CVF_EYE_LEVEL);
    }
}

void SetCachedOwnerIsNPC(const Actor &arOwner, bool abVal) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->SetBooleanValue(CachedValues::BCV_OWNER_IS_NPC, abVal);
        pcachedValues->SetUpToDate(CachedValues::CVF_OWNER_IS_NPC);
    }
}

void SetCachedOwnerIsUndead(const Actor &arOwner, bool abVal) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    if (pcachedValues) {
        pcachedValues->SetBooleanValue(CachedValues::BCV_OWNER_IS_UNDEAD, abVal);
        pcachedValues->SetUpToDate(CachedValues::CVF_OWNER_IS_UNDEAD);
    }
}

}  // namespace CachedUtils

SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
SettingT<INISettingCollection> bForceJumpingFromGraph("bForceJumpingFromGraph:HAVOK", false);
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
SettingT<INISettingCollection> bShowMissingLipWarnings("bShowMissingLipWarnings:MESSAGES", false);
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

const hkVector4f MinDynamicMotionLinVel(0.0f, 0.0f, 0.5f, 0.0f);
SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS("iMinBonesToGenerateWhileSitting:Animation", 5);
SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS("iMinBonesForForceMinimalBoneUpdate:Animation", 3);
SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph("bAssertOnBadMovementAngle:Animation", false);
SettingT<INISettingCollection> bUseAnimationBoneLOD("bUseAnimationBoneLOD:Animation", true);
SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC("fFollowerTeleportOffsetFudge:Pathfinding", 30.0f);

hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor &arActorC) {
    hknpCharacterState::hknpCharacterStateType echaracterWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
    if (arActorC.GetSwimming() && !PowerArmor::QActorInPowerArmor(arActorC))
        echaracterWantState = hknpCharacterState::HK_CHARACTER_USER_STATE_0;
    else if (arActorC.GetRace() && arActorC.GetRace()->DoesFloat())
        echaracterWantState = hknpCharacterState::HK_CHARACTER_USER_STATE_1;
    else if (arActorC.GetFlying())
        echaracterWantState = hknpCharacterState::HK_CHARACTER_FLYING;
    return echaracterWantState;
}

const float fDirectionToAngleSC[4] = { DEG_90, -DEG_90, 0.0f, DEG_180 };

}  // namespace

namespace ActorItemEquipped { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ActorItemEquipped

namespace ActorItemEquipped {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfEquip(const TESBoundObject *apItem, const Actor *apBy) {
    if (apBy && apBy->QIsPlayer())
        QEventSource().Notify(Event(apItem, apBy));
}

}  // namespace ActorItemEquipped

namespace ActorKill { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ActorKill

namespace ActorKill {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfKill(const Actor *apKiller, const Actor *apVictim) {
    QEventSource().Notify(Event(apKiller, apVictim));
}

}  // namespace ActorKill

namespace DisarmedEvent { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace DisarmedEvent

namespace DisarmedEvent {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfDisarmedEvent(const Actor *apAttacker, const Actor *apVictim) {
    if (apAttacker && apVictim)
        QEventSource().Notify(Event(apAttacker, apVictim));
}

}  // namespace DisarmedEvent

namespace FactionRankChange { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace FactionRankChange

namespace FactionRankChange {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfFactionRankChange(const Actor *apActor, const TESFaction *apFaction, char acNewRank) {
    QEventSource().Notify(Event(apActor, apFaction, acNewRank));
}

}  // namespace FactionRankChange

namespace AttachReference {

BSTEventSource<Event> BGSAttachReferenceEventSource;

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

namespace AssaultCrime { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace AssaultCrime

namespace AssaultCrime {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfAssaultCrime() {
    QEventSource().Notify(Event());
}

}  // namespace AssaultCrime

namespace MurderCrime { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace MurderCrime

namespace MurderCrime {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfMurderCrime() {
    QEventSource().Notify(Event());
}

}  // namespace MurderCrime

namespace GrandTheftHorse { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace GrandTheftHorse

namespace GrandTheftHorse {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfHorseTheft() {
    QEventSource().Notify(Event());
}

}  // namespace GrandTheftHorse

namespace WeaponHandlerHelper {

void WeaponDrawHandler(Actor &arActor) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess) {
        pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_ANIMATION);
        const bool bprocessingForceEquipC = pprocess->IsProcessingForceEquip();
        if (!arActor.GetWeaponMagicDrawn() || bprocessingForceEquipC) {
            pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_WEAPON_SWITCH);
            if (bprocessingForceEquipC)
                pprocess->SetProcessingForceEquip(false);
        }
    }
    arActor.SetWeaponMagicDrawn(true);
    if (pprocess) {
        pprocess->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
            arActor.ReparentWeapon(arEquippedWeapon.QWeapon(), arEquippedWeapon.QEquipIndex(), true);
            pprocess->NotifyInventoryEvent(ActorInventoryEvent(INVENTORY_EVENT_DRAW, arEquippedWeapon.QEquipIndex()));
            const BGSSoundDescriptorForm *pidle = arEquippedWeapon.QWeapon()->GetIdleSound(arEquippedWeapon.QWeapon().QInstanceData());
            if (pidle)
                ActorSounds::PlayWeaponIdleSound(arActor, arEquippedWeapon.QEquipIndex(), *pidle);
            return BSContainer::Continue;
        });

        if (arActor.QIsPlayer()) {
            pPlayer->ShowShield();
            pPlayer->EnableTorchLight();
        }
        if (PlayerCamera::QInstance().IsCameraTarget(arActor.GetActorHandle()) || arActor.IsOnMount())
            PlayerCamera::QInstance().ProcessWeaponDrawnChange(true);
    }
}

void WeaponSheatheHandler(Actor &arActor) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess && arActor.GetWeaponMagicDrawn())
        pprocess->SetWeaponBonesCulled(arActor, true, WEAPON_CULL_WEAPON_SWITCH);
    arActor.SetWeaponMagicDrawn(false);
    if (pprocess) {
        pprocess->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
            arActor.ReparentWeapon(arEquippedWeapon.QWeapon(), arEquippedWeapon.QEquipIndex(), false);
            pprocess->NotifyInventoryEvent(ActorInventoryEvent(INVENTORY_EVENT_SHEATH, arEquippedWeapon.QEquipIndex()));
            arEquippedWeapon.QData()->ReleaseSounds(false);
            return BSContainer::Continue;
        });

        if (arActor.QIsPlayer())
            pPlayer->EnableTorchLight();
    }
    if (PlayerCamera::QInstance().IsCameraTarget(arActor.GetActorHandle()) || arActor.IsOnMount())
        PlayerCamera::QInstance().ProcessWeaponDrawnChange(false);
}

}  // namespace WeaponHandlerHelper

namespace ActorSounds {

void PlayWeaponIdleSound(const Actor &arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm &arIdleDesc) {
    BSSoundHandle hweapIdle;
    arActor.GetCurrentAIProcess()->GetWeaponIdleSound(aEquipIndex, hweapIdle);
    if (!hweapIdle.IsValid()) {
        NiAVObject *p3dToFollow = arActor.Get3D();
        const float fdistance = p3dToFollow && !arActor.QIsPlayer() ? BSAudioManager::QInstance().GetListenerDistance(p3dToFollow->GetWorldTranslate()) : 0.0f;
        const unsigned int iplayerFlag = &arActor == pPlayer && PlayerCamera::QInstance().QIsIn1stPerson() ? 0x400 : 0;
        BSAudioManager::QInstance().GetSoundHandle(hweapIdle, arIdleDesc, fdistance, iplayerFlag, nullptr);
        hweapIdle.SetAssumeSuccess(true);
        hweapIdle.SetObjectToFollow(p3dToFollow);
    }
    if (!hweapIdle.IsPlaying()) {
        hweapIdle.Play();
        arActor.GetCurrentAIProcess()->SetWeaponIdleSound(aEquipIndex, hweapIdle);
    }
}

void ReleaseWeaponIdleSound(const Actor &arActor, BGSEquipIndex aEquipIndex, bool abImmediate) {
    BSSoundHandle hweapIdle;
    arActor.GetCurrentAIProcess()->GetWeaponIdleSound(aEquipIndex, hweapIdle);
    if (hweapIdle != BSSoundHandle::NullHandle) {
        if (hweapIdle.IsPlaying() && !abImmediate)
            hweapIdle.FadeOutAndRelease(500);
        else
            hweapIdle.Release(true);
        arActor.GetCurrentAIProcess()->SetWeaponIdleSound(aEquipIndex, BSSoundHandle::NullHandle);
    }
}

void ReleaseAllWeaponIdleSounds(const Actor &arActor, bool aImmediate) {
    AIProcess *pprocess = arActor.GetCurrentAIProcess();
    if (pprocess) {
        pprocess->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
            arEquippedWeapon.QData()->ReleaseSounds(aImmediate);
            return BSContainer::Continue;
        });
    }
}

void RefreshWeaponIdleSound(const Actor &arActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex) {
    ReleaseWeaponIdleSound(arActor, aEquipIndex, true);
    const BGSSoundDescriptorForm *pweaponIdleSound = arWeapon->GetIdleSound(arWeapon.QInstanceData());
    if (pweaponIdleSound)
        PlayWeaponIdleSound(arActor, aEquipIndex, *pweaponIdleSound);
}

void ReleaseLivingSounds(Actor &arActor) {
    arActor.QExtra().EndCreatureAwakeSound();
    TESObjectACTIDefs::RadioReceiverData receiverData;
    if (arActor.GetCurrentReceiverData(receiverData))
        RadioManager::UnregisterRadioReceiver(arActor);
}

void StopAllLoopingFireSounds(const Actor &arActor) {
    AIProcess *pproc = arActor.GetCurrentAIProcess();
    if (pproc) {
        pproc->ForEachEquippedWeapon([](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
            arEquippedWeapon.QData()->StopLoopingFireSounds();
            return BSContainer::Continue;
        });
    }
}

void ApplyVoiceEffects(const Actor &arActor, BSSoundHandle &arVoice, bool aFirstPerson) {
    if (arActor.ShouldApplyHelmetAudioEffect()) {
        if (&arActor == pPlayer && aFirstPerson) {
            if (BGSAudio::QPlayerVoiceHelmetReverb())
                arVoice.SetReverbIndex(1);
            arVoice.SetEffectChain(BGSAudio::QPowerArmorHelmetEffectFP());
        } else {
            if (BGSAudio::QPlayerVoiceHelmetReverb())
                arVoice.SetReverbIndex(0);
            arVoice.SetEffectChain(BGSAudio::QPowerArmorHelmetEffect());
        }
    }
}

}  // namespace ActorSounds

namespace {

AddPackagesToListFunc::AddPackagesToListFunc(BSScrapArray<TESPackage *> &arListA) : rListA(arListA) {}

BSContainer::ForEachResult AddPackagesToListFunc::VisitPackage(TESPackage *apPack) {
    if (apPack)
        AddUnique(rListA, apPack);
    return BSContainer::Continue;
}

BSContainer::ForEachResult AddPackagesToListFunc::operator()(TESPackage *apPack) {
    if (apPack)
        AddUnique(rListA, apPack);
    return BSContainer::Continue;
}

AliasAddPackagesToListFunc::AliasAddPackagesToListFunc(BSScrapArray<TESPackage *> &arListA, const TESPackage &arCurrentPackage)
    : rListA(arListA), rCurrentPackage(arCurrentPackage), bFoundAlias(false) {}

bool AliasAddPackagesToListFunc::QFoundAlias() {
    return bFoundAlias;
}

float CalcVelocityMult(TESRace *apRace) {
    RACE_SIZE etargetSize = apRace ? apRace->QRaceSize() : RACE_SIZE_MEDIUM;
    float fmult = AiFormulas::GetWaterKnockdownMult(etargetSize);
    return fWaterKnockdownVelocity.Float() * fmult;
}

MovementParameters DefaultMovementParametersS(1.0f, 2.0f, 2.0f, DefaultMaxRotationSpeedMultS, 2.0f);

}  // namespace

TESActorBase *Actor::GetActorBase() const {
    return static_cast<TESActorBase *>(GetObjectReference());
}

void Actor::SetObjectReference(TESBoundObject *apObject) {
    TESObjectREFR::SetObjectReference(apObject);
    pRace = GetNPC()->GetFormRace();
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

bool AddLevItemToActor(TESLevItem *apItem, Actor &arActor) {
    bool badded = false;
    if (apItem) {
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        apItem->CalculateCurrentFormList(arActor.GetLevel(), 1, calcobjA, LeveledListAllBelowForce::DEFAULT, true, nullptr, nullptr);
        for (unsigned int i = 0; i < calcobjA.QSize(); ++i) {
            TESBoundObject *pobject = calcobjA[i].pObject && calcobjA[i].pObject->IsBoundObject() ? calcobjA[i].pObject : nullptr;
            if (pobject) {
                badded = true;
                if (!calcobjA[i].ItemExtra.IsDefault()) {
                    BSTSmartPointer<ExtraDataList> spextra(new ExtraDataList());
                    calcobjA[i].ItemExtra.AddToExtraDataList(spextra, calcobjA[i].pObject);
                    arActor.AddObjecttoContainer(pobject, spextra, calcobjA[i].iCount, nullptr, IRR_NONE);
                } else {
                    arActor.AddObjecttoContainer(pobject, nullptr, calcobjA[i].iCount, nullptr, IRR_NONE);
                }
            }
        }
    }
    return badded;
}

DeathItemAdder::DeathItemAdder(Actor &arActor) : rActor(arActor), bAdded(false) {}

bool DeathItemAdder::QAdded() const {
    return bAdded;
}

BSContainer::ForEachResult DeathItemAdder::operator()(const BGSRefAlias &arRefAlias) {
    bAdded |= AddLevItemToActor(arRefAlias.GetDeathItem(), rActor);
    return BSContainer::Continue;
}

}  // namespace

void Actor::AddDeathItems() {
    AutoMemContext tempMemContext(MC_GAME_ACTOR, true, BS_FILE, 1990);
    bool badded = AddLevItemToActor(GetActorBase()->GetDeathItem(), *this);
    DeathItemAdder adder(*this);
    QExtra().ForEachAliasInExtraInstanceArray(adder);
    badded |= adder.QAdded();
    if (badded)
        InitScripts();
}

bool Actor::HasBlood() {
    if (bDisableAllGore.Bool() || IsChild() || eCriticalStage != ACS_NONE || (pRace->GetNoBloodDecal() && pRace->GetNoBloodSpray()) ||
        GetActorBase()->GetFlagBit(0x10000))
        return false;
    return true;
}

bool Actor::DoesSwim() const {
    return pRace->DoesSwim();
}

bool Actor::DoesWalk() const {
    return pRace->DoesWalk();
}

bool Actor::DoesFloat() const {
    return pRace->DoesFloat();
}

bool Actor::DoesFly() const {
    return pRace->DoesFly();
}

bool Actor::FightsInWater() const {
    bool bresult = GetRace()->FightsInWater();
    return bresult;
}

bool Actor::GoesOverWater() const {
    return GetRace()->GoesOverWater();
}

bool Actor::AvoidsRoads() const {
    return pRace->AvoidsRoads();
}

bool Actor::UsesLargeActorPathing() const {
    return pRace->QUsesLargeActorPathing();
}

bool Actor::DoesStrafe() {
    bool bresult = false;
    ForEachAnimationGraph([&](const BSTSmartPointer<BShkbAnimationGraph> &arspGraph) -> BSContainer::ForEachResult {
        if (arspGraph->GetGraphType() == BShkbAnimationGraph::GraphTypeName) {
            const BSTArray<BSFixedString> *ppossibleMovementStateArray = arspGraph->QPossibleStates();
            if (ppossibleMovementStateArray) {
                ppossibleMovementStateArray->ForEach([&](const BSFixedString &arMovementStateID) -> BSContainer::ForEachResult {
                    const BGSMovementType *pmovementType = BGSMovementType::GetMovementTypeFromID(arMovementStateID);
                    bresult = pmovementType && MovementUtils::CanStrafe(pmovementType->QDefaultMaxSpeeds());
                    return bresult ? BSContainer::Stop : BSContainer::Continue;
                });
            }
        }
        return bresult ? BSContainer::Stop : BSContainer::Continue;
    });
    return bresult;
}

bool Actor::IsHorse() const {
    return HasKeywordDirect(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_HORSE_KEYWORD)));
}

bool Actor::IsOnFlyingMount() const {
    NiPointer<Actor> spmount;
    return GetMount(spmount) && spmount->GetFlying();
}

bool Actor::IsBeingRiddenBy(Actor *apActor) const {
    bool breturn = false;
    if (IsBeingRidden() && apActor && apActor->QInteractingState() == IS_INTERACTING) {
        BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
        ForEachInteraction([&](BSTSmartPointer<RefrInteraction> aspInteraction) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (aspInteraction->QActorHandle() == hactor) {
                breturn = true;
                eresult = BSContainer::Stop;
            }
            return eresult;
        });
    }
    return breturn;
}

bool Actor::QSupportsMountDirectControl() const {
    return pRace ? pRace->QMountSupportsDirectControl() : false;
}

bool Actor::QMountCanEnterCombat() const {
    if (HasKeywordDirect(InteractionUtils::GetPassengerMountKeyword()))
        return true;
    return pRace ? pRace->QAllowMountCombat() : false;
}

bool Actor::CanFly() const {
    return pRace->DoesFly() && !GetInjured() && GetAllowedToFly() && !GetFlightBlocked() && GetActorValue(ActorValue::QHEALTH()) > 0.0f;
}

bool Actor::CanFlyHere() const {
    TESWorldSpace *pworldSpace = GetWorldSpace();
    return pworldSpace ? pworldSpace->QHasMaxHeightData() : false;
}

bool Actor::GetInjured() const {
    bool binjured = false;
    GetGraphVariable(FixedStrings::strInjured, binjured);
    return binjured;
}

void Actor::SetInjured(bool abValue) {
    SetGraphVariable(FixedStrings::strInjured, abValue);
}

bool Actor::GetRequiresIdleStop() const {
    bool bstop = false;
    GetGraphVariable(19, bstop);
    return bstop;
}

bool Actor::GetEssential(bool abIncludeProtected) const {
    bool bessential = QEssential();
    if (!bessential && abIncludeProtected)
        bessential = QProtected();
    return bessential;
}

void Actor::CalculateEssentialProtected() {
    bool bessential = false;
    bool bprotected = false;
    if (!IsReanimated()) {
        bool essentialOverridden = QExtra().GetEssentialOverridden(bessential);
        bool protectedOverridden = QExtra().GetProtectedOverridden(bprotected);
        if (!essentialOverridden || !protectedOverridden) {
            TESActorBase *pbase = QExtra().GetLevCreaOriginalBase();
            if (!pbase)
                pbase = GetActorBase();
            if (pbase) {
                if (!essentialOverridden)
                    bessential = pbase->GetEssential();
                if (!protectedOverridden)
                    bprotected = pbase->GetProtected();
            }
            if (!bessential && !essentialOverridden)
                bessential = QExtra().IsEssentialFromAlias();
            if (!bprotected && !protectedOverridden)
                bprotected = QExtra().IsProtectedFromAlias();
        }
    }
    SetEssential(bessential);
    SetProtected(bprotected);
}

void Actor::SetProtected(bool abProtected) {
    SetFlag(BOOL_PROTECTED, abProtected);
}

void Actor::SetSceneRotationHeadTrack(bool abSceneHeadTrackRotation) {
    SetFlag(BOOL_SCENE_HEADTRACK_ROTATION, abSceneHeadTrackRotation);
}

void Actor::SetCrimeSearch(bool abCrimeSearch) {
    SetFlag(BOOL_CRIME_SEARCH, abCrimeSearch);
}

void Actor::SetMovingIntoLoadedArea(bool abMoving) {
    SetFlag(BOOL_MOVING_INTO_LOADED_AREA, abMoving);
}

void Actor::SetNotShowOnStealthMeter(bool abShow) {
    SetFlag(BOOL_DO_NOT_SHOW_0N_STEALTH_METER, abShow);
}

bool Actor::CanKillMe(Actor *apActor) const {
    if (!IsReanimated() && (QEssential() || IsChild() || (QProtected() && (!apActor || !apActor->QIsPlayer()))))
        return false;
    return true;
}

SEX Actor::GetSex() const {
    return GetNPC()->GetSex();
}

SEX Actor::GetAnimationSex() const {
    SEX esex = SEX_MALE;
    TESRace *prace = GetVisualsRace();
    if (!prace || !prace->QIsUngendered()) {
        esex = GetSex();
        TESNPC *pnpc = GetNPC();
        if (pnpc && pnpc->QUseOppositeGenderAnimations())
            esex = esex == SEX_MALE ? SEX_FEMALE : SEX_MALE;
    }
    return esex;
}

bool Actor::IsAutoCalc() {
    return GetActorBase()->IsAutoCalc();
}

BGSTextureSet *Actor::GetBloodDecalTexture(BGSImpactDataSet *pWeaponImpactDataSet, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb) {
    if (pWeaponImpactDataSet) {
        TESRace *prace = GetVisualsRace();
        if (!prace->GetNoBloodDecal()) {
            BGSMaterialType *pmat = GetBloodImpactMaterial(aeDamagedLimb);
            if (pmat) {
                BGSImpactData *pdata = pWeaponImpactDataSet->GetImpactData(pmat);
                if (pdata)
                    return pdata->GetDecalTextureSet();
            }
        }
    }
    return nullptr;
}

const char *Actor::GetBloodSprayModel(BGSImpactDataSet *pWeaponImpactDataSet, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb) {
    if (IsChild())
        return nullptr;

    const char *presult = nullptr;
    if (pWeaponImpactDataSet) {
        TESRace *prace = GetVisualsRace();
        if (!prace->GetNoBloodSpray()) {
            BGSMaterialType *pmat = GetBloodImpactMaterial(aeDamagedLimb);
            if (pmat) {
                BGSImpactData *pdata = pWeaponImpactDataSet->GetImpactData(pmat);
                if (pdata)
                    presult = pdata->GetModel();
            }
        }
    }
    return presult;
}

bool Actor::HasNoRumors() {
    ExtraHasNoRumors *pextra = static_cast<ExtraHasNoRumors *>(QExtra().GetExtraData(EXTRA_NO_RUMORS));
    if (pextra)
        return pextra->bNoRumors;
    return GetActorBase()->GetNoRumors();
}

bool Actor::SwimsOnly() const {
    return !pRace->DoesWalk() && pRace->DoesSwim() && !pRace->DoesFly();
}

bool Actor::BreathesUnderwater() {
    return GetActorValue(ActorValue::QWATER_BREATHING()) != 0.0f;
}

bool Actor::BreathesAboveWater() {
    if (SwimsOnly())
        return false;
    return true;
}

bool Actor::CheckBreathTimer() {
    bool bretval = true;
    float ffullbreathtime = GamePlayFormulas::SwimBreathTime(*this);
    if (pCurrentProcess && ffullbreathtime > pCurrentProcess->GetBreathTimer())
        bretval = false;
    return bretval;
}

void Actor::TryMoveToMiddleLow() {
    if (!GetDisabled() && pCurrentProcess && pCurrentProcess->GetProcessLevelType() == PROCESS_TYPE_LOW)
        ProcessLists::QInstance().AddActorToTempChangeList(this);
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

void Actor::RemoveFarSkinObject() {
    if (pCurrentProcess && pCurrentProcess->QFarGeometry()) {
        TESNPC *pnpc = GetNPC();
        TESObjectARMO *plowPolyForm = pnpc->GetFarSkin();
        if (plowPolyForm) {
            TESObjectREFR::RemoveItemData data(plowPolyForm, 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
            RemoveItem(data);
        }
        pCurrentProcess->SetFarGeometry(false);
        if (plowPolyForm && Get3D()) {
            ModelLoader::QInstance().QueueReference(this, tes->GetCellPriority(GetParentCell(), nullptr), true);
            pCurrentProcess->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(RESET_SKY_CELL_SKIN | RESET_MODEL));
        }
    }
}

void Actor::DoMoveToHigh() {
    MovetoHigh();
    ProcessLists::QInstance().RemoveActorFromTempChangeList(this);
}

void Actor::SaveGameTest() {
    TESObjectREFR::SaveGameTest();
    if (!GetEssential(false) && !GetDisabled() && !GetDelete() && !IsDead(false)) {
        StartCombat(pPlayer, nullptr);
        Kill(nullptr, 0.0f, true, false);
    }
}

void Actor::TryUpdateActorLastSeenTime() {
    if (GetCurrentProcessType() == PROCESS_TYPE_HIGH)
        SetLastSeenTime(UINT_MAX);
}

bool Actor::ShouldActorReset(unsigned int auiCurrentTime, bool abAllowHigh) {
    return ShouldReset(auiCurrentTime, abAllowHigh);
}

void Actor::TryResetFadeDisable() {
    if (CheckInGameFormFlags(8)) {
        TESObjectREFRPtr spparent(GetEnableStateParent());
        bool benable = true;
        if (spparent) {
            benable = !spparent->GetDisabled();
            if (GetEnableStateInverse())
                benable = !benable;
        }
        if (benable) {
            Enable(true);
            SetInGameFormFlags(8, false);
        }
    }
}

void Actor::HandleCorpseClear() {
    if (IsDead(false) && iLastSeenTime != 0 && !GetDisabled() && !QExtra().HasAlias() && !HasAliasedObject()) {
        MarkAsDeleted();
        if (IsCreated())
            SetWantsDelete(true);

        TESObjectREFRPtr spashpileref(QExtra().GetAshPileRef());
        if (spashpileref) {
            spashpileref->MarkAsDeleted();
            spashpileref->SetWantsDelete(true);
        }
        HideDroppedItems();
    }
}

const char *Actor::GetClassFullName() {
    TESNPC *pnpc = GetNPC();
    if (pnpc->GetClass()) {
        TESFullName *pname = pnpc->GetClass();
        if (pname && pname->GetFullNameLength())
            return pname->GetFullName();
    }
    return nullptr;
}

const char *Actor::GetRaceFullName() {
    TESRace *prace = GetRace();
    return prace && prace->GetFullNameLength() ? prace->GetFullName() : "";
}

TESWorldSpace *Actor::GetEditorLocationWorld() {
    TESWorldSpace *pworld = nullptr;
    if (pEditorLocForm && pEditorLocForm->GetFormType() == WRLD_ID)
        pworld = static_cast<TESWorldSpace *>(pEditorLocForm);
    return pworld;
}

TESObjectCELL *Actor::GetEditorLocationInteriorCell() {
    TESObjectCELL *pint = nullptr;
    if (pEditorLocForm && pEditorLocForm->GetFormType() == CELL_ID) {
        pint = static_cast<TESObjectCELL *>(pEditorLocForm);
        if (!pint->GetInterior())
            pint = nullptr;
    }
    return pint;
}

void Actor::SetEditorLocation() {
    EditorLocCoord = GetLocationOnReference();
    EditorLocRot = GetAngleOnReference();

    TESObjectCELL *pcell = GetParentCell();
    TESWorldSpace *pworld = nullptr;
    if (pcell && pcell->GetInterior()) {
        pEditorLocForm = pcell;
    } else {
        pworld = GetWorldSpace();
        pEditorLocForm = pworld;
    }

    if (pcell)
        pEditorLocation = pcell->GetLocation();
    else if (pworld)
        pEditorLocation = pworld->GetLocationForWorldCoord(EditorLocCoord);
}

void Actor::SetEditorLocationForm(TESForm *apSpace) {
    pEditorLocForm = apSpace;
    if (apSpace) {
        if (pEditorLocForm->GetFormType() == CELL_ID)
            pEditorLocation = static_cast<TESObjectCELL *>(pEditorLocForm)->GetLocation();
        else
            pEditorLocation = static_cast<TESWorldSpace *>(pEditorLocForm)->GetLocationForWorldCoord(EditorLocCoord);
    }
}

bool Actor::HasEditorLocation() {
    return pEditorLocForm ? true : false;
}

bool Actor::GetEditorLocation(NiPoint3 &arOriginalLocation, NiPoint3 &arOriginalAngle, TESForm *&arpLocationForm, TESForm *) {
    if (!pEditorLocForm)
        return false;

    arOriginalLocation = EditorLocCoord;
    arOriginalAngle = GetEditorDead() || IsImmobile() ? EditorLocRot : NiPoint3(0.0f, 0.0f, EditorLocRot.z);
    arpLocationForm = pEditorLocForm;
    return true;
}

int Actor::GetActorBaseAggression() {
    return GetActorBase()->GetAggression();
}

int Actor::GetActorBaseConfidence() {
    return GetActorBase()->GetConfidence();
}

int Actor::GetActorBaseEnergyLevel() {
    return GetActorBase()->GetEnergy();
}

int Actor::GetActorBaseMorality() {
    return GetActorBase()->QMorality();
}

float Actor::GetSpeedMult() const {
    float fresult = fabsf(GetActorValue(ActorValue::QSPEED_MULT())) * 0.01f;
    return fresult != 0.0f ? fresult : 1.0f;
}

float Actor::GetAnimationMult() const {
    float fresult = BSAbs(GetActorValue(ActorValue::QANIMATION_MULT())) * 0.01f;
    return fresult != 0.0f ? fresult : 1.0f;
}

ACTOR_INTELLIGENCE_LEVEL Actor::GetIntelligenceLevel() const {
    return QIsPlayer() ? ACTOR_INTELLIGENCE_HIGH : AiFormulas::GetIntelligenceLevel(static_cast<unsigned int>(GetActorValue(ActorValue::QINTELLIGENCE())));
}

int Actor::GetCurrentPackageProcedure() {
    if (pCurrentProcess)
        return pCurrentProcess->GetProcedureIndexRunning();
    return 0;
}

unsigned short Actor::GetLevel() const {
    return GetNPC()->GetLevel();
}

void Actor::SetActionComplete(bool abValue) {
    if (pCurrentProcess) {
        pCurrentProcess->SetCurrentActionComplete(abValue);
        pCurrentProcess->ClearMovementStopped();
    }
}

float Actor::DifficultyLevelAdjustHealthModifier(float afValue) {
    return GamePlayFormulas::GetDifficultyMultiplier(pPlayer->GetDifficultyLevel(), ActorValue::QHEALTH(), QIsPlayer()) * afValue;
}

namespace {

QualifyAsCurrentPackage::QualifyAsCurrentPackage(Actor *apActor) : pActor(apActor), pResult(0) {}

BSContainer::ForEachResult QualifyAsCurrentPackage::VisitPackage(TESPackage *apPack) {
    if (apPack && apPack->QualifyAsCurrentPackage(pActor)) {
        pResult = apPack;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

TESPackage *Actor::GetCurrentEditorPackage() {
    if (pCurrentProcess) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (!ppack || ppack->IsInterruptPackage())
            return QExtra().GetPackageExtra();
        return ppack;
    }
    return nullptr;
}

TESPackage *Actor::GetPackageSetAsPcurrent() {
    if (pCurrentProcess) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (ppack && ppack->IsInterruptPackage())
            return QExtra().GetPackageExtra();
        return ppack;
    }
    return nullptr;
}

bool Actor::IsRunningRunOnce() {
    return pCurrentProcess->IsRunningRunOnce();
}

BSPointerHandle<TESObjectREFR> Actor::GetCurrentTarget() {
    if (pCurrentProcess) {
        if (IsInCombat() && (!pCurrentProcess->IsRunningRunOnce() || IsFleeing()))
            return hCurrentCombatTarget;
        return pCurrentProcess->GetTarget();
    }
    return BSUntypedPointerHandle<>::hNull;
}

void Actor::SetCurrentTarget(TESObjectREFR *apRef) {
    if (pCurrentProcess)
        pCurrentProcess->SetTarget(this, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef));
}

BSPointerHandle<TESObjectREFR> Actor::GetCurrentPackageTarget() {
    BSPointerHandle<TESObjectREFR> htarget(BSUntypedPointerHandle<>::hNull);
    if (pCurrentProcess)
        htarget = pCurrentProcess->GetActorPackage().GetTarget();
    return htarget;
}

bool Actor::GetLocationCleared() const {
    if (pEditorLocation)
        return pEditorLocation->QLocationCleared();
    return false;
}

void Actor::SetLastSeenTime(unsigned int auiForcedTime) {
    if (auiForcedTime == UINT_MAX)
        iLastSeenTime = Calendar::QInstance().GetHoursPassed();
    else
        iLastSeenTime = auiForcedTime;

    if (HasLocationRefType(nullptr)) {
        unsigned int uilastSeenTime = iLastSeenTime;
        BGSEncounterZone *pzone = GetEncounterZone();
        if ((pzone && pzone->QNeverReset()) || !GetRefRespawns())
            uilastSeenTime = UINT_MAX;
        BGSLocation::SetRefMetaDataSeenTime(GetFormID(), uilastSeenTime);
    }
}

void Actor::SyncAIProcessToInventory() {}

void Actor::RemoveMiddleHighExtra() {
    QExtra().SetBoneScaleMap(nullptr);
}

bool Actor::IsSameProcessLevel(Actor *apActor) {
    bool bflag = false;
    if (pCurrentProcess && apActor->pCurrentProcess && pCurrentProcess->GetProcessLevelType() == apActor->pCurrentProcess->GetProcessLevelType())
        bflag = true;
    return bflag;
}

TESClass *Actor::GetClass() {
    return GetNPC()->GetClass();
}

bool Actor::IsMobile() const {
    if (!GetBit(BOOL_PARALYZED) && !IsDead(false) && !IsImmobile() && !IsKnockedOut() && (!IsKnockedDown() || GetRace()->QCanMoveWhenKnockedDown()) && !IsRestrained() &&
        !IsUnconscious() && (GetSitSleepState() == SIT_SLEEP_NORMAL || (IsOnMount() && !IsOnFlyingMount())))
        return true;
    return false;
}

bool Actor::CanMove() const {
    bool bresult = true;
    if (!IsMobile())
        bresult = false;
    else if (!QIsPlayer() && IsOnMovingObject(true))
        bresult = false;
    return bresult;
}

void Actor::CanSpeak() {
    bool bvalue = true;
    if (GetBit(BOOL_PARALYZED) || IsDead(false))
        bvalue = false;
    if (IsKnockedOut())
        bvalue = false;
    if (IsUnconscious())
        bvalue = false;
    SetCanSpeak(bvalue);
}

bool Actor::IsDead(bool abNotEssential) const {
    ACTOR_LIFE_STATE estate = GetLifeState();
    if (abNotEssential) {
        if (estate == ACTOR_LIFE_STATE_DYING || estate == ACTOR_LIFE_STATE_DEAD || estate == ACTOR_LIFE_STATE_RECYCLE)
            return true;
    } else {
        if (estate == ACTOR_LIFE_STATE_DYING || estate == ACTOR_LIFE_STATE_DEAD || estate == ACTOR_LIFE_STATE_RECYCLE ||
            estate == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
            return true;
    }
    return false;
}

bool Actor::IsKnockedOut() const {
    KNOCK_STATE_ENUM eknockState = GetKnockState();
    return eknockState != KNOCK_STATE_NORMAL && eknockState != KNOCK_STATE_DOWN;
}

bool Actor::IsKnockedDown() const {
    return GetKnockState() == KNOCK_STATE_DOWN;
}

bool Actor::CanKnockDown(bool abAllowDeadActors) {
    return (abAllowDeadActors || !IsDead(false) || QInteractingState() == IS_INTERACTING) && !IsImmobile() && !IsRestrained() && !GetRace()->QNoKnockedDowns() &&
           GetMobilityCrippled() != uiNumLegsToConsiderFullyCrippledSC;
}

bool Actor::IsAnimationDriven() const {
    bool bresult = false;
    bool bgraphVariableValue = false;
    if (GetGraphVariable(1, bgraphVariableValue) && bgraphVariableValue)
        bresult = true;
    else if (GetGraphVariable(0, bgraphVariableValue) && bgraphVariableValue)
        bresult = true;
    return bresult;
}

bool Actor::IsMovementAnimationDriven() const {
    if (spMovementController) {
        IMovementMotionDrivenControl *pmotionControl = spMovementController->GetInterface<IMovementMotionDrivenControl>();
        if (pmotionControl && !pmotionControl->GetMotionDriven())
            return true;
    }
    return false;
}

bool Actor::CalculateCachedOwnerIsNPC() const {
    const TESForm *pkwNPC = BGSDefaultObjectManager::GetDefaultObject(DO_NPC_KEYWORD);
    bool bresult = pkwNPC && pkwNPC->GetFormType() == KYWD_ID && HasKeywordDirect(static_cast<const BGSKeyword *>(pkwNPC));
    CachedUtils::SetCachedOwnerIsNPC(*this, bresult);
    return bresult;
}

bool Actor::CalculateCachedOwnerIsUndead() const {
    const TESForm *pkwUndead = BGSDefaultObjectManager::GetDefaultObject(DO_UNDEAD_KEYWORD);
    bool bresult = pkwUndead && pkwUndead->GetFormType() == KYWD_ID && HasKeywordDirect(static_cast<const BGSKeyword *>(pkwUndead));
    CachedUtils::SetCachedOwnerIsUndead(*this, bresult);
    return bresult;
}

void Actor::ResetConditionPreventsRun() {
    if (pCurrentProcess && pCurrentProcess->HasCachedValues())
        pCurrentProcess->SetCachedValueDirty(CachedValues::CVF_CONDITION_PREVENTS_RUN);
}

bool Actor::IsJumping() {
    bool bretVal = false;
    NiPointer<Actor> spactor;
    if (GetControllingActor(spactor)) {
        bhkCharacterController *pcon = spactor->GetCharController();
        bretVal = pcon && (pcon->GetState() == hknpCharacterState::HK_CHARACTER_IN_AIR || pcon->GetState() == hknpCharacterState::HK_CHARACTER_JUMPING ||
                           (pcon->GetState() == hknpCharacterState::HK_CHARACTER_USER_STATE_1 && !DoesFloat()));
    }
    return bretVal;
}

void Actor::StopSneaking() {
    if (GetSneaking())
        PerformAction(DO_ACTION_SNEAK, nullptr);
}

void Actor::StopSprinting() {
    if (GetWantSprinting())
        PerformAction(DO_ACTION_SPRINT_STOP, nullptr);
}

bool Actor::IsFightingOrAlarmed() const {
    bool bretval = false;
    if (IsInCombat()) {
        bretval = true;
    } else if (pCurrentProcess) {
        TESPackage *ppackage = pCurrentProcess->GetCurrentPackage();
        if (ppackage && ppackage->GetPackType() == PTYPE_ALARM)
            bretval = true;
    }
    return bretval;
}

bool Actor::IsAllowedToFall() {
    bool bretval = false;
    TESPackage *ppack = GetCurrentEditorPackage();
    if (ppack && ppack->GetAllowFalls())
        bretval = true;
    return bretval;
}

void Actor::ClearMoveModeAll() {
    StopMoving(1.0f);
}

float Actor::GetWalkSpeed() const {
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return maxSpeeds.Speeds[Movement::FORWARD][Movement::WALK];
    return 0.0f;
}

float Actor::GetRunSpeed() const {
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        return maxSpeeds.Speeds[Movement::FORWARD][Movement::RUN];
    return 0.0f;
}

void Actor::SetAllowWarpOnFailureInDialogue(bool aValue) {
    IMovementSetWarp *pfailSafeWarp = spMovementController->GetInterface<IMovementSetWarp>();
    if (pfailSafeWarp)
        pfailSafeWarp->AllowPlayerDialogueWarping(aValue);
}

void Actor::PrecalculateCachedValues() {
    CalculateCachedRadius();
    CalculateCachedWidth();
    CalculateCachedLength();
    CalculateCachedForwardLength();
    CalculateCachedDPS();
    CalculateCachedEyeLevel();
    CalculateCachedOwnerIsNPC();
    CalculateCachedOwnerIsUndead();
    CalculateCachedOwnerIsInCombatantFaction();
}

float Actor::CalculateCachedWidth() const {
    float fwidth = 32.0f;
    NiPoint3 boundMax = GetBoundMax();
    NiPoint3 boundMin = GetBoundMin();
    float fboundWidth = BSMAX(boundMax.x, -boundMin.x) * 2.0f;
    if (fboundWidth > 0.0f) {
        fwidth = BSMAX(GetScale() * fboundWidth, 32.0f);
        CachedUtils::SetCachedWidth(*this, fwidth);
    }
    return fwidth;
}

float Actor::CalculateCachedLength() const {
    float flength = 32.0f;
    NiPoint3 boundMax = GetBoundMax();
    NiPoint3 boundMin = GetBoundMin();
    float fboundLength = BSMAX(boundMax.y, -boundMin.y) * 2.0f;
    if (fboundLength > 0.0f) {
        flength = BSMAX(GetScale() * fboundLength, 32.0f);
        CachedUtils::SetCachedLength(*this, flength);
    }
    return flength;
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

float Actor::GetSneakHeight(bool abEyeLevel) const {
    return abEyeLevel ? GetStanceEyeLevel(ActorStance(STANCE_SNEAKING, STANCE_MODIFIER_NONE, false)) : GetStanceHeight(ActorStance(STANCE_SNEAKING, STANCE_MODIFIER_NONE, false));
}

float Actor::GetStanceHeight(const ActorStance &arStance) const {
    float fheight = pCurrentProcess ? pCurrentProcess->GetStanceHeight(arStance) : 0.0f;
    return fheight != 0.0f ? fheight : GetHeight();
}

float Actor::GetStanceEyeLevel(const ActorStance &arStance) const {
    float feyeLevel = CachedUtils::GetCachedEyeLevel(*this);
    float feyeOffset = GetHeight() - feyeLevel;
    return GetStanceHeight(arStance) - feyeOffset;
}

float Actor::GetStanceLookingHeight(const ActorStance &arStance) const {
    float fdirectAtHeight = GetStanceLocationHeight(STANCE_LOCATION_DIRECT_AT, arStance);
    return fdirectAtHeight > 0.0f ? fdirectAtHeight : GetStanceHeight(arStance) * fActorLookingHeightMult.Float();
}

bool Actor::CanSneak() const {
    return pCurrentProcess && pCurrentProcess->GetStanceHeight(ActorStance(STANCE_SNEAKING, STANCE_MODIFIER_NONE, false)) > 0.0f;
}

bool Actor::IsPointSubmergedMoreThan(const NiPoint3 &aPoint, TESObjectCELL *apCell, float afHeight) const {
    return IsPointDeepUnderWater(aPoint, apCell, nullptr) >= afHeight;
}

float Actor::IsPointDeepUnderWater(const NiPoint3 &arPoint, TESObjectCELL *apCell, BSPointerHandle<TESObjectREFR> *aphOutWaterHandle) const {
    float fwaterHeight = 0.0f;
    if (apCell)
        apCell->GetWaterHeight(arPoint, fwaterHeight, aphOutWaterHandle);
    else
        fwaterHeight = GetRelevantWaterHeight();
    if (fwaterHeight > arPoint.z) {
        float fheight = GetHeight();
        if (fheight != 0.0f)
            return (fwaterHeight - arPoint.z) / fheight;
    }
    return 0.0f;
}

bool Actor::CanChildUseObject(TESObjectREFR *apObjectRef) const {
    switch (apObjectRef->GetObjectReference()->GetFormType()) {
    case ACTI_ID:
    case FURN_ID:
    case IDLM_ID:
    case TERM_ID:
        return apObjectRef->GetObjectReference()->GetChildCanUse();
    }
    return true;
}

float Actor::GetFlyWalkSpeed() const {
    Actor *pthis = const_cast<Actor *>(this);
    float fequippedWeight = pthis->GetEquippedWeight();
    float fspeed = GamePlayFormulas::GetActorFlyWalkSpeed(pthis, fequippedWeight, false);
    return fspeed * GetScale();
}

float Actor::GetFlyRunSpeed() const {
    Actor *pthis = const_cast<Actor *>(this);
    float fequippedWeight = pthis->GetEquippedWeight();
    float fspeed = GamePlayFormulas::GetActorFlyRunSpeed(pthis, fequippedWeight, false, GetSprinting());
    return fspeed * GetScale();
}

const NiPoint3 Actor::GetCurrentPackageCoordinate() {
    if (pCurrentProcess)
        return pCurrentProcess->GetCurrentPackageLocation(this);
    return NiPoint3::ZERO;
}

PackageLocation *Actor::GetCurrentPackageLocation() {
    if (pCurrentProcess) {
        TESPackage *ppack = pCurrentProcess->GetPackageThatIsRunning();
        if (ppack)
            return ppack->GetPackageLocation();
    }
    return nullptr;
}

bool Actor::GetWantKnockedDownMovementDelta() {
    bool bsupportedDeathAnim = false;
    if (pCurrentProcess && (ShouldBeRagdolled() || GetReanimating() || (!DoesFloat() && GetKnockState() == KNOCK_STATE_GET_UP))) {
        if (!GetFlag(BOOL_SHOULD_ANIMGRAPH_UPDATE) || !GetGraphVariable(33, bsupportedDeathAnim) || !bsupportedDeathAnim)
            return true;
    }
    return false;
}

void Actor::ProcessMovementControllerMessages() {
    if (spMovementController) {
        AutoMemContext tempMemContext(MC_NM_MOVEMENT, true, BS_FILE, 6112);
        spMovementController->ProcessMessages();
    }
}

void Actor::UpdateMovement_ResetBumpTimer() {
    if (pCurrentProcess->GetBumped() == BUMP_TYPE_NONE)
        pCurrentProcess->EndBumpTimer();
}

void Actor::ApplyTweenerOutput(const MovementTweenerOutputData &arTweenerOutput, float afDelta, NiPoint3 &arMoveDelta, NiPoint3 &arAngleDelta) {
    arMoveDelta += arTweenerOutput.Velocity * afDelta;
    arAngleDelta += arTweenerOutput.RotationSpeed * afDelta;
}

void Actor::UpdateCombatControllerSettings() {
    if (IsInCombat())
        CheckInCombat();
}

void Actor::UpdateFadeSettings(bhkCharacterController *apCharController) {
    if (apCharController) {
        NiAVObject *pbound3d = Get3D();
        apCharController->SetFlag(0x40000, pbound3d ? pbound3d->QNotVisible() : true);
    }
}

void Actor::UpdateCharacterControllerSimulationSettings(bhkCharacterController &arCharController) {
    arCharController.SetFlag(0x100000, Main::GetSceneIsComplex());
}

bool Actor::ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData &arData, float afDelta, ActorMotionFeedbackOutput &arRetData) {
    if (pCurrentProcess && bFeedbackToGraphFromCharacterControllerS.Bool())
        return pCurrentProcess->ComputeMotionFeedbackSpeedAndDirection(arData, afDelta, arRetData);
    return false;
}

bool Actor::UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput &arData) {
    bool bret = pCurrentProcess != nullptr;
    if (bret) {
        pCurrentProcess->SetDesiredSpeed(arData.fSpeed);
        pCurrentProcess->SetDirection(arData.fDirection);
    }
    return bret;
}

void Actor::CheckForCellChange() {
    TESObjectCELL *pcurrentcell = GetParentCell();
    NiPoint3 point = GetLocationOnReference();
    if (pcurrentcell && !pcurrentcell->GetInterior()) {
        if (pcurrentcell->IsSkyCell())
            HandleSkyCellLoadedAreaChange();
        else if (!pcurrentcell->IsPointInCellExterior(point))
            TaskQueueInterface::GetInstance()->QueueMoveRefToNewSpace(this, nullptr, pcurrentcell->GetWorldSpace());
    }
}

void Actor::HandleSkyCellLoadedAreaChange() {
    NiPoint3 point = GetLocationOnReference();
    if (tes->IsCoordInLoadedArea(point)) {
        if (!GetLoadedDataFlag(0x1) && Get3D())
            TaskQueueInterface::GetInstance()->QueueHavokInit(this);
    } else if (GetLoadedDataFlag(0x1)) {
        if (!DoesFly() || !Get3D())
            TaskQueueInterface::GetInstance()->QueueHavokDetach(this);
    }
}

void Actor::ClearAttackStates() {
    if (pCurrentProcess)
        pCurrentProcess->ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            arWeapon.QData()->SetAttackState(ATTACK_STATE_NONE);
            return BSContainer::Continue;
        });
    SetMeleeAttackState(ATTACK_STATE_NONE);
    SetGunState(GUN_STATE_NONE, true);
}

float Actor::GetDesiredSpeed() const {
    return pCurrentProcess && !IsOnMount() ? pCurrentProcess->GetDesiredSpeed() : 0.0f;
}

float Actor::GetDirection() const {
    return pCurrentProcess ? pCurrentProcess->GetDirection() : 0.0f;
}

float Actor::GetPitch() const {
    return pCurrentProcess ? pCurrentProcess->GetPitch() : 0.0f;
}

float Actor::GetRoll() const {
    return pCurrentProcess ? pCurrentProcess->GetRoll() : 0.0f;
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
    return pCurrentProcess ? pCurrentProcess->GetPitchRotationSpeed() : 0.0f;
}

bool Actor::GetLookAt() const {
    return pCurrentProcess ? pCurrentProcess->GetLookAt() : false;
}

const NiPoint3 &Actor::GetLookAtLocation() const {
    return pCurrentProcess ? pCurrentProcess->GetLookAtLocation() : NiPoint3::ZERO;
}

unsigned int Actor::DoGetNumericID() const {
    return GetFormID();
}

bool Actor::SetWantSprinting(bool abTF) {
    return SetGraphVariable(FixedStrings::strWantSprint, abTF);
}

bool Actor::GetWantSprinting() const {
    int iwantSprint = 0;
    GetGraphVariable(14, iwantSprint);
    return iwantSprint > 0;
}

void Actor::DoGetPathingLocation(BSPathingLocation &arRetLocation) const {
    arRetLocation = BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance().MakePathingLocation(this);
}

void Actor::DoGetLocation(NiPoint3 &arRetLocation) const {
    arRetLocation = GetLocationOnReference();
}

void Actor::DoGetEulerAngles(NiPoint3 &arRetAngles) const {
    arRetAngles = GetAngleOnReference();
    if (arRetAngles.x == FLT_MAX) {
        BSWARNING(WARN_AI, "Actor %08x has its X angle set to FLT_MAX while updating movement. Did its location need to be fixed?", GetFormID());
        arRetAngles.x = 0.0f;
    }
}

float Actor::DoGetMovementSpeed() const {
    return GetDesiredSpeed();
}

float Actor::DoGetAnimationSpeed() const {
    return pCurrentProcess ? pCurrentProcess->GetAnimationSpeed() : 0.0f;
}

void Actor::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
    arRetMovementRotation = pCurrentProcess ? pCurrentProcess->GetMovementRotation() : NiPoint3::ZERO;
}

IMovementState::CHARACTER_STATE Actor::DoGetCharacterState() const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon)
        return static_cast<IMovementState::CHARACTER_STATE>(pcon->GetState());
    return IMovementState::CS_ON_GROUND;
}

bool Actor::DoGetUseVelocityObstacles() const {
    bool bret = bUseVelocityObstaclesSC.Bool();
    if (bret && pRace)
        bret = pRace->QUseVelocityObstacles();
    return bret;
}

unsigned int Actor::DoGetCollisionFilter() const {
    return GetCollisionFilter();
}

bool Actor::DoCanRotate() const {
    return !GetHeadingFixed();
}

bool Actor::ComputeMovementType(const BGSMovementType *apBaseType, Movement::TypeData &arRetMovementTypeData) const {
    TESRace *prace = GetRace();
    bool bret = false;
    if (prace && apBaseType) {
        bret = prace->GetMovementTypeDataForMovementType(apBaseType, arRetMovementTypeData);
        if (bret)
            ModifyMovementTypeBasedOnCurrentState(arRetMovementTypeData);
    }
    return bret;
}

bool Actor::ComputeCurrentMovementType(Movement::TypeData &arRetMovementTypeData) const {
    const BGSMovementType *pmoveType = GetMovementType();
    return pmoveType && ComputeMovementType(pmoveType, arRetMovementTypeData);
}

float Actor::DoGetMovementRadius() const {
    return GetRadius();
}

float Actor::DoGetMovementWidth() const {
    return GetWidth();
}

float Actor::DoGetMovementLength() const {
    return GetLength();
}

float Actor::DoGetMovementPitch() const {
    bhkCharacterController *pcon = GetCharController();
    return pcon ? pcon->QPitchAngle() : 0.0f;
}

float Actor::DoGetMovementHeight() const {
    return GetHeight();
}

void Actor::DoGetLookingLocation(NiPoint3 &arLocation) const {
    arLocation = GetLocationOnReference();
    arLocation.z += GetLookingHeight();
}

float Actor::DoGetPathingRadius() const {
    return GetPathingRadius();
}

void Actor::DoGetFaceTargetSource(NiPoint3 &arLocation, NiPoint3 &arOrientation) const {
    const AIProcess *pprocessC = pCurrentProcess;
    const NiAVObject *pfaceTargetSourceNodeC = pprocessC ? pprocessC->GetFaceTargetSourceNode() : nullptr;
    if (pfaceTargetSourceNodeC) {
        arLocation = pfaceTargetSourceNodeC->GetWorldTranslate();
        if (GetFlying())
            pfaceTargetSourceNodeC->GetWorldRotate().ToEulerAnglesZXY(arOrientation.z, arOrientation.x, arOrientation.y);
        else
            arOrientation = GetAngleOnReference();
    } else {
        GetLookingLocation(arLocation);
        arOrientation = GetAngleOnReference();
    }
}

bool Actor::DoGetFaceTargetAllowRoll() const {
    return GetFlying();
}

void Actor::DoGetMaxAngles(NiPoint3 &arMaxAngles) const {
    const TESRace *praceC = GetRace();
    arMaxAngles = NiPoint3(DEG_90, DEG_90, DEG_360);
    if (praceC) {
        arMaxAngles.x = DEG_TO_RAD * praceC->QMaxPitch();
        arMaxAngles.y = DEG_TO_RAD * praceC->QMaxRoll();
    }
    if (GetFlying() && IsBeingRiddenBy(pPlayer)) {
        arMaxAngles.x = fPlayerFlyingMountMaxPitch.Float() * DEG_TO_RAD;
        arMaxAngles.y = fPlayerFlyingMountMaxRoll.Float() * DEG_TO_RAD;
    }
}

bool Actor::DoIsHovering() const {
    return GetFlyState() == FLY_STATE_HOVERING;
}

const IMovementParameters &Actor::DoGetDefaultMovementParameters() const {
    return DefaultMovementParametersS;
}

bool Actor::GetBlocking() const {
    bool bblocking = false;
    GetGraphVariable(12, bblocking);
    return bblocking;
}

bool Actor::SetInIronSightsImpl(bool abSighted) {
    ActorState::SetGunState(GUN_STATE_SIGHTED, abSighted);
    SetGraphVariable(FixedStrings::strSyncSightedState, abSighted ? 1 : 0);
    return true;
}

bool Actor::GetGraphSprinting() const {
    bool bsprinting = false;
    GetGraphVariable(11, bsprinting);
    return bsprinting;
}

bool Actor::GetMoving() const {
    bool bmoving = false;
    if (spMovementController) {
        const IMovementQueryDeltas *pqueryDelta = spMovementController->GetInterface<IMovementQueryDeltas>();
        if (pqueryDelta)
            bmoving = pqueryDelta->GetMovementSpeed() >= 5.0f;
    }
    return bmoving;
}

bool Actor::GetTurning() const {
    bool bturning = false;
    if (spMovementController) {
        const IMovementQueryDeltas *pqueryDelta = spMovementController->GetInterface<IMovementQueryDeltas>();
        if (pqueryDelta)
            bturning = fabs(pqueryDelta->GetRotationSpeed().z) >= fSmallAngleSpeedS;
    }
    return bturning;
}

bool Actor::GetHadTimeToFindPathErrors() const {
    IMovementQueryStaticAvoider *pqueryStaticAvoider = spMovementController ? spMovementController->GetInterface<IMovementQueryStaticAvoider>() : nullptr;
    return pqueryStaticAvoider && pqueryStaticAvoider->GetHadTimeToFindErrors();
}

bool Actor::PopulateGraphProjectsToLoad(const NiAVObject *, BSScrapArray<BSStaticStringT<260> > &arProjectFilenameA) const {
    const char *pfilename = BGSAnimationSystemUtils::GetProjectForActor(*this);
    if (!BSstrempty(pfilename)) {
        arProjectFilenameA.Add(pfilename);
        return true;
    }
    return false;
}

bool Actor::GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> &arBehaviorRootA) const {
    return pCurrentProcess && pCurrentProcess->GetSubGraphIdleManagerRoots(false, arBehaviorRootA);
}

bool Actor::GetBehaviorRootNameReplacement(BSFixedString &arRootNameReplacement) const {
    bool bresult = false;
    const ExtraPowerArmor *pextraArmor = static_cast<const ExtraPowerArmor *>(QExtra().GetExtraData(EXTRA_POWER_ARMOR));
    if (pextraArmor && pextraArmor->pArmorRace) {
        TESNPC::GetRootBehaviorGraphName(*pextraArmor->pArmorRace, GetAnimationSex(), arRootNameReplacement, false);
        bresult = true;
    }
    return bresult;
}

bool Actor::GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> &arBehaviorRootA) const {
    bool breturnVal = TESObjectREFR::GetBehaviorRootData(abOnlyCollectActiveRoots, arBehaviorRootA);
    return breturnVal && pCurrentProcess && pCurrentProcess->GetSubGraphRootData(abOnlyCollectActiveRoots, arBehaviorRootA, false);
}

void Actor::ValidateNewPath(const MovementMessageNewPath &) {}

TESRace *Actor::GetVisualsRace() const {
    TESRace *prace = QExtra().GetPowerArmorRace();
    if (!prace)
        prace = TESObjectREFR::GetVisualsRace();
    return prace;
}

bool Actor::ShouldSaveAnimationOnUnloading() const {
    return false;
}

bool Actor::ShouldSaveAnimationOnSaving() const {
    return eModelState == MODEL_STATE_LOADED && GetProcessLevel() == PROCESS_TYPE_HIGH;
}

bool Actor::ShouldPerformRevert() const {
    return !tes->IsHandleInQueuedRefArray(const_cast<Actor *>(this)->GetHandle()) && !ShouldBeRagdolled();
}

const BSFixedString &Actor::GetResponseString() const {
    return FixedStrings::strActorResponse;
}

bool Actor::ShouldUpdateAnimation() const {
    return GetFlag(BOOL_SHOULD_ANIMGRAPH_UPDATE);
}

bool Actor::GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspAnimGraphMgr) const {
    return pCurrentProcess ? pCurrentProcess->GetAnimationGraphManager(arspAnimGraphMgr) : false;
}

namespace {

RemoveSinksVisitor::RemoveSinksVisitor(Actor &arActor) : rActor(arActor) {}

}  // namespace

void Actor::EventSuccessfullyProcessed() {}

unsigned int Actor::GetGraphVariableCacheSize() const {
    return uiAnimationVariableCacheSizeS.UInt();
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
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(arVariable, arfOut))
            return true;
    }
    return false;
}

bool Actor::GetGraphVariableImpl(unsigned int aGraphVarId, float &arOut) const {
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(aGraphVarId, arOut))
            return true;
    }
    return false;
}

bool Actor::GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const {
    if (pCurrentProcess) {
        BSAnimationGraphVariableCache *pvariableCache = pCurrentProcess->GetVariableCache();
        if (pvariableCache && pvariableCache->GetGraphVariable(aGraphVarId, arOut))
            return true;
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
    if (aspAnimGraphMgrC) {
        if (AnimationFileManagerSingleton::QInitialized())
            AnimationFileManagerSingleton::QInstance().UpdateForManager(aspAnimGraphMgrC);
        if (BSBehaviorGraphSwapSingleton::QInitialized())
            BSBehaviorGraphSwapSingleton::QInstance().UpdateForManager(*aspAnimGraphMgrC);
    }
}

void Actor::PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgrC) {
    if (aspAnimGraphMgrC != nullptr && BSBehaviorGraphSwapSingleton::QInitialized())
        BSBehaviorGraphSwapSingleton::QInstance().UpdateForManager(*aspAnimGraphMgrC);
}

void Actor::PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgrC) {
    if (aspAnimGraphMgrC != nullptr && AnimationFileManagerSingleton::QInitialized())
        AnimationFileManagerSingleton::QInstance().ClearAllUnclaimedLoadedIdlesForGraphManager(*aspAnimGraphMgrC);
}

BSEventNotifyControl Actor::ProcessEvent(const BSActiveGraphIfInactiveEvent &, BSTEventSource<BSActiveGraphIfInactiveEvent> *) {
    return Continue;
}

BSEventNotifyControl Actor::ProcessEvent(const BGSInventoryListEvent::Event &arEvtC, BSTEventSource<BGSInventoryListEvent::Event> *apSrc) {
    return TESObjectREFR::ProcessEvent(arEvtC, apSrc);
}

BSEventNotifyControl Actor::ProcessEvent(const BSMovementDataChangedEvent &, BSTEventSource<BSMovementDataChangedEvent> *) {
    if (pCurrentProcess)
        pCurrentProcess->QueueUpdateMovmentTypeCache(true);
    return Continue;
}

BSEventNotifyControl Actor::ProcessEvent(const BSSubGraphActivationUpdate &arEventC, BSTEventSource<BSSubGraphActivationUpdate> *) {
    if (pCurrentProcess) {
        if (arEventC.bActivatedC)
            pCurrentProcess->ActivateSubGraphIdleManagerRoot(*this, arEventC.IdentifierC);
        else
            pCurrentProcess->DeactivateSubGraphIdleManagerRoot(*this, arEventC.IdentifierC);
    }
    return Continue;
}

void Actor::ReparentWeapon(const TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    if (apWeapon)
        TaskQueueInterface::GetInstance()->QueueReparentWeapon(this, apWeapon, aEquipIndex, abWeaponDrawn);
}

void Actor::DoReparentWeapon(const TESObjectWEAP *apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, static_cast<TESObjectREFR *>(this)->GetBiped(false));
}

void Actor::DoPostAnimationChannelUpdate() {
    if (pCurrentProcess)
        pCurrentProcess->RunQueuedAnimationActionAndAdjustments(*this);
}

bool Actor::ShouldSaveAnimationData() const {
    return pSaveLoadGame && ((pSaveLoadGame->GetSaveGameSaving() && ShouldSaveAnimationOnSaving()) || (!pSaveLoadGame->GetSaveGameSaving() && ShouldSaveAnimationOnUnloading()));
}

void Actor::ClearWaterEffects() {
    TESWaterForm *pwater = GetRelevantWaterType();
    if (!pwater && GetParentCell())
        pwater = GetParentCell()->GetWaterType();
    if (pwater && pwater->QContactSpell())
        RemoveSpell(pwater->QContactSpell());
}

void Actor::UpdateNoAI(float) {
    UpdateActor3DPosition();
}

bool Actor::IsCurrentPackage(TESPackage *apPack) {
    return (apPack == pCurrentProcess->GetActorPackage().GetTESPackage()) ? true : false;
}

const char *Actor::GetCurrentPackageType() {
    if (pCurrentProcess && pCurrentProcess->GetCurrentPackage())
        return PackageTypeNames[pCurrentProcess->GetCurrentPackage()->GetPackType()];
    return nullptr;
}

float Actor::GetReach() const {
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetUnarmedWeapon();
    return weapon->GetReach(weapon.QInstanceData());
}

void Actor::QueueUnequipObject(TESBoundObject *apObject, ObjectEquipParams &arParams) {
    if (pCurrentProcess && ShouldQueueEquipObject(apObject))
        pCurrentProcess->AddQueuedItem(this, false, apObject, arParams);
    else
        UnequipObject(apObject, arParams);
}

FlagRestartMagicShaderForActorFunctor::FlagRestartMagicShaderForActorFunctor(Actor *apTarget) : pEffectTarget(apTarget) {}

BSContainer::ForEachResult FlagRestartMagicShaderForActorFunctor::operator()(BSTempEffect *apEffect) {
    if (apEffect && apEffect->GetType() == REFERENCE_EFFECT_SHADER) {
        ShaderReferenceEffect *pshaderEffect = static_cast<ShaderReferenceEffect *>(apEffect);
        if (pshaderEffect->GetTargetActor() == pEffectTarget)
            pshaderEffect->SetFlag(ShaderReferenceEffect::RESTART, true);
    }
    return BSContainer::Continue;
}

void Actor::SetEquipStateLocked(TESBoundObject *apObject, bool abLock) {
    TESObjectREFR::SetEquipStateLocked(apObject, abLock);
    if (pCombatController)
        pCombatController->SetInventoryDirty(true);
}

bool Actor::IsImmobile() const {
    TESRace *prace = GetRace();
    if (prace)
        return prace->IsImmobile();
    return false;
}

bool Actor::IsOnCeiling() const {
    return IsImmobile() && ((BSCloseTo(static_cast<float>(fabs(GetAngleOnReference().x)), DEG_180, DEG_5) && BSCloseTo(GetAngleOnReference().y, 0.0f, DEG_5)) ||
                               (BSCloseTo(static_cast<float>(fabs(GetAngleOnReference().y)), DEG_180, DEG_5) && BSCloseTo(GetAngleOnReference().x, 0.0f, DEG_5)));
}

EquipActorOutfitItemsFunctor::EquipActorOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR &arInventoryOwner, bool abQueueItem)
    : TESObjectREFR::HandleOutfitItemsFunctor(auiOutfitID, arInventoryOwner), bQueueItem(abQueueItem) {}

BSContainer::ForEachResult EquipActorOutfitItemsFunctor::operator()(const BGSInventoryItem &arItem) {
    return TESObjectREFR::HandleOutfitItemsFunctor::operator()(arItem);
}

void Actor::DoTrap(TrapData &arTrapData) {
    HitData data;
    data.InitializeHitData(arTrapData, this);
    HitMe(data);
}

UnequipObjectFunctor::UnequipObjectFunctor(Actor *apActor) : pActor(apActor) {}

void UnequipObjectFunctor::operator()(const BGSObjectInstance &arObject, const BGSEquipSlot *apEquipSlot) {
    ActorEquipManager::QInstance().UnequipObject(pActor, arObject, 1, apEquipSlot, UINT_MAX, false, false, true, false, nullptr);
}

void Actor::UnequipAll() {
    if (pInventoryList) {
        UnequipObjectFunctor unequipVisitor(this);
        pInventoryList->UnequipAll(unequipVisitor);
    }
}

float Actor::GetDesirability(TBO_InstanceData *, const TESForm *apArmor) const {
    if (apArmor && apArmor->IsBoundObject()) {
        const BGSInventoryItem *parmorItem = GetInventoryItem(static_cast<const TESBoundObject *>(apArmor));
        if (parmorItem)
            return CalcArmorRating(*parmorItem, UINT_MAX);
    }
    return 0.0f;
}

GetBestFoodItemFunctor::GetBestFoodItemFunctor() : pObj(0) {}

BSContainer::ForEachResult GetBestFoodItemFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() && arItem.QObject()->IsMagicItem()) {
        MagicItem *pmagicItem = static_cast<MagicItem *>(arItem.QObject());
        if (pmagicItem->IsFood()) {
            pObj = arItem.QObject();
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}

TESBoundObject *GetBestFoodItemFunctor::QObj() const {
    return pObj;
}

bool Actor::Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const {
    if (pCurrentProcess && pCurrentProcess->Get3DUpdateFlag(aeFlag))
        return true;
    return false;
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

BSContainer::ForEachResult HasObjectsFunctor::operator()(const BGSInventoryItem &arItem) {
    if ((pObj && pObj == arItem.QObject()) || (!pObj && eObjectType && TESPackage::FormMatchesPackageObjectType(arItem.QObject(), eObjectType))) {
        iAmount += arItem.SumStackCounts();
        if (pProcess)
            pProcess->SetItemBeingUsed(arItem.QObject());
        eMatchID = TESPackage::GetObjectTypeFromForm(arItem.QObject());
    }
    return QHasObjects() ? BSContainer::Stop : BSContainer::Continue;
}

bool HasObjectsFunctor::QHasObjects() const {
    return iAmount >= iNumber;
}

PACKAGE_OBJECT_TYPE HasObjectsFunctor::QMatchID() const {
    return eMatchID;
}

bool Actor::HasObjects(TESBoundObject *apObj, PACKAGE_OBJECT_TYPE aeFormID, int ainumber, unsigned int aId, PACKAGE_OBJECT_TYPE &aeMatchId) const {
    HasObjectsFunctor func(apObj, aeFormID, ainumber, pCurrentProcess, aeMatchId);
    ForEachInventoryItem(func, true);
    aeMatchId = func.QMatchID();
    return func.QHasObjects();
}

void Actor::RemovePickedUpObjectFromWorld(TESObjectREFR *apPickedUpRef, bool abDelete) {
    if (abDelete) {
        apPickedUpRef->DetachHavok(nullptr);
        apPickedUpRef->Set3D(nullptr, true);
        TESObjectCELL *pparentcell = apPickedUpRef->GetParentCell();
        if (pparentcell)
            pparentcell->RemoveReference(apPickedUpRef);
        DeferredDeleter::Add(apPickedUpRef->GetHandle());
    } else {
        apPickedUpRef->MarkAsPickedUp();
    }
}

void Actor::ClearFromEquippedItems(TESForm *apForm) {
    AIProcess *pproc = pCurrentProcess;
    if (pproc)
        pproc->ClearEquippedItem(this, apForm, nullptr);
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

void Actor::FinalizeInitPackageLocationsFromPathing(const NiPoint3 &arLoc, float aHeading, TESObjectCELL *apIntCell, TESWorldSpace *apWorld) {
    QExtra().AddBadPositionExtra();
    WarpActorAndFollowers(arLoc, aHeading, 0.0f, apIntCell, apWorld, true, false, false);
    UpdatePackageStartLocation();
}

void Actor::InitPackageLocations(bool abUseInitialPackage) {
    InitPackageLocations(abUseInitialPackage, nullptr);
}

BSPointerHandle<Actor> Actor::GetActorHandle() {
    return BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(this);
}

float Actor::GetActorValuePercentage(const ActorValueInfo &arInfo) const {
    float fpermanent = GetPermanentActorValue(arInfo);
    return fpermanent != 0.0f ? GetActorValue(arInfo) / fpermanent : 1.0f;
}

float Actor::GetActorValuePercentage(const ActorValueInfo &arInfo, float afValue) const {
    float fpermanent = GetPermanentActorValue(arInfo);
    return fpermanent != 0.0f ? afValue / fpermanent : 1.0f;
}

float Actor::GetHealthPercentage() const {
    return GetActorValuePercentage(ActorValue::QHEALTH());
}

float Actor::GetHealthPercentage(float afValue) const {
    return GetActorValuePercentage(ActorValue::QHEALTH(), afValue);
}

void Actor::Recoil(bool abLargeRecoil) {
    if (PerformAction(abLargeRecoil ? DO_ACTION_LARGE_RECOIL : DO_ACTION_RECOIL, nullptr))
        SetRecoil(abLargeRecoil ? RECOIL_LARGE : RECOIL_SMALL);
}

ANIM_GROUP_ENUM Actor::Dodge(unsigned char acMoveDir) {
    return ANIM_GROUP_NONE;
}

void Actor::ClearProcessAcquireList() {
    if (pCurrentProcess)
        pCurrentProcess->ClearAcquireList();
}

void Actor::ClearMovementBlockedPackage() {
    if (pCurrentProcess) {
        TESPackage *prunOncePackage = pCurrentProcess->GetRunOncePackage();
        TESPackage *pcurrentPackage = pCurrentProcess->GetCurrentPackage();
        if (prunOncePackage && prunOncePackage->GetPackType() == PTYPE_MOVEMENT_BLOCKED) {
            EndInterruptPackage(false);
        } else if (pcurrentPackage && pcurrentPackage->GetPackType() == PTYPE_MOVEMENT_BLOCKED) {
            pcurrentPackage->SetIsCreated(true);
            EndInterruptPackage(false);
        }
    }
}

bool Actor::CanTalk() {
    ExtraCanTalkToPlayer *pextra = QExtra().GetTalkToPlayer();
    return pextra ? pextra->QTalkToPlayer() : pRace->QAllowPCDialogue();
}

bool Actor::GetKillQueued() const {
    if (pCurrentProcess && pCurrentProcess->GetKillQueued())
        return true;
    return false;
}

void Actor::SetKillQueued(bool abValue) {
    if (pCurrentProcess)
        pCurrentProcess->SetKillQueued(abValue);
}

bool Actor::GetRagdollInstant() const {
    if (pCurrentProcess && pCurrentProcess->GetRagdollInstant())
        return true;
    return false;
}

void Actor::SetRagdollInstant(bool abValue) {
    if (pCurrentProcess)
        pCurrentProcess->SetRagdollInstant(abValue);
}

float Actor::GetTurningSpeed() const {
    float fspeed;
    Movement::MaxSpeeds maxSpeeds;
    if (GetCurrentMaxSpeeds(maxSpeeds))
        fspeed = BSMAX(maxSpeeds.Speeds[6][1], maxSpeeds.Speeds[6][2]);
    else if (GetFlying())
        fspeed = fFlyingActorDefaultTurningSpeed.Float();
    else
        fspeed = fActorDefaultTurningSpeed.Float();
    return fspeed;
}

float Actor::GetSpeedBaseFromMoveMode(bool abForceFast, bool abForceSlow) const {
    return DenormalizeSpeed(GetNormalizedSpeedFromMoveMode(abForceFast, abForceSlow));
}

float Actor::GetPathGoalSpeed() const {
    return GetSpeedBaseFromMoveMode(false, false);
}

float Actor::GetNormalizedAcceleration() const {
    float fresult = 1.0f;
    TESRace *prace = GetRace();
    if (prace && prace->QAccelerateRate() != 0.0f)
        fresult = 1.0f / prace->QAccelerateRate();
    return fresult;
}

float Actor::GetNormalizedDeceleration() const {
    float fresult = 1.0f;
    TESRace *prace = GetRace();
    if (prace && prace->QDecelerateRate() != 0.0f)
        fresult = 1.0f / prace->QDecelerateRate();
    return fresult;
}

float Actor::GetNormalizedAngleAcceleration() const {
    float fresult = 1.0f;
    TESRace *prace = GetRace();
    if (prace && prace->QAngleAccelerateRate() != 0.0f)
        fresult = 1.0f / prace->QAngleAccelerateRate();
    return fresult;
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

BSContainer::ForEachResult FindObjRefIDFunctor::operator()(const ExtraDataList &arItem) {
    BSPointerHandle<TESObjectREFR> horiginalRef = arItem.GetOriginalReferenceHandle();
    if (horiginalRef != BSUntypedPointerHandle<>::hNull) {
        TESObjectREFRPtr sporiginalRef(horiginalRef);
        if (sporiginalRef && sporiginalRef->GetFormID() == iID)
            bFound = true;
    }
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindObjRefIDFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() == pObject) {
        if (iID)
            arItem.ForEachExtraList(*this);
        else
            bFound = true;
    }
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

bool FindObjRefIDFunctor::QFound() const {
    return bFound;
}

int Actor::GetDispositionForEmotions() {
    if (pCurrentProcess) {
        TESObjectREFRPtr spheadTrackTarget(pCurrentProcess->GetCurrentHeadTrackTarget());
        return 0;
    }
    return 50;
}

void Actor::TurnOffHeadtracking() {
    SetHeadTracking(false);
    if (pCurrentProcess) {
        pCurrentProcess->ClearDefaultHeadTrackTarget(this);
        if (GetRace()->QUsesHeadTrackAnims())
            pCurrentProcess->DisableLookAt(*this);
    }
}

float Actor::GetMaxHeadTrackDistance() const {
    const BGSKeyword *pkeywordDog = static_cast<const BGSKeyword *>(KeywordActorTypeDogDO_SC.QForm());
    if (pkeywordDog && HasKeyword(pkeywordDog, GetInstanceData()))
        return fAIMaxHeadTrackDistanceFar.Float();
    return GetRace()->QRaceSize() == RACE_SIZE_EXTRA_LARGE ? fAIMaxLargeCreatureHeadTrackDistance.Float() : fAIMaxHeadTrackDistance.Float();
}

float Actor::GetMaxHeadTrackDistanceFromPC() const {
    if (pRace->QRaceSize() == RACE_SIZE_EXTRA_LARGE)
        return fAIMaxLargeCreatureHeadTrackDistance.Float();
    return fAIMaxHeadTrackDistanceFromPC.Float();
}

float Actor::GetHeadTrackConeAngle() {
    float fresult = 0.0f;
    if (GetRace()->QUsesHeadTrackAnims())
        GetGraphVariable(FixedStrings::strMaxHeadTrackAngle, fresult);
    return fresult * 2.0f;
}

float Actor::GetPercentVoiceDone() {
    float fresult = 0.0f;
    if (fVoiceLengthTotal > 0.0f && fVoiceTimer > 0.0f && fVoiceTimer < fVoiceLengthTotal)
        fresult = (fVoiceLengthTotal - fVoiceTimer) / fVoiceLengthTotal * 100.0f;
    return fresult;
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

bool Actor::GetAlertSearch() {
    bool bflag = false;
    if (pCurrentProcess) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (ppack && ppack->GetPackType() == PTYPE_SEARCH_FOR_ATTACKER) {
            if (Procedure_Action[ppack->GetProcedureType()][pCurrentProcess->GetProcedureIndexRunning()] == PROCEDURE_ALERT_SEARCH)
                bflag = true;
        }
    }
    return bflag;
}

bool Actor::IsinSpectator() {
    TESPackage *ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == PTYPE_SPECTATOR)
        return true;
    return false;
}

bool Actor::IsAlarmed() {
    if (pCurrentProcess) {
        TESPackage *pbasepack = pCurrentProcess->GetCurrentPackage();
        if (pbasepack && pbasepack->GetPackType() == PTYPE_ALARM)
            return true;
    }
    return false;
}

bool Actor::IsWaiting() {
    TESPackage *presult = GetCurrentPackage();
    return presult && presult->GetProcedureType() != PACKAGE_PROCEDURE_NONE &&
           (presult->GetWaiting() || Procedure_Action[presult->GetProcedureType()][pCurrentProcess->GetProcedureIndexRunning()] == PROCEDURE_WAIT);
}

namespace NavMeshMovement {

SettingT<INISettingCollection> bUseNavMeshForMovement("bUseNavMeshForMovement:Actor", true);
SettingT<INISettingCollection> fNotVisibleNavmeshMoveDist("fNotVisibleNavmeshMoveDist:Actor", 2048.0f);
SettingT<INISettingCollection> fVisibleNavmeshMoveDist("fVisibleNavmeshMoveDist:Actor", 4096.0f);

}  // namespace NavMeshMovement

bool Actor::IsFleeing() {
    bool bresult = false;
    if (pCombatController && pCombatController->QActive()) {
        bresult = pCombatController->IsFleeing();
    } else if (pCurrentProcess && pCurrentProcess->GetFleeing()) {
        bresult = true;
    } else {
        TESPackage *presult = GetCurrentPackage();
        if (presult && (presult->GetPackType() == PTYPE_FLEE || presult->GetPackType() == PTYPE_FLEE_NON_COMBAT))
            bresult = true;
    }
    return bresult;
}

bool Actor::IsTalking() const {
    return !GetBit(BOOL_VOICE_FILE_DONE) || !GetBit(BOOL_SOUND_FILE_DONE) || fVoiceTimer > 0.0f;
}

bool Actor::CanDrawWeapon() const {
    return (!GetSwimming() || FightsInWater()) && GetSitSleepState() == SIT_SLEEP_NORMAL;
}

bool Actor::IsContinuingPackageforPC() {
    if (pCurrentProcess)
        return pCurrentProcess->ContinuingPackageforPC();
    return false;
}

void Actor::SetIsContinuingPackage(bool abflag) {
    if (pCurrentProcess)
        pCurrentProcess->SetContinuingPackage(abflag);
}

bool Actor::GetHeadingFixed() const {
    return (GetBit(BOOL_HEADING_FIXED) || IsKnockedOut()) && !IsMovementAnimationDriven();
}

void Actor::UnlockLockDoorsProcedure() {
    if (pCurrentProcess && !IsDead(false) && !pSaveLoadGame->GetSaveGameLoading()) {
        TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
        if (ppack && GetParentCell() && !ppack->IsInterruptPackage() && ppack->GetUnlockDoorsAtStart())
            TESDataHandler::QInstance().EnumReferencesCloseToPoint(GetParentCell(), GetLocationOnReference(), 5000.0f, GetLocationOnReference(), 5000.0f,
                                                                   AIProcessUtils::UnLockDoorsatLocation, reinterpret_cast<__int64>(this));
    }
}

void Actor::EvaluatePackageAfter3DLoaded(bool abResetAI) {
    SetFlag2(BOOL_EVP_BUFFERED_UNTIL_3D_LOADED, true);
    SetEVPBuffered(true);
    SetResetAI(abResetAI);
    if (pCurrentProcess)
        pCurrentProcess->SetLastTimeProcessed(Calendar::QInstance().GetHour() - 1.0f, false);
}

bool Actor::IsEating() {
    bool bflag = false;
    if (pCurrentProcess) {
        bflag = pCurrentProcess->GetEating();
        if (!bflag) {
            TESPackage *ppack = pCurrentProcess->GetCurrentPackage();
            if (ppack && ppack->GetPackType() == PTYPE_EAT && Procedure_Action[ppack->GetProcedureType()][pCurrentProcess->GetProcedureIndexRunning()] == PROCEDURE_EAT)
                bflag = true;
        }
    }
    return bflag;
}

bool Actor::IsSurfacing() {
    bool bretval = false;
    if (pCurrentProcess) {
        TESPackage *ppack = pCurrentProcess->GetPackageThatIsRunning();
        if (ppack && ppack->GetPackType() == PTYPE_SURFACE)
            bretval = true;
    }
    return bretval;
}

void Actor::TriggerPain(bool abVoice, bool abBlur) {
    TaskQueueInterface::GetInstance()->QueueActorTriggerPain(this, abVoice, abBlur);
}

void Actor::InitiateDoNothingPackage() {
    AutoMemContext tempMemContext(MC_AI_HIGH, true, BS_FILE, 18000);
    if (pCurrentProcess && GetProcessLevel() < PROCESS_TYPE_MIDDLE_LOW) {
        TESPackage *ppack = TESPackage::CreatePackage(PTYPE_DO_NOTHING);
        ppack->SetMustComplete(true);
        ppack->CalculateProcedureType(nullptr);
        PutCreatedPackage(ppack, false, true, false);
    }
}

void Actor::SetHasBeenEaten(bool abFlag) {
    if (IsDead(false)) {
        ExtraDismemberedLimbs *pextra;
        if (!QExtra().HasDismembermentExtra()) {
            pextra = QExtra().AddDismembermentExtra();
            AddChange(0x20000);
        } else {
            pextra = QExtra().GetDismembermentExtra();
        }
        pextra->SetEaten(abFlag);
    }
}

bool Actor::GetHasBeenEaten() {
    if (IsDead(false)) {
        const ExtraDismemberedLimbs *pextra = static_cast<const ExtraDismemberedLimbs *>(QExtra().GetExtraData(EXTRA_DISMEMBERED_LIMBS));
        if (pextra)
            return pextra->GetEaten();
    }
    return false;
}

NiPoint3 Actor::GetStartingAngle() {
    return NiPoint3(0.0f, 0.0f, EditorLocRot.z);
}

NiPoint3 Actor::GetStartingLocation() {
    return EditorLocCoord;
}

void Actor::SetActorStartingPosition() {
    SetEditorLocation();
}

bool Actor::IsCloseToGround(float afHeight) {
    bool bres = true;
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        NiAVObject *pbip = ActorUtils::GetBodyPart3D(*this, static_cast<BGSBodyPartDefs::LIMB_ENUM>(19), false, false);
        if (pbip) {
            NiPoint3 charPos;
            float fheight = pbip->GetWorldTranslate().z;
            pcon->GetPosition(charPos);
            fheight -= charPos.z;
            bres = fheight <= afHeight;
        }
    }
    return bres;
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

SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor() {}

unsigned char SaveLoadMagicCasterVisitor::QActiveCasters() const {
    return ucActiveCasters;
}

SaveGameMagicCasterVisitor::SaveGameMagicCasterVisitor(BGSSaveFormBuffer *apBuffer, Actor *apCastersOwner)
    : SaveLoadMagicCasterVisitor(apCastersOwner), pBuffer(apBuffer), bTrackMode(true) {}

bool SaveGameMagicCasterVisitor::operator()(MagicSystem::CastingSource aeCastingSource) {
    if (bTrackMode) {
        if (pCastersOwner->GetMagicCasterAt(aeCastingSource))
            ucActiveCasters |= 1 << aeCastingSource;
    } else if (ucActiveCasters & (1 << aeCastingSource)) {
        BSASSERT(18268, pCastersOwner && pCastersOwner->GetMagicCasterAt(aeCastingSource), "Magic Caster save game was set up incorrectly in Actor::SaveGame");
        pCastersOwner->GetMagicCasterAt(aeCastingSource)->SaveGame(pBuffer);
    }
    return true;
}

void SaveGameMagicCasterVisitor::TriggerSaveMode() {
    bTrackMode = false;
}

LoadGameMagicCasterVisitor::LoadGameMagicCasterVisitor(BGSLoadFormBuffer *apBuffer, Actor *apCastersOwner, unsigned char aucActiveCasters)
    : SaveLoadMagicCasterVisitor(apCastersOwner), pBuffer(apBuffer) {
    ucActiveCasters = aucActiveCasters;
}

bool LoadGameMagicCasterVisitor::operator()(MagicSystem::CastingSource aeCastingSource) {
    if (ucActiveCasters & (1 << aeCastingSource)) {
        BSASSERT(18428, pCastersOwner, "Magic Caster load game was set up incorrectly in Actor::LoadGame");
        pCastersOwner->GetMagicCaster(aeCastingSource)->LoadGame(pBuffer);
    }
    return true;
}

FinishLoadGameMagicCasterVisitor::FinishLoadGameMagicCasterVisitor(BGSLoadFormBuffer *apLoadGameBuffer) :
                                                                   pLoadGameBuffer(apLoadGameBuffer) {}

bool FinishLoadGameMagicCasterVisitor::operator()(MagicCaster *apCaster) {
    if (apCaster)
        apCaster->FinishLoadGame(pLoadGameBuffer);
    return true;
}

RevertSelectedSpellFunctor::RevertSelectedSpellFunctor(Actor *apCastersOwner) : SaveLoadMagicCasterVisitor(apCastersOwner) {}

bool RevertSelectedSpellFunctor::operator()(MagicSystem::CastingSource aeCastingSource) {
    pCastersOwner->SetSelectedSpell(aeCastingSource, nullptr);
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
    bool bresult = false;
    CalculateCurrentVendorFaction();
    if (pVendorFaction && pVendorFaction->QHasItemsForSale())
        bresult = true;
    return bresult;
}

bool Actor::GetOfferBarter() {
    bool bresult = false;
    CalculateCurrentVendorFaction();
    if (pVendorFaction && pVendorFaction->QHasItemsForSale())
        bresult = true;
    return bresult;
}

void Actor::SetRestrained(bool abFlag) {
    if (abFlag) {
        SetLifeState(ACTOR_LIFE_STATE_RESTRAINED);
        ClearMoveModeAll();
    } else if (GetLifeState() == ACTOR_LIFE_STATE_RESTRAINED) {
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
    }
}

void Actor::SetReanimated(bool abFlag) {
    if (abFlag)
        SetLifeState(ACTOR_LIFE_STATE_REANIMATE);
    else
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

void Actor::SetGhost(bool abflag) {
    bool bghost = GetActorBase()->GetIsGhost();
    if (bghost == abflag)
        QExtra().RemoveExtra(EXTRA_GHOST);
    else
        QExtra().SetGhost(abflag);
    if (pCurrentProcess)
        pCurrentProcess->SetCachedValueFlag(static_cast<CachedValues::Flags>(0x100000), abflag);
    AddChange(0x80000000);
}

void Actor::WarpActorAndFollowers(TESObjectREFR *apMarker, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData) {
    WarpActorAndFollowers(apMarker->GetLocationOnReference(), apMarker->GetAngleOnReference().z, 0.0f, apMarker->GetParentCell(), apMarker->GetWorldSpace(),
                          abUseFollowerSpacing, abMoveFollowersEvenIfVisible, abUpdateData);
}

void Actor::WarpActorAndFollowers(const NiPoint3 &aLocation, float afAngle, float afPitch, TESObjectCELL *apCell, TESWorldSpace *apWorldspace, bool abUseFollowerSpacing,
                                  bool abMoveFollowersEvenIfVisible, bool abUpdateData) {
    if (apCell || apWorldspace) {
        WarpTo(aLocation, afAngle, afPitch, apCell, apWorldspace, abUpdateData, false, false);
        WarpFollowers(aLocation, afAngle, afPitch, apCell, apWorldspace, abUseFollowerSpacing, abMoveFollowersEvenIfVisible);
    } else {
        BSWARNING(WARN_AI, "WarpActorAndFollowers() - Invalid target (nullptr cell and nullptr worldspace)");
    }
}

void Actor::ClearProcessItems() {
    if (pCurrentProcess)
        pCurrentProcess->ClearEquippedItems(this);
}

void Actor::SetFaceGenGeomHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &arhHandle) {
    pCurrentProcess->SetFaceGenGeomHandle(arhHandle);
}

BGSSoundDescriptorForm *Actor::GetPickUpSound(TESBoundObject *apBoundObj, bool abPickUp, bool abUse) {
    if (apBoundObj) {
        if (abUse && apBoundObj->GetFormType() == ALCH_ID)
            return static_cast<AlchemyItem *>(apBoundObj)->QConsumptionSound();
        if (abPickUp)
            return BGSPickupPutdownSounds::GetPickupSound(apBoundObj, true);
        return BGSPickupPutdownSounds::GetPutdownSound(apBoundObj, true);
    }
    return nullptr;
}

const NiPoint3 &Actor::GetLocationOnActor() const {
    if (GetSwimming() && GetRelevantWaterHeight() != -FLT_MAX && pCurrentProcess)
        return pCurrentProcess->GetLocationOffsetByWaterLevel(*this);
    return GetLocationOnReference();
}

void Actor::OffsetLocationByWaterLevel(NiPoint3 &arLocation) const {
    arLocation = GetLocationOnReference();
    TESObjectCELL *pcell = GetParentCell();
    if (pcell && pcell->HasWater()) {
        float fwaterHeight = GetRelevantWaterHeight() - 5.0f;
        float fswimHeight = GetHeight() * 0.75f + arLocation.z;
        if (fswimHeight < fwaterHeight)
            arLocation.z = fswimHeight;
        else
            arLocation.z = fwaterHeight;
    }
}

NiMatrix3 &Actor::GetActorOrientation(NiMatrix3 &arOrientation) const {
    NiPoint3 rotation;
    return GetActorOrientation(GetActorRotation(rotation), arOrientation);
}

NiMatrix3 &Actor::GetActorOrientation(const NiPoint3 &arRotation, NiMatrix3 &arOrientation) {
    arOrientation.FromEulerAnglesZXY(arRotation.z, arRotation.x, arRotation.y);
    return arOrientation;
}

bool Actor::PathFindImmediate() {
    bool bflag = false;
    TESObjectREFRPtr sptarg(pCurrentProcess->GetTarget());
    if (pCombatController && sptarg && (sptarg->GetWorldSpace() != GetWorldSpace() || sptarg->GetParentCell() != GetParentCell()))
        bflag = true;
    return bflag;
}

bool Actor::QDoubleGravity() {
    return pCurrentProcess ? (GetMoveMode() & 0x481) == 0x81 : false;
}

BSPointerHandle<Actor> Actor::GetCommandingActor() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetCommandingActor();
    return BSUntypedPointerHandle<>::hNull;
}

Actor *Actor::SetUpTalkingActivatorActor(Actor *apTarget, Actor *&) {
    apTarget->AddChange(0x80000000);
    pCurrentProcess->SetTarget(this, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apTarget));
    return apTarget;
}

BSTSmallArray<IDLE_REPLAY_DELAY, 1> *Actor::GetReplayDelayArray() {
    return pCurrentProcess ? pCurrentProcess->GetReplayDelayArray() : nullptr;
}

void Actor::CreateActorMover() {
    delete pActorMover;
    pActorMover = new ActorMover(this);
}

void Actor::DestroyActorMover() {
    if (pActorMover) {
        delete pActorMover;
        pActorMover = nullptr;
    }
}

const BSTSmartPointer<MovementControllerNPC> &Actor::QMovementControllerNPC() const {
    return spMovementController;
}

void Actor::DestroyMovementController() {
    spMovementController = nullptr;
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

bool Actor::SetPathfindingGoal(const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21113);
    BSASSERT(21114, apCell || apWorldSpace, "Actor::SetPathfindingGoal() - nullptr Cell and Worldspace, check calling function");
    return GetCurrentActorMover()->SetGoal(aGoalLocation, apCell, apWorldSpace, afTargetRadius, apAvoidNodes);
}

bool Actor::SetPathfindingGoal(TESObjectREFR *apReference, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21126);
    return GetCurrentActorMover()->SetGoal(apReference, afTargetRadius, apAvoidNodes);
}

bool Actor::SetPathfindingGoalAndAngle(const NiPoint3 &aGoalLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, float afAngleToFace, float afTargetRadius,
                                       float afAngleTolerance, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21141);
    return GetCurrentActorMover()->SetGoalAndAngle(aGoalLocation, apCell, apWorldSpace, afAngleToFace, afTargetRadius, afAngleTolerance, apAvoidNodes);
}

bool Actor::SetPathfindingGoalAndAngle(TESObjectREFR *apReference, float afTargetRadius, float afAngleTolerance, BSPathingAvoidNodeArray *apAvoidNodes) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21153);
    return GetCurrentActorMover()->SetGoalAndAngle(apReference, afTargetRadius, afAngleTolerance, apAvoidNodes);
}

bool Actor::ComputeDistanceFromPathAndGoal(const BSPathingLocation &arLocation, DistanceFromPointToPathInfo &arRetDistanceInfo) const {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21165);
    return GetCurrentActorMover()->ComputeDistanceFromPathAndGoal(arLocation, arRetDistanceInfo);
}

bool Actor::ComputeDistanceFromPathAndGoal(const NiPoint3 &arLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace, DistanceFromPointToPathInfo &arRetDistanceInfo) const {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21179);
    BSPathingLocation loc = BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance().MakePathingLocation(arLocation, apCell, apWorldSpace);
    return ComputeDistanceFromPathAndGoal(loc, arRetDistanceInfo);
}

bool Actor::GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest> &aspRetPathingRequest) const {
    return GetCurrentActorMover()->GetCurrentRequest(aspRetPathingRequest);
}

bool Actor::GetCurrentPathingSolution(BSTSmartPointer<BSPathingSolution> &aspRetPathingSolution) const {
    return GetCurrentActorMover()->GetCurrentSolution(aspRetPathingSolution);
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

bool Actor::GetCachedPathingLocation(BSPathingLocation &arPathingLocation) const {
    return pCurrentProcess ? pCurrentProcess->GetCachedPathingLocation(*this, arPathingLocation) : false;
}

bool Actor::IsPathValid() const {
    return GetCurrentActorMover()->IsPathValid();
}

NiPoint3 Actor::GetNextNodeLocation() {
    return GetCurrentActorMover()->GetNextNodeLocation();
}

unsigned int Actor::GetCurrentNodeIndex() {
    return GetCurrentActorMover()->GetCurrentNodeIndex();
}

bool Actor::GetNodeLocation(unsigned int aiIndex, NiPoint3 &arLocation) {
    return GetCurrentActorMover()->GetNodeLocation(aiIndex, arLocation);
}

BSPathingLocation *Actor::GetFailedPathDestination() {
    return GetCurrentActorMover()->GetFailedPathDestination();
}

void Actor::ClearPath() {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21447);
    GetCurrentActorMover()->ClearPath();
}

void Actor::ForceRepath() {
    if (HasActivePath()) {
        IMovementSetGoal *psetGoal = spMovementController->GetInterface<IMovementSetGoal>();
        if (psetGoal)
            psetGoal->ForceRepath();
    }
}

bool Actor::RotateActor(float afTargetAngle, float afAngleTolerance) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 21468);
    return CanMove() && IsInFlyRotateState() ? GetCurrentActorMover()->RequestRotateActor(afTargetAngle, afAngleTolerance) : true;
}

bool Actor::DidPathingFail() const {
    return GetCurrentActorMover()->DidPathingFail();
}

bool Actor::IsPathingComplete() const {
    return GetCurrentActorMover()->IsPathingComplete();
}

bool Actor::IsPathing() const {
    return GetCurrentActorMover()->IsPathing();
}

bool Actor::IsStopping() const {
    return GetCurrentActorMover()->IsStopping();
}

bool Actor::IsWaitingOnPath() const {
    return GetCurrentActorMover()->IsWaitingOnPath();
}

bool Actor::IsWaitingForAvoidance() const {
    return GetCurrentActorMover()->IsWaitingForAvoidance();
}

bool Actor::HasActivePath() const {
    ActorMover *pactorMover = GetCurrentActorMover();
    return pactorMover->IsPathValid() && !pactorMover->IsStopping();
}

void Actor::SetLookAtTarget(const NiPoint3 &arPoint, float afAngleTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(arPoint, afAngleTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

void Actor::SetLookAtTarget(const float afAngleToleranceCCW, const float afAngleToleranceCW, const NiPoint3 &arPoint, const float afNormalizedRotationSpeed,
                            const float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(arPoint, afAngleToleranceCCW, afAngleToleranceCW, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

void Actor::SetLookAtTarget(float afAngle, float afAngleTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration) {
    GetCurrentActorMover()->SetLookAtTarget(afAngle, afAngleTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

bool Actor::GetLookAtTarget(NiPoint3 &arPoint) const {
    bool bresult = false;
    if (spMovementController) {
        const IMovementQueryState *pqueryState = spMovementController->GetInterface<IMovementQueryState>();
        if (pqueryState) {
            const BSPathingFaceTarget &faceTarget = pqueryState->QFaceTarget();
            if (faceTarget.eType == BSPathingFaceTarget::FACE_TARGET_POINT || faceTarget.eType == BSPathingFaceTarget::FACE_TARGET_POINT_HEADING) {
                arPoint = faceTarget.Point;
                bresult = true;
            }
        }
    }
    return bresult;
}

bool Actor::HasLookAtTarget() const {
    return GetCurrentActorMover()->HasLookAtTarget();
}

bool Actor::CanLookAtTarget() const {
    return CanMove() && !GetBit(BOOL_HEADING_FIXED) && (!IsPathing() || CanStrafe());
}

void Actor::ClearLookAtTarget() {
    GetCurrentActorMover()->ClearLookAtTarget();
}

bool Actor::GetAnimationMovementState(BSFixedString &arState) const {
    bool bret = false;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (GetAnimationGraphManager(spgraphManager)) {
        AnimationSystemUtils::GetMotionStateFunctor motionStateFunctor(arState);
        spgraphManager->VisitActiveGraph(motionStateFunctor);
        bret = motionStateFunctor.bSuccessful;
    }
    return bret;
}

BGSMovementType::BaseMoveType Actor::GetCurrentMovementType() const {
    BGSMovementType::BaseMoveType eres = BGSMovementType::DEFAULT;
    if (GetFlying())
        eres = BGSMovementType::FLY;
    else if (GetSwimming())
        eres = BGSMovementType::SWIM;
    else if (GetSneaking())
        eres = BGSMovementType::SNEAK;
    return eres;
}

bool Actor::UseScreenSpaceMovement() const {
    if (!PlayerCamera::QInstance().IsInFurnitureMode()) {
        bool buseScreenSpace = GetWeaponState() < WEAPON_DRAWING || GetWeaponState() > WEAPON_SHEATHING;
        if ((IsMount() || buseScreenSpace) && bUseScreenSpaceControlsSC.Bool())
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
    bool bresult = false;
    SetLimbRemoved(aeLimb, false);
    NiNode *plimbRoot = pCurrentProcess->GetDamageNode(aeLimb);
    if (plimbRoot) {
        plimbRoot->SetAppCulled(false);
        bhkWorld *phw = GetParentCell()->GetbhkWorld();
        if (phw)
            phw->AddObjects(plimbRoot, true, false, 0, true, nullptr);
        bresult = true;
    }
    return bresult;
}

void Actor::IntegrateFactionArrays(BSTSmallArray<TESFaction *, 128> &arOutArray) const {
    const BSTArray<FACTION_RANK> &rmyfactionsA = GetActorBase()->GetFactionRanks();
    ExtraFactionChanges *pmyFactionChanges = QExtra().GetFactionChangesExtra();
    if (pmyFactionChanges)
        FactionUtil::IntegrateFactionArrays(arOutArray, rmyfactionsA, pmyFactionChanges->QFactionChanges());
    else
        FactionUtil::CopyFactionArray(arOutArray, rmyfactionsA);
}

int Actor::GetFactionRank(const TESFaction *apFaction, bool abPC) const {
    int irank = -1;
    ExtraFactionChanges *pmyFactionChanges = QExtra().GetFactionChangesExtra();
    if (!pmyFactionChanges || !pmyFactionChanges->GetFactionRank(apFaction, irank))
        irank = GetActorBase()->GetFactionRank(apFaction, abPC);
    return irank;
}

bool Actor::HasFactionThatCaresAboutCrime(TESFaction *apFaction) {
    TESFaction *pmycrimefaction = GetCrimeTrackingFaction();
    if (pmycrimefaction)
        return pmycrimefaction == apFaction ? true : pmycrimefaction->IsFactionInCrimeGroup(apFaction);
    return false;
}

void Actor::ModFactionRank(TESFaction *apFaction, char acModify, bool abPC) {
    if (apFaction) {
        int iCurrRank = GetFactionRank(apFaction, abPC);
        if (iCurrRank > -1) {
            iCurrRank += acModify;
            if (iCurrRank < 0)
                iCurrRank = 0;
            SetFactionRank(apFaction, iCurrRank);
        }
    }
}

FIGHT_REACTION UpdateFightReaction(FIGHT_REACTION aeCurrentFightReaction, TESFaction *apFaction1, TESFaction *apFaction2) {
    FIGHT_REACTION etempReaction = apFaction1->GetFactionCombatRelation(apFaction2);
    switch (aeCurrentFightReaction) {
        case FIGHT_REACTION_NEUTRAL:
            aeCurrentFightReaction = etempReaction;
            break;
        case FIGHT_REACTION_ENEMY:
            if (etempReaction != FIGHT_REACTION_NEUTRAL)
                aeCurrentFightReaction = etempReaction;
            break;
        case FIGHT_REACTION_FRIEND:
            if (etempReaction == FIGHT_REACTION_ALLY)
                aeCurrentFightReaction = FIGHT_REACTION_ALLY;
            break;
    }
    return aeCurrentFightReaction;
}

FIGHT_REACTION Actor::GetFactionFightReaction(Actor *apActor) {
    if (apActor && apActor->GetProcessLevel() == PROCESS_TYPE_HIGH) {
        ActorKnowledge *pknowledge = CreateActorKnowledge(apActor);
        if (pknowledge)
            return pknowledge->GetFightReaction();
    }
    return CalculateFactionFightReaction(apActor, false);
}

ClearActorCachedFightReactionFunctor::ClearActorCachedFightReactionFunctor(Actor *apActor) : pActor(apActor) {}

bool ClearActorCachedFightReactionFunctor::operator()(BSPointerHandle<Actor> ahActor) const {
    ActorPtr spactor(ahActor);
    if (spactor)
        spactor->ClearCachedFactionFightReaction(pActor);
    return true;
}

BSContainer::ForEachResult ClearKnowledgeCachedFightReactionFunctor::operator()(unsigned int, const NiPointer<ActorKnowledge> &arspKnowledge) const {
    arspKnowledge->ClearFightReaction();
    return BSContainer::Continue;
}

void Actor::ClearCachedFactionFightReaction(Actor *apActor) {
    ActorKnowledge *pknowledge = GetActorKnowledge(apActor);
    if (pknowledge) {
        pknowledge->ClearFightReaction();
        pCurrentProcess->ForceDetectionUpdate();
    }
}

void Actor::UpdateCachedFactionData() {
    ClearCachedFactionFightReaction(true);
    CalculateGuard();
    if (pCurrentProcess)
        pCurrentProcess->SetCachedValueDirty(CachedValues::CVF_OWNER_IS_IN_COMBATANT_FACTION);
}

FindHorsetoRideFunctor::FindHorsetoRideFunctor(Actor *apActor) : pActor(apActor), pHorse(0), bSteal(false) {}

bool FindHorsetoRideFunctor::operator()(BSPointerHandle<Actor> ahActor) {
    bool bcontinue = true;
    ActorPtr spactor(ahActor);
    if (spactor && spactor->IsHorse() && !spactor->IsBeingRidden()) {
        if (spactor->GetDistanceSqFromReference(pActor, false, false, true) <= fAIHorseSearchDistance.Float() * fAIHorseSearchDistance.Float()) {
            if (!spactor->IsMountDismount() && (bSteal || spactor->IsAnOwner(pActor, true, true))) {
                pHorse = spactor;
                bcontinue = false;
            }
        }
    }
    return bcontinue;
}

Actor *Actor::FindHorsetoRide(bool abSteal) {
    FindHorsetoRideFunctor actorFunctor(this);
    actorFunctor.bSteal = abSteal;
    ProcessLists::QInstance().ForHighProcessArray(actorFunctor);
    return actorFunctor.pHorse;
}

void Actor::AddFaction(TESFaction *apFaction, int aiRank) {
    TESNPC *pnpc = GetNPC();
    if (pnpc->QUnique() && !pnpc->GetUsesLeveledTemplate(-1)) {
        pnpc->SetFactionRank(apFaction, aiRank);
    } else {
        AddChange(0x80000000);
        ExtraFactionChanges *pextra = QExtra().GetFactionChangesExtra();
        if (!pextra) {
            QExtra().AddFactionChangesExtra();
            pextra = QExtra().GetFactionChangesExtra();
        }
        if (pextra)
            pextra->AddToFaction(apFaction, aiRank);
    }
    UpdateCachedFactionData();
}

bool Actor::IsInFaction(const TESFaction *apFaction) const {
    ExtraFactionChanges *pextra = QExtra().GetFactionChangesExtra();
    bool binfaction = GetActorBase()->IsInFaction(apFaction);
    if (pextra) {
        if (pextra->GetIsExpelled(apFaction))
            binfaction = false;
        else if (!binfaction && pextra->GetIsInFaction(apFaction))
            binfaction = true;
    }
    if (GetCrimeTrackingFaction() == apFaction)
        binfaction = true;
    return binfaction;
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

bool Actor::CanRotate() {
    return IsMobile() && IsInFlyRotateState() && (GetProcessLevel() != PROCESS_TYPE_HIGH || !pCurrentProcess->GetPathLookAtTarget());
}

bool Actor::RequestRotate(NiPoint3 aTargetPoint, float afAngleTolerance) {
    bool brotateNeeded = true;
    if (CanRotate())
        brotateNeeded = GetCurrentActorMover()->RequestRotateActor(aTargetPoint, afAngleTolerance);
    return brotateNeeded;
}

bool Actor::RequestRotate(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest> &arRequest, float afAngleTolerance) {
    bool brotateNeeded = true;
    if (CanRotate())
        brotateNeeded = GetCurrentActorMover()->RequestRotateActor(aTargetPoint, arRequest, afAngleTolerance);
    return brotateNeeded;
}

bool Actor::RequestRotate(float afTargetAngle, BSTSmartPointer<BSPathingRequest> &arRequest, float afAngleTolerance) {
    bool brotateNeeded = true;
    if (CanRotate())
        brotateNeeded = GetCurrentActorMover()->RequestRotateActor(afTargetAngle, arRequest, afAngleTolerance);
    return brotateNeeded;
}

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
    fTimeronAction = fActorAlertSoundTimer.Float();
}

void Actor::DialogueConversationCallBack(void *apContext, bool abSucceeded) {
    TESForm *pform = TESForm::GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
    if (pform) {
        Actor *pactor = pform->IsActor();
        if (pactor) {
            if (abSucceeded)
                pactor->SetSoundCallBack(1);
            else
                pactor->fVoiceTimer = fSubtitleSpeechDelay.Float();
            pactor->SetSoundCallBackSuccess(abSucceeded);
        }
    }
}

void Actor::ChangeDialogueAnimation(void *apContext, bool abSucceeded) {
    TESForm *pform = TESForm::GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
    if (pform) {
        Actor *pactor = pform->IsActor();
        if (pactor) {
            if (!abSucceeded)
                pactor->fVoiceTimer = fSubtitleSpeechDelay.Float();
            else
                pactor->SetSoundCallBack(2);
            pactor->SetSoundCallBackSuccess(abSucceeded);
        }
    }
}

void Actor::SetRunOnceExtraPackage(TESPackage *apPack, char acDay) {
    QExtra().SetRunOnceExtraPackage(apPack, acDay);
    AddChange(0x80000000);
}

void Actor::AddFollower(Actor *apFollower, float afIntendedDistance) {
    if (apFollower) {
        QExtra().AddFollower(apFollower->GetActorHandle(), afIntendedDistance);
        AddChange(0x800);
    }
}

bool Actor::HasFollower(Actor *apFollower) {
    return apFollower ? QExtra().HasFollower(apFollower->GetActorHandle()) : false;
}

void Actor::SetAttackOnSight(bool abAttack) {
    SetFlag(BOOL_ATTACK_ON_SIGHT, abAttack);
}

void Actor::SetEssential(bool abEssential) {
    SetFlag(BOOL_ESSENTIAL, abEssential);
}

void Actor::RemoveEnemyFlagFromAllFactions() {
    for (BSSimpleList<Crime *> *pcrimelist = QExtra().GetPlayerCrimeList(); pcrimelist; pcrimelist = pcrimelist->GetNext()) {
        Crime *pcrime = pcrimelist->GetItem();
        if (!pcrime)
            break;
        if (pcrime->QCrimeFaction())
            pcrime->QCrimeFaction()->SetPCAnEnemy(false, false);
    }
    SetAngryAtPlayer(false);
}

void Actor::AddBackCrime(Crime *apCrime) {
    if (apCrime->QCrimeFaction())
        apCrime->QCrimeFaction()->SetPCAnEnemy(true, true);
    ProcessLists::QInstance().AddtoGlobalCrimeList(apCrime);
    if (apCrime->GetCriminal() == hPlayer)
        QExtra().AddToPlayerCrimeList(apCrime, Calendar::QInstance().GetHour());
}

void Actor::FadeIn() {
    if (pCurrentProcess)
        pCurrentProcess->FadeIn(this, false);
}

void Actor::FadeOut() {
    if (pCurrentProcess)
        pCurrentProcess->FadeOut(this, nullptr, false);
}

float Actor::GetFadePercent() {
    return GetProcessLevel() == PROCESS_TYPE_HIGH ? pCurrentProcess->GetFadeAlpha() : 1.0f;
}

void Actor::FadeSkins(NiAVObject *apObj, float afAlpha) {
    BSGeometry *pgeom = apObj->IsGeometry();
    if (pgeom && !pgeom->IsLinesGeom()) {
        BSShaderProperty *pnlp = pgeom->QShaderProperty();
        if (pnlp)
            pnlp->SetMaterialAlpha(afAlpha);
    }
    NiNode *pnode = apObj->IsNode();
    if (pnode) {
        for (unsigned int ui = 0; ui < pnode->GetArrayCount(); ++ui) {
            NiAVObject *pchild = pnode->GetAt(ui);
            if (pchild)
                FadeSkins(pchild, afAlpha);
        }
    }
}

bool Actor::IsInvulnerable() const {
    return GetActorBase()->GetInvulnerable() || GetGhost() || IsChild();
}

float Actor::GetHeading() const {
    return GetAngleOnReference().z;
}

float Actor::GetRadius() const {
    return CachedUtils::GetCachedRadius(*this);
}

float Actor::GetPathingRadius() const {
    return GetWidth() * 0.5f + 5.0f;
}

float Actor::GetFlightRadius() const {
    TESRace *prace = GetRace();
    if (prace)
        return prace->QFlightRadius() * GetScale();
    return 0.0f;
}

float Actor::GetActorWidthOrRefDiameter() const {
    return CachedUtils::GetCachedWidth(*this);
}

float Actor::GetActorHeightOrRefBound() const {
    return GetHeight();
}

float Actor::GetWidth() const {
    return CachedUtils::GetCachedWidth(*this);
}

float Actor::GetLength() const {
    return CachedUtils::GetCachedLength(*this);
}

float Actor::GetForwardLength() const {
    return CachedUtils::GetCachedForwardLength(*this);
}

float Actor::GetEyeLevel() const {
    if (QIsPlayer())
        return PlayerCamera::QInstance().Get3rdPersonCameraEyeHeight();
    return CachedUtils::GetCachedEyeLevel(*this);
}

ACTOR_AGGRESSION Actor::GetActorAggression() {
    return static_cast<ACTOR_AGGRESSION>(static_cast<int>(GetActorValue(ActorValue::QAGGRESSION())));
}

ACTOR_ASSISTANCE Actor::GetActorAssistance() {
    return static_cast<ACTOR_ASSISTANCE>(static_cast<int>(GetActorValue(ActorValue::QASSISTANCE())));
}

ACTOR_CONFIDENCE Actor::GetActorConfidence() {
    return static_cast<ACTOR_CONFIDENCE>(static_cast<int>(GetActorValue(ActorValue::QCONFIDENCE())));
}

FindNPCActorInFactionFunctor::FindNPCActorInFactionFunctor(TESFaction *apFaction) : pNPC(0), pActor(0), pFaction(apFaction) {}

BSContainer::ForEachResult FindNPCActorInFactionFunctor::operator()(TESForm *apForm) {
    TESNPC *pnpc = apForm->GetFormType() == NPC__ID ? static_cast<TESNPC *>(apForm) : nullptr;
    if (pnpc && pnpc->QUnique()) {
        if (!pNPC && pnpc->IsInFaction(pFaction))
            pNPC = pnpc;
        pActor = TESNPC::GetUniqueActor(pnpc);
        if (pActor && pActor->IsInFaction(pFaction)) {
            pNPC = pnpc;
            return BSContainer::Stop;
        }
        pActor = nullptr;
    }
    return BSContainer::Continue;
}

bool Actor::IsProcessingTresPassAlarm() {
    AIProcess *pproc = pCurrentProcess;
    if (pproc) {
        TESPackage *ppack = pproc->GetPackageThatIsRunning();
        if (ppack && ppack->GetPackType() == PTYPE_TRESPASS)
            return true;
    }
    return false;
}

bool Actor::IsTryingToEnterFurniture() const {
    return QInteractingState() == IS_WAITING_TO_INTERACT || QInteractingState() == IS_WAITING_TO_STOP_INTERACTING;
}

void Actor::UpdateCombatData() {
    if (IsInCombat()) {
        CombatController *pcombatController = QCombatController();
        if (pcombatController) {
            hCurrentCombatTarget = pcombatController->QTargetHandle();
            SetSearchingInCombat(pcombatController->IsSearching());
        }
    } else {
        SetSearchingInCombat(false);
        hCurrentCombatTarget = 0;
    }
}

bool Actor::HasKeywordHelper(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const {
    const TBO_InstanceData *pdata = apData;
    if (!pdata)
        pdata = GetInstanceData();
    bool bretval = TESObjectREFR::HasKeywordHelper(apKeyword, pdata);
    if (apKeyword && !bretval && pRace) {
        if (pRace->HasKeyword(apKeyword, pdata))
            bretval = true;
    }
    return bretval;
}

bhkCharacterController *Actor::GetCharController() const {
    return pCurrentProcess ? pCurrentProcess->GetCharController() : nullptr;
}

void Actor::EnableCollision() const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        pcon->SetNoSim(false);
        if (GetSitSleepState() == SIT_SLEEP_NORMAL) {
            CFilter filter = pcon->GetCollisionFilterInfo();
            filter.SetCCTriggerOnly(false);
            TaskQueueInterface::GetInstance()->QueueHavokCollisionFilterChange(pcon, filter);
        }
    }
}

void Actor::DisableCollision() const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        pcon->SetNoSim(true);
        if (GetSitSleepState() == SIT_SLEEP_NORMAL) {
            CFilter filter = pcon->GetCollisionFilterInfo();
            filter.SetCCTriggerOnly(true);
            TaskQueueInterface::GetInstance()->QueueHavokCollisionFilterChange(pcon, filter);
        }
    }
}

void Actor::StartFloating() const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon)
        pcon->SetTrueState(hknpCharacterState::HK_CHARACTER_USER_STATE_1);
}

void Actor::StopFloating() const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon)
        pcon->SetTrueState(GetCCWantState(*this));
}

void Actor::SetAvoidanceDisabled(bool) {}

unsigned int Actor::CheckHighDetail() {
    float fdistSqr = GetDistanceSqFromPoint(pPlayer->GetLocationOnReference());
    float fmaxDistance = GetMaxHeadTrackDistanceFromPC();
    return fmaxDistance * fmaxDistance >= fdistSqr;
}

float Actor::GetLastTimeProcessed(bool aNegateTimeAdjustments) {
    if (pCurrentProcess)
        return pCurrentProcess->GetLastTimeProcessed(aNegateTimeAdjustments);
    return -1.0f;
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
    return GetProcessLevel();
}

void Actor::InitLastTimeProcessed() {
    if (pCurrentProcess)
        pCurrentProcess->ComputeLastTimeProcessed();
}

CFilter Actor::GetCollisionFilter() const {
    bhkCharacterController *pcon = GetCharController();
    return pcon ? pcon->GetCollisionFilterInfo() : CFilter(0);
}

CFilter Actor::GetCollisionObjectFilter() {
    bhkNPCollisionObject *pcolObject = bhkUtilFunctions::FindFirstCollisionObject(TESObjectREFR::Get3D());
    return pcolObject ? pcolObject->GetCollisionFilterInfo() : CFilter(0);
}

void Actor::DeleteCurrentProcess() {
    PreDeleteCachedActorValues();
    delete pCurrentProcess;
    pCurrentProcess = nullptr;
}

void Actor::SetDelete(bool abDeleted) {
    TESObjectREFR::SetDelete(abDeleted);
    if (abDeleted)
        ProcessLists::QInstance().AddActorToTempChangeList(this);
}

bool Actor::DetachCharController() {
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        pcon->SetWorld(nullptr);
        return true;
    }
    return false;
}

void Actor::GetLinearVelocity(NiPoint3 &arVelocity) const {
    bhkCharacterController *pcon = GetCharController();
    if (pcon && pcon->GetWorld() && !IsDead(true))
        arVelocity = pcon->QCachedLinearVelocity();
    else
        TESObjectREFR::GetLinearVelocity(arVelocity);
}

bool Actor::IsInPlayerFollowerWarpRestrictedArea() const {
    TESObjectCELL *pCurrentCell = GetParentCell();
    bool retValue = false;
    if (pCurrentCell)
        retValue = pCurrentCell->PlayerFollowersCantWarpHere();
    TESWorldSpace *pCurrentWorldSpace = GetWorldSpace();
    if (pCurrentWorldSpace && !retValue)
        retValue = pCurrentWorldSpace->PlayerFollowersCantWarpHere();
    return retValue;
}

void Actor::ModHeading(float afModAngle) {
    SetHeading(GetHeading() + afModAngle);
}

float Actor::GetLooking() const {
    bhkCharacterController *pcon = GetCharController();
    return (pcon && !GetFlying() && !IsImmobile() ? pcon->QPitchAngle() : 0.0f) + GetAngleOnReference().x;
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
    SetLooking(afModAngle + GetAngleOnReference().x);
}

float Actor::GetBanking() const {
    return GetAngleOnReference().y;
}

void Actor::SetBanking(float afAngle) {
    const TESRace *praceC = GetRace();
    const float fmaxRollC = (praceC ? praceC->QMaxRoll() : 90.0f) * DEG_TO_RAD;
    BSClamp(afAngle, -fmaxRollC, fmaxRollC);
    SetAngleOnReferenceY(afAngle);
}

void Actor::ModBanking(const float afModAngleC) {
    SetBanking(GetAngleOnReference().y + afModAngleC);
}

void Actor::SetChaseBip(bool abTF) {
    bhkCharacterController *pcon = GetCharController();
    if (pcon)
        pcon->SetFlag(0x800, abTF);
}

TESPackage *Actor::GetCurrentPackage() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetPackageThatIsRunning();
    return nullptr;
}

bool Actor::IsinDialogue() {
    TESPackage *ppack = GetCurrentPackage();
    if (ppack && ppack->GetPackType() == PTYPE_IN_GAME_DIALOGUE)
        return true;
    return false;
}

unsigned int Actor::GetChangeFlagsForPackage(TESPackage *apPackage) {
    return 0;
}

void Actor::AddChangeFlagsForPackage(TESPackage *) {}

void Actor::PauseCurrentDialogue() {
    if (pCurrentProcess) {
        BSSoundHandle handle = pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        if (handle.IsValid() || fVoiceTimer > 0.0f)
            handle.Pause();
    }
}

void Actor::ResumeCurrentDialogue() {
    if (pCurrentProcess) {
        BSSoundHandle handle = pCurrentProcess->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        if (handle.IsValid() || fVoiceTimer > 0.0f)
            handle.Play();
    }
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

void Actor::SayToCallBack(void *apContext, bool abSucceeded) {
    TESForm *pform = TESForm::GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
    if (pform) {
        Actor *pactor = pform->IsActor();
        if (pactor) {
            if (!pactor->GetBit(BOOL_DO_NOT_RUN_SAY_TO_CALLBACK)) {
                pactor->SetSoundCallBack(0);
                pactor->SetSoundCallBackSuccess(abSucceeded);
            } else {
                pactor->SetDoNotRunSayToCallBack(false);
            }
        }
    }
}

void Actor::SoundFileStartedCallBack(void *apContext, int) {
    TESForm::GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
}

void Actor::DisplaySubTitleCallback(void *apContext, int) {
    TESForm *pform = TESForm::GetFormByNumericID(reinterpret_cast<unsigned int>(apContext));
    if (pform) {
        Actor *pactor = pform->IsActor();
        if (pactor)
            pactor->SetSoundCallBack(3);
    }
}

void Actor::UpdatePackageStartLocation() {
    if (QExtra().GetPackageStartLocation() && GetCurrentPackage())
        SetPackageStartLocation(GetWorldSpace(), GetParentCell(), GetLocationOnReference(), GetAngleOnReference().z);
}

void Actor::SetHeading(TESObjectREFR *apTargetReference) {
    NiPoint3 movedir = apTargetReference->GetLocationOnReference() - GetLocationOnReference();
    if (movedir.ValidZAngle())
        SetHeading(movedir.GetZAngleFromVector());
}

ActorKnowledge *Actor::GetActorKnowledge(Actor *apTarget) {
    if (pCurrentProcess)
        return pCurrentProcess->GetActorKnowledge(apTarget);
    return nullptr;
}

ActorKnowledge *Actor::CreateActorKnowledge(Actor *apTarget) {
    return pCurrentProcess ? pCurrentProcess->CreateActorKnowledge(this, apTarget) : nullptr;
}

DetectionState *Actor::GetDetectionState(Actor *apTarget) {
    ActorKnowledge *pknowledge = GetActorKnowledge(apTarget);
    if (pknowledge)
        return pknowledge->QDetectionState();
    return nullptr;
}

DetectionState *Actor::RequestDetectionState(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = nullptr;
    if (apTarget && GetProcessLevel() == PROCESS_TYPE_HIGH) {
        ActorKnowledge *pknowledge = CreateActorKnowledge(apTarget);
        if (pknowledge)
            pdetectionState = pknowledge->RequestDetectionState(aePriority);
    }
    return pdetectionState;
}

bool Actor::AddDetectionListener(Actor *apTarget, DetectionListener *apListener, DETECTION_PRIORITY aePriority) {
    ActorKnowledge *pactorKnowledge = CreateActorKnowledge(apTarget);
    if (pactorKnowledge)
        pactorKnowledge->AddDetectionListener(apListener, aePriority);
    return pactorKnowledge != nullptr;
}

void Actor::RemoveDetectionListener(Actor *apTarget, DetectionListener *apListener) {
    ActorKnowledge *pactorKnowledge = GetActorKnowledge(apTarget);
    if (pactorKnowledge)
        pactorKnowledge->RemoveDetectionListener(apListener);
}

bool Actor::RequestLOS(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->QLOS() : false;
}

ACTOR_LOS_LOCATION Actor::RequestLOSLocation(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->QLOSLocation() : ACTOR_LOS_LOCATION_NONE;
}

bool Actor::Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->Q360LOS() : false;
}

int Actor::RequestVisualDetectionLevel(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->QVisualDetectionLevel() : -1000;
}

int Actor::RequestSoundDetectionLevel(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->QSoundDetectionLevel() : -1000;
}

DetectionLevels Actor::RequestDetectionLevels(Actor *apTarget, DETECTION_PRIORITY aePriority) {
    DetectionState *pdetectionState = RequestDetectionState(apTarget, aePriority);
    return pdetectionState ? pdetectionState->QDetectionLevels() : DetectionLevels();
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
    bool bresult = true;
    NiPoint3 hitLocation;
    NiAVObject *phitObject = CalculateLOS(arTargetLocation, hitLocation, afFOV);
    if (phitObject)
        bresult = (hitLocation - arTargetLocation).SqrLength() < 25.0f;
    return bresult;
}

bool Actor::IsPointInViewCone(const NiPoint3 &arPoint, float afFOV) const {
    float fdelta = CalculateViewDelta(arPoint);
    return fdelta < afFOV * 0.5f;
}

float Actor::CalculateViewDelta(const NiPoint3 &arPoint) const {
    NiPoint3 vec = arPoint - data.Location;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    float heading = vec.GetZAngleFromVector();
    float orientation = const_cast<Actor *>(this)->GetEyeHeading();
    return fabsf(GetAngleDelta(orientation, heading));
}

bool Actor::IsPointInAimCone(const NiPoint3 &arPoint, float afFOV) const {
    float fdelta = CalculateAimDelta(arPoint);
    return fdelta < afFOV * 0.5f;
}

bool Actor::CanAimAtPoint(const NiPoint3 &arPoint, float afMaxRotation) const {
    return IsPointInAimCone(arPoint, afMaxRotation * 2.0f) && (!GetHeadingFixed() || IsPointInCurrentAimCone(arPoint));
}

bool Actor::IsPointInHeadingCone(const NiPoint3 &arPoint, float afFOV) const {
    float fdelta = CalculateHeadingDelta(arPoint);
    return fdelta < afFOV * 0.5f;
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
    return !IsDead(true) && !IsReanimated() ? QExtra().GetCurrentAliasPackage(this) : nullptr;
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

bool Actor::UpdateQueuedScenegraph() {
    if (QDelayUpdateScenegraph()) {
        UpdateSceneGraph(true);
        SetDelayUpdateScenegraph(false);
        return true;
    }
    return false;
}

BGSAnimationSequencer *Actor::GetSequencer() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetAnimationSequencer();
    return nullptr;
}

bool ClearMagicNodeVisitor::operator()(MagicCaster *apCaster) {
    if (apCaster)
        apCaster->ClearMagicNode();
    return true;
}

NiAVObject *Actor::GetRoot3D() const {
    NiAVObject *proot3D = ActorUtils::GetBodyPart3D(*this, BGSBodyPartDefs::LIMB_ROOT, false, false);
    return proot3D ? proot3D : TESObjectREFR::Get3D();
}

void Actor::ClearCached3DData() {
    AIProcess *pprocess = pCurrentProcess;
    if (pprocess) {
        CachedValues *pcachedValues = pprocess->QCachedValues();
        if (pcachedValues)
            pcachedValues->SetDirty(static_cast<CachedValues::Flags>(0x8207));
        pprocess->SetActorHeight(0.0f);
        pprocess->ClearMuzzleFlashes();
        pprocess->ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            arWeapon.QData()->SetFireNode(nullptr);
            return BSContainer::Continue;
        });
        pprocess->RefreshClothExtraDataCache(*this);
    }
}

void Actor::RemoveExtraArrows3D() {
    QExtra().RemoveExtra(EXTRA_ATTACHED_ARROWS_3D);
}

void Actor::UpdateExtraArrows3D(bool abFade) {
    ExtraAttachedArrows3D *pextra = static_cast<ExtraAttachedArrows3D *>(QExtra().GetExtraData(EXTRA_ATTACHED_ARROWS_3D));
    if (pextra)
        pextra->Update(abFade);
}

void Actor::ForceGreetPlayer(TESTopicInfo *apinfo) {
    if (apinfo) {
        StopCurrentDialogue(false);
        pCurrentProcess->ProcessGreet(this, apinfo->GetOwnerTopic(), apinfo, false, false, bBackgroundLoadLipFiles.Bool(), false);
    }
    pCurrentProcess->SetGreetingTimer(fAIForceGreetingTimer.Float());
    SetForceGreetingPlayer(true);
}

void Actor::SetCrimeGoldValue(TESFaction *apFaction, bool, unsigned int aiValue) {
    if (apFaction)
        apFaction->SetCrimeGoldValue(GetNPC(), aiValue);
}

unsigned int Actor::ModCrimeGoldValue(TESFaction *apFaction, bool, int aiValue) {
    if (apFaction)
        apFaction->ModCrimeGoldValue(GetNPC(), aiValue);
    return aiValue;
}

void Actor::RemoveCrimeGoldValue(TESFaction *apFaction, bool, int aiValue) {
    if (apFaction)
        apFaction->ModCrimeGoldValue(GetNPC(), aiValue);
}

unsigned int Actor::GetCrimeGoldValue(const TESFaction *apFaction) const {
    if (apFaction)
        return apFaction->GetCrimeGoldValue(GetNPC());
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

BGSScene *Actor::GetCurrentScene() const {
    return GetBit(BOOL_HAS_SCENE_EXTRA) ? TESObjectREFR::GetCurrentScene() : nullptr;
}

void Actor::ResetGreetingTimer() {
    pCurrentProcess->SetGreetingTimer(fAIGreetingTimer.Float());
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

void Actor::ClearTweenerData() {
    if (spMovementController) {
        IMovementSetTweener *psetTweener = spMovementController->GetInterface<IMovementSetTweener>();
        if (psetTweener)
            psetTweener->ClearTweenerData();
    }
}

TESNPC *Actor::GetNPC() const {
    return static_cast<TESNPC *>(GetObjectReference());
}

bool Actor::IsUnique() const {
    TESNPC *pnpc = static_cast<TESNPC *>(GetOriginalObjectReference());
    if (pnpc && pnpc->QUnique())
        return true;
    return false;
}

BGSBodyPartData *Actor::GetBodyPartData() const {
    BGSBodyPartData *pretVal = nullptr;
    if (BGSBodyPartData::pPlayerBodyPartData && QIsPlayer())
        pretVal = BGSBodyPartData::pPlayerBodyPartData;
    TESRace *prace = GetVisualsRace();
    if (!pretVal && prace)
        pretVal = prace->GetBodyPartData();
    if (!pretVal)
        pretVal = BGSBodyPartData::pDefaultBodyPartData;
    return pretVal;
}

NiNode *Actor::GetDogNose() {
    NiAVObject *pobj = BSUtilities::GetObjectByName(Get3D(), FixedStrings::strDogNose, true, true);
    return pobj ? pobj->IsNode() : nullptr;
}

void Actor::ComputenewRangeDistance() {
    float fdistance = pPlayer->GetDistanceFromReference(this, false, false);
    QExtra().AddOverrideRangeExtra(fAIMinRangeOverrideMod.Float() * fdistance, fAIMaxRangeOverrideMod.Float() * fdistance);
    AddChange(0x80000000);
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
        COMMAND_REFUSAL_TYPE iflag = apRef->CalculateWouldDoFavor(this);
        if (iflag)
            return false;
    }
    return true;
}

BSContainer::ForEachResult Actor::OnMovementBlocked(const MovementMessageBlocked &) {
    if (GetProcessLevel() == PROCESS_TYPE_HIGH)
        InitiateMovementBlockedPackage();
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnUpdateRequestImmediate(const MovementMessageUpdateRequestImmediate &arUpdateRequestImmediateMessage) {
    BSTEventSource<MovementMessageUpdateRequestImmediate>::Notify(arUpdateRequestImmediateMessage);
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnPathFailed(const MovementMessagePathFailed &arPathFailedMessage) {
    IMovementSetWarp *pfailSafeWarp = spMovementController->GetInterface<IMovementSetWarp>();
    if (pfailSafeWarp)
        pfailSafeWarp->OnPathFailed(arPathFailedMessage.QRequest(), arPathFailedMessage.QPath());
    BSPathEventManager::QInstance().TriggerEvents(arPathFailedMessage.QRequest().GetPtr(), false);
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnSetStaticPath(const MovementMessageSetStaticPath &arSetStaticPathMessage) {
    if (spMovementController)
        spMovementController->SetStaticPathingState(arSetStaticPathMessage.QStaticPath());
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnJump(const MovementMessageJump &arJumpMessage) {
    Jump(arJumpMessage.QJumpHeight());
    return BSContainer::Continue;
}

BSContainer::ForEachResult Actor::OnPathCleared(const MovementMessagePathCleared &) {
    CancelTeleportPathFadeOut();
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

LANDING_TYPE Actor::GetFlightLandingRequestType() {
    LANDING_TYPE etype = LANDING_TYPE_DEFAULT;
    BSTSmartPointer<BSPathingRequest> sprequest;
    GetCurrentPathingRequest(sprequest);
    if (sprequest && sprequest->GetType() == PathingRequestFlyLand::GetClassType()) {
        const PathingRequestFlyLand *plandRequest = static_cast<const PathingRequestFlyLand *>(sprequest.GetPtr());
        if (plandRequest)
            etype = plandRequest->QLandingType();
    }
    return etype;
}

bool Actor::IsInSittingSleepingState(bool abIncludeMount) {
    bool bflag = false;
    if ((abIncludeMount || !IsOnMount()) && !IsTryingToEnterFurniture() && GetSitSleepState() != SIT_SLEEP_NORMAL)
        bflag = true;
    return bflag;
}

bool Actor::IsPlayerResistingArrest() {
    TESFaction *pmycrimefaction = GetCrimeTrackingFaction();
    return pmycrimefaction ? pmycrimefaction->IsPlayerResistingArrest() : false;
}

void Actor::SetPlayerResistingArrest(bool abChase, TESFaction *apFaction) {
    if (apFaction) {
        if (abChase) {
            apFaction->SetPCAnEnemy(true, true);
            pPlayer->pCurrentProcess->SetEndAlarm(false);
            pPlayer->pCurrentProcess->SetArrested(false);
            apFaction->SetUpResistArrestTimeStamp();
        } else {
            apFaction->RemoveResistArrestTimeStamp();
        }
    }
}

bool Actor::CheckRelationshipValueforCrime(unsigned int aiCrimegold, TESObjectREFR *apTarget) {
    int icrimegold = aiCrimegold;
    bool bflag = false;
    TESNPC *pnpc = GetNPC();
    if (pnpc && pnpc->QUnique()) {
        if (apTarget)
            icrimegold += static_cast<int>(apTarget->QExtra().GetFavorCost());
        if (icrimegold < 1)
            icrimegold = 1;
        bflag = !pPlayer->CalculateRelationshipShouldIgnoreCrime(this, icrimegold);
    }
    return bflag;
}

bool Actor::IsUndead() {
    return CachedUtils::GetCachedOwnerIsUndead(*this);
}

bool Actor::IsNPC() {
    return CachedUtils::GetCachedOwnerIsNPC(*this);
}

bool Actor::CalculateBribeSuccess() {
    unsigned int igold = pPlayer->GetGoldAmount();
    unsigned int ibribe = CalculateBribeAmount();
    return igold >= ibribe;
}

void Actor::MoveMountToMarker(Actor &arMount, TESObjectREFR &arMarker) {
    arMount.WarpTo(arMarker.GetLocationOnReference(), arMarker.GetAngleOnReference().z, 0.0f, arMarker.GetParentCell(), arMarker.GetWorldSpace(), true, false, false);
    arMount.InitiateDoNothingPackage();
}

void Actor::CalculateGuard() {
    TESFaction *pcrime = GetCrimeTrackingFaction();
    TESFaction *pguardfaction = static_cast<TESFaction *>(BGSDefaultObjectManager::GetDefaultObject(DO_GUARD_FACTION));
    if (pguardfaction) {
        bool bisguard = IsInFaction(pguardfaction);
        if (bisguard) {
            if (pcrime)
                SetActorGuard(true);
            else
                BSWARNING(WARN_MASTERFILE, "'%s' is in the guard faction but he has no crime faction so he will not in game be a guard", GetObjectReference()->GetFormEditorID());
        }
    }
}

void Actor::CalculateMount() {
    bool bmount = HasKeywordDirect(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_MOUNT_KEYWORD))) ||
                  HasKeywordDirect(InteractionUtils::GetPassengerMountKeyword());
    SetIsMount(bmount);
}

namespace {

float CalcFallingDamage(Actor &arActor, float afFallDistance, float afMinFallHeightMult) {
    float fresult = 0.0f;
    if (afFallDistance > 0.0f) {
        if (arActor.IsPointDeepUnderWater(arActor.GetLocationOnReference(), arActor.GetParentCell(), nullptr) < fShouldersUnderwaterThreshold.Float()) {
            float ffallHeightMin;
            float ffallHeightMult;
            float fexponent;
            if (arActor.QIsPlayer()) {
                ffallHeightMin = fJumpFallHeightMin.Float();
                ffallHeightMult = fJumpFallHeightMult.Float();
                fexponent = fJumpFallHeightExponent.Float();
            } else {
                ffallHeightMin = fJumpFallHeightMinNPC.Float();
                ffallHeightMult = fJumpFallHeightMultNPC.Float();
                fexponent = fJumpFallHeightExponentNPC.Float();
            }
            ffallHeightMin *= afMinFallHeightMult;
            if (afFallDistance > ffallHeightMin) {
                fresult = pow((afFallDistance - ffallHeightMin) * ffallHeightMult, fexponent);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_FALLING_DAMAGE, &arActor, &fresult);
            }
        }
    }
    return fresult;
}

}  // namespace

void Actor::TakeRagdollFallDamage() {
    bhkCharacterController *pcon = GetCharController();
    if (pcon) {
        float fdamage = CalcFallingDamage(*this, pcon->GetFallDistance(), 0.25f);
        if (fdamage > 0.0f) {
            DoDamage(fdamage, nullptr);
            if (QIsPlayer())
                TESObjectREFR_Events::SendOnPlayerFallLongDistance(fdamage);
        }
    }
}

void Actor::DeletePerks() {
    delete pPerks;
    pPerks = nullptr;
}

unsigned char Actor::GetPerkRank(const BGSPerk *apPerk) {
    return pCurrentProcess ? pCurrentProcess->GetPerkRank(this, apPerk) : 0;
}

void Actor::AddPerkEntry(BGSPerkEntry *apPerkEntry) {
    if (pCurrentProcess)
        pCurrentProcess->AddPerkEntry(apPerkEntry);
}

void Actor::RemovePerkEntry(BGSPerkEntry *apPerkEntry) {
    if (pCurrentProcess)
        pCurrentProcess->RemovePerkEntry(apPerkEntry);
}

void Actor::ForEachPerk(PerkRankVisitor &arVisitor) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(PerkArrayLock);
    GetActorBase()->ForEachPerk(arVisitor);
    if (pPerks)
        pPerks->ForEachPerk(arVisitor);
}

bool Actor::HasPerkEntries(unsigned char acEntryPoint) const {
    if (pCurrentProcess && pCurrentProcess->HasPerkEntries(acEntryPoint))
        return true;
    return false;
}

void Actor::ForEachPerkEntry(unsigned char acEntryPoint, PerkEntryVisitor &arVisitor) const {
    if (pCurrentProcess)
        pCurrentProcess->ForEachPerkEntry(acEntryPoint, arVisitor);
}

void Actor::ApplyPerksFromBase() {
    if (pCurrentProcess)
        pCurrentProcess->ApplyPerksFromBase(this);
    if (pPerks)
        pPerks->ApplyPerksFromBase(*this);
}

void Actor::UseSkill(const ActorValueInfo *, float, TESForm *) {}

void Actor::NotifyActorLoaded(Actor *apActor) {
    if (pCurrentProcess && Get3D() && !pSaveLoadGame->GetSaveGameLoading())
        pCurrentProcess->UpdateDetection(this, apActor);
}

TESObjectREFR *Actor::FindClosestPerch(const NiPoint3 &arLocation) {
    TESWorldSpace *pworldSpace = GetWorldSpace();
    return pworldSpace ? pworldSpace->FindClosestPerch(arLocation) : nullptr;
}

void Actor::ForceEditorLocation(BGSLocation *apLocation) {
    BSASSERT(34381, GetTemporary(), "Forcing editor location on non-temporary ref.");
    pEditorLocation = apLocation;
}

void Actor::InitValues() {
    GetNPC()->InitValues(false);
    ClearCachedActorValues(false);
    ClearBaseSkillsAndAttributes();
}

void Actor::UnloadRaceData() {
    QExtra().RemoveExtra(EXTRA_RACE_DATA);
}

void Actor::SetHasChargenSkeleton(bool abChargen, bool abSetUpdateFlag) {
    if (abChargen != GetFlag2(BOOL_CHARGEN_SKELETON)) {
        SetFlag2(BOOL_CHARGEN_SKELETON, abChargen);
        if (abSetUpdateFlag && pCurrentProcess)
            pCurrentProcess->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(0x37));
    }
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
    if (pCurrentProcess && pCurrentProcess->GetFreezeGraphLocomotionChannel())
        return true;
    return false;
}

void Actor::FreezeGraphLocomotionChannel(bool abFreeze) {
    if (pCurrentProcess)
        pCurrentProcess->FreezeGraphLocomotionChannel(abFreeze);
}

bool Actor::GetFreezeGraphLocomotionEvents() const {
    if (pCurrentProcess && pCurrentProcess->GetFreezeGraphLocomotionEvents())
        return true;
    return false;
}

void Actor::FreezeGraphLocomotionEvents(bool abFreeze) {
    if (pCurrentProcess)
        pCurrentProcess->FreezeGraphLocomotionEvents(abFreeze);
}

void Actor::StopAlarmOnActor() {
    EndInterruptPackage(false);
    pCurrentProcess->ClearActionHeadTrackTarget(this, true);
}

void Actor::ResetTweenerReferenceFrame() {
    ClearTweenerData();
}

void Actor::ClearFurniture() {
    AIProcess *pproc = pCurrentProcess;
    if (pproc)
        pproc->ClearFurniture(*this, SIT_SLEEP_COUNT);
}

bool Actor::EnterFurniture() {
    if (pCurrentProcess && pCurrentProcess->SitOrSleep(*this))
        return true;
    return false;
}

bool Actor::GetIntimidatedbyPlayer() {
    if (iIntimidateBribeDayStamp != INT_MAX && !GetBribed()) {
        unsigned int icurrenttimestamp = AIProcess::GetPackedDate();
        if (icurrenttimestamp <= iIntimidateBribeDayStamp)
            return true;
        iIntimidateBribeDayStamp = INT_MAX;
    }
    return false;
}

void Actor::SetIntimidatedbyPlayer(bool abIntimidate) {
    SetBribed(false);
    if (abIntimidate) {
        unsigned int iday = AIProcess::QCurrentGameDay() + iAINumberDaysToStayIntimidated.Int();
        iIntimidateBribeDayStamp = Calendar::PackDate(AIProcess::QCurrentGameMonth(), iday, AIProcess::QCurrentGameYear());
    } else {
        iIntimidateBribeDayStamp = INT_MAX;
    }
}

bool Actor::GetBribedbyPlayer() {
    if (iIntimidateBribeDayStamp != INT_MAX && GetBribed()) {
        unsigned int icurrenttimestamp = AIProcess::GetPackedDate();
        if (icurrenttimestamp <= iIntimidateBribeDayStamp)
            return true;
        SetBribed(false);
        iIntimidateBribeDayStamp = INT_MAX;
    }
    return false;
}

void Actor::SetBribedbyPlayer(bool abBribe) {
    SetBribed(abBribe);
    if (abBribe) {
        unsigned int iday = AIProcess::QCurrentGameDay() + iAINumberDaysToStayBribed.Int();
        iIntimidateBribeDayStamp = Calendar::PackDate(AIProcess::QCurrentGameMonth(), iday, AIProcess::QCurrentGameYear());
    } else {
        iIntimidateBribeDayStamp = INT_MAX;
    }
}

namespace {

SettingT<INISettingCollection> fDecapInitialSpeed("fDecapInitialSpeed:Combat", 250.0f);

}  // namespace

bool Actor::OnAddCellPerformQueueReference(TESObjectCELL &arCell) const {
    return !pPlayer->IsSleepingorResting() && !arCell.GetLoading();
}

void Actor::Disable() {
    if (!QIsPlayer() && !GetDisabled()) {
        TaskQueueInterface::GetInstance()->QueueDisableReference(this);
        SetDisableQueued(true);
    }
}

void Actor::ReDressIfNeeded(bool abDontAddOutfit) {
    if (pCurrentProcess && pCurrentProcess->GetProcessLevelType() <= PROCESS_TYPE_MIDDLE_HIGH) {
        RESET_3D_FLAGS eflags = static_cast<RESET_3D_FLAGS>(RESET_INIT_DEFAULT | RESET_MODEL);
        if (abDontAddOutfit)
            eflags = static_cast<RESET_3D_FLAGS>(eflags | RESET_DONT_ADD_OUTFIT);
        pCurrentProcess->Set3DUpdateFlag(eflags);
    }
}

PROCESS_TYPE Actor::GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->GetProcessLevelType() : PROCESS_TYPE_NONE;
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

bool Actor::IsOverEncumbered() const {
    bool bretVal = false;
    if (QIsPlayer() && !PlayerCharacter::IsGodMode() && !IsOnMount())
        bretVal = static_cast<unsigned int>(pPlayer->GetWeightInContainer()) > static_cast<unsigned int>(pPlayer->GetMaxCarryWeight());
    return bretVal;
}

bool Actor::IsDraggingSomethingHeavy() const {
    return QIsPlayer() && pPlayer->HasMouseSprings() && pPlayer->QGrabObjectWeight() > fZKeyHeavyWeight.Float();
}

void Actor::WornArmorChanged(const BGSObjectInstance &arObject) {
    if (arObject.QObject()) {
        const BSTSmartPointer<BipedAnim> &spbiped = GetBiped();
        if (spbiped)
            GetNPC()->InitWornObject(spbiped, arObject);
    }
}

void Actor::SendContainerChangedEvent(const TESObjectREFR *apOldContainer, const TESObjectREFR *apNewContainer, const TESBoundObject *apBaseObject, int aiCount,
                                      unsigned int auiReferenceFormID, unsigned short ausUniqueID) const {
    TESObjectREFR::SendContainerChangedEvent(apOldContainer, apNewContainer, apBaseObject, aiCount, auiReferenceFormID, ausUniqueID);
    if (pCombatController)
        pCombatController->SetInventoryDirty(true);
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
    if (abFlag != GetAngryAtPlayer())
        pPlayer->ClearCachedFactionFightReaction(true);
    SetFlag(BOOL_ANGRY_WITH_PLAYER, abFlag);
}

void Actor::CancelTeleportPathFadeOut() {
    if (GetProcessLevel() == PROCESS_TYPE_HIGH) {
        AIProcess::FADE_STATE efade = pCurrentProcess->GetFadeState();
        if (efade == AIProcess::FADE_OUT && pCurrentProcess->GetApproachingAutoTeleportDoor())
            pCurrentProcess->ForceFadeToNormal(this);
    }
}

bool Actor::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen) const {
    if (pCurrentProcess)
        return pCurrentProcess->GetRagdollPenetrationUtil(arRagdollPen);
    return false;
}

bool Actor::IsMirrored() const {
    bool bmirrored = false;
    GetGraphVariable(34, bmirrored);
    return bmirrored;
}

TESAmmo *Actor::GetCurrentAmmo(BGSEquipIndex aEquipIndex) const {
    if (pCurrentProcess)
        return pCurrentProcess->GetCurrentAmmo(aEquipIndex);
    return nullptr;
}

unsigned int Actor::GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const {
    if (pCurrentProcess)
        return pCurrentProcess->GetCurrentAmmoCount(aEquipIndex);
    return 0;
}

void Actor::SetCurrentAmmoCount(BGSEquipIndex aEquipIndex, unsigned int auiCount) {
    if (pCurrentProcess)
        pCurrentProcess->SetCurrentAmmoCount(aEquipIndex, auiCount);
}

float Actor::CalcArmorRating() {
    if (fArmorRating < 0.0f) {
        fArmorRating = 0.0f;
        ActorUtils::ArmorRatingVisitor visitor(*this, true);
        ForEachEquippedItem(visitor);
        fArmorRating = visitor.QArmorRating();
        fArmorBaseFactorSum = visitor.GetArmorCount() * fArmorBaseFactor.Float();
    }
    return fArmorRating;
}

float Actor::CalcArmorRating(const BGSInventoryItem &arItem, unsigned int auiStackID) const {
    ActorUtils::ArmorRatingVisitorBase visitor(*this, true);
    visitor(arItem, auiStackID);
    return visitor.QArmorRating();
}

float Actor::GetArmorBaseFactorSum() {
    if (fArmorBaseFactorSum < 0.0f) {
        ResetArmorRating();
        CalcArmorRating();
    }
    return fArmorBaseFactorSum;
}

void Actor::ResetArmorRating() {
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(ActorValue::QDAMAGE_RESISTANCE());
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

bool Actor::IsChild() const {
    TESRace *prace = GetRace();
    return prace ? prace->GetChildRace() : false;
}

bool Actor::IsPlayingPathingInterruptibleIdle() const {
    bool bpathingInterruptibleIdle = false;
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
    bool bretVal = false;
    if (PowerArmor::QActorInPowerArmor(*this))
        bretVal = PowerArmor::IsLimbCoveredByPowerArmor(*this, BGSBodyPartDefs::LIMB_HEAD_1);
    return bretVal;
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
