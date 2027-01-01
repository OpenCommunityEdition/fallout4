#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/sitwaitmenu.h"

namespace InterfaceStrings { const BSFixedString &QSitWaitMenu(); }

void SitWaitMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("StartWaiting", 0);
}

void SitWaitMenu::OnExitFurniture() {
    if (hFurnitureRef != BSUntypedPointerHandle<21, 5>::hNull) {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QSitWaitMenu(), UIMT_HIDE);
        hFurnitureRef = BSUntypedPointerHandle<21, 5>::hNull;
    }
}

UI_MESSAGE_RESULTS SitWaitMenu::ProcessMessage(UIMessage &arMessage) {
    if (arMessage.QType() != UIMT_UPDATE) {
        if (QMenuCanBeVisible())
            return IMenu::ProcessMessage(arMessage);
        return UIMR_PASS_ON;
    }
    if (arMessage.QMenu() == InterfaceStrings::QSitWaitMenu()) {
        bool bMenuCanBeVisible2 = QMenuCanBeVisible();
        UpdateSitWaitVisibility();
        if (bMenuCanBeVisible2 != QMenuCanBeVisible()) {
            ControlMap::QInstance().SetInputContext(UserEvents::ICI_SITWAIT, QMenuCanBeVisible());
            eInputContext = QMenuCanBeVisible() ? UserEvents::ICI_SITWAIT : UserEvents::ICI_NONE;
        }
    }
    return UIMR_PASS_ON;
}

void SitWaitMenu::OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest) {
    IMenu::OnMenuStackChanged(arTopMenuName, abPassesTopMenuTest);
    bool bMenuCanBeVisible2 = QMenuCanBeVisible();
    UpdateSitWaitVisibility();
    if (bMenuCanBeVisible2 != QMenuCanBeVisible()) {
        ControlMap::QInstance().SetInputContext(UserEvents::ICI_SITWAIT, QMenuCanBeVisible());
        eInputContext = QMenuCanBeVisible() ? UserEvents::ICI_SITWAIT : UserEvents::ICI_NONE;
    }
}

void SitWaitMenu::UpdateSitWaitVisibilityAndInputContext() {
    bool bMenuCanBeVisible2 = QMenuCanBeVisible();
    UpdateSitWaitVisibility();
    if (bMenuCanBeVisible2 != QMenuCanBeVisible()) {
        ControlMap::QInstance().SetInputContext(UserEvents::ICI_SITWAIT, QMenuCanBeVisible());
        eInputContext = QMenuCanBeVisible() ? UserEvents::ICI_SITWAIT : UserEvents::ICI_NONE;
    }
}
