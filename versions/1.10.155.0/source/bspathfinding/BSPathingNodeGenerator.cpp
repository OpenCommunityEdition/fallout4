#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingnodegenerator.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

SettingT<INISettingCollection> fMaxDistanceFromNavmeshMultSC("fMaxDistanceFromNavmeshMult:Pathfinding", 0.25f);
SettingT<INISettingCollection> fSmoothingStepHeight("fSmoothingStepHeight:Pathfinding", 25.0f);

bool GroundNodeAndTangentModifyFunctor::operator()(BSPathingNode &arPathingNode) const {
    return true;
}

WaterNodeAndTangentModifyFunctor::WaterNodeAndTangentModifyFunctor(const NiPoint3 &arPointOnPlane, const NiPoint3 &arPlaneNormal) : rPointOnPlane(arPointOnPlane), rPlaneNormal(arPlaneNormal) {}

}  // namespace

ISmoothingRayValidator::~ISmoothingRayValidator() {}

IPathingNodeGenerator::IPathingNodeGenerator(BSScrapArray<BSPathingNode> &arOutNodes) : rOutNodes(arOutNodes) {}

IPathingNodeGenerator::~IPathingNodeGenerator() {}
