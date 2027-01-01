#include "bsdevices/usereventdefines.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/vignettemenu.h"
#include "scaleform/gfx/gfx_player.h"

namespace InterfaceStrings { const BSFixedString &QVignetteMenu(); }

VignetteMenu::VignetteMenu(const UIMessage &) : bClosing(false) {
    SetFlag(0x800);
    eInputContext = UserEvents::ICI_NONE;
    ucDepthPriority = 3;
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, "VignetteMenu", "root1.VignetteClipInstance",
        Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
}

VignetteMenu::~VignetteMenu() {}

void VignetteMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("OnAnimateOutComplete", 0);
}

void VignetteMenu::Call(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (!arParams.pUserData)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_HIDE);
}
