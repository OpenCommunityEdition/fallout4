#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"

extern hkClass hkpBridgeConstraintAtomClass;
extern hkClass hkpBridgeAtomsClass;

const hkClass &hkpBridgeAtoms::staticClass() {
    return hkpBridgeAtomsClass;
}

const hkClass &hkpBridgeConstraintAtom::staticClass() {
    return hkpBridgeConstraintAtomClass;
}
