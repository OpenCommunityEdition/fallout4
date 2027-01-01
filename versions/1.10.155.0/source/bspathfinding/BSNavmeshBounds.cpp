#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bspathfinding/bsnavmeshbounds.h"
#include "bspathfinding/bspathingstream.h"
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

void BSNavmeshBounds::NavMeshBoundsTriangle::Read(BSPathingStreamRead &aStream) {
    aStream.Read<unsigned short>(*Vertices);
    aStream.Read<unsigned short>(Vertices[1]);
    aStream.Read<unsigned short>(Vertices[2]);
}

EditorNavMeshBounds::EditorNavMeshBounds() {}

void EditorNavMeshBounds::MakeConvex(const BSScrapArray<EditorNavMeshBounds *> &aOtherBounds) {
    bool baddedTri;
    do {
        baddedTri = false;
        unsigned int uivertexCount = Vertices.QSize();
        for (unsigned int uivertexIndex = 0; uivertexIndex < uivertexCount; ++uivertexIndex) {
            EditorNavMeshBoundsVertex *pvertToCheck = (&Vertices.GetFirst())[uivertexIndex];
            BSScrapArray<EditorNavMeshBoundsVertex *> AdjacentVerts;
            GetAdjacentVerts(pvertToCheck, &AdjacentVerts);
            if (AdjacentVerts.QSize() == 2 && CanMakeTriangle(AdjacentVerts[0], pvertToCheck, AdjacentVerts[1], aOtherBounds)) {
                AddNewTri(AdjacentVerts[0], pvertToCheck, AdjacentVerts[1]);
                baddedTri = true;
            }
        }
    } while (baddedTri);
}

bool EditorNavMeshBounds::IsOutsideVert(const EditorNavMeshBoundsVertex *apVertex) {
    for (unsigned int i = 0; i < apVertex->Triangles.QSize(); ++i) {
        (&apVertex->Triangles.GetFirst())[i]->Vertices[0]->iEdgeCounter = 0;
        (&apVertex->Triangles.GetFirst())[i]->Vertices[1]->iEdgeCounter = 0;
        (&apVertex->Triangles.GetFirst())[i]->Vertices[2]->iEdgeCounter = 0;
    }
    for (unsigned int j = 0; j < apVertex->Triangles.QSize(); ++j) {
        (&apVertex->Triangles.GetFirst())[j]->Vertices[0]->iEdgeCounter++;
        (&apVertex->Triangles.GetFirst())[j]->Vertices[1]->iEdgeCounter++;
        (&apVertex->Triangles.GetFirst())[j]->Vertices[2]->iEdgeCounter++;
    }
    for (unsigned int k = 0; k < apVertex->Triangles.QSize(); ++k) {
        for (__int64 l = 0; l < 3; ++l) {
            if ((&apVertex->Triangles.GetFirst())[k]->Vertices[l]->iEdgeCounter == 1)
                return true;
        }
    }
    return false;
}

BSCompressedNavmeshBounds::BSCompressedNavmeshBounds() : BoundingBoxMin(NiPoint3::ZERO), BoundingBoxMax(NiPoint3::ZERO), pTriangles(0),
                                                     pVertices(0), uiNumTriangles(0), uiNumVertices(0) {}
