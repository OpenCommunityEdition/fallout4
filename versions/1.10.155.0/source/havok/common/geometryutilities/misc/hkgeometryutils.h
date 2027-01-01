#pragma once
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hkradixsort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GridInput);
        GridInput(int, const hkVector4f &);
        int m_numVertsX;
        int m_numVertsY;
        hkVector4f m_origin;
        hkVector4f m_stepX;
        hkVector4f m_stepY;
    };
    struct IVertices {
        virtual ~IVertices() {}
        virtual int getNumVertices() const = 0;
        virtual void getVertex(int, hkVector4f &) const = 0;
        virtual bool isWeldingAllowed(int vertexA, int vertexB) const { return true; }
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IVertices);
    };
    enum GetGeometryInsideAabbMode {
        MODE_PRESIZE_ARRAYS,
        MODE_COPY_DATA,
    };
    struct Node {
        struct Triangle {
            Triangle(unsigned int, unsigned int, unsigned int);
            unsigned int m_indices[3];
            unsigned int m_sortedIndices[3];
        };
        struct Edge {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Edge);
            Edge(const Node::Edge &);
            Edge(unsigned int, const Node::Triangle &, unsigned int);
            Node::Edge &operator=(const Node::Edge &);
            bool hasTriangleSameWinding(const Node::Triangle &, int &);
            bool hasTriangleIgnoreWinding(const Node::Triangle &, int &);
            unsigned int m_endpointIndex;
            hkArray<Node::Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Node);
        Node(const Node &);
        Node(unsigned int);
        Node &operator=(const Node &);
        void addEdge(unsigned int, const Node::Triangle &, unsigned int, bool);
        Node::Edge *findEdge(unsigned int);
        bool checkForNonManifoldGeometry() const;
        void warnAboutInconsistentWinding(int) const;
        unsigned int m_vertexIndex;
        hkArray<Node::Edge, hkContainerHeapAllocator> m_edges;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeometryUtils);
    static void createGrid(const GridInput &, hkGeometry *, int);
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
    static void createBox(const hkVector4f &, const hkVector4f &, hkGeometry *, int);
    static int weldVerticesVirtual(const IVertices *, hkArray<int, hkContainerHeapAllocator> &, float);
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
    static hkResult getGeometryInsideAabb(const hkGeometry &, hkGeometry &, const hkAabb &, hkArray<int, hkContainerHeapAllocator> &, GetGeometryInsideAabbMode);
    static hkResult getGeometryInsideAabb(const hkGeometry &, hkGeometry &, const hkAabb &, GetGeometryInsideAabbMode);
    static void computeVolume(const hkGeometry &, hkSimdFloat32 &);
    static void computeAabb(const hkGeometry &, hkAabb &);
    static void computeAabbFromTriangles(const hkGeometry &, hkAabb &);
};
