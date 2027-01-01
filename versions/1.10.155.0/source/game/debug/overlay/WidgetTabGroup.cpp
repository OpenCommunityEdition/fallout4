#include "bscore/bstarrayalg.h"
#include "bsmain/bstexturearray.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/interfacestrings.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/widgettabgroup.h"

WidgetTabGroup::WidgetTabGroup(const BSGUIWidget::Info &arInfo, BasicOverlay *apOverlay, const char **apTabNamesA, unsigned int auiTabCount)
    : TabButtons(auiTabCount), pParentOverlay(apOverlay), uiCurrentTab(0) {
    BSGUIWidget::Info widgetInfo(arInfo);
    for (unsigned int I = 0; I < auiTabCount; ++I)
        TabButtons.Add(apTabNamesA[I], I);

    unsigned int uibw = widgetInfo.Dimensions.x / TabButtons.QSize();
    widgetInfo.Dimensions.y = BasicOverlay::uiBUTTONH;
    pTabBar = static_cast<IBSButtonBar *>(apOverlay->AddWidget(InterfaceStrings::QButtonBarWidget(), widgetInfo));
    pTabBar->SetupButtons(TabButtons);
    pTabBar->SetPressCallback(&TabButtonCallback);
    pTabBar->SetButtonWidth(uibw);
}

WidgetTabGroup::~WidgetTabGroup() {
    for (unsigned int I = 0; I < pTabsA.QSize(); ++I)
        delete pTabsA[I];
}

void WidgetTabGroup::ShowCurrentTab() {
    for (unsigned int I = 0; I < pTabsA.QSize(); ++I)
        pTabsA[I]->ShowHide(QCurrentTabIndex() == I);
}

void WidgetTabGroup::ShowHideTabs(bool abTF) {
    for (unsigned int I = 0; I < pTabsA.QSize(); ++I)
        pTabsA[I]->ShowHide(abTF);
}

void WidgetTabGroup::TabButtonCallback(const IBSButtonBar::PressResult &arResult) {
    BasicOverlay *poverlay = static_cast<BasicOverlay *>(arResult.pOverlay);
    poverlay->SetCurrentTab(arResult.uiButtonIndex);
}

void WidgetTabGroup::ShowHide(bool abTF) {
    if (abTF) {
        pTabBar->SetVisible(true);
        ShowCurrentTab();
    } else {
        pTabBar->SetVisible(false);
        ShowHideTabs(false);
    }
}

void WidgetTabGroup::Update() {
    for (unsigned int I = 0; I < pTabsA.QSize(); ++I)
        pTabsA[I]->Update(I == uiCurrentTab);
}

void WidgetTabGroup::Tab::RemoveWidget(BSGUIWidget *apWidget) {
    unsigned int uiindex = Find(pWidgetA, apWidget);
    if (uiindex != 0xFFFFFFFF)
        pWidgetA.RemoveFast(uiindex, 1);
}
