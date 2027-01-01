#pragma once
#include "bsanimation/bshkbgraphinspection.h"

class hkbContext;
class hkbGenerator;
class hkbStateMachine;
namespace BShkbUtils { struct RecursionParameters; }

namespace `anonymous-namespace' {

class iStateTaggingFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    iStateTaggingFunctor(const `anonymous-namespace'::iStateTaggingFunctor &);
public:
    iStateTaggingFunctor();
protected:
    virtual hkbGenerator * CheckStateInfo(hkbStateMachine &, const int);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
private:
    `anonymous-namespace'::iStateTaggingFunctor & operator=(const `anonymous-namespace'::iStateTaggingFunctor &);
};

}  // namespace `anonymous-namespace'
