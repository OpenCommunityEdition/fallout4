#pragma once
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkAabb;
class hkBool;
class hkMatrix4f;
class hkSimdFloat32;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkArrayBase;

class hkGeometryUtils {
public:
    struct GridInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        GridInput(int, const hkVector4f &);
        int m_numVertsX;  // 0x0
        int m_numVertsY;  // 0x4
        hkVector4f m_origin;  // 0x10
        hkVector4f m_stepX;  // 0x20
        hkVector4f m_stepY;  // 0x30
    };
    struct IVertices {
        virtual ~IVertices();
        virtual int getNumVertices() const = 0;
        virtual void getVertex(int, hkVector4f &) const = 0;
        virtual bool isWeldingAllowed(int vertexA, int vertexB) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void * p, void * nbytes);
        static void operator delete(void * p, unsigned __int64 nbytes);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    enum GetGeometryInsideAabbMode {
        MODE_PRESIZE_ARRAYS,
        MODE_COPY_DATA,
    };
    struct Node {
        struct Triangle {
            Triangle(unsigned int, unsigned int, unsigned int);
            unsigned int m_indices[3];  // 0x0
            unsigned int m_sortedIndices[3];  // 0xc
        };
        struct Edge {
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            Edge(const hkGeometryUtils::Node::Edge &);
            Edge(unsigned int, const hkGeometryUtils::Node::Triangle &, unsigned int);
            hkGeometryUtils::Node::Edge & operator=(const hkGeometryUtils::Node::Edge &);
            bool hasTriangleSameWinding(const hkGeometryUtils::Node::Triangle &, int &);
            bool hasTriangleIgnoreWinding(const hkGeometryUtils::Node::Triangle &, int &);
            unsigned int m_endpointIndex;  // 0x0
            hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> m_triangles;  // 0x8
            hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndices;  // 0x18
            int m_numIncoming;  // 0x28
            int m_numOutgoing;  // 0x2c
            bool m_nonManifold;  // 0x30
            bool m_inconsistentWinding;  // 0x31
            bool m_processed;  // 0x32
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Node(const hkGeometryUtils::Node &);
        Node(unsigned int);
        hkGeometryUtils::Node & operator=(const hkGeometryUtils::Node &);
        void addEdge(unsigned int, const hkGeometryUtils::Node::Triangle &, unsigned int, bool);
        hkGeometryUtils::Node::Edge * findEdge(unsigned int);
        bool checkForNonManifoldGeometry() const;
        void warnAboutInconsistentWinding(int) const;
        unsigned int m_vertexIndex;  // 0x0
        hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator> m_edges;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void createGrid(const hkGeometryUtils::GridInput &, hkGeometry *, int);
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
    static void createBox(const hkVector4f &, const hkVector4f &, hkGeometry *, int);
    static int weldVerticesVirtual(const hkGeometryUtils::IVertices *, hkArray<int, hkContainerHeapAllocator> &, float);
    static void weldVertices(hkGeometry &, float, hkBool, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static void weldVertices(hkGeometry &, float);
    static void _weldVertices(hkGeometry &, float, hkBool, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArrayBase<hk1AxisSweep::AabbInt> &, hkArrayBase<hkRadixSort::SortData32> &, hkArrayBase<hk1AxisSweep::AabbInt> &);
    static void removeDuplicateTriangles(hkGeometry &, hkArray<int, hkContainerHeapAllocator> &, bool);
    static hkResult removeDuplicateTrianglesFast(hkGeometry &, hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> &);
    static void quantize(hkGeometry &, int);
    static void createCapsuleGeometry(const hkVector4f &, const hkVector4f &, float, int, int, const hkTransformf &, hkGeometry &);
    static void createTaperedCapsuleGeometry(const hkVector4f &, const hkVector4f &, float, float, int, int, const hkTransformf &, hkGeometry &);
    static void createCylinderGeometry(const hkVector4f &, const hkVector4f &, float, int, int, hkGeometry &);
    static void createPlaneGeometry(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkGeometry &);
    static void transformGeometry(const hkMatrix4f &, hkGeometry &);
    static void appendGeometry(const hkGeometry &, hkGeometry &);
    static hkResult getGeometryInsideAabb(const hkGeometry &, hkGeometry &, const hkAabb &, hkArray<int, hkContainerHeapAllocator> &, hkGeometryUtils::GetGeometryInsideAabbMode);
    static hkResult getGeometryInsideAabb(const hkGeometry &, hkGeometry &, const hkAabb &, hkGeometryUtils::GetGeometryInsideAabbMode);
    static void computeVolume(const hkGeometry &, hkSimdFloat32 &);
    static void computeAabb(const hkGeometry &, hkAabb &);
    static void computeAabbFromTriangles(const hkGeometry &, hkAabb &);
};
