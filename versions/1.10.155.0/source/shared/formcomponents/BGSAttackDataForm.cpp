#include <intrin.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsattackdataform.h"
#include "shared/formcomponents/tesform.h"

BGSAttackDataForm::BGSAttackDataForm() {
    spAttackDataMap = 0;
}

BGSAttackDataForm::~BGSAttackDataForm() {
}

void BGSAttackDataForm::InitializeDataComponent() {}

void BGSAttackDataForm::ClearDataComponent() {
    spAttackDataMap = 0;
}

void BGSAttackDataForm::Load(TESForm *apOwner, TESFile *apFile) {
    if (apFile) {
        AllocateData();
        spAttackDataMap->Load(apOwner, apFile);
    }
}

void BGSAttackDataForm::AllocateData() {
    if (!spAttackDataMap)
        spAttackDataMap = new BGSAttackDataMap;
}

void BGSAttackDataForm::SetAttackDataMap(BGSAttackDataMap *apAttackDataMap) {
    spAttackDataMap = apAttackDataMap;
}
