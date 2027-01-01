#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417b77f0
// hknpMxContactSolverSetup::BuildConfig::_init   hknpmxcontactsolversetup.inl:1013
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417b7800 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMxContactSolverSetup::BuildConfig::_init (0x1417b7800, 305 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?_init@BuildConfig@hknpMxContactSolverSetup@@QEAAXPEBVhknpMotion@@0@Z
// signature:  public: void __cdecl hknpMxContactSolverSetup::BuildConfig::_init(class hknpMotion const *,class hknpMotion const *)
// params:     hknpMotion const * motionA, hknpMotion const * motionB
// locals:     g_vectorfConstants  (names only: the PDB facts carry no local types)
// inlined:    _resetAvgPoint, convertQuaternionToRotation
// object:     hknpMxContactSolver.obj  (module hknpMxContactSolver.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45
// types:      5 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMxContactSolverSetup;
struct hknpSolverIdDiscriminant;
// Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:20  (size 0x1)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig;
    // Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45  (size 0xa0)
    struct BuildConfig
    {
        void _init(hknpMotion const * motionA, hknpMotion const * motionB);   // the target
        hkRotationf m_wRmotionA;   // 0x0
        hkRotationf m_wRmotionB;   // 0x30
        unsigned int m_mergeFriction;   // 0x60
        int m_numPoints;   // 0x64
        float m_previousImpulses;   // 0x68
        hkVector4f m_contactAvgPosition;   // 0x70
        hkVector4f m_contactAvgNormal;   // 0x80
        hkVector4f m_M2;   // 0x90
    };
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h:18  (size 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotion.h:39  (size 0x80)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};


extern __declspec(align(16)) const hkUint32 DAT_142dba820[4];
extern __declspec(align(16)) const hkUint32 DAT_142dba810[4];

inline void quatToRot(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))));
    tmp2 = _mm_mul_ps(tmp2, tmp3);
    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))));
    tmp4 = _mm_mul_ps(tmp4, tmp5);
    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);
    tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)&DAT_142dba810);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&DAT_142dba820);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);
    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&DAT_142dba810);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);
    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

void hknpMxContactSolverSetup::BuildConfig::_init(hknpMotion const * motionA, hknpMotion const * motionB)
{
    m_mergeFriction = 0;
    quatToRot(motionA->m_orientation, m_wRmotionA);
    quatToRot(motionB->m_orientation, m_wRmotionB);
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
}   // namespace f4m_1417b7800
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
