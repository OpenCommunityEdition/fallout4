#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"

// @f4 0x141cca4d0
// BSOcclusionPlane::WithinFrustum   bsocclusionplane.cpp:266
namespace f4m_141cca4e0 {
class NiFrustumPlanes {
public:
  char pad000[0x70];
};


class BSOcclusionShape {
public:
  virtual ~BSOcclusionShape() throw();
  static bool TestQuadVisible(const NiFrustumPlanes &aViewPlanes, NiPoint3 *apQuadPoints, bool *apEdgeDisabled) throw();
  unsigned int m_uiRefCount;
  unsigned int pad_000c;
  NiPoint3 kCenter;
  float kCenterW;
  NiMatrix3 kRotation;
  int kCullResult;
  bool bDirtyVertices;
  char pad_0055[0xb];
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
  void UpdateVertices() throw();
  bool WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection) throw();
  float kHalfExtents[2];
  NiFrustumPlanes kCachedPlanes;
  NiPoint3 kCachedVertices[4];
  bool bDisabledPlanes[4];
  bool bTwoSided;
};

// src: PC_PDB_2019 0x141cca4e0
bool BSOcclusionPlane::WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection) throw() {
  UpdateVertices();
  NiPoint3 kpoints[4];
  memcpy_s(kpoints, sizeof(kpoints), kCachedVertices, sizeof(kpoints));
  bool bVisible = TestQuadVisible(aPlanes, kpoints, bDisabledPlanes);
  if (bVisible || !abViewHitPlane)
    return bVisible;
  NiPoint3 kDiff;
  kDiff.x = akViewIntersection.x - kCenter.x;
  kDiff.y = akViewIntersection.y - kCenter.y;
  kDiff.z = akViewIntersection.z - kCenter.z;
  NiPoint3 kAxis;
  kAxis.x = kRotation.m_pEntry[0].v.y;
  kAxis.y = kRotation.m_pEntry[1].v.y;
  kAxis.z = kRotation.m_pEntry[2].v.y;
  float fDotX = kAxis.Dot(kDiff);
  kAxis.x = kRotation.m_pEntry[0].v.z;
  kAxis.y = kRotation.m_pEntry[1].v.z;
  kAxis.z = kRotation.m_pEntry[2].v.z;
  if (fabsf(fDotX) <= kHalfExtents[0] && fabsf(kAxis.Dot(kDiff)) <= kHalfExtents[1])
    return true;
  return false;
}
}   // namespace f4m_141cca4e0

// @f4 0x141ccacb0
// BSOcclusionPlane::TestIntersection   bsocclusionplane.cpp:466
namespace f4m_141ccacc0 {
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};

class NiMatrix3 {
public:
  float m_pEntry[3][4];
};

class BSOcclusionShape {
public:
  virtual ~BSOcclusionShape();
  unsigned int m_uiRefCount;
  unsigned int pad_000c;
  NiPoint3 kCenter;
  float kCenterW;
  NiMatrix3 kRotation;
  int kCullResult;
  bool bDirtyVertices;
  char pad_0055[0xb];
};

class BSOcclusionPlane : public BSOcclusionShape {
public:
  float kHalfExtents[2];
  bool TestIntersection(const NiBound &aBound);
};

// src: PC_PDB_2019 0x141ccacc0
bool BSOcclusionPlane::TestIntersection(const NiBound &aBound) {
  NiPoint3 kDiff;
  kDiff.x = aBound.m_kCenter.x - kCenter.x;
  kDiff.y = aBound.m_kCenter.y - kCenter.y;
  kDiff.z = aBound.m_kCenter.z - kCenter.z;
  NiPoint3 kLocal;
  kLocal.x = kRotation.m_pEntry[0][0] * kDiff.x + kRotation.m_pEntry[0][1] * kDiff.y + kRotation.m_pEntry[0][2] * kDiff.z;
  kLocal.y = kRotation.m_pEntry[1][0] * kDiff.x + kRotation.m_pEntry[1][1] * kDiff.y + kRotation.m_pEntry[1][2] * kDiff.z;
  kLocal.z = kRotation.m_pEntry[2][0] * kDiff.x + kRotation.m_pEntry[2][1] * kDiff.y + kRotation.m_pEntry[2][2] * kDiff.z;
  float r = aBound.m_fRadius;
  NiPoint3 kExcess;
  kExcess.x = fabsf(kLocal.x) - r;
  kExcess.z = fabsf(kLocal.z) - r;
  kExcess.y = fabsf(kLocal.y) - r;
  if (kExcess.x > kHalfExtents[0] || kExcess.z > kHalfExtents[1] || kExcess.y > 0.0f)
    return false;
  float fScale = cosf(fabsf(kExcess.y) / r) * r;
  return fabsf(kLocal.x) - fScale <= kHalfExtents[0] && fabsf(kLocal.y) - fScale <= kHalfExtents[1];
}
}   // namespace f4m_141ccacc0
