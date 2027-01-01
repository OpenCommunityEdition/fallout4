#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpLinearSurfaceVelocity(hkFinishLoadedObjectFlag);
    hknpLinearSurfaceVelocity(const hkVector4f &, hknpSurfaceVelocity::Space, hknpLinearSurfaceVelocity::ProjectMethod);
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;
    static const hkInternalClassMember Members[0];
    hkEnum<hknpSurfaceVelocity::Space, unsigned char> m_space;  // 0x10
    hkEnum<hknpLinearSurfaceVelocity::ProjectMethod, unsigned char> m_projectMethod;  // 0x11
    float m_maxVelocityScale;  // 0x14
    hkVector4f m_velocityMeasurePlane;  // 0x20
    hkVector4f m_velocity;  // 0x30
};
