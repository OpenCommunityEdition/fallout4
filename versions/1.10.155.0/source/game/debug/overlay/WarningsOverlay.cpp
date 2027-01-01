#include "bscore/bscoremessage.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/ai/actor.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/listbox.h"
#include "game/debug/overlay/warningsoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"

namespace WarningsHandler { extern char pDisplayedWarnings[4096]; }
namespace BSCoreMessage { void RegisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
namespace BSCoreMessage { void UnregisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &Y(); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
extern const char *pNameA[4];
namespace WarningsHandler { extern bool bHasChanged; }
namespace WarningsHandler { extern char pDisplayedWarnings[4096]; }
namespace WarningsHandler { extern unsigned int uiCurrentPos; }
namespace WarningsHandler { extern unsigned int uiTotalWarnings; }
namespace BSCoreMessage { void RegisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
namespace BSCoreMessage { void UnregisterSink(BSTEventSink<BSCoreMessage::Event> *apSink); }
namespace BSOverlayInput { const BSFixedString &B(); }
namespace BSOverlayInput { const BSFixedString &Down(); }
namespace BSOverlayInput { const BSFixedString &PageDown(); }
namespace BSOverlayInput { const BSFixedString &PageUp(); }
namespace BSOverlayInput { const BSFixedString &Up(); }
namespace BSOverlayInput { const BSFixedString &Y(); }
const unsigned int WarningsOverlay::uiMAXDISPLAYTEXTURES = 24;
const unsigned int WarningsOverlay::uiNUMPAGES = 2;
const unsigned int WarningsOverlay::uiREGWIDTH = 550;
const unsigned int WarningsOverlay::uiEXPWIDTH = 800;
const unsigned int WarningsOverlay::uiREGHEIGHT = 410;
const unsigned int WarningsOverlay::uiMINHEIGHT = 35;
const unsigned int WarningsOverlay::uiLEFTX = 2;
const unsigned int WarningsOverlay::uiPADDING = 4;
unsigned int WarningsOverlay::uiColWidthA = 370;
const char *WarningsOverlay::pNameA = "Warnings";

namespace WarningsHandler {

const unsigned int uiMAXWARNINGS = 200;
const unsigned int uiMAXLINES = 20;

bool bHasChanged = true;
WarningsSink WarningSinkInstance;
char pDisplayedWarnings[4096];
unsigned int uiTotalWarnings = 0;
unsigned int uiCurrentPos = 0;
unsigned int uiLatestPos = 0;
BSTArray<BSString> WarningSet;
BSTArray<unsigned int> LinesPerWarning;

void AddString(const char *stringAdded);
void UpdateText(unsigned int auiStartIndex, unsigned int auiTotalArraySize);

void AddTotalWarnings() {
    ++uiTotalWarnings;
}

BSEventNotifyControl WarningsSink::ProcessEvent(const BSCoreMessage::Event &arEvent, BSTEventSource<BSCoreMessage::Event> *) {
    switch (arEvent.QType()) {
    case BSCoreMessage::MET_WARNING:
        AddString(arEvent.QMessage());
        break;
    }
    return Continue;
}

void InitWarningsOverlaySink() {
    BSCoreMessage::RegisterSink(&WarningSinkInstance);
}

void ShutdownWarningsOverlaySink() {
    BSCoreMessage::UnregisterSink(&WarningSinkInstance);
}

}  // namespace WarningsHandler

bool WarningsOverlay::QExtraVisible() {
    return bExtraVisible.Bool();
}

unsigned int WarningsOverlay::GetCurrentPosition() {
    return WarningsHandler::uiCurrentPos;
}

SettingT<DPageSettingCollection> WarningsOverlay::iStartPosX("iX:WARNINGS", 30);

SettingT<DPageSettingCollection> WarningsOverlay::iStartPosY("iY:WARNINGS", 30);

SettingT<DPageSettingCollection> WarningsOverlay::bMinimizedINI("bMinimized:WARNINGS", true);

SettingT<DPageSettingCollection> WarningsOverlay::bExtraVisible("bExtraVisible:WARNINGS", false);

const BSFixedString WarningsOverlay::NameS("Warnings");

BasicOverlay::CInfo WarningsOverlay::CreateInfo(WarningsOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<WarningsOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerTexturesOverlay(WarningsOverlay::NameS);

WarningsOverlay::WarningsOverlay() : BasicOverlay(CreateInfo) {
    unsigned int x = uiLEFTX;
    unsigned int y = 0;
    unsigned int w = 160;
    unsigned int h = uiBUTTONH;

    BSTPoint2<unsigned int> newPos(iStartPosX.Int(), iStartPosY.Int());
    SetPosition(newPos);
    SetMinimized(bMinimizedINI.Bool());

    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(x, y), BSTPoint2<unsigned int>(w, h));
    pTotalWarnings = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    char ttext[32];
    BSsprintf(ttext, sizeof(ttext), "Total Warnings: %u", WarningsHandler::uiTotalWarnings);
    pTotalWarnings->SetText(ttext, false);
    pTotalWarnings->SetFontSize(uiFONTSIZE);

    y = h * 2;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, h);
    pWarningList = new ListBox(this);

    ListBox::ColumnInfo ci(this, widgetInfo.Position, widgetInfo.Dimensions);
    ci.uiFontSize = 10;
    ci.Position = BSTPoint2<unsigned int>(x, y);
    ci.Dimensions = BSTPoint2<unsigned int>(uiREGWIDTH - 4, 320);
    ci.pName = pNameA;
    ci.Callback = nullptr;
    pWarningList->Add(ci);

    y += 320;
    x = QSize().x - w;
    widgetInfo.Position = BSTPoint2<unsigned int>(x, y);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(w, uiBUTTONH);
    SelectionButtons.Add("^", uiIndex++);
    SelectionButtons.Add("v", uiIndex++);
    SelectionButtons.Add("PgUp", uiIndex++);
    SelectionButtons.Add("PgDn", uiIndex++);
    unsigned int bw = w / SelectionButtons.QSize();
    pSelectionBar = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pSelectionBar->SetupButtons(SelectionButtons);
    pSelectionBar->SetPressCallback(&SelectionButtonCallback);
    pSelectionBar->SetButtonWidth(bw);

    SetSize();

    unsigned int uiWarningSetSize = WarningsHandler::WarningSet.QSize();
    if (uiWarningSetSize > 0)
        WarningsHandler::UpdateText(WarningsHandler::uiCurrentPos, uiWarningSetSize);
}

WarningsOverlay::~WarningsOverlay() {
}

void WarningsOverlay::SetTotalWarnings(IBSTextWidget *apDest) {
    char totalwarningsstring[40];
    BSsprintf(totalwarningsstring, sizeof(totalwarningsstring), "Total Warnings: %u", WarningsHandler::uiTotalWarnings);
    apDest->SetText(totalwarningsstring, false);
}

void WarningsOverlay::Update() {
    BasicOverlay::Update();
    if (QShown()) {
        bool bminimized = QMinimized();
        SetTotalWarnings(pTotalWarnings);
        if (!bminimized && WarningsHandler::bHasChanged) {
            pWarningList->SetText(0, WarningsHandler::pDisplayedWarnings);
            WarningsHandler::bHasChanged = false;
        }
    }
}

void WarningsOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void WarningsOverlay::ProcessInput(const BSFixedString &arEvent) {
    int iNewPosition = WarningsHandler::uiCurrentPos;
    if (BSOverlayInput::PageUp() == arEvent || BSOverlayInput::Y() == arEvent) {
        iNewPosition -= 20;
        ChangeSelection(iNewPosition);
    } else if (BSOverlayInput::PageDown() == arEvent || BSOverlayInput::B() == arEvent) {
        iNewPosition += 20;
        ChangeSelection(iNewPosition);
    } else if (BSOverlayInput::Up() == arEvent) {
        --iNewPosition;
        ChangeSelection(iNewPosition);
    } else if (BSOverlayInput::Down() == arEvent) {
        ++iNewPosition;
        ChangeSelection(iNewPosition);
    } else {
        BasicOverlay::ProcessInput(arEvent);
    }
}

void WarningsOverlay::CalcDimensions(BSTPoint2<unsigned int> &arSize) {
    arSize = QSize();
    if (QMinimized())
        arSize[1] = uiMINHEIGHT;
    else if (bExtraVisible.Bool())
        arSize[0] = uiEXPWIDTH;
}

void WarningsOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    pSelectionBar->SetVisible(!bmin);
    pWarningList->ShowHide(!bmin);
}

void WarningsOverlay::SelectionButtonCallback(const IBSButtonBar::PressResult &arResult) {
    WarningsOverlay *poverlay = static_cast<WarningsOverlay *>(arResult.pOverlay);
    int iNewPosition = WarningsHandler::uiCurrentPos;
    switch (arResult.uiButtonIndex) {
    case 0:
        --iNewPosition;
        poverlay->ChangeSelection(iNewPosition);
        break;
    case 1:
        ++iNewPosition;
        poverlay->ChangeSelection(iNewPosition);
        break;
    case 2:
        iNewPosition -= 20;
        poverlay->ChangeSelection(iNewPosition);
        break;
    case 3:
        iNewPosition += 20;
        poverlay->ChangeSelection(iNewPosition);
        break;
    }
}
