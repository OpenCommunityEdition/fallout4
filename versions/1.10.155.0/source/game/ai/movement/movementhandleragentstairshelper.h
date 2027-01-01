#pragma once
#include "bspathfinding/imovementhandleragent.h"

class Actor;
class BSFixedString;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentStairsHelper : public MovementHandlerAgent {
public:
    MovementHandlerAgentStairsHelper();
    virtual ~MovementHandlerAgentStairsHelper();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
private:
    Actor * pActor;  // 0x20
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x28
};
