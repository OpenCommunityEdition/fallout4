#include "bsmain/xinisetting.h"
#include "game/interface/menus/fadermenu.h"
#include "game/interface/uimessagedata.h"

void FaderMenu::FadeCallbackAccessor::Clear() {
    spFadeDoneCallback = 0;
}

void FaderMenu::FadeCallbackAccessor::Process() {
    if (spFadeDoneCallback)
        spFadeDoneCallback->OnFadeComplete();
}

void FaderMenu::SetFadeActive(bool abFadeActive) {
    bFadeIsActive = abFadeActive;
}

SettingT<INISettingCollection> bCloseMenu("bCloseMenu:Interface", true);
