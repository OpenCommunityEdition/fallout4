#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14164cae0
// hkMath::quadSin   hkssemathfuncs.inl:1199
namespace f4m_14164caf0 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadSin)
__m128 hkMath_quadSin(const __m128* input)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_14164caf0

// @f4 0x14164cc30
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_14164cc40 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_14164cc40

// @f4 0x14164cd60
// hkMath::sin   hkssemathfuncs.inl:2110
namespace f4m_14164cd70 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 hkMath_sin(float input)
{
    __m128 value = _mm_load_ss(&input);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, value);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, steps), magnitude),
        _mm_mul_ps(hkMath_hkSse_DP2, steps)), _mm_mul_ps(hkMath_hkSse_DP3, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_cosCoeff0), hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, hkMath_hkSse_floatHalf)), hkMath_hkSse_floatOne);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_sinCoeff0), hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}
}   // namespace f4m_14164cd70

// @f4 0x14164ceb0
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_14164cec0 {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos(float angle)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_14164cec0

// @f4 0x14164cff0
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirectionH   hkmxvectorfutil.inl:1154
namespace f4m_14164d000 {
struct Matrix4 {
    __m128 rows[4];
};

__forceinline __m128 Transform(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2) {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), a2));
}

// out = rows of b transformed by the 3x3 part of a.
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH(const Matrix4* a, const Matrix4* b, Matrix4* out) {
    __m128 a0 = a->rows[0];
    __m128 a1 = a->rows[1];
    __m128 a2 = a->rows[2];
    __m128 b0 = b->rows[0];
    __m128 b1 = b->rows[1];
    __m128 b2 = b->rows[2];
    __m128 b3 = b->rows[3];
    out->rows[0] = Transform(b0, a0, a1, a2);
    out->rows[1] = Transform(b1, a0, a1, a2);
    out->rows[2] = Transform(b2, a0, a1, a2);
    out->rows[3] = Transform(b3, a0, a1, a2);
}
}   // namespace f4m_14164d000

// @f4 0x14164d0e0
// hknpConvexShape::BuildConfig::BuildConfig   hknpconvexshape.cpp:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14164d0f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0BuildConfig@hknpConvexShape@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/hknpConvexShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpConvexShape;
class hknpShape;
template<> class hkRelArray<hkcdVertex>
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct MassConfig;
	enum FlagsEnum {};
	struct MassConfig
	{
		enum Quality {};
		hknpShape::MassConfig::Quality m_quality;
		float m_inertiaFactor;
		float m_massOrNegativeDensity;
	};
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
	struct BuildConfig;
	struct BuildConfig
	{
		BuildConfig();
		float m_simplificationTolerance;
		hkBool m_shrinkByRadius;
		float m_featurePreservationFactor;
		hkBool m_buildFaces;
		hkBool m_buildMassProperties;
		hknpShape::MassConfig m_massConfig;
		hkTransformf* m_extraTransform;
		unsigned int m_sizeOfBaseClass;
		unsigned int m_maxNumVertices;
		hkBool m_checkForDegenerateFaces;
		hkBool m_verbose;
	};
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
hknpConvexShape::BuildConfig::BuildConfig()
{
	m_massConfig.m_massOrNegativeDensity = -1.0f;
	m_massConfig.m_inertiaFactor = 1.5f;
	m_massConfig.m_quality = (hknpShape::MassConfig::Quality)2;
	m_simplificationTolerance = 0.01f;
	m_shrinkByRadius = true;
	m_featurePreservationFactor = 0.0f;
	m_buildFaces = true;
	m_buildMassProperties = true;
	hknpShape::MassConfig mc;
	mc.m_quality = (hknpShape::MassConfig::Quality)2;
	mc.m_inertiaFactor = 1.5f;
	mc.m_massOrNegativeDensity = -1.0f;
	m_massConfig = mc;
	m_extraTransform = 0;
	m_sizeOfBaseClass = 80;
	m_maxNumVertices = 252;
	m_checkForDegenerateFaces = false;
	m_verbose = false;
}
}   // namespace f4m_14164d0f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14164ddf0
// hknpConvexShape::createFromHalfExtents   hknpconvexshape.cpp:392
namespace f4m_14164de00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpConvexShape
{
public:
    struct BuildConfig;
};

hknpConvexShape* hknpConvexShape_createFromAabb(const hkVector4f* bounds, float radius, const hknpConvexShape::BuildConfig& config);

hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f& halfExtents, float radius, const hknpConvexShape::BuildConfig& config)
{
    hkVector4f bounds[2];
    bounds[1].quad = halfExtents.quad;
    __m128i mask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), 0);
    bounds[0].quad = _mm_xor_ps(_mm_castsi128_ps(mask), halfExtents.quad);
    return hknpConvexShape_createFromAabb(bounds, radius, config);
}
}   // namespace f4m_14164de00

// @f4 0x14164e750
// hknpConvexShape::hknpConvexShape   hknpconvexshape.cpp:38
namespace f4m_14164e760 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x08];
    unsigned short m_flags;
    unsigned char m_padding12_30[0x30 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x14164e760
hknpConvexShape::hknpConvexShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 1;
}
}   // namespace f4m_14164e760

// @f4 0x14164e790
// hknpConvexShape::getSupportingVertexRef   hknpconvexshape.cpp:578
namespace f4m_14164e7a0 {
extern const __declspec(align(16)) float DAT_142dccd30[20];
extern const __declspec(align(16)) __m128i DAT_142cfd820[2];
struct ConvexVertexArray {
    uint16_t count;
    uint16_t offset;
    const __m128* GetData() const {
        return reinterpret_cast<const __m128*>(reinterpret_cast<const uint8_t*>(this) + offset);
    }
};
struct ConvexShape {
    uint8_t unk00[0x30];
    ConvexVertexArray vertices;
    void hknpConvexShape_getSupportingVertexRef(const __m128& direction, __m128* vertexOut) const;
};
static inline __m128 DotFour(const __m128* block, __m128 direction) {
    __m128 p0 = _mm_mul_ps(direction, block[0]);
    __m128 p1 = _mm_mul_ps(block[1], direction);
    __m128 p2 = _mm_mul_ps(block[2], direction);
    __m128 p3 = _mm_mul_ps(block[3], direction);
    __m128 lo01 = _mm_shuffle_ps(p0, p1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(p0, p1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(p2, p3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(p2, p3, 0xee);
    __m128 y = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 x = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 z = _mm_shuffle_ps(hi01, hi23, 0x88);
    return _mm_add_ps(z, _mm_add_ps(y, x));
}
// src: PC_PDB_2019 0x14164e7a0
void ConvexShape::hknpConvexShape_getSupportingVertexRef(const __m128& direction, __m128* vertexOut) const {
    const uint16_t vc = vertices.count;
    const __m128* data = vertices.GetData();
    int remaining = (int)vc - 4;
    __m128 dir = direction;
    const __m128* block = data;
    __m128 best = DotFour(block, dir);
    block += 4;
    const __m128i step = DAT_142cfd820[1];
    __m128i indices = _mm_castps_si128(_mm_load_ps(DAT_142dccd30 + 4));
    __m128i bestIndices = indices;
    for (; remaining > 0; remaining -= 4) {
        indices = _mm_add_epi32(indices, step);
        __m128 dots = DotFour(block, dir);
        block += 4;
        __m128 mask = _mm_cmplt_ps(best, dots);
        best = _mm_or_ps(_mm_and_ps(mask, dots), _mm_andnot_ps(mask, best));
        __m128i imask = _mm_castps_si128(mask);
        bestIndices = _mm_or_si128(_mm_andnot_si128(imask, bestIndices), _mm_and_si128(imask, indices));
    }
    __m128i rotatedIndices = _mm_shuffle_epi32(bestIndices, 0x39);
    __m128 bestCopy = best;
    __m128 rotated = _mm_shuffle_ps(bestCopy, bestCopy, 0x39);
    __m128 cmp = _mm_cmple_ps(bestCopy, rotated);
    __m128 maxv = _mm_max_ps(rotated, bestCopy);
    __m128i im0 = _mm_castps_si128(cmp);
    __m128i index = _mm_or_si128(_mm_and_si128(rotatedIndices, im0), _mm_andnot_si128(im0, bestIndices));
    __m128 maxCopy = maxv;
    __m128 high = _mm_shuffle_ps(maxCopy, maxCopy, 0xaa);
    __m128i im1 = _mm_castps_si128(_mm_cmple_ps(maxCopy, high));
    index = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(index, 0xaa), im1), _mm_andnot_si128(im1, index));
    *vertexOut = vertices.GetData()[_mm_cvtsi128_si32(index)];
}
}   // namespace f4m_14164e7a0

// @f4 0x14164e950
// hknpConvexShape::calcAabb   hknpconvexshape.cpp:64
#pragma push_macro("g_vectorfConstants")
namespace f4m_14164e960 {
#define g_vectorfConstants g_vectorfConstants_f

class hkRefCountedProperties;

class hknpShape : public hkReferencedObject {
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hkcdVertex : public hkVector4f {};

template <class T>
class hkRelArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpConvexShape : public hknpShape {
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const;

private:
    hkRelArray<hkcdVertex> m_vertices;
};

__forceinline void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const hkRotationf& rotation = transform.getRotation();
    for (int i = 0; i < m_vertices.getSize(); i += 4) {
        const hkVector4f columnX = rotation.getColumn<0>();
        const hkVector4f columnY = rotation.getColumn<1>();
        const hkVector4f columnZ = rotation.getColumn<2>();
        const hkVector4f vertex0 = vertices[0];
        const hkVector4f vertex1 = vertices[1];
        const hkVector4f vertex2 = vertices[2];
        const hkVector4f vertex3 = vertices[3];
        vertices += 4;

        hkVector4f a, b, c, d;
        hkVector4f ax, bx, cx, dx;
        ax.setMul(columnX, vertex0.getComponent<0>());
        bx.setMul(columnX, vertex1.getComponent<0>());
        cx.setMul(columnX, vertex2.getComponent<0>());
        dx.setMul(columnX, vertex3.getComponent<0>());
        a.setMul(columnY, vertex0.getComponent<1>());
        b.setMul(columnY, vertex1.getComponent<1>());
        c.setMul(columnY, vertex2.getComponent<1>());
        d.setMul(columnY, vertex3.getComponent<1>());
        a.add(ax);
        b.add(bx);
        c.add(cx);
        d.add(dx);
        a.addMul(columnZ, vertex0.getComponent<2>());
        b.addMul(columnZ, vertex1.getComponent<2>());
        c.addMul(columnZ, vertex2.getComponent<2>());
        d.addMul(columnZ, vertex3.getComponent<2>());
        bounds.includePoint(a);
        bounds.includePoint(b);
        bounds.includePoint(c);
        bounds.includePoint(d);
    }
    const hkVector4f translation = transform.getTranslation();
    aabb.m_min.setAdd(bounds.m_min, translation);
    aabb.m_max.setAdd(bounds.m_max, translation);
}

// src: PC_PDB_2019 0x14164e960
void hknpConvexShape::calcAabb(const hkTransformf& transform, hkAabb& aabb) const
{
    calcAabbNoRadius(transform, aabb);
    hkSimdFloat32 radius;
    radius.setFromFloat(m_convexRadius);
    aabb.expandBy(radius);
}
}   // namespace f4m_14164e960
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14164eb00
// hknpConvexShape::calcSize   hknpconvexshape.cpp:73
namespace f4m_14164eb10 {
// Havok convex-shape types. The shared headers do not declare them.
// src: PC_PDB_2019 0x14164eb10

class hkcdVertex
{
public:
    float m_position[4]; // 0x00
};

template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    unsigned short m_size;  // 0x00
    unsigned short m_flags; // 0x02
    int m_pad;              // 0x04
    T* m_data;              // 0x08
};

class hknpShape
{
public:
    virtual ~hknpShape();

private:
    void* m_shapeData[5]; // 0x08
};

class hknpConvexShape : public hknpShape
{
public:
    virtual int calcSize() const;

private:
    hkRelArray<hkcdVertex> m_vertices; // 0x30
};

int hknpConvexShape::calcSize() const
{
    int size = (m_vertices.getSize() >> 2) * 64;
    size = (size + 0xf) & 0xfffffff0;
    return (size + (int)sizeof(hknpConvexShape)) & 0xfffffff0;
}
}   // namespace f4m_14164eb10

// @f4 0x14164eb20
// hknpConvexShape::getNumberOfSupportVertices   hknpconvexshape.cpp:566
namespace f4m_14164eb30 {
// src: PC_PDB_2019 0x14164eb30
class hknpConvexShape {
public:
    virtual int getNumberOfSupportVertices() const;
};

int hknpConvexShape::getNumberOfSupportVertices() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace f4m_14164eb30

// @f4 0x14164eb30
// hknpConvexShape::getSupportVertices   hknpconvexshape.cpp:571
namespace f4m_14164eb40 {
class hkcdVertex
{
};

class hkRelArray
{
public:
    unsigned char m_flags;
    unsigned char m_capacityFlags;
    unsigned short m_relativeOffset;
    unsigned int m_size;

    hkcdVertex const* vertices() const
    {
        return (hkcdVertex const*)((char const*)this + m_relativeOffset);
    }
};

// src: PC_PDB_2019 0x14164eb40
class hknpConvexShape
{
public:
    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;

    void* m_field0;
    void* m_field1;
    void* m_field2;
    void* m_field3;
    void* m_field4;
    hkRelArray m_vertices;
};

hkcdVertex const* hknpConvexShape::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    return m_vertices.vertices();
}
}   // namespace f4m_14164eb40

// @f4 0x14164eb50
// hknpConvexShape::getFaceVertices   hknpconvexshape.cpp:606
namespace f4m_14164eb60 {
// src: PC_PDB_2019 0x14164eb60
class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};
class hkcdVertex : public hkVector4f {};

template <class T> class hkRelArray
{
public:
    unsigned short m_size;
    unsigned short m_offset;
    const T* begin() const { return (const T*)((const char*)this + m_offset); }
    const T& operator[](int i) const { return begin()[i]; }
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12();
    virtual int getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const; // slot 13 (+0x68)
};

class hknpConvexShape : public hknpShape
{
public:
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const;
    char pad08[0x28];
    hkRelArray<hkcdVertex> m_vertices; // +0x30
};

int hknpConvexShape::getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const
{
    int dummy;
    getFaceInfo(faceId, planeOut, dummy);
    const hkcdVertex* vertices = m_vertices.begin();
    verticesOut[0] = vertices[(faceId >> 24) & 0xff];
    verticesOut[1] = vertices[(faceId >> 16) & 0xff];
    verticesOut[2] = vertices[(faceId >> 8) & 0xff];
    verticesOut[3] = vertices[faceId & 0xff];
    return 4;
}
}   // namespace f4m_14164eb60

// @f4 0x14164ebf0
// hknpConvexShape::getFaceInfo   hknpconvexshape.cpp:1075
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14164ec00 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkRefCountedProperties;

class hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

template <class T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f
{
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minHalfAngleOut) const;

protected:
    hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x14164ec00
void hknpConvexShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minHalfAngleOut) const
{
    const hkcdVertex* vertices = m_vertices.begin();
    const hkLong packedIndices = faceId;
    const hkLong aIndex = (packedIndices >> 24) & 0xff;
    const hkLong bIndex = (packedIndices >> 16) & 0xff;
    const hkLong cIndex = (packedIndices >> 8) & 0xff;
    const hkLong dIndex = packedIndices & 0xff;
    const hkVector4f a = vertices[aIndex];
    const hkVector4f points[] = {
        a, vertices[bIndex], vertices[cIndex], vertices[dIndex]
    };

    hkVector4f diagonalAC, diagonalBD;
    diagonalAC.setSub(points[2], points[0]);
    diagonalBD.setSub(points[3], points[1]);
    planeOut.setCross(diagonalAC, diagonalBD);
    planeOut.normalizeIfNotZero<3>();
    planeOut.setPlaneConstant(a);
    minHalfAngleOut = 0;
}
}   // namespace f4m_14164ec00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14164f950
// hknpConvexShape::getShapeKeys   hknpconvexshape.cpp:540
namespace f4m_14164f960 {
uint64_t hknpConvexShape_getShapeKeys(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t *argument5)
{
  if (argument4 == -1) {
    *argument2 = *argument5;
    return 1;
  }
  return 0;
}
}   // namespace f4m_14164f960

// @f4 0x14164f970
// hknpConvexShape::getLeafShapes   hknpconvexshape.cpp:555
namespace f4m_14164f980 {
class hknpShape {
public:
    virtual ~hknpShape();
};

struct hknpShapeCollector {
    uint8_t pad00[0x50];
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const;
};

// src: PC_PDB_2019 0x14164f980
int hknpConvexShape::getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const {
    (void)keys;
    (void)numKeys;
    collector->m_flags &= ~8u;
    collector->m_shapeOut = this;
    return 1;
}
}   // namespace f4m_14164f980

// @f4 0x141650e00
// hknpConvexShape::queryAabbImpl   hknpconvexshape.cpp:92
namespace f4m_141650e10 {
struct hknpCollisionQuery_1416e24e0 { unsigned char pad[0x20]; };
struct hknpAabbQuery_1416e24e0 : hknpCollisionQuery_1416e24e0 { hkAabb m_aabb; };
struct hknpShapeQueryInfo_1416e24e0 { unsigned char pad[0x18]; unsigned int m_key; };
struct hknpQueryFilterData_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpCollisionQueryContext_1416e24e0 { void* m_dispatcher; };

struct FilterInput_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct Dispatcher_1416e24e0 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput_1416e24e0& queryInput, const FilterInput_1416e24e0& targetInput) { return false; }
};
struct ShapeBase_1416e24e0 {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : ShapeBase_1416e24e0 {
    virtual void hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
        const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
        const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
        const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf DAT_143828620;
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
    const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
    const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput_1416e24e0 targetSide;
    FilterInput_1416e24e0 querySide;
    hkAabb targetAabb;
    calcAabb(DAT_143828620, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    Dispatcher_1416e24e0* dispatcher = *(Dispatcher_1416e24e0**)&query;
    if (!dispatcher) goto appendHit;

    querySide.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    querySide.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    querySide.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    querySide.m_body = *(const hkUint64*)&queryShapeInfo;
    querySide.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    querySide.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    querySide.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    querySide.m_shape = 0;

    targetSide.m_materialId = targetShapeFilterData.m_materialId;
    targetSide.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    targetSide.m_userData = targetShapeFilterData.m_userData;
    targetSide.m_body = *(const hkUint64*)&targetShapeInfo;
    targetSide.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    targetSide.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    targetSide.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    targetSide.m_shape = this;

    if (!dispatcher->queryAabb(5, true, querySide, targetSide))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace f4m_141650e10

// @f4 0x141650fc0
// hknpConvexShape::queryAabbImpl   hknpconvexshape.cpp:148
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141650fd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Physics (hknp) types used by hknpConvexShape::queryAabbImpl. Only the members this function touches are named;
// the rest are per-offset placeholders.

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 00
    hkVector4f m_unknown40;     // 40
    hkVector4f m_unknown50;     // 50
    hknpBodyId m_id;            // 60
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;             // 00
    hkPadSpu<hkUint32> m_collisionFilterInfo; // 04
    hkPadSpu<hkUint64> m_userData;           // 08
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                    // 00
    hkPadSpu<const hknpShape*> m_rootShape;              // 08
    hkPadSpu<const hknpShape*> m_parentShape;            // 10
    hknpShapeKeyPath m_shapeKeyPath;                     // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;        // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;    // 28
    hkPadSpu<float> m_shapeConvexRadius;                 // 30
    hkPadSpu<hkUint32> m_shapeIsScaled;                  // 34
    hkPadSpu<hkUint32> m_shapeScaleMode;                 // 38
    hkVector4f m_shapeScale;                             // 40
    hkVector4f m_shapeScaleOffset;                       // 50
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;            // 00
        hkPadSpu<const hknpBody*> m_body;            // 10
        hkPadSpu<const hknpShape*> m_rootShape;      // 18
        hkPadSpu<const hknpShape*> m_parentShape;    // 20
        hkPadSpu<hkUint32> m_shapeKey;               // 28
        hkPadSpu<const hknpShape*> m_shape;          // 30
    };
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;       // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint64 m_unknown18;                // 18
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;                       // 20
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                         // 00
        hknpMaterialId m_shapeMaterialId;            // 04
        hkUint32 m_shapeKey;                         // 08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo; // 0C
        hkPadSpu<hkUint64> m_shapeUserData;          // 10
    };
    hkVector4f m_position;               // 00
    hkVector4f m_normal;                 // 10
    hkPadSpu<float> m_fraction;          // 20
    BodyInfo m_queryBodyInfo;            // 28
    BodyInfo m_hitBodyInfo;              // 40
    hkUint64 m_queryType;                // 58
};


class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void unknown10();
    virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpCollisionQueryContext;

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
};

struct hknpQueryAabbNmpUtil
{
    static hkUint32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmpInOut) const;
    void* m_vertices;
    void* m_unknown38;
};


static __forceinline void addAabbHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                      const hknpQueryFilterData& targetShapeFilterData,
                                      const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

// src: PC_PDB_2019 0x141650fd0
void hknpConvexShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                                    hkAabb* nmpInOut) const
{
    hkAabb targetAabb;
    calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil::checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = this;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    addAabbHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace f4m_141650fd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416511c0
// hknpConvexShape::buildMassProperties   hknpconvexshape.cpp:524
namespace f4m_1416511d0 {
struct hkResult { hkResult() {} int m_enum; };
class hkVector4f { public: float v[4]; };
struct hkDiagonalizedMassProperties;

template <class T>
struct hkRelArray
{
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	uint16_t m_size;    // 00
	uint16_t m_offset;  // 02
};

class hknpShape
{
public:
	struct MassConfig;
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

	uint8_t unk08[0xC];
	float m_convexRadius;  // 14
	uint8_t unk18[0x18];
};

class hknpConvexShape;

struct hknpConvexShapeUtil { static int getNumberOfUniqueVertices(const hknpConvexShape* shape); };
struct hknpShapeUtil
{
	static hkResult buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices, int numVertices, float radius, hkDiagonalizedMassProperties& out);
};

class hknpConvexShape : public hknpShape
{
public:
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	hkRelArray<hkVector4f> m_vertices;  // 30
};

// src: PC_PDB_2019 0x1416511d0
void hknpConvexShape::buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const
{
	const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(this);
	const hkResult result = hknpShapeUtil::buildHullMassProperties(massConfig, m_vertices.begin(), numVertices, m_convexRadius, massPropertiesOut);
	if (result.m_enum == 1)
		hknpShape::buildMassProperties(massConfig, massPropertiesOut);
}
}   // namespace f4m_1416511d0

// @f4 0x141651240
// hknpConvexShape::buildSurfaceGeometry   hknpconvexshape.cpp:80
namespace f4m_141651250 {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int hknpShapeUtil_createConvexHullGeometry(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x141651250
BuildConfig* hknpConvexShape_buildSurfaceGeometry(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    hknpShapeUtil_createConvexHullGeometry(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace f4m_141651250

// @f4 0x141651270
// hkcdPointSegmentDistanceSquared   hkcddistancepointline.inl:37
namespace f4m_141651280 {
// src: PC_PDB_2019 0x141651280
hkSimdFloat32 hkcdPointSegmentDistanceSquared_f(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_141651280

// @f4 0x141651360
// `anonymous namespace'::prevFaceIdStillGood   hknpconvexshape.cpp:632
namespace f4m_141651370 {
// Only the two virtual entries this function calls are named.
// src: reasoned (Havok hknpShape face queries; slots 0x68 and 0x70)
class hknpConvexShape
{
public:
	virtual void unknown00();
	virtual void unknown08();
	virtual void unknown10();
	virtual void unknown18();
	virtual void unknown20();
	virtual void unknown28();
	virtual void unknown30();
	virtual void unknown38();
	virtual void unknown40();
	virtual void unknown48();
	virtual void unknown50();
	virtual void unknown58();
	virtual void unknown60();
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual void getFaceVertices(int faceId, hkVector4f& planeOut, hkVector4f* vertexBuffer) const;
};

namespace
{
	// True when the stored face id still describes the face the direction and the
	// support point were found for. The point is projected into the plane basis of
	// the face and has to land inside one of its two triangles.
	// src: PC_PDB_2019 0x141651370
	bool prevFaceIdStillGood(const hknpConvexShape* shape, const hkVector4f& direction, const hkVector4f& gskPoint_local, int origFaceIdB)
	{
		if (origFaceIdB == -1)
			return false;

		hkVector4f negDirection;
		negDirection.setNeg4(direction);

		int dummy;
		hkVector4f prevPlane;
		hkVector4f plane2;
		hkVector4f verticesB_inB[4];
		hkVector4f verticesB_inA_0[4];
		// The basis is built in place over the face-relative vertices.
		hkMatrix3f& M = reinterpret_cast<hkMatrix3f&>(verticesB_inA_0);

		shape->getFaceInfo(origFaceIdB, prevPlane, dummy);

		if (prevPlane.dot3(negDirection) > 0.99f)
		{
			shape->getFaceVertices(origFaceIdB, plane2, verticesB_inB);

			hkVector4f point = gskPoint_local;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[0]);

			hkVector4f pointOffset;
			pointOffset.setSub(point, verticesB_inB[0]);

			hkVector4f normal;
			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			hkVector4f bary;
			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[2]);

			pointOffset.setSub(point, verticesB_inB[2]);

			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;
		}
		return false;
	}
}
}   // namespace f4m_141651370

// @f4 0x141652030
// hkVector4f::normalizeIfNotZero<3>   hkvector4f.inl:1071
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141652040 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

// src: PC_PDB_2019 0x141652040
hkBool32 normalizeIfNotZero(hkVector4f& v)
{
    return v.normalizeIfNotZero<3>();
}
}   // namespace f4m_141652040
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141652170
// hknpShapeMassProperties::operator new   hknpshape.h:560
namespace f4m_141652180 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpShapeMassProperties_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141652180
