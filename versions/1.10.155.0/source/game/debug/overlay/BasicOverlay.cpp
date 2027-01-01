#include "bscore/bstpoint2.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/bsoverlaymanager.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/debug/overlay/basicoverlay.h"
#include "shared/havok/hitcaster.h"

namespace BSOverlayInput { const BSFixedString &Close(); }
namespace BSOverlayInput { const BSFixedString &ToggleMinimize(); }
namespace BSOverlayInput { const BSFixedString &ToggleMove(); }
const unsigned int BasicOverlay::uiBUTTONH = 20;
const unsigned int BasicOverlay::uiTITLEBARBUTTONW = 20;
const unsigned int BasicOverlay::uiMINHEIGHT = 20;
const unsigned int BasicOverlay::uiFONTSIZE = 10;

BasicOverlay::BasicOverlay(const BasicOverlay::CInfo &arInfo)
    : BSGUIOverlay(arInfo.Name.QString()), ControlButtons(3), OldPos(0, 0), uiIndex(0), Size(arInfo.Dimensions), bMinimized(arInfo.bMinimized), bMove(false) {
    SetInfo(arInfo);

    ControlButtons.Add("M", uiIndex++);
    ControlButtons.Add("_", uiIndex++);
    ControlButtons.Add("X", uiIndex++);

    const unsigned int w = ControlButtons.QSize() * uiTITLEBARBUTTONW;
    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(Size.x - w, 0), BSTPoint2<unsigned int>(w, uiBUTTONH));
    pControlBar = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pControlBar->SetupButtons(ControlButtons);
    pControlBar->SetPressCallback(&ControlButtonCallback);
    pControlBar->SetButtonWidth(uiTITLEBARBUTTONW);
}

BasicOverlay::~BasicOverlay() {
}

void BasicOverlay::Update() {
    if (QShown())
        DoMove();
}

BSTPoint2<unsigned int> BasicOverlay::GetCursorPos() {
    BSTPoint2<unsigned int> pos;
    MenuCursor &rcursor = MenuCursor::QInstance();
    pos.x = rcursor.QCursorX();
    pos.y = rcursor.QCursorY();
    return pos;
}

void BasicOverlay::DoMove() {
    if (bMove) {
        BSTPoint2<unsigned int> newPos = GetCursorPos() - OldPos;
        if (newPos != QInfo().Position)
            SetPosition(newPos);
    }
}

void BasicOverlay::ToggleMove() {
    bMove = !bMove;
    if (bMove)
        OldPos = GetCursorPos() - QInfo().Position;
}

void BasicOverlay::ProcessInput(const BSFixedString &arEvent) {
    if (BSOverlayInput::ToggleMinimize() == arEvent)
        ToggleMinimize();
    else if (BSOverlayInput::ToggleMove() == arEvent)
        ToggleMove();
    else if (BSOverlayInput::Close() == arEvent)
        DoClose();
}

void BasicOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = Size;
    if (bMinimized)
        arSize[1] = uiMINHEIGHT;
}

void BasicOverlay::DoClose() {
    BSTSmartPointer<BSGUIOverlay> pthisSmartPtr(this);
    BSOverlayManager::QInstance().RemoveOverlay(pthisSmartPtr);
}

void BasicOverlay::SetSize() {
    BSTPoint2<unsigned int> newSize;
    CalcDimensions(newSize);
    SetDimensions(newSize);
    ShowHide();
}

void BasicOverlay::DoSetDimensions() {
    BSTPoint2<unsigned int> barPosition(Size.x - ControlButtons.QSize() * uiTITLEBARBUTTONW, 0);
    pControlBar->SetPosition(barPosition);
}

bool BasicOverlay::ToggleMinimize() {
    bMinimized = !bMinimized;
    SetSize();
    return bMinimized;
}

void BasicOverlay::ControlButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BasicOverlay *poverlay = static_cast<BasicOverlay *>(arResult.pOverlay);
    switch (arResult.uiButtonIndex) {
    case 0:
        poverlay->ToggleMove();
        break;
    case 1:
        poverlay->ToggleMinimize();
        break;
    case 2:
        poverlay->DoClose();
        break;
    }
}
