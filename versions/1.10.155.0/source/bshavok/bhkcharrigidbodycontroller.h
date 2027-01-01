#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterpointcollector.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

class BSTArrayHeapAllocator;
class NiUpdateData;
class bhkCharRigidBodyControllerCinfo;
class bhkCharacterControllerCinfo;
class bhkNPCollisionObject;
class bhkNonSupportContactEvent;
class bhkWorld;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
class hknpBody;
class hknpShape;
class hknpSolverData;
struct MoveData;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T, class U> class BSTArray;
template <class T, class U> class hkArray;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class NiPointer;

class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    bhkCharRigidBodyControllerCinfo();
    virtual ~bhkCharRigidBodyControllerCinfo();
    bhkCharacterRigidBodyCinfo &QRigidBodyInfo() { return RBInfo; }
    const bhkCharacterRigidBodyCinfo &QRigidBodyInfo() const { return RBInfo; }
private:
    virtual float GetKeepDistanceImpl() const;
    virtual float GetContactAngleSensitivityImpl() const;
    virtual void SetContactAngleSensitivityImpl(float);
    virtual void SetPositionImpl(const hkVector4f &arPosC);
    virtual void SetOrientationImpl(const hkQuaternionf &arOrientationC);
    virtual float GetStepHeightMultiplier() const;
    bhkCharacterRigidBodyCinfo RBInfo;
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
public:
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkCharRigidBodyController(bhkCharRigidBodyControllerCinfo &arInfo);
    virtual ~bhkCharRigidBodyController();
    const bhkCharacterRigidBody &QCharacterRB() const;
    bhkCharacterRigidBody &QCharacterRB() { return CharRigidBody; }
    virtual void onPostSolve(hknpCharacterRigidBody *apCharacterRB);
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody *apCharacterRB, hknpCharacterRigidBody::ContactPointInfo &arContactInOut);
    void OnContactImpulseEvent(const hknpEventHandlerInput &arInput, const hknpEvent &arEvent);
    void BeforeWholePhysicsUpdate();
    void BetweenPhysicsCollideAndSolve(hknpSolverData &arCollideOut, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    void AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    void AddDynamicBodyContact(const hknpCharacterRigidBody::ContactPointInfo &arContact);
    virtual void UpdateWorldData(NiUpdateData &);
    virtual void CreateInstance(bhkWorld &arWorld);
    virtual void AddToWorld(bhkWorld &arWorld);
    virtual void RemoveFromWorld();
private:
    void Init(bhkCharRigidBodyControllerCinfo &arInfo);
    void SyncCharRB();
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo &arInfo);
    virtual hknpBodyId GetBodyIdImpl() const;
    virtual const hknpBody *GetBodyImpl() const;
    virtual bool SetShapeImpl(hknpShape *, const hkVector4f &);
    virtual void SetWorldImpl(bhkWorld *apNewWorld);
    virtual bhkWorld *GetWorldImpl() const;
    virtual float GetVDBAlpha() const;
    virtual float GetKeepDistanceImpl() const;
    virtual void SetPositionImpl(const hkVector4f &arPos, bool abApplyCenterOffset, bool abForceWarp);
    virtual void GetPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;
    virtual void GetPredictedPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;
    virtual void GetTransformImpl(hkTransformf &arTransform) const;
    virtual void SetTransformImpl(const hkTransformf &arTransformC);
    virtual void GetLinearVelocityImpl(hkVector4f &arLinVel) const;
    virtual void SetLinearVelocityImpl(const hkVector4f &arLinVelC);
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    virtual void FinishMoveImpl(const MoveData &);
    virtual void CheckSupportImpl();
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody *> &arColA);
    virtual bool CheckPenetrationImpl();
    virtual void RotateImpl(const hkTransformf &arTransf, bool abForceWarp);
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent> &arSink, bool abReceiveEvent);
    virtual void ClearPreviousStepCachedDataImpl();
    virtual bool HasPhysicsStepSubscriptionsImpl() const;
    virtual bool AddPhysicsStepSubscriptionsImpl();
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    virtual void ApplyMoveImmediately();
    virtual void ClearCollectorDataImpl();
    void CheckStickyCollisions();
    void PostCollide(hknpCharacterRigidBody *apCharacterRB, hknpSolverData *apCollideOut, hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &arNewContactPointsA, BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs);
    bhkCharacterRigidBody CharRigidBody;
    bhkCharacterPointCollector PointCollector;
};
