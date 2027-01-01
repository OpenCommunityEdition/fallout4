#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/workshop_caravanmenu.h"

namespace HUDMode { const HUDModeType &QWorkshopCaravanMode(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }

Workshop_CaravanMenu::~Workshop_CaravanMenu() {
    SendHUDMessage::PopHudMode(HUDMode::QWorkshopCaravanMode());
}

void Workshop_CaravanMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("populateCaravanList", 0);
    MapCodeMethodToASFunction("onLocationConfirm", 1);
    MapCodeMethodToASFunction("closeMenu", 2);
}
