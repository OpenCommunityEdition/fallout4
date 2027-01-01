#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgslistform.h"

TESForm *BGSListForm::GetItemAtFormListIndex(unsigned int auiIndex) {
    return auiIndex < ArrayOfForms.QSize() ? ArrayOfForms[auiIndex] : 0;
}

unsigned int BGSListForm::QSizeOfArray() const {
    return ArrayOfForms.QSize();
}
