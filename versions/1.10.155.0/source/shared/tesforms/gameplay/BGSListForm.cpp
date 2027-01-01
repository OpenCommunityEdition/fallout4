#include "bscore/bstarray.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgslistform.h"

TESForm *BGSListForm::GetItemAtFormListIndex(unsigned int auiIndex) {
    return auiIndex < ArrayOfForms.QSize() ? ArrayOfForms[auiIndex] : 0;
}

unsigned int BGSListForm::QSizeOfArray() const {
    return ArrayOfForms.QSize();
}

void BGSListForm::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000))
        RemoveAllScriptAddedForms();
}
