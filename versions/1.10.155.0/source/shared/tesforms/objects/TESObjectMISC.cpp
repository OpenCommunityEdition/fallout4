#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

namespace BGSTypedFormValuePair { unsigned int FindIndexForForm(const TESForm *, BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *); }

void TESObjectMISC::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESValueForm::SaveGame(apSaveGameBuffer);
}

void TESObjectMISC::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESValueForm::LoadGame(apLoadGameBuffer);
}

unsigned char TESObjectMISC::GetDisplayIndex(BGSComponent *apComponent) const {
    if (apComponent) {
        unsigned int uiIndexForForm = BGSTypedFormValuePair::FindIndexForForm(apComponent, pComponentDataA);
        if (uiIndexForForm != 0xFFFFFFFF && pDisplayIndexA)
            return pDisplayIndexA[uiIndexForForm];
        return 0;
    }
    return 0;
}
