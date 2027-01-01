#pragma once
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "bsmain/xinisetting.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"
#include "bsmain/setting.h"
#include "bshavok/bhkconvert.h"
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
    hknpCollisionFlags::Enum QCollisionFlag() const { return hknpCollisionFlags::USER_FLAG_5; }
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
    void SetPosition(const NiPoint3A &arPos) {
        hkVector4f Pos;
        Pos.m_quad = NI2HK(arPos);
        SetPositionImpl(Pos);
    }
    void SetOrientation(const NiQuaternion &arOrientation) {
        hkQuaternionf Orientation;
        SetOrientationImpl(NI2HK(Orientation, arOrientation));
    }
    void SetObject(NiAVObject *apObject) { pObject = apObject; }
    void SetCollisionBox(bool);
    bool QCollisionBox() const;
    void SetAcrobatics(float afValue) { fAcrobatics = afValue; }
    float QAcrobatics() const { return fAcrobatics; }
    void SetGravity(float);
    float QGravity() const { return fGravity; }
    void SetStartState(hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState::hknpCharacterStateType GetStartState() const { return eStartState; }
    void SetColFilter(COL_LAYER, int);
    void SetNiShape(NiAVObject *);
    NiAVObject *QNiShape() const;
    void SetShapeType(SHAPE_TYPES aeType) { eShapeType = aeType; }
    SHAPE_TYPES QShapeType() const { return eShapeType; }
    hknpCharacterStateManager *QManager() const { return spManager; }
    void SetManager(hknpCharacterStateManager *apManager);
    void SetStepHeight(float afHeight) { fStepHeight = afHeight; }
    float QStepHeight() const { return fStepHeight; }
    float QScaledStepHeight() const { return fScale * fStepHeight; }
    void SetScale(float afScale) { fScale = afScale; }
    float QScale() const { return fScale; }
    unsigned int QPriority() const { return iPriority; }
    void SetPriority(unsigned int aiVal) { iPriority = aiVal; }
    static void ReleaseDefaultManager();
    CFilter QColFilter() const { return iColFilter; }
    bhkWorld *QWorld() const { return pWorld; }
    bool QHasBumper() const { return bHasBumper; }
    void SetWorld(bhkWorld *apWorld) { pWorld = apWorld; }
    void SetAllowCustomShapes(bool abAllow) { bAllowCustomControllerShapes = abAllow; }
    void SetPitch(bool abValue) { SetFlag(0x2000000, abValue); }
    bool QPitch() const { return (uiFlags >> 25) & 1; }
    void SetRoll(bool abValue) { SetFlag(0x4000000, abValue); }
    bool QRoll() const { return (uiFlags >> 26) & 1; }
    bool QUseDefaultShape() const { return bUseDefaultShape; }
    void SetUseDefaultShape(bool);
    void SetKeepScaledCharacterStep(bool abKeepStepSame) { bKeepScaledCharacterStep = abKeepStepSame; }
    bool QKeepScaledCharacterStep() const { return bKeepScaledCharacterStep; }
    void SetScaleCustomCharacterShape(bool aScaleCustomShape) { ScaleCustomShape = aScaleCustomShape; }
    bool QShrinkConvex() const { return bShrinkConvex; }
    const NiAVObject *QAVObject() const { return pObject; }
    float GetKeepDistance() const { return GetKeepDistanceImpl(); }
    float GetContactAngleSensitivity() const { return GetContactAngleSensitivityImpl(); }
    void SetContactAngleSensitivity(float afAngleSensitivity) { SetContactAngleSensitivityImpl(afAngleSensitivity); }
    bool IsFlagSet(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }
    unsigned int GetFlag(unsigned int auiFlags) const { return uiFlags & auiFlags; }
    void MarkFlag(unsigned int auiFlags) { uiFlags |= auiFlags; }
    void ClearFlag(unsigned int auiFlags) { uiFlags &= ~auiFlags; }
    void SetFlag(unsigned int auiFlags, bool abMark) {
        if (abMark)
            uiFlags |= auiFlags;
        else
            uiFlags &= ~auiFlags;
    }
    float QCenter() const { return fCenter; }
    float QHeight() const { return fHeight; }
    float QRadius() const { return fRadius; }
    float QDestRadius() const;
    float QActorHeight() const { return fActorHeight; }
    const hkVector4f &QRotCenter() const { return RotCenter; }
    hknpShape *QShapes(SHAPE_TYPES aeType) const { return spShapes[aeType]; }
    void SetCalculateRotationCenter(bool abTF) { bCalculateRotationCenter = abTF; }
    bool QCalculateRotationCenter() const { return bCalculateRotationCenter; }
    bool QImmobile() const { return bImmobile; }
    void SetImmobile(bool abValue) { bImmobile = abValue; }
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
    MoveData(float afTime, const NiPoint3 &arAngle, const NiPoint3 &arDisplacement, float afCurrMoveSpeed, bool abVisible, bool abDeferMove) :
        Angle(arAngle),
        Displacement(arDisplacement),
        fTime(afTime),
        fCurrMoveSpeed(afCurrMoveSpeed),
        bVisible(abVisible),
        bDeferMove(abDeferMove),
        ForceAllowZTranslation(false) {
    }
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
    bhkCharacterMoveFinishEvent(const NiPoint3 &arPosNiC) : PosNiC(arPosNiC) {}
    const NiPoint3 &QPos() const { return PosNiC; }
private:
    bhkCharacterMoveFinishEvent &operator=(const bhkCharacterMoveFinishEvent &);
    const NiPoint3 PosNiC;
};

class bhkNonSupportContactEvent {
    bhkNonSupportContactEvent(const bhkNonSupportContactEvent &);
public:
    bhkNonSupportContactEvent(const hkVector4f &arContactPoint, const hknpBodyId &arOtherBodyId, const hknpBSWorld *apWorld) :
        m_contactPoint(arContactPoint),
        m_obstacleId(arOtherBodyId),
        m_pWorld(apWorld) {
    }
    const hkVector4f &QContactPoint() const { return m_contactPoint; }
    const hknpBodyId &QObstacleId() const { return m_obstacleId; }
    const hknpBSWorld *QWorld() const { return m_pWorld; }
private:
    bhkNonSupportContactEvent &operator=(const bhkNonSupportContactEvent &);
    hkVector4f m_contactPoint;
    hknpBodyId m_obstacleId;
    const hknpBSWorld *m_pWorld;
};

class bhkCharacterStateChangeEvent {
    bhkCharacterStateChangeEvent(const bhkCharacterStateChangeEvent &);
public:
    bhkCharacterStateChangeEvent(hknpCharacterState::hknpCharacterStateType aeFromState, hknpCharacterState::hknpCharacterStateType aeToState) :
        eFromState(aeFromState),
        eToState(aeToState) {
    }
    hknpCharacterState::hknpCharacterStateType QTo() const { return eToState; }
    hknpCharacterState::hknpCharacterStateType QFrom() const { return eFromState; }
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
        CheckGoodType() {
            bCheckDangerous = true;
            bCheckActors = true;
            bCheckGround = true;
            bCheckEnvironment = true;
            bUseHitToleranceCheck = false;
        }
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
    float GetKeepDistance() const { return GetKeepDistanceImpl(); }
    void GetPosition(NiPoint3A &arPos) const;
    void GetPosition(NiPoint3 &arPos) const;
    void GetPosition(hkVector4f &arPos, bool abApplyCenterOffset) const { GetPositionImpl(arPos, abApplyCenterOffset); }
    void SetPosition(const NiPoint3A &arPos);
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const hkVector4f &arPosC, bool abApplyCenterOffset, bool abForceWarp);
    void GetPredictedPosition(NiPoint3 &arPos) const;
    void GetPredictedPosition(hkVector4f &arPos, bool abApplyCenterOffset) const { GetPredictedPositionImpl(arPos, abApplyCenterOffset); }
    void GetTransform(hkTransformf &arTransform) const { GetTransformImpl(arTransform); }
    void SetTransform(const hkTransformf &arTransformC);
    void GetLinearVelocity(NiPoint3 &arLinVel) const;
    void GetLinearVelocity(NiPoint3A &arLinVel) const;
    void GetLinearVelocity(hkVector4f &arLinVel) const { GetLinearVelocityImpl(arLinVel); }
    void SetLinearVelocity(const NiPoint3 &arLinVel);
    void SetLinearVelocity(const NiPoint3A &arLinVel);
    void SetLinearVelocity(const hkVector4f &arLinVel) { SetLinearVelocityImpl(arLinVel); }
    void ClearPreviousStepCachedData();
    const NiPoint3 &QCachedLinearVelocity() const { return CachedLinearVelocity; }
    void SetCachedLinearVelocity(const NiPoint3 &arLinearVelocity) {
        CachedLinearVelocity.x = arLinearVelocity.x;
        CachedLinearVelocity.y = arLinearVelocity.y;
        CachedLinearVelocity.z = arLinearVelocity.z;
    }
    bool CheckPenetration();
    void SendEventOnNonSupportContacts(BSTEventSink<bhkNonSupportContactEvent> &arSink, bool abReceiveEvent) {
        SendEventOnNonSupportContactsImpl(arSink, abReceiveEvent);
    }
    bool CheckGoodPos(const NiPoint3 &arPosition, const CheckGoodType &arCheckType, bool abCastToPoint);
    void Rotate(const hkTransformf &arTransf, bool abForceWarp) { RotateImpl(arTransf, abForceWarp); }
    hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
    const hknpBody *GetBody() const { return GetBodyImpl(); }
    void SetWorld(bhkWorld *apWorld);
    bhkWorld *GetWorld() const { return GetWorldImpl(); }
    CHARACTER_SIZE QSizeFlag() { return eSize; }
    void Jump(float afHeight);
    void Swim(bool);
    void SetCollisionGroup(unsigned int aiGroup);
    unsigned int GetCollisionGroup() const { return GetCollisionFilterInfo().GetGroup(); }
    void SetOrientationController(bhkICharOrientationController &arNewController);
    void ReleaseCachedCollisionObjects();
    void ClearCollectorData();
    const hkVector4f &QSupportNormal() { return hkSupportNorm; }
    const hkVector4f &QSupportNormal() const;
    void SetSupportNormal(const hkVector4f &arNormal) { hkSupportNorm = arNormal; }
    const hkVector4f &GetSurfaceVelocity() const { return SurfaceInfo.m_surfaceVelocity; }
    void GetSurfaceVelocity(NiPoint3 &) const;
    void GetOutVelocity(NiPoint3 &arVel) const { HK2NI(arVel, OutVelocity); }
    const hkVector4f &QOutVelocity() const { return OutVelocity; }
    const hkVector4f &QInitialVelocity() const { return InitialVelocity; }
    void SetOutVelocity(const NiPoint3 &arVel) { NI2HK(OutVelocity, arVel); }
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeType);
    void SetSize(float afNewSize);
    hknpCharacterState::hknpCharacterStateType GetState() const { return Context.getState(); }
    float QMaxSlope() const { return fMaxSlope; }
    bool QIsFlying() const { return GetState() == hknpCharacterState::HK_CHARACTER_FLYING; }
    bool QIsSwimming() const { return GetState() == hknpCharacterState::HK_CHARACTER_USER_STATE_0; }
    bool QInAirPreMove() const { return bInAirPreMove; }
    bool QUseZ() const {
        hknpCharacterState::hknpCharacterStateType eState = GetState();
        return eState >= hknpCharacterState::HK_CHARACTER_FLYING && eState <= hknpCharacterState::HK_CHARACTER_USER_STATE_1;
    }
    bool IsFlagSet(unsigned int auiFlags) const { return (iFlags & auiFlags) != 0; }
    unsigned int GetFlag(unsigned int auiFlags) const { return iFlags & auiFlags; }
    void MarkFlag(unsigned int auiFlags) { iFlags |= auiFlags; }
    void ClearFlag(unsigned int auiFlags) { iFlags &= ~auiFlags; }
    void SetFlag(unsigned int auiFlags, bool abMark) {
        if (abMark)
            iFlags |= auiFlags;
        else
            iFlags &= ~auiFlags;
    }
    void ClearFallStartHeight() { fFallStartHeight = 0; }
    float GetRadius() const;
    void SetRadius(float);
    void SetShapeType(SHAPE_TYPES aeType);
    hknpShape *GetShape() const {
        return eShapeType < ST_NUMTYPES ? spShapes[eShapeType] : hkRefPtr<hknpShape>(0);
    }
    void SetBumperEnabled(bool abEnable);
    bool QBumperEnabled() const { return bUseBumper; }
    float GetFallDistance() const;
    void SetSwimFloatHeight(float afHeight) { fSwimFloatHeight = afHeight; }
    void SetMOBObject(void *apObject) { pUserData = apObject; }
    void *GetMOBObject() const { return pUserData; }
    void SetNiObject(NiAVObject *apObject);
    NiAVObject *GetNiObject() const { return m_pkSceneObject; }
    bool IsRBController() const;
    void SetImmobile(bool abImmobile);
protected:
    void SetBSReference() { SetBSReference(1001, this); }
public:
    void SetBSReference(unsigned int aiKey, void *apObject);
    void *GetBSReference(unsigned int aiKey) const;
    void UpdateLODDistance(const NiPoint3 &aReferencePoint, NiAVObject *pobject);
    void DisableLODDistanceCheck();
    float QLODDistance() const { return fLODDistance; }
    MOVE_RESULTS Move(MoveData &arData);
    MOVE_RESULTS MoveImmobile(MoveData &arData, bool abAllowFalling);
    void UpdateCollisionBox();
    void ChangeSize(float);
    const hkVector4f &QRotCenter() const { return RotCenter; }
    void SetWaterHeight(float afHeight) { fWaterHeight = NI2HK(afHeight); }
    void SetStepHeight(float);
    void EnableStepHeightMod();
    float QStepHeight() { return fStepHeight; }
    float QBSStepHeight();
    bool QAllSurfacesStopped();
    const hkVector4f &QSurfaceNormal() const { return SurfaceInfo.m_surfaceNormal; }
    unsigned int QSupportMaterial() const { return eSupportMaterial; }
    COL_LAYER QSupportLayer() const { return eSupportLayer; }
    void ClearSupportMaterial() {
        eSupportMaterial = 0;
        eSupportLayer = L_UNIDENTIFIED;
    }
    void SetUp(hkVector4f &);
    const hkVector4f &GetUp() const { return hkUp; }
    void Reset();
    bool StuckToSomeone() { return bStickyCollisions && iNumCollisions > 0; }
    void SetStickyCollisions(bool abSticky, unsigned int auiGroup) {
        bStickyCollisions = abSticky;
        if (!abSticky || auiGroup != uiStickyCollisionGroup)
            iNumCollisions = 0;
        uiStickyCollisionGroup = auiGroup;
    }
    bool GetCurrentCollisions(BSScrapArray<const hknpBody *> &arColA) { return GetCurrentCollisionsImpl(arColA); }
    bool HasPhysicsStepSubscriptions() const {
        bool bHasPhysicsStepSubscriptionsImpl = HasPhysicsStepSubscriptionsImpl();
        return bHasPhysicsStepSubscriptionsImpl;
    }
    bool AddPhysicsStepSubscriptions() { return AddPhysicsStepSubscriptionsImpl(); }
    bool RemovePhysicsStepSubscriptions() { return RemovePhysicsStepSubscriptionsImpl(); }
    void UpdateState();
    void UpdateFalling();
    bhkCharacterState *GetCurrentState() {
        const hknpCharacterStateManager *pManager = Context.getCharacterStateManager();
        return reinterpret_cast<bhkCharacterState *>(pManager->getState(Context.getState()));
    }
    float GetJumpMoveGain() const { return fJumpMoveMult * fAcrobatics + fJumpMoveBase; }
    float QAcrobatics() const { return fAcrobatics; }
    float QGravity() const { return fGravity; }
    float QActorHeight() const { return fActorHeight; }
    unsigned int QPriority() const { return iPriority; }
    float QPitchAngle() const { return fPitchAngle; }
    float QRollAngle() const { return fRollAngle; }
    float QPitchMult() const { return fPitchMult; }
    float QJumpHeight() const { return fJumpHeight; }
    float QWaterHeight() const { return fWaterHeight; }
    float QSwimFloatHeight() const { return fSwimFloatHeight; }
    float QSpeedPct() const { return fSpeedPct; }
    float QVelocityTime() const { return fVelocityTime; }
    float QScale() const { return fScale; }
    SHAPE_TYPES QShapeType() const { return eShapeType; }
    float QFallTime() const { return fFallTime; }
    float QFallStartHeight() const { return fFallStartHeight; }
    int QSupportCount() const { return iSupportCount; }
    float QBumpedForce() const { return fBumpedForce; }
    unsigned int QPushCount() const;
    hknpCharacterState::hknpCharacterStateType QWantState() const { return eWantState; }
    const hkVector4f &QPushDelta() const;
    float QHeight() const { return fHeight; }
    void SetAcrobatics(float);
    void SetGravity(float afValue) { fGravity = afValue; }
    void SetActorHeight(float);
    void SetPriority(unsigned int aiVal) { iPriority = aiVal; }
    void SetPitchAngle(float afPitchAngle) { fPitchAngle = afPitchAngle; }
    void SetRollAngle(float afRollAngle) { fRollAngle = afRollAngle; }
    void SetPitchMult(float afPitchMult) { fPitchMult = afPitchMult; }
    void SetJumpHeight(float afJumpHeight) { fJumpHeight = afJumpHeight; }
    void SetFallTime(float afFallTime) { fFallTime = afFallTime; }
    void SetFallStartHeight(float afStartHeight) { fFallStartHeight = afStartHeight; }
    void SetBumpedForce(float afValue) { fBumpedForce = afValue; }
    void SetWantState(hknpCharacterState::hknpCharacterStateType aeType) { eWantState = aeType; }
    void SetVelocityModifier(const NiPoint3A &arVelocity, float afTime);
    void ApplyVelocityMod();
    void SetRotationModifier(float afRotationMod, float afTime);
    float ApplyRotationModifier(float afOldRotation, float afDeltaTime);
    void ClearPush() {
        if (iPushCount) {
            PushDelta.setZero();
            iPushCount = 0;
        }
    }
    void AddPushDelta(const hkVector4f &arDelta) {
        PushDelta.add(arDelta);
        ++iPushCount;
    }
    void SetSupportBody(bhkNPCollisionObject *apSupportBody);
    bhkNPCollisionObject *GetSupportBody() const;
    void SetBumpedBody(bhkNPCollisionObject *apBumpedBody);
    bhkNPCollisionObject *GetBumpedBody() const;
    void SetBumpedCharacterController(bhkNPCollisionObject *apCollisionObj);
    bhkCharacterController *GetBumpedCharacterController() const;
    void SetCalculatePitch(bool abCalculatePitch) { bCalculatePitch = abCalculatePitch; }
    void ResetCalculatePitchTimer() { fCalculatePitchTimer = fCalculatePitchTimeOut; }
    bool QShouldCalulatePitch() const { return 0.0f < fCalculatePitchTimer && bCalculatePitch; }
    bool CalculatePitchAndRoll();
    void ApplyRotation(const hkQuaternionf &arRotZ, bool abForceWarp);
    void SetFakeSupport(bool abSupported) { bFakeSupport = abSupported; }
    bool QFakeSupport() const { return bFakeSupport; }
    void SetFakeSupportStart(const hkVector4f &arStartPos) { FakeSupportStart = arStartPos; }
    void GetFakeSupportStart(hkVector4f &arFakeSupportStart) const { arFakeSupportStart = FakeSupportStart; }
    bool CheckInsideOfObject();
    const BSBound &QCollisionBound() const;
    const BSBound &QBumperCollisionBound() const;
    const BSBound &QCurrentCollisionBound() const {
        if (bUseBumper)
            return BumperCollisionBound;
        return CollisionBound;
    }
    void SetSupportSurface(const hknpCharacterSurfaceInfo &);
    void ClearHurtfulHits();
    template <class T>
    void ForEachHurtfulHit(T &arVisitor) { DamageImpacts.ForEach(arVisitor); }
    void SetSizeFlag(CHARACTER_SIZE aeSize) { eSize = aeSize; }
    float QRadius() const { return fRadius; }
    float QDestRadius() const { return fDestRadius; }
    void SetDestRadius(float afDestRadius) { fDestRadius = afDestRadius; }
    SHAPE_TYPES QSizedShapeType() const { return eSizedShapeType; }
    void SetSizedShapeType(SHAPE_TYPES aeType) { eSizedShapeType = aeType; }
    const hknpCharacterSurfaceInfo &QSurfaceInfo() const { return SurfaceInfo; }
    void SetNoSim(bool abNoSim);
    static float QJumpMoveBase() { return fJumpMoveBase; }
    static float QJumpMoveMult() { return fJumpMoveMult; }
    static float QJumpFallVelocityMin() { return fJumpFallVelocityMin; }
    static float QMultipleStepSpeed();
    static float QMaxSlopeDefault() { return fMaxSlopeDefaultS; }
    static void SetMoveLimitMass(float afValue) { fMoveLimitMass = afValue; }
    static float QMoveLimitMass() { return fMoveLimitMass; }
    static void SetJumpMoveBase(float afValue) { fJumpMoveBase = afValue; }
    static void SetJumpMoveMult(float afValue) { fJumpMoveMult = afValue; }
    static void SetJumpFallVelocityMin(float afValue) { fJumpFallVelocityMin = afValue; }
    static void SetMultipleStepSpeed(float afValue) { fMultipleStepSpeedSquared = afValue; }
    static void *FindBSReference(unsigned int aiKey, const hknpBSWorld *apWorld, const hknpBodyId &arBodyId);
    static bool IsHurtfulBody(const hknpBody &arBody, const hknpMotion &arBodyMotion);
    static float GetMinHurtfulMass() { return fMinHurtfulMass; }
    static void SetMinHurtfulMass(float afValue) { fMinHurtfulMass = afValue; }
    static void SetGravFrictDampSpeed(float afSpeed) {
        if (0.0f < afSpeed)
            fGravFrictionDampSpeed = afSpeed;
    }
    static float QCharControllerWarpDistSqr();
    static bool CheckLayerForGoodPos(COL_LAYER aeLayer, const CheckGoodType &arCheckType);
    static bool GetUseCharRB() { return bUseCharacterRBS.Bool(); }
    static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
    void ProcessHurtfulBody(const hknpBodyId &arBodyId, const hkContactPoint &arContactPointC);
    void HandleBumpedCharacter(bhkCharacterController &arCharCon, const hkContactPoint &arContact);
    void HandleBumpedObject(const hknpCharacterObjectInteractionEvent &arInput, hknpCharacterObjectInteractionResult &arOutput);
    static unsigned int QBumperMaterial() { return uiBumperMaterialIDS; }
protected:
    static bhkCharacterController *GetCharController(const hknpBSWorld *apWorld, const hknpBodyId &arBodyId);
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    void Init(const bhkCharacterControllerCinfo &arInfo);
    void InitContext(bhkCharacterControllerCinfo *);
    void InitShapes(NiPoint3 &, float, float);
    void InitShapes(const bhkCharacterControllerCinfo &arInfo);
    void InitPhysicsSystem(const bhkCharacterControllerCinfo &arInfo) { InitPhysicsSystemImpl(arInfo); }
    void CreateBoundFromAABB(const hkAabb &arAABB, BSBound &arBound);
    bool SetShape(hknpShape *apShape, const hkVector4f &arPos) { return SetShapeImpl(apShape, arPos); }
    void SetSupportMaterial(const hknpCharacterProxy::Contact &arResultC);
    bool IsStep(const hknpCharacterProxy::Contact &arResult);
    static bool IsShapeConsideredPenetrating(const hknpBSWorld *apWorld, const hknpShape *apShape, bool abPenetrating, bool abStairsMaterialOnly, unsigned int auiShapeKey);
    static bool CheckLayerPenetration(COL_LAYER aeLayer);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
private:
    void FinishMove(const MoveData &arMoveData) { FinishMoveImpl(arMoveData); }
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
