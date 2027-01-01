#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisioninput.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent/miscagent/phantom/hkpphantomagent.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"
#include "havok/source/physics2012/collide/shape/misc/phantomcallback/hkpphantomcallbackshape.h"

void hkpPhantomAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    if (m_bodyTypeA == hkcdShapeType::PHANTOM_CALLBACK)
        m_shapeA->phantomLeaveEvent(m_collidableA, m_collidableB);
    if (m_bodyTypeB == hkcdShapeType::PHANTOM_CALLBACK)
        m_shapeB->phantomLeaveEvent(m_collidableB, m_collidableA);
    delete this;
}

void hkpPhantomAgent::processCollision(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                       const hkpProcessCollisionInput &arProcessCollisionInput,
                                       hkpProcessCollisionOutput &arProcessCollisionOutput) {}

void hkpPhantomAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                      hkpCdBodyPairCollector &arCdBodyPairCollector) {
    arCdBodyPairCollector.addCdBodyPair(arCdBody, arCdBody2);
}

void hkpPhantomAgent::staticGetPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                            const hkpCollisionInput &arCollisionInput, hkpCdBodyPairCollector &arCdBodyPairCollector) {
    arCdBodyPairCollector.addCdBodyPair(arCdBody, arCdBody2);
}

void hkpPhantomAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                       hkpCdPointCollector &arCdPointCollector) {}

void hkpPhantomAgent::staticGetClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                             const hkpCollisionInput &arCollisionInput, hkpCdPointCollector &arCdPointCollector) {}

void hkpPhantomAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                 const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                                 hkpCdPointCollector *apCdPointCollector) {}

void hkpPhantomAgent::staticLinearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                       const hkpLinearCastCollisionInput &arLinearCastCollisionInput,
                                       hkpCdPointCollector &arCdPointCollector, hkpCdPointCollector *apCdPointCollector) {}
