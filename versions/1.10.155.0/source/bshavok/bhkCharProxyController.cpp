#include <xmmintrin.h>
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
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

void bhkCharProxyController::FinishMoveImpl(const MoveData &arMoveData) {
    if (arMoveData.bDeferMove) {
        bhkWorld *pWorldImpl = GetWorldImpl();
        if (pWorldImpl)
            pWorldImpl->RegisterCharacterForNextUpdate(*this);
    }
}

const hknpBody *bhkCharProxyController::GetBodyImpl() const {
    return bhkNPCollisionObject::GetBody();
}

void bhkCharProxyController::CheckSupportImpl() {
    iFlags &= ~ANIM_TARGETED;
    Proxy.CheckSupport(bhkCharacterController::DownVecSC, SurfaceInfo);
}

float bhkCharProxyController::GetVDBAlpha() const {
    return 0.75f;
}

void bhkCharProxyController::RotateImpl(const hkTransformf &arTransformf, bool abValue) {
    SetTransform(arTransformf);
}

float bhkCharProxyController::GetKeepDistanceImpl() const {
    return Proxy.Gethk()->getKeepDistance();
}

void bhkCharProxyController::ApplyMoveImmediately() {
    BeforeWholePhysicsUpdate(0);
}

void bhkCharProxyController::ClearOverlappingTriggers() {
    if (Proxy.Gethk())
        Proxy.Gethk()->clearOverlappingTriggers();
}

void bhkCharProxyController::ClearCollectorDataImpl() {
    Proxy.ClearCollectorCollisionData();
}
