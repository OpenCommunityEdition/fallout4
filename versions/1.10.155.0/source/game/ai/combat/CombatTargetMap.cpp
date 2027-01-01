#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bDebugCombatTargetLocations("bDebugCombatTargetLocations:Combat", false);

void CombatTargetLocationSearch::GetGoalLocation(NiPoint3 &arLocation) const {
    arLocation = GoalLocationArray[uiGoalLocationIndex].Location;
}
