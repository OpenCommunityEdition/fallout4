#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bc6790
// NiBound::Merge   nibound_win32.cpp:27
namespace f4m_141bc67a0 {
// src: PC_PDB_2019 0x141bc67a0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
    }

    float x;
    float y;
    float z;
};

// NiBound::ms_fTolerance (src: PDB 1.10.155), a static member the shared map does not name
extern float NiBound_ms_fTolerance;

// src: PDB 1.10.155 (members, Merge and its parameter)
class NiBound
{
public:
    void Merge(const NiBound* pBound);

private:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// Grows this sphere to the smallest one holding both itself and pBound: pBound's sphere when it already holds this
// one, this sphere unchanged when it holds pBound's, otherwise the sphere spanning both along the line between the
// centres.
void NiBound::Merge(const NiBound* pBound)
{
    NiPoint3 offset = m_kCenter - pBound->m_kCenter;
    float distanceSquared = offset.SqrLength();
    float growth = pBound->m_fRadius - m_fRadius;
    float growthSquared = growth * growth;

    if (growth >= 0.0f)
    {
        if (growthSquared >= distanceSquared)
        {
            m_kCenter = pBound->m_kCenter;
            m_fRadius = pBound->m_fRadius;
        }
        else
        {
            float distance = sqrtf(distanceSquared);
            if (distance > NiBound_ms_fTolerance)
            {
                float shift = (distance - growth) / (2.0f * distance);
                m_kCenter = pBound->m_kCenter + shift * offset;
            }
            m_fRadius = 0.5f * (pBound->m_fRadius + distance + m_fRadius);
        }
    }
    else if (growthSquared < distanceSquared)
    {
        float distance = sqrtf(distanceSquared);
        if (distance > NiBound_ms_fTolerance)
        {
            float shift = (distance - growth) / (2.0f * distance);
            m_kCenter = pBound->m_kCenter + shift * offset;
        }
        m_fRadius = 0.5f * (pBound->m_fRadius + distance + m_fRadius);
    }}
}   // namespace f4m_141bc67a0

// @f4 0x142aef960
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aef970 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142aef970

// @f4 0x142aef980
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef990 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aef990
