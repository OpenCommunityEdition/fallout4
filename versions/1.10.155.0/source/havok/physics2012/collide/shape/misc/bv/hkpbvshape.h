#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpBvShape : public hkpShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvShape);
    static const hkClass &staticClass();
    hkpBvShape(hkFinishLoadedObjectFlag);
    hkpBvShape(const hkpShape *, const hkpShape *);
    virtual ~hkpBvShape();
    virtual const hkpShapeContainer *getContainer() const;
    const hkpShape *getBoundingVolumeShape() const { return m_boundingVolumeShape; }
    const hkpShape *getChildShape() const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    static const hkInternalClassMember Members[];
    const hkpShape *m_boundingVolumeShape;
    hkpSingleShapeContainer m_childShape;
};
