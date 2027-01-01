#include "bscore/bstoptional.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/hud/hudquickcontainerdatamodel.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fKeyboardRepeatRate_G;
extern SettingT<INISettingCollection> fKeyboardRepeatDelay_G;
extern NiPointer<PlayerCharacter> pPlayer;

SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);

namespace {

HealthiestBatteryCollector::HealthiestBatteryCollector() : pBestObj(0), uiBestStackID(0), pCurrItem(0), fBestHealth(0.0f), uiStackID(0) {}

}  // namespace

void HUDQuickContainerDataModel::RemoveTempDroppedItems(TESObjectREFR &arContainer) const {
    arContainer.RemoveTemporaryInventoryItems();
}

void DisablePlayerInputForPowerArmor() {
    pPlayer->DisableInputForPlayer("PowerArmorQuickContainerMenu", 2340);
}

float HUDQuickContainerDataModel::GetHoldDownTime() const {
    if (LastRepeatTime.QHasValue())
        return fKeyboardRepeatRate_G.Float() + LastRepeatTime.QValue();
    return fKeyboardRepeatDelay_G.Float();
}

int HUDQuickContainerDataModel::GetMaxItemsToShow() const {
    return TotalItemCount < (TopItemIndex + 4 >= TotalItemCount - 1 ? 5 : 4) ? TotalItemCount : TopItemIndex + 4 >= TotalItemCount - 1 ?
        5 : 4;
}

bool HUDQuickContainerDataModel::ShowElipses() const {
    return TopItemIndex + 4 < TotalItemCount - 1;
}

int HUDQuickContainerDataModel::BottomIndex() const {
    return TotalItemCount - 1;
}
