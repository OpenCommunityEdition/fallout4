#include <memory>
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/promptmenu.h"
#include "game/interface/uimessagedata.h"

extern SettingT<INISettingCollection> fPrompt_HoldDownSecs;
namespace InterfaceStrings { const BSFixedString &QPromptMenu(); }
extern SettingT<INISettingCollection> fPrompt_DurationSecs;

SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);

IPromptMenuRequest::IPromptMenuRequest() : MessageDurationSecs(fPrompt_DurationSecs.Float()), bUseHeldInput(false) {}

IPromptMenuRequest::~IPromptMenuRequest() {}

bool IPromptMenuRequest::Continue() {
    return true;
}

namespace nsPromptMenu {

void ShowMenu(IPromptMenuRequest *apRequestObj) {
    if (apRequestObj) {
        std::unique_ptr<UIMessage, std::default_delete<UIMessage> > pdata(new PromptMenuData(apRequestObj));
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPromptMenu(), UIMT_SHOW, pdata);
    }
}

}  // namespace nsPromptMenu

void PromptMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("getButtonFromUserEvent", 0);
}

bool PromptMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    if (QMenuCanBeVisible()) {
        if (spRequestObj.GetPtr()) {
            if (const_cast<InputEvent *>(apEvent)->HasIDCode()) {
                if (operator==(static_cast<const IDEvent *>(apEvent)->QRawUserEvent(), spRequestObj->strPromptInput))
                    return true;
            }
        }
    }
    return false;
}

void PromptMenu::HandleEvent(const ButtonEvent *apEvent) {
    if (!QMenuCanBeVisible())
        return;
    IPromptMenuRequest *callback = spRequestObj.GetPtr();
    if (callback->bUseHeldInput) {
        if (apEvent->QAnalogValue() == 0.0f || fPrompt_HoldDownSecs.uValue.f > apEvent->QHeldDownSecs())
            return;
    } else if (apEvent->QAnalogValue() != 0.0f || 0.0f > apEvent->QHeldDownSecs())
        return;
    callback->onPromptPressed();
    UIMessageQueue *queue = &UIMessageQueue::QInstance();
    queue->AddMessage(InterfaceStrings::QPromptMenu(), UIMT_HIDE);
    apEvent->SetHandled_Stop();
}

BSEventNotifyControl PromptMenu::ProcessEvent(const MenuOpenCloseEvent &arMenuOpenCloseEvent,
                                              BSTEventSource<MenuOpenCloseEvent> *apTEventSource) {
    if (arMenuOpenCloseEvent.QMenuName() != InterfaceStrings::QPromptMenu())
        UpdateVisibility();
    return Continue;
}
