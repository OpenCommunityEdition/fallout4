#include "bsmain/xinisetting.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "game/ai/movement/staticavoidnodemanager.local.h"

namespace {

SettingT<INISettingCollection> fNodeDistanceThresholdSC("fNodeDistanceThreshold:Pathfinding", 25.0f);

}  // namespace

StaticAvoidNodeManager::~StaticAvoidNodeManager() {}

namespace {

FindCloseAvoidNode::FindCloseAvoidNode(float afTolerance) : fSqrTolerance(afTolerance *afTolerance) {}

bool FindCloseAvoidNode::operator()(const StaticAvoidNode &arNode1, const StaticAvoidNode &arNode2) const {
    return arNode1.uiFlags == arNode2.uiFlags && (arNode2.Location - arNode1.Location).SqrLength() < fSqrTolerance;
}

}  // namespace
