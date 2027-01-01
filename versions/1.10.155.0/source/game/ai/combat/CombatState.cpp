#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/bgsworldlocation.h"

CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey("CombatDisarmedTimeStamp");

UnreachableLocation::UnreachableLocation(const BGSWorldLocation &aLocation, float afTimeStamp) : Location(aLocation),
                                         fTimeStamp(afTimeStamp) {}
