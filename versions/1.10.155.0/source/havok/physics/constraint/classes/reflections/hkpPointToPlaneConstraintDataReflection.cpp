#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/data/pointtoplane/hkppointtoplaneconstraintdata.h"

extern hkClass hkpPointToPlaneConstraintDataAtomsClass;
extern hkClass hkpPointToPlaneConstraintDataClass;

const hkClass &hkpPointToPlaneConstraintData::Atoms::staticClass() {
    return hkpPointToPlaneConstraintDataAtomsClass;
}

const hkClass &hkpPointToPlaneConstraintData::staticClass() {
    return hkpPointToPlaneConstraintDataClass;
}
