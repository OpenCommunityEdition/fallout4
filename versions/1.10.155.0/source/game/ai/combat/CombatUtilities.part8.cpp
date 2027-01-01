#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x1410af310
// CombatUtilities::GetProjectedPointForTarget   combatutilities.cpp:1251
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410af320 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
extern int DAT_143727800;
extern const float DEG_45;

// The five scalar arguments occupy the same slots as the static member.
// @f4-second-body 0x1410afa50
float CombatUtilities_FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot) {
  const float speedSquared = afSpeed * afSpeed;
  const float denominator = afGravity * afDeltaXY;
  const float discriminant =
      speedSquared * speedSquared -
      afGravity * (afGravity * afDeltaXY * afDeltaXY + 2.0f * afDeltaZ * speedSquared);
  if (discriminant > 0.0f) {
    const float root = sqrtf(discriminant);
    const float first = (speedSquared - root) / denominator;
    const float second = (speedSquared + root) / denominator;
    float selected;
    if (abLargeRoot)
      selected = first > second ? first : second;
    else
      selected = first < second ? first : second;
    return atanf(selected);
  }
  return DEG_45;
}

class CombatUtilities {
public:
  static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                             NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                             float afProjectileGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x1410af320
NiPoint3 CombatUtilities::GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                                     NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                                     float afProjectileGravity, bool abHighArc) {
  int iNumIterations = DAT_143727800;
  if (aTargetVelocity.x == 0.0f && aTargetVelocity.y == 0.0f && aTargetVelocity.z == 0.0f)
    iNumIterations = 1;
  NiPoint3 kResult = aTargetLocation;
  if (afProjectileGravity == 0.0f) {
    for (int i = 0; i < iNumIterations; ++i) {
      float fDistance = (kResult - aStartLocation).Length();
      if (fDistance < 1.0f || fDistance > 8192.0f)
        break;
      float fTime = fDistance / afProjectileSpeed;
      kResult = aTargetLocation + aTargetVelocity * fTime;
    }
    return kResult;
  }
  float fAngle = 0.0f;
  for (int i = 0; i < iNumIterations; ++i) {
    NiPoint3 kDelta = kResult - aStartLocation;
    float fDeltaXY = kDelta.XYLength();
    float fDeltaZ = kDelta.z;
    if (fDeltaZ > 8192.0f || fDeltaXY < 1.0f || fDeltaXY > 8192.0f)
      break;
    fAngle = CombatUtilities_FindAngleOfProjectile(fDeltaXY, fDeltaZ, afProjectileSpeed, afProjectileGravity, abHighArc);
    float fTime = fDeltaXY / (cosf(fAngle) * afProjectileSpeed);
    kResult = aTargetLocation + aTargetVelocity * fTime;
  }
  float fDeltaXY = (kResult - aStartLocation).XYLength();
  kResult.z = aStartLocation.z + fDeltaXY * tanf(fAngle);
  return kResult;
}
}   // namespace f4m_1410af320
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
