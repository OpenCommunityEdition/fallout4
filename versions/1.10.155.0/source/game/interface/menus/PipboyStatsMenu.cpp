#include "bsaudio/bssoundhandle.h"
#include "game/interface/menus/pipboystatsmenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "scaleform/gfx/gfx_player.h"

PipboyStatsMenu::PipboyStatsMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                 arMenuObj) {}

void PipboyStatsMenu::StopPerkSound() {
    hPerkSound.Stop();
}
