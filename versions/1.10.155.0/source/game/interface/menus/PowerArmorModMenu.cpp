#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/powerarmormodmenu.h"
#include "game/interface/menus/powerarmormodmenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"

namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace { extern const char *pRepairConfirmButtonLabelC; }

namespace {

RepairFailureCallback::RepairFailureCallback(ExamineMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void RepairFailureCallback::OnAccept() {}

}  // namespace

void PowerArmorModMenu::BuildCanceled() {
    bRepairing = false;
}

void PowerArmorModMenu::CreateModdedInventoryItem() {
    ExamineMenu::CreateModdedInventoryItem();
    bQueuedPreviewedPieceAttach = true;
}

const char *PowerArmorModMenu::GetMenuName() const {
    return InterfaceStrings::QPowerArmorModMenu().QString();
}

bool PowerArmorModMenu::GetWorkbenchHasInventory() const {
    return true;
}

const WorkbenchMenuBase::ModChoiceData *PowerArmorModMenu::QCurrentModChoiceData() const {
    if (bRepairing)
        return &RepairData;
    return WorkbenchMenuBase::QCurrentModChoiceData();
}

void PowerArmorModMenu::AttachPreviewedPiece() {
    bQueuedPreviewedPieceAttach = true;
}

void PowerArmorModMenu::RemovePreviewedPiece() {}

void PowerArmorModMenu::GetBuildConfirmQuestion(char *apBufferA, unsigned int aBufferLength) const {
    if (QCurrentModChoiceData()->pRecipe)
        BSsprintf(apBufferA, aBufferLength, "%s %s?", bRepairing ? "$$Repair" : "$$Make",
            TESFullName::GetFullName(QCurrentModChoiceData()->pRecipe->QCreatedItem()));
}

const char *PowerArmorModMenu::GetBuildConfirmButtonLabel() const {
    if (bRepairing)
        return pRepairConfirmButtonLabelC;
    return ExamineMenu::GetBuildConfirmButtonLabel();
}

void PowerArmorModMenu::ResetHighlight() {
    HighlightWeaponPart();
}
