#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandle.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkptypedbroadphasehandle.h"
#include "havok/physics2012/dynamics/phantom/hkpaabbphantom.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomoverlaplistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics2012/dynamics/phantom/hkpaabbphantom.h"

hkpAabbPhantom::~hkpAabbPhantom() {
}

hkpPhantomType hkpAabbPhantom::getType() const {
    return HK_PHANTOM_AABB;
}

void hkpAabbPhantom::calcAabb(hkAabb &arAabb) {
    arAabb = m_aabb;
}

void hkpAabbPhantom::setAabb(const hkAabb &arAabb) {
    m_aabb = arAabb;
    updateBroadPhase(m_aabb);
}

void hkpAabbPhantom::addOverlappingCollidable(hkpCollidable *apCollidable) {
    if (fireCollidableAdded(apCollidable) == HK_COLLIDABLE_ACCEPT) {
        m_overlappingCollidables.pushBack(apCollidable);
        m_orderDirty = true;
    }
}

hkBool hkpAabbPhantom::OrderByUid::operator()(const hkpCollidable *apCollidable, const hkpCollidable *apCollidable2) {
    return hkBool(apCollidable->m_broadPhaseHandle.m_id < apCollidable2->m_broadPhaseHandle.m_id);
}
