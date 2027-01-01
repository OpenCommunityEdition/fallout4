#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/specialmenu.h"
#include "game/interface/menus/specialmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

SettingT<INISettingCollection> sSalesmanActorID("sSalesmanActorID:Interface", "0xabfa0");

namespace {

SettingT<INISettingCollection> sValidNameCharsFile("sValidNameCharsFile:General", "Interface/FontConfig.txt");

}  // namespace

namespace nsSPECIALMenu {

ConfirmResetPointsCallback::ConfirmResetPointsCallback(Scaleform::GFx::Value &arMenuObj) : rMenuObj(arMenuObj) {}

}  // namespace nsSPECIALMenu

void SPECIALMenu::SetVirtualKeyboardPendingEvt(bool abPending) {
    bVirtualKeyboardPendingEvt = abPending;
}

bool SPECIALMenu::GetVirtualKeyboardPendingEvt() {
    return bVirtualKeyboardPendingEvt;
}

void SPECIALMenu::StopPerkSound() {
    hPerkSound.Stop();
}
