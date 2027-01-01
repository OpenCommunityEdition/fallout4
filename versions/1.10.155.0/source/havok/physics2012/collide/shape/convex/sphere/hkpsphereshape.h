#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkVector4f;
class hkVector4fComparison;
class hkcdVertex;
struct hkInternalClassMember;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpSphereShape : public hkpConvexShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSphereShape);
    static const hkClass &staticClass();
    virtual int getSize() const { return 56; }
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const { return 56; }
    hkpSphereShape(hkFinishLoadedObjectFlag);
    hkpSphereShape(float);
    hkpSphereShape();
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const { return 1; }
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual hkVector4fComparison castRayBundle(const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &) const;
    virtual void getFirstVertex(hkVector4f &) const;
    static const hkInternalClassMember Members[];
    unsigned int m_pad16[3];
};
