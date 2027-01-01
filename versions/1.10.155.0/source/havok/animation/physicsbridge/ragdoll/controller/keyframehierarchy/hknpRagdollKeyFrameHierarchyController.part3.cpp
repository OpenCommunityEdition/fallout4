#include "f4_common.h"


// @f4 0x141a76a70
// hknpRagdollKeyFrameHierarchyController::driveToPose   hknpragdollkeyframehierarchycontroller.cpp:104
namespace f4m_141a76a80 {
extern void hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpRagdollKeyFrameHierarchyController_driveToPose(int64_t argument1)
{
  if (((0.0 < *(float *)(argument1 + 0x18)) &&
      (*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 0x18) != 0)) &&
     (0.0 < *(float *)(argument1 + 0x60))) {
    *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument1 + 0x20);
    *(uint64_t *)(argument1 + 0x70) = *(uint64_t *)(argument1 + 0x30);
    hknpRagdollKeyFrameHierarchyUtility_applyKeyFrame((uint64_t)(argument1 + 0x80), (uint64_t)(argument1 + 0x50), (uint64_t)(*(uint64_t *)(argument1 + 0x40)), (uint64_t)(*(uint64_t *)(argument1 + 0xd0)));
    return;
  }
  return;
}
}   // namespace f4m_141a76a80
