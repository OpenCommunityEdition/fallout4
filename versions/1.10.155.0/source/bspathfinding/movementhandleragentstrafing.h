#pragma once
#include "bspathfinding/imovementhandleragent.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentStrafing : public MovementHandlerAgent {
public:
    MovementHandlerAgentStrafing();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
};
