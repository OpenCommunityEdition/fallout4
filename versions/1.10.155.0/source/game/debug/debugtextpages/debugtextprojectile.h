#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextProjectile : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextProjectile(TESObjectREFR *apSelectedReference);
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
    virtual int GetNumSubPages();
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
