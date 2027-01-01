#include <intrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bspathbuilder.h"
#include "bspathfinding/bspathbuilder.local.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/ipathbuilder.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace { void AddLoadedPathMeshes(BSScrapArray<const BSNavmeshInfo *> &, const BSPathingSolution &, unsigned int, unsigned int, const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &); }
namespace { void UseAllLoadedNavmeshes(BSScrapArray<const BSNavmeshInfo *> &, const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &); }
namespace { extern SettingT<INISettingCollection> uSmallNavmeshInfoPathSC; }
namespace { void AddConnectedPreferredMeshes(BSScrapArray<const BSNavmeshInfo *> &, const BSNavmeshInfo &, const NiPoint3 &, const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &); }

namespace {

SettingT<INISettingCollection> bUseStraightLineCheckFirst("bUseStraightLineCheckFirst:Pathfinding", true);
SettingT<INISettingCollection> bCreateDebugInfo("bCreateDebugInfo:Pathfinding", false);
SettingT<INISettingCollection> bUseRayCasts("bUseRayCasts:Pathfinding", true);
SettingT<INISettingCollection> bUseTangentSmoothingSC("bUseTangentSmoothing:Pathfinding", true);
SettingT<INISettingCollection> uSmallNavmeshInfoPathSC("uiSmallNavmeshInfoPathSC:Pathfinding", 3u);

}  // namespace

IPathBuilder::~IPathBuilder() {}

IPathBuilderTracker::~IPathBuilderTracker() {}

void IPathBuilderTracker::NavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &arNodeArray,
                                              const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinkArray) {
    TrackNavmeshSearchResult(arNodeArray, arLinkArray);
}

NullPathBuilderTracker::~NullPathBuilderTracker() {}

void NullPathBuilderTracker::TrackMessage(unsigned int auiValue, const char *apString, char *apString2) {}

void NullPathBuilderTracker::TrackMessageWithPathingLocation(const BSPathingLocation &arPathingLocation, unsigned int auiValue,
                                                             const char *apString, char *apString2) {}

void NullPathBuilderTracker::TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &arScrapArray,
                                                      const BSScrapArray<BSFastNavmeshEdgeHandle> &arScrapArray2) {}

bool PathBuilderBSPathingRequest::BuildPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
    BSTSmartPointer<BSPathingSolution> &aspRetSolution) const {
    BSPathBuilder builder(aspRequest, aspRetSolution);
    return builder.BuildPath();
}

BSPathBuilder::~BSPathBuilder() {}

IPathBuilderTracker &BSPathBuilder::QTracker() const {
    if (spRequest)
        return spRequest->GetPathBuilderTracker();
    return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
}

bool BSPathBuilder::CheckSearchFinished() const {
    return true;
}

BSPathing::UPDATE_DETAILED_PATH_RESULT BSPathBuilder::UpdatePathMoveToLow() {
    spSolution->ClearCurrentDetailedPath();
    return BSPathing::CLEARED_DETAILED_PATH;
}

namespace {

void SetAllowedNavmeshArray(unsigned short aiPass, BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                            const BSPathingSolution &arPathSoFar, unsigned int auiFirstLoadedVirtualNode, const NiPoint3 &arStartLocation,
                            unsigned int auiLastLoadedVirtualNode, const NiPoint3 &arEndLocation,
                            const BSTScrapHashMap<unsigned int,
                            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &aspLoadedNavmeshes) {
    if (aiPass == 0) {
        AddLoadedPathMeshes(arOutAllowedMeshesA, arPathSoFar, auiFirstLoadedVirtualNode, auiLastLoadedVirtualNode, aspLoadedNavmeshes);
        if (arOutAllowedMeshesA.QSize() == 0)
            UseAllLoadedNavmeshes(arOutAllowedMeshesA, aspLoadedNavmeshes);
        else if (arOutAllowedMeshesA.QSize() <= uSmallNavmeshInfoPathSC.UInt()) {
            const BSNavmeshInfo *pNavmeshInfo = arOutAllowedMeshesA[arOutAllowedMeshesA.QSize() + -1];
            if (arOutAllowedMeshesA[0] && pNavmeshInfo) {
                AddConnectedPreferredMeshes(arOutAllowedMeshesA, *arOutAllowedMeshesA[0], arStartLocation, aspLoadedNavmeshes);
                AddConnectedPreferredMeshes(arOutAllowedMeshesA, *pNavmeshInfo, arEndLocation, aspLoadedNavmeshes);
            }
        }
    } else if (aiPass == 1)
        UseAllLoadedNavmeshes(arOutAllowedMeshesA, aspLoadedNavmeshes);
}

}  // namespace

bool CheckLineOfSightFilterMisc::CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &hMatchingEdge) {
    if (!(&hMatchingEdge.pNavMesh->GetTriangleArray().GetFirst())[hMatchingEdge.usTriangle].GetSingleTraversalFlag(4)
        && (!bIsLargeCreature
        || !(&hMatchingEdge.pNavMesh->GetTriangleArray().GetFirst())[hMatchingEdge.usTriangle].GetSingleTraversalFlag(1))
        && !(&hMatchingEdge.pNavMesh->GetTriangleArray().GetFirst())[hMatchingEdge.usTriangle].GetFlag(0x80000000)
        && !(&hMatchingEdge.pNavMesh->GetTriangleArray().GetFirst())[hMatchingEdge.usTriangle].GetSingleTraversalFlag(8))
        return true;
    return false;
}

namespace {

CheckLineOfSightTriangleFlagFiltersAdapter::CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &arFlagFilters) :
                                                                                       rFlagFilters(arFlagFilters) {}

}  // namespace

bool BSPathBuilder::RunPathSmoother(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
    BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes, const BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
    const BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks) {
    BSPathSmootherRayCastParams smoothingParams;
    spRequest->GetSmoothingParameters(smoothingParams);
    PathSmootherRayCastUsePreferredTris usePreferredTrisFunctor(smoothingParams);
    return BSPathing::QInstance().PiecewiseSmoothPath(*spRequest, *spSolution, usePreferredTrisFunctor, aStartLocation.GetLocation(),
        aGoalLocation.GetLocation(), arBadNodes, aNodes, aLinks);
}
