#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class Hazard;
struct SpawnData;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

class CheckHazardLimitVisitor {
public:
    CheckHazardLimitVisitor(const SpawnData &);
    Hazard * QOldestHazard() const;
    unsigned int QCount() const;
    BSContainer::ForEachResult operator()(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >);
private:
    const SpawnData * pSpawnData;  // 0x0
    Hazard * pOldestHazard;  // 0x8
    unsigned int uiCount;  // 0x10
};

class RadiusCheckVisitor {
public:
    RadiusCheckVisitor(const SpawnData &);
    bool QResult() const;
    BSContainer::ForEachResult operator()(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >);
private:
    const SpawnData * pSpawnData;  // 0x0
    bool bResult;  // 0x8
};

}  // namespace `anonymous-namespace'

class FindTargetsHighProcessVisitor {
public:
    FindTargetsHighProcessVisitor(Hazard * apHazard);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & hActor);
private:
    Actor * pSourceActor;  // 0x0
    Hazard * pHazard;  // 0x8
    float fRadius;  // 0x10
    float fRadiusSquared;  // 0x14
};
