#include <xmmintrin.h>
#include "bshavok/bhkcharproxycontroller.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

bhkCharProxyControllerCinfo::~bhkCharProxyControllerCinfo() {}

float bhkCharProxyControllerCinfo::GetKeepDistanceImpl() const {
    return ProxyInfo.m_keepDistance;
}

float bhkCharProxyControllerCinfo::GetContactAngleSensitivityImpl() const {
    return ProxyInfo.m_contactAngleSensitivity;
}

void bhkCharProxyControllerCinfo::SetContactAngleSensitivityImpl(float afAngleSensitivity) {
    ProxyInfo.m_contactAngleSensitivity = afAngleSensitivity;
}

void bhkCharProxyControllerCinfo::SetPositionImpl(const hkVector4f &arPosC) {
    ProxyInfo.m_position = arPosC;
}

void bhkCharProxyControllerCinfo::SetOrientationImpl(const hkQuaternionf &arOrientationC) {
    ProxyInfo.m_orientation = arOrientationC;
}

float bhkCharProxyControllerCinfo::GetStepHeightMultiplier() const {
    return 1.0f;
}

void bhkCharProxyController::objectInteractionCallback(hknpCharacterProxy *apHknpCharacterProxy,
                                                       const hknpCharacterObjectInteractionEvent &arHknpCharacterObjectInteractionEvent,
                                                       hknpCharacterObjectInteractionResult &arHknpCharacterObjectInteractionResult) {
    HandleBumpedObject(arHknpCharacterObjectInteractionEvent, arHknpCharacterObjectInteractionResult);
}

float bhkCharProxyController::GetVDBAlpha() const {
    return 0.75f;
}

void bhkCharProxyController::RotateImpl(const hkTransformf &arTransformf, bool abValue) {
    SetTransform(arTransformf);
}
