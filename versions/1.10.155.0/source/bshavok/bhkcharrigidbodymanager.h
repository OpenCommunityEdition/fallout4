#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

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
        hkContactPoint ContactPoint;
        hknpSolverData *pSolverData;
        hknpBodyId BodyId;
        hknpBodyId OtherBodyId;
        float MaterialFriction;
    };
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody *pCharRb;
        hkVector4f LinearVel;
        float TimeStep;
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController;
        bhkCharacterController *pOtherController;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> SetCharRBLinVelCmdA;
        BSTArray<AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> AddConstraintImmCmdA;
        BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator> HandleBumpedCharacterCmdA;
    };
    virtual ~bhkCharRigidBodyManager();
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController *apController);
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController *apController);
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController *apController) const;
    void UnregisterAllCharRigidBodyControllers();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void BetweenPhysicsCollideAndSolve_GenerateGraphImpl(int, hkTaskGraph *, hknpSolverData *, float, float);
    virtual void BetweenPhysicsCollideAndSolve_FinishImpl(hknpSolverData *, float, float);
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
protected:
    BSTArray<bhkCharRigidBodyController *, BSTArrayHeapAllocator> RigidBodyControllersA;
    BSTHashMap<bhkCharRigidBodyController *, unsigned int, BSTDefaultScatterTable> mRigidBodyControllerIndex;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> DeferredCommandsA;
};
