#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandle.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkptypedbroadphasehandle.h"
#include "havok/physics2012/dynamics/phantom/hkpsimpleshapephantom.h"
#include "havok/source/physics2012/dynamics/phantom/hkpsimpleshapephantom.h"

hkpSimpleShapePhantom::~hkpSimpleShapePhantom() {
}

hkpPhantomType hkpSimpleShapePhantom::getType() const {
    return HK_PHANTOM_SIMPLE_SHAPE;
}

hkBool hkpSimpleShapePhantom::OrderByUid::operator()(const hkpSimpleShapePhantom::CollisionDetail &arCollisionDetail,
                                                   const hkpSimpleShapePhantom::CollisionDetail &arCollisionDetail2) {
    return hkBool(arCollisionDetail.m_collidable->m_broadPhaseHandle.m_id < arCollisionDetail2.m_collidable->m_broadPhaseHandle.m_id);
}
