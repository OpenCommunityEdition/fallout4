#include <xmmintrin.h>
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/havok/bgsmotoraction.local.h"

namespace BGSMotorAction {

void Action::SetVelForce(const hkVector4f &arVelForce) {
    VelForce = arVelForce;
}

void Action::SetOn(bool abOn) {
    bOn = abOn;
}

void Action::SetAttached(bool abAttached) {
    bAttached = abAttached;
}

bool Action::QAttached() const {
    return bAttached;
}

void FanMotor::SetTarget(const BSFixedString &arTarget) {
    Target = arTarget;
}

const hkVector4f &FanMotor::QVelForce() const {
    return VelForce;
}

bool FanMotor::QOn() const {
    return bOn;
}

unsigned int FanMotor::GetType() const {
    return 1;
}

}  // namespace BGSMotorAction
