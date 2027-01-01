#pragma once
#include "bshavok/bhkcollisionfilter.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxyinternals.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkcharacterpointcollector.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSCharacterProxy);
    hknpBSCharacterProxy(const hknpCharacterProxyCinfo &arInfo) : hknpCharacterProxy(arInfo), m_userData(0), m_subscribedToWorld(false) {
        m_up.set(0.0f, 0.0f, 1.0f, 0.0f);
    }
    virtual ~hknpBSCharacterProxy();
    void *getUserData() const;
    void setUserData(void *apData) { m_userData = apData; }
    void resetLastDisplacement() { m_lastDisplacement.setZero(); }
    void getCinfo(hknpCharacterProxyCinfo &);
    void setTransform(const hkTransformf &transform) {
        m_transform = transform;
        syncBodyTransform();
    }
    void syncBodyTransform() {
        if (m_world)
            getInternals(this)->updatePhantom();
    }
    float getKeepDistance() { return m_keepDistance; }
    void clearManifold() { m_manifold.clear(); }
    void validateManifold() { getInternals(this)->validateManifold(); }
    void clearOverlappingTriggers() {
        hknpCharacterProxyInternals *pInternals = getInternals(this);
        hkLocalArray<TriggerShape> hits(0);
        pInternals->updateOverlappingTriggers(hits);
    }
    void setMaxCastIterations(int aiMaxCastIterations) { m_maxCastIterations = aiMaxCastIterations; }
    float getMaxCharacterSpeedForSolver() const { return m_maxCharacterSpeedForSolver; }
    void createConstraintsFromManifold(float timeTravelled, hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator> &constraints) {
        getInternals(this)->createConstraintsFromManifold(timeTravelled, constraints);
    }
    void setWorld(hknpBSWorld *apWorld) {
        if (m_world != apWorld) {
            if (m_world) {
                removeWorldSubscriptions();
                m_world->removeReference();
            }
            m_world = apWorld;
            if (m_world)
                m_world->addReference();
        }
    }
    bool getSubscribedToWorld() const { return m_subscribedToWorld; }
    void removeWorldSubscriptions() {
        if (m_world) {
            if (m_subscribedToWorld)
                m_subscribedToWorld = false;
        }
    }
    void addWorldSubscriptions() {
        if (m_world) {
            if (!m_subscribedToWorld)
                m_subscribedToWorld = true;
        }
    }
    void syncBody() {
        if (m_world && m_bodyId.isValid()) {
            m_collisionFilterInfo = m_world->getBody(m_bodyId).m_collisionFilterInfo;
            addCharacterProperty();
        } else {
            m_collisionFilterInfo = 0;
        }
    }
    void setCollisionFilterInfo(CFilter aiFilter) { m_collisionFilterInfo = aiFilter.uiFilter; }
    CFilter getCollisionFilterInfo() const { return m_collisionFilterInfo; }
    void setBodyId(hknpBodyId aBodyId) { m_bodyId = aBodyId; }
    void RemoveEntityListeners();
protected:
    void *m_userData;
    bool m_subscribedToWorld;
};

class bhkCharacterProxy : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    bhkCharacterProxy() : m_ignoredCollisionStartCollector(hknpBodyId::INVALID, 0, 0) { ++iCount; }
    virtual ~bhkCharacterProxy();
    hknpBSCharacterProxy *Gethk() const { return static_cast<hknpBSCharacterProxy *>(spProxyNP.val()); }
    hknpCharacterProxy * operator*() const;
    void Init(const hknpCharacterProxyCinfo &arInfo);
    const hknpBSWorld *GethknpBSWorld() const;
    hknpBSWorld *GethknpBSWorldRw() const;
    void CleanUp();
    const hkVector4f &GethkPosition() const {
        hknpBSCharacterProxy *pProxy = Gethk();
        return pProxy ? pProxy->getTransform().getTranslation() : hkVector4f::getZero();
    }
    void GetPosition(NiPoint3 &arPos) const;
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const hkVector4f &arPos) {
        hknpBSCharacterProxy *pProxy = Gethk();
        if (pProxy) {
            bhkAutoWorldMark Mark(static_cast<const hknpBSWorld *>(pProxy->getWorld()), bhkAutoWorldMark::Write);
            pProxy->setPosition(arPos);
            pProxy->syncBodyTransform();
            Gethk()->resetLastDisplacement();
            pProxy->clearManifold();
        }
    }
    const hkVector4f &GethkLinearVelocity() const {
        hknpBSCharacterProxy *pProxy = Gethk();
        return pProxy ? pProxy->getLinearVelocity() : hkVector4f::getZero();
    }
    void GetLinearVelocity(NiPoint3 &arVel) const;
    void SetLinearVelocity(const NiPoint3 &arVel);
    void SetLinearVelocity(const hkVector4f &arVel) {
        hknpBSCharacterProxy *pProxy = Gethk();
        if (pProxy)
            pProxy->setLinearVelocity(arVel);
    }
    hknpBodyId GethkBodyId() const {
        hknpBSCharacterProxy *pProxy = Gethk();
        return pProxy ? pProxy->getPhantom() : hknpBodyId(hknpBodyId::INVALID);
    }
    const hknpBody *GethkBody() const;
    void CheckSupport(const hkVector4f &arDirection, hknpCharacterSurfaceInfo &arGround);
    void AddCharacterProxyListener(hknpCharacterProxyListener *apListener) {
        hkReferencedObject *pProxyNP = spProxyNP;
        if (pProxyNP)
            static_cast<hknpCharacterProxy *>(pProxyNP)->addListener(apListener);
    }
    void RemoveCharacterProxyListener(hknpCharacterProxyListener *apListener) {
        hkReferencedObject *pProxyNP = spProxyNP;
        if (pProxyNP)
            static_cast<hknpCharacterProxy *>(pProxyNP)->removeListener(apListener);
    }
    bhkCharacterProxy *Getbhk(const hknpBodyId &);
    bhkCharacterProxy *Getbhk(hknpCharacterProxy *);
    void Integrate(hkStepInfo &arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *apObjectInteractionsOut);
    void SyncCharCollectorBodyId();
    void GatherCollectorCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> &arColObjA) const;
    void ClearCollectorCollisionData();
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    hkRefPtr<hkReferencedObject> spProxyNP;
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;
};
