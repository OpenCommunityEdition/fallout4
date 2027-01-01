#pragma once
#include "bshavok/bhkallocator.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsbound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

class BSTArrayHeapAllocator;
class INISettingCollection;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class bhkCharacterController;
class bhkCharacterControllerCinfo;
class bhkCharacterMoveFinishEvent;
class bhkCharacterState;
class bhkCharacterStateChangeEvent;
class bhkICharOrientationController;
class bhkNPCollisionObject;
class bhkNonSupportContactEvent;
class bhkWorld;
class hkAabb;
class hkContactPoint;
class hkQuaternionf;
class hkTransformf;
class hknpBSMoveLimitModifier;
class hknpBSWorld;
class hknpBody;
class hknpCharacterStateManager;
class hknpModifierSharedData;
class hknpMotion;
class hknpShape;
class hknpSimulationThreadContext;
struct DamageImpactData;
struct MoveData;
struct hknpBodyId;
struct hknpCdBody;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
struct hknpManifold;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

enum SHAPE_TYPES {
    ST_CAPSULE,
    ST_CUSTOM = 0,
    ST_CONVEX,
    ST_NUMTYPES,
    ST_INVALID = 2,
};

struct DamageImpactData {
    DamageImpactData(const DamageImpactData &arSource);
    DamageImpactData();
    DamageImpactData &operator=(const DamageImpactData &arSource);
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};

class hknpBSMoveLimitModifier : public hknpModifier, public BSTSingletonSDM<hknpBSMoveLimitModifier, BSTSingletonSDMOpStaticBuffer> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBSMoveLimitModifier);
    hknpCollisionFlags::Enum QCollisionFlag() const;
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
};

class bhkCharacterControllerCinfo {
public:
    virtual ~bhkCharacterControllerCinfo();
private:
    virtual void SetPositionImpl(const hkVector4f &) = 0;
    virtual void SetOrientationImpl(const hkQuaternionf &) = 0;
    virtual float GetKeepDistanceImpl() const = 0;
    virtual float GetContactAngleSensitivityImpl() const = 0;
    virtual void SetContactAngleSensitivityImpl(float) = 0;
    virtual float GetStepHeightMultiplier() const = 0;
public:
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex);
    void Init();
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const NiPoint3A &arPos);
    void SetOrientation(const NiQuaternion &arOrientation);
    void SetObject(NiAVObject *apObject);
    void SetCollisionBox(bool);
    bool QCollisionBox() const;
    void SetAcrobatics(float afValue);
    float QAcrobatics() const;
    void SetGravity(float);
    float QGravity() const;
    void SetStartState(hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState::hknpCharacterStateType GetStartState() const;
    void SetColFilter(COL_LAYER, int);
    void SetNiShape(NiAVObject *);
    NiAVObject *QNiShape() const;
    void SetShapeType(SHAPE_TYPES aeType);
    SHAPE_TYPES QShapeType() const;
    hknpCharacterStateManager *QManager() const;
    void SetManager(hknpCharacterStateManager *apManager);
    void SetStepHeight(float afHeight);
    float QStepHeight() const;
    float QScaledStepHeight() const;
    void SetScale(float afScale);
    float QScale() const;
    unsigned int QPriority() const;
    void SetPriority(unsigned int aiVal);
    static void ReleaseDefaultManager();
    CFilter QColFilter() const;
    bhkWorld *QWorld() const;
    bool QHasBumper() const;
    void SetWorld(bhkWorld *apWorld);
    void SetAllowCustomShapes(bool abAllow);
    void SetPitch(bool abValue);
    bool QPitch() const;
    void SetRoll(bool abValue);
    bool QRoll() const;
    bool QUseDefaultShape() const;
    void SetUseDefaultShape(bool);
    void SetKeepScaledCharacterStep(bool abKeepStepSame);
    bool QKeepScaledCharacterStep() const;
    void SetScaleCustomCharacterShape(bool aScaleCustomShape);
    bool QShrinkConvex() const;
    const NiAVObject *QAVObject() const;
    float GetKeepDistance() const;
    float GetContactAngleSensitivity() const;
    void SetContactAngleSensitivity(float afAngleSensitivity);
    bool IsFlagSet(unsigned int auiFlags) const;
    unsigned int GetFlag(unsigned int auiFlags) const;
    void MarkFlag(unsigned int auiFlags);
    void ClearFlag(unsigned int auiFlags);
    void SetFlag(unsigned int auiFlags, bool abMark);
    float QCenter() const;
    float QHeight() const;
    float QRadius() const;
    float QDestRadius() const;
    float QActorHeight() const;
    const hkVector4f &QRotCenter() const;
    hknpShape *QShapes(SHAPE_TYPES aeType) const;
    void SetCalculateRotationCenter(bool abTF);
    bool QCalculateRotationCenter() const;
    bool QImmobile() const;
    void SetImmobile(bool abValue);
    static void ReleaseDefaultShape();
private:
    static hknpCharacterStateManager *pDefaultManager;
    static hkRefPtr<hknpShape> spDefaultConvexShape;
    NiAVObject *pObject;
    CFilter iColFilter;
    bhkWorld *pWorld;
    float fAcrobatics;
    float fGravity;
    hknpCharacterState::hknpCharacterStateType eStartState;
    NiPointer<NiAVObject> spNiShape;
    hkRefPtr<hknpCharacterStateManager> spManager;
    float fStepHeight;
    float fScale;
    SHAPE_TYPES eShapeType;
    unsigned int iPriority;
    float fCenter;
    float fHeight;
    float fRadius;
    float fDestRadius;
    float fActorHeight;
    unsigned int uiFlags;
    hkVector4f RotCenter;
    hkRefPtr<hknpShape> spShapes[2];
    bool bInit;
    bool bCollisionBox;
    bool bUseDefaultShape;
    bool bHasBumper;
    bool bKeepScaledCharacterStep;
    bool bAllowCustomControllerShapes;
    bool bShrinkConvex;
    bool bCalculateRotationCenter;
    bool bImmobile;
    bool ScaleCustomShape;
};

enum MOVE_RESULTS {
    MOVE_OK,
    MOVE_ERROR,
    MOVE_DEFERRED,
};

struct MoveData {
    MoveData();
    MoveData(float afTime, const NiPoint3 &arAngle, const NiPoint3 &arDisplacement, float afCurrMoveSpeed, bool abVisible, bool abDeferMove);
    NiPoint3A Angle;
    NiPoint3A Displacement;
    float fTime;
    float fCurrMoveSpeed;
    bool bVisible;
    bool bDeferMove;
    bool ForceAllowZTranslation;
};

class bhkCharacterMoveFinishEvent {
    bhkCharacterMoveFinishEvent(const bhkCharacterMoveFinishEvent &arPosNiC);
public:
    bhkCharacterMoveFinishEvent(const NiPoint3 &arPosNiC);
    const NiPoint3 &QPos() const;
private:
    bhkCharacterMoveFinishEvent &operator=(const bhkCharacterMoveFinishEvent &);
    const NiPoint3 PosNiC;
};

class bhkNonSupportContactEvent {
    bhkNonSupportContactEvent(const bhkNonSupportContactEvent &);
public:
    bhkNonSupportContactEvent(const hkVector4f &arContactPoint, const hknpBodyId &arOtherBodyId, const hknpBSWorld *apWorld);
    const hkVector4f &QContactPoint() const;
    const hknpBodyId &QObstacleId() const;
    const hknpBSWorld *QWorld() const;
private:
    bhkNonSupportContactEvent &operator=(const bhkNonSupportContactEvent &);
    hkVector4f m_contactPoint;
    hknpBodyId m_obstacleId;
    const hknpBSWorld *m_pWorld;
};

class bhkCharacterStateChangeEvent {
    bhkCharacterStateChangeEvent(const bhkCharacterStateChangeEvent &);
public:
    bhkCharacterStateChangeEvent(hknpCharacterState::hknpCharacterStateType aeFromState, hknpCharacterState::hknpCharacterStateType aeToState);
    hknpCharacterState::hknpCharacterStateType QTo() const;
    hknpCharacterState::hknpCharacterStateType QFrom() const;
private:
    bhkCharacterStateChangeEvent &operator=(const bhkCharacterStateChangeEvent &);
    hknpCharacterState::hknpCharacterStateType eFromState;
    hknpCharacterState::hknpCharacterStateType eToState;
};

class bhkCharacterController : public bhkNPCollisionObjectUnlinked, public BSTEventSource<bhkCharacterMoveFinishEvent>, public BSTEventSource<bhkNonSupportContactEvent>, public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
    enum CHARACTER_SIZE {
        CS_NORMAL,
        CS_SIZED,
        CS_SIZING,
    };
    enum REFERENCE_SLOTS {
        CC_OBJECT = 1001,
    };
    struct CheckGoodType {
        CheckGoodType();
        bool bCheckDangerous;
        bool bCheckActors;
        bool bCheckGround;
        bool bCheckEnvironment;
        bool bUseHitToleranceCheck;
    };
    typedef BSTHashMap<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable> DamageImpactMapType;
private:
    virtual float GetKeepDistanceImpl() const = 0;
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo &) = 0;
    virtual void GetPositionImpl(hkVector4f &, bool) const = 0;
    virtual void SetPositionImpl(const hkVector4f &, bool, bool) = 0;
    virtual void GetPredictedPositionImpl(hkVector4f &, bool) const = 0;
    virtual void ClearPreviousStepCachedDataImpl() = 0;
    virtual void GetTransformImpl(hkTransformf &) const = 0;
    virtual void SetTransformImpl(const hkTransformf &) = 0;
    virtual void GetLinearVelocityImpl(hkVector4f &) const = 0;
    virtual void SetLinearVelocityImpl(const hkVector4f &) = 0;
    virtual bool CheckPenetrationImpl() = 0;
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *) = 0;
    virtual void FinishMoveImpl(const MoveData &) = 0;
    virtual void CheckSupportImpl() = 0;
    virtual void SetWorldImpl(bhkWorld *) = 0;
    virtual bhkWorld *GetWorldImpl() const = 0;
    virtual hknpBodyId GetBodyIdImpl() const = 0;
    virtual const hknpBody *GetBodyImpl() const = 0;
    virtual bool SetShapeImpl(hknpShape *, const hkVector4f &) = 0;
    virtual float GetVDBAlpha() const = 0;
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody *> &) = 0;
    virtual bool HasPhysicsStepSubscriptionsImpl() const = 0;
    virtual bool AddPhysicsStepSubscriptionsImpl() = 0;
    virtual bool RemovePhysicsStepSubscriptionsImpl() = 0;
    virtual void RotateImpl(const hkTransformf &, bool) = 0;
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent> &, bool) = 0;
    virtual void ApplyMoveImmediately() = 0;
    virtual void ClearCollectorDataImpl() = 0;
public:
    BHK_DECLARE_ALIGNED_ALLOCATOR();
private:
    bhkCharacterController(const bhkCharacterController &arInfo);
public:
    bhkCharacterController(const bhkCharacterControllerCinfo &arInfo);
    virtual ~bhkCharacterController();
    static void InitSDM();
    static void KillSDM();
    float GetKeepDistance() const;
    void GetPosition(NiPoint3A &arPos) const;
    void GetPosition(NiPoint3 &arPos) const;
    void GetPosition(hkVector4f &arPos, bool abApplyCenterOffset) const;
    void SetPosition(const NiPoint3A &arPos);
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const hkVector4f &arPosC, bool abApplyCenterOffset, bool abForceWarp);
    void GetPredictedPosition(NiPoint3 &arPos) const;
    void GetPredictedPosition(hkVector4f &arPos, bool abApplyCenterOffset) const;
    void GetTransform(hkTransformf &arTransform) const;
    void SetTransform(const hkTransformf &arTransformC);
    void GetLinearVelocity(NiPoint3 &arLinVel) const;
    void GetLinearVelocity(NiPoint3A &arLinVel) const;
    void GetLinearVelocity(hkVector4f &arLinVel) const;
    void SetLinearVelocity(const NiPoint3 &arLinVel);
    void SetLinearVelocity(const NiPoint3A &arLinVel);
    void SetLinearVelocity(const hkVector4f &arLinVel);
    void ClearPreviousStepCachedData();
    const NiPoint3 &QCachedLinearVelocity() const;
    void SetCachedLinearVelocity(const NiPoint3 &arLinearVelocity);
    bool CheckPenetration();
    void SendEventOnNonSupportContacts(BSTEventSink<bhkNonSupportContactEvent> &arSink, bool abReceiveEvent);
    bool CheckGoodPos(const NiPoint3 &arPosition, const CheckGoodType &arCheckType, bool abCastToPoint);
    void Rotate(const hkTransformf &arTransf, bool abForceWarp);
    hknpBodyId GetBodyId() const;
    const hknpBody *GetBody() const;
    void SetWorld(bhkWorld *apWorld);
    bhkWorld *GetWorld() const;
    CHARACTER_SIZE QSizeFlag();
    void Jump(float afHeight);
    void Swim(bool);
    void SetCollisionGroup(unsigned int aiGroup);
    unsigned int GetCollisionGroup() const;
    void SetOrientationController(bhkICharOrientationController &arNewController);
    void ReleaseCachedCollisionObjects();
    void ClearCollectorData();
    const hkVector4f &QSupportNormal();
    const hkVector4f &QSupportNormal() const;
    void SetSupportNormal(const hkVector4f &arNormal);
    const hkVector4f &GetSurfaceVelocity() const;
    void GetSurfaceVelocity(NiPoint3 &) const;
    void GetOutVelocity(NiPoint3 &arVel) const;
    const hkVector4f &QOutVelocity() const;
    const hkVector4f &QInitialVelocity() const;
    void SetOutVelocity(const NiPoint3 &arVel);
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeType);
    void SetSize(float afNewSize);
    hknpCharacterState::hknpCharacterStateType GetState() const;
    float QMaxSlope() const;
    bool QIsFlying() const;
    bool QIsSwimming() const;
    bool QInAirPreMove() const;
    bool QUseZ() const;
    bool IsFlagSet(unsigned int auiFlags) const;
    unsigned int GetFlag(unsigned int auiFlags) const;
    void MarkFlag(unsigned int auiFlags);
    void ClearFlag(unsigned int auiFlags);
    void SetFlag(unsigned int auiFlags, bool abMark);
    void ClearFallStartHeight();
    float GetRadius() const;
    void SetRadius(float);
    void SetShapeType(SHAPE_TYPES aeType);
    hknpShape *GetShape() const;
    void SetBumperEnabled(bool abEnable);
    bool QBumperEnabled() const;
    float GetFallDistance() const;
    void SetSwimFloatHeight(float afHeight);
    void SetMOBObject(void *apObject);
    void *GetMOBObject() const;
    void SetNiObject(NiAVObject *apObject);
    NiAVObject *GetNiObject() const;
    bool IsRBController() const;
    void SetImmobile(bool abImmobile);
protected:
    void SetBSReference();
public:
    void SetBSReference(unsigned int aiKey, void *apObject);
    void *GetBSReference(unsigned int aiKey) const;
    void UpdateLODDistance(const NiPoint3 &aReferencePoint, NiAVObject *pobject);
    void DisableLODDistanceCheck();
    float QLODDistance() const;
    MOVE_RESULTS Move(MoveData &arData);
    MOVE_RESULTS MoveImmobile(MoveData &arData, bool abAllowFalling);
    void UpdateCollisionBox();
    void ChangeSize(float);
    const hkVector4f &QRotCenter() const;
    void SetWaterHeight(float afHeight);
    void SetStepHeight(float);
    void EnableStepHeightMod();
    float QStepHeight();
    float QBSStepHeight();
    bool QAllSurfacesStopped();
    const hkVector4f &QSurfaceNormal() const;
    unsigned int QSupportMaterial() const;
    COL_LAYER QSupportLayer() const;
    void ClearSupportMaterial();
    void SetUp(hkVector4f &);
    const hkVector4f &GetUp() const;
    void Reset();
    bool StuckToSomeone();
    void SetStickyCollisions(bool abSticky, unsigned int auiGroup);
    bool GetCurrentCollisions(BSScrapArray<const hknpBody *> &arColA);
    bool HasPhysicsStepSubscriptions() const;
    bool AddPhysicsStepSubscriptions();
    bool RemovePhysicsStepSubscriptions();
    void UpdateState();
    void UpdateFalling();
    bhkCharacterState *GetCurrentState();
    float GetJumpMoveGain() const;
    float QAcrobatics() const;
    float QGravity() const;
    float QActorHeight() const;
    unsigned int QPriority() const;
    float QPitchAngle() const;
    float QRollAngle() const;
    float QPitchMult() const;
    float QJumpHeight() const;
    float QWaterHeight() const;
    float QSwimFloatHeight() const;
    float QSpeedPct() const;
    float QVelocityTime() const;
    float QScale() const;
    SHAPE_TYPES QShapeType() const;
    float QFallTime() const;
    float QFallStartHeight() const;
    int QSupportCount() const;
    float QBumpedForce() const;
    unsigned int QPushCount() const;
    hknpCharacterState::hknpCharacterStateType QWantState() const;
    const hkVector4f &QPushDelta() const;
    float QHeight() const;
    void SetAcrobatics(float);
    void SetGravity(float afValue);
    void SetActorHeight(float);
    void SetPriority(unsigned int aiVal);
    void SetPitchAngle(float afPitchAngle);
    void SetRollAngle(float afRollAngle);
    void SetPitchMult(float afPitchMult);
    void SetJumpHeight(float afJumpHeight);
    void SetFallTime(float afFallTime);
    void SetFallStartHeight(float afStartHeight);
    void SetBumpedForce(float afValue);
    void SetWantState(hknpCharacterState::hknpCharacterStateType aeType);
    void SetVelocityModifier(const NiPoint3A &arVelocity, float afTime);
    void ApplyVelocityMod();
    void SetRotationModifier(float afRotationMod, float afTime);
    float ApplyRotationModifier(float afOldRotation, float afDeltaTime);
    void ClearPush();
    void AddPushDelta(const hkVector4f &arDelta);
    void SetSupportBody(bhkNPCollisionObject *apSupportBody);
    bhkNPCollisionObject *GetSupportBody() const;
    void SetBumpedBody(bhkNPCollisionObject *apBumpedBody);
    bhkNPCollisionObject *GetBumpedBody() const;
    void SetBumpedCharacterController(bhkNPCollisionObject *apCollisionObj);
    bhkCharacterController *GetBumpedCharacterController() const;
    void SetCalculatePitch(bool abCalculatePitch);
    void ResetCalculatePitchTimer();
    bool QShouldCalulatePitch() const;
    bool CalculatePitchAndRoll();
    void ApplyRotation(const hkQuaternionf &arRotZ, bool abForceWarp);
    void SetFakeSupport(bool abSupported);
    bool QFakeSupport() const;
    void SetFakeSupportStart(const hkVector4f &arStartPos);
    void GetFakeSupportStart(hkVector4f &arFakeSupportStart) const;
    bool CheckInsideOfObject();
    const BSBound &QCollisionBound() const;
    const BSBound &QBumperCollisionBound() const;
    const BSBound &QCurrentCollisionBound() const;
    void SetSupportSurface(const hknpCharacterSurfaceInfo &);
    void ClearHurtfulHits();
    void SetSizeFlag(CHARACTER_SIZE aeSize);
    float QRadius() const;
    float QDestRadius() const;
    void SetDestRadius(float afDestRadius);
    SHAPE_TYPES QSizedShapeType() const;
    void SetSizedShapeType(SHAPE_TYPES aeType);
    const hknpCharacterSurfaceInfo &QSurfaceInfo() const;
    void SetNoSim(bool abNoSim);
    static float QJumpMoveBase();
    static float QJumpMoveMult();
    static float QJumpFallVelocityMin();
    static float QMultipleStepSpeed();
    static float QMaxSlopeDefault();
    static void SetMoveLimitMass(float afValue);
    static float QMoveLimitMass();
    static void SetJumpMoveBase(float afValue);
    static void SetJumpMoveMult(float afValue);
    static void SetJumpFallVelocityMin(float afValue);
    static void SetMultipleStepSpeed(float afValue);
    static void *FindBSReference(unsigned int aiKey, const hknpBSWorld *apWorld, const hknpBodyId &arBodyId);
    static bool IsHurtfulBody(const hknpBody &arBody, const hknpMotion &arBodyMotion);
    static float GetMinHurtfulMass();
    static void SetMinHurtfulMass(float afValue);
    static void SetGravFrictDampSpeed(float afSpeed);
    static float QCharControllerWarpDistSqr();
    static bool CheckLayerForGoodPos(COL_LAYER aeLayer, const CheckGoodType &arCheckType);
    static bool GetUseCharRB();
    static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
    void ProcessHurtfulBody(const hknpBodyId &arBodyId, const hkContactPoint &arContactPointC);
    void HandleBumpedCharacter(bhkCharacterController &arCharCon, const hkContactPoint &arContact);
    void HandleBumpedObject(const hknpCharacterObjectInteractionEvent &arInput, hknpCharacterObjectInteractionResult &arOutput);
    static unsigned int QBumperMaterial();
protected:
    static bhkCharacterController *GetCharController(const hknpBSWorld *apWorld, const hknpBodyId &arBodyId);
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    void Init(const bhkCharacterControllerCinfo &arInfo);
    void InitContext(bhkCharacterControllerCinfo *);
    void InitShapes(NiPoint3 &, float, float);
    void InitShapes(const bhkCharacterControllerCinfo &arInfo);
    void InitPhysicsSystem(const bhkCharacterControllerCinfo &arInfo);
    void CreateBoundFromAABB(const hkAabb &arAABB, BSBound &arBound);
    bool SetShape(hknpShape *apShape, const hkVector4f &arPos);
    void SetSupportMaterial(const hknpCharacterProxy::Contact &arResultC);
    bool IsStep(const hknpCharacterProxy::Contact &arResult);
    static bool IsShapeConsideredPenetrating(const hknpBSWorld *apWorld, const hknpShape *apShape, bool abPenetrating, bool abStairsMaterialOnly, unsigned int auiShapeKey);
    static bool CheckLayerPenetration(COL_LAYER aeLayer);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
private:
    void FinishMove(const MoveData &arMoveData);
    void CheckSupport();
    bhkCharacterController &operator=(const bhkCharacterController &);
public:
    static const hkVector4f UpVecSC;
    static const hkVector4f DownVecSC;
protected:
    static float fMoveLimitMass;
    static SettingT<INISettingCollection> fCharControllerWarpDistSqr;
    static SettingT<INISettingCollection> bUseCharacterRBS;
    static unsigned int uiBumperMaterialIDS;
    static float fJumpMoveBase;
    static float fJumpMoveMult;
    static float fJumpFallVelocityMin;
    static float fMaxSlopeDefaultS;
    static float fCalculatePitchTimeOut;
    static float fMultipleStepSpeedSquared;
    static float fMinHurtfulMass;
    static float fGravFrictionDampSpeed;
public:
    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity;
    hkVector4f InitialVelocity;
    hkVector4f VelocityMod;
    hkVector4f Direction;
protected:
    hkVector4f RotCenter;
    hkVector4f PushDelta;
    hkVector4f FakeSupportStart;
    hkVector4f hkUp;
    hkVector4f hkSupportNorm;
    BSBound CollisionBound;
    BSBound BumperCollisionBound;
public:
    NiPoint3 CachedLinearVelocity;
    NiPoint3 RemainderDeltaWS;
protected:
    bhkICharOrientationController *pOrientationCtrl;
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
    unsigned int iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime;
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;
    float fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;
    float fSwimFloatHeight;
    float fActorHeight;
    float fSpeedPct;
    unsigned int iPushCount;
    SHAPE_TYPES eShapeType;
    SHAPE_TYPES eSizedShapeType;
    hkRefPtr<hknpShape> spShapes[2];
    float fRadius;
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    CHARACTER_SIZE eSize;
    unsigned int iPriority;
    int iSupportCount;
    NiPointer<bhkNPCollisionObject> spSupportBody;
    float fBumpedForce;
    NiPointer<bhkNPCollisionObject> spBumpedBody;
    NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable> BumpedBodyIdExpirationM;
    void *pUserData;
    BSTHashMap<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable> DamageImpacts;
    float fMaxSlope;
    unsigned int eSupportMaterial;
    COL_LAYER eSupportLayer;
    float fStepHeight;
    float StepHeightMod;
    float StepHeightModTimer;
    const float fCastDepthC;
    unsigned int iNumCollisions;
    unsigned int uiStickyCollisionGroup;
    bool bAllSurfacesStopped;
    bool bStickyCollisions;
    bool bFakeSupport;
    bool bCalculatePitch;
    bool bUseBumper;
    bool bHasBumper;
    bool bInAirPreMove;
};
