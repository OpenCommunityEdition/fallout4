#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>
#include <dxgiformat.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b90bb0
// NiMatrix3::SlowToEulerAngleXYZ   nimatrix3.cpp:1176
namespace f4m_141b90bc0 {
class NiPoint4
{
public:
    float x, y, z, w;
};
extern const float NI_HALF_PI;
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    bool SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const;
};




// src: PC_PDB_2019 0x141b90bc0
bool NiMatrix3::SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const
{
    const float halfPi = NI_HALF_PI;
    float angle;
    if (m_pEntry[2].x > -1.0f)
    {
        if (!(m_pEntry[2].x >= 1.0f))
            angle = asinf(m_pEntry[2].x);
        else
            angle = halfPi;
    }
    else
        angle = -halfPi;
    aOutAngle.y = -angle;
    if (!(aOutAngle.y > halfPi))
    {
        if (aOutAngle.y >= -halfPi)
        {
            aOutAngle.x = -atan2f(-m_pEntry[2].y, m_pEntry[2].z);
            aOutAngle.z = -atan2f(-m_pEntry[1].x, m_pEntry[0].x);
            return true;
        }
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = atan2f(x, y);
    }
    else
    {
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = -atan2f(x, y);
    }
    return false;
}
}   // namespace f4m_141b90bc0
