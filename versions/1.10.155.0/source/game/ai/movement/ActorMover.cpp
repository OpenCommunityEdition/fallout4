#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/movement/actormover.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);

ActorMover::~ActorMover() {}

const Actor *ActorMover::GetActor() const {
    return pActor;
}
