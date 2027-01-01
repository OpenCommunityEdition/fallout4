#pragma once
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"

class BSFixedString;
struct IPipelineStageInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

struct IMovementHandlerAgent : public IPipelineStageInterface {
    virtual const BSFixedString & GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &) = 0;
    static const BSFixedString & QPipelineStage() { return StageString; }
    static const BSFixedString StageString;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
public:
    MovementHandlerAgent();
    virtual ~MovementHandlerAgent();
    virtual const BSFixedString & GetHandlerAgentType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
};
