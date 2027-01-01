#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementhandleragent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class TESObjectREFR;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
template <int T, int U> class BSUntypedPointerHandle;

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
public:
    struct StateData {
        enum TRANSITION_STATE {
            TS_IDLE,
            TS_IN_FIRST_TRANSITION,
            TS_FIRST_TRANSITION_DONE,
        };
        StateData()
            : eTransitionState(static_cast<TRANSITION_STATE>(0)), vLastDelta(NiPoint3::ZERO), vLastRotationDelta(NiPoint3::ZERO),
              vThisDelta(NiPoint3::ZERO), vThisRotationDelta(NiPoint3::ZERO) {}
        MovementHandlerAgentAnimationDriven::StateData::TRANSITION_STATE eTransitionState;  // 0x0
        NiPoint3 vLastDelta;  // 0x4
        NiPoint3 vLastRotationDelta;  // 0x10
        NiPoint3 vThisDelta;  // 0x1c
        NiPoint3 vThisRotationDelta;  // 0x28
    };
    MovementHandlerAgentAnimationDriven();
    virtual ~MovementHandlerAgentAnimationDriven();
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
    MovementHandlerAgentAnimationDriven::StateData State;  // 0x20
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x58
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;  // 0x60
};
