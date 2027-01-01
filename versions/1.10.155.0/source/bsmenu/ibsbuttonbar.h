#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/bsguiwidget.h"
#include "scaleform/gfx/gfx_player.h"

class BSGUIOverlay;

// A row or column of buttons of a debug overlay. Only the beta has them.
class IBSButtonBar : public BSGUIWidget {
public:
    struct PressResult {
        PressResult(BSGUIOverlay *apOverlay, IBSButtonBar *apBar, unsigned int auiButtonIndex, unsigned int auiCallbackValue) :
            pOverlay(apOverlay), pButtonBar(apBar), uiButtonIndex(auiButtonIndex), uiCallbackValue(auiCallbackValue) {}

        BSGUIOverlay *pOverlay;
        IBSButtonBar *pButtonBar;
        unsigned int uiButtonIndex;
        unsigned int uiCallbackValue;
    };

    struct ButtonDefinition {
        ButtonDefinition(const char *apButtonName, unsigned int auiCallbackValue) :
            pButtonName(apButtonName), uiCallbackValue(auiCallbackValue) {}
        ButtonDefinition() : pButtonName(0), uiCallbackValue(0) {}

        const char *pButtonName;
        unsigned int uiCallbackValue;
    };

    enum BarDirection {
        DIRECTION_HORIZONTAL,
        DIRECTION_VERTICAL
    };

    typedef void (*PressCallback)(const PressResult &);

    virtual void SetPressCallback(PressCallback) = 0;
    virtual void SetupButtons(const BSTArray<ButtonDefinition, BSTArrayHeapAllocator> &) = 0;
    virtual void ClearButtons() = 0;
    virtual void SetDirection(BarDirection) = 0;
    virtual void SetButtonWidth(unsigned int) = 0;
    virtual void SetButtonHeight(unsigned int) = 0;
    virtual const char *GetButtonName(unsigned int) = 0;
    virtual unsigned int GetButtonValue(unsigned int) = 0;
    virtual void OnButtonBarCallback(const Scaleform::GFx::FunctionHandler::Params &) = 0;
    virtual ~IBSButtonBar() {}
};
