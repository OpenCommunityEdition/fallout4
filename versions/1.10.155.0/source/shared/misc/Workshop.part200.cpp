#include "f4_common.h"
#include "TESForm.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "BSExtraData.h"
#include <cmath>
#include "BSTArray.h"

// @f4 0x140244830
// NiMatrix3::Inverse   nimatrix3.inl:326
namespace f4m_140244840 {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Scale3(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w = 0.0f;
    }
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
public:
    bool Inverse(NiMatrix3& inv) const;
};

// src: PC_PDB_2019 0x140244840
bool NiMatrix3::Inverse(NiMatrix3& inv) const {
    inv.m_pEntry[0].x = m_pEntry[1].y * m_pEntry[2].z - m_pEntry[1].z * m_pEntry[2].y;
    inv.m_pEntry[0].y = m_pEntry[0].z * m_pEntry[2].y - m_pEntry[0].y * m_pEntry[2].z;
    inv.m_pEntry[0].z = m_pEntry[0].y * m_pEntry[1].z - m_pEntry[0].z * m_pEntry[1].y;
    inv.m_pEntry[1].x = m_pEntry[1].z * m_pEntry[2].x - m_pEntry[1].x * m_pEntry[2].z;
    inv.m_pEntry[1].y = m_pEntry[0].x * m_pEntry[2].z - m_pEntry[0].z * m_pEntry[2].x;
    inv.m_pEntry[1].z = m_pEntry[0].z * m_pEntry[1].x - m_pEntry[0].x * m_pEntry[1].z;
    inv.m_pEntry[2].x = m_pEntry[1].x * m_pEntry[2].y - m_pEntry[1].y * m_pEntry[2].x;
    inv.m_pEntry[2].y = m_pEntry[0].y * m_pEntry[2].x - m_pEntry[0].x * m_pEntry[2].y;
    inv.m_pEntry[2].z = m_pEntry[0].x * m_pEntry[1].y - m_pEntry[0].y * m_pEntry[1].x;
    float determinant = m_pEntry[0].x * inv.m_pEntry[0].x + m_pEntry[0].y * inv.m_pEntry[1].x + m_pEntry[0].z * inv.m_pEntry[2].x;
    if (fabsf(determinant) <= 1.0e-6f)
        return false;
    float scale = 1.0f / determinant;
    for (int row = 0; row < 3; ++row)
        inv.m_pEntry[row].Scale3(scale);
    return true;
}
}   // namespace f4m_140244840
