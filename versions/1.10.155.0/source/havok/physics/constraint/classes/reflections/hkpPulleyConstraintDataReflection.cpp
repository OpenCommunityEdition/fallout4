#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/pulley/hkppulleyconstraintdata.h"

extern hkClass hkpPulleyConstraintDataAtomsClass;
extern hkClass hkpPulleyConstraintDataClass;

const hkClass &hkpPulleyConstraintData::Atoms::staticClass() {
    return hkpPulleyConstraintDataAtomsClass;
}

const hkClass &hkpPulleyConstraintData::staticClass() {
    return hkpPulleyConstraintDataClass;
}
