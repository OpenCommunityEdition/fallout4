#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementhandleragent.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class TESObjectREFR;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
template <int T, int U> class BSUntypedPointerHandle;

class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
    struct StateData {
        enum TRANSITION_STATE {
            TS_IDLE,
            TS_IN_FIRST_TRANSITION,
            TS_FIRST_TRANSITION_DONE,
        };
        StateData() : eTransitionState(static_cast<TRANSITION_STATE>(0)) {}
        MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE eTransitionState;  // 0x0
    };
    MovementHandlerAgentGraphDrivenAnimationDriven();
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
    virtual void Activate();
    virtual void Deactivate();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    MovementHandlerAgentGraphDrivenAnimationDriven::StateData State;  // 0x20
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x28
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;  // 0x30
};
