#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <windows.h>

// @f4 0x14169e490
// hkGeometryUtility::createConvexGeometry   hkgeometryutility.cpp:23
namespace f4m_14169e4a0 {
struct Stream_14169e4a0 {
    char data[0x30];
};

struct Options_14169e4a0 {
    uint8_t flag;
    char data[0xf];
};

void hkgpConvexHull_ctor(Stream_14169e4a0* self) throw();
void hkgpConvexHull_dtor(Stream_14169e4a0* self) throw();
void hkgpConvexHull_BuildConfig_ctor(Options_14169e4a0* self) throw();
int hkgpConvexHull_build(Stream_14169e4a0* self, void* a, Options_14169e4a0* options);
void hkgpConvexHull_generateGeometry(Stream_14169e4a0* self, int a, void* b, int c, bool d);

void hkGeometryUtility_createConvexGeometry(void* first, void* second)
{
    Stream_14169e4a0 stream;
    hkgpConvexHull_ctor(&stream);
    Options_14169e4a0 options;
    hkgpConvexHull_BuildConfig_ctor(&options);
    options.flag = 1;
    if (hkgpConvexHull_build(&stream, first, &options) != -1)
        hkgpConvexHull_generateGeometry(&stream, 1, second, -1, true);
    hkgpConvexHull_dtor(&stream);
}
}   // namespace f4m_14169e4a0

// @f4 0x14169e510
// hkGeometryUtility::createConvexGeometry   hkgeometryutility.cpp:35
namespace f4m_14169e520 {
// Havok geometry-processing convex hull (src: RTTI ??_7hkgpConvexHull@@6B@ in its constructor and
// destructor callees). Fields below the workspace pointer are opaque to this unit.
struct hkgpConvexHull {
    void* vftable;
    unsigned int unk08;
    unsigned int pad0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// hkArray-style vertex list: { data, count, capacityAndFlags }.
struct HullPointList {
    void* data;
    int count;
    int capacity;
};

// 16-byte settings block initialized by FUN_141850 (word 0, float 0.99999, dword 0x1000100, word 0, byte 0);
// this unit only sets the first flag byte to 1 after construction.
struct HullSettings {
    unsigned char flag;
    unsigned char pad01;
    unsigned short pad02;
    float unk04;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char pad0e;
    unsigned char pad0f;
};

// Descriptor with two embedded vertex lists read by the second build step.
struct HullMeshDesc {
    unsigned char pad00[0x10];
    HullPointList list10;
    HullPointList list20;
};

void hkgpConvexHull_ctor(hkgpConvexHull* hull);
void hkgpConvexHull_BuildConfig_ctor(HullSettings* settings);
int hkgpConvexHull_build(hkgpConvexHull* hull, HullPointList* points, HullSettings* settings);
void hkgpConvexHull_generateGeometry(hkgpConvexHull* hull, int mode, HullMeshDesc* desc, int arg4, bool flag);
void hkgpConvexHull_buildIndices(hkgpConvexHull* hull, float tolerance, bool flag);
void hkgpConvexHull_fetchPlanes(hkgpConvexHull* hull, HullPointList* out);
void hkgpConvexHull_dtor(hkgpConvexHull* hull);

// Builds a convex hull over a vertex list: constructs the hull and its settings block, runs the build
// step (result -1 means the build failed and the post-processing and copy are skipped), then copies
// the hull's result into the caller's output list. The hull object is released on both paths.
void hkGeometryUtility_createConvexGeometry_2(HullPointList* points, HullMeshDesc* desc, HullPointList* out) {
    hkgpConvexHull hull;
    HullSettings settings;
    hkgpConvexHull_ctor(&hull);
    hkgpConvexHull_BuildConfig_ctor(&settings);
    settings.flag = 1;
    if (hkgpConvexHull_build(&hull, points, &settings) != -1) {
        hkgpConvexHull_generateGeometry(&hull, 1, desc, -1, true);
        hkgpConvexHull_buildIndices(&hull, 0.99998999f, false);
        hkgpConvexHull_fetchPlanes(&hull, out);
    }
    hkgpConvexHull_dtor(&hull);
}
}   // namespace f4m_14169e520

// @f4 0x14169e5c0
// hkGeometryUtility::createVerticesFromPlaneEquations   hkgeometryutility.cpp:51
namespace f4m_14169e5d0 {
extern void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createVerticesFromPlaneEquations(void* a, void* b)
{
    BSSpinLock lock;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&lock, a, b);
}
}   // namespace f4m_14169e5d0

// @f4 0x14169e5e0
// hkGeometryUtility::createGeometryFromPlaneEquations   hkgeometryutility.cpp:57
namespace f4m_14169e5f0 {
struct StackObj30
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0xc];
    int m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkGeometryUtility_createConvexGeometry(void*, void*);
void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createGeometryFromPlaneEquations(void* apArg1, Object* apArg2)
{
    __int64 tmp;
    StackObj20 verts;
    StackObj30 stridedVertices;
    verts.mc = 0x80000000;
    verts.m0 = 0;
    verts.m8 = 0;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&tmp, apArg1, &verts);
    int count = verts.m8;
    if (count > 0)
    {
        stridedVertices.m0 = verts.m0;
        stridedVertices.m8 = count;
        stridedVertices.mc = 0x10;
        hkGeometryUtility_createConvexGeometry(&stridedVertices, apArg2);
    }
    else
    {
        apArg2->m28 = 0;
        apArg2->m18 = 0;
    }
    unsigned int capacity = verts.mc;
    verts.m8 = 0;
    if ((int)capacity >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(verts.m0, (capacity & 0x3fffffff) * 0x10);
    }
}
}   // namespace f4m_14169e5f0

// @f4 0x14169e690
// hkGeometryUtility::getAxesFromCovariance   hkgeometryutility.cpp:449
namespace f4m_14169e6a0 {
struct Result {char value; Result(){} };
struct Matrix { __m128 c0,c1,c2; };
extern const __m128 DAT_143828620,DAT_143828630,DAT_143828640;
Result makeEigenvectors(Matrix&,int);
Result hkGeometryUtility_getAxesFromCovariance(Matrix& m,__m128* o0,__m128* o1,__m128* o2){
 Result result=makeEigenvectors(m,30);
 if(result.value==0){*o0=DAT_143828620;*o1=DAT_143828630;*o2=DAT_143828640;return result;}
 *o0=m.c0;*o1=m.c1;*o2=m.c2;
 __m128 a=*o0,b=*o1;
 __m128 left=_mm_mul_ps(_mm_shuffle_ps(b,b,0xc9),a);
 __m128 right=_mm_mul_ps(_mm_shuffle_ps(a,a,0xc9),b);
 __m128 cross=_mm_sub_ps(left,right);
 cross=_mm_shuffle_ps(cross,cross,0xc9);
 __m128 product=_mm_mul_ps(cross,*o2);
 __m128 det=_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product,product,0x55),_mm_shuffle_ps(product,product,0)),_mm_shuffle_ps(product,product,0xaa));
 __m128i negative=_mm_castps_si128(_mm_cmplt_ps(det,_mm_setzero_ps()));
 __m128 sign=_mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(negative,31),31));
 *o2=_mm_xor_ps(sign,*o2);
 return result;
}
}   // namespace f4m_14169e6a0

// @f4 0x14169ef00
// hkGeometryUtility::createMinBoundingSphere   hkgeometryutility.cpp:1409
namespace f4m_14169ef10 {
void hkGeometryUtility_createMinBoundingSphere(void* apThis);

void* hkGeometryUtility_createMinBoundingSphere_2(void* apThis)
{
	hkGeometryUtility_createMinBoundingSphere(apThis);
	return apThis;
}
}   // namespace f4m_14169ef10

// @f4 0x14169ef20
// hkGeometryUtility::expandPlanes   hkgeometryutility.cpp:80
namespace f4m_14169ef30 {
struct VecArray_14169ef30 {
    __m128* data;
    int size;
    int capacity;

    void hkGeometryUtility_expandPlanes(float w);
};

void VecArray_14169ef30::hkGeometryUtility_expandPlanes(float w) {
    __m128 splat = _mm_load_ss(&w);
    splat = _mm_shuffle_ps(splat, splat, 0);
    __m128 zero = _mm_setzero_ps();
    __m128 hi = _mm_unpackhi_ps(zero, splat);
    __m128 offset = _mm_shuffle_ps(zero, hi, 0xc4);
    for (int i = 0; i < size; ++i) {
        data[i] = _mm_sub_ps(data[i], offset);
    }
}
}   // namespace f4m_14169ef30

// @f4 0x1416a05c0
// makeOBBUsingAxes   hkgeometryutility.cpp:668
namespace f4m_1416a05d0 {
// The starting bound of the box search (a vector constant of the unit; not named in the shared map).
extern const hkQuadFloat32 DAT_142dc03a0;

// Fits a box with the given axes around the vertices: its half extents along the axes and its centre.
// src: PC_PDB_2019 0x1416a05d0
void makeOBBUsingAxes(const char* vertexArray, int numVertices, int striding,
                      hkVector4f* extents, const hkMatrix3f* axes, hkVector4f* position)
{
    hkVector4f minVf(DAT_142dc03a0);
    hkVector4f maxVf; maxVf.setNeg<4>(minVf);
    __m128 minV = minVf.m_quad;
    __m128 maxV = maxVf.m_quad;

    const char* vertex = vertexArray;

    const hkVector4f& ax0 = axes->getColumn<0>();
    const hkVector4f& ax1 = axes->getColumn<1>();
    const hkVector4f& ax2 = axes->getColumn<2>();
    for (int i = 0; i < numVertices; i++)
    {
        hkVector4f pos;
        pos.load<3>((const hkFloat32*)vertex);
        vertex += striding;

        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot3_1vs3(pos, ax0, ax1, ax2, dots);

        minV = _mm_min_ps(minV, dots.m_quad);
        maxV = _mm_max_ps(maxV, dots.m_quad);
    }

    hkVector4f maxVec(maxV);
    hkVector4f minVec(minV);
    hkVector4f center;
    center.setAdd(maxVec, minVec);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    extents->setSub(maxVec, minVec);
    extents->mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f cy; cy.setBroadcast<1>(center);
    hkVector4f cx; cx.setBroadcast<0>(center);
    hkVector4f cz; cz.setBroadcast<2>(center);
    position->setMul(cx, axes->getColumn<0>());
    position->addMul(cy, axes->getColumn<1>());
    position->addMul(cz, axes->getColumn<2>());
}
}   // namespace f4m_1416a05d0

// @f4 0x1416a06f0
// getVolumeFromAxes   hkgeometryutility.cpp:708
namespace f4m_1416a0700 {
// makeOBBUsingAxes (pdb name); not bound in the symbol map
void makeOBBUsingAxes_f(const hkFloat32* vertexArray, int numVertices, int striding, hkVector4f& extents,
                   const hkVector4f* axes, hkVector4f& position);

// src: PC_PDB_2019 0x1416a0700
hkSimdFloat32 getVolumeFromAxes(const hkFloat32* vertexArray, int numVertices, int striding, const hkVector4f* axes)
{
    hkVector4f tempAxes[3];
    tempAxes[1] = axes[1];
    tempAxes[0] = axes[0];
    tempAxes[0].normalize<3>();
    const hkQuadFloat32 prod = _mm_mul_ps(_mm_load_ps((const float*)&axes[1]), axes[0].m_quad);
    const hkQuadFloat32 xySum = _mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00));
    const hkQuadFloat32 zPart = _mm_shuffle_ps(prod, prod, 0xaa);
    const hkQuadFloat32 dotQuad = _mm_add_ps(zPart, xySum);
    tempAxes[1].subMul(hkSimdFloat32::convert(dotQuad), axes[0]);
    tempAxes[1].normalize<3>();
    tempAxes[2].setCross(axes[0], axes[1]);
    tempAxes[2].normalize<3>();

    hkVector4f extents;
    hkVector4f position;
    makeOBBUsingAxes_f(vertexArray, numVertices, striding, extents, tempAxes, position);

    return extents.horizontalMul<3>();
}
}   // namespace f4m_1416a0700

// @f4 0x1416a08f0
// getVolumeGradient   hkgeometryutility.cpp:738
namespace f4m_1416a0900 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dc01f0
#define HKMASKALIGN_SPECIAL_MEMBERS

extern hkSimdFloat32 getVolumeFromAxes(const float* vertexArray, int numVertices, int striding,
                                      const hkVector4f* axes);

// src: PC_PDB_2019 0x1416a0900
void getVolumeGradient(const float* vertexArray, int numVertices, int striding,
                       const hkVector4f* axes, const hkSimdFloat32& step, hkVector4f* gradOut)
{
    hkVector4f tempAxes[3];
    tempAxes[0] = axes[0];
    tempAxes[1] = axes[1];
    hkSimdFloat32 oldVol;
    {
        const hkSimdFloat32 initialVol = getVolumeFromAxes(vertexArray, numVertices, striding, axes);
        oldVol = initialVol;
    }
    hkSimdFloat32 inverseStep;
    inverseStep.setReciprocal(step);

    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            tempAxes[i].setComponent(j, tempAxes[i].getComponent(j) + step);
            const hkSimdFloat32 newVol = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            gradOut[i].setComponent(j, (newVol - oldVol) * inverseStep);
            tempAxes[i].setComponent(j, axes[i].getComponent(j));
        }
        gradOut[i].setMul(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), gradOut[i]);
    }

    const hkSimdFloat32 lengthSquared = gradOut[0].lengthSquared<3>() + gradOut[1].lengthSquared<3>();
    if (lengthSquared.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_1>()))
    {
        const hkSimdFloat32 scale = lengthSquared.sqrtInverse();
        gradOut[0].mul(scale);
        gradOut[1].mul(scale);
    }
}
}   // namespace f4m_1416a0900

// @f4 0x1416a0b70
// takeStepAxes   hkgeometryutility.cpp:775
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416a0b80 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416a0b80
// takeStepAxes: build a stepped, orthonormal frame from two input axes.

void takeStepAxes(const hkVector4f* axesIn, const hkVector4f* direction,
                  hkVector4fParameter stepLength, hkVector4f* axesOut)
{
    for (int i = 0; i < 2; ++i)
    {
        axesOut[i] = axesIn[i];
        axesOut[i].addMul(direction[i], stepLength);
    }

    axesOut[0].normalize<3>();
    hkSimdFloat32 d = axesOut[1].dot3(axesOut[0]);
    axesOut[1].setSubMul(axesOut[1], axesOut[0], d);
    axesOut[1].normalize<3>();
    axesOut[2].setCross(axesOut[0], axesOut[1]);
    axesOut[2].normalize<3>();
}
}   // namespace f4m_1416a0b80
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416a1080
// doSteepestDescent   hkgeometryutility.cpp:928
namespace f4m_1416a1090 {
extern const hkReal DAT_142c4caf0;
extern const hkReal DAT_142c4b194;

hkSimdReal getVolumeFromAxes_f(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes);
void getVolumeGradient_f(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                  hkSimdRealParameter FDstep, hkVector4* gradient);
void takeStepAxes_f(const hkMatrix3& axes, const hkVector4* gradient, hkSimdRealParameter stepSize,
                  hkMatrix3& axesOut);
hkSimdReal lineMinimize(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                       hkSimdRealParameter stepSize, const hkVector4* gradient, int maxIter);

// src: PC_PDB_2019 0x1416a1090
hkSimdReal doSteepestDescent(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axesIn,
                            hkMatrix3& axesOut, int maxIter)
{
    hkSimdReal stepSize;
    hkSimdReal FDstep;
    const hkReal finiteDifferenceStep = DAT_142c4caf0;
    FDstep.setFromFloat(finiteDifferenceStep);
    const hkReal initialStep = DAT_142c4b194;
    stepSize.setFromFloat(initialStep);
    hkSimdReal volume = getVolumeFromAxes_f(vertexArray, numVertices, striding, axesIn);
    axesOut = axesIn;

    hkVector4 gradient[2];
    for (int iteration = 0; iteration < maxIter; ++iteration)
    {
        const hkMatrix3 previousAxes = axesOut;
        getVolumeGradient_f(vertexArray, numVertices, striding, axesOut, FDstep, gradient);

        stepSize = lineMinimize(vertexArray, numVertices, striding, axesOut, stepSize, gradient, maxIter);
        const hkSimdReal acceptedStep = stepSize;
        if (acceptedStep.isLessZero())
            break;

        takeStepAxes_f(axesOut, gradient, stepSize, axesOut);
        const hkSimdReal previousVolume = volume;
        volume = getVolumeFromAxes_f(vertexArray, numVertices, striding, axesOut);
        if (previousVolume.isLess(volume))
        {
            volume = previousVolume;
            axesOut = previousAxes;
            break;
        }
        if (acceptedStep.isLess(hkSimdReal::fromFloat(10.0f * FLT_EPSILON)))
            break;
    }

    return volume;
}
}   // namespace f4m_1416a1090

// @f4 0x1416a12b0
// `anonymous namespace'::MinBoundingSphereFinder::Find   hkgeometryutility.cpp:1138
namespace f4m_1416a12c0 {
// Common/Base/Types/Geometry/Sphere/hkSphere.h: a center, with the radius in w.
class hkSphere {
public:
    hkSphere() {}
    hkSphere(const hkVector4& pt, hkReal radius) { m_pos = pt; m_pos(3) = radius; }

    hkVector4 m_pos;
};

extern const hkSimdReal epsilon_f;   // radius tolerance added to the result

namespace {

// Welzl's minimum bounding sphere search over a point set.
struct MinBoundingSphereFinder {
    // The sphere through up to four support points: center in xyz, squared radius in w. Only m_sphere is read
    // here; the other members are sized from the 0xb0 stride of m_simplex.
    struct SimplexBoundingSphere {
        hkVector4 m_sphere;
        hkVector4 m_support[4];
        hkVector4 m_basis[4];
        hkVector4 m_scratch;
        int m_numSupport;
    };

    void FindRecurse(hkVector4f* points, int numPoints, int numSupport);
    hkSphere Find();

    hkVector4f* m_points;
    int m_numPoints;
    int m_current;
    SimplexBoundingSphere m_simplex[5];
};

// src: PC_PDB_2019 0x1416a12c0
// The smallest sphere around the points, its radius widened by the tolerance; an empty set gives radius -1.
hkSphere MinBoundingSphereFinder::Find()
{
    hkSphere result;
    if (m_numPoints > 0) {
        FindRecurse(m_points, m_numPoints, 0);
        const hkVector4& sphere = m_simplex[m_current].m_sphere;
        hkSimdReal radius = sphere.getComponent<3>().sqrt() + epsilon_f;
        result.m_pos.setXYZ_W(sphere, radius);
    } else {
        result.m_pos.setZero();
        result.m_pos(3) = -1.0f;
    }
    return result;
}

}
}   // namespace f4m_1416a12c0

// @f4 0x1416a1b40
// `anonymous namespace'::MinBoundingSphereFinder::SimplexBoundingSphere::GetFirstExternalVert   hkgeometryutility.cpp:1348
namespace f4m_1416a1b50 {
extern hkSimdFloat32 DAT_143828660;

namespace {
struct MinBoundingSphereFinder {
    struct SimplexBoundingSphere {
        hkVector4f m_center;
        hkVector4f unk10;
        hkSimdFloat32 m_radiusSq;

        int GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const;
    };
};

// src: PC_PDB_2019 0x1416a1b50
int MinBoundingSphereFinder::SimplexBoundingSphere::GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const
{
    hkSimdFloat32 best = DAT_143828660;
    int result = -1;
    for (int i = 0; i < verts.getSize(); i++) {
        hkVector4f d;
        d.setSub(verts[i], m_center);
        hkSimdFloat32 distSq = d.lengthSquared<3>();
        if (distSq.isGreaterEqual(m_radiusSq)) {
            hkSimdFloat32 score = verts[i].dot<3>(orientation);
            if (score.isLess(best)) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1416a1b50

// @f4 0x1416a1c20
// hkAlignedAllocate<hkVector4f>   hkmemoryrouter.h:302
namespace f4m_1416a1c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext_1416a1c30 {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_alignedAlloc(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 16-byte items with the alignment from this thread allocator. Name unknown.
void* hkAlignedAllocate_f(unsigned int alignment, unsigned int count)
{
    ThreadContext_1416a1c30* context = static_cast<ThreadContext_1416a1c30*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_alignedAlloc(context->allocator, count << 4, alignment);
}
}   // namespace f4m_1416a1c30

// @f4 0x1416a1c60
// hkAlignedDeallocate<hkVector4f>   hkmemoryrouter.h:310
namespace f4m_1416a1c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkAlignedDeallocate_f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, p);
}
}   // namespace f4m_1416a1c70

// @f4 0x1416a1c90
// hkAllocateStack<hkVector4f>   hkmemoryrouter.h:370
namespace f4m_1416a1ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_1416a1ca0

// @f4 0x1416a1ce0
// hkDeallocateStack<hkVector4f>   hkmemoryrouter.h:383
namespace f4m_1416a1cf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// src: reasoned name
struct Entry16 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_f(Entry16* block, int count)
{
    int size = (count * (int)sizeof(Entry16) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace f4m_1416a1cf0

// @f4 0x1416a1e40
// hkInplaceArray<hkVector4f,4,hkContainerHeapAllocator>::hkInplaceArray<hkVector4f,4,hkContainerHeapAllocator>   hkarray.inl:618
namespace f4m_1416a1e50 {
// Reference: saved FNV Havok typed array allocation/copy helper; target initializes an inline four-element buffer before copying.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct SmallArray_FUN_1416a1e50 {__m128* data;int count,capacity;__m128 inlineData[4];SmallArray_FUN_1416a1e50(const SmallArray_FUN_1416a1e50&);};
SmallArray_FUN_1416a1e50::SmallArray_FUN_1416a1e50(const SmallArray_FUN_1416a1e50& other):data(inlineData),count(0),capacity(0x80000004){if(other.count>4){int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];}
}   // namespace f4m_1416a1e50

// @f4 0x1416a1f00
// hkLocalArray<hkVector4f>::hkLocalArray<hkVector4f>   hklocalarray.h:35
namespace f4m_1416a1f10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct StackAllocator
{
    void* vtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* allocator, int32_t bytes);

struct ScratchEntry
{
    uint64_t first;
    uint64_t second;
};

inline void* AllocateStackEntries(int32_t count)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * static_cast<int32_t>(sizeof(ScratchEntry)) + 127) & ~127;
    char* start = allocator->cursor;
    char* end = start + bytes;
    if (bytes > allocator->slabSize || end > allocator->end)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = end;
    return start;
}

struct ScratchArray
{
    ScratchEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;
    ScratchEntry* localStorage;
    int32_t localCapacity;

    ScratchArray* hkLocalArray_ctor(int32_t capacity);
};

ScratchArray* ScratchArray::hkLocalArray_ctor(int32_t capacity)
{
    const int32_t kExternalStorage = INT_MIN;
    capacityAndFlags = kExternalStorage;
    localCapacity = capacity;
    entries = 0;
    count = 0;
    ScratchEntry* storage = capacity ? static_cast<ScratchEntry*>(AllocateStackEntries(capacity)) : 0;
    entries = storage;
    localStorage = storage;
    capacityAndFlags = capacity | kExternalStorage;
    return this;
}
}   // namespace f4m_1416a1f10

// @f4 0x1416a2070
// hkInplaceArray<hkVector4f,2,hkContainerHeapAllocator>::~hkInplaceArray<hkVector4f,2,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1416a2080 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416a2080

// @f4 0x1416a20d0
// hkInplaceArray<hkVector4f,4,hkContainerHeapAllocator>::~hkInplaceArray<hkVector4f,4,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1416a20e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416a20e0

// @f4 0x1416a21f0
// `anonymous namespace'::MinBoundingSphereFinder::~MinBoundingSphereFinder
namespace f4m_1416a2200 {
extern "C" void MinBoundingSphereFinder_SimplexBoundingSphere_dtor(void* self);

extern "C" void MinBoundingSphereFinder_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x380;
    int count = 4;
    do {
        p -= 0xB0;
        MinBoundingSphereFinder_SimplexBoundingSphere_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1416a2200

// @f4 0x1416a2230
// `anonymous namespace'::MinBoundingSphereFinder::SimplexBoundingSphere::~SimplexBoundingSphere
namespace f4m_1416a2240 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;ArrayStorage first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;ArrayStorage second;void MinBoundingSphereFinder_SimplexBoundingSphere_dtor();};void Object::MinBoundingSphereFinder_SimplexBoundingSphere_dtor(){second.release(16);first.release(16);}
}   // namespace f4m_1416a2240

// @f4 0x1416a22d0
// hkArray<hkVector4f,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1416a22e0 {
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkArray_op_assign(const Array&);};
Array& Array::hkArray_op_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1416a22e0

// @f4 0x1416a2380
// hkInplaceArray<hkVector4f,2,hkContainerHeapAllocator>::operator=   hkarray.inl:648
namespace f4m_1416a2390 {
// Family reference: local matched task-0842. This target was independently reviewed; all four allocator RIP bindings resolve to 0x14382a4d0.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkInplaceArray_op_assign(const Array&);};
Array& Array::hkInplaceArray_op_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1416a2390

// @f4 0x1416a2430
// hkInplaceArray<hkVector4f,4,hkContainerHeapAllocator>::operator=   hkarray.inl:648
namespace f4m_1416a2440 {
struct HavokAllocator
{
    virtual void* BlockAlloc(int bytes);
    virtual void BlockFree(void* memory, int bytes);
    virtual void* BufRealloc(void* memory, int oldBytes, int& bytes);
    virtual void* BufAlloc(int& bytes);
    virtual void BufFree(void* memory, int bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct VectorArray
{
    __m128* data;
    int32_t size;
    int32_t capacityAndFlags;

    VectorArray& hkInplaceArray_op_assign_2(const VectorArray& source);
};

VectorArray& VectorArray::hkInplaceArray_op_assign_2(const VectorArray& source)
{
    HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < source.size)
    {
        if (capacityAndFlags >= 0)
            allocator->BufFree(data, capacity * static_cast<int>(sizeof(*data)));

        int bytes = source.size * static_cast<int>(sizeof(*data));
        data = static_cast<__m128*>(allocator->BufAlloc(bytes));
        capacityAndFlags = bytes / static_cast<int>(sizeof(*data));
    }

    const int32_t count = source.size;
    __m128* destination = data;
    size = count;
    const __m128* origin = source.data;
    for (int32_t i = 0; i < count; ++i)
        destination[i] = origin[i];
    return *this;
}
}   // namespace f4m_1416a2440

// @f4 0x1416a24e0
// `anonymous namespace'::MinBoundingSphereFinder::SimplexBoundingSphere::operator=
namespace f4m_1416a24f0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;struct Array{__m128* data;int count,capacity;Array& operator=(const Array& rhs){if((capacity&0x3fffffff)<rhs.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*16);int bytes=rhs.count*16;data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);capacity=bytes/16;}count=rhs.count;for(int i=0;i<count;++i)data[i]=rhs.data[i];return *this;}};static void Copy(__m128* dest,const __m128* src,int n){for(int i=0;i<n;++i)dest[i]=src[i];}struct Prefix{__m128 a,b,c;Prefix& operator=(const Prefix& other){a=other.a;b=other.b;c=other.c;return *this;}};struct Object{Prefix prefix;Array first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;Array second;Object& MinBoundingSphereFinder_SimplexBoundingSphere_op_assign(const Object&);};Object& Object::MinBoundingSphereFinder_SimplexBoundingSphere_op_assign(const Object& rhs){prefix=rhs.prefix;if((first.capacity&0x3fffffff)<rhs.first.count){if(first.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(first.data,(first.capacity&0x3fffffff)*16);int bytes=rhs.first.count*16;first.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);first.capacity=bytes/16;}first.count=rhs.first.count;Copy(first.data,rhs.first.data,first.count);if((second.capacity&0x3fffffff)<rhs.second.count){if(second.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(second.data,(second.capacity&0x3fffffff)*16);int bytes=rhs.second.count*16;second.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);second.capacity=bytes/16;}second.count=rhs.second.count;Copy(second.data,rhs.second.data,second.count);return *this;}
}   // namespace f4m_1416a24f0

// @f4 0x1416a2710
// hkArrayBase<hkVector4f>::_expandBy   hkarray.inl:351
namespace f4m_1416a2720 {
// src: reasoned name
struct Element10 {
    char unknown00[0x10];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData10 {
    Element10* data;
    int size;
    int capacity;

    Element10* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element10* ArrayData10::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element10));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1416a2720

// @f4 0x1416a27b0
// hkArrayBase<hkVector4f>::copyFromArray   hkarray.inl:119
namespace f4m_1416a27c0 {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{__m128* data;int count,capacity;Array& hkArrayBase_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_copyFromArray(Allocator& allocator,const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)allocator.Free(data,cap*16);int bytes=other.count*16;data=(__m128*)allocator.Allocate(bytes);capacity=bytes/16;}
 int n=other.count;count=n;
 __m128* destination=data;const __m128* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace f4m_1416a27c0

// @f4 0x1416a2870
// hkArray<hkVector4f,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1416a2880 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 16-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1416a2880
{
    char data[0x10];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1416a2880
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1416a2880<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1416a2880 : public hkArrayBase1416a2880<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray1416a2880<Element1416a2880>;
}   // namespace f4m_1416a2880

// @f4 0x142ae0970
// `anonymous namespace'::`dynamic initializer for 'epsilon''   hkgeometryutility.cpp:1083
namespace f4m_142ae0980 {
extern __m128 epsilon_f;

// Static initializer: all four lanes of the vector constant hold 1e-05f.
void init_epsilon()
{
    float value = 1e-05f;
    __m128 v = _mm_load_ss(&value);
    epsilon_f = _mm_shuffle_ps(v, v, 0);
}
}   // namespace f4m_142ae0980
