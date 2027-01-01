#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3A.h"
#include <cmath>
#include "BSSpinLock.h"

// @f4 0x1424c4360
// BSNavmeshMath::OrientedBoundingBox::Contains   bsnavmeshmath.cpp:2652
namespace f4m_1424c4370 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains(NiPoint3 const& arPoint) const;

	NiTransform Transform;
	NiPoint3 MinLocalPos;
	NiPoint3 MaxLocalPos;
};
}

// Q14: Inlined NiPoint3A with 16-byte alignment and SIMD operators
// (shared NiPoint3A.h lacks align(16) and NiTransform.h declares Invert and operator* out of line).
struct __declspec(align(16)) OBB_AlignedPoint3 : public NiPoint3
{
	OBB_AlignedPoint3() {}
	OBB_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
	OBB_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
	OBB_AlignedPoint3(const __m128& akVec) { *reinterpret_cast<__m128*>(this) = akVec; }

	OBB_AlignedPoint3 operator+(const OBB_AlignedPoint3& akOther) const
	{
		return OBB_AlignedPoint3(_mm_add_ps(*reinterpret_cast<const __m128*>(this), *reinterpret_cast<const __m128*>(&akOther)));
	}

	OBB_AlignedPoint3 operator*(float afScale) const
	{
		return OBB_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
	}

	unsigned char pad_000c[0x4];
};

static inline void InvertTransform(const NiTransform& akSrc, NiTransform& arDest)
{
	using namespace DirectX;

	XMMATRIX mRotation(
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[0].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[1].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[2].m_pt),
		g_XMIdentityR3.v);
	XMMATRIX mInverseRotation;

	// Q14: DirectX::XMMatrixTranspose expanded with vTranslateScale before vTemp4 and dead r[3] write.
	XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
	XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTranslateScale = _mm_load_ps(&akSrc.m_Translate.x);
	XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

	mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
	mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

	XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
	XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

	_mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

	XMVECTOR vRotatedTranslate =
		XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
		XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
		XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
	XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

	XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
	vSwapped = _mm_move_ss(vSwapped, vInvScale);
	_mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline OBB_AlignedPoint3 TransformPoint(const NiTransform& akXF, const NiPoint3& akPoint)
{
	return OBB_AlignedPoint3(
		akXF.m_Rotate.m_pEntry[0].v.x * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.x * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.x * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.y * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.y * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.y * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.z * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.z * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
		akXF.m_fScale +
		OBB_AlignedPoint3(akXF.m_Translate);
}

// src: PC_PDB_2019 0x1424c4370
bool BSNavmeshMath::OrientedBoundingBox::Contains(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && !(localPos.x > MaxLocalPos.x) &&
	       localPos.y >= MinLocalPos.y && !(localPos.y > MaxLocalPos.y) &&
	       localPos.z >= MinLocalPos.z && !(localPos.z > MaxLocalPos.z);
}
}   // namespace f4m_1424c4370

// @f4 0x1424c4560
// BSNavmeshMath::OrientedBoundingBox::Contains2D   bsnavmeshmath.cpp:2666
namespace f4m_1424c4570 {
namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains2D(NiPoint3 const& arPoint) const;

	NiTransform Transform;
	NiPoint3 MinLocalPos;
	NiPoint3 MaxLocalPos;
};
}

// Q14: Inlined NiPoint3A with 16-byte alignment and SIMD operators
// (shared NiPoint3A.h lacks align(16) and NiTransform.h declares Invert and operator* out of line).
struct __declspec(align(16)) OBB_AlignedPoint3 : public NiPoint3
{
	OBB_AlignedPoint3() {}
	OBB_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
	OBB_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
	OBB_AlignedPoint3(const __m128& akVec) { *reinterpret_cast<__m128*>(this) = akVec; }

	OBB_AlignedPoint3 operator+(const OBB_AlignedPoint3& akOther) const
	{
		return OBB_AlignedPoint3(_mm_add_ps(*reinterpret_cast<const __m128*>(this), *reinterpret_cast<const __m128*>(&akOther)));
	}

	OBB_AlignedPoint3 operator*(float afScale) const
	{
		return OBB_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
	}

	unsigned char pad_000c[0x4];
};

static inline void InvertTransform(const NiTransform& akSrc, NiTransform& arDest)
{
	using namespace DirectX;

	XMMATRIX mRotation(
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[0].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[1].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[2].m_pt),
		g_XMIdentityR3.v);
	XMMATRIX mInverseRotation;

	// Q14: DirectX::XMMatrixTranspose expanded with vTranslateScale before vTemp4 and dead r[3] write.
	XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
	XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTranslateScale = _mm_load_ps(&akSrc.m_Translate.x);
	XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

	mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
	mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

	XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
	XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

	_mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

	XMVECTOR vRotatedTranslate =
		XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
		XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
		XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
	XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

	XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
	vSwapped = _mm_move_ss(vSwapped, vInvScale);
	_mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline OBB_AlignedPoint3 TransformPoint(const NiTransform& akXF, const NiPoint3& akPoint)
{
	return OBB_AlignedPoint3(
		akXF.m_Rotate.m_pEntry[0].v.x * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.x * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.x * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.y * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.y * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.y * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.z * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.z * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
		akXF.m_fScale +
		OBB_AlignedPoint3(akXF.m_Translate);
}

// src: PC_PDB_2019 0x1424c4570
bool BSNavmeshMath::OrientedBoundingBox::Contains2D(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && localPos.x <= MaxLocalPos.x &&
	       localPos.y >= MinLocalPos.y && localPos.y <= MaxLocalPos.y;
}
}   // namespace f4m_1424c4570

// @f4 0x1424c4750
// BSNavmeshMath::AxisAlignedBoundingBox::AxisAlignedBoundingBox   bsnavmeshmath.cpp:2563
namespace f4m_1424c4760 {
struct BoundsPoint {
  float x, y, z;
  BoundsPoint &operator=(const BoundsPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  BoundsPoint() {}
  BoundsPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct __declspec(align(16)) PackedBoxVector {
  union {
    float coordinates[3];
    __m128 packed;
  };

  PackedBoxVector operator*(float scale) const {
    PackedBoxVector result;
    result.packed =
        _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
    return result;
  }

  PackedBoxVector &operator+=(PackedBoxVector rhs) {
    packed = _mm_add_ps(packed, rhs.packed);
    return *this;
  }

  PackedBoxVector operator+(PackedBoxVector rhs) const {
    PackedBoxVector sum = *this;
    sum += rhs;
    return sum;
  }
};

struct TransformedBounds {
  float basis[3][4];
  BoundsPoint translation;
  float scale;
  BoundsPoint lower, upper;
};

struct AxisBounds {
  BoundsPoint lower, upper;
};

// src: reasoned from the extrema of the eight transformed corners
AxisBounds &ComputeWorldBoxBounds(AxisBounds &result,
                                  const TransformedBounds &box) {
  result.lower = BoundsPoint(FLT_MAX, FLT_MAX, FLT_MAX);
  result.upper = BoundsPoint(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  const BoundsPoint corners[8] = {
      BoundsPoint(box.lower.x, box.lower.y, box.lower.z),
      BoundsPoint(box.upper.x, box.lower.y, box.lower.z),
      BoundsPoint(box.lower.x, box.upper.y, box.lower.z),
      BoundsPoint(box.upper.x, box.upper.y, box.lower.z),
      BoundsPoint(box.lower.x, box.lower.y, box.upper.z),
      BoundsPoint(box.upper.x, box.lower.y, box.upper.z),
      BoundsPoint(box.lower.x, box.upper.y, box.upper.z),
      BoundsPoint(box.upper.x, box.upper.y, box.upper.z)};
  for (int i = 0; i < 8; ++i) {
    const BoundsPoint &p = corners[i];
    PackedBoxVector offset;
    offset.coordinates[0] = box.translation.x;
    offset.coordinates[1] = box.translation.y;
    offset.coordinates[2] = box.translation.z;
    PackedBoxVector rotation;
    const float y = p.y;
    const float x = p.x;
    const float z = p.z;
    for (int j = 0; j < 3; ++j)
      rotation.coordinates[j] =
          box.basis[0][j] * x + box.basis[1][j] * y + box.basis[2][j] * z;
    const PackedBoxVector world = offset + rotation * box.scale;
    const __m128 point = world.packed;
    result.lower.x = !(point.m128_f32[0] < result.lower.x) ? result.lower.x
                                                           : point.m128_f32[0];
    result.lower.y = !(point.m128_f32[1] < result.lower.y) ? result.lower.y
                                                           : point.m128_f32[1];
    result.lower.z = !(point.m128_f32[2] < result.lower.z) ? result.lower.z
                                                           : point.m128_f32[2];
    result.upper.x = !(point.m128_f32[0] > result.upper.x) ? result.upper.x
                                                           : point.m128_f32[0];
    result.upper.y = !(point.m128_f32[1] > result.upper.y) ? result.upper.y
                                                           : point.m128_f32[1];
    result.upper.z = !(point.m128_f32[2] > result.upper.z) ? result.upper.z
                                                           : point.m128_f32[2];
  }
  return result;
}
}   // namespace f4m_1424c4760

// @f4 0x1424c49d0
// BSNavmeshMath::DistanceFromLine   bsnavmeshmath.cpp:613
namespace f4m_1424c49e0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};  // src: PC_PDB_2019

class BSNavmeshMath {  // src: PC_PDB_2019 0x1424c49e0
public:
    static float DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                  const NiPoint3A& arLineEndC);
};

namespace {
inline float SumComponents(__m128 products) {  // src: reasoned name for summing three spatial components
    __m128 yz = _mm_shuffle_ps(products, products, _MM_SHUFFLE(2, 1, 2, 1));
    products = _mm_add_ss(products, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    products = _mm_add_ss(products, yz);
    return products.m128_f32[0];
}
}

// src: PC_PDB_2019 0x1424c49e0
float BSNavmeshMath::DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                     const NiPoint3A& arLineEndC) {
    const __m128 start = _mm_load_ps(&arLineStartC.x);
    const __m128 point = _mm_load_ps(&arPointC.x);
    __m128 line = _mm_load_ps(&arLineEndC.x);
    line = _mm_sub_ps(line, start);
    __m128 offset = point;
    __m128 lineSquares = line;
    offset = _mm_sub_ps(offset, start);
    lineSquares = _mm_mul_ps(lineSquares, line);
    offset = _mm_mul_ps(offset, line);
    const float projection = SumComponents(offset) / SumComponents(lineSquares);
    const __m128 scaled = _mm_mul_ps(_mm_set1_ps(projection), line);
    const __m128 closest = _mm_add_ps(scaled, start);
    const __m128 displacement = _mm_sub_ps(point, closest);
    const float lengthSquared = SumComponents(_mm_mul_ps(displacement, displacement));
    return sqrtf(lengthSquared);
}
}   // namespace f4m_1424c49e0

// @f4 0x1424c4a50
// BSNavmeshMath::SqrDistanceFromLine   bsnavmeshmath.cpp:624
namespace f4m_1424c4a60 {
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }

    __m128 Get() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& o) const { return NiPoint3A(_mm_sub_ps(Get(), o.Get())); }
    NiPoint3A operator+(const NiPoint3A& o) const { return NiPoint3A(_mm_add_ps(Get(), o.Get())); }
    NiPoint3A operator*(float s) const { return NiPoint3A(_mm_mul_ps(Get(), _mm_set1_ps(s))); }
    float Dot(const NiPoint3A& o) const
    {
        __m128 m = _mm_mul_ps(Get(), o.Get());
        __m128 t = _mm_shuffle_ps(m, m, 0x99);
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        m = _mm_add_ss(m, t);
        return _mm_cvtss_f32(m);
    }
    float SqrLength() const { return Dot(*this); }
};

class BSNavmeshMath
{
public:
    static float SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC);
};

// src: PC_PDB_2019 0x1424c4a60
float BSNavmeshMath::SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC)
{
    float num = (arPointC - arLineStartC).Dot(arSlopeC);
    float den = arSlopeC.Dot(arSlopeC);
    float t = num / den;
    NiPoint3A d = arPointC - (arSlopeC * t + arLineStartC);
    return d.Dot(d);
}
}   // namespace f4m_1424c4a60

// @f4 0x1424c4ad0
// BSNavmeshMath::DistanceFromSegment   bsnavmeshmath.cpp:853
namespace f4m_1424c4ae0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class BSNavmeshMath {
public:
  static float DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment);
};

// src: PC_PDB_2019 0x1424c4ae0
float BSNavmeshMath::DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment) {
  NiPoint3 segment = aSegmentEnd - aSegmentStart;
  float t = (aPoint.x - aSegmentStart.x) * segment.x + (aPoint.y - aSegmentStart.y) * segment.y + (aPoint.z - aSegmentStart.z) * segment.z;
  if (t <= 0.0f) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentStart;
    return (aPoint - aSegmentStart).Length();
  }
  float lengthSq = segment.SqrLength();
  if (lengthSq <= t) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentEnd;
    return (aPoint - aSegmentEnd).Length();
  }
  t /= lengthSq;
  NiPoint3 onSegment = segment * t + aSegmentStart;
  if (apRetInSegment)
    *apRetInSegment = true;
  if (apPointOnSegment)
    *apPointOnSegment = onSegment;
  return (aPoint - onSegment).Length();
}
}   // namespace f4m_1424c4ae0

// @f4 0x1424c4d50
// BSNavmeshMath::GetTriangleSmallestAngle   bsnavmeshmath.cpp:734
namespace f4m_1424c4d60 {
class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVertex, const NiPoint3& aV1, const NiPoint3& aV2);   // degrees
    static float GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2);
};

// BSNavmeshMath::GetTriangleSmallestAngle: the smallest inner angle of the triangle in degrees (0 for a degenerate
// one). The third angle is only measured when 180 minus the other two says it may be the smallest.
// src: PC_PDB_2019 0x1424c4d60
float BSNavmeshMath::GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2)
{
    float fAngle0 = GetInnerAngle(aV0, aV1, aV2);
    float fSmallest = fAngle0;
    float fAngle1 = GetInnerAngle(aV1, aV0, aV2);
    float fSum = fAngle0 + fAngle1;
    if (fSum >= 180.0f)
        return 0.0f;

    float fAngle2 = 180.0f - fSum;
    if (!(fAngle1 >= fSmallest))
        fSmallest = fAngle1;
    if (!(fAngle2 >= fSmallest))
        fSmallest = GetInnerAngle(aV2, aV1, aV0);
    return fSmallest;
}
}   // namespace f4m_1424c4d60

// @f4 0x1424c5000
// BSNavmeshMath::IsPointLeft   bsnavmeshmath.cpp:673
namespace f4m_1424c5010 {
struct Vec2
{
    float x;
    float y;

    Vec2() {}
    Vec2(float ax, float ay) : x(ax), y(ay) {}
};

inline Vec2 Sub(Vec2 a, const Vec2& b)
{
    Vec2 d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    return d;
}

// Counter-clockwise perpendicular.
inline Vec2 Perp(const Vec2& a)
{
    return Vec2(-a.y, a.x);
}

inline float Dot(const Vec2& a, const Vec2& b)
{
    return a.x * b.x + a.y * b.y;
}

// True when r lies strictly to the left of the directed line p -> q.
inline bool IsLeft(const Vec2& p, const Vec2& q, const Vec2& r)
{
    Vec2 n = Perp(Sub(q, p));
    return Dot(n, Sub(r, p)) > 0.0f;
}

// Orientation test on copies of the three points.
bool BSNavmeshMath_IsPointLeft(const Vec2& p, const Vec2& q, const Vec2& r)
{
    return IsLeft(Vec2(p.x, p.y), Vec2(q.x, q.y), Vec2(r.x, r.y));
}
}   // namespace f4m_1424c5010

// @f4 0x1424c5090
// BSNavmeshMath::IsPointLeft   bsnavmeshmath.cpp:684
namespace f4m_1424c50a0 {
class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2 operator-(const NiPoint2& other) const
    {
        NiPoint2 difference = *this;
        difference.x -= other.x;
        difference.y -= other.y;
        return difference;
    }

    float Dot(const NiPoint2& other) const
    {
        return x * other.x + y * other.y;
    }
};

class BSNavmeshMath
{
public:
    static bool IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point);
};

// src: PC_PDB_2019 0x1424c50a0
bool BSNavmeshMath::IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point)
{
    const NiPoint2 edge = end - start;
    const NiPoint2 normal = {-edge.y, edge.x};
    const NiPoint2 offset = point - start;
    return offset.Dot(normal) > 0.0f;
}
}   // namespace f4m_1424c50a0

// @f4 0x1424c50f0
// BSNavmeshMath::Get2DBaryCentricCoord   bsnavmeshmath.cpp:576
namespace f4m_1424c5100 {
// BSNavmeshMath::Get2DBaryCentricCoord: the barycentric coordinates of aLoc in the triangle aV0 aV1 aV2, in the XY plane;
// false for a degenerate triangle.

// src: PC_PDB_2019 (class key)
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float x;
    float y;
};

// src: PC_PDB_2019 (class key)
class BSNavmeshMath
{
public:
    static bool Get2DBaryCentricCoord(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2, const NiPoint3& aLoc, NiPoint3& aCoord);
    static bool Get2DBaryCentricCoord(const NiPoint2& aV0, const NiPoint2& aV1, const NiPoint2& aV2, const NiPoint2& aLoc, NiPoint3& aCoord);
};

inline bool BSNavmeshMath::Get2DBaryCentricCoord(const NiPoint2& aV0, const NiPoint2& aV1, const NiPoint2& aV2, const NiPoint2& aLoc, NiPoint3& aCoord)
{
    const float fDet = (aV1.x - aV0.x) * (aV2.y - aV0.y) - (aV2.x - aV0.x) * (aV1.y - aV0.y);
    if (fDet == 0.0f)
        return false;
    const float fInvDet = 1.0f / fDet;
    aCoord.x = ((aV1.x - aLoc.x) * (aV2.y - aLoc.y) - (aV2.x - aLoc.x) * (aV1.y - aLoc.y)) * fInvDet;
    aCoord.y = ((aV2.x - aLoc.x) * (aV0.y - aLoc.y) - (aV2.y - aLoc.y) * (aV0.x - aLoc.x)) * fInvDet;
    aCoord.z = ((aV1.y - aLoc.y) * (aV0.x - aLoc.x) - (aV0.y - aLoc.y) * (aV1.x - aLoc.x)) * fInvDet;
    return true;
}

// src: PC_PDB_2019 0x1424c5100
bool BSNavmeshMath::Get2DBaryCentricCoord(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2, const NiPoint3& aLoc, NiPoint3& aCoord)
{
    return Get2DBaryCentricCoord(NiPoint2(aV0.x, aV0.y), NiPoint2(aV1.x, aV1.y), NiPoint2(aV2.x, aV2.y), NiPoint2(aLoc.x, aLoc.y), aCoord);
}
}   // namespace f4m_1424c5100

// @f4 0x1424c5230
// BSNavmeshMath::Get2DBaryCentricCoord   bsnavmeshmath.cpp:582
namespace f4m_1424c5240 {
struct Point2_1424c5240
{
    float x;  
    float y;  
};

struct Object_1424c5240
{
    float x;  
    float y;  
    float z;  
};

bool BSNavmeshMath_Get2DBaryCentricCoord(const Point2_1424c5240* a, const Point2_1424c5240* b, const Point2_1424c5240* c, const Point2_1424c5240* d, Object_1424c5240* result)
{
    float denom = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (denom == 0.0f)
        return false;

    float inv = 1.0f / denom;

    float t = ((b->x - d->x) * (c->y - d->y) - (c->x - d->x) * (b->y - d->y)) * inv;
    result->x = t;

    float u = ((c->x - d->x) * (a->y - d->y) - (a->x - d->x) * (c->y - d->y)) * inv;
    result->y = u;

    float v = ((a->x - d->x) * (b->y - d->y) - (b->x - d->x) * (a->y - d->y)) * inv;
    result->z = v;

    return true;
}
}   // namespace f4m_1424c5240

// @f4 0x1424c5460
// BSNavmeshMath::ProjectPointOntoSegment   bsnavmeshmath.cpp:972
namespace f4m_1424c5470 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        z -= other.z;
        y -= other.y;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                       const NiPoint3& end, NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c5470
void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                          const NiPoint3& end, NiPoint3& result)
{
    NiPoint3 edge = end - start;
    NiPoint3 offset = point;
    offset -= start;
    const float projection = offset.Dot(edge);
    if (!(projection > 0.0f)) {
        result = start;
        return;
    }

    const float lengthSquared = edge.y * edge.y + edge.x * edge.x + edge.z * edge.z;
    if (projection >= lengthSquared) {
        result = end;
        return;
    }

    edge *= projection / lengthSquared;
    edge += start;
    result.x = edge.x;
    result.y = edge.y;
    result.z = edge.z;
}
}   // namespace f4m_1424c5470

// @f4 0x1424c5590
// BSNavmeshMath::ProjectPointOntoSegment   bsnavmeshmath.cpp:1007
namespace f4m_1424c55a0 {
// src: PC_PDB_2019 0x1424c55a0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3 operator*(float afScalar) const
	{
		NiPoint3 r;
		r.x = x * afScalar;
		r.y = y * afScalar;
		r.z = z * afScalar;
		return r;
	}
	NiPoint3 operator+(const NiPoint3& arPt) const
	{
		NiPoint3 r;
		r.x = x + arPt.x;
		r.y = y + arPt.y;
		r.z = z + arPt.z;
		return r;
	}
};

class BSNavmeshMath {
public:
	static void ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
	                                    const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint);
};

void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                            const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint)
{
	NiPoint3 seg;
	seg.x = arSegmentEnd.x - arSegmentStart.x;
	seg.y = arSegmentEnd.y - arSegmentStart.y;
	seg.z = arSegmentEnd.z - arSegmentStart.z;
	float lengthSq = seg.x * seg.x;
	lengthSq += seg.y * seg.y;
	lengthSq += seg.z * seg.z;
	if (lengthSq < 1.1920929e-7f) {
		arRetPoint.x = arSegmentEnd.x;
		arRetPoint.y = arSegmentEnd.y;
		arRetPoint.z = arSegmentEnd.z;
		arfRetPercent = 1.0f;
	} else {
		NiPoint3 diff;
		diff.x = arPoint.x - arSegmentStart.x;
		diff.y = arPoint.y - arSegmentStart.y;
		diff.z = arPoint.z - arSegmentStart.z;
		float dot = diff.x * seg.x + diff.y * seg.y + diff.z * seg.z;
		if (dot <= 0.0f) {
			arRetPoint.x = arSegmentStart.x;
			arRetPoint.y = arSegmentStart.y;
			arRetPoint.z = arSegmentStart.z;
			arfRetPercent = 0.0f;
		} else if (lengthSq <= dot) {
			arRetPoint.x = arSegmentEnd.x;
			arRetPoint.y = arSegmentEnd.y;
			arRetPoint.z = arSegmentEnd.z;
			arfRetPercent = 1.0f;
		} else {
			float t = dot / lengthSq;
			arfRetPercent = t;
			NiPoint3 projected = arSegmentStart + seg * t;
			arRetPoint.x = projected.x;
			arRetPoint.y = projected.y;
			arRetPoint.z = projected.z;
		}
	}
}
}   // namespace f4m_1424c55a0

// @f4 0x1424c5960
// BSNavmeshMath::GetIntersectionOfPlaneAndSegment   bsnavmeshmath.cpp:921
namespace f4m_1424c5970 {
extern const float DAT_142c4b198;

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}

    NiPoint3A(__m128 aQuad)
    {
        _mm_store_ps(&x, aQuad);
    }

    NiPoint3A& operator=(const NiPoint3A& arOther)
    {
        _mm_store_ps(&x, arOther.Load());
        return *this;
    }

    __m128 Load() const
    {
        return _mm_load_ps(&x);
    }

    NiPoint3A operator-(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_sub_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator+(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_add_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator*(float afScalar) const
    {
        __m128 s = _mm_set_ss(afScalar);
        return NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(s, s, 0), Load()));
    }

    float Dot(const NiPoint3A& arOther) const
    {
        __m128 m = _mm_mul_ps(Load(), arOther.Load());
        __m128 t = _mm_shuffle_ps(m, m, _MM_SHUFFLE(2, 1, 2, 1));
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        return _mm_cvtss_f32(_mm_add_ss(m, t));
    }

    float pad;
};

class BSNavmeshMath
{
public:
    // src: PC_PDB_2019 0x1424c5970
    static bool GetIntersectionOfPlaneAndSegment(
        const NiPoint3A& arPlaneNormal,
        float afPlaneDistance,
        const NiPoint3A& arSegmentPos0,
        const NiPoint3A& arSegmentPos1,
        NiPoint3A& arOutIntersection);
};

// src: PC_PDB_2019 0x1424c5970
bool BSNavmeshMath::GetIntersectionOfPlaneAndSegment(
    const NiPoint3A& arPlaneNormal,
    float afPlaneDistance,
    const NiPoint3A& arSegmentPos0,
    const NiPoint3A& arSegmentPos1,
    NiPoint3A& arOutIntersection)
{
    NiPoint3A kDelta = arSegmentPos1 - arSegmentPos0;
    float fDot0 = arPlaneNormal.Dot(arSegmentPos0);
    float fDot1 = arPlaneNormal.Dot(arSegmentPos1);

    if ((fDot0 < afPlaneDistance && fDot1 > afPlaneDistance) ||
        (fDot1 < afPlaneDistance && fDot0 > afPlaneDistance))
    {
        float fDenom = kDelta.Dot(arPlaneNormal);
        if (fabsf(fDenom) > DAT_142c4b198)
        {
            float fT = (afPlaneDistance - fDot0) / fDenom;
            if (fT >= 0.0f && fT <= 1.0f)
            {
                arOutIntersection = (kDelta * fT) + arSegmentPos0;
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1424c5970

// @f4 0x1424c6550
// BSNavmeshMath::IsPointInsideTriangle   bsnavmeshmath.cpp:1132
namespace f4m_1424c6560 {
class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);
};

extern float DAT_142c48d60;
extern float DAT_142c49190[4];

// src: PC_PDB_2019 0x1424c6560
bool BSNavmeshMath::IsPointInsideTriangle(NiPoint3 const& aTriVert1Loc, NiPoint3 const& aTriVert2Loc, NiPoint3 const& aTriVert3Loc, NiPoint3 const& aLocation, float& afZDiff, float afMaxZdistAbove, float afMaxZdistBelow)
{
    float y0 = aTriVert1Loc.y;
    float x0 = aTriVert1Loc.x;
    float y2 = aTriVert2Loc.y;
    float x2 = aTriVert2Loc.x;
    float y3 = aTriVert3Loc.y;
    float x3 = aTriVert3Loc.x;

    float area = (x2 - x0) * (y3 - y0) - (x3 - x0) * (y2 - y0);
    if (area == 0.0f)
        return false;

    float x1 = aLocation.x;
    float y1 = aLocation.y;
    float dx2 = x2 - x1;
    float dx3 = x3 - x1;
    float dy2 = y2 - y1;
    float dy3 = y3 - y1;
    float invArea = DAT_142c48d60 / area;

    float w0 = (dy3 * dx2 - dy2 * dx3) * invArea;
    if (!(w0 >= 0.0f))
        return false;

    float dy0 = y0 - y1;
    float dx0 = x0 - x1;
    float w1 = (dy0 * dx3 - dx0 * dy3) * invArea;
    if (!(w1 >= 0.0f))
        return false;

    float w2 = (dx0 * dy2 - dy0 * dx2) * invArea;
    if (!(w2 >= 0.0f))
        return false;

    float z = aLocation.z - (w1 * aTriVert2Loc.z + w0 * aTriVert1Loc.z + w2 * aTriVert3Loc.z);
    if (z > afMaxZdistAbove)
        return false;

    float lower = -afMaxZdistBelow;
    if (!(z >= lower))
        return false;

    afZDiff = z;
    return true;
}
}   // namespace f4m_1424c6560

// @f4 0x1424c66d0
// BSNavmeshMath::IsPointInsideTriangle   bsnavmeshmath.cpp:1192
namespace f4m_1424c66e0 {
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z, w;
  __m128 Get() const { return _mm_load_ps(&x); }
};

extern const NiPoint3A ZeroVectorSC;

static __forceinline __m128 Cross2D(__m128 aU, __m128 aV) {
  __m128 prod = _mm_mul_ps(_mm_shuffle_ps(aV, aV, 0x11), aU);
  prod = _mm_sub_ss(prod, _mm_shuffle_ps(prod, prod, 0x55));
  return _mm_shuffle_ps(prod, prod, 0);
}

static __forceinline bool Equal2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmpeq_ps(aA, aB)) & 3) == 3;
}

static __forceinline bool LessEqual2D(__m128 aA, __m128 aB) {
  return (_mm_movemask_ps(_mm_cmple_ps(aA, aB)) & 3) == 3;
}

class BSNavmeshMath {
public:
  static bool IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                    const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                    float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow);
};

// src: PC_PDB_2019 0x1424c66e0
bool BSNavmeshMath::IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                          const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                          float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow) {
  __m128 zero = ZeroVectorSC.Get();
  __m128 p0 = arTriPos0.Get();
  __m128 p1 = arTriPos1.Get();
  __m128 p2 = arTriPos2.Get();
  __m128 denom = Cross2D(_mm_sub_ps(p1, p0), _mm_sub_ps(p2, p0));
  if (!Equal2D(denom, zero)) {
    __m128 point = arPoint.Get();
    __m128 toP2 = _mm_sub_ps(p2, point);
    __m128 toP1 = _mm_sub_ps(p1, point);
    __m128 w0 = _mm_div_ps(Cross2D(toP1, toP2), denom);
    if (LessEqual2D(zero, w0)) {
      __m128 toP0 = _mm_sub_ps(p0, point);
      __m128 w1 = _mm_div_ps(Cross2D(toP2, toP0), denom);
      if (LessEqual2D(zero, w1)) {
        __m128 w2 = _mm_div_ps(Cross2D(toP0, toP1), denom);
        if (LessEqual2D(zero, w2)) {
          __m128 surface =
              _mm_add_ps(_mm_add_ps(_mm_mul_ps(w2, p2), _mm_mul_ps(w1, p1)), _mm_mul_ps(w0, p0));
          __m128 diff = _mm_sub_ps(arPoint.Get(), surface);
          float zDiff = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
          arOUTZDiff = zDiff;
          if (zDiff < -aMaxDistBelow || zDiff > aMaxDistAbove)
            return false;
          return true;
        }
        return false;
      }
      return false;
    }
    return false;
  }
  return false;

}
}   // namespace f4m_1424c66e0

// @f4 0x1424c6870
// BSNavmeshMath::SegmentPlaneIntersection   bsnavmeshmath.cpp:774
namespace f4m_1424c6880 {
class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath
{
public:
    static int SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                        const NiPoint3& planePoint, const NiPoint3& normal,
                                        NiPoint3* intersection);
};

// src: reasoned (intersection of a segment with the plane through planePoint)
int BSNavmeshMath::SegmentPlaneIntersection(const NiPoint3& start, const NiPoint3& end,
                                            const NiPoint3& planePoint, const NiPoint3& normal,
                                            NiPoint3* intersection)
{
    NiPoint3 direction = end - start;
    const NiPoint3 offset = start - planePoint;
    const float denominator = direction.Dot(normal);
    const float numerator = -offset.Dot(normal);
    if (fabsf(denominator) < 1.0e-7f) {
        return numerator == 0.0f ? -1 : 0;
    }

    const float t = numerator / denominator;
    if (t >= 0.0f && t <= 1.0f) {
        direction *= t;
        direction += start;
        *intersection = direction;
        return 1;
    }
    return 0;
}
}   // namespace f4m_1424c6880

// @f4 0x1424c69d0
// BSNavmeshMath::ClosestPointsBetweenLines   bsnavmeshmath.cpp:816
namespace f4m_1424c69e0 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3 operator-(const NavPoint3& rhs) const {
        return NavPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NavPoint3 operator+(const NavPoint3& rhs) const {
        return NavPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NavPoint3 operator*(float scale) const {
        return NavPoint3(x * scale, y * scale, z * scale);
    }

    float Dot(const NavPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// src: reasoned from the closest-point equations for two lines
void ClosestPointsOnNavLines(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, NavPoint3& firstPoint, NavPoint3& secondPoint)
{
    NavPoint3 u = b - a;
    NavPoint3 v = d - c;
    NavPoint3 w = a - c;
    float uu = u.Dot(u);
    float uv = u.Dot(v);
    float vv = v.Dot(v);
    float uw = u.Dot(w);
    float vw = v.Dot(w);
    float determinant = uu * vv - uv * uv;
    float s, t;
    if (determinant < 1.0e-7f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace f4m_1424c69e0

// @f4 0x1424c6c30
// BSNavmeshMath::Find2DIntersection   bsnavmeshmath.cpp:1245
namespace f4m_1424c6c40 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator+(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy += rhs;
        return copy;
    }
    NavPoint2 operator-(const NavPoint2& rhs) const {
        NavPoint2 copy(*this);
        copy -= rhs;
        return copy;
    }
    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool BSNavmeshMath_Find2DIntersection(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d,
                   NavPoint2& result) {
    float sideD = twiceArea(d, a, b);
    float sideC = twiceArea(c, a, b);
    if (sideC * sideD < 0.0f || sideC == 0.0f) {
        float sideA = twiceArea(a, c, d);
        float sideB = sideA + sideC - sideD;
        if (fabsf(sideB) < 0.1f)
            sideB = twiceArea(b, c, d);
        if (sideA * sideB <= 0.0f) {
            float fraction = sideA / (sideA - sideB);
            result = a + (b - a) * fraction;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424c6c40

// @f4 0x1424c6e90
// BSNavmeshMath::Find2DIntersection   bsnavmeshmath.cpp:1287
namespace f4m_1424c6ea0 {
class NiPoint2 {
public:
    float x, y;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(
        const NiPoint2& arP0,
        const NiPoint2& arP1,
        const NiPoint2& arQ0,
        const NiPoint2& arQ1);
};

bool BSNavmeshMath::Find2DIntersection(
    const NiPoint2& arP0,
    const NiPoint2& arP1,
    const NiPoint2& arQ0,
    const NiPoint2& arQ1)
{
    float a1 = (arP0.x - arQ1.x) * (arP1.y - arQ1.y) - (arP1.x - arQ1.x) * (arP0.y - arQ1.y);
    float a2 = (arP0.x - arQ0.x) * (arP1.y - arQ0.y) - (arP1.x - arQ0.x) * (arP0.y - arQ0.y);
    if (!(a2 * a1 > 0.0f)) {
        float a3 = (arQ0.x - arP0.x) * (arQ1.y - arP0.y) - (arQ1.x - arP0.x) * (arQ0.y - arP0.y);
        if (!((a3 + a2 - a1) * a3 >= 0.0f)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424c6ea0

// @f4 0x1424c6fa0
// BSNavmeshMath::Find2DIntersection   bsnavmeshmath.cpp:1359
namespace f4m_1424c6fb0 {
// src: reasoned (the unit's zero vector, read from a dynamically set global)
extern const __m128 ZeroVectorSC;

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection);
};

// src: reasoned (the 2D cross product a.x*b.y - a.y*b.x, splatted to all lanes)
static inline __m128 Cross2D(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(_mm_shuffle_ps(b, b, 0x11), a);
    v = _mm_sub_ss(v, _mm_shuffle_ps(v, v, 0x55));
    return _mm_shuffle_ps(v, v, 0);
}

// src: reasoned (true when x, y and z of a are all less than or equal to b)
static inline bool LessOrEqual3(__m128 a, __m128 b)
{
    return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7;
}

// src: PC_PDB_2019 0x1424c6fb0
bool BSNavmeshMath::Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection)
{
    static const __m128 vEpsilon = { 0.001f, 0.001f, 0.001f, 0.0f };   // src: reasoned (constant in the image)
    static const __m128 vOne = { 1.0f, 1.0f, 1.0f, 0.0f };             // src: reasoned (constant in the image)

    __m128 vAStart = _mm_load_ps(&arSegmentAStart.x);   // src: reasoned
    __m128 vA = _mm_sub_ps(_mm_load_ps(&arSegmentAEnd.x), vAStart);   // src: reasoned
    __m128 vBStart = _mm_load_ps(&arSegmentBStart.x);   // src: reasoned
    NiPoint3A kB;   // src: reasoned (segment B's direction)
    _mm_store_ps(&kB.x, _mm_sub_ps(_mm_load_ps(&arSegmentBEnd.x), vBStart));   // Q14: B's direction kept in a NiPoint3A and read again for each cross product, so its yxyx shuffle is done twice as in the game

    __m128 vDenom = Cross2D(vA, _mm_load_ps(&kB.x));   // src: reasoned
    __m128 vAbs = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vDenom), vDenom);   // src: reasoned
    if ((_mm_movemask_ps(_mm_cmpgt_ps(vAbs, vEpsilon)) & 7) != 7)
        return false;

    __m128 vDiff = _mm_sub_ps(vBStart, vAStart);   // src: reasoned
    __m128 vT = _mm_div_ps(Cross2D(vDiff, _mm_load_ps(&kB.x)), vDenom);   // src: reasoned
    __m128 vS = _mm_div_ps(Cross2D(vDiff, vA), vDenom);   // src: reasoned
    if (LessOrEqual3(ZeroVectorSC, vT) && LessOrEqual3(ZeroVectorSC, vS) && LessOrEqual3(vT, vOne) && LessOrEqual3(vS, vOne)) {
        _mm_store_ps(&arOutIntersection.x, _mm_add_ps(_mm_mul_ps(vT, vA), vAStart));
        return true;
    }
    return false;
}


}   // namespace f4m_1424c6fb0

// @f4 0x1424c70b0
// BSNavmeshMath::LineSegment2DIntersection   bsnavmeshmath.cpp:1420
namespace f4m_1424c70c0 {
bool BSNavmeshMath_LineSegment2DIntersection(float *argument1,float *argument2,float *argument3,float *argument4)
{
  return ((*argument3 - *argument1) * (argument4[1] - argument1[1]) -
         (*argument4 - *argument1) * (argument3[1] - argument1[1])) *
         ((*argument3 - *argument2) * (argument4[1] - argument2[1]) -
         (*argument4 - *argument2) * (argument3[1] - argument2[1])) <= 0.0;
}
}   // namespace f4m_1424c70c0

// @f4 0x1424c7170
// BSNavmeshMath::ClosestPointOnSegmentToLine   bsnavmeshmath.cpp:1438
namespace f4m_1424c7180 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2 operator-(const NavPoint2& other) const {
        NavPoint2 copy = *this;
        copy -= other;
        return copy;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

void BSNavmeshMath_ClosestPointOnSegmentToLine(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d, NavPoint2& result)
{
    float sideB = twiceArea(b, c, d);
    float sideA = twiceArea(a, c, d);
    float sideC = twiceArea(c, a, b);
    float sideD = sideC + sideA - sideB;
    float fraction = sideC / (sideC - sideD);
    NavPoint2 intersection(c);
    NavPoint2 delta(d);
    delta -= c;
    intersection += delta * fraction;
    if (sideA * sideB > 0.0f) {
        if (!((intersection - a).lengthSquared() >= (intersection - b).lengthSquared()))
            result = a;
        else
            result = b;
    } else {
        result = intersection;
    }
}
}   // namespace f4m_1424c7180

// @f4 0x1424c7380
// BSNavmeshMath::LineToLineSegment2DIntersection   bsnavmeshmath.cpp:1566
namespace f4m_1424c7390 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static bool LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                NiPoint3* intersection);
};

// src: PC_PDB_2019 0x1424c7390
bool BSNavmeshMath::LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                    const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                    NiPoint3* intersection)
{
    const NiPoint3 line = lineEnd - lineStart;
    const NiPoint3 segment = segmentEnd - segmentStart;
    const float determinant = line.x * segment.y - line.y * segment.x;
    if (determinant == 0.0f)
        return false;

    const NiPoint3 offset = segmentStart - lineStart;
    const float inverseDeterminant = 1.0f / determinant;
    const float segmentT = (offset.x * line.y - offset.y * line.x) * inverseDeterminant;
    if (segmentT >= 0.0f && segmentT <= 1.0f) {
        const float lineT = (offset.x * segment.y - offset.y * segment.x) * inverseDeterminant;
        if (intersection) {
            const NiPoint3 point = line * lineT + lineStart;
            intersection->z = point.z;
            intersection->x = point.x;
            intersection->y = point.y;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424c7390

// @f4 0x1424c75e0
// BSNavmeshMath::LineSegmentToLine2DIntersection   bsnavmeshmath.cpp:1635
namespace f4m_1424c75f0 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator-=(const NiPoint3& p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 v(x - other.x, y - other.y, z - other.z);
        return v;
    }
};
class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
        const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter);
};

// src: PC_PDB_2019 0x1424c75f0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
    const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter)
{
    const NiPoint3 line = arLine2 - arLine1;
    NiPoint3 segment = arSegment2;
    segment -= arSegment1;
    const float denominator = line.x * segment.y - line.y * segment.x;
    if (denominator != 0.0f) {
        const NiPoint3 origin = arSegment1 - arLine1;
        arfReturnParameter = (origin.x * line.y - origin.y * line.x) / denominator;
        if (arfReturnParameter >= 0.0f && arfReturnParameter <= 1.0f)
            return true;
    }
    return false;
}
}   // namespace f4m_1424c75f0

// @f4 0x1424c77b0
// BSNavmeshMath::Find2DIntersectionStable   bsnavmeshmath.cpp:1390
namespace f4m_1424c77c0 {
struct Point{float x,y,z;Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& b){x=b.x;y=b.y;z=b.z;return *this;}Point operator-(const Point& b)const{Point p(x-b.x,y-b.y,z-b.z);return p;}Point operator+(const Point& b)const{Point p(x+b.x,y+b.y,z+b.z);return p;}Point operator*(float t)const{Point p(x*t,y*t,z*t);return p;}};
bool BSNavmeshMath_Find2DIntersectionStable(const Point& a,const Point& b,const Point& start,const Point& end,Point& output){
 float fa1=(a.x-end.x)*(b.y-end.y)-(a.y-end.y)*(b.x-end.x);
 float fa2=(a.x-start.x)*(b.y-start.y)-(a.y-start.y)*(b.x-start.x);
 float fa3=(start.x-a.x)*(end.y-a.y)-(start.y-a.y)*(end.x-a.x);
 float fa4=(start.x-b.x)*(end.y-b.y)-(start.y-b.y)*(end.x-b.x);
 if(fa1*fa2<=0&&fa3*fa4<=0&&fa1!=0&&fa4!=0){float t=fa3/(fa3-fa4);output=(b-a)*t+a;return true;}return false;
}
}   // namespace f4m_1424c77c0

// @f4 0x1424c7970
// BSNavmeshMath::ClosestPointOnSegmentToLine   bsnavmeshmath.cpp:1476
namespace f4m_1424c7980 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3(const NavPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NavPoint3 operator-(const NavPoint3& q) const { return NavPoint3(x - q.x, y - q.y, z - q.z); }
    NavPoint3& operator+=(const NavPoint3& q) {
        x += q.x;
        y += q.y;
        z += q.z;
        return *this;
    }
    NavPoint3 operator*(float q) const { return NavPoint3(x * q, y * q, z * q); }
    float lengthSquared() const { return x * x + y * y + z * z; }
};

static inline float signedArea2D(const NavPoint3& origin, const NavPoint3& a, const NavPoint3& b) {
    return (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);
}

// src: reasoned from the planar signed areas and interpolation along the 3D segment.
void IntersectNavSegmentWithLine2D(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                   const NavPoint3& d, NavPoint3& result) {
    if (a.x == b.x && a.y == b.y && a.z == b.z) {
        result = a;
        return;
    }
    float sideB = signedArea2D(b, c, d);
    float sideA = signedArea2D(a, c, d);
    float fraction = sideA / (sideA - sideB);
    NavPoint3 hit(a);
    hit += (b - a) * fraction;
    if (sideA * sideB > 0.0f) {
        float distanceA = (hit - a).lengthSquared();
        float distanceB = (hit - b).lengthSquared();
        if (!(distanceA >= distanceB))
            result = a;
        else
            result = b;
    } else {
        result = hit;
    }
}
}   // namespace f4m_1424c7980

// @f4 0x1424c7b90
// BSNavmeshMath::ClosestPointBetweenSegments   bsnavmeshmath.cpp:1524
namespace f4m_1424c7ba0 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3 operator-(const NavPoint3& rhs) const {
        return NavPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NavPoint3 operator+(const NavPoint3& rhs) const {
        return NavPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NavPoint3 operator*(float scale) const {
        return NavPoint3(x * scale, y * scale, z * scale);
    }

    float Dot(const NavPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// src: reasoned from the closest-point equations and clamped segment parameters
void ClosestPointsOnNavSegments(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, float& s, NavPoint3& firstPoint, float& t, NavPoint3& secondPoint)
{
    NavPoint3 u = b - a;
    NavPoint3 v = d - c;
    NavPoint3 w = a - c;
    float uu = u.Dot(u);
    float uv = u.Dot(v);
    float vv = v.Dot(v);
    float uw = u.Dot(w);
    float vw = v.Dot(w);
    float determinant = uu * vv - uv * uv;
    if (determinant < 0.001f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    if (s > 1.0f) s = 1.0f;
    else if (s < 0.0f) s = 0.0f;
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace f4m_1424c7ba0

// @f4 0x1424c7ed0
// BSNavmeshMath::CheckSegmentsOverlap   bsnavmeshmath.cpp:1688
namespace f4m_1424c7ee0 {
class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                     const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End);
};

// src: PC_PDB_2019 0x1424c7ee0
bool BSNavmeshMath::CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                         const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End)
{
    const NiPoint3 direction = {arSegment1End.x - arSegment1Start.x, arSegment1End.y - arSegment1Start.y,
                                arSegment1End.z - arSegment1Start.z};
    const NiPoint3 start = {arSegment2Start.x - arSegment1Start.x, arSegment2Start.y - arSegment1Start.y,
                            arSegment2Start.z - arSegment1Start.z};
    const float startProjection = start.x * direction.x + start.y * direction.y + start.z * direction.z;
    const float lengthSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

    // Q14: Accumulate the overlap result rather than returning from each comparison.
    bool overlap = false;
    if (startProjection < lengthSquared)
    {
        const NiPoint3 end = {arSegment2End.x - arSegment1Start.x, arSegment2End.y - arSegment1Start.y,
                              arSegment2End.z - arSegment1Start.z};
        overlap = end.x * direction.x + end.y * direction.y + end.z * direction.z > 0.0f;
    }
    return overlap;
}
}   // namespace f4m_1424c7ee0

// @f4 0x1424c7fa0
// BSNavmeshMath::CheckSegmentsOverlap   bsnavmeshmath.cpp:1717
namespace f4m_1424c7fb0 {

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                     NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                     float& arfOverlapStart, float& arfOverlapEnd);
};

// src: PC_PDB_2019 0x1424c7fb0
bool BSNavmeshMath::CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                         NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                         float& arfOverlapStart, float& arfOverlapEnd)
{
    const NiPoint3 kSegment1 = arSegment1End - arSegment1Start;
    const float fLengthSquared = kSegment1.SqrLength();
    const float fStart = (arSegment2Start - arSegment1Start).Dot(kSegment1);
    if (fStart >= fLengthSquared)
        return false;

    const float fEnd = (arSegment2End - arSegment1Start).Dot(kSegment1);
    if (fEnd > 0.0f)
    {
        const float fInvLengthSquared = 1.0f / fLengthSquared;
        const float fOverlapStart = fInvLengthSquared * fStart;
        arfOverlapStart = fOverlapStart > 0.0f ? fOverlapStart : 0.0f;
        float fOverlapEnd = fInvLengthSquared * fEnd;
        if (fOverlapEnd >= 1.0f)
            fOverlapEnd = 1.0f;
        arfOverlapEnd = fOverlapEnd;
        return true;
    }
    return false;
}
}   // namespace f4m_1424c7fb0

// @f4 0x1424c81e0
// BSNavmeshMath::ComputeNormalAngleToTangentsFromPoint   bsnavmeshmath.cpp:1789
namespace f4m_1424c81f0 {
// src: PC_PDB_2019 0x1424c81f0 (function name, parameter names)
// src: PDB 1.10.155 (class and struct keys, members, layouts and sizes of NiPoint2, Sphere and AngleSinCos; NiPoint2's
// constructor from two floats and SqrLength with their parameter names; BSNavmeshMath's class key)

// src: PDB 1.10.155 (members, the constructor from two floats, SqrLength; the size, 8): a private stand-in until a
// shared NiPoint2 exists
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float SqrLength() const { return x * x + y * y; }

    float x;
    float y;
};

// src: PDB 1.10.155 (members; the size, 0x10)
struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

// src: PDB 1.10.155 (members; the size, 8): an angle kept as its cosine and sine
struct AngleSinCos
{
    float fCos;
    float fSin;
};

// src: PDB 1.10.155 (class key, ComputeNormalAngleToTangentsFromPoint)
class BSNavmeshMath
{
public:
    static bool ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle);
};

// src: PC_PDB_2019 0x1424c81f0
// The directions of the normals of the two tangents from the point to the sphere's circle in the XY plane: the point's
// direction from the centre turned by the tangent's angle either way (the angle sum and difference, with the tangent's
// cosine and sine scaled by the inverse squared distance); false when the point is inside the circle.
bool BSNavmeshMath::ComputeNormalAngleToTangentsFromPoint(const Sphere& arSphere, const NiPoint3& arPoint, AngleSinCos& arOutRightTangentNormAngle, AngleSinCos& arOutLeftTangentNormAngle)
{
    // Q14: the PDB lists no locals for this function; each local below is ours (rounds without them in the notes)
    NiPoint2 kDelta(arPoint.x - arSphere.Center.x, arPoint.y - arSphere.Center.y);
    float fRadiusSquared = arSphere.fRadius;   // Q14
    fRadiusSquared *= fRadiusSquared;
    float fDistanceSquared = kDelta.SqrLength();   // Q14
    if (fDistanceSquared < fRadiusSquared || fRadiusSquared <= 0.0f)
        return false;
    float fCos = arSphere.fRadius / fDistanceSquared;   // Q14
    float fSin = sqrtf(fDistanceSquared - fRadiusSquared) / fDistanceSquared;   // Q14
    arOutRightTangentNormAngle.fCos = kDelta.x * fCos - kDelta.y * fSin;
    arOutRightTangentNormAngle.fSin = kDelta.y * fCos + kDelta.x * fSin;
    arOutLeftTangentNormAngle.fCos = kDelta.y * fSin + kDelta.x * fCos;
    arOutLeftTangentNormAngle.fSin = kDelta.y * fCos - kDelta.x * fSin;
    return true;
}
}   // namespace f4m_1424c81f0

// @f4 0x1424c82b0
// BSNavmeshMath::SegmentCircleIntersection   bsnavmeshmath.cpp:1822
namespace f4m_1424c82c0 {
// src: PC_PDB_2019 0x1424c82c0
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
};

class BSNavmeshMath {
public:
    static bool SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                          const NiPoint3& aCircleCenter, float afCircleRadius);
};

bool BSNavmeshMath::SegmentCircleIntersection(const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd,
                                              const NiPoint3& aCircleCenter, float afCircleRadius)
{

    NiPoint3 closest = aSegmentStart;
    NiPoint3 d = aSegmentEnd - aSegmentStart;
    float t = (aCircleCenter - aSegmentStart).Dot(d);
    if (t > 0.0f) {
        float len2 = d.Dot(d);
        if (!(len2 > t)) {
            closest = aSegmentEnd;
        } else {
            closest = aSegmentStart + d * (t / len2);
        }
    }
    NiPoint3 diff = aCircleCenter - closest;
    return afCircleRadius * afCircleRadius > diff.Dot(diff);
}
}   // namespace f4m_1424c82c0

// @f4 0x1424c8430
// BSNavmeshMath::ComputeTriangleXYArea   bsnavmeshmath.cpp:1854
namespace f4m_1424c8440 {
// src: reasoned name unknown; kept as the placeholder.
// Area of the triangle a, b, c in the xy plane: half the length of the cross product of its edges.

struct Point2_1424c8440
{
    float x, y;
};

struct Vector3_1424c8440
{
    Vector3_1424c8440(float x, float y, float z) : x(x), y(y), z(z) {}

    Vector3_1424c8440 Cross(const Vector3_1424c8440& o) const
    {
        return Vector3_1424c8440(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x);
    }

    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x, y, z;
};

float BSNavmeshMath_ComputeTriangleXYArea(const Point2_1424c8440* a, const Point2_1424c8440* b, const Point2_1424c8440* c)
{
    Vector3_1424c8440 ab(b->x - a->x, b->y - a->y, 0.0f);
    Vector3_1424c8440 ac(c->x - a->x, c->y - a->y, 0.0f);
    return ab.Cross(ac).Length() * 0.5f;
}
}   // namespace f4m_1424c8440

// @f4 0x1424c8640
// BSNavmeshMath::IsSphereContained   bsnavmeshmath.cpp:1882
namespace f4m_1424c8650 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arOther) const {
        NiPoint3 result;
        result.x = x - arOther.x;
        result.y = y - arOther.y;
        result.z = z - arOther.z;
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSNavmeshMath {
    static bool IsSphereContained(
        const NiPoint3& arSphereACenter,
        float aSphereARadius,
        const NiPoint3& arSphereBCenter,
        float aSphereBRadius);
};

bool BSNavmeshMath::IsSphereContained(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    float fDistance = (arSphereBCenter - arSphereACenter).Length();
    float fMaxRadius = (aSphereARadius > aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    float fMinRadius = (aSphereARadius < aSphereBRadius) ? aSphereARadius : aSphereBRadius;
    return fMaxRadius >= fMinRadius + fDistance;
}

bool BSNavmeshMath_IsSphereContained(
    const NiPoint3& arSphereACenter,
    float aSphereARadius,
    const NiPoint3& arSphereBCenter,
    float aSphereBRadius)
{
    return BSNavmeshMath::IsSphereContained(arSphereACenter, aSphereARadius, arSphereBCenter, aSphereBRadius);
}
}   // namespace f4m_1424c8650

// @f4 0x1424c8820
// BSNavmeshMath::CircleLineIntersection   bsnavmeshmath.cpp:1924
namespace f4m_1424c8830 {
struct PlanePoint {
  float x, y;
  PlanePoint(float xValue, float yValue) : x(xValue), y(yValue) {}
  PlanePoint(const PlanePoint &p) : x(p.x), y(p.y) {}
  PlanePoint &operator=(const PlanePoint &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  PlanePoint &operator+=(const PlanePoint &p) {
    x += p.x;
    y += p.y;
    return *this;
  }
  PlanePoint operator-(const PlanePoint &p) const {
    return PlanePoint(x - p.x, y - p.y);
  }
  PlanePoint &operator*=(float scale) {
    x *= scale;
    y *= scale;
    return *this;
  }
  PlanePoint operator-() const { return PlanePoint(-x, -y); }
};
struct InputPoint : PlanePoint {
  float z;
};
struct Circle3 {
  InputPoint center;
  float radius;
};
struct Segment3 {
  InputPoint first, second;
};
struct LineCircleHit {
  int type;
  struct Intersection {
    int flags;
    PlanePoint point;
    float fraction;
  };
  Intersection first, second;
};

static inline void swapCoordinates(float &a, float &b) {
  float tmp = b;
  b = a;
  a = tmp;
}

bool BSNavmeshMath_CircleLineIntersection(const Circle3 &circle, const Segment3 &line,
                   LineCircleHit &hit) {
  bool found = false;
  hit.type = 0;
  if (circle.radius >= 0.001f) {
    PlanePoint start = line.first;
    PlanePoint end = line.second;
    PlanePoint offset = -circle.center;
    start += offset;
    end += offset;
    const float scale = 1.0f / circle.radius;
    start *= scale;
    end *= scale;
    PlanePoint delta = end - start;
    bool swapAxes = fabsf(delta.x) < fabsf(delta.y);
    if (swapAxes) {
      swapCoordinates(delta.x, delta.y);
      swapCoordinates(start.x, start.y);
    }
    const float invDx = 1.0f / delta.x;
    const float slope = delta.y * invDx;
    const float intercept = start.y - slope * start.x;
    const float norm = 1.0f + slope * slope;
    const float intercept2 = intercept * intercept;
    const float discriminant = norm - intercept2;
    if (discriminant >= -0.001f) {
      found = true;
      if (discriminant < 0.001f) {
        const float invNorm = 1.0f / norm;
        hit.type = 3;
        PlanePoint point(-(intercept * slope), intercept);
        point *= invNorm;
        hit.first.point = point;
        hit.first.fraction = (hit.first.point.x - start.x) * invDx;
      } else {
        const float invNorm = 1.0f / norm;
        float root = sqrtf(discriminant);
        float xPlus = (root - intercept * slope) * invNorm;
        float xMinus = (-(intercept * slope) - root) * invNorm;
        float yPlus = (root * slope + intercept) * invNorm;
        float yMinus = (intercept - root * slope) * invNorm;
        hit.type = 4;
        if (delta.x < 0.0f) {
          hit.first.point.x = xPlus;
          hit.first.point.y = yPlus;
          hit.second.point.x = xMinus;
          hit.second.point.y = yMinus;
        } else {
          hit.first.point.x = xMinus;
          hit.first.point.y = yMinus;
          hit.second.point.x = xPlus;
          hit.second.point.y = yPlus;
        }
        hit.first.fraction = (xPlus - start.x) * invDx;
        hit.second.fraction = (xMinus - start.x) * invDx;
      }
    }
    if (swapAxes) {
      swapCoordinates(hit.first.point.x, hit.first.point.y);
      swapCoordinates(hit.second.point.x, hit.second.point.y);
    }
  }
  return found;
}
}   // namespace f4m_1424c8830

// @f4 0x1424c8a70
// BSNavmeshMath::CircleSegmentIntersection   bsnavmeshmath.cpp:2036
namespace f4m_1424c8a80 {
struct CirclePoint {
  float x, y, z;
  CirclePoint(float a, float b, float c) : x(a), y(b), z(c) {}
  CirclePoint(const CirclePoint &p) : x(p.x), y(p.y), z(p.z) {}
  CirclePoint operator-() const { return CirclePoint(-x, -y, -z); }
  CirclePoint &operator+=(const CirclePoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
struct FlatCircle {
  CirclePoint center;
  float radius;
};
struct CircleSegment {
  CirclePoint start, end;
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct CircleContact {
  SegmentLocation location;
  float xy[2];
  float fraction;
};

struct CircleIntersections {
  IntersectionKind kind;
  CircleContact contacts[2];
};

bool BSNavmeshMath_CircleLineIntersection(const FlatCircle &, const CircleSegment &,
                   CircleIntersections &);

bool BSNavmeshMath_CircleSegmentIntersection(const FlatCircle &circle, const CircleSegment &segment,
                   CircleIntersections &hits) {
  bool hit = BSNavmeshMath_CircleLineIntersection(circle, segment, hits);
  if (hit) {
    CirclePoint delta = segment.start;
    delta += -circle.center;
    if (hits.kind == Tangent) {
      hit = hits.contacts[0].fraction >= -0.001f &&
            !(hits.contacts[0].fraction > 1.001f);
      if (hit) {
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else
        hits.kind = NoContact;
    } else {
      bool first = hits.contacts[0].fraction >= -0.001f &&
                   !(hits.contacts[0].fraction > 1.001f);
      bool second = hits.contacts[1].fraction >= -0.001f &&
                    !(hits.contacts[1].fraction > 1.001f);
      hit = first || second;
      if (first && second) {
        hits.kind = TwoCrossings;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
        if (hits.contacts[1].fraction >= 0.001f &&
            !(hits.contacts[1].fraction > 0.999f))
          hits.contacts[1].location = Interior;
        else
          hits.contacts[1].location = Endpoint;
      } else if (first) {
        hits.kind = FirstOnly;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else if (second) {
        hits.kind = SecondOnly;
        hits.contacts[0].xy[0] = hits.contacts[1].xy[0];
        hits.contacts[0].xy[1] = hits.contacts[1].xy[1];
        hits.contacts[0].fraction = hits.contacts[1].fraction;
        if (hits.contacts[0].fraction >= 0.001f &&
            !(hits.contacts[0].fraction > 0.999f))
          hits.contacts[0].location = Interior;
        else
          hits.contacts[0].location = Endpoint;
      } else {
        hits.kind = delta.y * delta.y + delta.x * delta.x <
                            circle.radius * circle.radius
                        ? Enclosed
                        : NoContact;
      }
    }
  }
  return hit;
}
}   // namespace f4m_1424c8a80

// @f4 0x1424c8cd0
// BSNavmeshMath::ComputeTangentPoints   bsnavmeshmath.cpp:2129
namespace f4m_1424c8ce0 {
class NiPoint3
{
  public:
    float x, y, z;
    NiPoint3 operator-(const NiPoint3& b) const {NiPoint3 r; r.x=x-b.x; r.y=y-b.y; r.z=z-b.z; return r;}
    float GetSquaredXYLength() const {return x*x+y*y;}
    void ScaleByInverse(float f) {float inv=1.0f/f; x*=inv; y*=inv; z*=inv;}
};
class SineCosine
{
  public:
    float fCos, fSin;
    SineCosine operator-(const SineCosine&) const;
    bool FUN_006a06f0(const SineCosine&) const;
};
class Sphere
{
  public:
    NiPoint3 Center;
    float fRadius;
};
enum ANGLE_DIRECTION
{
    CLOCKWISE,
    COUNTERCLOCKWISE
};
class SphereTangent
{
  public:
    ANGLE_DIRECTION direction;
    SineCosine start, end;
};
class SphereTangents
{
  public:
    int count;
    SphereTangent tangents[2];
};

inline float FUN_004019b0(float x) {return sqrtf(x);}
// @fnv 0x006bb570
int BSNavmeshMath_ComputeTangentPoints(const Sphere& aSphereA, const Sphere& aSphereB, ANGLE_DIRECTION direction,
                                         SphereTangents& aTangents)
{
    int sumSquared = 0;
    NiPoint3 r1 = aSphereB.Center - aSphereA.Center;
    float delta = aSphereA.fRadius;
    float count = aSphereB.fRadius;
    if (aSphereB.fRadius != 0.0)
    {
        count = 1.0f;
        delta = aSphereA.fRadius / aSphereB.fRadius;
        r1.ScaleByInverse(aSphereB.fRadius);
    }
    else if (aSphereA.fRadius != 0.0)
    {
        delta = 1.0f;
        count = aSphereB.fRadius / aSphereA.fRadius;
        r1.ScaleByInverse(aSphereA.fRadius);
    }
    float r2 = r1.GetSquaredXYLength();
    if (r2 == 0.0)
    {
        aTangents.count = 0;
        return 0;
    }
    float difference = delta - count;
    float distance = difference * difference;
    if (r2 >= distance)
    {
        float tangent = 1.0f / r2;
        float inverse = FUN_004019b0(r2 - distance);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x + r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y - r1.x * inverse) * tangent;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (difference * r1.x - r1.y * inverse) * tangent;
            aTangents.tangents[sumSquared].start.fSin = (difference * r1.y + r1.x * inverse) * tangent;
        }
        aTangents.tangents[sumSquared].end.fCos = aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    float sum = delta + count;
    float differenceSquared = sum * sum;
    if (r2 >= differenceSquared)
    {
        float inverse2 = 1.0f / r2;
        float tangent2 = FUN_004019b0(r2 - differenceSquared);
        if (direction == 0)
        {
            aTangents.tangents[sumSquared].direction = COUNTERCLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x + r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y - r1.x * tangent2) * inverse2;
        }
        else
        {
            aTangents.tangents[sumSquared].direction = CLOCKWISE;
            aTangents.tangents[sumSquared].start.fCos = (sum * r1.x - r1.y * tangent2) * inverse2;
            aTangents.tangents[sumSquared].start.fSin = (sum * r1.y + r1.x * tangent2) * inverse2;
        }
        aTangents.tangents[sumSquared].end.fCos = -aTangents.tangents[sumSquared].start.fCos;
        aTangents.tangents[sumSquared].end.fSin = -aTangents.tangents[sumSquared].start.fSin;
        sumSquared++;
    }
    aTangents.count = sumSquared;
    return sumSquared;
}
}   // namespace f4m_1424c8ce0

// @f4 0x1424c9150
// BSNavmeshMath::AngleWithinRange   bsnavmeshmath.cpp:2251
namespace f4m_1424c9160 {
extern "C" const float TWOPI;

bool BSNavmeshMath_AngleWithinRange(float value, float first, float second, bool flag)
{
    const float period = TWOPI;
    if (period >= 0.0f) {
        if (value > period) {
            value = fmodf(value, period);
        } else if (value < 0.0f) {
            value = fmodf(value, period) + period;
        }
    }

    if (flag) {
        if (first > second)
            return value >= first || value <= second;
        return value >= first && value <= second;
    }
    if (first < second)
        return value <= first || value >= second;
    return value >= second && value <= first;
}
}   // namespace f4m_1424c9160

// @f4 0x1424c9210
// BSNavmeshMath::RandomPointOnTriangle   bsnavmeshmath.cpp:2343
namespace f4m_1424c9220 {
namespace BSRandom {
float Float0To1();
}

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const { return NiPoint3(x - point.x, y - point.y, z - point.z); }
    NiPoint3 operator+(const NiPoint3& point) const { return NiPoint3(x + point.x, y + point.y, z + point.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }
};

class BSNavmeshMath {
public:
    static void RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                      NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c9220
void BSNavmeshMath::RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                         NiPoint3& result)
{
    const NiPoint3 firstEdge = second - first;
    const NiPoint3 secondEdge = third - first;
    float firstWeight = BSRandom::Float0To1();
    float secondWeight = BSRandom::Float0To1();

    if (secondWeight + firstWeight >= 1.0f) {
        firstWeight = 1.0f - firstWeight;
        secondWeight = 1.0f - secondWeight;
    }

    result = first;
    result += firstEdge * firstWeight + secondEdge * secondWeight;
}
}   // namespace f4m_1424c9220

// @f4 0x1424c9390
// BSNavmeshMath::RaySphereIntersection   bsnavmeshmath.cpp:2382
namespace f4m_1424c93a0 {
// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath
{
public:
    static unsigned int RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE);
};

// Solves |start + t * delta - center|^2 = radius^2 in the XY plane; returns the number of hits (0 or 2).
// src: PC_PDB_2019 0x1424c93a0
unsigned int BSNavmeshMath::RaySphereIntersection(NiPoint3 const& arRayStart, NiPoint3 const& arRayDelta, NiPoint3 const& arSphereCenter, float afSphereRadius, float& arfRetTOI, float& arfRetTOE)
{
    arfRetTOI = FLT_MAX;
    arfRetTOE = FLT_MAX;

    float fRadiusSq = afSphereRadius * afSphereRadius;   // src: reasoned
    float fDeltaX = arRayDelta.x;   // src: reasoned
    float fDeltaY = arRayDelta.y;   // src: reasoned
    float fDiffX = arRayStart.x - arSphereCenter.x;   // src: reasoned (start relative to the center)
    float fDiffY = arRayStart.y - arSphereCenter.y;   // src: reasoned
    float fA = fDeltaY * fDeltaY + fDeltaX * fDeltaX;   // src: reasoned (quadratic a). Q14: y term first, the game's operand order
    float fDot = fDiffY * fDeltaY + fDiffX * fDeltaX;   // src: reasoned. Q14: y term first
    float fC = fDiffY * fDiffY + fDiffX * fDiffX - fRadiusSq;   // src: reasoned (quadratic c). Q14: y term first
    float fB = 2.0f * fDot;   // src: reasoned (quadratic b)
    float fDisc = fB * fB - 4.0f * fA * fC;   // src: reasoned (discriminant)

    if (fDisc > 0.0f)
    {
        float fInv = 1.0f / (2.0f * fA);   // src: reasoned. Q14: the reciprocal is written before the root, which keeps 2.0f in one register as the game does
        float fRoot = sqrtf(fDisc);   // src: reasoned
        arfRetTOI = (-fB - fRoot) * fInv;
        arfRetTOE = (fRoot - fB) * fInv;
        return 2;
    }

    return 0;
}
}   // namespace f4m_1424c93a0

// @f4 0x1424c9610
// BSNavmeshMath::SnapPointToPlane   bsnavmeshmath.cpp:2446
namespace f4m_1424c9620 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arPt) const
    {
        NiPoint3 result;
        result.x = x - arPt.x;
        result.y = y - arPt.y;
        result.z = z - arPt.z;
        return result;
    }
};

// src: PC_PDB_2019 (BSNavmeshMath)
class BSNavmeshMath
{
public:
    static bool SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                 float& arfOutPlaneZ);
};

// src: PC_PDB_2019 0x1424c9620
// Finds the height of the plane (through arPointOnPlane with normal arPlaneNormal) under arPoint's x/y. Fails for
// near-vertical planes.
bool BSNavmeshMath::SnapPointToPlane(const NiPoint3& arPoint, const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal,
                                     float& arfOutPlaneZ)
{
    bool bResult = fabsf(arPlaneNormal.z) > 0.001f;
    if (bResult)
        {
        NiPoint3 kDiff = arPoint - arPointOnPlane;
        arfOutPlaneZ = arPointOnPlane.z - (kDiff.x * arPlaneNormal.x + kDiff.y * arPlaneNormal.y) / arPlaneNormal.z;
    }
    return bResult;
}
}   // namespace f4m_1424c9620

// @f4 0x1424c9670
// BSNavmeshMath::SqrLengthFromVerticalSegment   bsnavmeshmath.cpp:2464
namespace f4m_1424c9680 {
float BSNavmeshMath_SqrLengthFromVerticalSegment(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0x8);
    if (!(value2 >= (value1 - arg3))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 - arg3) - value2) * ((value1 - arg3) - value2)));
    }
    if (!(!(value2 > (value1 + arg3)))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 + arg3) - value2) * ((value1 + arg3) - value2)));
    }
    const float value3 = *reinterpret_cast<const float*>(arg1);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value6 = *reinterpret_cast<const float*>(arg2);
    return (((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6)));
}
}   // namespace f4m_1424c9680

// @f4 0x1424ca020
// BSNavmeshMath::DoTrianglesOverlap2D   bsnavmeshmath.cpp:2598
namespace f4m_1424ca030 {
struct NiPoint3 {
    float x, y, z;

    float squaredDistanceXY(const NiPoint3& other) const
    {
        const float dx = x - other.x;
        const float dy = y - other.y;
        return dx * dx + dy * dy;
    }
};

extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3&, const NiPoint3&, const NiPoint3&,
                         const NiPoint3&, float& heightDifference, float above, float below);
extern bool BSNavmeshMath_Find2DIntersection_2(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);

bool BSNavmeshMath_DoTrianglesOverlap2D(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c,
                   const NiPoint3& d, const NiPoint3& e, const NiPoint3& f)
{
    // Shared vertices do not count as overlap in the projected triangles.
    const float vertexTolerance = 0.1f;
    const bool ad = a.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool bd = b.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool cd = c.squaredDistanceXY(d) < vertexTolerance * vertexTolerance;
    const bool ae = a.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool be = b.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool ce = c.squaredDistanceXY(e) < vertexTolerance * vertexTolerance;
    const bool af = a.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool bf = b.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;
    const bool cf = c.squaredDistanceXY(f) < vertexTolerance * vertexTolerance;

    float heightDifference;
    return (!ad && !bd && !cd &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, d, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ae && !be && !ce &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, e, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!af && !bf && !cf &&
            BSNavmeshMath_IsPointInsideTriangle(a, b, c, f, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !ae && !af &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, a, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!bd && !be && !bf &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, b, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!cd && !ce && !cf &&
            BSNavmeshMath_IsPointInsideTriangle(d, e, f, c, heightDifference, FLT_MAX, FLT_MAX)) ||
        (!ad && !be && !ae && !bd &&
            BSNavmeshMath_Find2DIntersection_2(a, b, d, e)) ||
        (!bd && !ce && !be && !cd &&
            BSNavmeshMath_Find2DIntersection_2(b, c, d, e)) ||
        (!cd && !ae && !ce && !ad &&
            BSNavmeshMath_Find2DIntersection_2(c, a, d, e)) ||
        (!ae && !bf && !af && !be &&
            BSNavmeshMath_Find2DIntersection_2(a, b, e, f)) ||
        (!be && !cf && !bf && !ce &&
            BSNavmeshMath_Find2DIntersection_2(b, c, e, f)) ||
        (!ce && !af && !cf && !ae &&
            BSNavmeshMath_Find2DIntersection_2(c, a, e, f)) ||
        (!af && !bd && !ad && !bf &&
            BSNavmeshMath_Find2DIntersection_2(a, b, f, d)) ||
        (!bf && !cd && !bd && !cf &&
            BSNavmeshMath_Find2DIntersection_2(b, c, f, d)) ||
        (!cf && !ad && !cd && !af &&
            BSNavmeshMath_Find2DIntersection_2(c, a, f, d));
}
}   // namespace f4m_1424ca030

// @f4 0x1424ca610
// BSNavmeshMath::CalculateTriangleNormalAndArea   bsnavmeshmath.cpp:2641
namespace f4m_1424ca620 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& q) { x=q.x; y=q.y; z=q.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    NiPoint3 Cross(const NiPoint3& other) const
    {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }
    float UnitizeGetLength();
};
class BSNavmeshMath
{
public:
    static float CalculateTriangleNormalAndArea(const NiPoint3&, const NiPoint3&, const NiPoint3&, NiPoint3&);
};

// src: PC_PDB_2019 0x1424ca620
float BSNavmeshMath::CalculateTriangleNormalAndArea(const NiPoint3& arP0, const NiPoint3& arP1,
                                                    const NiPoint3& arP2, NiPoint3& arOUTNormal)
{
    const NiPoint3 edge1 = arP1 - arP0;
    const NiPoint3 edge2 = arP2 - arP0;
    arOUTNormal = edge1.Cross(edge2);
    return arOUTNormal.UnitizeGetLength() * 0.5f;
}
}   // namespace f4m_1424ca620

// @f4 0x1424ca740
// BSNavmeshMath::ComputeIntervalIntersectionLine   bsnavmeshmath.cpp:521
namespace f4m_1424ca750 {
class BSNavmeshMath
{
public:
    static bool ComputeIntervalIntersectionLine(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2, float distance01, float distance02,
        float* interval0, float* interval1, float point0[3], float point1[3]);

    static void Intersect2(
        const float vertex0[3], const float vertex1[3], const float vertex2[3],
        float projection0, float projection1, float projection2,
        float distance0, float distance1, float distance2,
        float* interval0, float* interval1, float point0[3], float point1[3]);
};
// src: shared symbol map, 0x1424ca750

bool BSNavmeshMath::ComputeIntervalIntersectionLine(
    const float vertex0[3], const float vertex1[3], const float vertex2[3],
    float projection0, float projection1, float projection2,
    float distance0, float distance1, float distance2, float distance01, float distance02,
    float* interval0, float* interval1, float point0[3], float point1[3])
{
    if (distance01 > 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else if (distance02 > 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance1 * distance2 > 0.0f || distance0 != 0.0f) {
        Intersect2(vertex0, vertex1, vertex2, projection0, projection1, projection2,
                   distance0, distance1, distance2, interval0, interval1, point0, point1);
    } else if (distance1 != 0.0f) {
        Intersect2(vertex1, vertex0, vertex2, projection1, projection0, projection2,
                   distance1, distance0, distance2, interval0, interval1, point0, point1);
    } else if (distance2 != 0.0f) {
        Intersect2(vertex2, vertex0, vertex1, projection2, projection0, projection1,
                   distance2, distance0, distance1, interval0, interval1, point0, point1);
    } else {
        // All three vertices are coplanar with the other triangle.
        return true;
    }
    return false;
}
}   // namespace f4m_1424ca750

// @f4 0x1424caa80
// BSNavmeshMath::Intersect2   bsnavmeshmath.cpp:558
namespace f4m_1424caa90 {
class BSNavmeshMath {
public:
    static void Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1);
};

void BSNavmeshMath::Intersect2(float const* const aV0, float const* const aV1, float const* const aV2, float afVp0, float afVp1, float afVp2, float afD0, float afD1, float afD2, float* apIsect0, float* apIsect1, float* const aIntersection0, float* const aIntersection1)
{
    // src: reasoned (Moller tri-tri isect macro)
    float diff[3];
    float tmp = afD0 / (afD0 - afD1);
    diff[0] = aV1[0] - aV0[0];
    diff[1] = aV1[1] - aV0[1];
    diff[2] = aV1[2] - aV0[2];
    *apIsect0 = afVp0 + (afVp1 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection0[0] = diff[0] + aV0[0];
    aIntersection0[1] = diff[1] + aV0[1];
    aIntersection0[2] = diff[2] + aV0[2];
    tmp = afD0 / (afD0 - afD2);
    diff[0] = aV2[0] - aV0[0];
    diff[1] = aV2[1] - aV0[1];
    diff[2] = aV2[2] - aV0[2];
    *apIsect1 = afVp0 + (afVp2 - afVp0) * tmp;
    diff[0] *= tmp; diff[1] *= tmp; diff[2] *= tmp;
    aIntersection1[0] = diff[0] + aV0[0];
    aIntersection1[1] = diff[1] + aV0[1];
    aIntersection1[2] = diff[2] + aV0[2];
}
}   // namespace f4m_1424caa90

// @f4 0x142b390d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b390e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b390e0

// @f4 0x142b390f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b39100 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b39100
