#include "bsmain/xinisetting.h"
#include "bspathfinding/movementagentactoravoider.local.h"

namespace {

SettingT<INISettingCollection> bUseActorAvoidanceSC("bUseActorAvoidance:Pathfinding", true);
SettingT<INISettingCollection> fMinDistanceMovedSC("fMaxDistanceMoved:Pathfinding", 5.0f);
SettingT<INISettingCollection> fMaxDistanceMovedSC("fMaxDistanceMoved:Pathfinding", 50.0f);
SettingT<INISettingCollection> fMaxTimeSizeAvoidNodeSC("fMaxTimeSizeAvoidNode:Pathfinding", 1.0f);
SettingT<INISettingCollection> fMinAvoidanceRadiusSC("fMinAvoidanceRadius:Pathfinding", 256.0f);
SettingT<INISettingCollection> fMaxAvoidanceRadiusSC("fMaxAvoidanceRadius:Pathfinding", 512.0f);
SettingT<INISettingCollection> fAvoidanceTimeDeltaSC("fAvoidanceTimeDelta:Pathfinding", 3.0f);
SettingT<INISettingCollection> iMaxActorsToAvoidSC("iMaxActorsToAvoid:Pathfinding", 10);
SettingT<INISettingCollection> fMaxTimeBlockedByActorsSC("fMaxTimeBlockedByActors:Pathfinding", 1.0f);

}  // namespace

SettingT<INISettingCollection> fAvoidNodeRadiusAddSC("fAvoidNodeRadiusAdd:Pathfinding", 11.0f);
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);

namespace {

bool FindAvoidInfoByNumericID(const AvoidActorInfo &arInfo, unsigned int auiActorID) {
    return arInfo.iActorID == auiActorID;
}

}  // namespace
