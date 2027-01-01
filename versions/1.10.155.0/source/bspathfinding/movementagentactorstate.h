#pragma once
#include "bspathfinding/imovementdebugrenderinginterface.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementsetstate.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class MovementParameters;
class MovementPlannerAgentReturnDataSmallDelta;
class NiPoint3A;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementAgentActorState : public MovementPlannerAgent, public IMovementSetState, public IMovementQueryState
#ifdef BETAVERSION
    , public IMovementDebugRenderingInterface
#endif
{
public:
    enum FACE_TARGET_PRIORITY {
        PRIORITY_NORMAL,
        PRIORITY_ALLOW_ROTATION,
    };
    enum STATE {
        STATE_MATCHING_FACE_TARGET,
        STATE_FACE_TARGET_MATCHED,
        STATE_FACE_TARGET_INACTIVE,
    };
    MovementAgentActorState();
    virtual ~MovementAgentActorState();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void SetFaceTarget(const BSPathingFaceTarget & arNewFaceTargetC, const float afMaxRotationSpeedMultC, const float afNormalizedRotationAccelerationC);
    virtual void SetFaceTarget(const BSPathingFaceTarget & arNewFaceTargetC);
    virtual const BSPathingFaceTarget & QFaceTarget() const;
    virtual bool CanIgnoreFaceTarget() const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
#ifdef BETAVERSION
    virtual IMovementDebugRenderingInterface *GetDebugRenderingInterface();
    virtual void EnableDebugRendering();
    virtual void DisableDebugRendering();
#endif
private:
    void ComputeOutputAngle(const NiPoint3A & arTargetAngle_WS, NiPoint3A & arOutputAngle_WS);
    BSPathingFaceTarget CurrentFaceTarget;  // 0x30
    unsigned int MyID;  // 0x4c
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x50
    MovementAgentActorState::STATE eState;  // 0x58
    BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> spParameters;  // 0x60
#ifdef BETAVERSION
    NiPointer<NiNode> spFaceTargetDebugGeometry;
#endif
    BSReadWriteLock Lock;  // 0x68
    MovementAgentActorState::FACE_TARGET_PRIORITY ePriority;  // 0x70
#ifdef BETAVERSION
private:
    void CreateDebugGeometry();
    void ClearDebugGeometry();
#endif
};
