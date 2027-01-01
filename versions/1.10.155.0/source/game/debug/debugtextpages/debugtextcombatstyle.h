#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextCombatStyle : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextCombatStyle(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
