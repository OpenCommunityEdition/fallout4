#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "havok/source/physics/physics/hknptypes.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

hknpCharacterProxyInternals *hknpCharacterProxy::getInternals(hknpCharacterProxy *apHknpCharacterProxy) {
    return static_cast<hknpCharacterProxyInternals *>(apHknpCharacterProxy);
}

bool hknpCharacterProxyInternals::QueryCollector::hasHit() const {
    return m_collector->hasHit();
}

int hknpCharacterProxyInternals::QueryCollector::getNumHits() const {
    return m_collector->getNumHits();
}

const hknpCollisionResult *hknpCharacterProxyInternals::QueryCollector::getHits() const {
    return m_collector->getHits();
}

void hknpCharacterProxy::getAabb(hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(m_transform, m_aabb, arAabb);
}

void hknpCharacterProxyInternals::removePhantom() {
    if (m_bodyId.value() != 0x7FFFFFFF) {
        if (m_world)
            m_world->destroyBodies(&m_bodyId, 1, hknpActivationMode::ACTIVATE);
        m_bodyId = 0x7FFFFFFF;
    }
}

void hknpCharacterProxyInternals::updatePhantom() {
    if (m_bodyId.value() != 0x7FFFFFFF)
        m_world->setBodyTransform(m_bodyId, m_transform, hknpActivationBehavior::ACTIVATE);
}
