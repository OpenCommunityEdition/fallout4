#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class BSTArrayHeapAllocator;
class bhkCharRigidBodyController;
class bhkCharacterController;
class hknpCharacterRigidBody;
class hknpSolverData;
struct hkTaskGraph;
template <class T, class U> struct BSTDefaultScatterTable;

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    struct AddConstraintImmediateCmd {
        hkContactPoint ContactPoint;  // 0x0
        hknpSolverData * pSolverData;  // 0x20
        hknpBodyId BodyId;  // 0x28
        hknpBodyId OtherBodyId;  // 0x2c
        float MaterialFriction;  // 0x30
    };
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody * pCharRb;  // 0x0
        hkVector4f LinearVel;  // 0x10
        float TimeStep;  // 0x20
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;  // 0x0
        bhkCharacterController * pMyController;  // 0x20
        bhkCharacterController * pOtherController;  // 0x28
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> SetCharRBLinVelCmdA;  // 0x0
        BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> AddConstraintImmCmdA;  // 0x18
        BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> HandleBumpedCharacterCmdA;  // 0x30
    };
    virtual ~bhkCharRigidBodyManager();
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController * apController);
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController * apController);
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController * apController) const;
    void UnregisterAllCharRigidBodyControllers();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int, hkTaskGraph *, hknpSolverData *, float, float);
    virtual void BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData *, float, float);
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
protected:
    BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator> RigidBodyControllersA;  // 0x10
    BSTHashMap<bhkCharRigidBodyController *, unsigned int, BSTDefaultScatterTable> mRigidBodyControllerIndex;  // 0x28
    BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredCommandsA;  // 0x58
};
