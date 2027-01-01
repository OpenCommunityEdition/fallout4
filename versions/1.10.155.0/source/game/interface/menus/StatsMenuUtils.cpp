#include <math.h>
#include "game/ai/playercharacter.h"
#include "game/interface/menus/statsmenuutils.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"

extern NiPointer<PlayerCharacter> pPlayer;

namespace nsStatsMenuUtils {

bool ConditionBoyFunctor::operator==(const ConditionBoyFunctor &arRHS) const {
    return BodyFlags == arRHS.BodyFlags && HeadFlags == arRHS.HeadFlags;
}

bool ActorValueDamaged(const ActorValueInfo &arActorValue) {
    return fabsf(pPlayer->GetActorValue(arActorValue)) <= 0.0001f;
}

}  // namespace nsStatsMenuUtils
