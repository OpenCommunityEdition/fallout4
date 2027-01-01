#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/heightfield/hkpsphererepshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkpCdBody;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpMultiSphereShape : public hkpSphereRepShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMultiSphereShape);
    static const hkClass &staticClass();
    hkpMultiSphereShape(hkFinishLoadedObjectFlag);
    hkpMultiSphereShape(const hkVector4f *, int);
    const hkVector4f *getSpheres() const { return m_spheres; }
    int getNumSpheres() const { return m_numSpheres; }
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    static const hkInternalClassMember Members[];
protected:
    int m_numSpheres;
    hkVector4f m_spheres[8];
};
