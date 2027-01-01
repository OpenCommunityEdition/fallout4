#pragma once
#include "bshavok/bhkcollisionfilter.h"
#include "havok/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class Actor;
class SpecificItemCollector;
struct hknpCollisionResult;

class SpecificItemCollector : public hknpClosestHitCollector {
    SpecificItemCollector(const SpecificItemCollector &arFilter);
public:
    SpecificItemCollector(Actor *arFilter);
    SpecificItemCollector(CFilter &arFilter);
    virtual void addHit(const hknpCollisionResult &hit);
    void SetMinHitFraction(float);
protected:
    void Init(CFilter &arFilter);
private:
    SpecificItemCollector &operator=(const SpecificItemCollector &);
protected:
    CFilter iFilter;
    float fMinHitFraction;
};
