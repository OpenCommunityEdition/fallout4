#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"

extern hkClass hkpBallAndSocketConstraintDataAtomsClass;
extern hkClass hkpBallAndSocketConstraintDataClass;

const hkClass &hkpBallAndSocketConstraintData::Atoms::staticClass() {
    return hkpBallAndSocketConstraintDataAtomsClass;
}

const hkClass &hkpBallAndSocketConstraintData::staticClass() {
    return hkpBallAndSocketConstraintDataClass;
}
