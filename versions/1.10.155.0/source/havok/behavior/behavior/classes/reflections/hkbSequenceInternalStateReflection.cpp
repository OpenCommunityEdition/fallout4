#include "havok/behavior/behavior/sequence/hkbsequenceinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbSequenceInternalStateClass;

const hkClass &hkbSequenceInternalState::staticClass() {
    return hkbSequenceInternalStateClass;
}
