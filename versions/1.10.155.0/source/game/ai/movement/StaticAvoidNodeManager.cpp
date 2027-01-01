#include "bsmain/xinisetting.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "game/ai/movement/staticavoidnodemanager.local.h"

namespace {

SettingT<INISettingCollection> fNodeDistanceThresholdSC("fNodeDistanceThreshold:Pathfinding", 25.0f);

}  // namespace

StaticAvoidNodeManager::~StaticAvoidNodeManager() {}

namespace {

FindCloseAvoidNode::FindCloseAvoidNode(float afTolerance) : fSqrTolerance(afTolerance *afTolerance) {}

}  // namespace
