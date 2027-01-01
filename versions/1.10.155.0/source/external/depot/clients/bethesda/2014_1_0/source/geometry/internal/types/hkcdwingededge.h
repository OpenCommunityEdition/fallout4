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
        hkPadSpu<hkcdWingedEdge::Edge *> m_referee;  // 0x30
    };
    struct Edge {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkcdWingedEdge::Vertex * m_vertex;  // 0x0
        hkcdWingedEdge::Edge * m_next;  // 0x8
        hkcdWingedEdge::Edge * m_neighbour;  // 0x10
        hkcdWingedEdge::Triangle * m_triangle;  // 0x18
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
        hkcdWingedEdge::Triangle::TriangleState calcStateAndUpdateTolerance(const hkVector4f & pointOfView, hkPadSpu<float> & toleranceBorder, hkPadSpu<float> & previousMinimumDistance) const;
        void draw(unsigned int, hkBool);
        hkVector4f m_normal;  // 0x0
        hkcdWingedEdge::Edge m_edge[3];  // 0x10
        float m_distanceToOrigin;  // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;  // 0x74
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
    void initialiseVibisilityTolerance();
    hkcdWingedEdge::Triangle * findTriangleOnNearestPlane();
    hkcdWingedEdge::Triangle * findTriangleNearestOrigin(hkcdWingedEdge::Triangle * triangleOnNearestPlane);
    hkcdWingedEdge::WingedEdgeStatus findVisibilityBoundaryEdges(hkcdWingedEdge::Triangle * initialTriangle, const hkVector4f & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<hkcdWingedEdge::Edge *> & edgeChain);
    hkcdWingedEdge::WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, hkcdWingedEdge::Edge * edgeChain, hkcdWingedEdge::Vertex * pointOfView);
    hkBool hasFreeVertex();
    int numFreeTriangles();
    void draw(unsigned int);
    hkcdWingedEdge::Vertex * allocateVertex();
    static void find2ClosestMultiTriangles(hkcdWingedEdge & we0, hkcdWingedEdge & we1, hkVector4f & directionOut, hkcdWingedEdge::Triangle *& nearestTriangle0, hkcdWingedEdge::Triangle *& nearestTriangle1);
protected:
    hkcdWingedEdge::WingedEdgeStatus findVisibleTriangles(hkcdWingedEdge::Triangle * initialTriangle, const hkVector4f & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<hkcdWingedEdge::Edge *> & edgeChain);
    void allocateTriangles(int numRequired, hkcdWingedEdge::Triangle ** newTrianglesBuffer);
    hkcdWingedEdge::WingedEdgeStatus initializePolytopeExpansion(hkcdWingedEdge::Triangle ** newTriangles, int numTriangles, hkcdWingedEdge::Edge * edgeChain, hkcdWingedEdge::Vertex *& v);
    void resetTriangleAndVertexStates();
    void addTetrahedron();
    void validate();
public:
    hkPadSpu<float> m_toleranceBorder;  // 0x0
    hkPadSpu<float> m_previousMinimumDistance;  // 0x4
    hkPadSpu<int> m_numVertices;  // 0x8
    hkPadSpu<int> m_numFreeTriangle;  // 0xc
    hkPadSpu<int> m_numTriangles;  // 0x10
    hkcdWingedEdge::Vertex m_vertex[55];  // 0x20
    hkcdWingedEdge::Triangle * m_freeTriangle[100];  // 0xde0
    hkcdWingedEdge::Triangle m_triangles[100];  // 0x1100
};
