#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkInternalClassMember;

class hknpCircularSurfaceVelocity : public hknpSurfaceVelocity {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpCircularSurfaceVelocity);
    static const hkClass &staticClass();
    hknpCircularSurfaceVelocity(hkFinishLoadedObjectFlag flag) : hknpSurfaceVelocity(flag) {}
    hknpCircularSurfaceVelocity(const hkVector4f &, const hkVector4f &);
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;
    static const hkInternalClassMember Members[];
    hkBool m_velocityIsLocalSpace;
    hkVector4f m_pivot;
    hkVector4f m_angularVelocity;
};
