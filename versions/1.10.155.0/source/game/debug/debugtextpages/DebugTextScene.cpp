#include "game/debug/debugtextpages/debugtextscene.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsscene.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextScene, "Scene")

DebugTextScene::DebugTextScene(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextScene::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    TESObjectREFRPtr pselref(hSelectedRefHandle);
    if (pselref) {
        BGSScene *pscene = pselref->GetCurrentScene();
        if (pscene)
            pscene->PrintActiveActionsForActor(pselref, apDebugText);
    } else if (BGSScene::pDebugScene) {
        BGSScene::pDebugScene->PrintActiveActionsForActor(nullptr, apDebugText);
    } else {
        apDebugText->PrintLine(DTL_RIGHT, DTJ_RIGHT, "No Scene Selected not running on selected ref or default console scene.");
    }
}
