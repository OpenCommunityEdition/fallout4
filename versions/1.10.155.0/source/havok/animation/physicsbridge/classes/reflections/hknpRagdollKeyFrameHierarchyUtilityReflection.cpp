#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf530
// finishLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData   hknpragdollkeyframehierarchyutilityreflection.cpp:268
namespace f4m_141ddf540 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData_f() {
}
}   // namespace f4m_141ddf540

// @f4 0x141ddf540
// cleanupLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData   hknpragdollkeyframehierarchyutilityreflection.cpp:274
namespace f4m_141ddf550 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpRagdollKeyFrameHierarchyUtilityControlData_f() {
}
}   // namespace f4m_141ddf550

// @f4 0x141ddf550
// hknpRagdollKeyFrameHierarchyUtility::ControlData::ControlData   hknpragdollkeyframehierarchyutility.h:147
namespace f4m_141ddf560 {
// src: PC_PDB_2019 0x141ddf560  
struct hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor
{
    hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor();
};

hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor::hknpRagdollKeyFrameHierarchyUtility_ControlData_ctor()
{
}
}   // namespace f4m_141ddf560

// @f4 0x141ddf560
// hknpRagdollKeyFrameHierarchyUtility::ControlData::operator new   hknpragdollkeyframehierarchyutility.h:41
namespace f4m_141ddf570 {
// src: PC_PDB_2019 0x141ddf570  static void* hknpRagdollKeyFrameHierarchyUtility::ControlData::operator new(unsigned __int64, void* p)
void* hknpRagdollKeyFrameHierarchyUtility_ControlData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141ddf570

// @f4 0x142af9540
// `dynamic initializer for 'hknpRagdollKeyFrameHierarchyUtilityControlDataClass''   hknpragdollkeyframehierarchyutilityreflection.cpp:258
namespace f4m_142af9550 {
extern unsigned char hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members[];
extern const char hknpRagdollKeyFrameHierarchyUtilityControlData_Default[];
extern unsigned char hknpRagdollKeyFrameHierarchyUtilityControlDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hknpRagdollKeyFrameHierarchyUtilityControlDataClass()
{
    hkClass_ctor(hknpRagdollKeyFrameHierarchyUtilityControlDataClass_f, "hknpRagdollKeyFrameHierarchyUtilityControlData", 0, 48, 0, 0, 0, 0, hknpRagdollKeyFrameHierarchyUtility_ControlDataClass_Members, 12, hknpRagdollKeyFrameHierarchyUtilityControlData_Default, 0, 0, 0);
}
}   // namespace f4m_142af9550
