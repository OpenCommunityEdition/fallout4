#include "game/interface/menus/pipboyradiomenu.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboyradiocontroller.h"

PipboyRadioController &PipboyRadioMenu::QRadioController() const {
    return PipboyManager::QInstance().QRadioController();
}
