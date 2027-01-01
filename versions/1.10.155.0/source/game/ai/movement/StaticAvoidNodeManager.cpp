#include "bsmain/xinisetting.h"
#include "game/ai/movement/staticavoidnodemanager.local.h"

namespace {

SettingT<INISettingCollection> fNodeDistanceThresholdSC("fNodeDistanceThreshold:Pathfinding", 25.0f);

FindCloseAvoidNode::FindCloseAvoidNode(float afTolerance) : fSqrTolerance(afTolerance *afTolerance) {}

}  // namespace
