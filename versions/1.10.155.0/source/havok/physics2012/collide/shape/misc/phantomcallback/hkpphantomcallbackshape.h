#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpCdBody;
class hkpCollidable;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpPhantomCallbackShape : public hkpShape {
public:
    virtual void phantomEnterEvent(const hkpCollidable *, const hkpCollidable *, const hkpCollisionInput &) = 0;
    virtual void phantomLeaveEvent(const hkpCollidable *, const hkpCollidable *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhantomCallbackShape);
    static const hkClass &staticClass();
    hkpPhantomCallbackShape(hkFinishLoadedObjectFlag);
    hkpPhantomCallbackShape();
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    static const hkInternalClassMember Members[];
};
