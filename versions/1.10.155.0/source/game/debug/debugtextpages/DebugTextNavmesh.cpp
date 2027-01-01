#include "bscore/memorycontexttracker.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextnavmesh.h"
#include "game/debug/debugtextpages/debugtextnavmesh.local.h"
#include "shared/pathfinding/navmesh/navmeshcovergenerator.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextNavmesh, "Navmesh")

DebugTextNavmesh::DebugTextNavmesh(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextNavmesh::GetNumSubPages() {
    return 3;
}

void DebugTextNavmesh::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    AutoMemContext tempMemContext33(MC_DEBUG_DATA, true, "Debug\\DebugTextPages\\DebugTextNavmesh.cpp", 57);

    apDebugText->Reset();

    PrepareToRender(apDebugText, aiSubPage);
    switch (aiSubPage) {
    case 0:
        RenderNavmeshInfo(apDebugText);
        break;
    case 1:
        if (NavMeshCoverGenerator::QInitialized())
            NavMeshCoverGenerator::QInstance().DisplayDebugText(apDebugText);
        break;
    case 2:
        RenderAllNavmeshInfo(apDebugText);
        break;
    }
}
