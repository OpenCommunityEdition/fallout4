#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/havok/bgsconveyorbelt.local.h"

static BSFixedString ConveyorBeltsNodeNameSC;

namespace BGSConveyorBelt {

const hkVector4f &ConveyorBelt::QLinVelLS() const {
    return LinVelLS;
}

bool ConveyorBelt::QOn() const {
    return On;
}

bool ContainsConveyorBelt(NiAVObject &ar3d) {
    return BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC) ? true : false;
}

}  // namespace BGSConveyorBelt
