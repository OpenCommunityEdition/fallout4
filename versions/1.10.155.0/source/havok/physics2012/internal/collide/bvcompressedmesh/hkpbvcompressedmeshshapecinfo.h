#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape.h"

class hkQsTransformf;
class hkStringPtr;
class hkVector4f;
class hkpConvexShape;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class U> class hkArray;

class hkpBvCompressedMeshShapeCinfo {
public:
    virtual ~hkpBvCompressedMeshShapeCinfo();
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f &) const = 0;
    virtual void getIndices(int, int *) const = 0;
    virtual unsigned int getTriangleCollisionFilterInfo(int) const;
    virtual unsigned int getTriangleUserData(int) const;
    virtual void getTriangleUserString(int, hkStringPtr &) const;
    virtual int getNumConvexShapes() const = 0;
    virtual void getConvexShape(int, const hkpConvexShape *&, hkQsTransformf &) const = 0;
    virtual unsigned int getConvexShapeCollisionFilterInfo(int) const;
    virtual unsigned int getConvexShapeUserData(int) const;
    virtual void getConvexShapeUserString(int, hkStringPtr &) const;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBvCompressedMeshShapeCinfo);
    hkpBvCompressedMeshShapeCinfo();
    void getVertices(int, hkVector4f *) const;
    hkEnum<hkpBvCompressedMeshShape::PerPrimitiveDataMode, unsigned char> m_collisionFilterInfoMode;
    hkEnum<hkpBvCompressedMeshShape::PerPrimitiveDataMode, unsigned char> m_userDataMode;
    float m_convexRadius;
    float m_vertexWeldingTolerance;
    float m_maxConvexShapeError;
    float m_maxVerticesError;
    hkpWeldingUtility::WeldingType m_weldingType;
    hkBool m_weldOpenEdges;
    hkBool m_preserveVertexOrder;
    hkArray<unsigned int, hkContainerHeapAllocator> *m_triangleIndexToShapeKeyMap;
    hkArray<unsigned int, hkContainerHeapAllocator> *m_convexShapeIndexToShapeKeyMap;
};

class hkpDefaultBvCompressedMeshShapeCinfo : public hkpBvCompressedMeshShapeCinfo {
public:
    struct ConvexShapeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConvexShapeInfo);
        const hkpConvexShape *m_shape;
        hkQsTransformf m_transform;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDefaultBvCompressedMeshShapeCinfo);
    hkpDefaultBvCompressedMeshShapeCinfo(const hkGeometry *);
    virtual ~hkpDefaultBvCompressedMeshShapeCinfo();
    void addConvexShape(const hkpConvexShape *, const hkQsTransformf &);
    virtual int getNumVertices() const;
    virtual int getNumTriangles() const;
    virtual void getVertex(int, hkVector4f &) const;
    virtual void getIndices(int, int *) const;
    virtual unsigned int getTriangleUserData(int) const;
    virtual int getNumConvexShapes() const;
    virtual void getConvexShape(int, const hkpConvexShape *&, hkQsTransformf &) const;
    virtual unsigned int getConvexShapeUserData(int) const;
    const hkGeometry *m_geometry;
    hkArray<ConvexShapeInfo, hkContainerHeapAllocator> m_shapes;
};
