#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bspathbuilder.h"
#include "bspathfinding/bspathbuilder.local.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/ipathbuilder.h"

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

void NullPathBuilderTracker::TrackMessage(unsigned int auiValue, const char *apString, char *apString2) {}

void NullPathBuilderTracker::TrackMessageWithPathingLocation(const BSPathingLocation &arPathingLocation, unsigned int auiValue,
                                                             const char *apString, char *apString2) {}

void NullPathBuilderTracker::TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &arScrapArray,
                                                      const BSScrapArray<BSFastNavmeshEdgeHandle> &arScrapArray2) {}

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

CheckLineOfSightTriangleFlagFiltersAdapter::CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &arFlagFilters) :
                                                                                       rFlagFilters(arFlagFilters) {}

}  // namespace
