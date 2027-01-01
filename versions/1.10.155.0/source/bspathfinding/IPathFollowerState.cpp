#include <float.h>
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/ipathfollowerstate.h"

IPathFollowerState::IPathFollowerState() {}

IPathFollowerState::~IPathFollowerState() {}

ICheckEndReachedFunctor::ICheckEndReachedFunctor() {}

ICheckEndReachedFunctor::~ICheckEndReachedFunctor() {}

void ICheckEndReachedFunctor::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void ICheckEndReachedFunctor::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}

ICheckEndReachedFunctorMapper::~ICheckEndReachedFunctorMapper() {}

namespace IPathFollowerStateUtils {

float GetDistanceToParameter(const PathFollowerStateUpdateData &arDataC, float afNextNodeParameter) {
    float fValue = afNextNodeParameter == FLT_MAX ? static_cast<float>(arDataC.spPath->GetNodeCount() - 1) : afNextNodeParameter;
    if (arDataC.fCurrentParameter < fValue)
        return arDataC.spPath->ComputeDistanceBetweenParameters(arDataC.fCurrentParameter, fValue);
    return 0.0f;
}

}  // namespace IPathFollowerStateUtils
