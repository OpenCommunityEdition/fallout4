#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/teslevitem.h"

SettingT<GameSettingCollection> TESLevItem::iLevItemLevelDifferenceMax("iLevItemLevelDifferenceMax", 0);

int TESLevItem::GetMaxLevelDifference() {
    return iLevItemLevelDifferenceMax.Int();
}

bool TESLevItem::GetCanContainFormsOfType(ENUM_FORM_ID aucType) const {
    return TESContainer::ContainerCanHoldType(aucType) || aucType == CMPO_ID;
}

void TESLevItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESLeveledList::SaveGame(apSaveGameBuffer);
}

void TESLevItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESLeveledList::LoadGame(apLoadGameBuffer);
}

void TESLevItem::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    TESLeveledList::Revert(apLoadGameBuffer);
}
