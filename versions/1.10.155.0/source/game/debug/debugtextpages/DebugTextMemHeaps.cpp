#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/memoryreportingstructs.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextmemheaps.h"
#include "game/debug/debugtextpages/debugtextmemheaps.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace DebugTextUtils { void FormatNumber(__int64, char *, unsigned __int64); }

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextMemHeaps, "MemHeaps")

DebugTextMemHeaps::DebugTextMemHeaps(TESObjectREFR *) {
}

int DebugTextMemHeaps::GetNumSubPages() {
    return MSP_COUNT;
}

void DebugTextMemHeaps::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "MEMORY STATS");
    apDebugText->SkipLine(DTL_LEFT, 1);
    apDebugText->SkipLine(DTL_CENTER, 2);
    apDebugText->SkipLine(DTL_RIGHT, 2);

    switch (aiSubPage) {
    case MSP_HEAPS:
        RenderHeapPage(apDebugText);
        break;
    case MSP_CONTEXTS:
        RenderContextPage(apDebugText);
        break;
    case MSP_CATEGORIES:
        RenderCategoryPage(apDebugText);
        break;
    }
}

void DebugTextMemHeaps::RenderHeapPage(IDebugText *apDebugText) {
    MemoryManager &rmemMgr = MemoryManager::Instance();
    for (unsigned int i = 0; i < rmemMgr.GetNumHeaps(); i++) {
        HeapStats hs;
        rmemMgr.GetHeapStats(i, true, &hs);
        RenderHeapInfo(apDebugText, hs);
    }
}

void DebugTextMemHeaps::RenderHeapInfo(IDebugText *apDebugText, const HeapStats &arStats) {
    char buffer[128] = {0};

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, arStats.pHeapName);
    DebugTextUtils::FormatNumber(arStats.iMemAllocatedToBlocks, buffer, sizeof(buffer));
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, buffer);
    DebugTextUtils::FormatNumber(arStats.MemHeapSize - arStats.iMemAllocatedToBlocks, buffer, sizeof(buffer));
    BSstrcat(buffer, sizeof(buffer), " Free");
    apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, buffer);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "     Usage:");
    DebugTextUtils::FormatNumber(arStats.iMemUsedInBlocks, buffer, sizeof(buffer));
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, buffer);
    DebugTextUtils::FormatNumber(arStats.iMemFreeInBlocks, buffer, sizeof(buffer));
    BSstrcat(buffer, sizeof(buffer), " Free");
    apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, buffer);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "     Blocks:");
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "%d Allocated", arStats.iNumBlocks);
    apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, "%d Free", arStats.iNumFreeBlocks);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "     Block Size:");
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "%llu", arStats.iSmallestFreeBlock);
    apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, "%llu", arStats.iLargestFreeBlock);

    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "     Overhead:");
    apDebugText->PrintLine(DTL_CENTER, DTJ_LEFT, "%llu", arStats.iBlockOverhead);
    apDebugText->PrintLine(DTL_RIGHT, DTJ_LEFT, "%llu", arStats.iHeapOverhead + arStats.iFreeListOverhead);

    apDebugText->SkipLine(DTL_LEFT, 1);
    apDebugText->SkipLine(DTL_CENTER, 1);
    apDebugText->SkipLine(DTL_RIGHT, 1);
}

void DebugTextMemHeaps::RenderContextPage(IDebugText *apDebugText) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Mem usage tracking not enabled (non MEM_DEBUG build?)");
}

void DebugTextMemHeaps::RenderCategoryPage(IDebugText *apDebugText) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Mem Usage Tracking not enabled (not a MEM_DEBUG build?");
}
