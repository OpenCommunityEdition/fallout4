#pragma once
#include "bspathfinding/imovementhandleragent.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentAnglePassThrough : public MovementHandlerAgent {
public:
    MovementHandlerAgentAnglePassThrough();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
};
