#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/pathing/pathingdebuggeometry.h"

extern SettingT<INISettingCollection> bDebugPathingRequest;
extern SettingT<INISettingCollection> bDebugPathingSolution;
extern SettingT<INISettingCollection> bDebugPathingLookAtPoint;
extern SettingT<INISettingCollection> bDebugPathingTether;
extern SettingT<INISettingCollection> bDebugHighPathingSolution;
extern SettingT<INISettingCollection> bDebugTangents;
extern SettingT<INISettingCollection> bDebugPathingRotateGoal;
extern SettingT<INISettingCollection> bDebugPathingActorRotation;
extern SettingT<INISettingCollection> bDebugPathingAvoidNodes;
extern SettingT<INISettingCollection> bDebugPathingCost;
extern SettingT<INISettingCollection> bDebugPathingHeuristic;
extern SettingT<INISettingCollection> bDebugHighPathingCost;
extern SettingT<INISettingCollection> bDebugHighPathingHeuristic;
extern SettingT<INISettingCollection> bDebugSmoothingData;

SettingT<INISettingCollection> bDebugPathingRequest("bDebugPathingRequest:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingSolution("bDebugPathingSolution:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingSolution("bDebugHighPathingSolution:Pathfind", false);

SettingT<INISettingCollection> bDebugTangents("bDebugTangents:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingLookAtPoint("bDebugPathingLookAtPoint:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingTether("bDebugPathingTether:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingRotateGoal("bDebugPathingRotateGoal:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingActorRotation("bDebugPathingActorRotation:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingCost("bDebugPathingCost:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingHeuristic("bDebugPathingHeuristic:Pathfind", false);

SettingT<INISettingCollection> bDebugFailedPath("bDebugFailedPath:Pathfind", false);

SettingT<INISettingCollection> bDebugPathingAvoidNodes("bDebugPathingAvoidNodes:Pathfind", false);

SettingT<INISettingCollection> bDebugSmoothingData("bDebugSmoothingData:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingCost("bDebugHighPathingCost:Pathfind", false);

SettingT<INISettingCollection> bDebugHighPathingHeuristic("bDebugHighPathingHeuristic:Pathfind", false);

PathingDebugEvent::PathingDebugEvent() : eEventType(PATHING_EVENT_NONE), fTimeElapsed(0.0f), iCount(0) {}

PathingDebugEvent::PathingDebugEvent(PathingDebugEvent::PATHING_EVENT aeType) : eEventType(aeType), fTimeElapsed(0.0f), iCount(1) {}

PathingDebugGeometry::PathingDebugGeometry() : bForceUpdate(false) {}

PathingDebugGeometry::~PathingDebugGeometry() {
    RemoveAll();
}

bool PathingDebugGeometry::IsDebugGeometryRendered() {
    return bDebugPathingRequest.Bool() || bDebugPathingSolution.Bool() || bDebugPathingLookAtPoint.Bool() || bDebugPathingTether.Bool();
}

bool PathingDebugGeometry::ShouldDrawRequest() const {
    return bDebugPathingRequest.Bool();
}

bool PathingDebugGeometry::ShouldDrawUnloadedPathBefore() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawLoadedPath() const {
    return bDebugPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawTangents() const {
    return bDebugTangents.Bool();
}

bool PathingDebugGeometry::ShouldDrawUnloadedPathAfter() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawLoadedHighLevelPath() const {
    return bDebugHighPathingSolution.Bool();
}

bool PathingDebugGeometry::ShouldDrawTether() const {
    return bDebugPathingTether.Bool();
}

bool PathingDebugGeometry::ShouldDrawTarget() const {
    return bDebugPathingRequest.Bool();
}

bool PathingDebugGeometry::ShouldDrawLookAtPoint() const {
    return bDebugPathingLookAtPoint.Bool();
}

bool PathingDebugGeometry::ShouldDrawRotateGoal() const {
    return bDebugPathingRotateGoal.Bool();
}

bool PathingDebugGeometry::ShouldDrawActorRotation() const {
    return bDebugPathingActorRotation.Bool();
}

bool PathingDebugGeometry::ShouldDrawAvoidNodes() const {
    return bDebugPathingAvoidNodes.Bool();
}

int PathingDebugGeometry::GetDrawSearchDataMode() const {
    if (bDebugPathingCost.Bool())
        return 16;
    return bDebugPathingHeuristic.Bool() ? 32 : 0;
}

int PathingDebugGeometry::GetDrawHighSearchDataMode() const {
    if (bDebugHighPathingCost.Bool())
        return 1;
    return bDebugHighPathingHeuristic.Bool() ? 2 : 0;
}

bool PathingDebugGeometry::ShouldDrawSmoothingData() const {
    return bDebugSmoothingData.Bool();
}

bool PathingDebugGeometry::CreateMapMenuPath(const NiPointer<PathingDebugGeometryData> &arPointer) {
    return true;
}

bool PathingDebugGeometry::Update(const NiPointer<PathingDebugGeometryData> &aData) {
    if (aData->bRequestChanged || aData->bSolutionChanged || aData->bLookAtPointChanged || aData->bActorLocationChanged ||
        aData->bTetherChanged || aData->bRotateGoalChanged || aData->bActorRotationChanged || bForceUpdate) {
        RemoveAll();
        if (aData->spRequest || aData->spSolution || aData->bTether || aData->bLookAtPoint || aData->bActorLocation || aData->bRotateGoal)
            Create(aData);
        aData->bRequestChanged = false;
        aData->bSolutionChanged = false;
        aData->bActorLocationChanged = false;
        aData->bLookAtPointChanged = false;
        aData->bTetherChanged = false;
        aData->bRotateGoalChanged = false;
        bForceUpdate = false;
    }
    return true;
}

void PathingDebugGeometry::SetForceUpdate() {
    bForceUpdate = true;
}
