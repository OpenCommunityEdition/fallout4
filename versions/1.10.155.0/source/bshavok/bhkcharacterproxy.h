#pragma once
#include "bshavok/bhkcharacterpointcollector.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

class BSTArrayHeapAllocator;
class CFilter;
class NiPoint3;
class NiRTTI;
class bhkCharacterProxy;
class bhkNPCollisionObject;
class hkReferencedObject;
class hkStepInfo;
class hkTransformf;
class hkVector4f;
class hknpBSCharacterProxy;
class hknpBSWorld;
class hknpBody;
class hknpCharacterProxyListener;
struct hkContainerHeapAllocator;
struct hkSurfaceConstraintInfo;
struct hknpBodyId;
struct hknpCharacterProxyCinfo;
struct hknpCharacterSurfaceInfo;
template <class T, class U> class BSTArray;
template <class T, class U> class hkArray;
template <class T> class NiPointer;

class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSCharacterProxy(const hknpCharacterProxyCinfo & arInfo);
    virtual ~hknpBSCharacterProxy();
    void * getUserData() const;
    void setUserData(void * apData);
    void resetLastDisplacement();
    void getCinfo(hknpCharacterProxyCinfo &);
    void setTransform(const hkTransformf & transform);
    void syncBodyTransform();
    float getKeepDistance();
    void clearManifold();
    void validateManifold();
    void clearOverlappingTriggers();
    void setMaxCastIterations(int aiMaxCastIterations);
    float getMaxCharacterSpeedForSolver() const;
    void createConstraintsFromManifold(float timeTravelled, hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator> & constraints);
    void setWorld(hknpBSWorld * apWorld);
    bool getSubscribedToWorld() const;
    void removeWorldSubscriptions();
    void addWorldSubscriptions();
    void syncBody();
    void setCollisionFilterInfo(CFilter aiFilter);
    CFilter getCollisionFilterInfo() const;
    void setBodyId(hknpBodyId aBodyId);
    void RemoveEntityListeners();
protected:
    void * m_userData;  // 0x130
    bool m_subscribedToWorld;  // 0x138
};

class bhkCharacterProxy : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    bhkCharacterProxy();
    virtual ~bhkCharacterProxy();
    hknpBSCharacterProxy * Gethk() const;
    hknpCharacterProxy * operator*() const;
    void Init(const hknpCharacterProxyCinfo & arInfo);
    const hknpBSWorld * GethknpBSWorld() const;
    hknpBSWorld * GethknpBSWorldRw() const;
    void CleanUp();
    const hkVector4f & GethkPosition() const;
    void GetPosition(NiPoint3 & arPos) const;
    void SetPosition(const NiPoint3 & arPos);
    void SetPosition(const hkVector4f & arPos);
    const hkVector4f & GethkLinearVelocity() const;
    void GetLinearVelocity(NiPoint3 & arVel) const;
    void SetLinearVelocity(const NiPoint3 & arVel);
    void SetLinearVelocity(const hkVector4f & arVel);
    hknpBodyId GethkBodyId() const;
    const hknpBody * GethkBody() const;
    void CheckSupport(const hkVector4f & arDirection, hknpCharacterSurfaceInfo & arGround);
    void AddCharacterProxyListener(hknpCharacterProxyListener * apListener);
    void RemoveCharacterProxyListener(hknpCharacterProxyListener * apListener);
    bhkCharacterProxy * Getbhk(const hknpBodyId &);
    bhkCharacterProxy * Getbhk(hknpCharacterProxy *);
    void Integrate(hkStepInfo & arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> * apObjectInteractionsOut);
    void SyncCharCollectorBodyId();
    void GatherCollectorCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> & arColObjA) const;
    void ClearCollectorCollisionData();
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    hkRefPtr<hkReferencedObject> spProxyNP;  // 0x10
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;  // 0x20
};
