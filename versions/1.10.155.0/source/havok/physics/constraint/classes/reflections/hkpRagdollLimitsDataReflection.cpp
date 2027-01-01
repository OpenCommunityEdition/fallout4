#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"

extern hkClass hkpRagdollLimitsDataAtomsClass;
extern hkClass hkpRagdollLimitsDataClass;

const hkClass &hkpRagdollLimitsData::Atoms::staticClass() {
    return hkpRagdollLimitsDataAtomsClass;
}

const hkClass &hkpRagdollLimitsData::staticClass() {
    return hkpRagdollLimitsDataClass;
}
