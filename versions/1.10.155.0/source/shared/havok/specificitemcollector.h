#pragma once
#include "bshavok/bhkcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class Actor;
class SpecificItemCollector;
struct hknpCollisionResult;

class SpecificItemCollector : public hknpClosestHitCollector {
    SpecificItemCollector(const SpecificItemCollector & arFilter);
public:
    SpecificItemCollector(Actor * arFilter);
    SpecificItemCollector(CFilter & arFilter);
    virtual void addHit(const hknpCollisionResult & hit);
    void SetMinHitFraction(float);
protected:
    void Init(CFilter & arFilter);
private:
    SpecificItemCollector & operator=(const SpecificItemCollector &);
protected:
    CFilter iFilter;  // 0x90
    float fMinHitFraction;  // 0x94
};
