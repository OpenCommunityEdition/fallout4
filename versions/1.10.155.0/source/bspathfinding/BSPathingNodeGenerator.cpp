#include <math.h>
#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingnodegenerator.local.h"
#include "bspathfinding/bspathsmootherpovdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC("fMaxDistanceFromNavmeshMult:Pathfinding", 0.25f);
SettingT<INISettingCollection> fSmoothingStepHeight("fSmoothingStepHeight:Pathfinding", 25.0f);

bool GroundNodeAndTangentModifyFunctor::operator()(BSPathingNode &arPathingNode) const {
    return true;
}

WaterNodeAndTangentModifyFunctor::WaterNodeAndTangentModifyFunctor(const NiPoint3 &arPointOnPlane, const NiPoint3 &arPlaneNormal) :
                                                                   rPointOnPlane(arPointOnPlane), rPlaneNormal(arPlaneNormal) {}

}  // namespace

ISmoothingRayValidator::~ISmoothingRayValidator() {}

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
