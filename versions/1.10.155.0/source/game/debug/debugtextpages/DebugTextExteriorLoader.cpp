#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextexteriorloader.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern ExteriorCellLoader *pExteriorCellLoader;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextExteriorLoader, "ExteriorLoader")

DebugTextExteriorLoader::DebugTextExteriorLoader(TESObjectREFR *) {
}

void DebugTextExteriorLoader::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(nullptr);
    const BSTHashMap<unsigned int, NiPointer<CellLoaderTask> > &map = pExteriorCellLoader->QQueuedCells(lock);
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Exteriors to load: %u", map.QSize());
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "LOD Land Chunks Loaded: %u", BGSTerrainChunk::GetCurrentChunkCount());

    BSTHashMap<unsigned int, NiPointer<CellLoaderTask> >::ConstIterator iter = map.Begin();
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask> >::ConstIterator end = map.End();
    while (iter != end) {
        NiPointer<CellLoaderTask> sptask;
        map.GetValue(iter, sptask);
        const CELL_LOAD_DATA &rdata = sptask->QCellData();
        if (rdata.bInterior) {
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "INT %s", rdata.pCell->GetFormEditorID());
        } else {
            TESWorldSpace *pworld = rdata.pWorld;
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "EXT %s - (%i, %i)", pworld ? pworld->GetFormEditorID() : "NONE", rdata.iX, rdata.iY);
        }
        ++iter;
    }
}
