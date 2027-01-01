#pragma once
#include "bsanimation/bshkbgraphinspection.h"

class hkbContext;
class hkbGenerator;
class hkbStateMachine;
namespace BShkbUtils { struct RecursionParameters; }

namespace {

class iStateTaggingFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    iStateTaggingFunctor(const iStateTaggingFunctor &);
public:
    iStateTaggingFunctor() {}
protected:
    virtual hkbGenerator * CheckStateInfo(hkbStateMachine &, const int);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
private:
    iStateTaggingFunctor & operator=(const iStateTaggingFunctor &);
};

}  // namespace
