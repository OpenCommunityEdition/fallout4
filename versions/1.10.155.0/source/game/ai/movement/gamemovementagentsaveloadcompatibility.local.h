#pragma once
#include "bspathfinding/movementagent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
struct IPipelineStageInterface;

namespace `anonymous-namespace' {

class MovementPlannerAgentHorseControlsLoadScrapper : public MovementAgent {
public:
    MovementPlannerAgentHorseControlsLoadScrapper();
    virtual ~MovementPlannerAgentHorseControlsLoadScrapper();
    static const BSFixedString & QClassAgentType();
    virtual const BSFixedString & GetAgentType() const;
    static unsigned char QClassAgentSaveType();
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void LoadGame(BSPathingStreamRead &);
};

class MovementPlannerAgentKeepOffsetLoadScrapper : public MovementAgent {
public:
    struct KeepOffsetParams {
        NiPoint3 Translation;  // 0x0
        NiPoint3 EulerAngles;  // 0xc
        float fCatchUpRadius;  // 0x18
        float fFollowRadius;  // 0x1c
    };
    MovementPlannerAgentKeepOffsetLoadScrapper();
    virtual ~MovementPlannerAgentKeepOffsetLoadScrapper();
    static const BSFixedString & QClassAgentType();
    virtual const BSFixedString & GetAgentType() const;
    static unsigned char QClassAgentSaveType();
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void LoadGame(BSPathingStreamRead &);
};

}  // namespace `anonymous-namespace'
