#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d28f0
// hkMath::quadAtan   hkssemathfuncs.inl:490
namespace f4m_1419d2900 {
// hkMath::quadAtan
// src: PC_PDB_2019 0x1419d2900
typedef int hkInt32;
extern const __m128 hkMath_hkSse_signMask; // hkMath::hkSse_signMask
extern const __m128 hkMath_hkSse_piOver2; // hkMath::hkSse_piOver2
extern const __m128 hkMath_hkSse_floatOne; // hkMath::hkSse_floatOne
extern const __m128 hkMath_hkSse_floatTwo; // hkMath::hkSse_floatTwo
extern const __m128 a1_f; // a1
extern const __m128 a0_f; // a0
extern const __m128 b1_f; // b1
extern const __m128 b0_f; // b0
extern const __m128 d1_f; // d1
extern const __m128 d0_f; // d0
extern const __m128 e1_f; // e1
extern const __m128 e0_f; // e0
namespace hkMath
{

    __forceinline __m128 quadReciprocal_1419d2900(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
        return _mm_mul_ps(rb, d);
    }

}
    __m128 hkMath_quadAtan(const __m128& inX)
    {

        __m128 x = inX;
        __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
        __m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);
        __m128 inv_x = hkMath::quadReciprocal_1419d2900(x);
        inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);
        __m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);
        sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
        __m128 bias = _mm_and_ps(sign, select);
        x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
        __m128 z = _mm_mul_ps(x, x);
        __m128 zm = _mm_mul_ps(z, x);
        bias = _mm_add_ps(bias, x);
        __m128 y = _mm_add_ps(_mm_mul_ps(z, a1_f), a0_f);
        __m128 z0 = _mm_add_ps(z, b1_f);
        __m128 z1 = _mm_add_ps(z, d1_f);
        __m128 z2 = _mm_add_ps(z, e1_f);
        __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_f);
        __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_f);
        __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_f);
        y = _mm_mul_ps(zm, y);
        y0 = _mm_mul_ps(y1, y0);
        y2 = _mm_mul_ps(y, y2);
        y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
        return y0;
    }
}   // namespace f4m_1419d2900

// @f4 0x1419d29c0
// hkMath::quadAtan2   hkssemathfuncs.inl:559
namespace f4m_1419d29d0 {
extern "C" {
extern const __declspec(align(16)) int hkMath_hkSse_signMask[4];
extern const __declspec(align(16)) int hkMath_hkSse_pi[4];
extern const __declspec(align(16)) int hkMath_hkSse_piOver2[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatOne[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatTwo[4];
extern const __declspec(align(16)) int a1_f[4];
extern const __declspec(align(16)) int a0_f[4];
extern const __declspec(align(16)) int b1_f[4];
extern const __declspec(align(16)) int b0_f[4];
extern const __declspec(align(16)) int d1_f[4];
extern const __declspec(align(16)) int d0_f[4];
extern const __declspec(align(16)) int e1_f[4];
extern const __declspec(align(16)) int e0_f[4];
}

static __forceinline __m128 quadAtan(const __m128& inX)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 one = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatOne);
    const __m128 two = *reinterpret_cast<const __m128*>(hkMath_hkSse_floatTwo);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    const __m128 a1 = *reinterpret_cast<const __m128*>(a1_f);
    const __m128 a0 = *reinterpret_cast<const __m128*>(a0_f);
    const __m128 b1 = *reinterpret_cast<const __m128*>(b1_f);
    const __m128 b0 = *reinterpret_cast<const __m128*>(b0_f);
    const __m128 d1 = *reinterpret_cast<const __m128*>(d1_f);
    const __m128 d0 = *reinterpret_cast<const __m128*>(d0_f);
    const __m128 e1 = *reinterpret_cast<const __m128*>(e1_f);
    const __m128 e0 = *reinterpret_cast<const __m128*>(e0_f);

    __m128 x = inX;
    __m128 sign = _mm_and_ps(signMask, x);
    __m128 xabs = _mm_andnot_ps(signMask, x);
    __m128 inv_x = _mm_rcp_ps(x);
    inv_x = _mm_mul_ps(inv_x, _mm_sub_ps(two, _mm_mul_ps(x, inv_x)));
    inv_x = _mm_xor_ps(inv_x, signMask);
    __m128 select = _mm_cmpgt_ps(xabs, one);
    sign = _mm_or_ps(sign, piOver2);
    __m128 bias = _mm_and_ps(sign, select);
    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));
    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);
    __m128 y = _mm_add_ps(_mm_mul_ps(z, a1), a0);
    __m128 z0 = _mm_add_ps(z, b1);
    __m128 z1 = _mm_add_ps(z, d1);
    __m128 z2 = _mm_add_ps(z, e1);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);
    return y0;
}

namespace hkMath {

// src: PC_PDB_2019 0x1419d29d0
__m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    const __m128 signMask = *reinterpret_cast<const __m128*>(hkMath_hkSse_signMask);
    const __m128 pi = *reinterpret_cast<const __m128*>(hkMath_hkSse_pi);
    const __m128 piOver2 = *reinterpret_cast<const __m128*>(hkMath_hkSse_piOver2);
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNeg = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(signMask, y);
    __m128 ratio = _mm_div_ps(y, x);
    __m128 z = quadAtan(ratio);
    z = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), z);
    __m128 wx = _mm_and_ps(xIsNeg, pi);
    wx = _mm_xor_ps(wx, ySign);
    __m128 wy = _mm_xor_ps(piOver2, ySign);
    wy = _mm_andnot_ps(yIsZero, wy);
    __m128 w = _mm_or_ps(_mm_and_ps(xIsZero, wy), _mm_andnot_ps(xIsZero, wx));
    return _mm_add_ps(w, z);
}

}
}   // namespace f4m_1419d29d0

// @f4 0x1419d7a20
// hknpBeginConstraints   hknpbuildjacobiansfromatoms.cpp:37
namespace f4m_1419d7a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void hknpBeginConstraints_f()
{
}
}   // namespace f4m_1419d7a30

// @f4 0x1419d7e60
// NpJacobianBuilder::setLocalTransformsFromAtom   hkpbuildjacobianfromatoms.hxx:241
namespace f4m_1419d7e70 {
struct Vector4_1419d7e70 {
	__m128 m_quad;
};

struct Matrix3_1419d7e70 {
	Vector4_1419d7e70 m_col0;
	Vector4_1419d7e70 m_col1;
	Vector4_1419d7e70 m_col2;
};

struct Transform_1419d7e70 {
	Matrix3_1419d7e70 m_rotation;
	Vector4_1419d7e70 m_translation;
};

static __forceinline void SetRotatedDir_1419d7e70(Vector4_1419d7e70& arOut, const Matrix3_1419d7e70& arM, const Vector4_1419d7e70& arB)
{
	const __m128 b1 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x55);
	const __m128 b0 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x00);
	const __m128 b2 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0xaa);
	const __m128 r1 = _mm_mul_ps(b1, arM.m_col1.m_quad);
	const __m128 r0 = _mm_mul_ps(b0, arM.m_col0.m_quad);
	const __m128 r2 = _mm_mul_ps(b2, arM.m_col2.m_quad);
	arOut.m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

static __forceinline void RotatePoints_1419d7e70(const Matrix3_1419d7e70& arM, const Vector4_1419d7e70* __restrict apIn, int aiNum, Vector4_1419d7e70* __restrict apOut)
{
	Matrix3_1419d7e70 m = arM;
	for (int i = aiNum - 1; i >= 0; i--)
		SetRotatedDir_1419d7e70(apOut[i], m, apIn[i]);
}

static __forceinline void SetMul_1419d7e70(Transform_1419d7e70& arOut, const Transform_1419d7e70& arA, const Transform_1419d7e70& arB)
{
	RotatePoints_1419d7e70(arA.m_rotation, &arB.m_rotation.m_col0, 4, &arOut.m_rotation.m_col0);
	arOut.m_translation.m_quad = _mm_add_ps(arA.m_translation.m_quad, arOut.m_translation.m_quad);
}

struct ConstraintAtom_1419d7e70 {
	void* unk00[8];
	const Transform_1419d7e70* pTransformA;
	const Transform_1419d7e70* pTransformB;
};

class JacobianBuilder_1419d7e70 {
public:
	void* unk00;
	void* unk08;
	Transform_1419d7e70 localA;
	Transform_1419d7e70 localB;

	void NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom_1419d7e70* apAtom, Transform_1419d7e70& arOutA, Transform_1419d7e70& arOutB);
};

void JacobianBuilder_1419d7e70::NpJacobianBuilder_setLocalTransformsFromAtom(const ConstraintAtom_1419d7e70* apAtom, Transform_1419d7e70& arOutA, Transform_1419d7e70& arOutB)
{
	SetMul_1419d7e70(arOutA, *apAtom->pTransformA, localA);
	SetMul_1419d7e70(arOutB, *apAtom->pTransformB, localB);
}
}   // namespace f4m_1419d7e70

// @f4 0x1419d8090
// NpJacobianBuilder::buildJacobianFromLinAtom   hkpbuildjacobianfromatoms.hxx:262
namespace f4m_1419d80a0 {
struct NpLinAtom
{
    uint8_t pad00[2];
    uint8_t selector;
};

struct NpMatrix
{
    __m128 col[3];
    __m128 translation;
};

class NpJacobianBuilder
{
public:
    static void buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
        const NpMatrix* baseA, const NpMatrix* baseB, void* out);
};

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(void* bp, const void* in, void* out);

// src: PC_PDB_2019 0x1419d80a0
void NpJacobianBuilder::buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
    const NpMatrix* baseA, const NpMatrix* baseB, void* out)
{
    __m128 bp[3];
    bp[0] = baseA->translation;
    bp[1] = baseB->translation;
    bp[2] = baseB->col[atom->selector];
    hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
}
}   // namespace f4m_1419d80a0

// @f4 0x1419d80e0
// NpJacobianBuilder::buildJacobianFromLinSoftAtom   hkpbuildjacobianfromatoms.hxx:272
namespace f4m_1419d80f0 {
struct Vec4Array_1419d80f0 {
    __m128 entries[4];   
};

struct Control_1419d80f0 {
    uint8_t unk00;       
    uint8_t unk01;       
    uint8_t index;       
    uint8_t unk03;       
    float unk04;         
    float unk08;         
};

struct CallData_1419d80f0 {
    __m128 first;        
    __m128 second;       
    __m128 third;        
    float unk30;         
    float unk34;         
};

void hk1dLinearBilateralConstraintUserTauBuildJacobian(CallData_1419d80f0* data, void* arg2, void* arg5, const Vec4Array_1419d80f0* transforms);

void NpJacobianBuilder_buildJacobianFromLinSoftAtom(const Control_1419d80f0* control, void* arg2, const Vec4Array_1419d80f0* source, const Vec4Array_1419d80f0* transforms, void* arg5)
{
    CallData_1419d80f0 data;
    data.first = source->entries[3];
    data.second = transforms->entries[3];
    data.third = transforms->entries[control->index];
    data.unk30 = control->unk04;
    data.unk34 = control->unk08;
    hk1dLinearBilateralConstraintUserTauBuildJacobian(&data, arg2, arg5, transforms);
}
}   // namespace f4m_1419d80f0

// @f4 0x1419d8140
// NpJacobianBuilder::setupStabilizationFromAtom   hkpbuildjacobianfromatoms.hxx:294
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419d8150 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

// src: reasoned names from the stabilization limits and solver input.
struct NpSetupStabilizationAtom
{
    hkUint16 m_type;
    hkUint8 m_enabled;
    hkFloat32 m_maxLinearImpulse;
    hkFloat32 m_maxAngularImpulse;
    hkFloat32 m_maxAngle;
};

struct NpSolverBody
{
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_centerOfMass;
    hkVector4 m_inverseInertia;
    hkTransform m_coreFromWorld;

    const hkRotation& getCoreFromWorldMatrix() const { return m_coreFromWorld.getRotation(); }
};

struct NpStabilizationInput
{
    hkFloat32 m_deltaTime;
    hkFloat32 m_substepDeltaTime;
    hkFloat32 m_invH;
    hkFloat32 m_invSubstepDeltaTime;
    hkVector4 m_virtualMassFactor;
    hkVector4 m_impulseFactor;
    const NpSolverBody* m_bodyA;
    const NpSolverBody* m_bodyB;
};

class NpJacobianBuilder
{
public:
    static void setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                           const hkTransform& baseA, const hkTransform& baseB,
                                           hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                           hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void* noOut);
};

// src: PC_PDB_2019 0x1419d8150
void NpJacobianBuilder::setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                                  const hkTransform& baseA, const hkTransform& baseB,
                                                  hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                                  hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void*)
{
    const hkTransform& coreFromWorldA = in.m_bodyA->m_coreFromWorld;
    const hkTransform& coreFromWorldB = in.m_bodyB->m_coreFromWorld;
    hkVector4 vArmA;
    hkVector4 vArmB;
    vArmA.setSub(baseA.getTranslation(), coreFromWorldA.getTranslation());
    vArmB.setSub(baseB.getTranslation(), coreFromWorldB.getTranslation());
    vLocalArmA._setRotatedDir(coreFromWorldA.getRotation(), vArmA);
    vLocalArmB._setRotatedDir(coreFromWorldB.getRotation(), vArmB);

    const hkVector4& invInertiaA = in.m_bodyA->m_inverseInertia;
    const hkVector4& invInertiaB = in.m_bodyB->m_inverseInertia;
    const hkSimdReal maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdReal maxInvInertiaB = invInertiaB.horizontalMax<3>();
    hkSimdReal maxInvInertiaAB;
    maxInvInertiaAB.setMax(maxInvInertiaA, maxInvInertiaB);

    const hkSimdReal invArmTimesInertiaA = vLocalArmA.lengthInverse<3>() * maxInvInertiaA;
    const hkSimdReal invArmTimesInertiaB = vLocalArmB.lengthInverse<3>() * maxInvInertiaB;
    hkSimdReal maxInvArmTimesInertia;
    maxInvArmTimesInertia.setMax(invArmTimesInertiaA, invArmTimesInertiaB);

    const hkSimdReal minimumInvInertia = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    maxInvInertiaAB.setMax(maxInvInertiaAB, minimumInvInertia);
    maxInvArmTimesInertia.setMax(maxInvArmTimesInertia, minimumInvInertia);

    const hkSimdReal invH = hkSimdReal::fromFloat(in.m_invH);
    const hkSimdReal maxAngle = hkSimdReal::fromFloat(atom.m_maxAngle);
    const hkSimdReal maxOmega = maxAngle * invH;
    maxAngularImpulse.setMin(maxOmega / maxInvInertiaAB, hkSimdReal::fromFloat(atom.m_maxAngularImpulse));
    maxLinearImpulse.setMin(maxOmega / maxInvArmTimesInertia, hkSimdReal::fromFloat(atom.m_maxLinearImpulse));
}
}   // namespace f4m_1419d8150
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419d8770
// NpJacobianBuilder::buildJacobianFromLinLimitAtom   hkpbuildjacobianfromatoms.hxx:436
namespace f4m_1419d8780 {
struct Input_1419d8780 {
    uint8_t unk00;    
    uint8_t unk01;    
    uint8_t index;    
    uint8_t unk03;    
    float unk04;      
    float unk08;      
};

struct Local_1419d8780 {
    __m128 unk00;  
    __m128 unk10;  
    __m128 unk20;  
    float unk30;   
    float unk34;   
};

void hk1dLinearLimitBuildJacobian(Local_1419d8780* local, void* context, void* result, __m128* vectors);

void NpJacobianBuilder_buildJacobianFromLinLimitAtom(Input_1419d8780* input, void* context, __m128* first, __m128* vectors, void* result)
{
    Local_1419d8780 local;
    local.unk00 = first[3];
    local.unk10 = vectors[3];
    local.unk30 = input->unk04;
    local.unk34 = input->unk08;
    local.unk20 = vectors[input->index];
    hk1dLinearLimitBuildJacobian(&local, context, result, vectors);
}
}   // namespace f4m_1419d8780

// @f4 0x1419d8880
// NpJacobianBuilder::buildJacobianFromAngAtom   hkpbuildjacobianfromatoms.hxx:488
namespace f4m_1419d8890 {
extern uint8_t modulo3Table[];

struct BlendVector_1419d8890
{
    __m128 value;                     
};

struct BlendItem_1419d8890
{
    BlendVector_1419d8890 first;       
    BlendVector_1419d8890 second;      
    BlendVector_1419d8890 third;       
};

struct Control_1419d8890
{
    uint16_t unk00;                   
    uint8_t first;                    
    uint8_t count;                    
};

void hk1dAngularBilateralConstraintBuildJacobian(BlendItem_1419d8890* item, void* context, void* output);

void NpJacobianBuilder_buildJacobianFromAngAtom(const Control_1419d8890* control, void* context,
                   const uint8_t* firstBuffer, const uint8_t* secondBuffer,
                   void* output)
{
    uint8_t mode = control->count;
    BlendItem_1419d8890 item;

    if (mode != 2)
    {
        int32_t index = control->first;
        for (; index < control->count + control->first; ++index)
        {
            uint8_t t0 = modulo3Table[index];
            uint8_t t1 = modulo3Table[index + 1];
            uint8_t t2 = modulo3Table[index + 2];

            item.second.value = *reinterpret_cast<const __m128*>(firstBuffer + t0);
            item.first.value = *reinterpret_cast<const __m128*>(firstBuffer + t1);
            item.third.value = *reinterpret_cast<const __m128*>(secondBuffer + t2);
            hk1dAngularBilateralConstraintBuildJacobian(&item, context, output);
        }
    }
    else
    {
        uint8_t first = control->first;
        uint8_t packed = modulo3Table[first + 2];
        uint8_t index = packed >> 4;
        uint8_t i1 = modulo3Table[index + 1];
        uint8_t i2 = modulo3Table[index + 2];

        const BlendVector_1419d8890* vectors =
            reinterpret_cast<const BlendVector_1419d8890*>(firstBuffer);

        (&item.first.value)[0] = vectors[index].value;
        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i1);
        (&item.second.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        hk1dAngularBilateralConstraintBuildJacobian(&item, context, output);

        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        __m128 zero = _mm_setzero_ps();
        __m128i signBits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
        __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0));
        (&item.second.value)[0] = _mm_xor_ps(mask, *reinterpret_cast<const __m128*>(secondBuffer + i1));
        hk1dAngularBilateralConstraintBuildJacobian(&item, context, output);
    }
}
}   // namespace f4m_1419d8890

// @f4 0x1419de570
// hkInternalConstraintUtils_computeInertiaScaleFactors   hkpinternalconstraintutils.h:75
namespace f4m_1419de580 {
// src: PC_PDB_2019 0x1419de580
void hkInternalConstraintUtils_computeInertiaScaleFactors(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                                         const hkSimdFloat32& armLenA, const hkSimdFloat32& armLenB,
                                                         const hkSimdFloat32& scaleFactor,
                                                         hkSimdFloat32& fOutA, hkSimdFloat32& fOutB)
{
    const hkSimdFloat32 maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdFloat32 maxInvInertiaB = invInertiaB.horizontalMax<3>();

    hkSimdFloat32 fA = maxInvInertiaA * armLenA * scaleFactor;
    hkSimdFloat32 fB = maxInvInertiaB * armLenB * scaleFactor;
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkVector4fComparison cmpA = fA.greater(eps);
    const hkVector4fComparison cmpB = fB.greater(eps);
    fA.setDiv(invInertiaA.getComponent<3>(), fA);
    fB.setDiv(invInertiaB.getComponent<3>(), fB);

    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    fA.setSelect(cmpA, fA, one);
    fB.setSelect(cmpB, fB, one);
    fA.setMin(fA, one);
    fB.setMin(fB, one);

    fOutA = armLenA * fA;
    fOutB = armLenB * fB;
}
}   // namespace f4m_1419de580

// @f4 0x1419df1d0
// hkpDeformableLinSchema::setPivots   hkpstableschemas.inl:82
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419df1e0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpDeformableLinSchema {
public:
    void setPivots(const hkVector4f& pivotA, const hkVector4f& pivotB);

private:
    hkVector4f m_constraintData[4];
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
};

// src: PC_PDB_2019 0x1419df1e0
void hkpDeformableLinSchema::setPivots(const hkVector4f& pivotA, const hkVector4f& pivotB)
{
    m_pivotA.setXYZ_W(pivotA, pivotA.length<3>());
    m_pivotB.setXYZ_W(pivotB, pivotB.length<3>());
}
}   // namespace f4m_1419df1e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
