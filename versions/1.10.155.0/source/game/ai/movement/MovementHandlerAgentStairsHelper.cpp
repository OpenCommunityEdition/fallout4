#include "bsmain/xinisetting.h"
#include "game/ai/movement/movementhandleragentstairshelper.h"

SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);

MovementHandlerAgentStairsHelper::~MovementHandlerAgentStairsHelper() {}
