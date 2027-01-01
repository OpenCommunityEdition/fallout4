#pragma once
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"

class BSFixedString;
struct IPipelineStageInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

struct IMovementTweenerAgent : public IPipelineStageInterface {
    virtual const BSFixedString & GetTweenerAgentType() const = 0;
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &) = 0;
    static const BSFixedString & QPipelineStage() { return StageString; }
    static const BSFixedString StageString;
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent();
    virtual ~MovementTweenerAgent();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual const BSFixedString & GetTweenerAgentType() const;
};
