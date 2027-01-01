#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

class hclPlaneShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
struct hkInternalClassMember;

class hclPlaneShape : public hclShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclPlaneShape(hkFinishLoadedObjectFlag);
    hclPlaneShape(const hkVector4f &);
    const hkVector4f & getPlaneEquation() const;
    hclPlaneShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_planeEquation;  // 0x20
};
