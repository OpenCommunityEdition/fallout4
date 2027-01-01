#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"

class BSTArrayHeapAllocator;
class bhkCharProxyController;
class bhkCharRigidBodyController;
class bhkCharacterController;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkTaskGraph;
template <class T, class U> struct BSTDefaultScatterTable;

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;  // 0x0
        bhkCharacterController * pMyController;  // 0x20
        bhkCharacterController * pOtherController;  // 0x28
    };
    struct AddDynamicBodyContactCmd {
        hknpCharacterRigidBody::ContactPointInfo ContactPoint;  // 0x0
        bhkCharRigidBodyController * pOtherController;  // 0x40
    };
    struct TriggerVolumeEventCmd {
        hknpBodyId TriggerBodyId;  // 0x0
        hknpBodyId OtherBodyId;  // 0x4
        hknpTriggerEvent::Status eStatus;  // 0x8
        hknpWorld * pPhysicsWorld;  // 0x10
    };
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd(const bhkCharProxyManager::DeferredHkObjectInteractionsCmd & rhs);
        DeferredHkObjectInteractionsCmd();
        hknpCharacterProxy * pHkCharacterProxy;  // 0x0
        hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> ObjectInteractionsA;  // 0x8
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> HandleBumpedCharacterCmdA;  // 0x0
        BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> AddDynamicBodyContactCmdA;  // 0x18
        BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> TriggerVolumeEventCmdA;  // 0x30
        BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredHkObjectInteractionsCmdA;  // 0x48
    };
    virtual ~bhkCharProxyManager();
    bool RegisterCharProxyController(bhkCharProxyController * apController);
    bool UnregisterCharProxyController(bhkCharProxyController * apController);
    bool IsCharProxyControllerRegistered(bhkCharProxyController * apController) const;
    void UnregisterAllCharProxyControllers();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph * apTaskGraphOut);
    virtual void BeforeWholePhysicsUpdate_FinishImpl();
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
protected:
    BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> ProxyControllersA;  // 0x10
    BSTHashMap<bhkCharProxyController *, unsigned int, BSTDefaultScatterTable> mProxyControllerIndex;  // 0x28
    BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredCommandsA;  // 0x58
};
