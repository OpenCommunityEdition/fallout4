#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclTaperedCapsuleShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
struct hkInternalClassMember;

class hclTaperedCapsuleShape : public hclShape {
public:
    struct BoundingVolume {
        BoundingVolume(const hclTaperedCapsuleShape &, const hkSimdFloat32 &, const hkTransformf &);
        unsigned int containsPoint(const hkVector4f &arVector4f) const { return m_aabb.containsPoint(arVector4f); }
        hkAabb m_aabb;  // 0x0
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclTaperedCapsuleShape);
    static const hkClass & staticClass();
    hclTaperedCapsuleShape(hkFinishLoadedObjectFlag flag) : hclShape(flag) {}
    hclTaperedCapsuleShape(const hkVector4f &, const hkVector4f &, float, float);
    const hkVector4f & getSmall() const { return m_small; }
    const hkVector4f & getBig() const { return m_big; }
    float getSmallRadius() const { return m_smallRadius; }
    float getBigRadius() const { return m_bigRadius; }
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    hclTaperedCapsuleShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual hclShape *createTransformedShapeVirtual(const hkTransformf &arTransformf, hclShape::hclShapeBufferStorage &arHclShapeBufferStorage) const {
        return createTransformedShape(arTransformf, arHclShapeBufferStorage);
    }
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
private:
    static void _getClosestPointToSphere(const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, hkVector4f &, hkSimdFloat32 &);
    hkSimdFloat32 _getDistanceToSurface(const hkVector4f &, hkVector4f &, hkVector4f &) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_small;  // 0x20
    hkVector4f m_big;  // 0x30
    hkVector4f m_coneApex;  // 0x40
    hkVector4f m_coneAxis;  // 0x50
    hkVector4f m_lVec;  // 0x60
    hkVector4f m_dVec;  // 0x70
    hkVector4f m_tanThetaVecNeg;  // 0x80
    float m_smallRadius;  // 0x90
    float m_bigRadius;  // 0x94
    float m_l;  // 0x98
    float m_d;  // 0x9c
    float m_cosTheta;  // 0xa0
    float m_sinTheta;  // 0xa4
    float m_tanTheta;  // 0xa8
    float m_tanThetaSqr;  // 0xac
};
