#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshsearchfilters.h"

SettingT<INISettingCollection> fPathingLargeActorRadius("fPathingLargeActorRadius:Pathfinding", 80.0f);
SettingT<INISettingCollection> fPreferredTriangleMultiplierSC("fPreferredTriangleMultiplier:Pathfinding", 0.01f);
SettingT<INISettingCollection> fAvoidPreferredTriangleMultiplierSC("fAvoidPreferredTriangleMultiplier:Pathfinding", 3.0f);
SettingT<INISettingCollection> fAvoidPreferredTriangleCrossingMultiplierSC("fAvoidPreferredTriangleCrossingMultiplier:Pathfinding", 10.0f);
SettingT<INISettingCollection> fBadTriangleMultiplierSC("fBadTriangleMultiplier:Pathfinding", 100.0f);
SettingT<INISettingCollection> fMaxEdgeLengthSC("fMaxEdgeLength:Pathfinding", 512.0f);
SettingT<INISettingCollection> fWaterTriangleCostMultiplierSC("fWaterTriangleCostMultiplier:Pathfinding", 4.0f);
SettingT<INISettingCollection> fWaterTriangleCrossingCostMultiplierSC("fWaterTriangleCrossingCostMultiplier:Pathfinding", 5.0f);

INavmeshSearchFilterSet::~INavmeshSearchFilterSet() {}
