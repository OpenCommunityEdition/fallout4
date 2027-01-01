#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class BSShaderAccumulator;
class IDebugText;

class DebugTextRenderer : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    enum SUB_PAGES_RENDERER {
        SUB_PAGE_RENDERER_TOTAL,
        SUB_PAGE_RENDERER_MAIN,
        SUB_PAGE_RENDERER_MAINDEPTH,
        SUB_PAGE_RENDERER_DEFERREDSHADOWMASK,
        SUB_PAGE_RENDERER_1STPERSON,
        SUB_PAGE_RENDERER_1STPERSONDEPTH,
        SUB_PAGE_RENDERER_SHADOWS,
        SUB_PAGE_RENDERER_COUNT,
    };
    DebugTextRenderer(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages() { return SUB_PAGE_RENDERER_COUNT; }
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
private:
    BSShaderAccumulator *GetAccumForPage(unsigned int auiIndex);
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
