#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417c39e0
// hkAabbUtil::calcAabb   hkaabbutil.cpp:53
namespace f4m_1417c39f0 {
namespace hkAabbUtil
{
// src: PC_PDB_2019 0x1417c39f0
void calcAabb(hkVector4f const* vertexArray, int numVertices, hkAabb& aabbOut)
{
    aabbOut.m_min.setConstant<HK_QUADREAL_MAX>();
    aabbOut.m_max.setNeg<4>(aabbOut.m_min);
    if (numVertices > 0)
    {
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex)
        {
            const hkVector4f& vertex = vertexArray[vertexIndex];
            aabbOut.m_min.setMin(aabbOut.m_min, vertex);
            aabbOut.m_max.setMax(aabbOut.m_max, vertex);
        }

        aabbOut.m_min.zeroComponent<3>();
        aabbOut.m_max.zeroComponent<3>();
    }
}
}
}   // namespace f4m_1417c39f0

// @f4 0x1417c3a60
// hkAabbUtil::calcAabb   hkaabbutil.cpp:124
namespace f4m_1417c3a70 {
struct hkVector4f
{
    __m128 m_quad;
};

extern "C" extern const hkVector4f DAT_143828660[]; // g_vectorfConstants[33]

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabbUtil
{
    static void calcAabb(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut); // src: PC_PDB_2019 0x1417c3a70
};

void hkAabbUtil_calcAabb(hkVector4f const* const* vectorArray, int numVertices, hkAabb& aabbOut) // src: PC_PDB_2019 0x1417c3a70
{
    __m128 v4;

    aabbOut.m_min.m_quad = DAT_143828660[0].m_quad;
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    v4 = _mm_xor_ps(aabbOut.m_min.m_quad, _mm_castsi128_ps(mask));
    aabbOut.m_max.m_quad = v4;

    if (numVertices > 0)
    {
        __int64 count = numVertices;
        __int64 i = 0;
        if (count > 0)
        {
            __m128 m_quad = _mm_load_ps((const float*)&aabbOut.m_min.m_quad);
            do
            {
                const hkVector4f* vertex = vectorArray[i++];
                m_quad = _mm_min_ps(m_quad, vertex->m_quad);
                aabbOut.m_min.m_quad = m_quad;
                v4 = _mm_max_ps(v4, vertex->m_quad);
                aabbOut.m_max.m_quad = v4;
            } while (i < count);
        }
        _mm_store_si128((__m128i*)&aabbOut.m_min.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_min.m_quad), 4), 4));
        _mm_store_si128((__m128i*)&aabbOut.m_max.m_quad, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbOut.m_max.m_quad), 4), 4));
    }
}
}   // namespace f4m_1417c3a70

// @f4 0x1417c3af0
// hkAabbUtil::calcAabb   hkaabbutil.cpp:72
namespace f4m_1417c3b00 {
namespace hkAabbUtil {
// The SDK overload the aabb version forwards to; force-inlined as in hkAabbUtil.
__forceinline void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                            const hkVector4f& center, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f xExtent,yExtent,zExtent;
    xExtent.setMul(localToWorld.getRotation().getColumn<0>(),halfExtents.getComponent<0>());
    yExtent.setMul(localToWorld.getRotation().getColumn<1>(),halfExtents.getComponent<1>());
    zExtent.setMul(localToWorld.getRotation().getColumn<2>(),halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    zExtent.setAdd(zExtent,extraRadius);
    hkVector4f worldHalfExtents;
    worldHalfExtents.setAdd(xExtent,yExtent);
    worldHalfExtents.add(zExtent);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(localToWorld,center);
    aabbOut.m_max.setAdd(worldCenter,worldHalfExtents);
    worldHalfExtents.setNeg<4>(worldHalfExtents);
    aabbOut.m_min.setAdd(worldHalfExtents,worldCenter);
}
// src: PC_PDB_2019 0x1417c3b00
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f center; aabb.getCenter(center);
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    calcAabb(BvToWorld, halfExtents, center, extraRadius, aabbOut);
}
}
}   // namespace f4m_1417c3b00

// @f4 0x1417c3bc0
// hkAabbUtil::calcAabb   hkaabbutil.cpp:81
namespace f4m_1417c3bd0 {
namespace hkAabbUtil {
// The SDK overload the aabb version forwards to; force-inlined as in hkAabbUtil.
__forceinline void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                            const hkVector4f& center, hkAabb& aabbOut)
{
    hkVector4f xExtent,yExtent,zExtent;
    xExtent.setMul(localToWorld.getRotation().getColumn<0>(),halfExtents.getComponent<0>());
    yExtent.setMul(localToWorld.getRotation().getColumn<1>(),halfExtents.getComponent<1>());
    zExtent.setMul(localToWorld.getRotation().getColumn<2>(),halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f worldHalfExtents;
    worldHalfExtents.setAdd(xExtent,yExtent);
    worldHalfExtents.add(zExtent);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(localToWorld,center);
    aabbOut.m_max.setAdd(worldCenter,worldHalfExtents);
    worldHalfExtents.setNeg<4>(worldHalfExtents);
    aabbOut.m_min.setAdd(worldHalfExtents,worldCenter);
}
// src: PC_PDB_2019 0x1417c3bd0
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f center; aabb.getCenter(center);
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    calcAabb(BvToWorld, halfExtents, center, aabbOut);
}
}
}   // namespace f4m_1417c3bd0

// @f4 0x1417c3c90
// hkAabbUtil::calcAabb   hkaabbutil.cpp:90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417c3ca0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


namespace hkAabbUtil {
void calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

// src: PC_PDB_2019 0x1417c3ca0
void hkAabbUtil::calcAabb(const hkQsTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut) {
    hkTransformf transform;
    bvToWorld.copyToTransformNoScale(transform);
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    center.mul(half);
    halfExtents.mul(half);
    center.mul(bvToWorld.m_scale);
    halfExtents.mul(bvToWorld.m_scale);
    halfExtents.setAbs(halfExtents);
    const hkRotationf &r = transform.getRotation();
    hkVector4f x, y, z;
    x.setBroadcast<0>(halfExtents);
    y.setBroadcast<1>(halfExtents);
    z.setBroadcast<2>(halfExtents);
    x.mul(r.getColumn<0>());
    z.mul(r.getColumn<2>());
    y.mul(r.getColumn<1>());
    x.setAbs(x);
    z.setAbs(z);
    y.setAbs(y);
    hkVector4f extents;
    extents.setAdd(y, x);
    extents.add(z);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(transform, center);
    aabbOut.m_max.setAdd(worldCenter, extents);
    hkVector4f negExtents;
    negExtents.setNeg<4>(extents);
    aabbOut.m_min.setAdd(negExtents, worldCenter);
}
}   // namespace f4m_1417c3ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417c3da0
// hkAabbUtil::calcAabb   hkaabbutil.cpp:108
namespace f4m_1417c3db0 {
namespace hkAabbUtil {
inline void calcAabbTransform(const hkTransformf& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkVector4f center;
    aabb.getCenter(center);
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    halfExtents.setAbs(halfExtents);

    hkVector4f extentX;
    extentX.setMul(bvToWorld.getRotation().getColumn<0>(), halfExtents.getComponent<0>());
    hkVector4f extentY;
    extentY.setMul(bvToWorld.getRotation().getColumn<1>(), halfExtents.getComponent<1>());
    hkVector4f extentZ;
    extentZ.setMul(bvToWorld.getRotation().getColumn<2>(), halfExtents.getComponent<2>());
    extentX.setAbs(extentX);
    extentY.setAbs(extentY);
    extentZ.setAbs(extentZ);
    hkVector4f worldExtents;
    worldExtents.setAdd(extentY, extentX);
    worldExtents.add(extentZ);

    hkVector4f worldCenter;
    worldCenter._setTransformedPos(bvToWorld, center);
    aabbOut.m_max.setAdd(worldCenter, worldExtents);
    hkVector4f negativeExtents;
    negativeExtents.setNeg<4>(worldExtents);
    aabbOut.m_min.setAdd(negativeExtents, worldCenter);
}

// src: PC_PDB_2019 0x1417c3db0
void calcAabb(const hkQTransform& bvToWorld, const hkAabb& aabb, hkAabb& aabbOut) {
    hkTransformf bBvToWorldNoScale;
    bBvToWorldNoScale.setRotation(bvToWorld.getRotation());
    bBvToWorldNoScale.setTranslation(bvToWorld.getTranslation());
    calcAabbTransform(bBvToWorldNoScale, aabb, aabbOut);
}
}
}   // namespace f4m_1417c3db0

// @f4 0x1417c3eb0
// hkAabbUtil::initOffsetAabbInput   hkaabbutil.cpp:149
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417c3ec0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkSweptTransformf
{
public:
    hkVector4f m_centerOfMass0;
    hkVector4f m_centerOfMass1;
    hkQuaternionf m_rotation0;
    hkQuaternionf m_rotation1;
    hkVector4f m_centerOfMassLocal;

    __forceinline void _approxTransformAt(hkSimdFloat32Parameter time, hkTransformf& transform) const
    {
        hkSimdFloat32 fraction;
        fraction.setSub(time, m_centerOfMass0.getComponent<3>());
        fraction.mul(m_centerOfMass1.getComponent<3>());
        hkQuaternionf rotation;
        rotation.m_vec.setInterpolate(m_rotation0.m_vec, m_rotation1.m_vec, fraction);
        rotation.normalize();
        transform.setRotation(rotation);
        transform.getTranslation().setInterpolate(m_centerOfMass0, m_centerOfMass1, fraction);
        hkVector4f rotatedCenter;
        rotatedCenter._setRotatedDir(transform.getRotation(), m_centerOfMassLocal);
        transform.getTranslation().sub(rotatedCenter);
    }
};

class hkMotionState
{
public:
    hkTransformf m_transform;
    hkSweptTransformf m_sweptTransform;
    hkVector4f m_deltaAngle;
};

namespace hkAabbUtil
{
struct OffsetAabbInput
{
    const hkMotionState* m_motionState;
    hkTransformf m_transforms[4];
    int m_numTransforms;
    hkTransformf m_startTransform;
    hkTransformf m_endTransformInv;
};

// src: PC_PDB_2019 0x1417c3ec0
void initOffsetAabbInput(const hkMotionState* motionState, OffsetAabbInput& input)
{
    input.m_motionState = motionState;
    input.m_endTransformInv.setInverse(motionState->m_transform);

    const hkSweptTransformf& swept = motionState->m_sweptTransform;
    swept._approxTransformAt(swept.m_centerOfMass0.getComponent<3>(), input.m_startTransform);
    hkVector4f endCenter;
    endCenter.load<4>(&swept.m_centerOfMass1(0));
    const hkSimdFloat32 invDeltaTime = endCenter.getComponent<3>();
    if (invDeltaTime.isNotEqualZero())
    {
        const hkSimdFloat32 angle = motionState->m_deltaAngle.getComponent<3>();
        hkSimdFloat32 deltaTime;
        deltaTime.setReciprocal(invDeltaTime);
        const hkSimdFloat32 smallAngle = hkSimdFloat32::fromFloat(0.3926990817f);
        if (angle.isLessEqual(smallAngle))
        {
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0] = input.m_startTransform;
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }

        if (angle.isLessEqual(hkSimdFloat32::getConstant<HK_QUADREAL_PI_QUARTER>()))
        {
            hkVector4f startCenter;
            startCenter.load<4>(&swept.m_centerOfMass0(0));
            hkSimdFloat32 midpoint;
            midpoint.setAddMul(startCenter.getComponent<3>(), deltaTime,
                              hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            swept._approxTransformAt(midpoint, input.m_transforms[0]);
            const hkSimdFloat32 halfAngleSquared =
                (angle * angle) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>();
            hkSimdFloat32 expansion;
            expansion.setReciprocal(hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                                    halfAngleSquared * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            input.m_transforms[0].getTranslation().setComponent<3>(expansion);
            input.m_numTransforms = 1;
            return;
        }
        const hkSimdFloat32 steps = (smallAngle + angle) / smallAngle;
        hkSimdFloat32 stepFraction;
        stepFraction.setReciprocal(steps);
        input.m_numTransforms = 0;
        hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        const hkSimdFloat32 expansion = hkSimdFloat32::fromFloat(1.0824f);
        for (; step.isLess(steps); step.add(hkSimdFloat32::getConstant<HK_QUADREAL_2>()))
        {
            const hkSimdFloat32 time =
                (stepFraction * step) * deltaTime + swept.m_centerOfMass0.getComponent<3>();
            hkTransformf& sample = input.m_transforms[input.m_numTransforms++];
            swept._approxTransformAt(time, sample);
            sample.getTranslation().setComponent<3>(expansion);
        }
    }
    else
    {
        input.m_numTransforms = 0;
    }
}
}
}   // namespace f4m_1417c3ec0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417c4390
// hkSweptTransformf::_approxTransformAt   hkswepttransformf.inl:97
namespace f4m_1417c43a0 {
// src: PC_PDB_2019 0x1417c43a0 (hkSweptTransformf::_approxTransformAt; Havok vector types as stand-ins)

extern __m128 hkMath_hkSse_floatThree;   // hkVector4f constant 3.0
extern __m128 hkMath_hkSse_floatHalf;   // hkVector4f constant 0.5

// One Newton-Raphson step on the estimate: 0.5 * e * (3 - r * e * e)
inline __m128 quadReciprocalSquareRoot1417c43a0(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    return _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(e, r), e)), _mm_mul_ps(e, hkMath_hkSse_floatHalf));
}

struct hkVector4f1417c43a0
{
    __m128 m_quad;
};

struct hkQuaternionf1417c43a0
{
    hkVector4f1417c43a0 m_vec;
};

struct hkSimdFloat321417c43a0
{
    __m128 m_real;
};

struct hkRotationf1417c43a0
{
    hkVector4f1417c43a0 m_col0;
    hkVector4f1417c43a0 m_col1;
    hkVector4f1417c43a0 m_col2;
};

struct hkTransformf1417c43a0
{
    hkRotationf1417c43a0 m_rotation;
    hkVector4f1417c43a0 m_translation;
};

// hkRotationf::set(const hkQuaternionf&)
void hkRotationf_set(hkRotationf1417c43a0* self, const hkQuaternionf1417c43a0* q);

struct hkSweptTransformf1417c43a0
{
    hkVector4f1417c43a0 m_centerOfMass0;      // w: time 0
    hkVector4f1417c43a0 m_centerOfMass1;      // w: 1 / delta time
    hkQuaternionf1417c43a0 m_rotation0;
    hkQuaternionf1417c43a0 m_rotation1;
    hkVector4f1417c43a0 m_centerOfMassLocal;

    void hkSweptTransformf_approxTransformAt(const hkSimdFloat321417c43a0& t, hkTransformf1417c43a0& transformOut) const;
};

void hkSweptTransformf1417c43a0::hkSweptTransformf_approxTransformAt(const hkSimdFloat321417c43a0& t, hkTransformf1417c43a0& transformOut) const
{
    const __m128 dt = _mm_mul_ps(_mm_sub_ps(t.m_real, _mm_shuffle_ps(m_centerOfMass0.m_quad, m_centerOfMass0.m_quad, 0xff)),
                                 _mm_shuffle_ps(m_centerOfMass1.m_quad, m_centerOfMass1.m_quad, 0xff));

    hkQuaternionf1417c43a0 q;
    q.m_vec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_rotation1.m_vec.m_quad, m_rotation0.m_vec.m_quad), dt), m_rotation0.m_vec.m_quad);
    {
        const __m128 x2 = _mm_mul_ps(q.m_vec.m_quad, q.m_vec.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x4e), x2);
        const __m128 lenSq = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, 0xb1), sum0);
        const __m128 invLen = quadReciprocalSquareRoot1417c43a0(lenSq);
        q.m_vec.m_quad = _mm_mul_ps(q.m_vec.m_quad, invLen);
    }

    hkRotationf_set(&transformOut.m_rotation, &q);

    const __m128 pos = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(m_centerOfMass1.m_quad, m_centerOfMass0.m_quad), dt), m_centerOfMass0.m_quad);
    transformOut.m_translation.m_quad = pos;

    const __m128 local = m_centerOfMassLocal.m_quad;
    const hkRotationf1417c43a0& r = transformOut.m_rotation;
    const __m128 shift = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(local, local, 0x55), r.m_col1.m_quad),
                                               _mm_mul_ps(_mm_shuffle_ps(local, local, 0x00), r.m_col0.m_quad)),
                                    _mm_mul_ps(_mm_shuffle_ps(local, local, 0xaa), r.m_col2.m_quad));
    transformOut.m_translation.m_quad = _mm_sub_ps(pos, shift);
}
}   // namespace f4m_1417c43a0

// @f4 0x1417c4470
// hkAabbUtil::calcAabb   hkaabbutil.inl:41
namespace f4m_1417c4480 {
namespace hkAabbUtil
{
    void __cdecl calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center,
                          const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// The world-space box of an oriented box: each half extent axis is rotated into world space and its absolute value
// summed, then the box is grown by the extra radius around the transformed center.
// src: PC_PDB_2019 0x1417c4480
void __cdecl hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                                  const hkVector4f& center, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);

    he0.mul(localToWorld.getColumn<0>());
    he1.mul(localToWorld.getColumn<1>());
    he2.mul(localToWorld.getColumn<2>());

    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);

    he0.add(he1);
    he2.setAdd(he2, extraRadius);
    he0.add(he2);

    hkVector4f transformedCenter;
    transformedCenter._setTransformedPos(localToWorld, center);

    aabbOut.m_max.setAdd(transformedCenter, he0);
    hkVector4f negExtent; negExtent.setNeg<4>(he0);
    aabbOut.m_min.setAdd(negExtent, transformedCenter);
}
}   // namespace f4m_1417c4480
