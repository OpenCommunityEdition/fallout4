#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/internal/convexhull/hkgeometryutility.h"

class hkAabb;
class hkBool;
class hkGeomEdge;
class hkGeomHull;
class hkSimdFloat32;
class hkTextDisplay;
struct hkContainerHeapAllocator;
struct hkGeomConvexHullTolerances;
struct hkGeometry;
struct hkResult;
template <class T, class U> class hkArray;

struct hkpGeomConvexHullConfig {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGeomConvexHullConfig);
    float m_maxAngle;
    float m_lineLengthImportance;
    int m_maxIterations;
};

class hkGeomConvexHullBuilder {
public:
    struct WeightedLine {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WeightedLine);
        hkBool edgeVerticesEqual(const WeightedLine &);
        hkBool edgesAndVertexEqual(const WeightedLine &);
        hkBool vertsAndVertexEqual(const WeightedLine &);
        hkGeomEdge *m_leftEdge;
        hkGeomEdge *m_rightEdge;
        WeightedLine *m_source;
        unsigned int m_lastVertex;
        float m_weight;
    };
    struct WrappingLine {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WrappingLine);
        hkGeomEdge *m_leftEdge;
        hkGeomEdge *m_rightEdge;
        unsigned short m_leftVertex;
        unsigned short m_rightVertex;
        unsigned short m_leftNextEdgeVertex;
        unsigned short m_rightNextEdgeVertex;
    };
    struct WeightedNeighbour {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WeightedNeighbour);
        hkGeomEdge *m_edge;
        float m_weight;
    };
    enum VisitedEdgeInfo {
        NOT_VISITED,
        VISITED_VISIBLE,
        VISITED_BOUNDARY,
        VISITED_HIDDEN,
    };
    class PlaneAndPoints {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PlaneAndPoints);
        void sort();
        static hkBool findPair(hkGeomEdge *, hkGeomEdge *, hkGeomEdge *, hkGeomEdge *, hkGeomEdge *, PlaneAndPoints &, PlaneAndPoints &);
        hkVector4f m_planeEquation;
        hkGeomEdge *m_v0;
        hkGeomEdge *m_v1;
        hkGeomEdge *m_v2;
        unsigned short m_info : 16;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeomConvexHullBuilder);
    static void generateConvexHull(const hkVector4f *, int, hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkGeomConvexHullMode);
    static void buildConvexHull(const hkGeomConvexHullTolerances &, const hkVector4f *, int, hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkBool buildPlaneEquations(const hkGeomConvexHullTolerances &, hkGeomHull &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &, hkBool &, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<PlaneAndPoints, hkContainerHeapAllocator> &);
    static hkBool buildPlaneEquations(const hkGeomConvexHullTolerances &, hkGeomHull &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static float getMaximumDistance(hkGeomHull &, const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void buildGeometry(hkGeomHull &, hkGeometry &);
    static void draw(hkGeomHull &, unsigned int, hkTextDisplay *);
    static float getAngleBetweenVertexAndPlane(const hkGeomConvexHullTolerances &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void weldXsortedVertices(float, hkArray<hkVector4f, hkContainerHeapAllocator> &, int &);
    static void removeFlaggedVertices(hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void getAabb(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkAabb &);
    static void convertToUnitCube(hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &, hkVector4f &);
    static void convertFromUnitCube(hkArray<hkVector4f, hkContainerHeapAllocator> &, hkVector4f &, hkVector4f &);
    static hkBool vectorLessAndMergeCoordinates(hkVector4f &, hkVector4f &);
    static void buildConvexSubHull(const hkGeomConvexHullTolerances &, hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, hkGeomHull &);
    static void removeUnusedVertices(hkGeomHull &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkResult mergeHulls(const hkGeomConvexHullTolerances &, hkGeomHull &, hkGeomHull &, hkGeomHull &);
    static hkBool isSingleLine(float, hkGeomHull &, hkGeomHull &, hkGeomHull &);
    static void getCommonTangent(hkGeomHull &, hkGeomHull &, WeightedLine &, hkVector4f &);
    static void getPlaneEquationZaxis(const hkVector4f &, const hkVector4f &, hkVector4f &);
    static void findWeightedNeighbours(const hkGeomConvexHullTolerances &, hkGeomHull &, const hkVector4f &, const unsigned short, const hkGeomEdge *, const hkVector4f *, const hkVector4f *, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &);
    static void removeCoPlanarNeighbours(const hkGeomConvexHullTolerances &, hkGeomHull &, const hkVector4f &, const hkGeomEdge *, const hkVector4f *, const hkVector4f *, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &);
    static void calculateNewNeighbours(const hkVector4f *, const hkGeomConvexHullTolerances &, float, const hkVector4f &, const hkGeomEdge *, const hkVector4f *, const hkVector4f *, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &);
    static void validateNeighbours(const hkGeomConvexHullTolerances &, const hkVector4f *, const hkVector4f &, const unsigned short, WeightedLine *, const hkVector4f *, const hkVector4f *, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &);
    static void createBevelPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static void addWrappingLines(const hkpGeomConvexHullConfig &, WeightedLine *, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &, hkArray<WeightedNeighbour, hkContainerHeapAllocator> &, hkArray<WeightedLine, hkContainerHeapAllocator> &);
    static void findWrapping(hkGeomHull &, hkGeomHull &, const hkArray<WeightedLine, hkContainerHeapAllocator> &, hkArray<WrappingLine, hkContainerHeapAllocator> &);
    static hkBool isValidEdgeCheck(hkGeomHull &, hkGeomEdge *, int);
    static hkBool isValidWrapping(hkGeomHull &, hkGeomEdge *, hkBool, hkArray<WrappingLine, hkContainerHeapAllocator> &);
    static void printEdges(hkGeomHull &);
    static void appendAndReindexEdges(hkGeomHull &, hkBool, hkGeomHull &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void stitchHulls(hkGeomHull &, hkGeomHull &, hkArray<WrappingLine, hkContainerHeapAllocator> &, hkGeomHull &);
    static void removeCollinearVertices(hkArray<hkVector4f, hkContainerHeapAllocator> &, float);
    static void postFilterVertices(hkGeomHull &, int, int, const hkGeomConvexHullTolerances &, hkBool &);
    static void drawPlane(const hkVector4f &, const hkVector4f &, unsigned int);
    static hkSimdFloat32 getPseudoAngle(const hkSimdFloat32 &, const hkSimdFloat32 &);
    static void generateHullFromPlanarPoints(const hkVector4f &, const hkVector4f *, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &);
};
