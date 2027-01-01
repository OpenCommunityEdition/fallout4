#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"

extern hkClass hkpPointToPathConstraintDataClass;

const hkClass &hkpPointToPathConstraintData::staticClass() {
    return hkpPointToPathConstraintDataClass;
}
