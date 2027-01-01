#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsattractionrule.h"

BGSAttractionRule::BGSAttractionRule() {
    SetFormType(AORU_ID);
    TESForm::InitializeData();
    SetInitialized(true);
}

BGSAttractionRule::~BGSAttractionRule() {
    TESForm::ClearData();
}

void BGSAttractionRule::InitializeData() {
    TESForm::InitializeData();
}

void BGSAttractionRule::ClearData() {
    TESForm::ClearData();
}
