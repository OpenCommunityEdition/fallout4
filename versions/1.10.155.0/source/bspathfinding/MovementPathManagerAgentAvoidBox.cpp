#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
