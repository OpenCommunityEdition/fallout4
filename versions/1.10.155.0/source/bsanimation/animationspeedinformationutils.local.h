#pragma once
#include "bsanimation/bshkbgraphinspection.h"

class AnimationSpeedInformation;
class hkbContext;
class hkbStateMachine;
template <class T> class BSScrapArray;
namespace BShkbUtils { struct RecursionParameters; struct StateRecursionData; }

namespace `anonymous-namespace' {

class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    StateMachineSpeedInformationInitializationFunctor(const `anonymous-namespace'::StateMachineSpeedInformationInitializationFunctor &);
public:
    StateMachineSpeedInformationInitializationFunctor(const AnimationSpeedInformation &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
private:
    `anonymous-namespace'::StateMachineSpeedInformationInitializationFunctor & operator=(const `anonymous-namespace'::StateMachineSpeedInformationInitializationFunctor &);
    const AnimationSpeedInformation & rAnimationSpeedInfo;  // 0x8
};

}  // namespace `anonymous-namespace'
