#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpTransformShape : public hkpShape {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpTransformShape);
    hkpTransformShape(hkFinishLoadedObjectFlag);
    hkpTransformShape(const hkpShape *, const hkTransformf &);
    hkpTransformShape();
    const hkpShape *getChildShape() const { return m_childShape.getChild(); }
    const hkTransformf &getTransform() const { return m_transform; }
    const hkQuaternionf &getRotation() const { return m_rotation; }
    void setTransform(const hkTransformf &);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual float getMaximumProjection(const hkVector4f &) const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    void getChildShapeFromPpu() const;
    static const hkInternalClassMember Members[];
protected:
    hkpSingleShapeContainer m_childShape;
    int m_childShapeSize;
    hkQuaternionf m_rotation;
    hkTransformf m_transform;
};
