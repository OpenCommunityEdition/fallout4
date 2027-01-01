#include <math.h>
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkicharorientationcontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"
#ifdef BETAVERSION
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#endif

#undef BS_FILE
#define BS_FILE "bhkCharacterController.cpp"
extern const float fBS2HkScaleSC;
namespace { extern SettingT<INISettingCollection> fStepHeightModifier; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

bool bhkCharacterControllerShapeManager::ConvexKey::operator==(const ConvexKey &other) {
    return Top == other.Top && Bottom == other.Bottom && fRadius == other.fRadius && fStepHeight == other.fStepHeight && bShrinkConvex == other.bShrinkConvex;
}

bool bhkCharacterControllerShapeManager::CapsuleKey::operator==(const bhkCharacterControllerShapeManager::CapsuleKey &other) {
    return VertA.x == other.VertA.x && VertA.y == other.VertA.y && VertA.z == other.VertA.z && VertB.x == other.VertB.x &&
        VertB.y == other.VertB.y && VertB.z == other.VertB.z && fRadius == other.fRadius;
}

namespace {

const float fCheckDistanceSC = fBS2HkScaleSC * 32.0f;

}  // namespace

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

void bhkCharacterControllerCinfo::SetManager(hknpCharacterStateManager *apManager) {
    spManager = apManager;
}

void bhkCharacterControllerCinfo::ReleaseDefaultManager() {
    AutoMemContext memContext(MC_HAVOK_CONSTRAINT, true, __FILE__, __LINE__);
    if (pDefaultManager)
        pDefaultManager->removeReference();
}

namespace {

bhkNPCollisionObject *FindCharacterWorldObjFunctor::QBumper() const {
    return spBumper;
}

#ifdef BETAVERSION
bool FindCharacterWorldObjFunctor::QMultipleBumpers() const {
    return bMultipleBumpers;
}

bool FindCharacterWorldObjFunctor::QNonCapsuleBumperFound() const {
    return bNonCapsuleBumperFound;
}
#endif

SettingT<INISettingCollection> bAllowCharacterBumper("bAllowCharacterBumper:HAVOK", true);

}  // namespace

int hknpBSMoveLimitModifier::getEnabledFunctions() {
    return 2;
}

SettingT<INISettingCollection> bhkCharacterController::bUseCharacterRBS("bUseCharacterRB:HAVOK", true);

void bhkCharacterControllerCinfo::ReleaseDefaultShape() {
    spDefaultConvexShape = 0;
}

bhkCharacterController::~bhkCharacterController() {
    AutoMemContext tempMemContext(MC_HAVOK_CONTROLLER, true, BS_FILE, 1326);
    ClearHurtfulHits();
    if (pOrientationCtrl->IsReleasable())
        delete pOrientationCtrl;
}

void bhkCharacterController::SetRadius(float afValue) {}

float bhkCharacterController::GetRadius() const {
    float fRadius2 = fRadius;
    if (spShapes[0] && spShapes[0]->getType() == hknpShapeType::CAPSULE)
        return spShapes[0]->m_convexRadius;
    return fRadius2;
}

void bhkCharacterController::ChangeSize(float afValue) {}

void bhkCharacterController::UpdateState() {
    if (eWantState == hknpCharacterState::HK_CHARACTER_MAX_STATE_ID)
        return;
    hknpCharacterState::hknpCharacterStateType eprevState = Context.getState();
    hknpCharacterState::hknpCharacterStateType edx = eWantState;
    Context.setState(edx);
    bhkCharacterStateChangeEvent kCharacterStateChangeEvent(eprevState, edx);
    BSTEventSource<bhkCharacterStateChangeEvent>::Notify(kCharacterStateChangeEvent);
    eWantState = hknpCharacterState::HK_CHARACTER_MAX_STATE_ID;
}

void bhkCharacterController::UpdateFalling() {
    fFallTime = StepInfo.m_deltaTime.val() + fFallTime;
}

void bhkCharacterController::SetRotationModifier(float afRotationMod, float afTime) {
    if (fabsf(afRotationMod) > fabsf(fRotMod)) {
        fRotMod = afRotationMod;
        fRotModTime = afTime;
    }
}

MOVE_RESULTS bhkCharacterController::MoveImmobile(MoveData &arData, bool abAllowFalling) {
    MOVE_RESULTS eValue = MOVE_OK;
    if (abAllowFalling && GetState() == hknpCharacterState::HK_CHARACTER_IN_AIR) {
        arData.Displacement = NiPoint3::ZERO;
        eValue = Move(arData);
    } else {
        SetLinearVelocity(*reinterpret_cast<const hkVector4f *>(&g_vectorfConstants[2]));
        ClearHurtfulHits();
    }
    return eValue;
}

namespace {

#ifdef BETAVERSION
void UpdateVDBControllerColor(const hkpWorldObject &arWorldObject, hknpCharacterState::hknpCharacterStateType aeHknpCharacterStateType,
                              bool abValue, bool abValue2, float afValue) {}
#endif

}  // namespace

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

bhkCharacterController *bhkCharacterController::GetBumpedCharacterController() const {
    return static_cast<bhkCharacterController *>(spBumpedCharCollisionObject.getPtr());
}

void bhkCharacterController::SetNiObject(NiAVObject *apObject) {
    SetSceneGraphObject(apObject);
}

bool bhkCharacterController::CheckLayerForGoodPos(COL_LAYER aeLayer, const bhkCharacterController::CheckGoodType &arCheckType) {
    bool bcheck = true;
    switch (aeLayer) {
    case L_CLUTTER:
    case L_WEAPON:
    case L_PROJECTILE:
    case L_SPELL:
    case L_PROPS:
    case L_WATER:
    case L_NONCOLLIDABLE:
    case L_PORTAL:
    case L_DEBRIS_SMALL:
    case L_DEBRIS_LARGE:
    case L_ACOUSTIC_SPACE:
    case L_SHELLCASING:
    case L_CLUTTER_LARGE:
    case L_AVOIDBOX:
    case L_COLLISIONBOX:
    case L_CAMERASPHERE:
    case L_DOORDETECTION:
    case L_CONEPROJECTILE:
    case L_CAMERA:
        bcheck = false;
        break;
    case L_TRIGGER:
    case L_TRAP:
    case L_CLOUDTRAP:
    case L_ACTORZONE:
    case L_PROJECTILEZONE:
    case L_GASTRAP:
        bcheck = arCheckType.bCheckDangerous;
        break;
    case L_BIPED:
    case L_CHARCONTROLLER:
    case L_DEADBIP:
    case L_BIPED_NO_CC:
        bcheck = arCheckType.bCheckActors;
        break;
    case L_GROUND:
        bcheck = arCheckType.bCheckGround;
        break;
    case L_STATIC:
    case L_ANIMSTATIC:
    case L_TRANSPARENT:
    case L_TREES:
    case L_TERRAIN:
    case L_TRANSPARENT_SMALL:
    case L_INVISIBLE_WALL:
    case L_TRANSPARENT_SMALL_ANIM:
    case L_STAIRHELPER:
        bcheck = arCheckType.bCheckEnvironment;
        break;
    }
    return bcheck;
}

bhkCharacterController *bhkCharacterController::GetCharController(const hknpBSWorld *apWorld, const hknpBodyId &arBodyId) {
    return static_cast<bhkCharacterController *>(FindBSReference(1001, apWorld, arBodyId));
}

void bhkCharacterController::SetSize(float afNewSize) {
    pOrientationCtrl->SetSize(*this, afNewSize);
}

namespace {

void GenerateLayerForCheckPos(unsigned __int64 &aruiLayer, const bhkCharacterController::CheckGoodType &arCheckType) {
    aruiLayer = 0;
    if (arCheckType.bCheckDangerous)
        aruiLayer |= 1ULL << L_TRIGGER | 1ULL << L_TRAP | 1ULL << L_CLOUDTRAP | 1ULL << L_ACTORZONE | 1ULL << L_PROJECTILEZONE | 1ULL << L_GASTRAP;

    if (arCheckType.bCheckActors)
        aruiLayer |= 1ULL << L_BIPED | 1ULL << L_CHARCONTROLLER | 1ULL << L_DEADBIP | 1ULL << L_BIPED_NO_CC;

    if (arCheckType.bCheckGround)
        aruiLayer |= 1ULL << L_GROUND;

    if (arCheckType.bCheckEnvironment) {
        aruiLayer |= 1ULL << L_STATIC | 1ULL << L_ANIMSTATIC | 1ULL << L_TRANSPARENT | 1ULL << L_TREES | 1ULL << L_TERRAIN | 1ULL << L_TRANSPARENT_SMALL | 1ULL << L_INVISIBLE_WALL |
                     1ULL << L_TRANSPARENT_SMALL_ANIM | 1ULL << L_STAIRHELPER;
    }
}

SettingT<INISettingCollection> fGoodPosCheckDepthS("fGoodPosCheckDepth:HAVOK", 0.1f);
SettingT<INISettingCollection> fGoodPosCastCheckDepthS("fGoodPosCastCheckDepth:HAVOK", 0.1f);

}  // namespace

void bhkCharacterController::SetOrientationController(bhkICharOrientationController &arNewController) {
    if (pOrientationCtrl && pOrientationCtrl->IsReleasable() && pOrientationCtrl != &arNewController)
        delete pOrientationCtrl;
    pOrientationCtrl = &arNewController;
}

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

bool bhkCharacterController::CalculatePitchAndRoll() {
    if ((fCalculatePitchTimer > 0.0f && bCalculatePitch) || IsFlagSet(2)) {
        if (IsFlagSet(0x6000000) || fPitchAngle != 0.0f || fRollAngle != 0.0f) {
            fPitchMult = BSMIN(fPitchMult, 1.0f);
            pOrientationCtrl->CalculatePitchAndRoll(*this);
            return true;
        }
    }
    return false;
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
