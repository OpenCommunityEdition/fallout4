#include "bsmain/xinisetting.h"
#include "game/interface/menus/creditsmenu.h"

SettingT<INISettingCollection> sCreditsFile("sCreditsFile:Interface", "Interface/Credits.txt");

void CreditsMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("requestCredits", 0);
    MapCodeMethodToASFunction("getScrollSpeed", 1);
    MapCodeMethodToASFunction("closeMenu", 2);
}
