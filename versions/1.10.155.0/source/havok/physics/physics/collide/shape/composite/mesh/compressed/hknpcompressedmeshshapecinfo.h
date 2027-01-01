#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hknpShapeInstance;
template <class T, class U> class hkArray;

class hknpCompressedMeshShapeCinfo {
public:
    virtual ~hknpCompressedMeshShapeCinfo() {}
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f &) const = 0;
    virtual void getIndices(int, int *) const = 0;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const { return 0; }
    virtual int getNumConvexShapes() const = 0;
    virtual const hknpShapeInstance &getConvexShape(int) const = 0;
    virtual unsigned short getConvexShapeTag(int convexIndex) const { return 0; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompressedMeshShapeCinfo);
    hknpCompressedMeshShapeCinfo();
    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator> *m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator> *m_triangleIndexToVertexOrderMap;
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDefaultCompressedMeshShapeCinfo);
    hknpDefaultCompressedMeshShapeCinfo(const hkGeometry *geometry, const hknpShapeInstance *convexShapes, int numConvexShapes);
    virtual int getNumVertices() const;
    virtual int getNumTriangles() const;
    virtual void getVertex(int, hkVector4f &) const;
    virtual void getIndices(int, int *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const;
    virtual const hknpShapeInstance &getConvexShape(int) const;
    virtual unsigned short getConvexShapeTag(int) const;
    const hkGeometry *m_geometry;
    const hknpShapeInstance *m_convexShapes;
    int m_numConvexShapes;
};
