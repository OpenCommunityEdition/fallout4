#pragma once
#include <memory>
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class BSGFxShaderFXTarget;
class IUIMessageData;
class UIMessage;

extern char g_pCursorMenuNameA[];

class CursorMenu : public GameMenuBase {
public:
    CursorMenu(const UIMessage &);
    virtual ~CursorMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
protected:
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData *apMessageData);
    std::unique_ptr<BSGFxShaderFXTarget> pCursor_mc;
};
