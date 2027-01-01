#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextTrees : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextTrees(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages() { return 2; }
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
protected:
    void RenderTreesSystemInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderSelectedTreesReferenceInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
