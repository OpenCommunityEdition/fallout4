#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141a8c870
// hkSimplexSolverSortInfo   hksimplexsolver.cpp:38
namespace f4m_141a8c880 {
// Layout fits the Havok surface constraint (plane, velocity, frictions, priority); names reasoned.
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    float m_dynamicFriction;
    int m_priority;
};

// Names reasoned from the function name.
struct hkSupportPlane
{
    void* pUnknown00;       // meaning unknown
    hkSurfaceConstraintInfo* m_constraint;
    void* pUnknown10;       // meaning unknown
};

struct hkSimplexSolverInfo
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
};

// src: PC_PDB_2019 0x141a8c880
void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info)
{
    for (int i = 0; i < info.m_numSupportPlanes - 1; i++)
    {
        for (int j = i + 1; j < info.m_numSupportPlanes; j++)
        {
            hkSupportPlane& a = info.m_supportPlanes[i];
            hkSupportPlane& b = info.m_supportPlanes[j];
            if (a.m_constraint->m_priority < b.m_constraint->m_priority)
                continue;
            if (a.m_constraint->m_priority == b.m_constraint->m_priority
                && a.m_constraint->m_velocity.lengthSquared3().isLess(b.m_constraint->m_velocity.lengthSquared3()))
                continue;
            hkSupportPlane t = a;
            a = b;
            b = t;
        }
    }
}
}   // namespace f4m_141a8c880

// @f4 0x141a8c960
// hkSimplexSolverSolveTest1d   hksimplexsolver.cpp:65
namespace f4m_141a8c970 {
extern const float DAT_142d41390;

// src: PC_PDB_2019 0x141a8c970
int hkSimplexSolverSolveTest1d(const __m128* sci, const __m128* velocityIn)
{
    float eps = DAT_142d41390;
    __m128 e = _mm_shuffle_ps(_mm_load_ss(&eps), _mm_load_ss(&eps), 0);
    __m128 v = _mm_load_ps((const float*)velocityIn);
    v = _mm_mul_ps(_mm_sub_ps(v, sci[1]), sci[0]);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0)), _mm_shuffle_ps(v, v, 0xaa));
    int c = _mm_ucomilt_ss(sum, e);
    int result = 0;
    return result + c;
}
}   // namespace f4m_141a8c970

// @f4 0x141a8d140
// hkSimplexSolverSolve3d   hksimplexsolver.cpp:314
namespace f4m_141a8d150 {
struct hkSurfaceConstraintInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

struct hkSurfaceConstraintInteraction // src: reasoned; offsets from this function, other field names guessed
{
    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    int m_status;
};

struct hkSimplexSolverInput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
};

struct hkSimplexSolverOutput // src: reasoned; offsets from this function, other field names guessed
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

struct hkSupportPlane // src: reasoned; offsets from this function, other field names guessed
{
    int m_index;
    const hkSurfaceConstraintInfo* m_constraint;
    hkSurfaceConstraintInteraction* m_interaction;
};

struct hkSimplexSolverInfo // src: reasoned; offsets from this function, other field names guessed
{
    hkSupportPlane m_supportPlanes[4];
    int m_numSupportPlanes;
    hkVector4f m_currentVelocity;
    hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};

void hkSimplexSolverSortInfo(hkSimplexSolverInfo& info); // src: PC_PDB_2019 0x141a8c880
// hkSimplexSolverSolve2d (src: PC_PDB_2019 0x141a8cd10); not bound in the shared map
void hkSimplexSolverSolve2d_f(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkVector4f& velocityIn, hkVector4f& velocityOut);

void hkSimplexSolverSolve3d(hkSimplexSolverInfo& info, const hkSurfaceConstraintInfo& sci0, const hkSurfaceConstraintInfo& sci1, const hkSurfaceConstraintInfo& sci2, hkBool32 allowResort, const hkVector4f& velocityIn, hkVector4f& velocityOut) // src: PC_PDB_2019 0x141a8d150
{
    {
        hkVector4f r[3];
        r[0].setCross(sci1.m_plane, sci2.m_plane);
        r[1].setCross(sci2.m_plane, sci0.m_plane);
        r[2].setCross(sci0.m_plane, sci1.m_plane);

        const hkSimdFloat32 det = sci0.m_plane.dot<3>(r[0]);
        hkSimdFloat32 absDet; absDet.setAbs(det);
        if (!absDet.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            hkVector4f points;
            points.set(sci0.m_velocity.dot<3>(sci0.m_plane), sci1.m_velocity.dot<3>(sci1.m_plane), sci2.m_velocity.dot<3>(sci2.m_plane), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

            hkVector4f newVelocity;
            newVelocity.setMul(r[0], points.getComponent<0>());
            newVelocity.addMul(r[1], points.getComponent<1>());
            newVelocity.addMul(r[2], points.getComponent<2>());

            hkVector4f detVector; detVector.setAll(det);
            newVelocity.div(detVector);

            hkVector4f absVelocity; absVelocity.setAbs(newVelocity);
            if (!info.m_input->m_maxSurfaceVelocity.less(absVelocity).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
            {
                velocityOut = newVelocity;
                return;
            }
        }
    }

    const hkSurfaceConstraintInfo* p0 = &sci0;
    const hkSurfaceConstraintInfo* p1 = &sci1;
    const hkSurfaceConstraintInfo* p2 = &sci2;
    if (allowResort)
    {
        hkSimplexSolverSortInfo(info);
        p0 = info.m_supportPlanes[0].m_constraint;
        p1 = info.m_supportPlanes[1].m_constraint;
        p2 = info.m_supportPlanes[2].m_constraint;
    }

    info.m_output->m_planeInteractions[p0 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p1 - info.m_input->m_constraints].m_status = 1;
    info.m_output->m_planeInteractions[p2 - info.m_input->m_constraints].m_status = 1;

    const int numSupportPlanes = info.m_numSupportPlanes;
    hkSimplexSolverSolve2d_f(info, *p0, *p1, velocityIn, velocityOut);
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d_f(info, *p0, *p2, velocityOut, velocityOut);
    }
    if (numSupportPlanes == info.m_numSupportPlanes)
    {
        hkSimplexSolverSolve2d_f(info, *p1, *p2, velocityOut, velocityOut);
    }
}
}   // namespace f4m_141a8d150
