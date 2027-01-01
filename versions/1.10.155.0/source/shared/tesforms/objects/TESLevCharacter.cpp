#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/teslevcharacter.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<GameSettingCollection> TESLevCharacter::iLevCharLevelDifferenceMax("iLevCharLevelDifferenceMax", 0);

TESLevCharacter::~TESLevCharacter() {}

void TESLevCharacter::Clone3D(TESObjectREFR *apREFR, NiPointer<NiAVObject> &arPointer) {
    arPointer = 0;
}

void TESLevCharacter::UnClone3D(TESObjectREFR *apREFR) {}

int TESLevCharacter::GetMaxLevelDifference() {
    return iLevCharLevelDifferenceMax.Int();
}

void TESLevCharacter::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESLeveledList::SaveGame(apSaveGameBuffer);
}

void TESLevCharacter::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESLeveledList::LoadGame(apLoadGameBuffer);
}

void TESLevCharacter::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    TESLeveledList::Revert(apLoadGameBuffer);
}

bool TESLevCharacter::GetCanContainFormsOfType(ENUM_FORM_ID aucType) const {
    bool bResult = false;
    if (aucType >= NPC__ID && aucType <= LVLN_ID)
        bResult = true;
    return bResult;
}
