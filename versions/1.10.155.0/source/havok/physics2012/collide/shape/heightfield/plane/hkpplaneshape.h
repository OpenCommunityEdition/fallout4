#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/heightfield/hkpheightfieldshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpCdBody;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpPlaneShape : public hkpHeightFieldShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpPlaneShape);
    static const hkClass &staticClass();
    hkpPlaneShape(hkFinishLoadedObjectFlag);
    hkpPlaneShape(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkpPlaneShape(const hkVector4f &, const hkAabb &);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual void castSphere(const hkpHeightFieldShape::hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual void collideSpheres(const hkpHeightFieldShape::CollideSpheresInput &, hkVector4f *) const;
    const hkVector4f &getPlane() const;
    const hkVector4f &getAabbCenter() const;
    const hkVector4f &getAabbHalfExtents() const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_plane;
    hkVector4f m_aabbCenter;
    hkVector4f m_aabbHalfExtents;
};
