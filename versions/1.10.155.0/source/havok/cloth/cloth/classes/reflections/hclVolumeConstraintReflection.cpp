#include "havok/cloth/cloth/constraint/volume/hclvolumeconstraint.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclVolumeConstraintClass;
extern hkClass hclVolumeConstraintFrameDataClass;
extern hkClass hclVolumeConstraintApplyDataClass;

const hkClass &hclVolumeConstraint::FrameData::staticClass() {
    return hclVolumeConstraintFrameDataClass;
}

const hkClass &hclVolumeConstraint::ApplyData::staticClass() {
    return hclVolumeConstraintApplyDataClass;
}

const hkClass &hclVolumeConstraint::staticClass() {
    return hclVolumeConstraintClass;
}
