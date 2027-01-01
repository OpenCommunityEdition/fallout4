#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextsavegame.h"
#include "game/debug/debugtextpages/debugtextsavegame.local.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextSaveGame, "SaveGame")

DebugTextSaveGame::DebugTextSaveGame(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextSaveGame::GetNumSubPages() {
    return SUB_PAGE_COUNT;
}

void DebugTextSaveGame::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    int icolumnHeight = apDebugText->GetCurrentLine(DTL_LEFT);
    apDebugText->Reset();
    while (apDebugText->GetCurrentLine(DTL_LEFT) < icolumnHeight)
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");

    PrepareToRender(apDebugText, aiSubPage);

    TESObjectREFRPtr pselectedref(hSelectedRefHandle);
    switch (aiSubPage) {
    case SUB_PAGE_REFERENCE:
        pSaveLoadGame->DisplayReferenceDebugText(pselectedref, apDebugText);
        break;
    case SUB_PAGE_CELL:
        pSaveLoadGame->DisplayCellDebugText(pselectedref, apDebugText);
        break;
    }
}
