#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodycinfo.h"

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
    bhkCharacterRigidBodyCinfo();
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSCharacterRigidBody(const hknpCharacterRigidBodyCinfo & arInfo);
    virtual ~hknpBSCharacterRigidBody();
    void * getUserData() const;
    void setUserData(void * apData);
    void setWorld(hknpBSWorld * apWorld);
    void setBodyId(hknpBodyId aBodyId);
    virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo & stepInfo, hkArray<int, hkContainerHeapAllocator> & contactIndicesOut) const;
    virtual void getGround(const hkArray<int, hkContainerHeapAllocator> & contactIndices, hknpCharacterSurfaceInfo & ground) const;
    void addWorldSubscriptions();
    void removeWorldSubscriptions();
    bool getSubscribedToWorld() const;
    void BetweenPhysicsCollideAndSolve(hknpWorld *, hknpSolverData *, hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> &);
    static void BetweenPhysicsCollideAndSolve_Finish(const BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> * apDeferredCommandsA);
    void setDeferredCommandsBuffer(bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds * apDeferredCommands);
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds * getDeferredCommandsBuffer();
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> StairContactA;  // 0x80
    hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;  // 0x90
protected:
    void * m_userData;  // 0xa0
    bool m_subscribedToWorld;  // 0xa8
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds * pDeferredCommands;  // 0xb0
};

class bhkCharacterRigidBody : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    bhkCharacterRigidBody(const bhkCharacterRigidBodyCinfo &);
    bhkCharacterRigidBody();
    virtual ~bhkCharacterRigidBody();
    hknpBSCharacterRigidBody * Gethk() const;
    void Init(const bhkCharacterRigidBodyCinfo & arInfo);
    const hknpBSWorld * GetWorld() const;
    hknpBSWorld * AccessWorld() const;
    hknpBSCharacterRigidBody * QCharRigidObject() const;
    const hkVector4f & GethkPosition() const;
    void GetPosition(NiPoint3 & arPos) const;
    void SetPosition(const NiPoint3 & arPos);
    void SetPosition(const hkVector4f & arPos);
    const hkVector4f & GethkLinearVelocity() const;
    void GetLinearVelocity(NiPoint3 & arVel) const;
    void SetLinearVelocity(const NiPoint3 & arVel, float afTimeStep);
    void SetLinearVelocity(const hkVector4f & arVel, float afTimeStep);
    hknpBodyId GetBodyId() const;
    const hknpBody * GetSimulatedBody() const;
    void CheckSupport(const hkStepInfo & arStepInfo, hknpCharacterSurfaceInfo & arGround);
    void SetListener(hknpCharacterRigidBodyListener * apListener);
    bhkCharacterRigidBody * Getbhk(hknpCharacterRigidBody *);
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo & arContactPoint, hknpSolverData * apSolverData, hknpBodyId aBodyId);
    static const NiRTTI ms_RTTI;
private:
    static unsigned int uiCountS;
    hkRefPtr<hkReferencedObject> spCharRigidObject;  // 0x10
};
