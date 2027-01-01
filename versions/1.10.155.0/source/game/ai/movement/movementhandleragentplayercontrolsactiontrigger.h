#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/imovementhandleragent.h"

class Actor;
class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
template <int T, int U> class BSUntypedPointerHandle;

class MovementHandlerAgentPlayerControlsActionTrigger : public MovementHandlerAgent {
public:
    MovementHandlerAgentPlayerControlsActionTrigger();
    virtual ~MovementHandlerAgentPlayerControlsActionTrigger();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > MyHandle;  // 0x20
};
