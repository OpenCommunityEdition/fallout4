#include "bscore/bsassert.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/vdboverlay.local.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/visualize/hkprocessfactory.h"

namespace bhkVisualDebugger { void ToggleLocalProcess(int); }
extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
namespace bhkVisualDebugger { void ToggleLocalProcess(int); }
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\VDBOverlay.cpp"
const unsigned int VDBOverlay::uiREGWIDTH = 210;
const unsigned int VDBOverlay::uiREGHEIGHT = 300;
const unsigned int VDBOverlay::uiLEFTX = 30;

void VDBOverlay::ButtonPressCallback(const IBSButtonBar::PressResult &arPressResult) {
    bhkVisualDebugger::ToggleLocalProcess(arPressResult.uiCallbackValue);
}

const BSFixedString VDBOverlay::NameS("VDB");

SettingT<DPageSettingCollection> VDBOverlay::iStartPosX("iX:VDB", -1);

SettingT<DPageSettingCollection> VDBOverlay::iStartPosY("iY:VDB", 30);

SettingT<DPageSettingCollection> VDBOverlay::bMinimizedINI("bMinimized:VDB", true);

BasicOverlay::CInfo VDBOverlay::CreateInfo(VDBOverlay::NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<VDBOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerVDBOverlay(VDBOverlay::NameS);

VDBOverlay::VDBOverlay() : BasicOverlay(CreateInfo), pButtons(nullptr), pTextLabel(nullptr) {
    if (iStartPosX.Int() > static_cast<int>(BSGraphics::gState.uiBackBufferWidth) || iStartPosX.Int() < 0)
        iStartPosX.IntR() = BSGraphics::gState.uiBackBufferWidth - uiREGWIDTH - uiLEFTX;

    BSTPoint2<unsigned int> newPos(iStartPosX.Int(), iStartPosY.Int());
    SetPosition(newPos);
    SetMinimized(bMinimizedINI.Bool());

    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>(2, 0), BSTPoint2<unsigned int>(70, uiBUTTONH));
    pTextLabel = static_cast<IBSTextWidget *>(AddWidget(InterfaceStrings::QTextWidget(), widgetInfo));
    BSASSERT(104, pTextLabel, "Add widget returned a null instance!");
    if (pTextLabel) {
        pTextLabel->SetFontSize(14);
        pTextLabel->SetText("VDB Viewers", false);
    }

    widgetInfo.Position = BSTPoint2<unsigned int>(0, 20);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(100, 100);
    pButtons = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    BSASSERT(114, pButtons, "Add widget returned a null instance!");
    if (pButtons) {
        pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
        pButtons->SetButtonWidth(210);
    }

    SetSize();
}

VDBOverlay::~VDBOverlay() {
}

void VDBOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void VDBOverlay::ShowHide() {
    bool bmin = QMinimized();
    bMinimizedINI.BoolR() = bmin;
    if (pButtons)
        pButtons->SetVisible(!bmin);
}
