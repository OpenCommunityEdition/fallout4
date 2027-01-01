#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/cookingmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"

namespace InterfaceStrings { const BSFixedString &QCookingMenu(); }

CookingMenu::~CookingMenu() {}

void CookingMenu::AttachModToPreview(bool abValue) {
    ExamineMenu::AttachModToPreview(false);
}

void CookingMenu::BuildPossibleModList(TESBoundObject *apBoundObject) {}

bool CookingMenu::GetIsValidInventoryItem(const BGSInventoryItem &arInventoryItem, unsigned int auiValue) const {
    return false;
}

const char *CookingMenu::GetMenuName() const {
    return InterfaceStrings::QCookingMenu().QString();
}

void CookingMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value &aEntryList) {
    bSelectedValidRecipe = true;
    ExamineMenu::SwitchMod(aiIndex, aEntryList);
}
