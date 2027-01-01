#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/objects/tesflora.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

TESFlora::~TESFlora() {
    TESObjectACTI::ClearData();
}

COMMAND_REFUSAL_TYPE TESFlora::CalculateDoFavor(Actor *apActor, bool abValue, TESObjectREFR *apREFR, float afValue) const {
    if (abValue && afValue > 2.0f) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true, false);
        return COMMAND_REFUSAL_MORAL;
    }
    return COMMAND_REFUSAL_NONE;
}
