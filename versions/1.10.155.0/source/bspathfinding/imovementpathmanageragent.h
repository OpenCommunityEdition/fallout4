#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
struct IPipelineStageInterface;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct MovementPathManagerAgentReturnData {
    enum AGENT_RESULT {
        CONTINUE_PATHING,
        SHOULD_STOP,
        SHOULD_WAIT,
        SHOULD_REPATH,
        SHOULD_FAIL,
    };
private:
    MovementPathManagerAgentReturnData(const MovementPathManagerAgentReturnData &);
public:
    MovementPathManagerAgentReturnData();
private:
    const MovementPathManagerAgentReturnData & operator=(const MovementPathManagerAgentReturnData &);
public:
    MovementPathManagerAgentReturnData::AGENT_RESULT eResult;  // 0x0
    BSPathingLocation FailureLocation;  // 0x8
    float fFailureRadius;  // 0x38
};

struct IMovementPathManagerAgent : public IPipelineStageInterface {
    virtual const BSFixedString & GetPathManagerAgentType() const = 0;
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &) = 0;
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual void OnPathComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual void ClearPath() = 0;
    static const BSFixedString & QPipelineStage() { return StageString; }
    static const BSFixedString StageString;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {
public:
    MovementPathManagerAgent();
    virtual ~MovementPathManagerAgent();
    virtual const BSFixedString & GetPathManagerAgentType() const;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
};
