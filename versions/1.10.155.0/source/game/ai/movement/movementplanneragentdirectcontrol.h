#pragma once
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/movementtypes.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
class NiPoint3;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    const NiPoint3 & GetTargetDirection() const;
    float GetTargetSpeed() const;
    void SetTargetDirection(const NiPoint3 & arTargetDirection);
    void SetTargetSpeed(float afTargetSpeedMult);
    void SetTargetAngle(const NiPoint3 & arTargetAngle);
    void ClearTargetMovement();
    virtual const BSPathingFaceTarget & QFaceTarget() const;
    virtual bool CanIgnoreFaceTarget() const;
private:
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x28
    BSReadWriteLock Lock;  // 0x30
    MovementVector TargetVector;  // 0x40
    BSPathingFaceTarget Target;  // 0x60
};
