#include "game/interface/menus/pipboyradiomenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboyradiocontroller.h"
#include "scaleform/gfx/gfx_player.h"

PipboyRadioMenu::PipboyRadioMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj, arMenuObj),
                                 bRadioModeOn(false) {}

PipboyRadioController &PipboyRadioMenu::QRadioController() const {
    return PipboyManager::QInstance().QRadioController();
}
