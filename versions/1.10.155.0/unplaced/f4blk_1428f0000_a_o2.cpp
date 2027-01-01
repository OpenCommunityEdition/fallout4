#include "f4_common.h"
#include <math.h>


// 1.10.163: 0x1428faa00
namespace f4m_1428faa00 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3()
    {
    }

    Vector3(float ax, float ay, float az)
    {
        z = az;
        y = ay;
        x = ax;
    }

    float length() const
    {
        return sqrtf(lengthSqr());
    }

    float lengthSqr() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

class Matrix4x4
{
 public:
    Vector3 getColumn(int i) const
    {
        return Vector3(m[0][i], m[1][i], m[2][i]);
    }

    bool isUniform() const;

    float m[4][4];
};

// src: PDB 1.10.155 0x1428faa00 (Umbra::Matrix4x4::isUniform)
bool Matrix4x4::isUniform() const
{
    if (m[3][0] != 0.0f || m[3][1] != 0.0f || m[3][2] != 0.0f || m[3][3] != 1.0f)
        return false;
    double sx = getColumn(0).length();
    double sy = getColumn(1).length();
    return fabs(sx - sy) <= sx * 0.0001 && fabs(sx - getColumn(2).length()) <= sx * 0.0001;
}
}
}   // namespace f4m_1428faa00
