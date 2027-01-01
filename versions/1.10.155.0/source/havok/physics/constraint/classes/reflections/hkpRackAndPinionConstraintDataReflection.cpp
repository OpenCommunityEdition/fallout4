#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h"

extern hkClass hkpRackAndPinionConstraintDataAtomsClass;
extern hkClass hkpRackAndPinionConstraintDataClass;

const hkClass &hkpRackAndPinionConstraintData::Atoms::staticClass() {
    return hkpRackAndPinionConstraintDataAtomsClass;
}

const hkClass &hkpRackAndPinionConstraintData::staticClass() {
    return hkpRackAndPinionConstraintDataClass;
}
