#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesclass.h"

BaseFormComponent *GetComponentsTESClass(TESForm *, unsigned int);

namespace {

RegisterComponentAccessFunction TESClassregister(13, GetComponentsTESClass);

}  // namespace

TESClass::TESClass() {
    SetFormType(CLAS_ID);
    TESClass::InitializeData();
}

TESClass::~TESClass() {}

void TESClass::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
}

void TESClass::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
}

void TESClass::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
}
