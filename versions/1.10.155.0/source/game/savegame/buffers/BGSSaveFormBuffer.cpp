#include "game/ai/actor.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSSaveFormBuffer::BGSSaveFormBuffer() : pForm(0) {}

void BGSSaveFormBuffer::SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) {
    Header.FormIDIndex.SetNumericID(aiFormID);
    Header.iChangeFlags = aiChangeFlags;
    Header.FormInfo.SetFormType(aeFormType);
    Header.cVersion = acVersion;
}

TESObjectREFR *BGSSaveFormBuffer::GetReference() {
    TESForm *pForm2 = GetForm();
    if (pForm2)
        return pForm2->IsReference();
    return 0;
}

Actor *BGSSaveFormBuffer::GetActor() {
    TESObjectREFR *pReference = GetReference();
    if (pReference)
        return static_cast<Actor *>(pReference->GetFormTypeAsChar() == 65 ? pReference : 0);
    return 0;
}
