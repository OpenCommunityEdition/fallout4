#include "game/ai/actormediator.h"
#include "game/ai/tesactiondata.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ActionQueue *TESActionData::GetActionQueue() const {
    return 0;
}

BGSAnimationSequencer *TESActionData::GetAnimationSequencer() const {
    if (QRef())
        return QRef()->GetSequencer();
    return 0;
}

bool TESActionData::DoIt() {
    return ActorMediator::QInstance().DoAction(*this);
}
