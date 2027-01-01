#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424d6200
// BSPathingSpline::FindPointOnSpline   bspathingspline.cpp:32
namespace f4m_1424d6210 {
// src: PC_PDB_2019 0x1424d6210
// BSPathingSpline::FindPointOnSpline(float, float, bool, float&, NiPoint3&, float)

class BSPathingSpline
{
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    class SqrLengthFromPointFunctor
    {
    public:
        NiPoint3* m_point;
    };

    void Interpolate(float f, NiPoint3& out);

    template <typename F>
    bool FindPointOnSpline(F& f, float start, float dist, bool fwd,
        float& ret, NiPoint3& point, float eps);

    bool FindPointOnSpline(float afStartParameter, float afDistance, bool abForward,
        float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon);
};

bool BSPathingSpline::FindPointOnSpline(float afStartParameter, float afDistance,
    bool abForward, float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon)
{
    NiPoint3 startLocation;
    SqrLengthFromPointFunctor functor;

    Interpolate(afStartParameter, startLocation);

    functor.m_point = &startLocation;

    return FindPointOnSpline<SqrLengthFromPointFunctor>(functor, afStartParameter,
        afDistance, abForward, arfReturnParameter, arReturnPoint, afEpsilon);
}
}   // namespace f4m_1424d6210

// @f4 0x142b393a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b393b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b393b0

// @f4 0x142b393c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b393d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b393d0

// @f4 0x142b393e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b393f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b393f0
