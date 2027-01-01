#include <math.h>
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkicharorientationcontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"

extern const float fBS2HkScaleSC;
namespace { extern SettingT<INISettingCollection> fStepHeightModifier; }

bool bhkCharacterControllerShapeManager::CapsuleKey::operator==(const bhkCharacterControllerShapeManager::CapsuleKey &other) {
    return VertA.x == other.VertA.x && VertA.y == other.VertA.y && VertA.z == other.VertA.z && VertB.x == other.VertB.x &&
        VertB.y == other.VertB.y && VertB.z == other.VertB.z && fRadius == other.fRadius;
}

DamageImpactData &DamageImpactData::operator=(const DamageImpactData &arSource) {
    if (this != &arSource) {
        spColObj = arSource.spColObj;
        kLocation = arSource.kLocation;
        kNormal = arSource.kNormal;
        kVelocity = arSource.kVelocity;
    }
    return *this;
}

SettingT<INISettingCollection> bhkCharacterController::fCharControllerWarpDistSqr("fCharControllerWarpDistSqr:HAVOK", 6000000.0f);

bhkICharOrientationController::~bhkICharOrientationController() {}

void bhkICharOrientationController::UpdateSupportedImpl(bool &arValue) {}

void bhkICharOrientationController::SetWorldImpl(bhkWorld *apWorld) {}

void bhkICharOrientationController::UpdateNoSimImpl() {}

void bhkICharOrientationController::EnableNoSimImpl(bool abValue) {}

void bhkCharacterState::update(hknpCharacterContext &arHknpCharacterContext, const hknpCharacterInput &arHknpCharacterInput,
                               hknpCharacterOutput &arHknpCharacterOutput) {}

void bhkCharacterState::change(hknpCharacterContext &arHknpCharacterContext, const hknpCharacterInput &arHknpCharacterInput,
                               hknpCharacterOutput &arHknpCharacterOutput) {}

namespace {

bhkNPCollisionObject *FindCharacterWorldObjFunctor::QBumper() const {
    return spBumper;
}

SettingT<INISettingCollection> bAllowCharacterBumper("bAllowCharacterBumper:HAVOK", true);

}  // namespace

int hknpBSMoveLimitModifier::getEnabledFunctions() {
    return 2;
}

SettingT<INISettingCollection> bhkCharacterController::bUseCharacterRBS("bUseCharacterRB:HAVOK", true);

void bhkCharacterController::SetRadius(float afValue) {}

float bhkCharacterController::GetRadius() const {
    float fRadius2 = fRadius;
    if (spShapes[0] && spShapes[0]->getType() == hknpShapeType::CAPSULE)
        return spShapes[0]->m_convexRadius;
    return fRadius2;
}

void bhkCharacterController::ChangeSize(float afValue) {}

void bhkCharacterController::SetRotationModifier(float afRotationMod, float afTime) {
    if (fabsf(afRotationMod) > fabsf(fRotMod)) {
        fRotMod = afRotationMod;
        fRotModTime = afTime;
    }
}

void bhkCharacterController::DisableLODDistanceCheck() {
    fLODDistance = -1.0f;
}

void bhkCharacterController::SetSupportBody(bhkNPCollisionObject *apSupportBody) {
    spSupportBody = apSupportBody;
}

bhkNPCollisionObject *bhkCharacterController::GetSupportBody() const {
    return spSupportBody;
}

void bhkCharacterController::SetBumpedBody(bhkNPCollisionObject *apBumpedBody) {
    spBumpedBody = apBumpedBody;
}

bhkNPCollisionObject *bhkCharacterController::GetBumpedBody() const {
    return spBumpedBody;
}

void bhkCharacterController::SetBumpedCharacterController(bhkNPCollisionObject *apCollisionObj) {
    spBumpedCharCollisionObject = apCollisionObj;
}

void bhkCharacterController::SetNiObject(NiAVObject *apObject) {
    SetSceneGraphObject(apObject);
}

bhkCharacterController *bhkCharacterController::GetCharController(const hknpBSWorld *apWorld, const hknpBodyId &arBodyId) {
    return static_cast<bhkCharacterController *>(FindBSReference(1001, apWorld, arBodyId));
}

namespace {

SettingT<INISettingCollection> fGoodPosCheckDepthS("fGoodPosCheckDepth:HAVOK", 0.1f);
SettingT<INISettingCollection> fGoodPosCastCheckDepthS("fGoodPosCastCheckDepth:HAVOK", 0.1f);

}  // namespace

void *bhkCharacterController::GetBSReference(unsigned int aiKey) const {
    const hknpBSWorld *pHknpBSWorld = GetWorldImpl() ? GetWorldImpl()->GetNPWorld() : 0;
    hknpBodyId kBodyIdImpl = GetBodyIdImpl();
    if (pHknpBSWorld)
        return FindBSReference(aiKey, pHknpBSWorld, kBodyIdImpl);
    return 0;
}

void bhkCharacterController::SetPosition(const NiPoint3 &arPos) {
    hkVector4f kVector4f;
    kVector4f.m_quad.m128_f32[0] = fBS2HkScaleSC * arPos.x;
    kVector4f.m_quad.m128_f32[1] = fBS2HkScaleSC * arPos.y;
    kVector4f.m_quad.m128_f32[2] = fBS2HkScaleSC * arPos.z;
    kVector4f.m_quad.m128_f32[3] = 0.0f;
    SetPositionImpl(kVector4f, true, true);
}

void bhkCharacterController::SetPosition(const hkVector4f &arPosC, bool abApplyCenterOffset, bool abForceWarp) {
    SetPositionImpl(arPosC, abApplyCenterOffset, abForceWarp);
}

void bhkCharacterController::SetTransform(const hkTransformf &arTransformC) {
    SetTransformImpl(arTransformC);
}

void bhkCharacterController::ClearPreviousStepCachedData() {
    spBumpedBody = 0;
    spBumpedCharCollisionObject = 0;
    spSupportBody = 0;
    ClearPreviousStepCachedDataImpl();
}

void bhkCharacterController::HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>,
                                                          BSTArrayHeapAllocator> *apDeferredReleaseColObjs) {
    if (apDeferredReleaseColObjs) {
        if (spSupportBody)
            apDeferredReleaseColObjs->Add(spSupportBody);
        if (spBumpedBody)
            apDeferredReleaseColObjs->Add(spBumpedBody);
        if (spBumpedCharCollisionObject)
            apDeferredReleaseColObjs->Add(spBumpedCharCollisionObject);
    }
}

namespace {

SettingT<INISettingCollection> fStepHeightModifier("fStepHeightModifier:HAVOK", 0.5f);

}  // namespace

void bhkCharacterController::EnableStepHeightMod() {
    float fFloat = fStepHeightModifier.Float();
    StepHeightModTimer = 4.0f;
    StepHeightMod = fFloat;
}

void bhkCharacterController::ReleaseCachedCollisionObjects() {
    ClearPreviousStepCachedData();
    ClearCollectorDataImpl();
}

void bhkCharacterController::ClearCollectorData() {
    ClearCollectorDataImpl();
}
