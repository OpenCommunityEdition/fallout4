#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/objects/tesflora.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;
namespace { BaseFormComponent *GetComponentsFLOR(TESForm *, unsigned int); }

namespace {

RegisterComponentAccessFunction FLORregister(41, GetComponentsFLOR);

}  // namespace

TESFlora::TESFlora() {
    SetFormType(FLOR_ID);
    SetInitialized(true);
    TESObjectACTI::InitializeData();
}

TESFlora::~TESFlora() {
    TESObjectACTI::ClearData();
}

void TESFlora::InitItemImpl() {
    if (!GetInitialized()) {
        InitActivatorData();
        SetInitialized(true);
    }
}

COMMAND_REFUSAL_TYPE TESFlora::CalculateDoFavor(Actor *apActor, bool abValue, TESObjectREFR *apREFR, float afValue) const {
    if (abValue && afValue > 2.0f) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true, false);
        return COMMAND_REFUSAL_MORAL;
    }
    return COMMAND_REFUSAL_NONE;
}

bool TESFlora::Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *, int) {
    return TESProduceForm::HandleActivate(apItemActivated, apActionRef);
}
