#include "shared/formcomponents/tesform.h"
#include "shared/magic/bgsdualcastdata.h"
#include "shared/tesforms/objects/tesobject.h"

BGSDualCastData::BGSDualCastData() {
    SetFormType(DUAL_ID);
}

BGSDualCastData::~BGSDualCastData() {
    TESForm::ClearData();
}
