#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/convex/hkpconvexshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSphere;
class hkTransformf;
class hkVector4fComparison;
class hkcdVertex;
struct hkInternalClassMember;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpTriangleShape : public hkpConvexShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpTriangleShape);
    static const hkClass &staticClass();
    virtual int getSize() const { return 112; }
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const { return 112; }
    hkpTriangleShape(const hkVector4f &v0, const hkVector4f &v1, const hkVector4f &v2, float radius);
    hkpTriangleShape(float, unsigned short, hkpWeldingUtility::WeldingType);
    hkpTriangleShape(hkFinishLoadedObjectFlag);
    static hkpTriangleShape *createInPlace(unsigned char *&, float, hkpWeldingUtility::WeldingType, unsigned short);
    const hkVector4f *getVertices() const { return &m_vertexA; }
    const hkVector4f &getVertex(int) const;
    template <int I>
    const hkVector4f &getVertex() const {
        return (&m_vertexA)[I];
    }
    hkVector4f &getVertex(int);
    void setVertex(int, const hkVector4f &);
    template <int I>
    void setVertex(const hkVector4f &vertex) {
        (&m_vertexA)[I] = vertex;
    }
    unsigned short getWeldingInfo() const { return m_weldingInfo; }
    void setWeldingInfo(unsigned short);
    hkpWeldingUtility::WeldingType getWeldingType() const;
    void setWeldingType(hkpWeldingUtility::WeldingType);
    bool isExtruded() const { return m_isExtruded != 0; }
    const hkVector4f &getExtrusion() const;
    void setExtrusion(const hkVector4f &);
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual int weldContactPoint(unsigned short *, unsigned char &, hkVector4f &, const hkTransformf *, const hkpConvexShape *, const hkTransformf *, hkVector4f &) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const { return (m_isExtruded + 1) * 3; }
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual hkVector4fComparison castRayBundle(const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &) const;
    virtual void getFirstVertex(hkVector4f &) const;
    static const hkInternalClassMember Members[];
protected:
    unsigned short m_weldingInfo;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
    unsigned char m_isExtruded;
    hkVector4f m_vertexA;
    hkVector4f m_vertexB;
    hkVector4f m_vertexC;
    hkVector4f m_extrusion;
};
