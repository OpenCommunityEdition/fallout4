#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"

extern hkClass hknpBridgeConstraintAtomClass;
extern hkClass hknpMalleableConstraintDataClass;

const hkClass &hknpBridgeConstraintAtom::staticClass() {
    return hknpBridgeConstraintAtomClass;
}

const hkClass &hknpMalleableConstraintData::staticClass() {
    return hknpMalleableConstraintDataClass;
}
