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

class hkpCylinderShape : public hkpConvexShape {
public:
    enum VertexIdEncoding {
        VERTEX_ID_ENCODING_IS_BASE_A_SHIFT = 7,
        VERTEX_ID_ENCODING_SIN_SIGN_SHIFT = 6,
        VERTEX_ID_ENCODING_COS_SIGN_SHIFT = 5,
        VERTEX_ID_ENCODING_IS_SIN_LESSER_SHIFT = 4,
        VERTEX_ID_ENCODING_VALUE_MASK = 15,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpCylinderShape);
    static const hkClass &staticClass();
    virtual int getSize() const { return 112; }
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const { return 112; }
    hkpCylinderShape(hkFinishLoadedObjectFlag);
    hkpCylinderShape(const hkVector4f &, const hkVector4f &, float, float);
    hkpCylinderShape();
    static hkpCylinderShape *createInPlace(unsigned char *&, const hkVector4f &, const hkVector4f &, float, float);
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    virtual void convertVertexIdsToVertices(const unsigned short *, int, hkcdVertex *) const;
    virtual void getCentre(hkVector4f &) const;
    virtual int getNumCollisionSpheres() const { return 18; }
    virtual const hkSphere *getCollisionSpheres(hkSphere *) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    const hkVector4f *getVertices() const { return &m_vertexA; }
    const hkVector4f &getVertex(int) const;
    template <int I>
    const hkVector4f &getVertex() const {
        return (&m_vertexA)[I];
    }
    void setVertex(int, const hkVector4f &);
    template <int I>
    void setVertex(const hkVector4f &vertex) {
        (&m_vertexA)[I] = vertex;
    }
    float getCylinderRadius() const;
    void setCylinderRadius(const float);
    float getCylinderBaseRadiusFactorForHeightfieldCollisions(float);
    void setCylinderBaseRadiusFactorForHeightfieldCollisions(float);
    void presetPerpendicularVector();
    static void setNumberOfVirtualSideSegments(int);
    virtual void getFirstVertex(hkVector4f &) const;
    static void initRoundUpThreshold();
private:
    void decodeVertexId(unsigned short, hkVector4f &) const;
public:
    static const hkInternalClassMember Members[];
private:
    static float s_virtualTesselationParameter;
    static float s_virtualTesselationParameterInv;
    static float s_intRoundUpThreshold;
protected:
    float m_cylRadius;
    float m_cylBaseRadiusFactorForHeightFieldCollisions;
    hkVector4f m_vertexA;
    hkVector4f m_vertexB;
    hkVector4f m_perpendicular1;
    hkVector4f m_perpendicular2;
};
