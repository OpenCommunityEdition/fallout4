#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/collide/filter/defaultconvexlist/hkpdefaultconvexlistfilter.h"
#include "havok/physics2012/collide/filter/hkpconvexlistfilter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkpConvexListFilter::ConvexListCollisionType hkpDefaultConvexListFilter::getConvexListCollisionType(const hkpCdBody &arCdBody,
    const hkpCdBody &arCdBody2, const hkpCollisionInput &arCollisionInput) const {
    return static_cast<hkpConvexListFilter::ConvexListCollisionType>((arCollisionInput.m_dispatcher->m_hasAlternateType[arCdBody2.m_shape->m_type] >> 22) & 1);
}
