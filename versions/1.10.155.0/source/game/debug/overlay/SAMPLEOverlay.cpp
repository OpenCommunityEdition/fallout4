#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/sampleoverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"

extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
const unsigned int SAMPLEOverlay::uiREGWIDTH = 300;
const unsigned int SAMPLEOverlay::uiREGHEIGHT = 300;
const unsigned int SAMPLEOverlay::uiLEFTX = 30;

const BSFixedString SAMPLEOverlay::NameS("SAMPLE");

SettingT<DPageSettingCollection> SAMPLEOverlay::iStartPosX("iX:SAMPLE", -1);

SettingT<DPageSettingCollection> SAMPLEOverlay::iStartPosY("iY:SAMPLE", 30);

SettingT<DPageSettingCollection> SAMPLEOverlay::bMinimizedINI("bMinimized:SAMPLE", true);

BasicOverlay::CInfo SAMPLEOverlay::CreateInfo(SAMPLEOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<SAMPLEOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerSAMPLEOverlay(SAMPLEOverlay::NameS);

SAMPLEOverlay::SAMPLEOverlay() : BasicOverlay(CreateInfo) {
    if (iStartPosX.Int() > static_cast<int>(BSGraphics::gState.uiBackBufferWidth) || iStartPosX.Int() < 0)
        iStartPosX.IntR() = BSGraphics::gState.uiBackBufferWidth - uiREGWIDTH - uiLEFTX;

    BSTPoint2<unsigned int> newPos(iStartPosX.Int(), iStartPosY.Int());
    SetPosition(newPos);
    SetMinimized(bMinimizedINI.Bool());

    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(2, 0), BSTPoint2<unsigned int>(60, uiBUTTONH));
    IBSTextWidget *psample = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    psample->SetText("Sample text widget", false);

    SetSize();
}

SAMPLEOverlay::~SAMPLEOverlay() {
}

void SAMPLEOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void SAMPLEOverlay::ShowHide() {
    bMinimizedINI.BoolR() = QMinimized();
}

void SAMPLEOverlay::Update() {
    BasicOverlay::Update();
}
