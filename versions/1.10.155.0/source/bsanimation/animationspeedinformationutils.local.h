#pragma once
#include "bsanimation/bshkbgraphinspection.h"

class AnimationSpeedInformation;
class hkbContext;
class hkbStateMachine;
template <class T> class BSScrapArray;
namespace BShkbUtils { struct RecursionParameters; struct StateRecursionData; }

namespace {

class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    StateMachineSpeedInformationInitializationFunctor(const StateMachineSpeedInformationInitializationFunctor &);
public:

    StateMachineSpeedInformationInitializationFunctor(const AnimationSpeedInformation &arAnimationSpeedInfo)
        : rAnimationSpeedInfo(arAnimationSpeedInfo) {}

    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
private:
    StateMachineSpeedInformationInitializationFunctor & operator=(const StateMachineSpeedInformationInitializationFunctor &);
    const AnimationSpeedInformation & rAnimationSpeedInfo;  // 0x8
};

}  // namespace
