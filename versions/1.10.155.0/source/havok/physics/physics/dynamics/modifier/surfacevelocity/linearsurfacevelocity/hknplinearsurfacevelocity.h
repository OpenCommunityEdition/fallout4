#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkInternalClassMember;

class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity {
public:
    enum ProjectMethod {
        VELOCITY_PROJECT,
        VELOCITY_RESCALE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpLinearSurfaceVelocity);
    static const hkClass &staticClass();
    hknpLinearSurfaceVelocity(hkFinishLoadedObjectFlag flag) : hknpSurfaceVelocity(flag) {}
    hknpLinearSurfaceVelocity(const hkVector4f &, hknpSurfaceVelocity::Space, ProjectMethod);
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;
    static const hkInternalClassMember Members[];
    hkEnum<hknpSurfaceVelocity::Space, unsigned char> m_space;
    hkEnum<ProjectMethod, unsigned char> m_projectMethod;
    float m_maxVelocityScale;
    hkVector4f m_velocityMeasurePlane;
    hkVector4f m_velocity;
};
