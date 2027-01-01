#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathbuilder.h"
#include "bspathfinding/bspathbuilder.local.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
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

CheckLineOfSightTriangleFlagFiltersAdapter::CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &arFlagFilters) :
                                                                                       rFlagFilters(arFlagFilters) {}

}  // namespace
