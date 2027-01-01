#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"

extern hkClass hkpPrismaticConstraintDataAtomsClass;
extern hkClass hkpPrismaticConstraintDataClass;

const hkClass &hkpPrismaticConstraintData::Atoms::staticClass() {
    return hkpPrismaticConstraintDataAtomsClass;
}

const hkClass &hkpPrismaticConstraintData::staticClass() {
    return hkpPrismaticConstraintDataClass;
}
