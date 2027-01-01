#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandle.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkptypedbroadphasehandle.h"
#include "havok/source/physics2012/dynamics/phantom/hkpcachingshapephantom.h"

hkpPhantomType hkpCachingShapePhantom::getType() const {
    return HK_PHANTOM_CACHING_SHAPE;
}

hkBool hkpCachingShapePhantom::OrderByUid::operator()(const hkpCachingShapePhantom::CollisionDetail &arCollisionDetail,
                                                    const hkpCachingShapePhantom::CollisionDetail &arCollisionDetail2) {
    return hkBool(arCollisionDetail.m_collidable->m_broadPhaseHandle.m_id < arCollisionDetail2.m_collidable->m_broadPhaseHandle.m_id);
}
