#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/idebugtextpage.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class IDebugText;

class DebugTextWater : public IDebugTextPage {
public:
    DECLARE_DEBUG_TEXT_PAGE()

    DebugTextWater(TESObjectREFR *apSelectedReference);
    virtual int GetNumSubPages() { return 8; }
    virtual void RenderPage(IDebugText *apDebugText, int aiSubPage);
protected:
    void RenderWaterSystemInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderWaterMaterialInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderWaterReflectionInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderWaterNormalsInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderWaterDisplacementsInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderWaterLODInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderSelectedWaterReferenceInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
    void RenderSelectedWaterReferenceTypeInfo(IDebugText *, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY);
private:
    BSPointerHandle<TESObjectREFR> hSelectedRefHandle;
};
