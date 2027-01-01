#include "game/ai/actor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/objects/bgstalkingactivator.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSTalkingActivator::BGSTalkingActivator() {
    SetFormType(TACT_ID);
    pVoiceType = 0;
    TESObjectACTI::InitializeData();
}

BGSTalkingActivator::~BGSTalkingActivator() {
    TESObjectACTI::ClearData();
}

void BGSTalkingActivator::InitializeData() {
    pVoiceType = 0;
    TESObjectACTI::InitializeData();
}

void BGSTalkingActivator::SetTempRef(TESObjectREFR *pref) {
    if (!pref || (pref->GetFormTypeAsChar() == 65 ? pref : 0)) {
        pTempRef = pref;
        if (pref)
            AddChange(0x800000);
        else
            RemoveChange(0x800000);
    }
}

Actor *BGSTalkingActivator::GetTempRef() {
    return static_cast<Actor *>(pTempRef);
}
