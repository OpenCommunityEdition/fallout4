#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"

extern hkClass hkpRagdollConstraintDataAtomsClass;
extern hkClass hkpRagdollConstraintDataClass;

const hkClass &hkpRagdollConstraintData::Atoms::staticClass() {
    return hkpRagdollConstraintDataAtomsClass;
}

const hkClass &hkpRagdollConstraintData::staticClass() {
    return hkpRagdollConstraintDataClass;
}
