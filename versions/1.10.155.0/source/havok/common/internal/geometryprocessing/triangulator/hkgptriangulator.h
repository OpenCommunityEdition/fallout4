#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"

class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkStridedVertices;
template <class T, class Allocator> class hkArray;
template <class T, class U, class V, class W, class X, int N, int M, int K, int L> class hkgpTriangulatorType;
template <class T> class hkArrayBase;
template <int N> struct hkgpTriangulatorConformPredicate;

class hkgpTriangulatorBase : public hkReferencedObject {
public:
    struct TriangleBase {
    };
    struct VertexBase {
    };
    template <class T>
    struct DefaultEdgeData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DefaultEdgeData);
        DefaultEdgeData(const void *);
        DefaultEdgeData(unsigned __int64);
        DefaultEdgeData();
        void appendOrReplace(const DefaultEdgeData<T> &);
        hkInplaceArray<unsigned __int64, 2, T> m_tags;
    };
    template <class T>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            EdgeDataValue();
            bool m_hasData;
            T m_data;
        };
        struct EdgeDataState {
            EdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataValue m_values[2];
        };
    };
    template <class T, class U>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<T> {
        struct TriangleExtras {
        };
        struct EdgeDataBox {
            EdgeDataBox();
            unsigned __int64 getHash() const;
            unsigned int operator==(const SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox &) const;
            void *m_vertices[2];
            unsigned __int64 m_hash;
            T *m_data;
        };
        typedef hkGeometryProcessing::HashTable<SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, U> EdgeDataHashTable;
        SparseEdgeDataPolicy();
        ~SparseEdgeDataPolicy();
        void createEdgeDataHashTable();
        void reset();
        hkGeometryProcessing::HashTable<SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, U> *m_edgeData;
        hkGeometryProcessing::PoolAllocator<T, 32, U> m_edgeDataAllocator;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkgpTriangulatorBase);
};

template <int N>
struct hkgpTriangulatorConformPredicate {
};

template <class T, class U, class V, class W, class X, int N, int M, int K, int L>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
    enum Status {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY,
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, U> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        __forceinline Vertex() {}
        unsigned int isBoundary() const;
        unsigned int isCorner() const;
        unsigned int isConstrained() const;
        unsigned int isEqual(int, int) const;
        void setConstrained();
        void clrConstrained();
        unsigned int operator==(const Vertex &) const;
        unsigned int operator!=(const Vertex &) const;
        unsigned __int64 pack() const;

        __forceinline int compare(const Vertex &v) const {
            if (m_x < v.m_x) {
                return -1;
            }
            if (m_x > v.m_x) {
                return 1;
            }
            if (m_y < v.m_y) {
                return -1;
            }
            if (m_y > v.m_y) {
                return 1;
            }
            return 0;
        }

        int m_x;
        int m_y;
        unsigned __int64 m_constraint : 1;
        unsigned __int64 m_marker : 1;
        unsigned __int64 m_data : 62;
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, V, Vertex *>, public hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::TriangleExtras {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        __forceinline Triangle() {}
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> tBase;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Edge);
        __forceinline Edge() {}
        __forceinline Edge(Triangle *triangle, unsigned int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
        __forceinline Edge(unsigned __int64 uid) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(uid) {}
        unsigned int isConstrained() const;
        void setConstrained() const;
        void clrConstrained() const;
        unsigned int getAndClearConstraint() const;
        void turnCcwInPlace();
        void turnCwInPlace();
        unsigned int canFlip() const;
        Edge flip() const;
        int rank() const;
    };
    struct Removal;
    struct IDrawing;
    struct Boundary;
    struct Location {
        enum eType {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE,
        };
        Location(eType, const Edge &);
        Location();
        hkEnum<eType, int> m_type;
        Edge m_edge;
    };
    struct Insertion {
        enum eType {
            SUCCESS,
            ALREADY_PRESENT,
            ON_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_VERTEX,
            CANNOT_RESOLVE_CROSSING,
            CANNOT_LOCATE_ORIGIN,
            CANNOT_LOCATE_DESTINATION,
            INVALID_ORIENTATION,
            EDGE_IS_VERTEX,
            OUT_OF_MEMORY,
            FAILED,
        };
        Insertion(eType, const Edge &);
        Insertion();
        unsigned int isValid() const;
        hkEnum<eType, int> m_type;
        Edge m_edge;
    };
    typedef int tExtInt;
    typedef __int64 tBigInt;
    typedef unsigned short tSets;
    typedef T tAllocator;
    typedef W EdgeData;
    typedef X EdgeDataPolicy;
    typedef hkgpTriangulatorConformPredicate<1> ConformPredicate;
    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, T> Mesh;
    typedef unsigned __int64 Uid;
    HK_DECLARE_CLASS_ALLOCATOR(hkgpTriangulatorType);
    hkgpTriangulatorType();
    virtual ~hkgpTriangulatorType();
    void reset(bool);
    hkResult clone(hkgpTriangulatorType<T, U, V, W, X, N, M, K, L> *) const;
    void setDomain(const hkVector4f &, const hkVector4f &, float, bool);
    void setDomainFromPoints(const hkStridedVertices &, bool, bool);
    void setDomainFromPoints(const hkStridedVertices &, const hkMatrix4f &, bool, bool);
    void setDomainFromPlanarPoints(const hkStridedVertices &, const hkVector4f &, bool, bool, bool);
    void getEffectiveAccuracy(hkVector4f &) const;
    void transform(const hkVector4f &, Vertex &) const;
    void transform(const Triangle *, hkVector4f *) const;
    void transform(const Vertex *, hkVector4f &) const;
    void transformUnquantized(const hkVector4f &, hkVector4f &) const;
    void quantize(const hkVector4f &, Vertex &) const;
    Insertion insertVertex(const Vertex &, bool);
    Insertion insertVertex(int, int, bool);
    Insertion insertVertex(int, int, bool, const Location &, bool);
    Removal removeVertex(const Vertex &);
    Removal removeVertex(int, int);
    Insertion insertEdge(const Vertex &, const Vertex &, bool, const W &);
    Insertion insertEdge(int, int, int, int, bool, const W &);
    Insertion insertEdge(const Vertex &, const Vertex &, bool, const W *);
    Insertion insertEdge(int, int, int, int, bool, const W *);
    Location locateVertex(const Edge &, int, int) const;
    Location locateVertex(int, int) const;
    Edge locateExistingEdge(const Edge &, const Vertex *, const Vertex *) const;
    Edge locateExistingEdge(int, int, int, int) const;
    void conformEdges();
    void minimizeEdgeLengths();
    static unsigned int isConform(const Edge &);
    static unsigned int isConform(const Vertex *, const Vertex *, const Vertex *, const Vertex *);
    unsigned int isConform() const;
    void removeOrphanVertices();
    int getOpenBoundaries(hkArray<Edge, T> *) const;
    unsigned int getEdgeDataOrientation() const;
    int partition();
    void removeNonBoundaryConstrainedEdgeAndData();
    int decompose(hkArray<hkArray<Edge, T>, T> &);
    int decomposeFast(hkArray<hkArray<Edge, T>, T> &);
    int decomposeFastFixedSize(hkArrayBase<unsigned int> &, void *, int, int &, int &);
    void clearTrianglesSets(unsigned short);
    const W *getEdgeData(const Edge &) const;
    const W *getAnyEdgeData(const Edge &) const;
    void setEdgeData(const Edge &, const W &);
    void setDualEdgeData(const Edge &, const W &);
    void clearEdgeData(const Edge &);
    void setRoot(Triangle *);
    Vertex *newVertex(int, int, unsigned int);
    void releaseVertex(Vertex *);
    Triangle *newTriangleNoRoot(Vertex *, Vertex *, Vertex *);
    Triangle *newTriangle(Vertex *, Vertex *, Vertex *);
    void releaseTriangle(Triangle *);
    Edge conformEdge(const Edge &);
    Triangle *getRoot(int, int) const;
    Edge locateExistingVertex(const Edge &, const Vertex *) const;
    Edge collapse(const Edge &);
    void clearVerticesMarker();
    void clearTrianglesMarker();
    void triangulateBoundary(Boundary *);
    void flushConform();
    static int orientation(const Edge &, const Vertex *);
    static int orientation(const Edge &, int, int);
    static int orientation(const Vertex *, const Vertex *, const Vertex *);
    static int orientation(const Vertex *, const Vertex *, int, int);
    static int orientation(const Vertex *, int, int, int, int);
    static int orientation(int, int, int, int, int, int);
    static unsigned int checkOrientation(int, int, int, int);
    static unsigned int notInCircle(int, int, int, int, int, int, int, int);
    static unsigned int notInCircleFloat(int, int, int, int, int, int, int, int);
    static int clamp(int, int, int);
    static int round(float);
    static int rootIndex(int, int);
    static unsigned int sameBoundary(const Vertex *, const Vertex *);
    static int distanceSqrd(const Vertex *, const Vertex *);
    static unsigned int canSplitEdge(int, int, const Edge &);
    Edge flipEdge(const Edge &);
    static void copyDataset(const Triangle *, Triangle *);
    bool check() const;
    void draw(const IDrawing *) const;
    bool read(const char *);
    bool write(const char *);
    static hkgpTriangulatorType<T, U, V, W, X, N, M, K, L> *benchmark();
    hkgpAbstractMesh<Edge, Vertex, Triangle, T> m_mesh;
    hkInplaceArray<Edge, 64, T> m_stack;
    X m_edgeDataPolicy;
    Triangle *m_roots[256];
    int m_margin;
    hkEnum<Status, unsigned char> m_status;
    hkMatrix4f m_localToWorld;
    hkMatrix4f m_worldToLocal;
};
