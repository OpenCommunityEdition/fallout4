#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclConvexGeometryShape;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkStridedVertices;

class hclConvexGeometryShape : public hclShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclConvexGeometryShape);
    static const hkClass & staticClass();

    hclConvexGeometryShape(hkFinishLoadedObjectFlag flag)
        : hclShape(flag), m_tetrahedraGrid(flag), m_gridCells(flag), m_tetrahedraEquations(flag) {}

    hclConvexGeometryShape(const hkGeometry &, unsigned short);
    virtual ~hclConvexGeometryShape();
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool);
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, bool);
    void getGeometry(hkGeometry &) const;
    const hkAabb & getLocalAabb() const;
    hclConvexGeometryShape * createTransformedShape(const hkTransformf &, hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    virtual hclShape *createTransformedShapeVirtual(const hkTransformf &arTransformf, hclShape::hclShapeBufferStorage &arHclShapeBufferStorage) const {
        return createTransformedShape(arTransformf, arHclShapeBufferStorage);
    }
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
private:
    unsigned int _getGridIndex(const hkVector4f &) const;
public:
    static const hkInternalClassMember Members[0];
private:
    hkArray<unsigned short, hkContainerHeapAllocator> m_tetrahedraGrid;  // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_gridCells;  // 0x28
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_tetrahedraEquations;  // 0x38
    hkTransformf m_localFromWorld;  // 0x50
    hkTransformf m_worldFromLocal;  // 0x90
    hkAabb m_objAabb;  // 0xd0
    hkVector4f m_geomCentroid;  // 0xf0
    hkVector4f m_invCellSize;  // 0x100
    unsigned short m_gridRes;  // 0x110
};
