#include "bscore/bstevent.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboydatamanager.h"
#include "scaleform/gfx/gfx_player.h"

PipboySubMenu::PipboySubMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : rDataObj(arDataObj),
                             rMenuObj(arMenuObj) {}

BSEventNotifyControl PipboySubMenu::ProcessEvent(const PipboyValueChangedEvent &arPipboyValueChangedEvent,
                                                 BSTEventSource<PipboyValueChangedEvent> *apTEventSource) {
    if (PipboyDataManager::QInstance().IsDataAvailable()) {
        UpdateData();
        InvalidateData();
    }
    return Continue;
}
