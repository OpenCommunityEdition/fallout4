#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include <cstdint>

// @f4 0x141765010
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141765020 {
// Four-lane float type of the engine's math library.
typedef __m128 hkQuadReal;

// The approximation's polynomial and the point where it switches to its large-argument
// form. They live in the read-only data of the image.
extern const hkQuadReal linearLimit_f;
extern const hkQuadReal coeff4_f;
extern const hkQuadReal coeff3_f;
extern const hkQuadReal coeff2_f;
extern const hkQuadReal coeff1_f;
extern const hkQuadReal coeff0_f;

// True lanes select the first value, false lanes the second.
static inline hkQuadReal hkQuadSelect(const hkQuadReal& mask, const hkQuadReal& whenSet, const hkQuadReal& whenClear)
{
    return _mm_or_ps(_mm_and_ps(mask, whenSet), _mm_andnot_ps(mask, whenClear));
}

// True lanes where a is below b.
static inline hkQuadReal hkQuadLess(const hkQuadReal& a, const hkQuadReal& b)
{
    return _mm_cmplt_ps(a, b);
}

// src: PC_PDB_2019 0x141765020
namespace hkMath {

hkQuadReal quadAsin_141765020(const hkQuadReal& xx)
{
    hkQuadReal signBits = _mm_and_ps(xx, _mm_set1_ps(-0.0f));
    hkQuadReal magnitude = _mm_andnot_ps(_mm_set1_ps(-0.0f), xx);

    hkQuadReal clamped = _mm_min_ps(_mm_set1_ps(1.0f), magnitude);
    hkQuadReal isSmall = hkQuadLess(clamped, linearLimit_f);
    hkQuadReal gap = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(1.0f), clamped), _mm_set1_ps(0.5f));
    hkQuadReal root = _mm_sqrt_ps(gap);
    hkQuadReal isLarge = hkQuadLess(_mm_set1_ps(0.5f), clamped);

    hkQuadReal scale = hkQuadSelect(isLarge, root, clamped);
    hkQuadReal argument = hkQuadSelect(isLarge, gap, _mm_mul_ps(clamped, clamped));

    hkQuadReal series = _mm_mul_ps(coeff4_f, argument);
    series = _mm_add_ps(series, coeff3_f);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff2_f);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff1_f);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff0_f);

    hkQuadReal correction = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(series, argument), scale), scale);
    hkQuadReal result = hkQuadSelect(isLarge, _mm_sub_ps(_mm_set1_ps(1.5707964f), _mm_add_ps(correction, correction)), correction);
    result = hkQuadSelect(isSmall, clamped, result);

    return _mm_xor_ps(result, signBits);
}
}
}   // namespace f4m_141765020

// @f4 0x141765110
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141765120 {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_f;
extern "C" const __m128 coeff4_f;
extern "C" const __m128 coeff3_f;
extern "C" const __m128 coeff2_f;
extern "C" const __m128 coeff1_f;
extern "C" const __m128 coeff0_f;

namespace hkMath {

// src: PC_PDB_2019 0x141765120
__m128 quadAcos_141765120(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_f);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_f);
    p = _mm_add_ps(p, coeff3_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_f);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_141765120

// @f4 0x141765230
// hkMassProperties::scaleToDensity   hkinertiatensorcomputer.cpp:1656
namespace f4m_141765240 {
// src: PC_PDB_2019 0x141765240

class hkSimdFloat32
{
public:
	__m128 m_real;

	hkSimdFloat32() {}
	hkSimdFloat32(hkSimdFloat32 const& o) : m_real(o.m_real) {}
	hkSimdFloat32(float x) { m_real = _mm_shuffle_ps(_mm_set_ss(x), _mm_set_ss(x), 0); }

	void setMul(hkSimdFloat32 const& r, hkSimdFloat32 const& v) { m_real = _mm_mul_ps(r.m_real, v.m_real); }
};

class hkVector4f
{
public:
	__m128 m_quad;
};

class hkMatrix3f
{
public:
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
};

class hkMassProperties
{
public:
	void scaleToDensity(hkSimdFloat32 const& density);
	void scaleToMass(hkSimdFloat32 const& mass);

	float m_volume;
	float m_mass;
	uint32_t m_unkC;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

void hkMassProperties::scaleToDensity(hkSimdFloat32 const& density)
{
	hkSimdFloat32 newMass;
	newMass.setMul(m_volume, density);
	scaleToMass(newMass);
}
}   // namespace f4m_141765240

// @f4 0x141765260
// hkMassProperties::scaleToMass   hkinertiatensorcomputer.cpp:1647
namespace f4m_141765270 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkSimdFloat32
{
public:
    __m128 value;
};

class hkMatrix3f
{
public:
    void mul(const hkSimdFloat32& scale);
};

class hkMassProperties
{
public:
    uint8_t unknown000[4];
    float mass;
    uint8_t unknown008[0x18];
    hkMatrix3f inertia;
};

void hkMassProperties_scaleToMass(hkMassProperties* object, const hkSimdFloat32& scale)
{
    __m128 mass = _mm_load_ss(&object->mass);
    __m128 normalized = _mm_div_ps(scale.value, _mm_shuffle_ps(mass, mass, 0));
    object->mass = _mm_cvtss_f32(scale.value);
    hkSimdFloat32 factor;
    factor.value = normalized;
    object->inertia.mul(factor);
}
}   // namespace f4m_141765270

// @f4 0x1417652a0
// hkInertiaTensorComputer::computeSphereVolumeMassProperties   hkinertiatensorcomputer.cpp:38
namespace f4m_1417652b0 {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result);
};

// src: PC_PDB_2019 0x1417652b0
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result)
{
    const hkSimdFloat32 massSimd(mass);
    if (massSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 radiusSimd(radius);
    if (radiusSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 inertia = radiusSimd * massSimd * radiusSimd * hkSimdFloat32::fromFloat(0.4f);
    hkVector4f diagonal;
    diagonal.setAll(inertia);
    hkVector4f column0;
    column0.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_1000>());
    hkVector4f column1;
    column1.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0100>());
    hkVector4f column2;
    column2.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0010>());
    result.m_inertiaTensor.setCols(column0, column1, column2);
    result.m_centerOfMass.setZero();
    const hkSimdFloat32 volume = radiusSimd * hkSimdFloat32::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * radiusSimd * radiusSimd;
    volume.store<1>(&result.m_volume);
    result.m_mass = mass;
    return HK_SUCCESS;
}

}   // namespace f4m_1417652b0

// @f4 0x141765370
// hkInertiaTensorComputer::computeBoxVolumeMassProperties   hkinertiatensorcomputer.cpp:383
namespace f4m_141765380 {
// src: PC_PDB_2019 0x141765380 (Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp)
// Mass properties of a solid box: the diagonalized inertia goes on the diagonal of the result's inertia tensor.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0010])
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

// src: PC_PDB_2019 (hkMatrix3f)
class hkMatrix3f
{
public:
    void setDiagonal(const hkVector4f& d)
    {
        __m128 c0 = _mm_mul_ps(DAT_143828620.m_quad, d.m_quad);
        __m128 c1 = _mm_mul_ps(DAT_143828630.m_quad, d.m_quad);
        __m128 c2 = _mm_mul_ps(DAT_143828640.m_quad, d.m_quad);
        m_col0.m_quad = c0;
        m_col1.m_quad = c1;
        m_col2.m_quad = c2;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 (hkMassProperties)
struct hkMassProperties
{
    float m_volume;                 // 00
    float m_mass;                   // 04
    hkVector4f m_centerOfMass;      // 10
    hkMatrix3f m_inertiaTensor;     // 20
};

// src: PC_PDB_2019 (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkInertiaTensorComputer)
class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                               hkVector4f& inertiaDiagonal, float& volume);
};

hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass,
                                                                 hkMassProperties& result)
{
    result.m_mass = mass;
    result.m_centerOfMass.setZero();
    hkVector4f diagInertia;
    diagInertia.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diagInertia, result.m_volume);
    result.m_inertiaTensor.setDiagonal(diagInertia);
    return res;
}
}   // namespace f4m_141765380

// @f4 0x1417653f0
// hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized   hkinertiatensorcomputer.cpp:396
namespace f4m_141765400 {
extern "C" {
    extern __m128 DAT_143828480;
    extern __m128 DAT_1438284f0;
    extern __m128 DAT_143828580;
}

int* hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized(int* status, const __m128* v, float scale, __m128* out, float* scalarOut)
{
    __m128 scaleVec = _mm_set1_ps(scale);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(scaleVec, zero))
    {
        *status = 1;
        return status;
    }

    __m128 source = *v;
    float* result = scalarOut;
    *status = 0;

    __m128 squared = source;
    squared = _mm_mul_ps(squared, squared);
    __m128 horizontal = squared;
    horizontal = _mm_shuffle_ps(horizontal, squared, 0x5a);
    squared = _mm_shuffle_ps(squared, squared, 0x41);
    horizontal = _mm_add_ps(horizontal, squared);

    __m128 factor = DAT_143828580;
    factor = _mm_mul_ps(factor, scaleVec);
    horizontal = _mm_mul_ps(horizontal, factor);
    *out = horizontal;

    __m128 mixed = horizontal;
    mixed = _mm_unpackhi_ps(mixed, DAT_143828480);
    horizontal = _mm_shuffle_ps(horizontal, mixed, 0xc4);
    *out = horizontal;

    __m128 tail = *v;
    __m128 lane1 = tail;
    __m128 lane0 = tail;
    lane1 = _mm_shuffle_ps(lane1, tail, 0x55);
    lane0 = _mm_shuffle_ps(lane0, tail, 0);
    tail = _mm_shuffle_ps(tail, tail, 0xaa);
    lane1 = _mm_mul_ps(lane1, lane0);
    lane1 = _mm_mul_ps(lane1, tail);
    lane1 = _mm_mul_ps(lane1, DAT_1438284f0);
    *result = _mm_cvtss_f32(lane1);

    return status;
}
}   // namespace f4m_141765400

// @f4 0x141766030
// hkInertiaTensorComputer::computeBoxSurfaceMassProperties   hkinertiatensorcomputer.cpp:126
namespace f4m_141766040 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void sub(const hkMatrix3f& other);
    void mul(const hkSimdFloat32& scale);
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

enum hkResultEnum
{
    HK_FAILURE = 1,
    HK_SUCCESS = 0
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
};

extern "C" {
extern const __m128 DAT_1438284f0;
void hkMatrix3f_sub(hkMatrix3f* dst, const hkMatrix3f* src);
}

class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result);
};

// src: PC_PDB_2019 0x141766040
hkResult hkInertiaTensorComputer::computeBoxSurfaceMassProperties(
    const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 massSimd = _mm_set1_ps(mass);
    if (!_mm_ucomigt_ss(massSimd, zero))
        return hkResult(HK_FAILURE);

    const __m128 thicknessSimd = _mm_set1_ps(surfaceThickness);
    const __m128 he = halfExtents.m_quad;
    if ((_mm_movemask_ps(_mm_cmplt_ps(thicknessSimd, he)) & 7) != 7)
        return hkResult(HK_FAILURE);
    if (_mm_movemask_ps(_mm_cmple_ps(thicknessSimd, zero)) != 0)
        return hkResult(HK_FAILURE);

    hkMassProperties resultSmall;
    hkMassProperties resultBig;
    hkVector4f halfExtentsSmall;

    resultSmall.m_volume = 0.0f;
    resultSmall.m_mass = 0.0f;
    resultSmall.m_centerOfMass.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col0.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col1.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col2.m_quad = zero;

    resultBig.m_volume = 0.0f;
    resultBig.m_mass = 0.0f;
    resultBig.m_centerOfMass.m_quad = zero;
    resultBig.m_inertiaTensor.m_col0.m_quad = zero;
    resultBig.m_inertiaTensor.m_col1.m_quad = zero;
    resultBig.m_inertiaTensor.m_col2.m_quad = zero;

    const __m128 heX = _mm_shuffle_ps(he, he, 0);
    const __m128 heY = _mm_shuffle_ps(he, he, 0x55);
    const __m128 heZ = _mm_shuffle_ps(he, he, 0xaa);
    halfExtentsSmall.m_quad = _mm_sub_ps(he, thicknessSimd);

    const __m128 smallX = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0);
    const __m128 smallY = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0x55);
    const __m128 smallZ = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0xaa);

    const __m128 bigVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(heX, heY), heZ), DAT_1438284f0);
    const __m128 smallVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(smallX, smallY), smallZ), DAT_1438284f0);

    if (computeBoxVolumeMassProperties(halfExtents, _mm_cvtss_f32(bigVolume), resultSmall).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    if (computeBoxVolumeMassProperties(halfExtentsSmall, _mm_cvtss_f32(smallVolume), resultBig).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    _mm_store_ps(reinterpret_cast<float*>(&result.m_centerOfMass), zero);
    result.m_inertiaTensor.m_col0.m_quad = resultSmall.m_inertiaTensor.m_col0.m_quad;
    result.m_inertiaTensor.m_col1.m_quad = resultSmall.m_inertiaTensor.m_col1.m_quad;
    result.m_inertiaTensor.m_col2.m_quad = resultSmall.m_inertiaTensor.m_col2.m_quad;
    hkMatrix3f_sub(&result.m_inertiaTensor, &resultBig.m_inertiaTensor);

    result.m_mass = resultSmall.m_mass - resultBig.m_mass;
    result.m_volume = resultSmall.m_volume - resultBig.m_volume;

    const __m128 massDelta = _mm_sub_ps(bigVolume, smallVolume);
    massSimd = _mm_div_ps(massSimd, massDelta);
    const __m128 storedMass = _mm_load_ss(&result.m_mass);
    const __m128 scaledMass = _mm_mul_ps(_mm_shuffle_ps(storedMass, storedMass, 0), massSimd);
    result.m_inertiaTensor.mul(reinterpret_cast<const hkSimdFloat32&>(massSimd));
    result.m_mass = _mm_cvtss_f32(scaledMass);

    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_141766040

// @f4 0x141766d70
// hkInertiaTensorComputer::computeConvexHullMassProperties   hkinertiatensorcomputer.cpp:811
namespace f4m_141766d80 {
extern void* hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;

uint32_t __stdcall hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();

struct OutputSlot_141766d80 {
    uint32_t value;
};

OutputSlot_141766d80* hkInertiaTensorComputer_computeConvexHullMassProperties(OutputSlot_141766d80* output)
{
    void* local[2];
    void* (*getter)(void*) = (void* (*)(void*))hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;
    if (getter != 0) {
        uint32_t result = *(uint32_t*)getter(&local[0]);
        output->value = result;
    } else {
        hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();
    }
    return output;
}
}   // namespace f4m_141766d80

// @f4 0x141766db0
// hkInertiaTensorComputer::computeApproximateConvexHullMassProperties   hkinertiatensorcomputer.cpp:1666
namespace f4m_141766dc0 {
struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    float m_padding[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor[3];
};

struct InternalInertiaTensorComputer
{
    static void compGeometryAabb(const float* vertices, int numVertices, int striding,
                                 hkVector4f& aabbCenter, hkVector4f& aabbExtents);
};

struct hkInertiaTensorComputer
{
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float density,
                                                   hkMassProperties& result);
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices& vertices,
                                                               float radius, hkMassProperties& result);
};

extern __declspec(align(16)) const float DAT_143828570[4];
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x141766dc0
hkResult hkInertiaTensorComputer::computeApproximateConvexHullMassProperties(
    const hkStridedVertices& vertices, float radius, hkMassProperties& result)
{
    hkVector4f aabbCenter;
    hkVector4f paddedHalfExtents;

    InternalInertiaTensorComputer::compGeometryAabb(vertices.m_vertices, vertices.m_numVertices,
                                                    vertices.m_striding, aabbCenter,
                                                    paddedHalfExtents);

    __m128 scale = _mm_load_ps(DAT_143828570);
    __m128 offset = _mm_set1_ps(radius);
    paddedHalfExtents.m_quad = _mm_add_ps(_mm_mul_ps(scale, paddedHalfExtents.m_quad), offset);

    hkResult status = hkInertiaTensorComputer::computeBoxVolumeMassProperties(
        paddedHalfExtents, DAT_142c48d60, result);
    result.m_mass = 1.0f;
    result.m_centerOfMass = aabbCenter;
    return status;
}
}   // namespace f4m_141766dc0

// @f4 0x141766e50
// hkInertiaTensorComputer::computeVertexHullVolumeMassProperties   hkinertiatensorcomputer.cpp:419
namespace f4m_141766e60 {
struct hkResult
{
    int m_value;
};

struct hkSimdFloat32
{
    __m128 m_value;
};

class hkMassProperties
{
};

struct hkStridedVertices
{
    char m_padding[8];
    const float* m_vertices;
    int m_count;
    int m_stride;
};

extern "C" void hkInertiaTensorComputer_computeConvexHullMassProperties(hkResult* result, const float** vertices, float scale, hkMassProperties* mass);
extern "C" void hkMassProperties_scaleToMass(hkMassProperties* mass, const hkSimdFloat32& density);

struct Frame
{
    hkResult local;
    char m_padding1[4];
    const float* vertices;
    int count;
    int stride;
    char m_padding2[8];
    hkSimdFloat32 packed;
};

// src: PC_PDB_2019 0x141766e60
hkResult& hkInertiaTensorComputer_computeVertexHullVolumeMassProperties(hkResult& result, const float* vertices, int stride, int count, float density, hkMassProperties& mass)
{
    Frame frame;
    frame.packed.m_value = _mm_shuffle_ps(_mm_load_ss(&density), _mm_load_ss(&density), 0);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(frame.packed.m_value, zero))
    {
        result.m_value = 1;
        return result;
    }
    if (count < 1)
    {
        result.m_value = 1;
        return result;
    }
    frame.vertices = vertices;
    frame.count = count;
    frame.stride = stride;
    hkInertiaTensorComputer_computeConvexHullMassProperties(&frame.local, &frame.vertices, 0.0f, &mass);
    hkMassProperties_scaleToMass(&mass, frame.packed);
    result.m_value = frame.local.m_value;
    return result;
}
}   // namespace f4m_141766e60

// @f4 0x141767bc0
// hkInertiaTensorComputer::combineMassProperties   hkinertiatensorcomputer.cpp:936
#pragma push_macro("g_vectorfConstants")
namespace f4m_141767bd0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkMassProperties {
    float m_volume, m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};
struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;
};
class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
    static void shiftInertiaFromCom(const hkVector4f&, const hkSimdFloat32&, hkMatrix3f&);
};
extern void hkMatrix3f_add(hkMatrix3f*, const hkMatrix3f&);

// src: PC_PDB_2019 0x141767bd0
hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result) {
    hkSimdFloat32 totalMass, totalVolume;
    hkVector4f center;
    center.setZero();
    totalMass.setZero();
    totalVolume.setZero();

    for (int i = 0; i < elements.getSize(); ++i) {
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        hkVector4f position;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        center.addMul(mass, position);
        totalMass.add(mass);
        hkSimdFloat32 volume; volume.load<1>(&elements[i].m_properties.m_volume);
        totalVolume.add(volume);
    }
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 invMass;
    invMass.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalMass);
    center.mul(invMass);
    result.m_centerOfMass = center;
    totalMass.store<1>(&result.m_mass);
    totalVolume.store<1>(&result.m_volume);
    result.m_inertiaTensor.setZero();
    for (int i = 0; i < elements.getSize(); ++i) {
        hkMatrix3f inertiaTensorInCommonSpace = elements[i].m_properties.m_inertiaTensor;
        inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.getRotation());
        hkVector4f position, shift;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        shift.setSub(position, center);
        shiftInertiaFromCom(shift, mass, inertiaTensorInCommonSpace);
        hkMatrix3f_add(&result.m_inertiaTensor, inertiaTensorInCommonSpace);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141767bd0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417680c0
// hkInertiaTensorComputer::shiftInertiaFromCom   hkinertiatensorcomputer.cpp:1039
namespace f4m_1417680d0 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

void hkInertiaTensorComputer_shiftInertiaToCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia);

// src: PC_PDB_2019 0x1417680d0
void hkInertiaTensorComputer_shiftInertiaFromCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia)
{
    hkSimdFloat32 negatedMass;
    negatedMass.m_real = _mm_sub_ps(_mm_setzero_ps(), arMass.m_real);
    hkInertiaTensorComputer_shiftInertiaToCom(arShift, negatedMass, arInertia);
}
}   // namespace f4m_1417680d0

// @f4 0x1417680f0
// scaleMassProperties   hkinertiatensorcomputer.cpp:27
namespace f4m_141768100 {
struct VectorSource_141768100 {
    __m128 values;              
};

struct ScalarTarget_141768100 {
    uint32_t unk00;             
    float scalar;               
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
};

void hkMatrix3f_mul(void* target, VectorSource_141768100* source);

void scaleMassProperties_f(VectorSource_141768100* source, ScalarTarget_141768100* target)
{
    __m128 factor = _mm_set1_ps(target->scalar);
    __m128 product = _mm_mul_ps(factor, source->values);
    hkMatrix3f_mul(&target->unk20, source);
    _mm_store_ss(&target->scalar, product);
}
}   // namespace f4m_141768100

// @f4 0x141768c40
// InternalInertiaTensorComputer::compGeometryAabb   hkinertiatensorcomputer.cpp:1427
namespace f4m_141768c50 {
class hkVector4f {
public:
    __m128 m_quad;

    void setZero() {
        m_quad = _mm_setzero_ps();
    }

    void setNeg4(const hkVector4f& v) {
        __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
        m_quad = _mm_xor_ps(v.m_quad, signMask);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }

    void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    void mul(const hkVector4f& a) {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    void setInterpolate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& t) {
        __m128 diff = _mm_sub_ps(b.m_quad, a.m_quad);
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(diff, t.m_quad));
    }
};

extern const hkVector4f DAT_143828660;
extern const hkVector4f DAT_143828570;

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty() {
        m_min.m_quad = DAT_143828660.m_quad;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point) {
        m_min.setMin(point, m_min);
        m_max.setMax(point, m_max);
    }

    void getCenter(hkVector4f& centerOut) const {
        centerOut.setInterpolate(m_min, m_max, DAT_143828570);
    }

    void getExtents(hkVector4f& extentsOut) const {
        extentsOut.setSub(m_max, m_min);
    }
};

struct InternalInertiaTensorComputer {
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);
};

// src: PC_PDB_2019 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut) {
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkAabb aabb;
    aabb.setEmpty();

    const char* pVert = reinterpret_cast<const char*>(vertices);
    for (int i = 0; i < numVerts; ++i) {
        hkVector4f v;
        v.m_quad = _mm_load_ps(reinterpret_cast<const float*>(pVert));
        pVert += striding;
        aabb.includePoint(v);
    }

    if (numVerts != 0) {
        aabb.getCenter(centerOut);
        aabb.getExtents(aabbExtentsOut);
    }
}
}   // namespace f4m_141768c50

// @f4 0x141768cc0
// hkArrayUtil::construct<hkSimdFloat32>   hkarrayutil.inl:15
namespace f4m_141768cd0 {
class hkSimdFloat32;

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141768cd0
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_141768cd0

// @f4 0x141768cd0
// hkArrayUtil::constructWithCopy<hkMassElement>   hkarrayutil.inl:33
namespace f4m_141768ce0 {
class hkVector4f
{
    __m128 m_quad;
};

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace f4m_141768ce0

// @f4 0x141768d40
// hkArrayUtil::destruct<hkSimdFloat32>   hkarrayutil.inl:66
namespace f4m_141768d50 {
class hkBaseObject
{
public:
    virtual void firstVirtualFunction();
};

// src: PC_PDB_2019 0x141768d50
void hkBaseObject::firstVirtualFunction()
{
}
}   // namespace f4m_141768d50

// @f4 0x141768d50
// hkSimdFloat32::div<0,0>   hkssesimdreal.inl:604
namespace f4m_141768d60 {
void hkSimdFloat32_div(__m128* value, const __m128* divisor)
{
    *value = _mm_div_ps(*value, *divisor);
}
}   // namespace f4m_141768d60

// @f4 0x141768d60
// hkSimdFloat32::getConstant<5>   hkssesimdreal.inl:20
namespace f4m_141768d70 {
extern __m128 DAT_1438284a0;

__m128* hkSimdFloat32_getConstant(__m128* result)
{
    *result = DAT_1438284a0;
    return result;
}
}   // namespace f4m_141768d70

// @f4 0x141768d70
// hkSimdFloat32::getConstant<53>   hkssesimdreal.inl:20
namespace f4m_141768d80 {
extern __m128 DAT_1438287a0;

__m128* hkSimdFloat32_getConstant_2(__m128* result)
{
    *result = DAT_1438287a0;
    return result;
}
}   // namespace f4m_141768d80

// @f4 0x141768d80
// hkAddByteOffsetConst<hkMassElement>   hkbasetypes.h:57
namespace f4m_141768d90 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141768d90

// @f4 0x141768dd0
// hkSimdFloat32::setDiv<0,0>   hkssesimdreal.inl:593
namespace f4m_141768de0 {
void hkSimdFloat32_setDiv(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_div_ps(*a, *b);
}
}   // namespace f4m_141768de0

// @f4 0x141768de0
// hkVector4f::setPermutation<4097>   hkssevector4.inl:931
namespace f4m_141768df0 {
void hkVector4f_setPermutation(__m128* dst, const __m128* src)
{
    *dst = _mm_shuffle_ps(*src, *src, 0x41);
}
}   // namespace f4m_141768df0

// @f4 0x141768df0
// hkVector4f::setPermutation<4643>   hkssevector4.inl:931
namespace f4m_141768e00 {
void hkVector4f_setPermutation_2(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xE9);
}
}   // namespace f4m_141768e00

// @f4 0x141768e00
// hkVector4f::setPermutation<8483>   hkssevector4.inl:931
namespace f4m_141768e10 {
void hkVector4f_setPermutation_3(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xe6);
}
}   // namespace f4m_141768e10

// @f4 0x141768e10
// hkVector4f::setPermutation<8721>   hkssevector4.inl:931
namespace f4m_141768e20 {
void hkVector4f_setPermutation_4(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0x5a);
}
}   // namespace f4m_141768e20

// @f4 0x141768e20
// hkVector4f::setSelect<9>   hkssevector4.inl:309
namespace f4m_141768e30 {
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

extern const __m128 DAT_142dc4550;

void hkVector4f_setSelect(Float4* out, const Float4& a, const Float4& b)
{
    __m128 selector = DAT_142dc4550;
    __m128 first = _mm_load_ps(&a.x);
    __m128 fromSecond = _mm_andnot_ps(selector, _mm_load_ps(&b.x));
    __m128 fromFirst = _mm_and_ps(first, DAT_142dc4550);
    __m128 combined = _mm_or_ps(fromSecond, fromFirst);
    _mm_store_ps(&out->x, combined);
}
}   // namespace f4m_141768e30

// @f4 0x141768e40
// hkVector4f::setSelect<10>   hkssevector4.inl:309
namespace f4m_141768e50 {
// The 16-byte component mask the select uses.
extern __m128 DAT_142dc4560;

class hkVector4f {
public:
    __m128 m_quad;   // +0x00

    template <int MASK>
    void setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue);
};

template <int MASK>
void hkVector4f::setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue)
{
    m_quad = _mm_or_ps(_mm_andnot_ps(DAT_142dc4560, falseValue.m_quad),
                       _mm_and_ps(trueValue.m_quad, DAT_142dc4560));
}

// src: PC_PDB_2019 0x141768e50
template void hkVector4f::setSelect<10>(const hkVector4f& trueValue, const hkVector4f& falseValue);
}   // namespace f4m_141768e50

// @f4 0x141768e60
// hkVector4f::setSelect<12>   hkssevector4.inl:291
namespace f4m_141768e70 {
void hkVector4f_setSelect_2(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_shuffle_ps(*b, *a, 0xe4);
}
}   // namespace f4m_141768e70

// @f4 0x141768e70
// hkSimdFloat32::sqrt<0,1>   hkssesimdreal.inl:652
namespace f4m_141768e80 {
// addr: 0x141768e80
// src: reasoned from instruction sequence

struct hkSimdFloat32_141768e80 { __m128 m_quad; };

hkSimdFloat32_141768e80* hkSimdFloat32_sqrt(const hkSimdFloat32_141768e80* in, hkSimdFloat32_141768e80* out)
{
    __m128 v = _mm_load_ps((const float*)in);
    __m128 m = _mm_cmple_ps(v, _mm_setzero_ps());
    __m128 s = _mm_sqrt_ps(v);
    __m128& mask = m;
    out->m_quad = _mm_andnot_ps(mask, s);
    return out;
}
}   // namespace f4m_141768e80

// @f4 0x141768e90
// hkArray<hkSimdFloat32,hkContainerHeapAllocator>::hkArray<hkSimdFloat32,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_141768ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141768ea0

// @f4 0x141768eb0
// hkArrayBase<hkSimdFloat32>::hkArrayBase<hkSimdFloat32>   hkarray.inl:114
namespace f4m_141768ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141768ec0

// @f4 0x141768ed0
// hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>::hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>   hkarray.inl:612
namespace f4m_141768ee0 {
// src: PDB 1.10.155
struct hkMassProperties_141768ee0
{
    float m_volume;
    float m_mass;
    __m128 m_centerOfMass;
    __m128 m_inertiaCol0;
    __m128 m_inertiaCol1;
    __m128 m_inertiaCol2;
};

// src: PDB 1.10.155
struct hkTransform_141768ee0
{
    __m128 m_rotationCol0;
    __m128 m_rotationCol1;
    __m128 m_rotationCol2;
    __m128 m_translation;
};

// src: PDB 1.10.155
struct hkMassElement_141768ee0
{
    hkMassProperties_141768ee0 m_properties;
    hkTransform_141768ee0 m_transform;
};

// src: PDB 1.10.155
struct hkInplaceMassArray_141768ee0
{
    hkMassElement_141768ee0* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkMassElement_141768ee0 m_storage[1];
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

// hkInplaceArray_ctor: initializes an inplace mass-element array.
hkInplaceMassArray_141768ee0* hkInplaceArray_ctor(hkInplaceMassArray_141768ee0* thisArray, int size)
{
    thisArray->m_size = size;
    thisArray->m_capacityAndFlags = 0x80000001;
    thisArray->m_data = thisArray->m_storage;

    __m128 zero = _mm_setzero_ps();
    hkMassElement_141768ee0& element = thisArray->m_storage[0];
    element.m_properties.m_volume = 0.0f;
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_centerOfMass = zero;
    element.m_properties.m_inertiaCol0 = zero;
    element.m_properties.m_inertiaCol1 = zero;
    element.m_properties.m_inertiaCol2 = zero;
    element.m_transform.m_rotationCol0 = DAT_143828620;
    element.m_transform.m_rotationCol1 = DAT_143828630;
    element.m_transform.m_rotationCol2 = DAT_143828640;
    (&element.m_transform.m_translation)[0] = zero;

    return thisArray;
}
}   // namespace f4m_141768ee0

// @f4 0x141768f30
// hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>::hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>   hkarray.inl:612
namespace f4m_141768f40 {
// src: PC_PDB_2019 0x141768f40

extern "C" {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
}

class hkVector4f
{
public:
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const __m128& q) : m_quad(q) {}
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    __forceinline void setZero() {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }
};

class hkRotationf : public hkMatrix3f
{
public:
    __forceinline void setIdentity() {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
    }
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    __forceinline hkTransformf() {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() {
        m_volume = 0.0f;
        m_mass = 0.0f;
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement() : m_properties(), m_transform() {}
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArray(T* buffer, int size, int capacity)
        : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000)
    {
    }
};

template <typename T, unsigned int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];

    hkInplaceArray(int size);
};

template <typename T, unsigned int N, typename Allocator>
hkInplaceArray<T, N, Allocator>::hkInplaceArray(int size)
    : hkArray<T, Allocator>(m_storage, size, N)
{
}

template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
}   // namespace f4m_141768f40

// @f4 0x141768fa0
// hkArray<hkSimdFloat32,hkContainerHeapAllocator>::~hkArray<hkSimdFloat32,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141768fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141768fb0)

struct hkMemoryAllocator_141768fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141768fb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141768fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141768fb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141768fb0<Elem_141768fb0>;
}   // namespace f4m_141768fb0

// @f4 0x141769010
// hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,1,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141769020 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769020)

struct hkMemoryAllocator_141769020 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141769020 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769020 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769020() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769020*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769020<Elem_141769020>;
}   // namespace f4m_141769020

// @f4 0x141769070
// hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>::~hkInplaceArray<hkMassElement,3,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141769080 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769080)

struct hkMemoryAllocator_141769080 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141769080 {
    uint64_t f[18];
};

template <typename T>
struct hkArray_141769080 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141769080() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769080*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769080<Elem_141769080>;
}   // namespace f4m_141769080

// @f4 0x141769110
// hkArrayBase<hkSimdFloat32>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141769120 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkSimdFloat32
{
public:
	uint8_t raw[16];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141769120
template <>
void hkArrayBase<hkSimdFloat32>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkSimdFloat32));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141769120

// @f4 0x141769170
// hkArrayBase<hkMassElement>::_pushBack   hkarray.inl:274
namespace f4m_141769180 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141769180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator& alloc, const hkMassElement& t);
}   // namespace f4m_141769180

// @f4 0x141769210
// hkArrayBase<hkSimdFloat32>::_reserve   hkarray.inl:76
namespace f4m_141769220 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSimdFloat32 { public: __m128 m_real; };

// src: PC_PDB_2019 0x141769220
template <>
hkResult hkArrayBase<hkSimdFloat32>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSimdFloat32));
    }
    return hkResult(0);
}
}   // namespace f4m_141769220

// @f4 0x1417692d0
// hkArrayBase<hkGeometry::Triangle>::_setSize   hkarray.inl:310
namespace f4m_1417692e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417692e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417692e0
template <>
void hkArrayBase<Elem_1417692e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417692e0)));
    }
    m_size = n;
}
}   // namespace f4m_1417692e0

// @f4 0x141769330
// hkArrayBase<hkSimdFloat32>::_setSize   hkarray.inl:310
namespace f4m_141769340 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141769340 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141769340
template <>
void hkArrayBase<Elem_141769340>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141769340)));
    }
    m_size = n;
}
}   // namespace f4m_141769340

// @f4 0x141769480
// hkArray<hkSimdFloat32,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141769490 {
// src: PC_PDB_2019 0x140060630 (twin 0x141769490)

struct hkMemoryAllocator_141769490 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141769490 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141769490 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141769490*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141769490<Elem_141769490>;
}   // namespace f4m_141769490

// @f4 0x141769550
// hkArray<hkMassElement,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141769560 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x90);
    }

    __int64 index = (__int64)apArg1->m8 * 144;
    void* target = (uint8_t*)apArg1->m0 + index;

    if (target != 0)
    {
        const __m128* src = (const __m128*)apArg2;
        _mm_store_ps((float*)target, src[0]);
        _mm_store_ps((float*)((uint8_t*)target + 0x10), src[1]);
        _mm_store_ps((float*)((uint8_t*)target + 0x20), src[2]);
        _mm_store_ps((float*)((uint8_t*)target + 0x30), src[3]);
        _mm_store_ps((float*)((uint8_t*)target + 0x40), src[4]);
        _mm_store_ps((float*)((uint8_t*)target + 0x50), src[5]);
        _mm_store_ps((float*)((uint8_t*)target + 0x60), src[6]);
        _mm_store_ps((float*)((uint8_t*)target + 0x70), src[7]);
        _mm_store_ps((float*)((uint8_t*)target + 0x80), src[8]);
    }

    ++apArg1->m8;
}
}   // namespace f4m_141769560

// @f4 0x141769600
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141769610 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141769610 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141769610 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769610
template <>
void hkArray<Elem_141769610, Alloc_141769610>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769610::get(), this, newCap, static_cast<int>(sizeof(Elem_141769610)));
    }
    m_size = n;
}
}   // namespace f4m_141769610

// @f4 0x141769660
// hkArray<hkSimdFloat32,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141769670 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141769670 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141769670 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769670
template <>
void hkArray<Elem_141769670, Alloc_141769670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769670::get(), this, newCap, static_cast<int>(sizeof(Elem_141769670)));
    }
    m_size = n;
}
}   // namespace f4m_141769670
