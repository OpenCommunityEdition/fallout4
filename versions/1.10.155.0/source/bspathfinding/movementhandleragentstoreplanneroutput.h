#pragma once
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/movementtypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas {
public:
    struct StateData {
        StateData() : Angle(NiPoint3::ZERO) {}
        MovementVector Translation;  // 0x0
        NiPoint3 Angle;  // 0x20
    };
    MovementHandlerAgentStorePlannerOutput();
    static const BSFixedString & QClassAgentType();
    static unsigned char QClassAgentSaveType();
private:
    virtual const BSFixedString & GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual float GetDesiredMovementSpeed() const;
    virtual void GetDesiredMovementAngle(NiPoint3 & arOutEuler) const;
    virtual void GetDesiredAngle(NiPoint3 & arOutEuler) const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    MovementHandlerAgentStorePlannerOutput::StateData State;  // 0x30
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x60
};
