#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bspathfinding/bsnavmeshbounds.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNavmeshBounds::~BSNavmeshBounds() {
    if (pTriangles)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pTriangles);
    if (pVertices)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pVertices);
}

void BSNavmeshBounds::SetBoundingBox(const NiPoint3 &aBoxMin, const NiPoint3 &aboxMax) {
    BoundingBoxMin = aBoxMin;
    BoundingBoxMax = aboxMax;
}

EditorNavMeshBounds::EditorNavMeshBounds() {}

BSCompressedNavmeshBounds::BSCompressedNavmeshBounds() : BoundingBoxMin(NiPoint3::ZERO), BoundingBoxMax(NiPoint3::ZERO), pTriangles(0),
                                                     pVertices(0), uiNumTriangles(0), uiNumVertices(0) {}
