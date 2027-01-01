#pragma once
#include "bshavok/bhkautoworldmark.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

class NiPoint3;
class NiRTTI;
class bhkCharacterRigidBody;
class hkReferencedObject;
class hkStepInfo;
class hkVector4f;
class hknpBSCharacterRigidBody;
class hknpBSWorld;
class hknpBody;
class hknpCharacterRigidBodyListener;
class hknpSolverData;
class hknpWorld;
struct bhkCharacterRigidBodyCinfo;
struct hkContainerHeapAllocator;
struct hknpBodyId;
struct hknpCharacterRigidBodyCinfo;
struct hknpCharacterSurfaceInfo;
template <class T, class U> class BSTArray;

struct bhkCharacterRigidBodyCinfo : public hknpCharacterRigidBodyCinfo {
    bhkCharacterRigidBodyCinfo() {}
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSCharacterRigidBody);
    hknpBSCharacterRigidBody(const hknpCharacterRigidBodyCinfo &arInfo) :
        hknpCharacterRigidBody(arInfo),
        m_userData(0),
        m_subscribedToWorld(false),
        pDeferredCommands(0) {
        m_up.set(0.0f, 0.0f, 1.0f, 0.0f);
    }
    virtual ~hknpBSCharacterRigidBody();
    void *getUserData() const;
    void setUserData(void *apData) { m_userData = apData; }
    void setWorld(hknpBSWorld *apWorld);
    void setBodyId(hknpBodyId aBodyId) { m_bodyId = aBodyId; }
    virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo &stepInfo, hkArray<int, hkContainerHeapAllocator> &contactIndicesOut) const;
    virtual void getGround(const hkArray<int, hkContainerHeapAllocator> &contactIndices, hknpCharacterSurfaceInfo &ground) const;
    void addWorldSubscriptions();
    void removeWorldSubscriptions();
    bool getSubscribedToWorld() const { return m_subscribedToWorld; }
    void BetweenPhysicsCollideAndSolve(hknpWorld *, hknpSolverData *, hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &);
    static void BetweenPhysicsCollideAndSolve_Finish(const BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA);
    void setDeferredCommandsBuffer(bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds *apDeferredCommands) {
        pDeferredCommands = apDeferredCommands;
    }
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds *getDeferredCommandsBuffer() { return pDeferredCommands; }
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> StairContactA;
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
protected:
    void *m_userData;
    bool m_subscribedToWorld;
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds *pDeferredCommands;
};

class bhkCharacterRigidBody : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    bhkCharacterRigidBody(const bhkCharacterRigidBodyCinfo &);
    bhkCharacterRigidBody() {
        spCharRigidObject = 0;
        ++uiCountS;
    }
    virtual ~bhkCharacterRigidBody();
    hknpBSCharacterRigidBody *Gethk() const { return static_cast<hknpBSCharacterRigidBody *>(spCharRigidObject.val()); }
    void Init(const bhkCharacterRigidBodyCinfo &arInfo);
    const hknpBSWorld *GetWorld() const {
        hknpBSCharacterRigidBody *pBody = Gethk();
        return pBody ? static_cast<const hknpBSWorld *>(pBody->m_world) : 0;
    }
    hknpBSWorld *AccessWorld() const {
        hknpBSCharacterRigidBody *pBody = Gethk();
        return pBody ? static_cast<hknpBSWorld *>(pBody->m_world) : 0;
    }
    hknpBSCharacterRigidBody *QCharRigidObject() const { return static_cast<hknpBSCharacterRigidBody *>(spCharRigidObject.val()); }
    const hkVector4f &GethkPosition() const;
    void GetPosition(NiPoint3 &arPos) const;
    void SetPosition(const NiPoint3 &arPos);
    void SetPosition(const hkVector4f &arPos) {
        hknpBSCharacterRigidBody *pBody = Gethk();
        if (pBody) {
            bhkAutoWorldMark Mark(static_cast<const hknpBSWorld *>(pBody->m_world), bhkAutoWorldMark::Write);
            pBody->setPosition(arPos);
            pBody->m_manifold.clear();
            if (pBody->m_world)
                pBody->m_world->rebuildBodyCollisionCaches(pBody->m_bodyId);
        }
    }
    const hkVector4f &GethkLinearVelocity() const {
        hknpBSCharacterRigidBody *pBody = Gethk();
        return pBody ? pBody->getLinearVelocity() : hkVector4f::getZero();
    }
    void GetLinearVelocity(NiPoint3 &arVel) const;
    void SetLinearVelocity(const NiPoint3 &arVel, float afTimeStep);
    void SetLinearVelocity(const hkVector4f &arVel, float afTimeStep);
    hknpBodyId GetBodyId() const {
        hknpBSCharacterRigidBody *pBody = Gethk();
        return pBody ? pBody->m_bodyId : hknpBodyId(hknpBodyId::INVALID);
    }
    const hknpBody *GetSimulatedBody() const {
        hknpBSCharacterRigidBody *pBody = Gethk();
        return pBody ? &pBody->getSimulatedBody() : 0;
    }
    void CheckSupport(const hkStepInfo &arStepInfo, hknpCharacterSurfaceInfo &arGround) { Gethk()->checkSupport(arStepInfo, arGround); }
    void SetListener(hknpCharacterRigidBodyListener *apListener) {
        hkReferencedObject *pCharRigidObject = spCharRigidObject;
        if (pCharRigidObject)
            static_cast<hknpCharacterRigidBody *>(pCharRigidObject)->setListener(apListener);
    }
    bhkCharacterRigidBody *Getbhk(hknpCharacterRigidBody *);
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo &arContactPoint, hknpSolverData *apSolverData, hknpBodyId aBodyId);
    static const NiRTTI ms_RTTI;
private:
    static unsigned int uiCountS;
    hkRefPtr<hkReferencedObject> spCharRigidObject;
};
