#pragma once
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkBool;
class hkcdVertex;
struct hkResult;
namespace hkcdGsk { struct GetClosestPointOutput; }

class hkcdConvexPenetrationUtil {
public:
    typedef void Shape;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(const hkcdGskBase::ShapeInterface * si, const void * shapeA, const void * shapeB, const hkTransformf & aTb, float epsTolerance, hkcdVertex * pointsAinA, hkcdVertex * pointsBinA, hkVector4f * simplex, int simplexSize);
    hkcdGsk::GetClosestPointStatus calculatePenetrationDepth(hkcdGsk::GetClosestPointOutput & output);
protected:
    hkBool case0To1(hkcdGsk::GetClosestPointOutput & output);
    void case1To2();
    void case2To3();
    hkResult case3To4(const hkVector4f & normal);
public:
    hkResult builtTetrahedron(hkcdGsk::GetClosestPointOutput & output, hkcdGsk::GetClosestPointStatus & gjkStatus);
    void getPointForSimplex(const hkVector4f & direction, hkcdWingedEdge::Vertex * result);
    void _getPointForSimplex(const hkVector4f & direction, hkcdWingedEdge::Vertex * result);
    hkSimdFloat32 findBestProjection(const hkVector4f & direction, const hkVector4f & from, hkcdWingedEdge::Vertex & result);
private:
    void convertResultToFeature(hkcdWingedEdge & polytope, hkcdWingedEdge::Triangle * nearestTriangle, hkcdGsk::GetClosestPointOutput * output);
    hkResult tryToExpandPolytope(hkcdWingedEdge & we, hkcdWingedEdge::Triangle * nearestTriangle, hkcdWingedEdge::Vertex * newVertex, hkcdGsk::GetClosestPointStatus & failureReason);
    static float rand01(int seed);
    static void randomVector(int seed, float min, float max, hkVector4f & vecOut);
protected:
    hkTransformf m_aTb;  // 0x0
    hkVector4f m_epsTol;  // 0x40
    hkPadSpu<const hkcdGskBase::ShapeInterface *> m_shapeInterface;  // 0x50
    hkSimdFloat32 m_epsTolSqrd;  // 0x60
    hkPadSpu<const void *> m_shapeA;  // 0x70
    hkPadSpu<const void *> m_shapeB;  // 0x78
    hkPadSpu<int> m_backupTries;  // 0x80
    hkPadSpu<hkcdVertex *> m_pointsAinA;  // 0x88
    hkPadSpu<hkcdVertex *> m_pointsBinA;  // 0x90
    hkPadSpu<hkVector4f *> m_simplex;  // 0x98
    hkPadSpu<int> m_simplexSize;  // 0xa0
};
