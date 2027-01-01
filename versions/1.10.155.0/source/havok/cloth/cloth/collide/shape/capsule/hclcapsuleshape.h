#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

class hclCapsuleShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
struct hkInternalClassMember;

class hclCapsuleShape : public hclShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclCapsuleShape);
    static const hkClass & staticClass();
    hclCapsuleShape(hkFinishLoadedObjectFlag flag) : hclShape(flag) {}
    hclCapsuleShape(const hkVector4f &, const hkVector4f &, float);
    const hkVector4f & getStart() const { return m_start; }
    const hkVector4f & getEnd() const { return m_end; }
    float getRadius() const { return m_radius; }
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    hclCapsuleShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
protected:
    void init(const hkVector4f &, const hkVector4f &, float);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_start;  // 0x20
    hkVector4f m_end;  // 0x30
    hkVector4f m_dir;  // 0x40
    float m_radius;  // 0x50
    float m_capLenSqrdInv;  // 0x54
};
