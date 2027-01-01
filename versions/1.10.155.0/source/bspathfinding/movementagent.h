#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IMovementDebugRenderingInterface;
class MovementAgent;
struct IMovementState;
struct IPipelineStageInterface;

class MovementAgent : public BSIntrusiveRefCounted {
public:
    enum AgentType {
        AGENT_PATH_FOLLOWING_MOVEMENT,
        AGENT_UNTWEENED_MOVEMENT,
        AGENT_DEPRECATED_1,
        AGENT_ANGLE_GAIN,
        AGENT_ANGLE_PASSTHROUGH,
        AGENT_DIRECTION_PASSTHROUGH,
        AGENT_DEPRECATED_2,
        AGENT_SPEED_PASSTHROUGH,
        AGENT_STRAFING_CONTROLLER,
        AGENT_DEPRECATED_3,
        AGENT_ACTOR_STATE,
        AGENT_ACTOR_AVOIDER,
        AGENT_PATH_FOLLOWER_FLIGHT,
        AGENT_PATH_FOLLOWER,
        AGENT_PATH_FOLLOWER_VIRTUAL,
        AGENT_NAVMESH_BOUNDS,
        AGENT_AVOID_BOX,
        AGENT_LOADED_AREA_MONITOR,
        AGENT_STATIC_AVOIDER,
        AGENT_FIXED_DELTA,
        AGENT_TARGET_POS_AND_VEL,
        AGENT_STORE_PLANNER_OUTPUT,
        AGENT_HANDLER_STANDARD,
        BASE_AGENT_COUNT,
        AGENT_GAME_TYPE_START = 128,
    };
    virtual ~MovementAgent();
    virtual const BSFixedString & GetAgentType() const = 0;
    virtual unsigned char GetAgentSaveType() const = 0;
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString &) = 0;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual IMovementDebugRenderingInterface * GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual void FinishLoadGame();
private:
    MovementAgent(const MovementAgent &);
public:
    MovementAgent();
    void SetMovementState(const IMovementState & arState) { pMovementState = &arState; }
    const IMovementState & QMovementState() const { return *pMovementState; }
    static void RegisterSaveType(unsigned char aucSaveType, const BSFixedString & asAgentType);
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString & arsAgentType);
private:
    MovementAgent & operator=(const MovementAgent &);
    const IMovementState * pMovementState;  // 0x10
};

// Makes a movement agent known by its name, and by a number in saved games.
template <class T>
struct AutoRegisterMovementAgentCreator : public AutoRegisterCreator<T, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > {
    AutoRegisterMovementAgentCreator(const BSFixedString &arIdentifier, unsigned char aucSaveType)
        : AutoRegisterCreator<T, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> >(arIdentifier) {
        MovementAgent::RegisterSaveType(aucSaveType, arIdentifier);
    }
};
