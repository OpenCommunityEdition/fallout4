#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"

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
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController;
        bhkCharacterController *pOtherController;
    };
    struct AddDynamicBodyContactCmd {
        hknpCharacterRigidBody::ContactPointInfo ContactPoint;
        bhkCharRigidBodyController *pOtherController;
    };
    struct TriggerVolumeEventCmd {
        hknpBodyId TriggerBodyId;
        hknpBodyId OtherBodyId;
        hknpTriggerEvent::Status eStatus;
        hknpWorld *pPhysicsWorld;
    };
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd(const DeferredHkObjectInteractionsCmd &rhs);
        DeferredHkObjectInteractionsCmd() {}
        hknpCharacterProxy *pHkCharacterProxy;
        hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> ObjectInteractionsA;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> HandleBumpedCharacterCmdA;
        BSTArray<AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> AddDynamicBodyContactCmdA;
        BSTArray<TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> TriggerVolumeEventCmdA;
        BSTArray<DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredHkObjectInteractionsCmdA;
    };
    virtual ~bhkCharProxyManager();
    bool RegisterCharProxyController(bhkCharProxyController *apController);
    bool UnregisterCharProxyController(bhkCharProxyController *apController);
    bool IsCharProxyControllerRegistered(bhkCharProxyController *apController) const;
    void UnregisterAllCharProxyControllers();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph *apTaskGraphOut);
    virtual void BeforeWholePhysicsUpdate_FinishImpl();
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
protected:
    BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> ProxyControllersA;
    BSTHashMap<bhkCharProxyController *, unsigned int, BSTDefaultScatterTable> mProxyControllerIndex;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredCommandsA;
};
