#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbClientCharacterStateClass;

const hkClass &hkbClientCharacterState::staticClass() {
    return hkbClientCharacterStateClass;
}
