#pragma once
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabbutil.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"

class hkAabb;
class hkBool;
class hkFourTransposedPointsf;
class hkMatrix4f;
class hkTransformf;
class hkVector4fComparison;
class hkgpConvexHull;
struct hkGeometry;
struct hkgpJobQueue;

struct hkgpMeshBase {
    struct BaseVertex {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);

        __forceinline int compare(const Vertex &v) const {
            for (int i = 0; i < 3; ++i) {
                if (m_position(i) < v.m_position(i)) {
                    return -1;
                }
                if (m_position(i) > v.m_position(i)) {
                    return 1;
                }
            }
            return 0;
        }

        __forceinline Vertex() : m_refs(-1), m_tag(-1) {}
        hkVector4f m_source;
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_data;
        int m_refs;
        int m_tag;
    };
    struct BaseTriangle {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex *> {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        __forceinline const hkVector4f &position(int i) const { return vertex(i)->m_position; }
        __forceinline hkVector4f &position(int i) { return vertex(i)->m_position; }
        hkVector4f m_plane;
        int m_partId;
        int m_planeId;
        int m_material;
        unsigned __int64 m_tag;
        unsigned __int64 m_leafIdx;
    };
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> tBase;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Edge);
        __forceinline Edge() {}
        __forceinline Edge(Triangle *triangle, unsigned int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(triangle, index) {}
        __forceinline Edge(unsigned __int64 uid) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *>(uid) {}
        bool hasTetrahedralTopology() const;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpMeshBase);
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator> {
public:
    enum eHollows {
        HOLLOW_KEEP,
        HOLLOW_MERGE,
        HOLLOW_DISCARD,
    };
    struct TrianglePair {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TrianglePair);
        hkgpMeshBase::Triangle *m_a;
        hkgpMeshBase::Triangle *m_b;
    };
    struct SingleEdge {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SingleEdge);
        __forceinline SingleEdge() : m_a(0), m_b(0), m_e(0, 0), m_refs(0) {}
        __forceinline SingleEdge(const hkgpMeshBase::Vertex *a, const hkgpMeshBase::Vertex *b) : m_a(a), m_b(b), m_e(0, 0), m_refs(0) {}
        int hash() const;
        bool operator==(const SingleEdge &other) const;
        const hkgpMeshBase::Vertex *m_a;
        const hkgpMeshBase::Vertex *m_b;
        hkgpMeshBase::Edge m_e;
        int m_refs;
    };
    struct FloodPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &) const;
    };
    struct FloodFillDetachedPartsPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &) const { return true; }
    };
    struct FloodFillDetachedOrMaterialBoundariesPartsPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &e) const {
            return !e.link().isValid() || e.triangle()->m_material == e.link().triangle()->m_material;
        }
    };
    struct CollapseEdgePolicy {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollapseEdgePolicy);
        bool operator()(const hkgpMeshBase::Edge &e) const;
        hkgpMesh *m_mesh;
        hkgpMeshBase::Vertex *m_newVertex;
        bool m_updatePlanes;
    };
    struct FanEdgeCollector {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FanEdgeCollector);
        bool operator()(const hkgpMeshBase::Edge &e);
        bool hasNakedEdges() const;
        bool hasHeterogeneousPlaneIds() const;
        int countPlanes() const;
        void setVerticesTag(int tag) const;
        void incVerticesTag(int value) const;
        int countVerticesTag(int tag) const;
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
    };
    struct CollapseMetric {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollapseMetric);
        CollapseMetric(hkgpMesh *mesh, const hkVector4f &position);
        bool operator()(hkgpMeshBase::Edge e);
        hkgpMesh *m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minDot;
        hkSimdFloat32 m_srcArea;
        hkSimdFloat32 m_dstArea;
    };
    struct SimplifyConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SimplifyConfig);
        SimplifyConfig() {
            m_maxCosAngle.setFromFloat(0.9999f);
            m_minArea.setFromFloat(0.0001f);
        }

        hkSimdFloat32 m_maxCosAngle;
        hkSimdFloat32 m_minArea;
    };
    struct SurfaceSamplingConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SurfaceSamplingConfig);
        SurfaceSamplingConfig();
        hkSimdFloat32 m_offset;
        hkSimdFloat32 m_edgeSamplesSpacing;
        hkSimdFloat32 m_maxCosAngle;
        unsigned int m_discardConvex;
        unsigned int m_doVertices;
        unsigned int m_doEdges;
        unsigned int m_edgeCenterOnly;
    };
    struct HoleFillingConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HoleFillingConfig);
        HoleFillingConfig();
        unsigned int m_fillRings;
        unsigned int m_fillAFM;
    };
    class IConvexOverlap {
    public:
        class IConvexShape {
        public:
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const;
            virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const = 0;
            virtual hkAabb getBoundingBox() const = 0;
        };
        virtual ~IConvexOverlap() {}
        virtual float distance(const IConvexOverlap::IConvexShape *, const IConvexOverlap::IConvexShape *, bool) const = 0;
        virtual bool checkOverlap(const IConvexOverlap::IConvexShape *, const IConvexOverlap::IConvexShape *, float) const = 0;
    };
    class PointShape : public IConvexOverlap::IConvexShape {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PointShape);
        PointShape(const hkVector4f &);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkVector4f m_x;
    };
    class LineShape : public IConvexOverlap::IConvexShape {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LineShape);
        LineShape(const hkVector4f &, const hkVector4f &, float);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkVector4f m_a;
        hkVector4f m_b;
        hkSimdFloat32 m_radius;
    };
    class ExtrudeShape : public IConvexOverlap::IConvexShape {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ExtrudeShape);
        ExtrudeShape(hkgpMeshBase::Triangle *, float);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkInplaceArray<hkFourTransposedPointsf, 2, hkContainerHeapAllocator> m_vertices;
    };
    struct TriangleShape : public IConvexOverlap::IConvexShape {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TriangleShape);
        TriangleShape(hkgpMeshBase::Triangle *triangle) : m_triangle(triangle) {}
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkgpMeshBase::Triangle *m_triangle;
    };
    struct ExternShape : public IConvexOverlap::IConvexShape {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ExternShape);
        ExternShape(const hkVector4f *vertices, int numVertices) : m_vertices(vertices), m_numVertices(numVertices) {}
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        const hkVector4f *m_vertices;
        int m_numVertices;
    };
    struct ConvexHullShape : public IConvexOverlap::IConvexShape {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConvexHullShape);
        ConvexHullShape(const hkgpConvexHull *);
        virtual int getMaxIndex() const;
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        const hkgpConvexHull *m_hull;
    };
    struct SortByArea {
        bool operator()(const hkgpMeshBase::Triangle *a, const hkgpMeshBase::Triangle *b) const { return getTwiceArea(a) > getTwiceArea(b); }
    };
    struct Location {
        struct Region {
            enum eType {
                NONE,
                TRIANGLE,
                EDGE,
                VERTEX,
            };
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Region);
            Region() : m_type(NONE), m_feature(hkgpMeshBase::Edge::null()) {}
            Region(Location::Region::eType type, hkgpMeshBase::Edge feature) : m_type(type), m_feature(feature) {}
            unsigned int operator==(const Location::Region &) const;
            unsigned int operator!=(const Location::Region &) const;
            static unsigned int hasCommonSuperset(const Location::Region *const *, int);
            Location::Region::eType m_type;
            hkgpMeshBase::Edge m_feature;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Location);
        Location() {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }

        // -1 inside, 1 outside
        hkSimdFloat32 signedDistance() const { return m_squaredDistance.sqrt() * m_inside; }
        hkVector4f signedNormal() const;
        unsigned int isInside() const { return m_inside.isLessZero(); }
        unsigned int isOutside() const { return m_inside.isGreaterZero(); }
        void setInside() { m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(); }
        void setOutside() { m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>(); }
        hkVector4f m_normal;
        hkVector4f m_pseudoNormal;
        hkVector4f m_coordinates;
        hkVector4f m_projection;
        hkSimdFloat32 m_squaredDistance;
        hkSimdFloat32 m_inside;
        Location::Region m_region;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkgpMesh);
    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();
    bool isClosedManifold() const;
    hkAabb getBoundingBox() const;
    bool setPlane(const hkgpMeshBase::Triangle *, hkVector4f &, bool);
    bool setPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, bool);
    bool updatePlane(hkgpMeshBase::Triangle *);
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    template <class POLICY> int floodFill(POLICY &policy);
    int floodFillDetachedParts();
    int floodFillDetachedOrMaterialBoundariesParts();
    int countParts() const;
    int explodeParts(hkArray<hkgpMesh *, hkContainerHeapAllocator> &, bool, bool, bool, eHollows) const;
    void updatePlaneEquations();
    void collapseEdge(hkgpMeshBase::Edge, bool);
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge, const hkVector4f &, bool);
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge, hkgpMeshBase::Vertex *, bool);
    void splitTriangle(hkgpMeshBase::Triangle *, const hkVector4f &, bool);
    void simplify(const SimplifyConfig &);
    void locate(const hkVector4f &, Location &, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f &, hkVector4f &, hkVector4fComparison &) const;
    hkgpConvexHull *getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
    hkgpMesh *clone() const;
    void append(hkgpMesh *);
    void invalidateConvexHull();
    bool rebuildConvexHull();
    void rebuildTrianglesTree(float);
    void appendToGeometry(hkGeometry &, bool) const;
    void appendFromGeometry(const hkGeometry &, const hkMatrix4f &, int, bool, bool);
    void appendFromGeometry(const hkGeometry &, const hkTransformf &, int, bool, bool);
    void appendFromGeometryRaw(const hkGeometry &, const hkMatrix4f &, bool);
    void appendFromConvexHull(const hkgpConvexHull *);
    int removeOrphanVertices();
    int removeButterflies(int);
    void setPartId(int);
    void setVerticesData(int, float);
    void setVerticesTag(int);
    void copyPartIdToVerticesW();
    int setPartIdAsConvexQuads(float);
    void assignVertexNormals();
    void fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> &, bool) const;
    void appendConcaveEdges(float, float, const hkgpMesh *);
    bool checkOverlap(IConvexOverlap::IConvexShape *, float, bool) const;
    bool enumerateOverlaps(IConvexOverlap::IConvexShape *, hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> &, float, bool) const;
    bool isConcave(hkgpMeshBase::Edge, float) const;
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge);
    hkgpMeshBase::Triangle *createTriangle(hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *);
    hkgpMeshBase::Edge findEdge(const hkgpMeshBase::Vertex *, const hkgpMeshBase::Vertex *) const;
    hkgpMeshBase::Edge flipEdge(hkgpMeshBase::Edge) const;
    int buildPlaneIndices(float, float, bool);
    void setPartIdsAsPlaneIndices();
    static bool hasPosition(const hkgpMeshBase::Triangle *, const hkVector4f &);
    void removeTriangle(hkgpMeshBase::Triangle *);
    void sortTrianglesByArea(float);
    hkSimdFloat32 projectPointOnSurface(float, const hkVector4f &, hkVector4f &, int) const;
    hkSimdFloat32 projectPointOnSurface(float, hkVector4f &, int) const;
    bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, int, bool) const;
    void generateSurfaceSamples(const SurfaceSamplingConfig &, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool) const;
    void generateConcaveEdges(float, hkArray<hkVector4f, hkContainerHeapAllocator> &, unsigned int, hkgpJobQueue *) const;
    void generateEmptySpaceSamples(int, float, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool) const;
    void reportBadAreaTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void reportBadEdgeLength(const hkVector4f &, const hkVector4f &);
    void reportDuplicatedEdge(const hkVector4f &, const hkVector4f &);
    void reportInvalidEdgeWinding(const hkVector4f &, const hkVector4f &);
    bool hasValidTopology(bool) const;
    bool bindEdge(hkgpMeshBase::Edge, bool, bool);
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> &);
    void fillHoles(const HoleFillingConfig &);
    void fixTJunctions(float, bool);
    void fixBindings();
    void removePartTriangles(int);
    void removePlaneTriangles(int);
    void remapPlaneIndex(int, int);
    void removePartFromClassification(int, const hkTransformf &, const hkgpMesh *, bool);
    void flipPartOrientation(int);
    void retriangulateFromPlanes();
    void enumerateTriangleOverlaps(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> &) const;
    unsigned int checkTriangleOverlap(const hkVector4f &, const hkVector4f &, const hkVector4f &) const;
    int extractAllLoops(hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *, hkContainerHeapAllocator> &, int) const;
    int countFanPlanes(hkgpMeshBase::Edge) const;
    hkBool checkEdgeCollapseConvex(hkgpMeshBase::Edge) const;
    hkBool checkEdgeCollapseConvex(const FanEdgeCollector &, hkgpMeshBase::Edge) const;
    void simplifyPlanes(bool);
    void initializeQEM();
    void computeQEM(hkgpMeshBase::Edge);
    void simplifyQEM(int, float);
    void applyLaplacianSmoothing(float);
    static hkSimdFloat32 getTwiceArea(const hkgpMeshBase::Triangle *t);
    static hkVector4f getCentroid(const hkgpMeshBase::Triangle *t) { return hkGeometryProcessing::computeMedian(t->position(0), t->position(1), t->position(2)); }
    const IConvexOverlap *m_iconvexoverlap;
    void *m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull *m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.inl"
