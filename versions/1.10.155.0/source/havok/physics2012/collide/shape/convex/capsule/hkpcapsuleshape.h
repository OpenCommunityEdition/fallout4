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

class hkpCapsuleShape : public hkpConvexShape {
public:
    enum RayHitType {
        HIT_CAP0,
        HIT_CAP1,
        HIT_BODY,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpCapsuleShape);
    static const hkClass &staticClass();
    virtual int getSize() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    hkpCapsuleShape(hkFinishLoadedObjectFlag);
    hkpCapsuleShape(const hkVector4f &, const hkVector4f &, float);
    hkpCapsuleShape();
    static hkpCapsuleShape *createInPlace(unsigned char *&, const hkVector4f &, const hkVector4f &, float);
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const;
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    const hkVector4f *getVertices() const;
    const hkVector4f &getVertex(int) const;
    template <int I>
    const hkVector4f &getVertex() const {
        return (&m_vertexA)[I];
    }
    void setVertex(int, const hkVector4f &);
    virtual void getFirstVertex(hkVector4f &) const;
    static void closestPointLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static void closestInfLineSegInfLineSeg(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float &, float &, float &, hkVector4f &, hkVector4f &);
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_vertexA;
    hkVector4f m_vertexB;
};
