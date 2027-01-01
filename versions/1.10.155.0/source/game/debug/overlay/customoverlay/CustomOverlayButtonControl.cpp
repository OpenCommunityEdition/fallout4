#include "bscore/bssha1.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaybuttoncontrol.local.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

namespace CustomOverlay { namespace {

ButtonCallbackMap::ButtonCallbackMap() : uiNextButtonID(0) {
}

void ButtonCallbackMap::UnregisterButton(unsigned int auiID) {
    IDToControlMap.Remove(auiID);
}

ButtonControl *ButtonCallbackMap::GetButton(unsigned int auiID) const {
    ButtonControl *pcontrol = nullptr;
    IDToControlMap.GetAt(auiID, pcontrol);
    return pcontrol;
}

AutoRegisterControlFactory<ButtonControl> autoRegisterButton("Button");

ButtonControl::~ButtonControl() {
    ButtonCallbackMap::QInstance().UnregisterButton(uiButtonID);
    QParentOverlay().RemoveWidget(pButtonBar);
}

bool ButtonControl::SetUpControlImpl(const Json::Value &aRoot) {
    sAction = GetJsonString(aRoot, "Action", BSFixedString::QEmptyString(), QOutputErrorFunc());

    pChildControl = nullptr;
    Json::Value childValue = aRoot.get("Child", Json::Value(Json::nullValue));
    if (!childValue.isNull()) {
        if (childValue.isObject())
            pChildControl = CreateControl(childValue, QParentOverlay(), this, QOutputErrorFunc());
        else
            OutputError("Button child is expected to be a Json object");
    }
    return true;
}

BSTPoint2<unsigned int> ButtonControl::MeasureImpl(const BSTPoint2<unsigned int> &aAvailableSize) {
    BSTPoint2<unsigned int> retVal(0, 0);
    if (pChildControl) {
        pChildControl->Measure(aAvailableSize);
        retVal = pChildControl->QDesiredSize();
    }
    return retVal;
}

void ButtonControl::ArrangeImpl(const BSTPoint2<unsigned int> &aPosition, const BSTPoint2<unsigned int> &aDimensions) {
    pButtonBar->SetPosition(aPosition);
    pButtonBar->SetButtonWidth(aDimensions.x);
    pButtonBar->SetButtonHeight(aDimensions.y);
    pButtonBar->SetDimensions(aDimensions);
    if (pChildControl)
        pChildControl->Arrange(aPosition, aDimensions);
}

void ButtonControl::UpdateImpl(TESForm *apContext) {
    if (pChildControl)
        pChildControl->Update(apContext);
}

void ButtonControl::ShowImpl(bool abShow) {
    pButtonBar->SetVisible(abShow);
    if (pChildControl)
        pChildControl->Show(abShow);
}

// Buttons are bright: what is on them is black.
bool ButtonControl::GetForegroundColorImpl(unsigned int &aruiColor) {
    aruiColor = 0xFF000000;
    return true;
}

void ButtonControl::ButtonCallback(const IBSButtonBar::PressResult &arResult) {
    ButtonControl *pcontrol = ButtonCallbackMap::QInstance().GetButton(arResult.uiCallbackValue);
    if (pcontrol)
        pcontrol->HandleButtonPress();
}

void ButtonControl::HandleButtonPress() {
    if (sAction.QLength() > 0)
        ExecuteAction(sAction);
}

}}  // namespace CustomOverlay
