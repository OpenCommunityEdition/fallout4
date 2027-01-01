#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Setting.h"

// @f4 0x1409be7f0
// `anonymous namespace'::CalculateTargetTexCoordOffsets   eyetracking.cpp:243
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409be800 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float DAT_143757e44, DAT_143757e3c, DAT_143757e40;

extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// src: PC_PDB_2019 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3 *apNormalizedRelativeToEye,
                                    const NiMatrix3 **apEyeParentWorldMatrices,
                                    unsigned uiNumToCompute,
                                    NiPoint2 *apTexCoords) {
  const unsigned count = uiNumToCompute;
  for (unsigned i = 0; i < count; ++i) {
    const NiMatrix3 &parent = *apEyeParentWorldMatrices[i];
    const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
    const float upDot = (apNormalizedRelativeToEye[i] * up);
    const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
    float horizontal = -upOffset.z;
    const NiPoint3 right = NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
    float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
    if (horizontal >= DAT_143757e44) horizontal = DAT_143757e44;
    const float horizontalScale = fEyeProjectionMult.Float();
    apTexCoords[i].x = (-DAT_143757e44 > horizontal ? -DAT_143757e44 : horizontal) * horizontalScale;
    if (vertical >= DAT_143757e3c) vertical = DAT_143757e3c;
    const float verticalScale = fEyeProjectionMult.Float();
    apTexCoords[i].y = (DAT_143757e40 > vertical ? DAT_143757e40 : vertical) * verticalScale;
  }
}
}
}   // namespace f4m_1409be800
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
