#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclConvexPlanesShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;

class hclConvexPlanesShape : public hclShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclConvexPlanesShape);
    static const hkClass & staticClass();
    hclConvexPlanesShape(hkFinishLoadedObjectFlag flag) : hclShape(flag), m_planeEquations(flag) {}
    hclConvexPlanesShape(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkAabb &, const hkVector4f &);
    hclConvexPlanesShape(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    virtual ~hclConvexPlanesShape();
    void getDisplayGeometry(hkGeometry &) const;
    const hkAabb & getLocalAabb() const;
    hclConvexPlanesShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape *createTransformedShapeVirtual(const hkTransformf &arTransformf, hclShape::hclShapeBufferStorage &arHclShapeBufferStorage) const {
        return createTransformedShape(arTransformf, arHclShapeBufferStorage);
    }
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    static const hkInternalClassMember Members[0];
private:
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planeEquations;  // 0x18
    hkTransformf m_localFromWorld;  // 0x30
    hkTransformf m_worldFromLocal;  // 0x70
    hkAabb m_objAabb;  // 0xb0
    hkVector4f m_geomCentroid;  // 0xd0
};
