#include <xmmintrin.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "bshavok/bhkcharrigidbodycontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

#undef BS_FILE
#define BS_FILE "bhkCharRigidBodyController.cpp"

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

void bhkCharRigidBodyController::SetLinearVelocityImpl(const hkVector4f &arLinVelC) {
    if (GetWorld())
        CharRigidBody.SetLinearVelocity(arLinVelC,
            StepInfo.m_deltaTime.val() > 0.0f ? StepInfo.m_deltaTime.val() : bhkWorld::fInitialStepTimeSC);
}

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

void bhkCharRigidBodyController::GetTransformImpl(hkTransformf &arTransform) const {
    arTransform = const_cast<bhkCharRigidBodyController *>(this)->GetBody()->getTransform();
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

void bhkCharRigidBodyController::SyncCharRB() {
    CharRigidBody.Gethk()->setWorld(AccessWorld());
    hknpBodyId kLocal = GetBodyId();
    CharRigidBody.Gethk()->setBodyId(kLocal);
}

namespace {

void RBContactPointToCollisionResult(const hknpCharacterRigidBody::ContactPointInfo &arContactPoint, const hknpBodyId aCharBodyId, hknpCollisionResult &arCollisionResult) {
    arCollisionResult.m_position = arContactPoint.m_contactPoint.getPosition();
    arCollisionResult.m_normal = arContactPoint.m_contactPoint.getNormal();
    arCollisionResult.m_fraction = arContactPoint.m_contactPoint.getDistance();
    arCollisionResult.m_queryBodyInfo.m_bodyId = aCharBodyId;
    arCollisionResult.m_queryBodyInfo.m_shapeKey = arContactPoint.m_characterShapeKey;
    arCollisionResult.m_hitBodyInfo.m_bodyId = arContactPoint.m_otherBodyId;
    arCollisionResult.m_hitBodyInfo.m_shapeKey = arContactPoint.m_otherBodyShapeKey;
    arCollisionResult.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
}

}  // namespace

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

void bhkCharRigidBodyController::ApplyMoveImmediately() {
    BSASSERT(1142, false, "Should never be called.");
}

void bhkCharRigidBodyController::ClearCollectorDataImpl() {
    PointCollector.ClearCollisionData();
}
