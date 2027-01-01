#pragma once
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class UIMessage;

extern char g_pVertibirdMenuNameA[];

class VertibirdMenu : public GameMenuBase {
public:
    VertibirdMenu(const UIMessage &);
    virtual ~VertibirdMenu();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void MapCodeObjectFunctions();
    static void OnBeginFastTravel();
    static void OnEndFastTravel();
};
