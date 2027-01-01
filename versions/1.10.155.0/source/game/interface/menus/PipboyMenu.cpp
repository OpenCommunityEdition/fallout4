#include "bsmain/xinisetting.h"
#include "game/interface/menus/pipboymenu.h"

namespace { extern unsigned int CurrPage; }
namespace { extern unsigned int StoredTabs[5]; }

SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);
SettingT<INISettingCollection> iPipboyColorR("iPipboyColorR", 20);
SettingT<INISettingCollection> iPipboyColorG("iPipboyColorG", 255);
SettingT<INISettingCollection> iPipboyColorB("iPipboyColorB", 23);
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);

namespace nsPipboyMenu {

void ClearPipboyPageSelection() {
    CurrPage = 0;
    StoredTabs[0] = 0;
    StoredTabs[1] = 0;
    StoredTabs[2] = 0;
    StoredTabs[3] = 0;
    StoredTabs[4] = 0;
}

}  // namespace nsPipboyMenu

SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);

void PipboyMenu::DisableInput() {
    ++DisableInputCounter;
}

void PipboyMenu::EnableInput() {
    if (DisableInputCounter != 0)
        --DisableInputCounter;
}
