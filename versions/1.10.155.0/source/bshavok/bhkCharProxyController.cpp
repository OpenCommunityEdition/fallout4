#include <xmmintrin.h>
#include "bscore/bsassert.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

#undef BS_FILE
#define BS_FILE "bhkCharProxyController.cpp"

namespace {

BSTSmallArray<bhkCharProxyController *, 20> ProxyControllerA;
BSSpinLock ProxyControllerALock;

}  // namespace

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

hknpBodyId bhkCharProxyController::GetBodyIdImpl() const {
    BSASSERT(1024, uiSystemBodyIdx != 0xFFFFFFFF, "Invalid body index");
    return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID);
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

void bhkCharProxyController::SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent> &arSink, bool abReceiveEvent) {
    if (abReceiveEvent)
        BSTEventSource<bhkNonSupportContactEvent>::RegisterSink(&arSink);
    else
        BSTEventSource<bhkNonSupportContactEvent>::UnregisterSink(&arSink);
}

void bhkCharProxyController::ApplyMoveImmediately() {
    BeforeWholePhysicsUpdate(0);
}

void bhkCharProxyController::SyncProxy() {
    Proxy.Gethk()->setWorld(AccessWorld());
    Proxy.Gethk()->setBodyId(GetBodyId());
    Proxy.Gethk()->syncBody();
}

void bhkCharProxyController::ClearOverlappingTriggers() {
    if (Proxy.Gethk())
        Proxy.Gethk()->clearOverlappingTriggers();
}

void bhkCharProxyController::ClearCollectorDataImpl() {
    Proxy.ClearCollectorCollisionData();
}
