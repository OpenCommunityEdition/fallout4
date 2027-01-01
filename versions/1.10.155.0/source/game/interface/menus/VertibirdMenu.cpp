#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/vertibirdmenu.h"

namespace InterfaceStrings { const BSFixedString &QVertibirdMenu(); }

VertibirdMenu::~VertibirdMenu() {}

void VertibirdMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("Land", 0);
}

void VertibirdMenu::OnBeginFastTravel() {
    if (!UI::QInstance().GetMenuOpen(InterfaceStrings::QVertibirdMenu()))
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QVertibirdMenu(), UIMT_SHOW);
}

void VertibirdMenu::OnEndFastTravel() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QVertibirdMenu(), UIMT_HIDE);
}
