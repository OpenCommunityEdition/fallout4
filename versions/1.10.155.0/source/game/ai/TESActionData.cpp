#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/ai/actormediator.h"
#include "game/ai/actorstate.h"
#include "game/ai/tesactiondata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ActorState *TESActionData::GetActorState() const {
    TESObjectREFR *reference = QRef();
    TESObjectREFR *actor = 0;
    if (reference)
        actor = reference->GetFormTypeAsChar() == ACHR_ID ? reference : 0;
    return static_cast<Actor *>(actor);
}

ActionQueue *TESActionData::GetActionQueue() const {
    return 0;
}

BGSAnimationSequencer *TESActionData::GetAnimationSequencer() const {
    if (QRef())
        return QRef()->GetSequencer();
    return 0;
}

BGSActionData *TESActionData::CreateCopy() const {
    TESActionData *pd = new TESActionData;
    CopyTo(*pd);
    return pd;
}

bool TESActionData::DoIt() {
    return ActorMediator::QInstance().DoAction(*this);
}
