#pragma once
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
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"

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
    DamageImpactData(const DamageImpactData & arSource);
    DamageImpactData();
    DamageImpactData & operator=(const DamageImpactData & arSource);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    NiPoint3A kLocation;  // 0x0
    NiPoint3A kNormal;  // 0x10
    NiPoint3A kVelocity;  // 0x20
    NiPointer<bhkNPCollisionObject> spColObj;  // 0x30
};

class hknpBSMoveLimitModifier : public hknpModifier, public BSTSingletonSDM<hknpBSMoveLimitModifier, BSTSingletonSDMOpStaticBuffer> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex);
    void Init();
    void SetPosition(const NiPoint3 & arPos);
    void SetPosition(const NiPoint3A & arPos);
    void SetOrientation(const NiQuaternion & arOrientation);
    void SetObject(NiAVObject * apObject);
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
    NiAVObject * QNiShape() const;
    void SetShapeType(SHAPE_TYPES aeType);
    SHAPE_TYPES QShapeType() const;
    hknpCharacterStateManager * QManager() const;
    void SetManager(hknpCharacterStateManager * apManager);
    void SetStepHeight(float afHeight);
    float QStepHeight() const;
    float QScaledStepHeight() const;
    void SetScale(float afScale);
    float QScale() const;
    unsigned int QPriority() const;
    void SetPriority(unsigned int aiVal);
    static void ReleaseDefaultManager();
    CFilter QColFilter() const;
    bhkWorld * QWorld() const;
    bool QHasBumper() const;
    void SetWorld(bhkWorld * apWorld);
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
    const NiAVObject * QAVObject() const;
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
    const hkVector4f & QRotCenter() const;
    hknpShape * QShapes(SHAPE_TYPES aeType) const;
    void SetCalculateRotationCenter(bool abTF);
    bool QCalculateRotationCenter() const;
    bool QImmobile() const;
    void SetImmobile(bool abValue);
    static void ReleaseDefaultShape();
private:
    static hknpCharacterStateManager * pDefaultManager;
    static hkRefPtr<hknpShape> spDefaultConvexShape;
    NiAVObject * pObject;  // 0x8
    CFilter iColFilter;  // 0x10
    bhkWorld * pWorld;  // 0x18
    float fAcrobatics;  // 0x20
    float fGravity;  // 0x24
    hknpCharacterState::hknpCharacterStateType eStartState;  // 0x28
    NiPointer<NiAVObject> spNiShape;  // 0x30
    hkRefPtr<hknpCharacterStateManager> spManager;  // 0x38
    float fStepHeight;  // 0x40
    float fScale;  // 0x44
    SHAPE_TYPES eShapeType;  // 0x48
    unsigned int iPriority;  // 0x4c
    float fCenter;  // 0x50
    float fHeight;  // 0x54
    float fRadius;  // 0x58
    float fDestRadius;  // 0x5c
    float fActorHeight;  // 0x60
    unsigned int uiFlags;  // 0x64
    hkVector4f RotCenter;  // 0x70
    hkRefPtr<hknpShape> spShapes[2];  // 0x80
    bool bInit;  // 0x90
    bool bCollisionBox;  // 0x91
    bool bUseDefaultShape;  // 0x92
    bool bHasBumper;  // 0x93
    bool bKeepScaledCharacterStep;  // 0x94
    bool bAllowCustomControllerShapes;  // 0x95
    bool bShrinkConvex;  // 0x96
    bool bCalculateRotationCenter;  // 0x97
    bool bImmobile;  // 0x98
    bool ScaleCustomShape;  // 0x99
};

enum MOVE_RESULTS {
    MOVE_OK,
    MOVE_ERROR,
    MOVE_DEFERRED,
};

struct MoveData {
    MoveData();
    MoveData(float afTime, const NiPoint3 & arAngle, const NiPoint3 & arDisplacement, float afCurrMoveSpeed, bool abVisible, bool abDeferMove);
    NiPoint3A Angle;  // 0x0
    NiPoint3A Displacement;  // 0x10
    float fTime;  // 0x20
    float fCurrMoveSpeed;  // 0x24
    bool bVisible;  // 0x28
    bool bDeferMove;  // 0x29
    bool ForceAllowZTranslation;  // 0x2a
};

class bhkCharacterMoveFinishEvent {
    bhkCharacterMoveFinishEvent(const bhkCharacterMoveFinishEvent & arPosNiC);
public:
    bhkCharacterMoveFinishEvent(const NiPoint3 & arPosNiC);
    const NiPoint3 & QPos() const;
private:
    bhkCharacterMoveFinishEvent & operator=(const bhkCharacterMoveFinishEvent &);
    const NiPoint3 PosNiC;  // 0x0
};

class bhkNonSupportContactEvent {
    bhkNonSupportContactEvent(const bhkNonSupportContactEvent &);
public:
    bhkNonSupportContactEvent(const hkVector4f & arContactPoint, const hknpBodyId & arOtherBodyId, const hknpBSWorld * apWorld);
    const hkVector4f & QContactPoint() const;
    const hknpBodyId & QObstacleId() const;
    const hknpBSWorld * QWorld() const;
private:
    bhkNonSupportContactEvent & operator=(const bhkNonSupportContactEvent &);
    hkVector4f m_contactPoint;  // 0x0
    hknpBodyId m_obstacleId;  // 0x10
    const hknpBSWorld * m_pWorld;  // 0x18
};

class bhkCharacterStateChangeEvent {
    bhkCharacterStateChangeEvent(const bhkCharacterStateChangeEvent &);
public:
    bhkCharacterStateChangeEvent(hknpCharacterState::hknpCharacterStateType aeFromState, hknpCharacterState::hknpCharacterStateType aeToState);
    hknpCharacterState::hknpCharacterStateType QTo() const;
    hknpCharacterState::hknpCharacterStateType QFrom() const;
private:
    bhkCharacterStateChangeEvent & operator=(const bhkCharacterStateChangeEvent &);
    hknpCharacterState::hknpCharacterStateType eFromState;  // 0x0
    hknpCharacterState::hknpCharacterStateType eToState;  // 0x4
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
        bool bCheckDangerous;  // 0x0
        bool bCheckActors;  // 0x1
        bool bCheckGround;  // 0x2
        bool bCheckEnvironment;  // 0x3
        bool bUseHitToleranceCheck;  // 0x4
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
    virtual bhkWorld * GetWorldImpl() const = 0;
    virtual hknpBodyId GetBodyIdImpl() const = 0;
    virtual const hknpBody * GetBodyImpl() const = 0;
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
private:
    bhkCharacterController(const bhkCharacterController & arInfo);
public:
    bhkCharacterController(const bhkCharacterControllerCinfo & arInfo);
    virtual ~bhkCharacterController();
    static void InitSDM();
    static void KillSDM();
    float GetKeepDistance() const;
    void GetPosition(NiPoint3A & arPos) const;
    void GetPosition(NiPoint3 & arPos) const;
    void GetPosition(hkVector4f & arPos, bool abApplyCenterOffset) const;
    void SetPosition(const NiPoint3A & arPos);
    void SetPosition(const NiPoint3 & arPos);
    void SetPosition(const hkVector4f & arPosC, bool abApplyCenterOffset, bool abForceWarp);
    void GetPredictedPosition(NiPoint3 & arPos) const;
    void GetPredictedPosition(hkVector4f & arPos, bool abApplyCenterOffset) const;
    void GetTransform(hkTransformf & arTransform) const;
    void SetTransform(const hkTransformf & arTransformC);
    void GetLinearVelocity(NiPoint3 & arLinVel) const;
    void GetLinearVelocity(NiPoint3A & arLinVel) const;
    void GetLinearVelocity(hkVector4f & arLinVel) const;
    void SetLinearVelocity(const NiPoint3 & arLinVel);
    void SetLinearVelocity(const NiPoint3A & arLinVel);
    void SetLinearVelocity(const hkVector4f & arLinVel);
    void ClearPreviousStepCachedData();
    const NiPoint3 & QCachedLinearVelocity() const;
    void SetCachedLinearVelocity(const NiPoint3 & arLinearVelocity);
    bool CheckPenetration();
    void SendEventOnNonSupportContacts(BSTEventSink<bhkNonSupportContactEvent> & arSink, bool abReceiveEvent);
    bool CheckGoodPos(const NiPoint3 & arPosition, const bhkCharacterController::CheckGoodType & arCheckType, bool abCastToPoint);
    void Rotate(const hkTransformf & arTransf, bool abForceWarp);
    hknpBodyId GetBodyId() const;
    const hknpBody * GetBody() const;
    void SetWorld(bhkWorld * apWorld);
    bhkWorld * GetWorld() const;
    bhkCharacterController::CHARACTER_SIZE QSizeFlag();
    void Jump(float afHeight);
    void Swim(bool);
    void SetCollisionGroup(unsigned int aiGroup);
    unsigned int GetCollisionGroup() const;
    void SetOrientationController(bhkICharOrientationController & arNewController);
    void ReleaseCachedCollisionObjects();
    void ClearCollectorData();
    const hkVector4f & QSupportNormal();
    const hkVector4f & QSupportNormal() const;
    void SetSupportNormal(const hkVector4f & arNormal);
    const hkVector4f & GetSurfaceVelocity() const;
    void GetSurfaceVelocity(NiPoint3 &) const;
    void GetOutVelocity(NiPoint3 & arVel) const;
    const hkVector4f & QOutVelocity() const;
    const hkVector4f & QInitialVelocity() const;
    void SetOutVelocity(const NiPoint3 & arVel);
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
    hknpShape * GetShape() const;
    void SetBumperEnabled(bool abEnable);
    bool QBumperEnabled() const;
    float GetFallDistance() const;
    void SetSwimFloatHeight(float afHeight);
    void SetMOBObject(void * apObject);
    void * GetMOBObject() const;
    void SetNiObject(NiAVObject * apObject);
    NiAVObject * GetNiObject() const;
    bool IsRBController() const;
    void SetImmobile(bool abImmobile);
protected:
    void SetBSReference();
public:
    void SetBSReference(unsigned int aiKey, void * apObject);
    void * GetBSReference(unsigned int aiKey) const;
    void UpdateLODDistance(const NiPoint3 & aReferencePoint, NiAVObject * pobject);
    void DisableLODDistanceCheck();
    float QLODDistance() const;
    MOVE_RESULTS Move(MoveData & arData);
    MOVE_RESULTS MoveImmobile(MoveData & arData, bool abAllowFalling);
    void UpdateCollisionBox();
    void ChangeSize(float);
    const hkVector4f & QRotCenter() const;
    void SetWaterHeight(float afHeight);
    void SetStepHeight(float);
    void EnableStepHeightMod();
    float QStepHeight();
    float QBSStepHeight();
    bool QAllSurfacesStopped();
    const hkVector4f & QSurfaceNormal() const;
    unsigned int QSupportMaterial() const;
    COL_LAYER QSupportLayer() const;
    void ClearSupportMaterial();
    void SetUp(hkVector4f &);
    const hkVector4f & GetUp() const;
    void Reset();
    bool StuckToSomeone();
    void SetStickyCollisions(bool abSticky, unsigned int auiGroup);
    bool GetCurrentCollisions(BSScrapArray<const hknpBody *> & arColA);
    bool HasPhysicsStepSubscriptions() const;
    bool AddPhysicsStepSubscriptions();
    bool RemovePhysicsStepSubscriptions();
    void UpdateState();
    void UpdateFalling();
    bhkCharacterState * GetCurrentState();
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
    const hkVector4f & QPushDelta() const;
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
    void SetVelocityModifier(const NiPoint3A & arVelocity, float afTime);
    void ApplyVelocityMod();
    void SetRotationModifier(float afRotationMod, float afTime);
    float ApplyRotationModifier(float afOldRotation, float afDeltaTime);
    void ClearPush();
    void AddPushDelta(const hkVector4f & arDelta);
    void SetSupportBody(bhkNPCollisionObject * apSupportBody);
    bhkNPCollisionObject * GetSupportBody() const;
    void SetBumpedBody(bhkNPCollisionObject * apBumpedBody);
    bhkNPCollisionObject * GetBumpedBody() const;
    void SetBumpedCharacterController(bhkNPCollisionObject * apCollisionObj);
    bhkCharacterController * GetBumpedCharacterController() const;
    void SetCalculatePitch(bool abCalculatePitch);
    void ResetCalculatePitchTimer();
    bool QShouldCalulatePitch() const;
    bool CalculatePitchAndRoll();
    void ApplyRotation(const hkQuaternionf & arRotZ, bool abForceWarp);
    void SetFakeSupport(bool abSupported);
    bool QFakeSupport() const;
    void SetFakeSupportStart(const hkVector4f & arStartPos);
    void GetFakeSupportStart(hkVector4f & arFakeSupportStart) const;
    bool CheckInsideOfObject();
    const BSBound & QCollisionBound() const;
    const BSBound & QBumperCollisionBound() const;
    const BSBound & QCurrentCollisionBound() const;
    void SetSupportSurface(const hknpCharacterSurfaceInfo &);
    void ClearHurtfulHits();
    void SetSizeFlag(bhkCharacterController::CHARACTER_SIZE aeSize);
    float QRadius() const;
    float QDestRadius() const;
    void SetDestRadius(float afDestRadius);
    SHAPE_TYPES QSizedShapeType() const;
    void SetSizedShapeType(SHAPE_TYPES aeType);
    const hknpCharacterSurfaceInfo & QSurfaceInfo() const;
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
    static void * FindBSReference(unsigned int aiKey, const hknpBSWorld * apWorld, const hknpBodyId & arBodyId);
    static bool IsHurtfulBody(const hknpBody & arBody, const hknpMotion & arBodyMotion);
    static float GetMinHurtfulMass();
    static void SetMinHurtfulMass(float afValue);
    static void SetGravFrictDampSpeed(float afSpeed);
    static float QCharControllerWarpDistSqr();
    static bool CheckLayerForGoodPos(COL_LAYER aeLayer, const bhkCharacterController::CheckGoodType & arCheckType);
    static bool GetUseCharRB();
    static void RemoveCharConWorldObjFrom3D(NiAVObject & ar3d);
    void ProcessHurtfulBody(const hknpBodyId & arBodyId, const hkContactPoint & arContactPointC);
    void HandleBumpedCharacter(bhkCharacterController & arCharCon, const hkContactPoint & arContact);
    void HandleBumpedObject(const hknpCharacterObjectInteractionEvent & arInput, hknpCharacterObjectInteractionResult & arOutput);
    static unsigned int QBumperMaterial();
protected:
    static bhkCharacterController * GetCharController(const hknpBSWorld * apWorld, const hknpBodyId & arBodyId);
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> * apDeferredReleaseColObjs);
    void Init(const bhkCharacterControllerCinfo & arInfo);
    void InitContext(bhkCharacterControllerCinfo *);
    void InitShapes(NiPoint3 &, float, float);
    void InitShapes(const bhkCharacterControllerCinfo & arInfo);
    void InitPhysicsSystem(const bhkCharacterControllerCinfo & arInfo);
    void CreateBoundFromAABB(const hkAabb & arAABB, BSBound & arBound);
    bool SetShape(hknpShape * apShape, const hkVector4f & arPos);
    void SetSupportMaterial(const hknpCharacterProxy::Contact & arResultC);
    bool IsStep(const hknpCharacterProxy::Contact & arResult);
    static bool IsShapeConsideredPenetrating(const hknpBSWorld * apWorld, const hknpShape * apShape, bool abPenetrating, bool abStairsMaterialOnly, unsigned int auiShapeKey);
    static bool CheckLayerPenetration(COL_LAYER aeLayer);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> * apDeferredReleaseColObjs);
private:
    void FinishMove(const MoveData & arMoveData);
    void CheckSupport();
    bhkCharacterController & operator=(const bhkCharacterController &);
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
    hkVector4f ForwardVec;  // 0x140
    hkStepInfo StepInfo;  // 0x150
    hkVector4f OutVelocity;  // 0x160
    hkVector4f InitialVelocity;  // 0x170
    hkVector4f VelocityMod;  // 0x180
    hkVector4f Direction;  // 0x190
protected:
    hkVector4f RotCenter;  // 0x1a0
    hkVector4f PushDelta;  // 0x1b0
    hkVector4f FakeSupportStart;  // 0x1c0
    hkVector4f hkUp;  // 0x1d0
    hkVector4f hkSupportNorm;  // 0x1e0
    BSBound CollisionBound;  // 0x1f0
    BSBound BumperCollisionBound;  // 0x220
public:
    NiPoint3 CachedLinearVelocity;  // 0x250
    NiPoint3 RemainderDeltaWS;  // 0x25c
protected:
    bhkICharOrientationController * pOrientationCtrl;  // 0x268
    hknpCharacterSurfaceInfo SurfaceInfo;  // 0x270
    hknpCharacterContext Context;  // 0x2a0
    unsigned int iFlags;  // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState;  // 0x304
    float fVelocityTime;  // 0x308
    float fRotMod;  // 0x30c
    float fRotModTime;  // 0x310
    float fCalculatePitchTimer;  // 0x314
    float fAcrobatics;  // 0x318
    float fCenter;  // 0x31c
    float fWaterHeight;  // 0x320
    float fJumpHeight;  // 0x324
    float fFallStartHeight;  // 0x328
    float fFallTime;  // 0x32c
    float fGravity;  // 0x330
    float fPitchAngle;  // 0x334
    float fRollAngle;  // 0x338
    float fPitchMult;  // 0x33c
    float fScale;  // 0x340
    float fSwimFloatHeight;  // 0x344
    float fActorHeight;  // 0x348
    float fSpeedPct;  // 0x34c
    unsigned int iPushCount;  // 0x350
    SHAPE_TYPES eShapeType;  // 0x354
    SHAPE_TYPES eSizedShapeType;  // 0x358
    hkRefPtr<hknpShape> spShapes[2];  // 0x360
    float fRadius;  // 0x370
    float fHeight;  // 0x374
    float fDestRadius;  // 0x378
    float fLODDistance;  // 0x37c
    bhkCharacterController::CHARACTER_SIZE eSize;  // 0x380
    unsigned int iPriority;  // 0x384
    int iSupportCount;  // 0x388
    NiPointer<bhkNPCollisionObject> spSupportBody;  // 0x390
    float fBumpedForce;  // 0x398
    NiPointer<bhkNPCollisionObject> spBumpedBody;  // 0x3a0
    NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;  // 0x3a8
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable> BumpedBodyIdExpirationM;  // 0x3b0
    void * pUserData;  // 0x3e0
    BSTHashMap<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable> DamageImpacts;  // 0x3e8
    float fMaxSlope;  // 0x418
    unsigned int eSupportMaterial;  // 0x41c
    COL_LAYER eSupportLayer;  // 0x420
    float fStepHeight;  // 0x424
    float StepHeightMod;  // 0x428
    float StepHeightModTimer;  // 0x42c
    const float fCastDepthC;  // 0x430
    unsigned int iNumCollisions;  // 0x434
    unsigned int uiStickyCollisionGroup;  // 0x438
    bool bAllSurfacesStopped;  // 0x43c
    bool bStickyCollisions;  // 0x43d
    bool bFakeSupport;  // 0x43e
    bool bCalculatePitch;  // 0x43f
    bool bUseBumper;  // 0x440
    bool bHasBumper;  // 0x441
    bool bInAirPreMove;  // 0x442
};
