#pragma once
#include "bscore/bstalignedscraparrayallocator.h"
#include "bspathfinding/movementarbitrationscheme.h"

class MovementPlannerAgentReturnDataSmallDelta;
template <class T, class U> class BSTArray;
template <class T, class U> class VisitReturnData;
template <class T> struct WeightedModifier;

template <class T, class U>
class VisitReturnData : public WeightedModifierVisitor<T> {
    VisitReturnData(const VisitReturnData<T, BSTAlignedScrapArrayAllocator<16>::Allocator> &);
public:
    VisitReturnData(BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator> & arData, WeightedModifier<T> MovementPlannerAgentReturnDataSmallDelta::* apData);
    virtual bool GetFirst(WeightedModifier<T> & arRetModifier);
    virtual bool GetNext(WeightedModifier<T> & arRetModifier);
private:
    const VisitReturnData<T, BSTAlignedScrapArrayAllocator<16>::Allocator> & operator=(const VisitReturnData<T, BSTAlignedScrapArrayAllocator<16>::Allocator> &);
    BSTArray<MovementPlannerAgentReturnDataSmallDelta, BSTAlignedScrapArrayAllocator<16>::Allocator> & rData;
    unsigned int iIndex;
    WeightedModifier<T> MovementPlannerAgentReturnDataSmallDelta::* pData;
};

namespace `anonymous-namespace' {

struct VelocitySample {
private:
    VelocitySample(const `anonymous-namespace'::VelocitySample &);
public:
    VelocitySample(float, float, bool);
private:
    const `anonymous-namespace'::VelocitySample & operator=(const `anonymous-namespace'::VelocitySample &);
public:
    float fHeading;  // 0x0
    float fSpeed;  // 0x4
    bool bCheckObstacles;  // 0x8
};

}  // namespace `anonymous-namespace'
