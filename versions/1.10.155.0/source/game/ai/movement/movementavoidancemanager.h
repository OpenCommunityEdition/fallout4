#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementavoidancemanager.h"

class Actor;
class BSTArrayHeapAllocator;
class MovementAvoidanceManager;
class MovementAvoidancePriority;
class NiPoint3;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class MovementAvoidanceManager : public IMovementAvoidanceManager, public BSTSingletonSDM<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer> {
public:
    MovementAvoidanceManager();
    virtual ~MovementAvoidanceManager();
    void Update();
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3 & arLocation, float afRadius, IMovementAvoidanceManager::AvoidanceData * apRetArray, unsigned int auiMaxToReturn) const;
    virtual void GetAvoidancePriority(const unsigned int aFormIDC, const float aHeightC, const float aSpeedC, MovementAvoidancePriority & arRetPriority) const;
    virtual void GetAvoidancePriority(const unsigned int aFormIDC, MovementAvoidancePriority & arRetPriority) const;
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const;
private:
    void GetAvoidancePriorityHelper(const Actor & arActorC, const unsigned int aFormIDC, const float aHeightC, const float aSpeedC, MovementAvoidancePriority & arRetPriority) const;
    BSSpinLock Lock;  // 0xc
    BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator> HighActors;  // 0x18
};
