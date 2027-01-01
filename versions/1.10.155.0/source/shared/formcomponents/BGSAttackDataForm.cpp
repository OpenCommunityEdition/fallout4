#include "shared/ai/bgsattackdata.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsattackdataform.h"
#include "shared/formcomponents/tesform.h"

BGSAttackDataForm::BGSAttackDataForm() {
    spAttackDataMap = 0;
}

void BGSAttackDataForm::InitializeDataComponent() {}

void BGSAttackDataForm::Load(TESForm *apOwner, TESFile *apFile) {
    if (apFile) {
        AllocateData();
        spAttackDataMap->Load(apOwner, apFile);
    }
}
