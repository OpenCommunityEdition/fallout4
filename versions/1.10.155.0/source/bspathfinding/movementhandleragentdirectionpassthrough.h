#pragma once
#include "bspathfinding/imovementhandleragent.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentDirectionPassThrough : public MovementHandlerAgent {
public:
    MovementHandlerAgentDirectionPassThrough();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
};
