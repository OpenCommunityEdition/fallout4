#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkcdVertex;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpBoxShape : public hkpConvexShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBoxShape);
    static const hkClass &staticClass();
    virtual int getSize() const { return 64; }
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const { return 64; }
    hkpBoxShape(hkFinishLoadedObjectFlag);
    hkpBoxShape(const hkVector4f &, float);
    hkpBoxShape();
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const { return 8; }
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    const hkVector4f &getHalfExtents() const { return m_halfExtents; }
    void setHalfExtents(const hkVector4f &);
    virtual ~hkpBoxShape();
    virtual void getFirstVertex(hkVector4f &) const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_halfExtents;
};
