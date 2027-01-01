#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1419109f0
// hknpCollision2dUtil_computePlanesInA   hknpcollision2dfastprocessutil.inl:46
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141910a00 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCollision2dUtil_computePlanesInA (0x141910a00, 349 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  
// params:     bothShapesAreConvexPolytope, shapeA, faceA, shapeB, faceB, aTb, planeAinAout, minAngleAOut, planeBinAout, minAngleBOut
// locals:     planeBinB, minAngleBOutMem, minAngleAOutMem, planeAinAMem, planeBinBMem  (names only: the PDB facts carry no local types)
// inlined:    getFaceInfo, transformPlaneEquation, load
// vcalls:     through vtable slots +0x68 (slot 13)
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x19109f0, identical)
//   +0x00..+0x17 hknpcollision2dfastprocessutil.inl:46  7 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x18..+0x1b hknpcollision2dfastprocessutil.inl:48  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x1c..+0x4c hknpcollision2dfastprocessutil.inl:51  10 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x4d..+0x4f hknpcollision2dfastprocessutil.inl:52  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x50..+0x51 hknpcollision2dfastprocessutil.inl:51  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x52..+0x81 hknpcollision2dfastprocessutil.inl:52  11 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x82..+0x83 hknpcollision2dfastprocessutil.inl:54  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x84..+0x9d hknpcollision2dfastprocessutil.inl:59  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x9e..+0xa9 hknpcollision2dfastprocessutil.inl:62  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaa..+0xae hknpcollision2dfastprocessutil.inl:61  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaf..+0xb0 hknpcollision2dfastprocessutil.inl:62  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xb1..+0xc5 hknpcollision2dfastprocessutil.inl:64  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xc6..+0xcd hknpcollision2dfastprocessutil.inl:66  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xce..+0xd5 hknpcollision2dfastprocessutil.inl:67  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xd6..+0xdd hknpcollision2dfastprocessutil.inl:66  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xde..+0xe3 hknpcollision2dfastprocessutil.inl:67  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xe4..+0xeb hknpcollision2dfastprocessutil.inl:69  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xec..+0xf0 hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xf1..+0x14a hknpcollision2dfastprocessutil.inl:69  25 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x14b..+0x14f hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x150..+0x156 hknpcollision2dfastprocessutil.inl:69  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x157..+0x15c hknpcollision2dfastprocessutil.inl:70  3 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   statement order: 46 48 51 52 51 52 54 59 62 61 62 64 66 67 66 67 69 70 69 70 69 70
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCollision2DFastProcessUtil.obj  (module hknpCollision2DFastProcessUtil.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// types:      0 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


class hkcdVertex : public hkVector4f
{
public:
};
class hknpShapeSignals;
class hknpShapeKeyMask;
struct hknpCollisionDispatchType
{
    enum Enum {};
};
struct hknpShapeType
{
    enum Enum {};
};
class hkRefCountedProperties;
template<class T0> class hkRelArray
{
public:
    inline const T0& operator[](int index) const { return ((const T0*)((const char*)this + m_offset))[index]; }
    unsigned short m_size;
    unsigned short m_offset;
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    inline void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const
    {
        planeOut = m_planes[faceId];
        minAngleOut = m_faces[faceId].m_minHalfAngle;
    }
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
typedef char sz_shape[sizeof(hknpConvexPolytopeShape) == 80 ? 1 : -1];
typedef char off_planes[offsetof(hknpConvexPolytopeShape, m_planes) == 64 ? 1 : -1];

void hknpCollision2dUtil_computePlanesInA(int bothShapesAreConvexPolytope, hknpShape const * shapeA, int faceA, hknpShape const * shapeB, int faceB, hkTransformf const & aTb, hkVector4f * planeAinAout, int * minAngleAOut, hkVector4f * planeBinAout, int * minAngleBOut)
{
    hkVector4f planeBinB;
    if (bothShapesAreConvexPolytope)
    {
        const hknpConvexPolytopeShape* polyA = static_cast<const hknpConvexPolytopeShape*>(shapeA);
        const hknpConvexPolytopeShape* polyB = static_cast<const hknpConvexPolytopeShape*>(shapeB);
        polyB->hknpConvexPolytopeShape::getFaceInfo(faceB, planeBinB, *minAngleBOut);
        polyA->hknpConvexPolytopeShape::getFaceInfo(faceA, *planeAinAout, *minAngleAOut);
    }
    else
    {
        int minAngleBOutMem;
        hkVector4f planeBinBMem;
        shapeB->getFaceInfo(faceB, planeBinBMem, minAngleBOutMem);
        planeBinB = planeBinBMem;
        *minAngleBOut = minAngleBOutMem;
        int minAngleAOutMem;
        hkVector4f planeAinAMem;
        shapeA->getFaceInfo(faceA, planeAinAMem, minAngleAOutMem);
        *planeAinAout = planeAinAMem;
        *minAngleAOut = minAngleAOutMem;
    }
    hkVector4fUtil::transformPlaneEquation(aTb, planeBinB, *planeBinAout);
}
}   // namespace f4m_141910a00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141911d80
// hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<1>   hkvector4util.inl:563
namespace f4m_141911d90 {
// src: PC_PDB_2019 0x141911d90
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define g_intVectorConstants two23_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

static auto s_fn = &hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<1>;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_141911d90

// @f4 0x1419134c0
// computeMinMax   hknpfullmanifoldutil.inl:183
namespace f4m_1419134d0 {
// src: PC_PDB_2019 0x1419134d0
void computeMinMax(hk4xVector2f const& vertsA, hk4xVector2f const& vertsB, hk4xVector2f const& edgeDirectionsA4, hk4xVector2f const& edgeDirectionsB4, hk4xVector2f const& edgeDirectionsB4normalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distAToB)
{
	hk4xVector2f diff;
	diff.setSub(vertsB, vertsA);

	hkVector4f distBToA;
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsA4, distBToA);
	hk4xVector2f::dotPerpendicular(diff, edgeDirectionsB4normalized, distAToB);

	hkVector4f denom;
	hk4xVector2f::dotPerpendicular(edgeDirectionsA4, edgeDirectionsB4, denom);

	hkVector4fComparison isZero = denom.equalZero();

	hkVector4f denomInv;
	denomInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(denom);
	hkVector4f noInf = denomInv;
	denomInv.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), noInf);

	hkVector4fComparison less0 = denom.lessZero();
	hkVector4f fractions;
	fractions.setMul(denomInv, distBToA);

	mins = fractions;
	mins.zeroIfTrue(less0);
	maxs.setSelect(less0, fractions, hkVector4f::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_1419134d0

// @f4 0x141913590
// hkVector4UtilImpl<float>::computeQuadEdgePlanes   hkvector4util.inl:1599
namespace f4m_1419135a0 {
// src: PC_PDB_2019 0x1419135a0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_3[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define g_intVectorConstants two23_f
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask

static auto s_fn = &hkVector4UtilImpl<float>::computeQuadEdgePlanes;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1419135a0

// @f4 0x1419138c0
// hkVector4UtilImpl<float>::cross_4vs1   hkvector4util.inl:1510
namespace f4m_1419138d0 {
// src: PC_PDB_2019 0x1419138d0

static auto s_fn = &hkVector4UtilImpl<float>::cross_4vs1;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1419138d0

// @f4 0x1419152b0
// hknpConvexShapeUtil::getSupportingFace   hknpconvexshapeutil.inl:167
namespace f4m_1419152c0 {
extern __declspec(align(16)) const hkUint32 DAT_142dccd40[4];

class hknpConvexShapeUtil {
public:
    static void getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut);
};

// src: PC_PDB_2019 0x1419152c0
void hknpConvexShapeUtil::getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut)
{

    int numFacesAminus4 = facesA - 4;
    hkVector4f pA;
    pA.setXYZ_W(surfacePointA, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f bestDotA;
    hkVector4fUtil::dot4_4vs4(
        planeA[numFacesAminus4], pA,
        planeA[numFacesAminus4 + 1], pA,
        planeA[numFacesAminus4 + 2], pA,
        planeA[numFacesAminus4 + 3], pA,
        bestDotA);

    hkIntVector stepIndices;
    stepIndices.splatImmediate32<4>();
    hkIntVector curIndices = *reinterpret_cast<const hkIntVector*>(DAT_142dccd40);
    hkIntVector bestIndicesA;
    bestIndicesA.setAll(numFacesAminus4);
    bestIndicesA.setAddU32(bestIndicesA, curIndices);

    for (int i = numFacesAminus4; i > 0; i -= 4)
    {
        hkVector4f curDot;
        hkVector4fUtil::dot4_4vs4(planeA[0], pA, planeA[1], pA, planeA[2], pA, planeA[3], pA, curDot);
        hkVector4fComparison comp = bestDotA.less(curDot);
        bestDotA.setSelect(comp, curDot, bestDotA);
        bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
        curIndices.setAddU32(curIndices, stepIndices);
        planeA += 4;
    }

    faceAOut = bestIndicesA.getComponentAtVectorMax(bestDotA);

}
}   // namespace f4m_1419152c0

// @f4 0x1419154e0
// hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid   hknpcollision2dfastprocessutil.inl:447
namespace f4m_1419154f0 {
class hknpModifierSharedData
{
public:
    hkPadSpu<void*> m_lastFrameContactData;   // 0x00
    hkPadSpu<void*> m_spaceSplitter;   // 0x08
    hkPadSpu<unsigned int> m_spaceSplitterSize;   // 0x10
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;   // 0x18
    hkSimdFloat32 m_collisionTolerance;   // 0x20
};

struct hknpConvexConvexManifoldCollisionCache
{
    hkUint8 m_manifoldCollisionCache[0x50];   // 0x00 hknpManifoldCollisionCache base
    hkUint16 m_normal[3];   // 0x50
    hkUint16 m_faceIndices;   // 0x56
    hkUint8 m_bestQuad[4];   // 0x58
};

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;   // 0x00
    hkVector4f m_uAxisWs;   // 0x10
    hkVector4f m_vAxisWs;   // 0x20
    hkVector4f m_pos0Ws;   // 0x30
    hkSimdFloat32 m_minDistance;   // 0x40
    hkVector4f m_distancesB[5];   // 0x50
    hkVector4fComparison m_isValid[12];   // 0xa0
    float m_distancesABB[48];   // 0x160
};

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline int vertexIsValid(const hknpManifoldUtilVertices& vertices, int index)
{
    return ((const int*)vertices.m_isValid)[index];
}

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline hkSimdFloat32 closestDistanceOf4Points(const hknpManifoldUtilVertices& vertices, int a, int b, int c, int d)
{
    const float* distances = vertices.m_distancesABB;   // name is a placeholder (not in PDB locals)
    hkSimdFloat32 da; da.load<1>(&distances[a]);
    hkSimdFloat32 db; db.load<1>(&distances[b]);
    hkSimdFloat32 dc; dc.load<1>(&distances[c]);
    hkSimdFloat32 dd; dd.load<1>(&distances[d]);
    hkSimdFloat32 dab; dab.setMin(da, db);
    hkSimdFloat32 dcd; dcd.setMin(dc, dd);
    hkSimdFloat32 result; result.setMin(dab, dcd);
    return result;
}

// src: PC_PDB_2019 0x1419154f0 inlinee, name truncated to "hknpCollision2DFastProcessUtil_c"; suffix reasoned from behaviour
static __forceinline int hknpCollision2DFastProcessUtil_calcNeighbourIndex(int b, int numVerticesB4, int numVerticesB)
{
    if (b >= numVerticesB4)
    {
        b -= numVerticesB4;
        return (b + 1 < numVerticesB) ? b + 1 : 0;
    }
    if (b > 0) return numVerticesB4 - 1 + b;
    return numVerticesB4 - 1 + numVerticesB;
}

// src: PC_PDB_2019 0x1419154f0
unsigned int hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(const hknpModifierSharedData& sharedData, hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hknpManifoldUtilVertices& manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, int numVerticesB, const hkSimdFloat32& closestActiveDistance)
{
    unsigned int closestPointisStillClosest = 0;
    int cachedBestQuad0 = manifoldCache->m_bestQuad[0];
    int cachedBestQuad1 = manifoldCache->m_bestQuad[1];
    int cachedBestQuad2 = manifoldCache->m_bestQuad[2];
    int cachedBestQuad3 = manifoldCache->m_bestQuad[3];
    int vI0 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad0);
    int vI1 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad1);
    int vI2 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad2);
    int vI3 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad3);
    int allValid = vI0 & vI1 & vI2 & vI3;
    if (!allValid)
    {
        if (!vI0)
        {
            if (cachedBestQuad0 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad0 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[0] = hkUint8(b);
        }
        if (!vI1)
        {
            if (cachedBestQuad1 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad1 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[1] = hkUint8(b);
        }
        if (!vI2)
        {
            if (cachedBestQuad2 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad2 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[2] = hkUint8(b);
        }
        if (!vI3)
        {
            if (cachedBestQuad3 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad3 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[3] = hkUint8(b);
        }
    }

    hkSimdFloat32 collisionAccuracy = sharedData.m_solverInfo->m_collisionAccuracy;
    hkSimdFloat32 closestManifoldDistance = closestDistanceOf4Points(manifoldVerticesInMemory, cachedBestQuad0, cachedBestQuad1, cachedBestQuad2, cachedBestQuad3);
    closestPointisStillClosest = closestManifoldDistance.isLess(collisionAccuracy + closestActiveDistance);
    return closestPointisStillClosest;
}
}   // namespace f4m_1419154f0
