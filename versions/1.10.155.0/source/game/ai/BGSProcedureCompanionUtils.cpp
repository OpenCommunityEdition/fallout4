#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);
