#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/menus/buttonbarmenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

namespace InterfaceStrings { const BSFixedString &QButtonBarMenu(); }

namespace nsButtonBarMenu {

void ShowMenu() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QButtonBarMenu(), UIMT_SHOW);
}

void HideMenu() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QButtonBarMenu(), UIMT_HIDE);
}

}  // namespace nsButtonBarMenu

ButtonBarMenu::~ButtonBarMenu() {
    if (&BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::QInstance())
        BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>::QInstance().UnregisterSink(this);
}

UI_MESSAGE_RESULTS ButtonBarMenu::ProcessMessage(UIMessage &arMessage) {
    switch (arMessage.QType()) {
    case UIMT_UPDATE_CONTROLLER:
        return IMenu::ProcessMessage(arMessage);
    case UIMT_SCALEFORM_EVENT:
        if ((QMenuFlags() & 4) > 0)
            IMenu::ProcessMessage(arMessage);
        return UIMR_PASS_ON;
    case UIMT_SHOW:
    case UIMT_HIDE:
        return UIMR_HANDLED;
    }
    return UIMR_PASS_ON;
}

bool ButtonBarMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    return CheckFlags(4) && (IMenu::ShouldHandleEvent(apEvent) || (apEvent->QDevice() == ID_MOUSE
        && apEvent->QEventType() == IET_MOUSE_MOVE));
}

ButtonHintDataWithClone::ButtonHintDataWithClone(const Scaleform::GFx::Value &arValue,
    Scaleform::GFx::Movie &arParentMovie) : ButtonHintData(arValue), ClonedButton(CreateClone(arParentMovie)) {
    AddFunction(*this, &ButtonHintDataWithClone::onAnnounceDataChange, BSFixedStringCS("onAnnounceDataChange"));
    AddFunction(*this, &ButtonHintDataWithClone::onTextClick, BSFixedStringCS("onTextClick"), ClonedButton);
}

void ButtonHintData::ReadValues() {
    ButtonText << GetMemberString("ButtonText");
    bButtonDisabled = GetMemberBool("ButtonDisabled");
    bSecondaryButtonDisabled = GetMemberBool("SecondaryButtonDisabled");
    bButtonVisible = GetMemberBool("ButtonVisible");
    bButtonFlashing = GetMemberBool("ButtonFlashing");
}

void ButtonHintData::ImportValues(const ButtonHintData &arRHS) {
    ButtonText = arRHS.ButtonText;
    SetMemberString("ButtonText", ButtonText.QString());
    bool bButtonDisabled2 = arRHS.bButtonDisabled;
    bButtonDisabled = bButtonDisabled2;
    SetMemberBool("ButtonDisabled", bButtonDisabled2);
    bool bSecondaryButtonDisabled2 = arRHS.bSecondaryButtonDisabled;
    bSecondaryButtonDisabled = bSecondaryButtonDisabled2;
    SetMemberBool("SecondaryButtonDisabled", bSecondaryButtonDisabled2);
    bool bButtonVisible2 = arRHS.bButtonVisible;
    bButtonVisible = bButtonVisible2;
    SetMemberBool("ButtonVisible", bButtonVisible2);
    bool bButtonFlashing2 = arRHS.bButtonFlashing;
    bButtonFlashing = bButtonFlashing2;
    SetMemberBool("ButtonFlashing", bButtonFlashing2);
}

void ButtonHintData::SetButtonText(const BSFixedStringCS &arButtonText) {
    ButtonText = arButtonText;
    SetMemberString("ButtonText", ButtonText.QString());
}

void ButtonHintData::SetButtonDisabled(bool abDisabled) {
    bButtonDisabled = abDisabled;
    SetMemberBool("ButtonDisabled", abDisabled);
}

void ButtonHintData::SetSecondaryButtonDisabled(bool abDisabled) {
    bSecondaryButtonDisabled = abDisabled;
    SetMemberBool("SecondaryButtonDisabled", abDisabled);
}

void ButtonHintData::SetButtonVisible(bool abVisible) {
    bButtonVisible = abVisible;
    SetMemberBool("ButtonVisible", abVisible);
}

void ButtonHintData::SetButtonFlashing(bool abFlashing) {
    bButtonFlashing = abFlashing;
    SetMemberBool("ButtonFlashing", abFlashing);
}

void ButtonHintDataWithClone::onAnnounceDataChange(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    ReadValues();
    ClonedButton.ImportValues(*this);
}

void ButtonHintDataWithClone::onTextClick(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    Invoke("onTextClick", 0);
}

ButtonHintDataVector::ButtonHintDataVector(Scaleform::GFx::Movie &arParentMovie) : BSGFxObject(arParentMovie,
    BSGFxObject::BSGFxObjectInit("Vector.<Shared.AS3::BSButtonHintData>", 0, 0)) {
}

void ButtonHintDataVector::ClearSourceButtons() {
    SourceButtons.SetUndefined();
    LocalButtonA.Clear(false);
    ClearElements();
}
