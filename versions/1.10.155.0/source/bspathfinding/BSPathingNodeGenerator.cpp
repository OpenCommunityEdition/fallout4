#include <math.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingnodegenerator.local.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathsmootherpovdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace { extern SettingT<INISettingCollection> fSmoothingStepHeight; }

namespace {

SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC("fMaxDistanceFromNavmeshMult:Pathfinding", 0.25f);
SettingT<INISettingCollection> fSmoothingStepHeight("fSmoothingStepHeight:Pathfinding", 25.0f);

}  // namespace

bool PathSmootherAddNodeForWaterPath::operator()(const BSFastNavmeshEdgeLocation &arSource, const BSFastNavmeshEdgeHandle &,
    EDGE_EXTRA_INFO_TYPE) {
    BSFastNavmeshEdgeLocation intersectionLoc = arSource;
    float fplaneZ = intersectionLoc.Location.z;
    float fnavmeshZ = intersectionLoc.Location.z;
    if (BSNavmeshMath::SnapPointToPlane(intersectionLoc.Location, rPointOnPlane, rPlaneNormal, fplaneZ)
        && arSource.pNavMesh->ComputeTriangleZForLocation(arSource.usTriangle, arSource.Location, fnavmeshZ) && fplaneZ < fnavmeshZ)
        Intersections.Add(intersectionLoc);
    return true;
}

namespace {

bool GroundNodeAndTangentModifyFunctor::operator()(BSPathingNode &arPathingNode) const {
    return true;
}

WaterNodeAndTangentModifyFunctor::WaterNodeAndTangentModifyFunctor(const NiPoint3 &arPointOnPlane, const NiPoint3 &arPlaneNormal) :
                                                                   rPointOnPlane(arPointOnPlane), rPlaneNormal(arPlaneNormal) {}

}  // namespace

ISmoothingRayValidator::~ISmoothingRayValidator() {}

GroundPathRayValidator::GroundPathRayValidator(const BSPathingRequest &arRequest) {
    fGoalZDelta = arRequest.GetGoalZDelta();
}

bool GroundPathRayValidator::ValidateZDelta(const BSPathSmootherPOV &arParentPOV, const BSPathSmootherPOV &arThisPOV) {
    float fzSqrDist = arThisPOV.SphereData.Center.x - arParentPOV.SphereData.Center.x;
    float fxySqrDist = arThisPOV.SphereData.Center.y - arParentPOV.SphereData.Center.y;
    float fmaxZSqrDist = arThisPOV.SphereData.Center.z - arParentPOV.SphereData.Center.z;
    float horiz = fxySqrDist * fxySqrDist + fzSqrDist * fzSqrDist;
    float dzSq = fmaxZSqrDist * fmaxZSqrDist;
    float step = arThisPOV.QGoal() ? fGoalZDelta : fSmoothingStepHeight.uValue.f;
    return BSMAX(step * step, horiz * 2.0f * 2.0f) >= dzSq;
}

bool GroundPathRayValidator::ValidateCastResult(const BSPathSmootherPOV &arDestinationPOV,
                                                const BSFastNavmeshEdgeLocation &arCastEndLocation) {
    return fabsf(arCastEndLocation.Location.z - arDestinationPOV.SphereData.Center.z) < 180.0f;
}

WaterPathRayValidator::WaterPathRayValidator() {}

bool WaterPathRayValidator::ValidateZDelta(const BSPathSmootherPOV &arPathSmootherPOV, const BSPathSmootherPOV &arPathSmootherPOV2) {
    return true;
}

bool WaterPathRayValidator::ValidateCastResult(const BSPathSmootherPOV &arPathSmootherPOV,
                                               const BSFastNavmeshEdgeLocation &arFastNavmeshEdgeLocation) {
    return true;
}

IPathingNodeGenerator::IPathingNodeGenerator(BSScrapArray<BSPathingNode> &arOutNodes) : rOutNodes(arOutNodes) {}

IPathingNodeGenerator::~IPathingNodeGenerator() {}
