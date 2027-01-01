#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevspell.h"

TESLevSpell::~TESLevSpell() {
    TESForm::ClearData();
}

bool TESLevSpell::GetCanContainFormsOfType(ENUM_FORM_ID aucType) const {
    return aucType == SPEL_ID || aucType == LVSP_ID;
}

void TESLevSpell::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESLeveledList::SaveGame(apSaveGameBuffer);
}

void TESLevSpell::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESLeveledList::LoadGame(apLoadGameBuffer);
}

void TESLevSpell::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    TESLeveledList::Revert(apLoadGameBuffer);
}
