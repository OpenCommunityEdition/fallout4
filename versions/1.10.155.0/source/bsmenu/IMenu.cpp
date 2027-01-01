#include "bsmenu/imenu.h"

void IMenu::SetPassesTopMenuTest(bool abPassesTopMenuTest) {
    if (bPassesTopMenuTest != abPassesTopMenuTest) {
        bPassesTopMenuTest = abPassesTopMenuTest;
        OnMenuDisplayStateChanged();
    }
}
