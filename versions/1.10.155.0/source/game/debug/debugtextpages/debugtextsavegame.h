#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextSaveGame : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextSaveGame(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages();
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
