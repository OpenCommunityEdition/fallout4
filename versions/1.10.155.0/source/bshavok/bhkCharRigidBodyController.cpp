#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "bshavok/bhkcharrigidbodycontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

bhkCharRigidBodyControllerCinfo::bhkCharRigidBodyControllerCinfo() : bhkCharacterControllerCinfo(true, true) {}

bhkCharRigidBodyControllerCinfo::~bhkCharRigidBodyControllerCinfo() {}

float bhkCharRigidBodyControllerCinfo::GetKeepDistanceImpl() const {
    return 0.0f;
}

float bhkCharRigidBodyControllerCinfo::GetContactAngleSensitivityImpl() const {
    return 0.0f;
}

void bhkCharRigidBodyControllerCinfo::SetContactAngleSensitivityImpl(float afValue) {}

void bhkCharRigidBodyControllerCinfo::SetPositionImpl(const hkVector4f &arPosC) {
    RBInfo.m_position = arPosC;
}

void bhkCharRigidBodyControllerCinfo::SetOrientationImpl(const hkQuaternionf &arOrientationC) {
    RBInfo.m_orientation = arOrientationC;
}

float bhkCharRigidBodyControllerCinfo::GetStepHeightMultiplier() const {
    return 1.0f;
}

float bhkCharRigidBodyController::GetKeepDistanceImpl() const {
    return 0.0f;
}

namespace {

SettingT<INISettingCollection> bUseCharRBExtrapolation("bUseCharRBExtrapolation:HAVOK", true);

}  // namespace

bool bhkCharRigidBodyController::IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>,
                                                   BSTArrayHeapAllocator> *apDeferredReleaseColObjs) {
    SetLinearVelocityImpl(OutVelocity);
    return false;
}

void bhkCharRigidBodyController::FinishMoveImpl(const MoveData &arMoveData) {
    bhkWorld *pWorldImpl = GetWorldImpl();
    if (pWorldImpl)
        pWorldImpl->RegisterCharacterForNextUpdate(*this);
}

hknpBodyId bhkCharRigidBodyController::GetBodyIdImpl() const {
    return bhkNPCollisionObject::GetBodyId();
}

const hknpBody *bhkCharRigidBodyController::GetBodyImpl() const {
    return bhkNPCollisionObject::GetBody();
}

void bhkCharRigidBodyController::CheckSupportImpl() {
    iFlags &= ~ANIM_TARGETED;
    CharRigidBody.Gethk()->checkSupport(StepInfo, SurfaceInfo);
    hkSupportNorm = SurfaceInfo.m_surfaceNormal;
}

float bhkCharRigidBodyController::GetVDBAlpha() const {
    return 0.75f;
}

void bhkCharRigidBodyController::UpdateWorldData(NiUpdateData &arUpdateData) {}

void bhkCharRigidBodyController::ClearPreviousStepCachedDataImpl() {}

bool bhkCharRigidBodyController::AddPhysicsStepSubscriptionsImpl() {
    if (!CharRigidBody.Gethk()->getSubscribedToWorld()) {
        CharRigidBody.Gethk()->addWorldSubscriptions();
        return true;
    }
    return false;
}

bool bhkCharRigidBodyController::RemovePhysicsStepSubscriptionsImpl() {
    if (CharRigidBody.Gethk()->getSubscribedToWorld()) {
        CharRigidBody.Gethk()->removeWorldSubscriptions();
        return true;
    }
    return false;
}

void bhkCharRigidBodyController::ApplyMoveImmediately() {}

void bhkCharRigidBodyController::ClearCollectorDataImpl() {
    PointCollector.ClearCollisionData();
}
