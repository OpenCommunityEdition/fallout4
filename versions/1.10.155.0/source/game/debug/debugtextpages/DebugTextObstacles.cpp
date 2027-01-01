#include "game/debug/debugtextpages/debugtextobstacles.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextObstacles, "Obstacles")

DebugTextObstacles::DebugTextObstacles(TESObjectREFR *) {
}

void DebugTextObstacles::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    for (int i = 0; i < 40; ++i) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
        apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "");
        apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, "");
    }

    PrepareToRender(apDebugText, aiSubPage);
    NavMeshObstacleManager::QInstance().PrintDebugText(apDebugText);
}
