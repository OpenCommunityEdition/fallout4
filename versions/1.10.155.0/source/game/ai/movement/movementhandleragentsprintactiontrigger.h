#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementinterface.h"

class Actor;
class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
template <int T, int U> class BSUntypedPointerHandle;

class IMovementSetSprinting : public IMovementInterface {
public:
    virtual void SetSprinting(bool) = 0;
    virtual bool GetWantSprinting() const = 0;
    virtual void SetCrippled(bool) = 0;
    virtual bool CanSprint() const = 0;
    IMovementSetSprinting() {}
    virtual ~IMovementSetSprinting() {}

    static const BSFixedString &QClassType() {
        static BSFixedString typeString("IMovementSetSprinting");
        return typeString;
    }
};

class MovementHandlerAgentSprintActionTrigger : public MovementHandlerAgent, public IMovementSetSprinting {
public:
    enum SPRINT_AGENT_STATE {
        SEND_EVENTS,
        DONT_SEND_EVENTS,
    };
    MovementHandlerAgentSprintActionTrigger();
    virtual ~MovementHandlerAgentSprintActionTrigger();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual void Activate();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void SetSprinting(bool abSprinting);
    virtual bool GetWantSprinting() const;
    virtual void SetCrippled(bool abCrippled);
    bool GetIsSprinting() const;
    virtual bool CanSprint() const;
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    void DoSprintAction(bool abSprint);
    bool GetWantSprintingInternal() const;
    unsigned int MyID;  // 0x28
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x2c
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x30
    MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE eState;  // 0x38
    bool bWantSprinting;  // 0x3c
    bool bCrippled;  // 0x3d
};
