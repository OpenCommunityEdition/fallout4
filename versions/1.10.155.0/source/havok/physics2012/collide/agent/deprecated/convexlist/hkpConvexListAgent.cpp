#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/convexagent/gjk/hkpgskfagent.h"
#include "havok/physics2012/collide/agent/deprecated/convexlist/hkpconvexlistagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"
#include "havok/source/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"

void hkpConvexListAgent::removePoint(unsigned short ausValue) {
    if (m_inGskMode)
        hkpGskfAgent::removePoint(ausValue);
}

void hkpConvexListAgent::commitPotential(unsigned short ausValue) {
    if (m_inGskMode)
        hkpGskfAgent::commitPotential(ausValue);
}

void hkpConvexListAgent::createZombie(unsigned short ausValue) {
    if (m_inGskMode)
        hkpGskfAgent::createZombie(ausValue);
}

void hkpConvexListAgent::getClosestPoints(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                          hkpCdPointCollector &arCdPointCollector) {
    staticGetClosestPoints(arCdBody, arCdBody2, arCollisionInput, arCdPointCollector);
}

void hkpConvexListAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput,
                                         hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}

void hkpConvexListAgent::linearCast(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                    const hkpLinearCastCollisionInput &arLinearCastCollisionInput, hkpCdPointCollector &arCdPointCollector,
                                    hkpCdPointCollector *apCdPointCollector) {
    staticLinearCast(arCdBody, arCdBody2, arLinearCastCollisionInput, arCdPointCollector, apCdPointCollector);
}
