#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchraycast.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSPathingSearchRayCast::~BSPathingSearchRayCast() {}

void BSPathingSearchRayCast::ComputeBounds(const BSTArray<BSNavmeshEdgeLocation> &aEdges) {
    BoundsMin = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);
    BoundsMax = NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (unsigned int i = 0; i < aEdges.QSize(); ++i) {
        float a = aEdges[i].Location.x;
        BoundsMin.x = BSMIN(a, BoundsMin.x);
        float fValue = aEdges[i].Location.y;
        BoundsMin.y = BSMIN(fValue, BoundsMin.y);
        float aOther = aEdges[i].Location.z;
        BoundsMin.z = BSMIN(aOther, BoundsMin.z);
        float aNew = aEdges[i].Location.x;
        BoundsMax.x = BSMAX(aNew, BoundsMax.x);
        float aNext = aEdges[i].Location.y;
        BoundsMax.y = BSMAX(aNext, BoundsMax.y);
        float aLast = aEdges[i].Location.z;
        BoundsMax.z = BSMAX(aLast, BoundsMax.z);
    }
    BoundsMin.x = BSMIN(GoalLocation.GetLocation().x, BoundsMin.x);
    BoundsMin.y = BSMIN(GoalLocation.GetLocation().y, BoundsMin.y);
    BoundsMin.z = BSMIN(GoalLocation.GetLocation().z, BoundsMin.z);
    BoundsMax.x = BSMAX(GoalLocation.GetLocation().x, BoundsMax.x);
    BoundsMax.y = BSMAX(GoalLocation.GetLocation().y, BoundsMax.y);
    BoundsMax.z = BSMAX(GoalLocation.GetLocation().z, BoundsMax.z);
}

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
