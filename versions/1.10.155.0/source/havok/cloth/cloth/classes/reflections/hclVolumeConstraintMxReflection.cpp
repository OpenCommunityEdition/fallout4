#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraintmx.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclVolumeConstraintMxClass;
extern hkClass hclVolumeConstraintMxFrameBatchDataClass;
extern hkClass hclVolumeConstraintMxFrameSingleDataClass;
extern hkClass hclVolumeConstraintMxApplyBatchDataClass;
extern hkClass hclVolumeConstraintMxApplySingleDataClass;

const hkClass &hclVolumeConstraintMx::FrameBatchData::staticClass() {
    return hclVolumeConstraintMxFrameBatchDataClass;
}

const hkClass &hclVolumeConstraintMx::FrameSingleData::staticClass() {
    return hclVolumeConstraintMxFrameSingleDataClass;
}

const hkClass &hclVolumeConstraintMx::ApplyBatchData::staticClass() {
    return hclVolumeConstraintMxApplyBatchDataClass;
}

const hkClass &hclVolumeConstraintMx::ApplySingleData::staticClass() {
    return hclVolumeConstraintMxApplySingleDataClass;
}

const hkClass &hclVolumeConstraintMx::staticClass() {
    return hclVolumeConstraintMxClass;
}
