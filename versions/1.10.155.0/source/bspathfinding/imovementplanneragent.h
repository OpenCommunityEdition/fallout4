#pragma once
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"

class BSFixedString;
class MovementPlannerAgentReturnDataSmallDelta;
struct IPipelineStageInterface;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;

struct IMovementPlannerAgent : public IPipelineStageInterface {
    virtual const BSFixedString & GetPlannerAgentType() const = 0;
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &) = 0;
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &) = 0;
    static const BSFixedString & QPipelineStage() { return StageString; }
    static const BSFixedString StageString;
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
    virtual ~MovementPlannerAgent();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual const BSFixedString & GetPlannerAgentType() const;
};
