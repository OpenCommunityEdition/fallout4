#pragma once
#include "bsmenu/iuimessagedata.h"
#include "game/interface/menus/playbinkmenu.h"

namespace nsPlayBinkMenu {

struct InitDataMessage : public IUIMessageData {
    InitDataMessage(const nsPlayBinkMenu::InitData & arInitData);
    nsPlayBinkMenu::InitData MenuInitData;  // 0x18
};

}  // namespace nsPlayBinkMenu
