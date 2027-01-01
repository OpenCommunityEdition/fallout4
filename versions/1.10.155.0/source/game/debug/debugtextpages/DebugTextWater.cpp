#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/debugtextwater.h"
#include "game/debug/debugtextpages/debugtextwater.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextWater, "Water")

DebugTextWater::DebugTextWater(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextWater::RenderWaterMaterialInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "WATER MATERIAL INFO");
}

void DebugTextWater::RenderWaterDisplacementsInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "WATER DISPLACEMENT INFO");
}

void DebugTextWater::RenderWaterLODInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "WATER LOD INFO");
}
