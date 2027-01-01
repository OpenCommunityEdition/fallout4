#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"

class hkBool;
class hkcdWingedEdge;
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_position;  // 0x0
        hkcdVertex m_pointAinA;  // 0x10
        hkcdVertex m_pointBinX;  // 0x20
        hkPadSpu<Edge *> m_referee;  // 0x30
    };
    struct Edge {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Vertex * m_vertex;  // 0x0
        Edge * m_next;  // 0x8
        Edge * m_neighbour;  // 0x10
        Triangle * m_triangle;  // 0x18
    };
    struct Triangle {
        enum TriangleState {
            HKCD_NOT_VISITED,
            HKCD_VISIBLE,
            HKCD_INVISIBLE,
            HKCD_FIND_NEAREST_TRIANGLE_VISITED,
            HKCD_UNKNOWN,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void calculateTriangleData();
        hkResult calculateTriangleDataWithCheck(const hkVector4f & v1, const hkVector4f & v2, const hkVector4f & v3);
        float calculateDistanceToTriangle(const hkVector4f & p) const;
        Triangle::TriangleState calcStateAndUpdateTolerance(const hkVector4f & pointOfView, hkPadSpu<float> & toleranceBorder, hkPadSpu<float> & previousMinimumDistance) const;
        void draw(unsigned int, hkBool);
        hkVector4f m_normal;  // 0x0
        Edge m_edge[3];  // 0x10
        float m_distanceToOrigin;  // 0x70
        Triangle::TriangleState m_state;  // 0x74
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(const hkcdVertex * AinA, const hkcdVertex * BinA, const hkVector4f * simplex);
    static void codeBegin();
    static void codeEnd();
    void initialiseVibisilityTolerance() {
        m_toleranceBorder = 1e-07f;
        m_previousMinimumDistance = 3.40282e+38f;
    }
    Triangle * findTriangleOnNearestPlane();
    Triangle * findTriangleNearestOrigin(Triangle * triangleOnNearestPlane);
    WingedEdgeStatus findVisibilityBoundaryEdges(Triangle * initialTriangle, const hkVector4f & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<Edge *> & edgeChain);
    WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge * edgeChain, Vertex * pointOfView);
    hkBool hasFreeVertex() { return hkBool(m_numVertices.val() < 55); }
    int numFreeTriangles() { return m_numFreeTriangle.val() - m_numTriangles.val() + 100; }
    void draw(unsigned int);
    Vertex * allocateVertex();
    static void find2ClosestMultiTriangles(hkcdWingedEdge & we0, hkcdWingedEdge & we1, hkVector4f & directionOut, Triangle *& nearestTriangle0, Triangle *& nearestTriangle1);
protected:
    WingedEdgeStatus findVisibleTriangles(Triangle * initialTriangle, const hkVector4f & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<Edge *> & edgeChain);
    void allocateTriangles(int numRequired, Triangle ** newTrianglesBuffer);
    WingedEdgeStatus initializePolytopeExpansion(Triangle ** newTriangles, int numTriangles, Edge * edgeChain, Vertex *& v);
    void resetTriangleAndVertexStates() {
        for (int i = 0; i < m_numTriangles.val(); ++i)
            m_triangles[i].m_state = hkcdWingedEdge::Triangle::HKCD_NOT_VISITED;
        for (int j = 0; j < m_numVertices.val(); ++j)
            m_vertex[j].m_referee = 0;
    }
    void addTetrahedron();
    void validate() {}
public:
    hkPadSpu<float> m_toleranceBorder;  // 0x0
    hkPadSpu<float> m_previousMinimumDistance;  // 0x4
    hkPadSpu<int> m_numVertices;  // 0x8
    hkPadSpu<int> m_numFreeTriangle;  // 0xc
    hkPadSpu<int> m_numTriangles;  // 0x10
    Vertex m_vertex[55];  // 0x20
    Triangle * m_freeTriangle[100];  // 0xde0
    Triangle m_triangles[100];  // 0x1100
};
