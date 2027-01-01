#pragma once
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementagent.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
class NiPoint3;
class NiTransform;
struct IMovementState;
struct IPipelineStageInterface;

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
public:
    MovementStateTweener();
    virtual ~MovementStateTweener();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
private:
    virtual const IMovementState & GetBaseMovementState() const;
    virtual void DoGetLocation(NiPoint3 & arRetLocation) const;
    virtual void DoGetEulerAngles(NiPoint3 & arRetEulerAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3 & arOutRotationSpeed) const;
    virtual void DoGetMovementRotation(NiPoint3 & arRetMovementRotation) const;
    void MakeActorCCXform(NiTransform & arRetXForm) const;
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x20
};
