#include <xmmintrin.h>
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"
#include "havok/source/physics/physics/hknptypes.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }

hknpCharacterProxyInternals *hknpCharacterProxy::getInternals(hknpCharacterProxy *apHknpCharacterProxy) {
    return static_cast<hknpCharacterProxyInternals *>(apHknpCharacterProxy);
}

hknpCharacterProxy::~hknpCharacterProxy() {
    if (m_world)
        m_world->m_signals.m_postSolve.unsubscribeAll(this);
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->removeReference();
    getInternals(this)->removePhantom();
    const_cast<hknpShape *>(m_shape)->removeReference();
    if (m_world)
        m_world->removeReference();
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

void hknpCharacterProxy::setShape(const hknpShape *shape) {
    const_cast<hknpShape *>(shape)->addReference();
    if (m_bodyId.isValid())
        m_world->setBodyShape(m_bodyId, shape);
    if (m_shape)
        const_cast<hknpShape *>(m_shape)->removeReference();
    m_shape = shape;
    const_cast<hknpShape *>(shape)->calcAabb(*reinterpret_cast<const hkTransformf *>(&g_vectorfConstants[29]), m_aabb);
    hknpCharacterProxyInternals *internals = getInternals(this);
    for (int i = 0; i < m_manifold.getSize(); ++i)
        internals->fireContactRemoved(m_manifold[i]);
    m_manifold.clear();
    internals->fireShapeChanged(shape);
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
