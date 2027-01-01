#pragma once
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class UIMessage;

extern char g_pVignetteMenuNameA[];

class VignetteMenu : public GameMenuBase {
public:
    VignetteMenu(const UIMessage &);
    virtual ~VignetteMenu();
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &arParams);
    bool bClosing;
};
