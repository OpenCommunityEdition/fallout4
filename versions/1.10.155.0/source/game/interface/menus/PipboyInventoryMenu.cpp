#include "game/ai/movement/playercontrols.h"
#include "game/interface/menus/pipboyinventorymenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

namespace UIUtils { void PlayPipboySound(const char *); }
namespace { extern unsigned int CurrFilterIndex; }
namespace { extern int StoredSelections[7]; }

PipboyInventoryMenu::PipboyInventoryMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                         arMenuObj) {}

void PipboyInventoryMenu::OnSelectItem(int aiSelectedIndex) {
    if (DoSelectItem(aiSelectedIndex) != 0) {
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_SELECT, ActionInput::AP_TRY);
        UIUtils::PlayPipboySound("UIPipBoyOKPress");
    }
}

void PipboyInventoryMenu::ClearStoredSelections() {
    StoredSelections[0] = -1;
    StoredSelections[1] = -1;
    StoredSelections[2] = -1;
    StoredSelections[3] = -1;
    StoredSelections[4] = -1;
    StoredSelections[5] = -1;
    StoredSelections[6] = -1;
    CurrFilterIndex = 0;
}

void PipboyInventoryMenu::OnNewTab(unsigned int auiStoredTabs) {
    CurrFilterIndex = auiStoredTabs;
    UpdatePageFilter();
    SetItemSortingForTab();
    UpdateStoredSelections();
}
