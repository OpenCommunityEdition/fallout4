#pragma once
#include <memory>
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxShaderFXTarget;
class UIMessage;

class CreditsMenu : public GameMenuBase {
public:
    CreditsMenu(const UIMessage &);
    virtual ~CreditsMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    void SendCreditsText(const char * strCreditsFile);
    void SendTextColor();
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCreditsContainer;  // 0xe0
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBackground;  // 0xe8
};
