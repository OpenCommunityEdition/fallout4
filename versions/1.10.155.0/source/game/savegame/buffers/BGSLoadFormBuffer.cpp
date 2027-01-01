#include "game/ai/actor.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSLoadFormData::BGSLoadFormData() : iFormID(0), uiDataSize(0), uiUncompressedSize(0), pForm(0), usFlags(0) {
    FormInfo.cData = 0;
}

TESForm *BGSLoadFormData::GetForm() {
    if (!pForm) {
        bool bResolveByID = (usFlags & 2) != 0;
        if (bResolveByID)
            pForm = TESForm::GetFormByNumericID(iFormID);
    }
    return pForm;
}

TESObjectREFR *BGSLoadFormData::GetReference() {
    TESForm *pform = GetForm();
    return pform ? pform->IsReference() : 0;
}

Actor *BGSLoadFormData::GetActor() {
    bool bDelayed = (usFlags & 2) != 0;
    if (!pForm && bDelayed)
        pForm = TESForm::GetFormByNumericID(iFormID);
    TESObjectREFR *pref = 0;
    if (pForm)
        pref = pForm->IsReference();
    if (!pref)
        return 0;
    return pref->IsActor();
}

unsigned char BGSLoadFormBuffer::GetVersion() {
    return cVersion;
}
