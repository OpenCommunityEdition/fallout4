#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/bsscaleformwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class BSTArrayHeapAllocator;

class BSScaleformButtonBar : public IBSButtonBar {
public:
    class GFx_FunctionHandler : public SWFToCodeFunctionHandler {
    public:
        GFx_FunctionHandler(IBSButtonBar &arButtonBar);
        virtual ~GFx_FunctionHandler();
        virtual void MapCodeObjectFunctions();
        virtual void Call(const Scaleform::GFx::FunctionHandler::Params &arParams);
        IBSButtonBar *pButtonBar;
        bool CallbackEnabled;
        bool HandlerRegistered;
    };
    BSScaleformButtonBar();
    virtual ~BSScaleformButtonBar();
protected:
    virtual void UpdateVisible(bool abVisible);
    virtual void SetPressCallback(void (*apfCallback)(const IBSButtonBar::PressResult &));
    virtual void SetupButtons(const BSTArray<IBSButtonBar::ButtonDefinition> &arButtons);
    virtual void ClearButtons();
    virtual void SetDirection(IBSButtonBar::BarDirection aeDirection);
    virtual void SetButtonWidth(unsigned int auiWidth);
    virtual void SetButtonHeight(unsigned int auiHeight);
    virtual const char *GetButtonName(unsigned int auiIndex) {
        if (auiIndex < Buttons.QSize())
            return Buttons[auiIndex].pButtonName;
        return 0;
    }
    virtual unsigned int GetButtonValue(unsigned int auiIndex) {
        if (auiIndex < Buttons.QSize())
            return Buttons[auiIndex].uiCallbackValue;
        return 0xFFFFFFFF;
    }
    virtual void OnButtonBarCallback(const Scaleform::GFx::FunctionHandler::Params &arParams);
    void ShowButtons();
private:
    BSScaleformButtonBar *GetThis() { return this; }
public:
    static const unsigned int MaxNumButtonsC;
protected:
    static const char *DirectionMapping[0];
    BSTArray<IBSButtonBar::ButtonDefinition> Buttons;
    BSScaleformWidget ScaleformWidget;
    IBSButtonBar::BarDirection eBarDirection;
    unsigned int uiButtonWidth;
    unsigned int uiButtonHeight;
    void (*pfButtonPressed)(const IBSButtonBar::PressResult &);
    Scaleform::Ptr<BSScaleformButtonBar::GFx_FunctionHandler> spFunctionHandler;
};
