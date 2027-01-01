#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkVector4f;
class hkVector4fComparison;
class hkcdVertex;
class hkpCdBody;
class hkpConvexShape;
class hkpRayHitCollector;
struct hkInternalClassMember;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpShapeBase : public hkcdShape {
public:
    virtual bool isConvex() const { return false; }
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual hkVector4fComparison castRayBundle(const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual int weldContactPoint(unsigned short *, unsigned char &, hkVector4f &, const hkTransformf *, const hkpConvexShape *, const hkTransformf *, hkVector4f &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpShapeBase);
    static const hkClass &staticClass();
    hkpShapeBase(hkFinishLoadedObjectFlag);
    hkpShapeBase(hkcdShapeType::ShapeTypeEnum);
    hkpShapeBase();
    bool isBvTree() const;
    bool isCollection() const;
    static const hkInternalClassMember Members[];
};
