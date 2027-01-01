#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibsgraphwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/consoletogglesoverlay.local.h"
#include "game/interface/menus/console.h"

ConsoleTogglesOverlay::ConsoleToggleDef ConsoleTogglesOverlay::ConsoleToggleList[] = {
    {false, "FLY CAM", "tfc", nullptr},
    {false, "NO CLIP", "tcl", nullptr},
    {false, "GOD MODE", "tgm", nullptr},
    {false, "KILL ALL", "kah", nullptr},
    {false, "SLOW MOTION", "sgtm 0.25", nullptr},
    {false, "RESET SPEED", "sgtm 1", nullptr},
    {false, "FAST FORWARD", "sgtm 2", nullptr},
    {false, "PAUSE", "tgp", nullptr},
    {false, "SHADOWS", "slp sh", nullptr},
    {false, "LIGHT VOLUME", "slb", "slb clear"},
    {false, "TRANSIT RAIN", "sw TestCommonwealthMarshRain", nullptr},
    {false, "FORCE RAIN", "fw TestCommonwealthMarshRain; SetForceWetness 1.0", nullptr},
    {false, "TRANSIT PLEASANT", "sw Defaultweather", nullptr},
    {false, "FORCE PLEASANT", "fw DefaultWeather; SetForceWetness 0.0", nullptr},
};

void ConsoleTogglesOverlay::ButtonPressCallback(const IBSButtonBar::PressResult &arPressResult) {
    ConsoleToggleDef &ctd = ConsoleToggleList[arPressResult.uiCallbackValue];
    if (ctd.sCommand1) {
        Console::ExecuteCommand(ctd.bSet ? ctd.sCommand1 : ctd.sCommand0);
        ctd.bSet = !ctd.bSet;
    } else {
        Console::ExecuteCommand(ctd.sCommand0);
    }
}

ConsoleTogglesOverlay::ConsoleTogglesOverlay() : BasicOverlay(CreateInfo) {
    SetMinimized(false);
    SetShowInstanceName(true);
    SetSize();

    const unsigned int uiscreenWidth = BSGraphics::gState.uiBackBufferWidth;
    const unsigned int uiscreenHeight = BSGraphics::gState.uiBackBufferHeight;
    BSGUIWidget::Info widgetInfo(BSTPoint2<unsigned int>::ZERO, BSTPoint2<unsigned int>(uiscreenWidth, uiscreenHeight));
    pGraph = static_cast<IBSGraphWidget *>(AddWidget(InterfaceStrings::QGraphWidget(), widgetInfo));
    pGraph->SetShowLabels(false, false);
    pGraph->SetDrawBackground(false, false, false);
    pGraph->SetExtents(uiscreenWidth * 0.5f, uiscreenWidth * -0.5f, 1.0f, uiscreenHeight * 0.5f, uiscreenHeight * -0.5f, 1.0f);

    widgetInfo.Position = BSTPoint2<unsigned int>(0, 20);
    widgetInfo.Dimensions = BSTPoint2<unsigned int>(100, 100);
    pButtons = static_cast<IBSButtonBar *>(AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pButtons->SetDirection(IBSButtonBar::DIRECTION_VERTICAL);
    pButtons->SetButtonWidth(100);
    pButtons->SetButtonHeight(20);

    ButtonDefinitions.SetSize(ARRAYSIZE(ConsoleToggleList));
    for (unsigned int i = 0; i < ARRAYSIZE(ConsoleToggleList); ++i)
        ButtonDefinitions[i] = IBSButtonBar::ButtonDefinition(ConsoleToggleList[i].sDescription, i);
    pButtons->SetupButtons(ButtonDefinitions);
    pButtons->SetPressCallback(&ButtonPressCallback);
}

ConsoleTogglesOverlay::~ConsoleTogglesOverlay() {
}

void ConsoleTogglesOverlay::Update() {
    BasicOverlay::Update();
}

const BSFixedString ConsoleTogglesOverlay::NameS("ConsoleToggles");

BasicOverlay::CInfo ConsoleTogglesOverlay::CreateInfo(ConsoleTogglesOverlay::NameS,
    BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(200, 20));

AutoRegisterCreator<ConsoleTogglesOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerConsoleTogglesOverlay(ConsoleTogglesOverlay::NameS);
