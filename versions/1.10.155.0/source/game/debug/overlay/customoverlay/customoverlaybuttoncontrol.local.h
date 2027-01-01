#pragma once
#include <functional>
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaycontrols.h"
#include "sdk/jsoncpp/include/json/json.h"

class TESForm;

namespace CustomOverlay { namespace {

class ButtonControl;

class ButtonCallbackMap : public BSTSingletonImplicit<ButtonCallbackMap> {
    ButtonCallbackMap(const ButtonCallbackMap &);
public:
    ButtonCallbackMap();
    unsigned int RegisterButton(ButtonControl *);
    void UnregisterButton(unsigned int auiID);
    ButtonControl *GetButton(unsigned int auiID) const;
private:
    ButtonCallbackMap &operator=(const ButtonCallbackMap &);
    BSTHashMap<unsigned int, ButtonControl *> IDToControlMap;
    unsigned int uiNextButtonID;
};

class ButtonControl : public BaseControl {
    ButtonControl(const ButtonControl &);
public:
    ButtonControl(ICustomOverlay &, BaseControl *);
    virtual ~ButtonControl();
protected:
    virtual bool SetUpControlImpl(const Json::Value &);
    virtual BSTPoint2<unsigned int> MeasureImpl(const BSTPoint2<unsigned int> &aAvailableSize);
    virtual void ArrangeImpl(const BSTPoint2<unsigned int> &aPosition, const BSTPoint2<unsigned int> &aDimensions);
    virtual void UpdateImpl(TESForm *apContext);
    virtual void ShowImpl(bool abShow);
    virtual bool GetForegroundColorImpl(unsigned int &aruiColor);
private:
    ButtonControl &operator=(const ButtonControl &);
    static void ButtonCallback(const IBSButtonBar::PressResult &arResult);
    void HandleButtonPress();
    IBSButtonBar *pButtonBar;
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonsA;
    unsigned int uiButtonID;
    BSFixedString sAction;
    std::unique_ptr<BaseControl, std::default_delete<BaseControl> > pChildControl;
};

}}  // namespace CustomOverlay
