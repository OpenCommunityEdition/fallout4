#include "bscore/bstevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/promptmenu.h"

extern SettingT<INISettingCollection> fPrompt_DurationSecs;
namespace InterfaceStrings { const BSFixedString &QPromptMenu(); }

SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);

IPromptMenuRequest::IPromptMenuRequest() {
    float fFloat = fPrompt_DurationSecs.Float();
    bUseHeldInput = false;
    MessageDurationSecs = fFloat;
}

IPromptMenuRequest::~IPromptMenuRequest() {}

bool IPromptMenuRequest::Continue() {
    return true;
}

void PromptMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("getButtonFromUserEvent", 0);
}

BSEventNotifyControl PromptMenu::ProcessEvent(const MenuOpenCloseEvent &arMenuOpenCloseEvent,
                                              BSTEventSource<MenuOpenCloseEvent> *apTEventSource) {
    if (arMenuOpenCloseEvent.QMenuName() != InterfaceStrings::QPromptMenu())
        UpdateVisibility();
    return Continue;
}
