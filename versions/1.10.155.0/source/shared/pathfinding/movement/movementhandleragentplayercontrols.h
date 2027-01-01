#pragma once
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementlargedelta.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class NiPoint3;
struct IPipelineStageInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct PlayerControlsMovementData;

class MovementHandlerAgentPlayerControls : public MovementHandlerAgent, public IMovementSetPlayerControls, public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
public:
    MovementHandlerAgentPlayerControls();
    virtual ~MovementHandlerAgentPlayerControls();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
private:
    virtual void SetDampenAccelerationMultiplier(float aDampenAccelerationMultiplier);
    void SetInputType(IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT aeInputType);
    virtual float GetDesiredMovementSpeed() const;
    virtual void GetDesiredMovementAngle(NiPoint3 & arOutEuler) const;
    virtual void GetDesiredAngle(NiPoint3 & arOutEuler) const;
    bool PlayLargeDelta(const bool abPlayingIdleC, const PlayerControlsMovementData & arPreviousFrameMovementData, const PlayerControlsMovementData & arInputData, const float afInputTargetAngleC, const bool abMovementChangeC);
    bool CheckIdleState();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual const BSFixedString & GetTweenerAgentType() const;
    virtual void Update(const MovementHandlerOutputDataSmallDelta & arUpdateData, MovementTweenerAgentOutputData & arRetData);
    MovementLargeDelta::IdleSelectionData LastSelectedEnum;  // 0x38
    float LastSelectedIdleToDirection;  // 0x48
    float CurrentFrameToDirection;  // 0x4c
    float NewIdleSelectionDelay;  // 0x50
    float DisableLargeDeltaTimer;  // 0x54
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x58
    BSReadWriteLock Lock;  // 0x60
    IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT eInputType;  // 0x68
    float DelayRunToWalkTime;  // 0x6c
    bool DampenOutput;  // 0x70
    float DampenAccelerationMultiplier;  // 0x74
    float StartMovementDelayTime;  // 0x78
    float DampenTimeReducedTime;  // 0x7c
    float LastFrozenTime;  // 0x80
    float TimeUntilRun;  // 0x84
    float TimeSinceRun;  // 0x88
    bool WaitingForAnimation;  // 0x8c
    bool LargeDeltaAnimFailed;  // 0x8d
#ifdef BETAVERSION   // only for the debug pages
public:
    void GetPathControlledIdleAnimationInfo(BSFixedString &) const;
#endif
};
