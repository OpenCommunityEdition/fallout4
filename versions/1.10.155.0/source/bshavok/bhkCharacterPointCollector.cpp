#include "bshavok/bhkcharacterpointcollector.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

bool bhkCharacterPointCollector::FindBodyIdCollisionFunc::operator()(const bhkCharacterPointCollector::CollisionData &arData,
                                                                   const hknpBodyId &arBodyId) const {
    return arData.Point.m_hitBodyInfo.m_bodyId.value() == arBodyId.value();
}

void bhkCharacterPointCollector::addHit(const hknpCollisionResult &arEvent) {
    addHit(arEvent, true);
}
