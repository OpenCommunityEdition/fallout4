#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/havok/bgsconveyorbelt.local.h"

namespace BGSConveyorBelt {

const hkVector4f &ConveyorBelt::QLinVelLS() const {
    return LinVelLS;
}

bool ConveyorBelt::QOn() const {
    return On;
}

}  // namespace BGSConveyorBelt
