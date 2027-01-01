#pragma once
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"

class hclSphereShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;

class hclSphereShape : public hclShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclSphereShape(hkFinishLoadedObjectFlag);
    hclSphereShape(const hkSphere &);
    const hkSphere & getSphere() const;
    hclSphereShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape * createTransformedShapeVirtual(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    static void _getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, hkVector4f &, hkSimdFloat32 &);
    static void _getClosestPoint4(const hkVector4f *, const hkVector4f &, const hkSimdFloat32 &, const hkVector4f &, hkVector4f *, hkVector4f *, hkVector4f &);
    static const hkInternalClassMember Members[0];
protected:
    hkSphere m_sphere;  // 0x20
};
