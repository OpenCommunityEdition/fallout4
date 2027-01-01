#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshflagfilters.h"
#include "bspathfinding/bspathbuilder.h"
#include "bspathfinding/bspathbuilder.local.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/ipathbuilder.h"

namespace {

SettingT<INISettingCollection> bUseStraightLineCheckFirst("bUseStraightLineCheckFirst:Pathfinding", true);
SettingT<INISettingCollection> bCreateDebugInfo("bCreateDebugInfo:Pathfinding", false);
SettingT<INISettingCollection> bUseRayCasts("bUseRayCasts:Pathfinding", true);
SettingT<INISettingCollection> bUseTangentSmoothingSC("bUseTangentSmoothing:Pathfinding", true);
SettingT<INISettingCollection> uSmallNavmeshInfoPathSC("uiSmallNavmeshInfoPathSC:Pathfinding", 3u);

}  // namespace

void IPathBuilderTracker::NavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &arNodeArray, const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinkArray) {
    TrackNavmeshSearchResult(arNodeArray, arLinkArray);
}

IPathBuilderTracker &BSPathBuilder::QTracker() const {
    if (spRequest)
        return spRequest->GetPathBuilderTracker();
    return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
}

namespace {

CheckLineOfSightTriangleFlagFiltersAdapter::CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &arFlagFilters) : rFlagFilters(arFlagFilters) {}

}  // namespace
