#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/fadermenu.h"
#include "game/interface/uimessagedata.h"

FaderMenu::FadeCallbackAccessor::~FadeCallbackAccessor() {
    if (spFadeDoneCallback)
        spFadeDoneCallback->OnFadeComplete();
}

void FaderMenu::FadeCallbackAccessor::Set(const BSTSmartPointer<IFadeDoneCallback, BSTSmartPointerIntrusiveRefCount> &arCallback) {
    if (spFadeDoneCallback)
        spFadeDoneCallback->OnFadeComplete();
    spFadeDoneCallback = arCallback;
}

void FaderMenu::FadeCallbackAccessor::Clear() {
    spFadeDoneCallback = 0;
}

void FaderMenu::FadeCallbackAccessor::Process() {
    if (spFadeDoneCallback)
        spFadeDoneCallback->OnFadeComplete();
}

FaderMenu::~FaderMenu() {}

void FaderMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onFadeDone", 0);
}

void FaderMenu::SetFadeActive(bool abFadeActive) {
    bFadeIsActive = abFadeActive;
}

SettingT<INISettingCollection> bCloseMenu("bCloseMenu:Interface", true);
