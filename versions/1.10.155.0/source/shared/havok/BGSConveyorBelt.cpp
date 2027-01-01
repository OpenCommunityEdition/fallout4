#include <xmmintrin.h>
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknplinearsurfacevelocity.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/havok/bgsconveyorbelt.local.h"

static BSFixedString ConveyorBeltsNodeNameSC;

namespace BGSConveyorBelt {

ConveyorBelt::ConveyorBelt(const BSFixedString &arTarget, const hkVector4f &arLinVelLS, bool aOn, bool aReverse) : Target(arTarget),
                           LinVelLS(arLinVelLS), On(aOn), Reverse(aReverse) {}

#ifdef BETAVERSION
const BSFixedString &ConveyorBelt::QTarget() const {
    return Target;
}
#endif

const hkVector4f &ConveyorBelt::QLinVelLS() const {
    return LinVelLS;
}

bool ConveyorBelt::QOn() const {
    return On;
}

unsigned int ConveyorBelt::GetType() const {
    return 2;
}

BSFixedString ConveyorBeltsNodeNameSC("ConveyorBeltsNode");
BSFixedString ConveyorBeltVelocityNodeNameSC("ConveyorBeltVelocityNode");

bool ContainsConveyorBelt(NiAVObject &ar3d) {
    return BSUtilities::GetObjectByName(&ar3d, ConveyorBeltsNodeNameSC) ? true : false;
}

}  // namespace BGSConveyorBelt
