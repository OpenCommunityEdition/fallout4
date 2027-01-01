#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
#include "hkPlanarPrelude.h"

// @f4 0x141ffd900
// hkcdPlaneWeldUtilImpl::approximateNormal   hkcdplanargeometryweldutil.cpp:34
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")
namespace f4m_141ffd910 {

#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_f
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

namespace hkcdPlaneWeldUtilImpl {
// src: PC_PDB_2019 0x141ffd910
void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane &plane,
                       hkIntVector &planeNormalOut) {
  hkInt64Vector4 vNrm;
  plane.getExactNormal(vNrm);
  hkInt64Vector4 vAbsNrm;
  vAbsNrm.setAbs(vNrm);
  const hkInt64 dominant =
      vNrm.getComponent(vAbsNrm.getIndexOfMaxComponent<3>());
  const int amount =
      33 - hkMath::countLeadingZeros<hkUint64>(hkMath::abs(dominant));
  const int shift = amount > 0 ? amount : 0;
  if (dominant < 0)
    vNrm.setNeg<4>(vNrm);
  planeNormalOut.set((int)(vNrm.getComponent<0>() >> shift),
                     (int)(vNrm.getComponent<1>() >> shift),
                     (int)(vNrm.getComponent<2>() >> shift), 0);
}
} // namespace hkcdPlaneWeldUtilImpl
}   // namespace f4m_141ffd910
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
