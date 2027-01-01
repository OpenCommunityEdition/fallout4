#pragma once
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

class hclPointContactPlanesShape;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

class hclPointContactPlanesShape : public hclShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclPointContactPlanesShape);
    hclPointContactPlanesShape(hkFinishLoadedObjectFlag flag) : hclShape(flag) {}
    hclPointContactPlanesShape() : hclShape(HCL_SHAPE_TYPE_POINT_CONTACT_PLANES) {}
    hclPointContactPlanesShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    hkVector4f * m_contactPlanes;  // 0x18
};
