#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hknpShapeInstance;
template <class T, class U> class hkArray;

class hknpCompressedMeshShapeCinfo {
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f &) const = 0;
    virtual void getIndices(int, int *) const = 0;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
    virtual int getNumConvexShapes() const = 0;
    virtual const hknpShapeInstance & getConvexShape(int) const = 0;
    virtual unsigned short getConvexShapeTag(int convexIndex) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCompressedMeshShapeCinfo();
    float m_convexRadius;  // 0x8
    hkBool m_mergeCoplanarTriangles;  // 0xc
    float m_mergeCoplanarTrianglesTolerance;  // 0x10
    hkBool m_flagInteriorTriangles;  // 0x14
    float m_triangleDegeneracyTolerance;  // 0x18
    float m_maxConvexShapeError;  // 0x1c
    hkBool m_preserveVertexOrder;  // 0x20
    hkBool m_optimizeForSpeed;  // 0x21
    hkArray<unsigned int, hkContainerHeapAllocator> * m_triangleIndexToShapeKeyMap;  // 0x28
    hkArray<unsigned char, hkContainerHeapAllocator> * m_triangleIndexToVertexOrderMap;  // 0x30
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDefaultCompressedMeshShapeCinfo(const hkGeometry * geometry, const hknpShapeInstance * convexShapes, int numConvexShapes);
    virtual int getNumVertices() const;
    virtual int getNumTriangles() const;
    virtual void getVertex(int, hkVector4f &) const;
    virtual void getIndices(int, int *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const;
    virtual const hknpShapeInstance & getConvexShape(int) const;
    virtual unsigned short getConvexShapeTag(int) const;
    const hkGeometry * m_geometry;  // 0x38
    const hknpShapeInstance * m_convexShapes;  // 0x40
    int m_numConvexShapes;  // 0x48
};
