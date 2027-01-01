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
        __forceinline DefaultEdgeData() {}
        __forceinline DefaultEdgeData(unsigned __int64 tag) { m_tags.pushBackUnchecked(tag); }
        __forceinline DefaultEdgeData(const void *tag) { m_tags.pushBackUnchecked(reinterpret_cast<unsigned __int64>(tag)); }

        __forceinline void appendOrReplace(const DefaultEdgeData<T> &other) {
            for (int i = 0; i < other.m_tags.getSize(); ++i) {
                if (m_tags.indexOf(other.m_tags[i]) == -1) {
                    m_tags.pushBack(other.m_tags[i]);
                }
            }
        }

        hkInplaceArray<unsigned __int64, 2, T> m_tags;
    };
    template <class T>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            __forceinline EdgeDataValue() : m_hasData(false) {}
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
            __forceinline EdgeDataBox() : m_data(0) { m_vertices[0] = m_vertices[1] = 0; }
            __forceinline unsigned __int64 getHash() const { return m_hash; }
            unsigned int operator==(const SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox &other) const {
                return m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1];
            }

            void *m_vertices[2];
            unsigned __int64 m_hash;
            T *m_data;
        };
        typedef hkGeometryProcessing::HashTable<SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, U> EdgeDataHashTable;
        __forceinline SparseEdgeDataPolicy() : m_edgeData(0) {}

        ~SparseEdgeDataPolicy();

        void createEdgeDataHashTable();

        __forceinline void reset() {
            m_edgeDataAllocator.clear();
            if (m_edgeData) {
                m_edgeData->clear();
            }
        }

        hkGeometryProcessing::HashTable<SparseEdgeDataPolicy<DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, U> *m_edgeData;
        hkGeometryProcessing::PoolAllocator<T, 32, U> m_edgeDataAllocator;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkgpTriangulatorBase);
};

template <class T, class U>
hkgpTriangulatorBase::SparseEdgeDataPolicy<T, U>::~SparseEdgeDataPolicy() {
    if (m_edgeData) {
        m_edgeData->~HashTable();
        U().get(this).template _blockFree<EdgeDataHashTable>(m_edgeData, 1);
        m_edgeData = 0;
    }
}

template <int N>
struct hkgpTriangulatorConformPredicate {
};

template <class T, class U, class V, class W, class X, int N, int M, int K, int L>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
    enum { MAX_COORDINATE = (1 << K) - 1 };
    enum Status {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY,
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, U> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        __forceinline Vertex() {}
        __forceinline unsigned int isBoundary() const { return m_x == 0 || m_x == MAX_COORDINATE || m_y == 0 || m_y == MAX_COORDINATE; }
        unsigned int isCorner() const;
        unsigned int isConstrained() const;
        __forceinline unsigned int isEqual(int x, int y) const { return m_x == x && m_y == y; }
        void setConstrained();
        void clrConstrained();
        unsigned int operator==(const Vertex &) const;
        unsigned int operator!=(const Vertex &) const;
        __forceinline unsigned __int64 pack() const { return (m_x << K) + m_y; }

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

        // An edge and its opposite one share the constraint of the master.
        __forceinline unsigned int isConstrained() const {
            const Edge e = this->master();
            return e.triangle()->m_constraints & (1 << e.index());
        }

        __forceinline void setConstrained() const {
            const Edge e = this->master();
            e.triangle()->m_constraints |= 1 << e.index();
        }

        void clrConstrained() const;
        unsigned int getAndClearConstraint() const;
        __forceinline void turnCcwInPlace() {
            this->linkInPlace();
            this->nextInPlace();
        }

        __forceinline void turnCwInPlace() {
            this->prevInPlace();
            this->linkInPlace();
        }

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
        __forceinline Location() {}
        __forceinline Location(eType type, const Edge &edge) : m_type(type), m_edge(edge) {}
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
        __forceinline Insertion() {}
        __forceinline Insertion(eType type, const Edge &edge) : m_type(type), m_edge(edge) {}
        __forceinline unsigned int isValid() const { return m_type == SUCCESS; }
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
    virtual ~hkgpTriangulatorType() { reset(true); }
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
    void transformUnquantized(const hkVector4f &position, hkVector4f &local) const { m_worldToLocal.transformPosition(position, local); }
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

    void setRoot(Triangle *triangle) {
        const int x = (triangle->vertex(0)->m_x * 2 + triangle->vertex(1)->m_x + triangle->vertex(2)->m_x) >> 2;
        const int y = (triangle->vertex(0)->m_y * 2 + triangle->vertex(1)->m_y + triangle->vertex(2)->m_y) >> 2;
        m_roots[rootIndex(x, y)] = triangle;
        triangle->m_root = 1;
    }


    Vertex *newVertex(int x, int y, unsigned int constraint) {
        Vertex *vertex = m_mesh.m_vertices.allocate();
        if (vertex) {
            vertex->m_x = x;
            vertex->m_y = y;
            vertex->m_data = 0;
            vertex->m_marker = 0;
            vertex->m_constraint = constraint;
            vertex->m_data = ~vertex->m_data;
        }
        return vertex;
    }

    void releaseVertex(Vertex *);

    Triangle *newTriangleNoRoot(Vertex *a, Vertex *b, Vertex *c) {
        Triangle *triangle = m_mesh.m_triangles.allocate();
        if (triangle) {
            triangle->setVertices(a, b, c);
            triangle->m_constraints = 0;
            triangle->m_root = 0;
            triangle->m_marker = 0;
            triangle->m_region = 0;
            triangle->m_sets = 0;
        }
        return triangle;
    }

    Triangle *newTriangle(Vertex *a, Vertex *b, Vertex *c) {
        Triangle *triangle = newTriangleNoRoot(a, b, c);
        if (triangle) {
            setRoot(triangle);
        }
        return triangle;
    }

    void releaseTriangle(Triangle *);
    Edge conformEdge(const Edge &);

    Triangle *getRoot(int x, int y) const {
        Triangle *triangle = m_roots[rootIndex(x, y)];
        if (!triangle) {
            triangle = m_mesh.m_triangles.getFirst();
        }
        return triangle;
    }

    Edge locateExistingVertex(const Edge &, const Vertex *) const;
    Edge collapse(const Edge &);
    void clearVerticesMarker();
    void clearTrianglesMarker();
    void triangulateBoundary(Boundary *);
    void flushConform();

    // Twice the area of the triangle abc, positive if it is counterclockwise.
    static int orientation(const Edge &edge, const Vertex *c) { return orientation(edge.start(), edge.end(), c); }
    static int orientation(const Edge &edge, int cx, int cy) { return orientation(edge.start(), edge.end(), cx, cy); }
    static int orientation(const Vertex *a, const Vertex *b, const Vertex *c) { return orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y); }
    static int orientation(const Vertex *a, const Vertex *b, int cx, int cy) { return orientation(a->m_x, a->m_y, b->m_x, b->m_y, cx, cy); }
    static int orientation(const Vertex *a, int bx, int by, int cx, int cy) { return orientation(a->m_x, a->m_y, bx, by, cx, cy); }
    static int orientation(int ax, int ay, int bx, int by, int cx, int cy) { return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); }

    // An edge along the border of the domain has to run counterclockwise.
    static unsigned int checkOrientation(int ax, int ay, int bx, int by) {
        if (bx == ax) {
            if (bx == 0) {
                if (by < ay) return 0;
            } else if (bx == MAX_COORDINATE) {
                if (by > ay) return 0;
            }
        }
        if (by == ay) {
            if (by == 0) {
                if (bx > ax) return 0;
            } else if (by == MAX_COORDINATE) {
                if (bx < ax) return 0;
            }
        }
        return 1;
    }

    static unsigned int notInCircle(int, int, int, int, int, int, int, int);
    static unsigned int notInCircleFloat(int, int, int, int, int, int, int, int);
    static int clamp(int, int, int);
    static int round(float);
    static int rootIndex(int x, int y) { return (x >> (K - M)) + ((y >> (K - M)) << M); }

    static unsigned int sameBoundary(const Vertex *a, const Vertex *b) {
        if (a->m_x == b->m_x && (a->m_x == 0 || a->m_x == MAX_COORDINATE)) return 1;
        if (a->m_y == b->m_y && (a->m_y == 0 || a->m_y == MAX_COORDINATE)) return 1;
        return 0;
    }

    static int distanceSqrd(const Vertex *, const Vertex *);
    static unsigned int canSplitEdge(int, int, const Edge &);
    Edge flipEdge(const Edge &);

    static void copyDataset(const Triangle *from, Triangle *to) {
        to->m_marker = from->m_marker;
        to->m_region = from->m_region;
        to->m_sets = from->m_sets;
    }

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
