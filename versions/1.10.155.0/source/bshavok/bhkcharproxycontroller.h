#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhkcharproxymanager.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxycinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

class BSTArrayHeapAllocator;
class CFilter;
class bhkCharProxyController;
class bhkCharProxyControllerCinfo;
class bhkCharacterControllerCinfo;
class bhkNPCollisionObject;
class bhkNonSupportContactEvent;
class bhkWorld;
class hkContactPoint;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
class hknpBSWorld;
class hknpBody;
class hknpShape;
struct MoveData;
struct hkContainerHeapAllocator;
struct hkSimplexSolverInput;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
template <class T, class U> class BSTArray;
template <class T, class U> class hkArray;
template <class T> class BSScrapArray;
template <class T> class BSTEventSink;
template <class T> class NiPointer;

class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    bhkCharProxyControllerCinfo();
    virtual ~bhkCharProxyControllerCinfo();
    const hknpCharacterProxyCinfo & QProxyInfo() const;
    void SetShape(hknpShape * apShape);
    void SetWorld(hknpBSWorld *);
private:
    virtual float GetKeepDistanceImpl() const;
    virtual float GetContactAngleSensitivityImpl() const;
    virtual void SetContactAngleSensitivityImpl(float afAngleSensitivity);
    virtual void SetPositionImpl(const hkVector4f & arPosC);
    virtual void SetOrientationImpl(const hkQuaternionf & arOrientationC);
    virtual float GetStepHeightMultiplier() const;
    hknpCharacterProxyCinfo ProxyInfo;  // 0xa0
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    bhkCharProxyController(bhkCharProxyControllerCinfo & arInfo);
    virtual ~bhkCharProxyController();
    virtual void CreateInstance(bhkWorld & arWorld);
    virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
    virtual void AddToWorld(bhkWorld & arWorld);
    virtual void RemoveFromWorld();
    virtual void processConstraintsCallback(const hknpCharacterProxy * apProxy, const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> & arManifold, hkSimplexSolverInput & arInput);
    virtual void contactAddedCallback(const hknpCharacterProxy *, const hknpCharacterProxy::Contact &);
    virtual void contactRemovedCallback(const hknpCharacterProxy *, const hknpCharacterProxy::Contact &);
    virtual void objectInteractionCallback(hknpCharacterProxy *, const hknpCharacterObjectInteractionEvent &, hknpCharacterObjectInteractionResult &);
    virtual void characterInteractionCallback(hknpCharacterProxy *, hknpCharacterProxy *, const hkContactPoint &);
    virtual void triggerVolumeInteractionCallback(const hknpCharacterProxy *, hknpBodyId, unsigned int, hknpTriggerEvent::Status);
    void BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> * apDeferredReleaseColObjs);
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    static void BeforeWholePhysicsUpdate_Finish(const BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> * apDeferredCommandsA);
    void AfterWholePhysicsUpdate();
    void ClearOverlappingTriggers();
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> > & arProxyA);
    void setDeferredCommandsBuffer(bhkCharProxyManager::ThreadLocalCharRBDeferredCmds * apDeferredCommands);
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds * getDeferredCommandsBuffer();
private:
    void Init(bhkCharProxyControllerCinfo & arInfo);
    void SyncProxy();
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo & arInfo);
    virtual hknpBodyId GetBodyIdImpl() const;
    virtual const hknpBody * GetBodyImpl() const;
    virtual bool SetShapeImpl(hknpShape *, const hkVector4f &);
    virtual void SetWorldImpl(bhkWorld * apNewWorld);
    virtual bhkWorld * GetWorldImpl() const;
    virtual float GetVDBAlpha() const;
    virtual float GetKeepDistanceImpl() const;
    virtual void SetPositionImpl(const hkVector4f &, bool, bool);
    virtual void GetPositionImpl(hkVector4f & arPos, bool abApplyCenterOffset) const;
    virtual void GetPredictedPositionImpl(hkVector4f & arPos, bool abApplyCenterOffset) const;
    virtual void GetTransformImpl(hkTransformf & arTransform) const;
    virtual void SetTransformImpl(const hkTransformf & arTransformC);
    virtual void GetLinearVelocityImpl(hkVector4f & arLinVel) const;
    virtual void SetLinearVelocityImpl(const hkVector4f & arLinVelC);
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> * apDeferredReleaseColObjs);
    virtual void FinishMoveImpl(const MoveData & arMoveData);
    virtual void CheckSupportImpl();
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody *> & arColA);
    virtual bool CheckPenetrationImpl();
    virtual void RotateImpl(const hkTransformf &, bool);
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent> & arSink, bool abReceiveEvent);
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void ApplyMoveImmediately();
    virtual bool HasPhysicsStepSubscriptionsImpl() const;
    virtual bool AddPhysicsStepSubscriptionsImpl();
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    virtual void ClearCollectorDataImpl();
    hkVector4f CachedPredictedPosition;  // 0x460
    bhkCharacterProxy Proxy;  // 0x470
    unsigned int NoSupportShapeKey;  // 0x8b0
    bool bNoStairFixup;  // 0x8b4
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds * pDeferredCommands;  // 0x8b8
};
