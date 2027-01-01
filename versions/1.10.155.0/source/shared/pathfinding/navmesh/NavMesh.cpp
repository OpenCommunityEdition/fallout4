#include <float.h>
#include <math.h>
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesh.local.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfo.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern SettingT<INISettingCollection> uNavmeshTriangleCountInteriorWarnThreshold; }
namespace { extern SettingT<INISettingCollection> uNavmeshTriangleCountWarnThreshold; }
extern TES *tes;

SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);

namespace {

NavMeshWarningTracker::NavMeshWarningTracker(BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> *apWarningArrayA) :
                                             pWarningArrayA(apWarningArrayA), uiWarningCount(0) {}

void NavMeshWarningTracker::Warn(const NavMeshWarningData &arWarning) {
    ++uiWarningCount;
    if (pWarningArrayA)
        pWarningArrayA->Add(arWarning);
}

Transformer::Transformer(const NiTransform &aTransform) : Transform(aTransform) {}

SettingT<INISettingCollection> uNavmeshTriangleCountWarnThreshold("uNavmeshTriangleCountWarnThreshold:NavMeshGeneration", 3500u);

SettingT<INISettingCollection> uNavmeshTriangleCountInteriorWarnThreshold("uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration",
    5000u);

unsigned int GetTriangleThresholdForCell(TESObjectCELL *apCell) {
    if (apCell && apCell->GetFullySeen())
        return uNavmeshTriangleCountInteriorWarnThreshold.UInt();
    return uNavmeshTriangleCountWarnThreshold.UInt();
}

}  // namespace

NavMesh::~NavMesh() {
    if (pNavmeshInfo && pNavmeshInfo->QNavMesh() == this)
        pNavmeshInfo->SetNavMesh(0);
}

unsigned int NavMesh::QNavmeshID() const {
    return GetFormID();
}

bool NavMesh::CanChangeNavmesh() {
    return true;
}

void NavMesh::OnNavmeshChanged() {
    SetAltered(true);
}

void NavMesh::OnNavmeshErrorDetected() {}

void NavMesh::ClearNavMesh(bool abCheckOut, bool abForceCellViewUpdate) {
    DoClearNavMesh();
    if (pNavmeshInfo) {
        unsigned int uiNavmeshID = QNavmeshID();
        tes->GetNavMeshInfoMap()->DeleteNavMeshInfo(uiNavmeshID);
        pNavmeshInfo = 0;
    }
}

void NavMesh::DeleteDoorPortalFromTriangle(const TESObjectREFR *apDoorRef) {}

void NavMesh::ClearTriangleLinks() {}

void NavMesh::LinkAllTriangles() {}

void NavMesh::FixPortalsFromNavMeshDeletion(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &apNavmesh) {
    FixPortalsFromNavMeshDeletion(static_cast<NavMeshInfo *>(apNavmesh->QNavmeshInfo()));
}

void NavMesh::CleanUpPortals() {}

bool NavMesh::IsValidVertexLocation(const NiPoint3 &aLocation) {
    return _finite(aLocation.x) && fabsf(aLocation.x) <= 1e+14f && _finite(aLocation.y) && fabsf(aLocation.y) <= 1e+14f
        && _finite(aLocation.z) && fabsf(aLocation.z) <= 1e+14f;
}

void NavMesh::GetUnconnectedBorderEdges(bool abVerticalEdge, float afEdgeX, float afEdgeY,
                                        BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> *apReturnEdges) {}

bool NavMesh::CheckUnconnectedBorderEdges(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &aspMesh1,
                                          const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &aspMesh2, bool abVerticalEdge,
                                          bool abMinEdge, float afEdgeX, float afEdgeY) {
    return true;
}

void NavMesh::SetNavMeshInfo(NavMeshInfo *apNavMeshInfo) {
    pNavmeshInfo = apNavMeshInfo;
}

bool NavMesh::UpdateNavMeshInfo() {
    if (!pNavmeshInfo) {
        NavMeshInfo *pnavInfo = new NavMeshInfo;
        pnavInfo->CreateFromNavMesh(*this);
        pnavInfo->SetNavMesh(this);
        tes->GetNavMeshInfoMap()->AddNavMeshInfo(pnavInfo);
        pNavmeshInfo = pnavInfo;
    } else {
        static_cast<NavMeshInfo *>(pNavmeshInfo)->CreateFromNavMesh(*this);
    }
    return !pNavmeshInfo->UnConnected();
}

NavMeshWarningData::NavMeshWarningData(NAV_WARNING_LEVEL aeLevel, NAV_WARNING_TYPE aeType, unsigned int aNavmeshID,
                                       unsigned short aiTriangle0, unsigned short aiTriangle1) : NavmeshID(aNavmeshID),
                                       iTriangle0(aiTriangle0), iTriangle1(aiTriangle1), eLevel(aeLevel), eType(aeType) {
    if (aiTriangle1 < aiTriangle0) {
        iTriangle0 = aiTriangle1;
        iTriangle1 = aiTriangle0;
    }
}

int NavMeshWarningData::SortByNavMeshAndTriangle(const NavMeshWarningData &apLeft, const NavMeshWarningData &apRight) {
    if (apLeft.NavmeshID > apRight.NavmeshID)
        return 1;
    if (apLeft.NavmeshID == apRight.NavmeshID) {
        if (apLeft.iTriangle0 <= apRight.iTriangle0)
            return apLeft.iTriangle0 < apRight.iTriangle0 ? -1 : 0;
        return 1;
    }
    return -1;
}
