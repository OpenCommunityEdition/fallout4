#include <float.h>
#include <math.h>
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingsolution.local.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace MovementUtils { float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float aCurrentRotationSpeedC, float aRotationAccelerationC, float aMaxRotationSpeedC, float aDistanceC, float aYawDifferenceC); }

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

float BSPathingSolution::ComputeSplineLength(int aiNodeIndex) const {
    if (aiNodeIndex >= static_cast<int>(CurrentPathingNodes.QSize()) - 1)
        return 0.0f;
    return (GetNode(aiNodeIndex)->GetLocation().GetLocation() - GetNode(aiNodeIndex + 1)->GetLocation().GetLocation()).Length();
}

SqrLengthFromVerticalSegmentFunctor::SqrLengthFromVerticalSegmentFunctor(const NiPoint3 &arCenter, float fHalfHeight) :
    Top(arCenter.x, arCenter.y, arCenter.z + fHalfHeight), Bottom(arCenter.x, arCenter.y, arCenter.z - fHalfHeight) {
}

void BSPathingSolution::PrintDebugText(IDebugText *apDebugText) {}

void BSPathingSolution::SetLoadedVirtualNodeIndices(int aiFirst, int aiLast) {
    iFirstLoadedVirtualNodeIndex = aiFirst;
    iLastLoadedVirtualNodeIndex = aiLast;
}

namespace {

FindMinimumTurnRadiusFunctor::FindMinimumTurnRadiusFunctor() : fOutRadius(FLT_MAX) {}

void FindMinimumTurnRadiusFunctor::operator()(float, const NiPoint3 &arTangentOnPath, const NiPoint3 &arAccelerationOnPath) {
    const float fspeed = sqrtf(arTangentOnPath.x * arTangentOnPath.x + arTangentOnPath.y * arTangentOnPath.y);
    float fradius = FLT_MAX;
    const float fturn = fabsf(arTangentOnPath.y * arAccelerationOnPath.x - arTangentOnPath.x * arAccelerationOnPath.y);
    if (fturn > 0.1f)
        fradius = fspeed * fspeed * fspeed / fturn;
    if (fradius < fOutRadius)
        fOutRadius = fradius;
}

}  // namespace

float BSPathingSolution::FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC,
    float aCurrentRotSpeedC, float aRotationAccelerationC, float aMaxRotationSpeedC) {
    float outSpeed = FLT_MAX;
    NiPoint3 tangentOnPath = NiPoint3::ZERO;
    if (FindTangentOnPath(aParameterC, tangentOnPath) && tangentOnPath.ValidZAngle()) {
        float yawOfTangentC = tangentOnPath.GetZAngleFromVector() - aCurrentYawAngleC;
        float difference;
        if (yawOfTangentC > 3.1415927f)
            difference = fmodf(yawOfTangentC - -3.1415927f, 6.2831855f) - 3.1415927f;
        else
            difference = yawOfTangentC < -3.1415927f ? fmodf(yawOfTangentC - -3.1415927f, 6.2831855f) + 3.1415927f : yawOfTangentC;
        outSpeed = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(aCurrentRotSpeedC, aRotationAccelerationC,
            aMaxRotationSpeedC, aParameterDistanceC, difference);
    }
    return outSpeed;
}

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
