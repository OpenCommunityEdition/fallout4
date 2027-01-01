#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdwingededge.h"
#include "havok/physics2012/collide/agent/util/gsk/hkpgskstatus.h"

class hkBool;
class hkSimdFloat32;
class hkcdVertex;
class hkpConvexShape;
struct hkResult;
struct hkpGskOut;

class hkpConvexPenetrationUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConvexPenetrationUtil);
    void init(const hkpConvexShape *, const hkpConvexShape *, const hkTransformf &, float, hkcdVertex *, hkcdVertex *, hkVector4f *, int);
    static void codeBegin();
    static void codeEnd();
    hkpGskStatus calculatePenetrationDepth(hkpGskOut &);
protected:
    hkBool case0To1(hkpGskOut &);
    void case1To2();
    void case2To3();
    hkResult case3To4(const hkVector4f &);
public:
    hkResult builtTetrahedron(hkpGskOut &, hkpGskStatus &);
    void convertResultToFeature(hkcdWingedEdge &, hkcdWingedEdge::Triangle *, hkpGskOut &);
    hkResult tryToExpandPolytope(hkcdWingedEdge &, hkcdWingedEdge::Triangle *, hkcdWingedEdge::Vertex *, hkpGskStatus &);
    void getPointForSimplex(const hkVector4f &, hkcdWingedEdge::Vertex &);
    void findBestProjection(const hkVector4f &, const hkVector4f &, hkcdWingedEdge::Vertex &, hkSimdFloat32 &);
protected:
    hkTransformf m_aTb;
    hkVector4f m_epsTol;
    hkPadSpu<float> m_epsTolSqrd;
    hkPadSpu<const hkpConvexShape *> m_shapeA;
    hkPadSpu<const hkpConvexShape *> m_shapeB;
    hkPadSpu<int> m_backupTries;
    hkPadSpu<hkcdVertex *> m_pointsAinA;
    hkPadSpu<hkcdVertex *> m_pointsBinB;
    hkPadSpu<hkVector4f *> m_simplex;
    hkPadSpu<int> m_simplexSize;
};
