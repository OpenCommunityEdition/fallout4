#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingsolution.local.h"
#include "bssystem/bstsmartpointer.h"

SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);

BSPathingSolution::BSPathingSolution() : iFirstLoadedVirtualNodeIndex(-1), iLastLoadedVirtualNodeIndex(-1), fGoalRadius(-1.0f),
                                     bIncompletePath(false), bRequestGoalUnused(false) {}

BSPathingSolution::BSPathingSolution(const BSPathingSolution &arPath) {
    arPath.CopyTo(this);
}

float BSPathingSolution::ComputeVirtualPathLength() const {
    if (VirtualPathingNodes.QSize() > 1)
        return ComputeVirtualPathLength(0, VirtualPathingNodes.QSize() - 1);
    return 0.0f;
}

void BSPathingSolution::PrintDebugText(IDebugText *apDebugText) {}

void BSPathingSolution::SetLoadedVirtualNodeIndices(int aiFirst, int aiLast) {
    iFirstLoadedVirtualNodeIndex = aiFirst;
    iLastLoadedVirtualNodeIndex = aiLast;
}

namespace {

FindMinimumTurnRadiusFunctor::FindMinimumTurnRadiusFunctor() : fOutRadius(FLT_MAX) {}

}  // namespace

float BSPathingSolution::ComputeTotalPathLength() const {
    if (VirtualPathingNodes.QSize() != 0) {
        if (iFirstLoadedVirtualNodeIndex >= 0 && iFirstLoadedVirtualNodeIndex < static_cast<int>(VirtualPathingNodes.QSize()) &&
            iLastLoadedVirtualNodeIndex >= 0 && iLastLoadedVirtualNodeIndex < static_cast<int>(VirtualPathingNodes.QSize())) {
            float fComputeVirtualDistanceBetweenParameters = ComputeVirtualDistanceBetweenParameters(0.0f,
                static_cast<float>(iFirstLoadedVirtualNodeIndex));
            float fComputeDetailedPathLength = ComputeDetailedPathLength();
            return ComputeVirtualDistanceBetweenParameters(static_cast<float>(iLastLoadedVirtualNodeIndex),
                static_cast<float>(VirtualPathingNodes.QSize() - 1)) + (fComputeDetailedPathLength + fComputeVirtualDistanceBetweenParameters);
        }
        return ComputeVirtualPathLength(0, VirtualPathingNodes.QSize() - 1);
    }
    return 0.0f;
}
