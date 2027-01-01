#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchraycast.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSPathingSearchRayCast::~BSPathingSearchRayCast() {}

void BSPathingSearchRayCast::UpdateAndAttachDebugGeometry() {
    NiUpdateData kUpdateData;
    spRootDrawNode->Update(kUpdateData);
    BSNavmeshRender::QInstance().QRootDrawNode()->AttachChild(spRootDrawNode, true);
}

void BSPathingSearchRayCast::AttachChild(NiPointer<NiNode> &spParent, NiPointer<NiAVObject> &spChild) {
    spParent->AttachChild(spChild, true);
}

void BSPathingSearchRayCast::DetachChild(NiPointer<NiAVObject> &spChild) {
    if (spChild->GetParent())
        spChild->GetParent()->DetachChild(spChild);
}

void BSPathingSearchRayCast::DrawLine(const NiPoint3 &aStart, const NiPoint3 &aGoal, const NiColorA &aColor) {}

void BSPathingSearchRayCast::DrawEdge(const BSFastNavmeshEdgeLocation &aEdge) {
    NiPoint3 kPoint3;
    NiPoint3 kPoint32;
    aEdge.pNavMesh->GetEdgeVertices(aEdge.usTriangle, aEdge.iEdgeIndex, &kPoint3, &kPoint32);
}
