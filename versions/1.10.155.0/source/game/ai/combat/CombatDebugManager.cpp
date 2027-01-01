#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphpublicfunctions.inl"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsaudio/bsaudiomanager.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsshapeconstructor.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingspace.h"
#include "bspathfinding/bspathmanager.local.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementmessage.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderutil.h"
#include "bssystem/bsfile.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatarea.h"
#include "game/ai/combat/combatbehavioracquire.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdebugmanager.h"
#include "game/ai/combat/combatdebugmanager.local.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatmathutilities.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "game/gameenums.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"
#include "shared/ai/bgsaiworldlocationpointradius.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/specificitemcollector.h"
#include "shared/misc/bgsobjectvisibilitymanager.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> bDebugCombatCoverReservations;
extern SettingT<INISettingCollection> bDebugCombatThreats;
extern SettingT<INISettingCollection> bDebugCombatGroups;
extern SettingT<INISettingCollection> bDebugCombatGroups2;
extern SettingT<INISettingCollection> bDebugCombatDetection;
extern SettingT<INISettingCollection> bDebugCombatTargets;
extern SettingT<INISettingCollection> bDebugCombatSearch;
extern SettingT<INISettingCollection> bDebugCombatUnreachableLocations;
extern SettingT<INISettingCollection> bDebugCombatProjectileLOS;
extern SettingT<INISettingCollection> bDebugCombatLOS;
extern SettingT<INISettingCollection> bDebugCombatArea;
extern SettingT<INISettingCollection> bDebugCombatAimLocations;
extern SettingT<INISettingCollection> bDebugCombatViewLocations;
extern SettingT<INISettingCollection> bProjectileDebug;
extern SettingT<INISettingCollection> bDebugCombatTargetLocations;
extern SettingT<INISettingCollection> bDebugCombatAttackRange;
extern SettingT<INISettingCollection> bDebugCombatDialogue;
extern SettingT<INISettingCollection> bDebugCombatPositionReservations;
extern SettingT<INISettingCollection> bCombatDisableAmmoUsage;
extern SettingT<INISettingCollection> bDebugCombatThreading;
extern SettingT<INISettingCollection> bCombatPathSmoothing;
extern SettingT<INISettingCollection> bCombatPathSprinting;
namespace BSStringUtilities { char *Strip(char *apString); }
extern BSPointerHandle<Actor> hPlayer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;
float GetAngleDelta(float afStartAngle, float afTargetAngle);
float GetAngleDelta(float afStartAngle, float afTargetAngle, float &afOutDir);
extern SettingT<GameSettingCollection> fCombatAnticipateTime;
bool BSCloseTo(float aA, float aB, float aEpsilon);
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
namespace BSResource { bool Exists(const char *apNameText, BSResource::Location *apOptionalStart); }
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
bool GetWorldLocation(const TESObjectREFR *apRef, BGSWorldLocation &arWorldLoc);
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

BSFixedString CombatDebugGeometryName("CombatDebugGeometry");

SettingT<INISettingCollection> bDebugCombatDetectionEvents("bDebugCombatDetectionEvents:Combat", false);

SettingT<INISettingCollection> bDebugCombatDetectionRange("bDebugCombatDetectionRange:Combat", false);

SettingT<INISettingCollection> bDebugCombatVisualDetectionRange("bDebugCombatVisualDetectionRange:Combat", false);

SettingT<INISettingCollection> bDebugCombatSoundDetectionRange("bDebugCombatSoundDetectionRange:Combat", false);

SettingT<INISettingCollection> bDebugCombatVisualDetectionRange3D("bDebugCombatVisualDetectionRange3D:Combat", false);

SettingT<INISettingCollection> bDebugCombatSoundDetectionRange3D("bDebugCombatSoundDetectionRange3D:Combat", false);

SettingT<INISettingCollection> bDebugCombatAnticipatedLocations("bDebugCombatAnticipatedLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatAnticipatedLocationTracking("bDebugCombatAnticipatedLocationTracking:Combat", false);

SettingT<INISettingCollection> bDebugCombatAnticipatedHeading("bDebugCombatAnticipatedHeading:Combat", false);

SettingT<INISettingCollection> bDebugCombatAnticipatedAim("bDebugCombatAnticipatedAim:Combat", false);

SettingT<INISettingCollection> bDebugCombatHeading("bDebugCombatHeading:Combat", false);

SettingT<INISettingCollection> bDebugCombatDirectAt("bDebugCombatDirectAt:Combat", false);

SettingT<INISettingCollection> bDebugCombatStance("bDebugCombatStance:Combat", false);

SettingT<INISettingCollection> bDebugCombatAttackLocations("bDebugCombatAttackLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatFireLocations("bDebugCombatFireLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatStanceFireLocations("bDebugCombatStanceFireLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatActorLocations("bDebugCombatActorLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatIgnoreCombat("bDebugCombatIgnoreCombat:Combat", false);

SettingT<INISettingCollection> bDebugCombatHitCone("bDebugCombatHitCone:Combat", false);

SettingT<INISettingCollection> bDebugCombatAimCone("bDebugCombatAimCone:Combat", false);

SettingT<INISettingCollection> bDebugCombatBoundingBox("bDebugCombatBoundingBox:Combat", false);

SettingT<INISettingCollection> bDebugCombatCollisionBoundingBox("bDebugCombatCollisionBoundingBox:Combat", false);

SettingT<INISettingCollection> bDebugCombatVelocity("bDebugCombatVelocity:Combat", false);

SettingT<INISettingCollection> bDebugCombatLookAtTarget("bDebugCombatLookAtTarget:Combat", false);

SettingT<INISettingCollection> bDebugCombatHeadTrackTarget("bDebugCombatHeadTrackTarget:Combat", false);

SettingT<INISettingCollection> bDebugCombatCoverLocations("bDebugCombatCoverLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatCoverValidLocations("bDebugCombatCoverValidLocations:Combat", false);

SettingT<INISettingCollection> bDebugCombatActors("bDebugCombatActors:Combat", false);

SettingT<INISettingCollection> bDebugCombatAggroRadius("bDebugCombatAggroRadius:Combat", false);

SettingT<INISettingCollection> bDebugCombatPath("bDebugCombatPath:Combat", false);

SettingT<INISettingCollection> bDebugCombatRanges("bDebugCombatRanges:Combat", false);

SettingT<INISettingCollection> bDebugCombatSuppressiveFire("bDebugCombatSuppressiveFire:Combat", false);

SettingT<INISettingCollection> bDebugCombatStyle("bDebugCombatStyle:Combat", false);

SettingT<INISettingCollection> bDebugCombatAnimation("bDebugCombatAnimation:Combat", false);

SettingT<INISettingCollection> bDebugCombatTrajectory("bDebugCombatTrajectory:Combat", false);

SettingT<INISettingCollection> bDebugCombatHoldPosition("bDebugCombatHoldPosition:Combat", false);

SettingT<INISettingCollection> bDebugCombatBounds("bDebugCombatBounds", false);

SettingT<INISettingCollection> bDebugCombatAlternateTargets("bDebugCombatAlternateTargets", false);

SettingT<INISettingCollection> bDebugCombatClusters("bDebugCombatClusters:Combat", false);

SettingT<INISettingCollection> bDebugObjectVisibility("bDebugObjectVisibility:Combat", false);

SettingT<INISettingCollection> bDebugCombatPathingSystem("bDebugCombatPathingSystem:Combat", false);

SettingT<INISettingCollection> bDebugCombatPathing("bDebugCombatPathing:Combat", false);

SettingT<INISettingCollection> fDebugCombatPathingExpireTime("fDebugCombatPathingExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatPathingMaxCount("iDebugCombatPathingMaxCount:Combat", 20);

SettingT<INISettingCollection> bDebugCombatCoverSystem("bDebugCombatCoverSystem:Combat", false);

SettingT<INISettingCollection> bDebugCombatCoverSearch("bDebugCombatCoverSearch:Combat", false);

SettingT<INISettingCollection> fDebugCombatCoverSearchExpireTime("fDebugCombatCoverSearchExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatCoverSearchMaxCount("iDebugCombatCoverSearchMaxCount:Combat", 10);

SettingT<INISettingCollection> bDebugCombatCoveredPath("bDebugCombatCoveredPath", false);

SettingT<INISettingCollection> fDebugCombatCoveredPathExpireTime("fDebugCombatCoveredPathExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatCoveredPathMaxCount("iDebugCombatCoveredPathMaxCount:Combat", 20);

SettingT<INISettingCollection> bDebugCombatMeleeSystem("bDebugCombatMeleeSystem:Combat", false);

SettingT<INISettingCollection> bDebugCombatMelee("bDebugCombatMelee:Combat", false);

SettingT<INISettingCollection> fDebugCombatMeleeExpireTime("fDebugCombatMeleeExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatMeleeMaxCount("iDebugCombatMeleeMaxCount:Combat", 20);

SettingT<INISettingCollection> bDebugCombatProjectileSystem("bDebugCombatProjectileSystem:Combat", false);

SettingT<INISettingCollection> bDebugCombatProjectile("bDebugCombatProjectile:Combat", false);

SettingT<INISettingCollection> fDebugCombatProjectileExpireTime("fDebugCombatProjectileExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatProjectileMaxCount("iDebugCombatCoverSearchMaxCount:Combat", 20);

SettingT<INISettingCollection> bDebugCombatAcquireSystem("bDebugCombatAcquireSystem:Combat", false);

SettingT<INISettingCollection> bDebugCombatAcquireSearch("bDebugCombatAcquireSearch:Combat", false);



SettingT<INISettingCollection> fDebugCombatAcquireSearchExpireTime("fDebugCombatAcquireSearchExpireTime:Combat", 3e+01f);

SettingT<INISettingCollection> iDebugCombatAcquireSearchMaxCount("iDebugCombatAcquireSearchMaxCount:Combat", 10);

SettingT<INISettingCollection> bDebugCombatResurrectActors("bDebugCombatResurrectActors", false);

CombatToggleDebugCommand CombatToggleCommandArray[] = {
    {"covertrack", "coversystem", &bDebugCombatCoverSystem, "Combat Cover Tracking", nullptr, nullptr},
    {"pathtrack", "pathingsystem", &bDebugCombatPathingSystem, "Combat Pathing Tracking", nullptr, nullptr},
    {"meleetrack", "meleesystem", &bDebugCombatMeleeSystem, "Combat Melee Tracking", nullptr, nullptr},
    {"projectiletrack", "projectilesystem", &bDebugCombatProjectileSystem, "Combat Projectile Tracking", nullptr, nullptr},
    {"acquiretrack", "acquiresystem", &bDebugCombatAcquireSystem, "Combat Acquire Tracking", nullptr, nullptr},
    {"smooth", "smoothing", &bCombatPathSmoothing, "Combat Path Smoothing", nullptr, nullptr},
    {"sprint", "sprinting", &bCombatPathSprinting, "Combat Path Sprinting", nullptr, nullptr},
    {"res", "resurrect", &bDebugCombatResurrectActors, "Combat Resurrection", nullptr, nullptr},
};

SettingT<INISettingCollection> *SystemToggleCommandArray[] = {
    &bDebugCombatCoverSystem,
    &bDebugCombatPathingSystem,
};





const unsigned int COMBAT_TOGGLE_COMMAND_COUNT = sizeof(CombatToggleCommandArray) / sizeof(CombatToggleDebugCommand);

const unsigned int SYSTEM_TOGGLE_COMMAND_COUNT = sizeof(SystemToggleCommandArray) / sizeof(SettingT<INISettingCollection> *);







static const char *ExtractString(char *&apInput) {
    if (apInput) {
        const char *presult = BSStringUtilities::Strip(apInput);
        char *pend = strchr(apInput, ' ');
        apInput = pend ? pend + 1 : nullptr;
        if (pend)
            *pend = '\0';
        return presult;
    }
    return nullptr;
}

static float ExtractFloat(char *&apInput, float afDefaultValue) {
    const char *pstring = ExtractString(apInput);
    return pstring ? static_cast<float>(atof(pstring)) : afDefaultValue;
}

static int ExtractInt(char *&apInput, int aiDefaultValue) {
    const char *pstring = ExtractString(apInput);
    return pstring ? atoi(pstring) : aiDefaultValue;
}

template <class T>
static T *ExtractForm(char *&apInput) {
    TESForm *pbaseForm = nullptr;
    const char *pformID = ExtractString(apInput);
    if (pformID) {
        pbaseForm = BSstricmp(pformID, "Player") == 0 ? pPlayer : TESForm::GetFormByEditorID(pformID);
        if (!pbaseForm)
            pbaseForm = TESForm::GetFormByNumericID(static_cast<unsigned int>(BSstrtol(pformID, nullptr, 16)));
    }

    T *pform = dynamic_cast<T *>(pbaseForm);
    if (!pform && pformID)
        ConsoleLog::QInstance().PrintLine("Invalid form %s: %s", pformID, pbaseForm ? "Incorrect Type" : "Not found");
    return pform;
}





















VisualDetectionRangeSupportFunctor::VisualDetectionRangeSupportFunctor(Actor &arActor, Actor &arTarget) : rActor(arActor), rTarget(arTarget), fViewAngle(arActor.GetEyeHeading()) {}

void VisualDetectionRangeSupportFunctor::operator()(NiPoint3 &arVertex) const {
    float fviewDelta = arVertex.ValidZAngle() ? fabs(GetAngleDelta(fViewAngle, arVertex.GetZAngleFromVector())) : 0.0f;
    float fmult = BSMAX(rActor.CalculateVisualDetectionRange(rTarget, fviewDelta, 0.0f, 0.0f), 0.0f);
    arVertex.x *= fmult;
    arVertex.y *= fmult;
}





VisualDetectionRange3DSupportFunctor::VisualDetectionRange3DSupportFunctor(Actor &arActor, Actor &arTarget) : rActor(arActor), rTarget(arTarget) {
    rActor.GetEyeAngles(fViewAngle, fVerticalViewAngle);
}

void VisualDetectionRange3DSupportFunctor::operator()(NiPoint3 &arVertex) const {
    NiPoint3 viewDelta(NiPoint3::ZERO);
    rActor.CalculateViewDelta(arVertex * 4096.0f + rActor.CalculateLOSLocation(ACTOR_LOS_LOCATION_EYE), 0.0f, viewDelta.z, viewDelta.x);
    arVertex *= BSMAX(rActor.CalculateVisualDetectionRange(rTarget, fabs(viewDelta.z), viewDelta.x, 0.0f), 0.0f);
}









FindDirectAtModifierVisitor::FindDirectAtModifierVisitor() : BShkbVisitor(1), pModifier(nullptr) {}

BSAnimGraphVisit::BSVisitControl FindDirectAtModifierVisitor::Visit(hkbNode *apNode) {
    pModifier = apNode->getType() == 106 ? static_cast<BSDirectAtModifier *>(apNode) : nullptr;
    return pModifier ? BSAnimGraphVisit::Stop : BSAnimGraphVisit::Continue;
}

static const BSDirectAtModifier *FindDirectAtModifier(Actor &arActor) {
    const BSDirectAtModifier *presult = nullptr;
    arActor.VisitActiveGraph([&](const BSTSmartPointer<BShkbAnimationGraph> &arspAnimationGraph) -> BSContainer::ForEachResult {
        BShkbAnimationGraph *panimationGraph = arspAnimationGraph && arspAnimationGraph->GetGraphType() == BShkbAnimationGraph::GraphTypeName ? arspAnimationGraph.GetPtr() : nullptr;
        if (panimationGraph) {
            FindDirectAtModifierVisitor visitor;
            panimationGraph->VisitGraph(visitor);
            presult = visitor.pModifier;
        }
        return presult ? BSContainer::Stop : BSContainer::Continue;
    });
    return presult;
}









CombatPathingGoalPolicyFindPotentialCoverLocations::CombatPathingGoalPolicyFindPotentialCoverLocations(CombatCoverSearch *apCoverSearch) : spCoverSearch(apCoverSearch) {}

void CombatPathingGoalPolicyFindPotentialCoverLocations::Setup(CombatNavmeshSearch *apSearch) {
    CombatPathingGoalPolicy::Setup(apSearch);
    spCoverSearch->SetRequest(apSearch->QRequest().GetPtr());
}

bool CombatPathingGoalPolicyFindPotentialCoverLocations::IsGoal(const CombatNavmeshSearchNode &arNode) {
    CombatCoverUtilities::CheckCoverLocation(arNode, spCoverSearch);
    return false;
}

void CombatPathingGoalPolicyFindPotentialCoverLocations::FinishSearch(CombatNavmeshSearch *) {
    spCoverSearch->FinishedSearch();
}

void CombatPathingGoalPolicyFindPotentialCoverLocations::FinishPath(CombatPathBuilder *) {
    spCoverSearch->FinishedPath();
}

unsigned int CombatPathingGoalPolicyFindPotentialCoverLocations::GetClassType() {
    static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindPotentialCoverLocations");
    return uiclassType;
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindPotentialCoverLocations, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestFindPotentialCoverLocations;






































































