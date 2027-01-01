#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

namespace {

bool TestConditions(TESCondition *apConditions) {
    return !apConditions || apConditions->IsTrue(pPlayer, pPlayer);
}

}  // namespace
