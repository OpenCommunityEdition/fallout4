#include "bsmenu/bsoverlaymenu.h"

BSOverlayMenu::~BSOverlayMenu() {}

void BSOverlayMenu::SetVisible(bool abVisible) {
    SetMenuCanBeVisible(abVisible);
}
