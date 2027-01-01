#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
struct hkInternalClassMember;

class hkpHeightFieldShape : public hkpShape {
public:
    struct CollideSpheresInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollideSpheresInput);
        hkSphere *m_spheres;
        int m_numSpheres;
        float m_tolerance;
    };
    struct hkpSphereCastInput : public hkpShapeRayCastInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSphereCastInput);
        float m_radius;
        float m_maxExtraPenetration;
    };
    typedef hkVector4f SphereCollisionOutput;
    virtual void collideSpheres(const CollideSpheresInput &, hkVector4f *) const = 0;
    virtual void castSphere(const hkpSphereCastInput &, const hkpCdBody &, hkpRayHitCollector &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpHeightFieldShape);
    static const hkClass &staticClass();
    hkpHeightFieldShape(hkFinishLoadedObjectFlag flag) : hkpShape(flag) {}
    hkpHeightFieldShape(hkcdShapeType::ShapeTypeEnum);
    static const hkInternalClassMember Members[];
};
