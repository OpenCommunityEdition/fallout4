#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

class hkBool;
struct hkResult;

class hkcdWingedEdge {
public:
    enum WingedEdgeStatus {
        HKCD_WINGED_EDGE_OK,
        HKCD_WINGED_EDGE_OUT_OF_MEMORY,
        HKCD_WINGED_EDGE_FAIL,
    };
    struct Edge;
    struct Triangle;
    struct Vertex {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);
        hkVector4f m_position;
        hkcdVertex m_pointAinA;
        hkcdVertex m_pointBinX;
        hkPadSpu<Edge *> m_referee;
    };
    struct Edge {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Edge);
        Vertex *m_vertex;
        Edge *m_next;
        Edge *m_neighbour;
        Triangle *m_triangle;
    };
    struct Triangle {
        enum TriangleState {
            HKCD_NOT_VISITED,
            HKCD_VISIBLE,
            HKCD_INVISIBLE,
            HKCD_FIND_NEAREST_TRIANGLE_VISITED,
            HKCD_UNKNOWN,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        void calculateTriangleData();
        hkResult calculateTriangleDataWithCheck(const hkVector4f &v1, const hkVector4f &v2, const hkVector4f &v3);
        float calculateDistanceToTriangle(const hkVector4f &p) const;
        Triangle::TriangleState calcStateAndUpdateTolerance(const hkVector4f &pointOfView, hkPadSpu<float> &toleranceBorder, hkPadSpu<float> &previousMinimumDistance) const;
        void draw(unsigned int, hkBool);
        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
        Triangle::TriangleState m_state;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdWingedEdge);
    void init(const hkcdVertex *AinA, const hkcdVertex *BinA, const hkVector4f *simplex);
    static void codeBegin();
    static void codeEnd();
    void initialiseVibisilityTolerance();
    Triangle *findTriangleOnNearestPlane();
    Triangle *findTriangleNearestOrigin(Triangle *triangleOnNearestPlane);
    WingedEdgeStatus findVisibilityBoundaryEdges(Triangle *initialTriangle, const hkVector4f &pointOfView, hkPadSpu<int> &chainLength, hkPadSpu<Edge *> &edgeChain);
    WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge *edgeChain, Vertex *pointOfView);
    hkBool hasFreeVertex();
    int numFreeTriangles();
    void draw(unsigned int);
    Vertex *allocateVertex();
    static void find2ClosestMultiTriangles(hkcdWingedEdge &we0, hkcdWingedEdge &we1, hkVector4f &directionOut, Triangle *&nearestTriangle0, Triangle *&nearestTriangle1);
protected:
    WingedEdgeStatus findVisibleTriangles(Triangle *initialTriangle, const hkVector4f &pointOfView, hkPadSpu<int> &chainLength, hkPadSpu<Edge *> &edgeChain);
    void allocateTriangles(int numRequired, Triangle **newTrianglesBuffer);
    WingedEdgeStatus initializePolytopeExpansion(Triangle **newTriangles, int numTriangles, Edge *edgeChain, Vertex *&v);
    void resetTriangleAndVertexStates();
    void addTetrahedron();
    void validate();
public:
    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    Vertex m_vertex[55];
    Triangle *m_freeTriangle[100];
    Triangle m_triangles[100];
};
