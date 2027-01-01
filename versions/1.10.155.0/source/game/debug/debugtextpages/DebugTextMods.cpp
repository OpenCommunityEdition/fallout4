#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/debug/debugtextpages/debugtextmods.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern DEBUGTEXT_LOCATION eLocation[3];
extern DEBUGTEXT_JUSTIFY eJustification[3];

namespace {

ColumnInfo::ColumnInfo() : uiColumn(0) {
}

void ColumnInfo::GetColumnInfo(DEBUGTEXT_LOCATION &arLoc, DEBUGTEXT_JUSTIFY &arJust) {
    arLoc = eLocation[uiColumn];
    arJust = eJustification[uiColumn];
}

void ColumnInfo::NextColumn() {
    ++uiColumn;
    if (uiColumn > 2)
        uiColumn = 0;
}

void ColumnInfo::NextLine(IDebugText *apDebugText) {
    if (uiColumn != 0) {
        apDebugText->PrintLine(DTL_RIGHT, DTJ_RIGHT, "");
        if (uiColumn == 1)
            apDebugText->PrintLine(DTL_CENTER, DTJ_CENTER, "");
    }
}

}  // namespace

DebugTextMods::DebugTextMods(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextMods::GetNumSubPages() {
    return 4;
}

void DebugTextMods::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    int irenderPage = aiSubPage;
    PrepareToRender(apDebugText, aiSubPage);
    TESObjectREFRPtr pselref(hSelectedRefHandle);
    Actor *pactor = pselref ? pselref->IsActor() : pPlayer;
    if (pselref) {
        if (pselref->GetFormType() == WEAP_ID)
            irenderPage = 0;
        else if (pselref->GetFormType() == ARMO_ID)
            irenderPage = 2;
    }
    HandleRenderPage(apDebugText, irenderPage, pactor, pselref);
}

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextMods, "Mods")
