#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/misc/chargenutils.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgscharactertintdef.h"

SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);

namespace {

bool GetFaceExtraSlotUsesColors(BGSCharacterTint::EntrySlot aSlot) {
    bool bResult = false;
    if (static_cast<unsigned int>(aSlot - 7) <= 6 || aSlot == BGSCharacterTint::Slot_Cheek_Color_Lower)
        bResult = true;
    return bResult;
}

}  // namespace

unsigned int BGSChargenUtils::GetFacePartCustomizationGroupCount() const {
    return FacePartCustomizationGroupsA.QSize();
}

const BGSCharacterTint::Template::Entry *BGSChargenUtils::GetFacePartCustomizationTemplateEntry(unsigned int auiGroupIndex,
    unsigned int auiEntryIndex) const {
    if (auiGroupIndex < FacePartCustomizationGroupEntriesA.QSize() &&
        auiEntryIndex < FacePartCustomizationGroupEntriesA[auiGroupIndex]->QSize())
        return (*FacePartCustomizationGroupEntriesA[auiGroupIndex])[auiEntryIndex];
    return 0;
}

void BGSChargenUtils::ClearUndoData() {
    kUndoData.eType = UNDO_NONE;
    kUndoData.uiFeatureIndex = 0xFFFFFFFF;
    kUndoData.uiTargetID = 0xFFFFFFFF;
    kUndoData.fFeatureModifier = 0.0f;
}

void BGSChargenUtils::ClearPoint(BGSChargenUtils::UndoData &arData) {
    arData.eType = UNDO_NONE;
    arData.uiFeatureIndex = 0xFFFFFFFF;
    arData.uiTargetID = 0xFFFFFFFF;
    arData.fFeatureModifier = 0.0f;
}
