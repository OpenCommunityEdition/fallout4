#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/ibsbuttonbar.h"

class IBSTextWidget;

namespace {

class BSContextOverlay : public BSGUIOverlay {
public:
    BSContextOverlay();
    virtual void Update();
    static void CategoryButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void PageButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void ExitButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void ZeroDisplayButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void CaptureButtonCallback(const IBSButtonBar::PressResult &arResult);
    static void DisplayCaptureButtonCallback(const IBSButtonBar::PressResult &arResult);
    void DisplayContextInfo(unsigned int auiIndex);
    void ToggleZeroDisplay(unsigned int auiIndex);
    void ToggleCaptureButton(unsigned int);
protected:
    void AddTextWidgetColumn();
    void RemoveTextWidgetColumn(unsigned int);
    void ClearText(unsigned int auiIndex);
    unsigned int GetColumnID(unsigned int auiIndex);
    void EndCapture(unsigned int auiIndex);
    void StartCapture(unsigned int auiIndex);
    void DisplayCapture(unsigned int auiIndex);
    unsigned int PrintTextWidget(unsigned int, unsigned int, unsigned __int64, unsigned __int64);
    static const unsigned int uiMaxTextWidgetColumns;
    static const unsigned int uiTextWidgetsPerColumn;
    static const unsigned int uiWidgetCountC;
    IBSTextWidget *pText[120];
    unsigned __int64 uiTotals[127][4];
    const unsigned int uiCategoryButtonWidth;
    const unsigned int uiContextOverlayPosX;
    const unsigned int uiContextOverlayPosY;
    const unsigned int uiTextWidgetHeightStep;
    const unsigned int uiTextWidgetWidth;
    const unsigned int uiScreenDepth;
    const unsigned int uiOptionButtonWidth;
    unsigned int uiMaxTextWidgetCount;
    unsigned int uiTextWidgetColumnCount;
    BSTPoint2<unsigned int> uipCursor;
    BSTArray<IBSButtonBar::ButtonDefinition> CategoryButtons;
    IBSButtonBar *pCategoryBar;
    BSTArray<IBSButtonBar::ButtonDefinition> PageButtons;
    IBSButtonBar *pPageBar[4];
    BSTArray<IBSButtonBar::ButtonDefinition> ExitButtons;
    IBSButtonBar *pExitBar[4];
    BSTArray<IBSButtonBar::ButtonDefinition> ZeroDisplayButtons;
    IBSButtonBar *pZeroDisplayBar[4];
    BSTArray<IBSButtonBar::ButtonDefinition> CaptureButtons;
    IBSButtonBar *pCaptureBar[4];
    BSTArray<IBSButtonBar::ButtonDefinition> DisplayCaptureButtons;
    IBSButtonBar *pDisplayCaptureBar[4];
    IBSTextWidget *pCategoryName[4];
    __int64 iCaptureTotals[127][4];
    unsigned int uiCategory[4];
    unsigned int uiContextStart[4];
    bool bDisplayZero[4];
    bool bDisplayingTotal[4];
    bool bDisplayCapture[4];
    unsigned __int64 uiBudgetTotals[20];
};

}  // namespace
