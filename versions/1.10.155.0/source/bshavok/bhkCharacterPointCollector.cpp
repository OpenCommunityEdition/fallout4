#include "bshavok/bhkcharacterpointcollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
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

bool bhkCharacterPointCollector::causesRejection(const hknpCollisionResult &arPointA, const hknpCollisionResult &arPointB) {
    if (arPointA.m_queryBodyInfo.m_shapeUserData == 1 && arPointB.m_queryBodyInfo.m_shapeUserData != 1) {
        hkVector4f bToA;
        bToA.setSub(arPointA.m_position, arPointB.m_position);
        bool bpointBRejected = bToA.dot<3>(arPointA.m_normal).getReal() > 0.0f ? true : false;
        return bpointBRejected;
    }
    return false;
}
