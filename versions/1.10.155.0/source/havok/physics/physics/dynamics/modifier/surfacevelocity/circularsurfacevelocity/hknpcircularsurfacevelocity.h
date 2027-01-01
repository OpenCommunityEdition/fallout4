#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkInternalClassMember;

class hknpCircularSurfaceVelocity : public hknpSurfaceVelocity {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCircularSurfaceVelocity(hkFinishLoadedObjectFlag);
    hknpCircularSurfaceVelocity(const hkVector4f &, const hkVector4f &);
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;
    static const hkInternalClassMember Members[0];
    hkBool m_velocityIsLocalSpace;  // 0x10
    hkVector4f m_pivot;  // 0x20
    hkVector4f m_angularVelocity;  // 0x30
};
