#pragma once
#include "bspathfinding/movementagent.h"

class BSFixedString;
class BSPathingStreamRead;
struct IPipelineStageInterface;

namespace `anonymous-namespace' {

class MovementHandlerAgentAngleControllerLoadScrapper : public MovementAgent {
public:
    MovementHandlerAgentAngleControllerLoadScrapper();
    virtual ~MovementHandlerAgentAngleControllerLoadScrapper();
    static const BSFixedString & QClassAgentType();
    virtual const BSFixedString & GetAgentType() const;
    static unsigned char QClassAgentSaveType();
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void LoadGame(BSPathingStreamRead &);
};

class MovementHandlerAgentLargeDeltaLoadScrapper : public MovementAgent {
public:
    enum LARGE_DELTA_STATE {
        IDLE,
    };
    MovementHandlerAgentLargeDeltaLoadScrapper();
    virtual ~MovementHandlerAgentLargeDeltaLoadScrapper();
    static const BSFixedString & QClassAgentType();
    virtual const BSFixedString & GetAgentType() const;
    static unsigned char QClassAgentSaveType();
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void LoadGame(BSPathingStreamRead &);
};

class MovementHandlerAgentTranslationControllerLoadScrapper : public MovementAgent {
public:
    enum TRANSLATION_CONTROL_TYPE {
        DIRECTION_SMOOTHING,
    };
    MovementHandlerAgentTranslationControllerLoadScrapper();
    virtual ~MovementHandlerAgentTranslationControllerLoadScrapper();
    static const BSFixedString & QClassAgentType();
    virtual const BSFixedString & GetAgentType() const;
    static unsigned char QClassAgentSaveType();
    virtual unsigned char GetAgentSaveType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &);
    virtual void LoadGame(BSPathingStreamRead &);
};

}  // namespace `anonymous-namespace'
