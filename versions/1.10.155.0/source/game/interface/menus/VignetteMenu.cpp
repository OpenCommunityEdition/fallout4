#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/vignettemenu.h"
#include "scaleform/gfx/gfx_player.h"

namespace InterfaceStrings { const BSFixedString &QVignetteMenu(); }

VignetteMenu::~VignetteMenu() {}

void VignetteMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("OnAnimateOutComplete", 0);
}

void VignetteMenu::Call(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (!arParams.pUserData)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_HIDE);
}
