#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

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
