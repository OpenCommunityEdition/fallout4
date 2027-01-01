#pragma once
#include <memory>
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class BSGFxShaderFXTarget;
class IUIMessageData;
class UIMessage;

class CursorMenu : public GameMenuBase {
public:
    CursorMenu(const UIMessage &);
    virtual ~CursorMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
protected:
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData * apMessageData);
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCursor_mc;  // 0xe0
};
