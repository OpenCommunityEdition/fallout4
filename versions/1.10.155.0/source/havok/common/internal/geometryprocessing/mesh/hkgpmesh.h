#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkAabb;
class hkBool;
class hkFourTransposedPointsf;
class hkMatrix4f;
class hkTransformf;
class hkVector4fComparison;
class hkgpConvexHull;
class hkgpMesh;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkgpJobQueue;

struct hkgpMeshBase {
    struct BaseVertex {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int compare(const hkgpMeshBase::Vertex &) const;
        Vertex();
        hkVector4f m_source;  // 0x10
        hkVector4f m_position;  // 0x20
        hkVector4f m_normal;  // 0x30
        hkVector4f m_data;  // 0x40
        int m_refs;  // 0x50
        int m_tag;  // 0x54
    };
    struct BaseTriangle {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<hkgpMeshBase::Triangle, hkgpMeshBase::BaseTriangle, hkgpMeshBase::Vertex *> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hkVector4f & position(int) const;
        hkVector4f & position(int);
        hkVector4f m_plane;  // 0x40
        int m_partId;  // 0x50
        int m_planeId;  // 0x54
        int m_material;  // 0x58
        unsigned __int64 m_tag;  // 0x60
        unsigned __int64 m_leafIdx;  // 0x68
    };
    struct Edge : public hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex *> {
        typedef hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex *> tBase;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Edge(unsigned __int64);
        Edge(hkgpMeshBase::Triangle *, unsigned int);
        Edge();
        bool hasTetrahedralTopology() const;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator> {
public:
    enum eHollows {
        HOLLOW_KEEP,
        HOLLOW_MERGE,
        HOLLOW_DISCARD,
    };
    struct TrianglePair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkgpMeshBase::Triangle * m_a;  // 0x0
        hkgpMeshBase::Triangle * m_b;  // 0x8
    };
    struct SingleEdge {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        SingleEdge(const hkgpMeshBase::Vertex *, const hkgpMeshBase::Vertex *);
        SingleEdge();
        int hash() const;
        bool operator==(const hkgpMesh::SingleEdge &) const;
        const hkgpMeshBase::Vertex * m_a;  // 0x0
        const hkgpMeshBase::Vertex * m_b;  // 0x8
        hkgpMeshBase::Edge m_e;  // 0x10
        int m_refs;  // 0x20
    };
    struct FloodPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &) const;
    };
    struct FloodFillDetachedPartsPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &) const;
    };
    struct FloodFillDetachedOrMaterialBoundariesPartsPolicy {
        bool canCrossEdge(hkgpMesh *, const hkgpMeshBase::Edge &) const;
    };
    struct CollapseEdgePolicy {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool operator()(const hkgpMeshBase::Edge &) const;
        hkgpMesh * m_mesh;  // 0x0
        hkgpMeshBase::Vertex * m_newVertex;  // 0x8
        bool m_updatePlanes;  // 0x10
    };
    struct FanEdgeCollector {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        bool operator()(const hkgpMeshBase::Edge &);
        bool hasNakedEdges() const;
        bool hasHeterogeneousPlaneIds() const;
        int countPlanes() const;
        void setVerticesTag(int) const;
        void incVerticesTag(int) const;
        int countVerticesTag(int) const;
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;  // 0x0
    };
    struct CollapseMetric {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        CollapseMetric(hkgpMesh *, const hkVector4f &);
        bool operator()(hkgpMeshBase::Edge);
        hkgpMesh * m_mesh;  // 0x0
        hkVector4f m_position;  // 0x10
        hkSimdFloat32 m_minDot;  // 0x20
        hkSimdFloat32 m_srcArea;  // 0x30
        hkSimdFloat32 m_dstArea;  // 0x40
    };
    struct SimplifyConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        SimplifyConfig();
        hkSimdFloat32 m_maxCosAngle;  // 0x0
        hkSimdFloat32 m_minArea;  // 0x10
    };
    struct SurfaceSamplingConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        SurfaceSamplingConfig();
        hkSimdFloat32 m_offset;  // 0x0
        hkSimdFloat32 m_edgeSamplesSpacing;  // 0x10
        hkSimdFloat32 m_maxCosAngle;  // 0x20
        unsigned int m_discardConvex;  // 0x30
        unsigned int m_doVertices;  // 0x34
        unsigned int m_doEdges;  // 0x38
        unsigned int m_edgeCenterOnly;  // 0x3c
    };
    struct HoleFillingConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        HoleFillingConfig();
        unsigned int m_fillRings;  // 0x0
        unsigned int m_fillAFM;  // 0x4
    };
    class IConvexOverlap {
    public:
        class IConvexShape {
        public:
            virtual ~IConvexShape();
            virtual int getMaxIndex() const;
            virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const = 0;
            virtual hkAabb getBoundingBox() const = 0;
        };
        virtual ~IConvexOverlap();
        virtual float distance(const hkgpMesh::IConvexOverlap::IConvexShape *, const hkgpMesh::IConvexOverlap::IConvexShape *, bool) const = 0;
        virtual bool checkOverlap(const hkgpMesh::IConvexOverlap::IConvexShape *, const hkgpMesh::IConvexOverlap::IConvexShape *, float) const = 0;
    };
    class PointShape : public hkgpMesh::IConvexOverlap::IConvexShape {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PointShape(const hkVector4f &);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkVector4f m_x;  // 0x10
    };
    class LineShape : public hkgpMesh::IConvexOverlap::IConvexShape {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        LineShape(const hkVector4f &, const hkVector4f &, float);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkVector4f m_a;  // 0x10
        hkVector4f m_b;  // 0x20
        hkSimdFloat32 m_radius;  // 0x30
    };
    class ExtrudeShape : public hkgpMesh::IConvexOverlap::IConvexShape {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ExtrudeShape(hkgpMeshBase::Triangle *, float);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkInplaceArray<hkFourTransposedPointsf, 2, hkContainerHeapAllocator> m_vertices;  // 0x10
    };
    struct TriangleShape : public hkgpMesh::IConvexOverlap::IConvexShape {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        TriangleShape(hkgpMeshBase::Triangle *);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        hkgpMeshBase::Triangle * m_triangle;  // 0x8
    };
    struct ExternShape : public hkgpMesh::IConvexOverlap::IConvexShape {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ExternShape(const hkVector4f *, int);
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        const hkVector4f * m_vertices;  // 0x8
        int m_numVertices;  // 0x10
    };
    struct ConvexHullShape : public hkgpMesh::IConvexOverlap::IConvexShape {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ConvexHullShape(const hkgpConvexHull *);
        virtual int getMaxIndex() const;
        virtual void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
        virtual hkAabb getBoundingBox() const;
        const hkgpConvexHull * m_hull;  // 0x8
    };
    struct SortByArea {
        bool operator()(const hkgpMeshBase::Triangle *, const hkgpMeshBase::Triangle *) const;
    };
    struct Location {
        struct Region {
            enum eType {
                NONE,
                TRIANGLE,
                EDGE,
                VERTEX,
            };
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            Region(hkgpMesh::Location::Region::eType, hkgpMeshBase::Edge);
            Region();
            unsigned int operator==(const hkgpMesh::Location::Region &) const;
            unsigned int operator!=(const hkgpMesh::Location::Region &) const;
            static unsigned int hasCommonSuperset(const hkgpMesh::Location::Region * const *, int);
            hkgpMesh::Location::Region::eType m_type;  // 0x0
            hkgpMeshBase::Edge m_feature;  // 0x8
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Location();
        hkSimdFloat32 signedDistance() const;
        hkVector4f signedNormal() const;
        unsigned int isInside() const;
        unsigned int isOutside() const;
        void setInside();
        void setOutside();
        hkVector4f m_normal;  // 0x0
        hkVector4f m_pseudoNormal;  // 0x10
        hkVector4f m_coordinates;  // 0x20
        hkVector4f m_projection;  // 0x30
        hkSimdFloat32 m_squaredDistance;  // 0x40
        hkSimdFloat32 m_inside;  // 0x50
        hkgpMesh::Location::Region m_region;  // 0x60
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();
    bool isClosedManifold() const;
    hkAabb getBoundingBox() const;
    bool setPlane(const hkgpMeshBase::Triangle *, hkVector4f &, bool);
    bool setPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, bool);
    bool updatePlane(hkgpMeshBase::Triangle *);
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    int floodFillDetachedParts();
    int floodFillDetachedOrMaterialBoundariesParts();
    int countParts() const;
    int explodeParts(hkArray<hkgpMesh *, hkContainerHeapAllocator> &, bool, bool, bool, hkgpMesh::eHollows) const;
    void updatePlaneEquations();
    void collapseEdge(hkgpMeshBase::Edge, bool);
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge, const hkVector4f &, bool);
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge, hkgpMeshBase::Vertex *, bool);
    void splitTriangle(hkgpMeshBase::Triangle *, const hkVector4f &, bool);
    void simplify(const hkgpMesh::SimplifyConfig &);
    void locate(const hkVector4f &, hkgpMesh::Location &, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f &, hkVector4f &, hkVector4fComparison &) const;
    hkgpConvexHull * getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
    hkgpMesh * clone() const;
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
    bool checkOverlap(hkgpMesh::IConvexOverlap::IConvexShape *, float, bool) const;
    bool enumerateOverlaps(hkgpMesh::IConvexOverlap::IConvexShape *, hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> &, float, bool) const;
    bool isConcave(hkgpMeshBase::Edge, float) const;
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge);
    hkgpMeshBase::Triangle * createTriangle(hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *);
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
    void generateSurfaceSamples(const hkgpMesh::SurfaceSamplingConfig &, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool) const;
    void generateConcaveEdges(float, hkArray<hkVector4f, hkContainerHeapAllocator> &, unsigned int, hkgpJobQueue *) const;
    void generateEmptySpaceSamples(int, float, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool) const;
    void reportBadAreaTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void reportBadEdgeLength(const hkVector4f &, const hkVector4f &);
    void reportDuplicatedEdge(const hkVector4f &, const hkVector4f &);
    void reportInvalidEdgeWinding(const hkVector4f &, const hkVector4f &);
    bool hasValidTopology(bool) const;
    bool bindEdge(hkgpMeshBase::Edge, bool, bool);
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> &);
    void fillHoles(const hkgpMesh::HoleFillingConfig &);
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
    hkBool checkEdgeCollapseConvex(const hkgpMesh::FanEdgeCollector &, hkgpMeshBase::Edge) const;
    void simplifyPlanes(bool);
    void initializeQEM();
    void computeQEM(hkgpMeshBase::Edge);
    void simplifyQEM(int, float);
    void applyLaplacianSmoothing(float);
    static hkSimdFloat32 getTwiceArea(const hkgpMeshBase::Triangle *);
    static hkVector4f getCentroid(const hkgpMeshBase::Triangle *);
    const hkgpMesh::IConvexOverlap * m_iconvexoverlap;  // 0x40
    void * m_trianglesTree;  // 0x48
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;  // 0x50
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;  // 0x60
    hkArray<hkgpMeshBase::Triangle *, hkContainerHeapAllocator> m_planeRoots;  // 0x70
    hkgpConvexHull * m_convexHull;  // 0x80
    bool m_hasErrors;  // 0x88
    bool m_hasPerVertexNormals;  // 0x89
    float m_epsMinEdgeSqLength;  // 0x8c
    float m_epsMinTwiceTriangleArea;  // 0x90
};
