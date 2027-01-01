#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ActionInput::ActionInput(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR *apRef, BGSAction *apAction, TESObjectREFR *apTargetRef,
                         ActionInput::Data aActionData) : spRef(apRef), spTargetRef(apTargetRef), pAction(apAction), ePriority(aePriority),
                         ActionData(aActionData) {}

ActionInput::~ActionInput() {}

void ActionInput::SetRef(TESObjectREFR *apRef) {
    spRef = apRef;
}

void ActionInput::SetTargetRef(TESObjectREFR *apRef) {
    spTargetRef = apRef;
}

void ActionInput::CopyTo(ActionInput &arDest) const {
    TESObjectREFR *pRef = spRef;
    arDest.spRef = pRef;
    TESObjectREFR *pTargetRef = spTargetRef;
    arDest.spTargetRef = pTargetRef;
    arDest.pAction = pAction;
    arDest.ePriority = ePriority;
}
