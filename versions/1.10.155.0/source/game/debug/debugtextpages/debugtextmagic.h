#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextMagic : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextMagic(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
    virtual int GetNumSubPages();
private:
    void RenderMain(IDebugText *apDebugText);
    void RenderInventory(IDebugText *apDebugText);
    void RenderEffects(IDebugText *apDebugText);
    void RenderPreloadedMagicItems(IDebugText *apDebugText);
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
