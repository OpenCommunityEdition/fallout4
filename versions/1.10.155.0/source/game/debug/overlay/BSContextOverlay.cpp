#include "bsmenu/bsguioverlay.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/bscontextoverlay.local.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\BSContextOverlay.cpp"

namespace {

const unsigned int BSContextOverlay::uiMaxTextWidgetColumns = 4;
const unsigned int BSContextOverlay::uiTextWidgetsPerColumn = 30;
const unsigned int BSContextOverlay::uiWidgetCountC = 120;

static AutoRegisterCreator<BSContextOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerContextOverlay(BSFixedString("BSContextOverlay"));

void BSContextOverlay::CategoryButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BSContextOverlay *poverlay = static_cast<BSContextOverlay *>(arResult.pOverlay);
    if (poverlay->uiTextWidgetColumnCount < uiMaxTextWidgetColumns) {
        poverlay->uiCategory[poverlay->uiTextWidgetColumnCount] = arResult.pButtonBar->GetButtonValue(arResult.uiButtonIndex);
        poverlay->AddTextWidgetColumn();
    }
}

void BSContextOverlay::ExitButtonCallback(const IBSButtonBar::PressResult &arResult) {
    static_cast<BSContextOverlay *>(arResult.pOverlay)->RemoveTextWidgetColumn(arResult.uiCallbackValue);
}

void BSContextOverlay::ZeroDisplayButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BSContextOverlay *poverlay = static_cast<BSContextOverlay *>(arResult.pOverlay);
    unsigned int uicolumnNumber = arResult.uiCallbackValue;
    poverlay->ToggleZeroDisplay(uicolumnNumber);
    poverlay->ClearText(uicolumnNumber);
}

void BSContextOverlay::CaptureButtonCallback(const IBSButtonBar::PressResult &arResult) {
    unsigned int uicolumnNumber = arResult.uiCallbackValue / 2;
    static_cast<BSContextOverlay *>(arResult.pOverlay)->ToggleCaptureButton(uicolumnNumber);
}

void BSContextOverlay::DisplayCaptureButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BSContextOverlay *poverlay = static_cast<BSContextOverlay *>(arResult.pOverlay);
    poverlay->DisplayCapture(arResult.uiCallbackValue);
}

void BSContextOverlay::ToggleZeroDisplay(unsigned int auiIndex) {
    bDisplayZero[auiIndex] = !bDisplayZero[auiIndex];
    uiContextStart[auiIndex] = 0;
    bDisplayingTotal[auiIndex] = false;
}

void BSContextOverlay::StartCapture(unsigned int auiIndex) {
    for (unsigned int i = 0; i < 127; ++i)
        iCaptureTotals[i][auiIndex] = uiTotals[i][auiIndex];
}

// What was added since the start.
void BSContextOverlay::EndCapture(unsigned int auiIndex) {
    for (unsigned int i = 0; i < 127; ++i)
        iCaptureTotals[i][auiIndex] = uiTotals[i][auiIndex] - iCaptureTotals[i][auiIndex];
}

void BSContextOverlay::DisplayCapture(unsigned int auiIndex) {
    bDisplayCapture[auiIndex] = !bDisplayCapture[auiIndex];
}

void BSContextOverlay::ClearText(unsigned int auiIndex) {
    unsigned int uitextIndex = auiIndex * uiMaxTextWidgetCount;
    for (unsigned int i = 0; i < uiMaxTextWidgetCount; ++i, ++uitextIndex) {
        if (pText[uitextIndex])
            pText[uitextIndex]->SetText("", false);
    }
}

unsigned int BSContextOverlay::GetColumnID(unsigned int auiIndex) {
    return auiIndex / 2;
}

}  // namespace
