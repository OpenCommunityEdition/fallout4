#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"

extern hkClass hkpStiffSpringConstraintDataAtomsClass;
extern hkClass hkpStiffSpringConstraintDataClass;

const hkClass &hkpStiffSpringConstraintData::Atoms::staticClass() {
    return hkpStiffSpringConstraintDataAtomsClass;
}

const hkClass &hkpStiffSpringConstraintData::staticClass() {
    return hkpStiffSpringConstraintDataClass;
}
