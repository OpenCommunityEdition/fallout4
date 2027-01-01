#pragma once
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/imovementhandleragent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class IMovementControllerRegisterInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentDirectControl : public MovementHandlerAgent {
public:
    struct StateData {
        StateData()
            : MovementDirectionEuler(NiPoint3::ZERO), fMovementSpeedMult(0.0f), MovementRotationSpeedMult(NiPoint3::ZERO), fMovementDirectionEulerTimeLeft(0.0f),
              fMovementSpeedMultTimeLeft(0.0f), fMovementRotationSpeedMultTimeLeft(0.0f) {}
        NiPoint3 MovementDirectionEuler;  // 0x0
        float fMovementSpeedMult;  // 0xc
        NiPoint3 MovementRotationSpeedMult;  // 0x10
        float fMovementDirectionEulerTimeLeft;  // 0x1c
        float fMovementSpeedMultTimeLeft;  // 0x20
        float fMovementRotationSpeedMultTimeLeft;  // 0x24
    };
    MovementHandlerAgentDirectControl();
    virtual ~MovementHandlerAgentDirectControl();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead &);
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    const NiPoint3 & GetMovementDirectionEuler() const;
    float GetMovementSpeed() const;
    const NiPoint3 & GetMovementRotationSpeed() const;
    void SetMovementDirection(const NiPoint3 & arDirectionEuler);
    void SetMovementSpeed(float afSpeedMult);
    void SetRotationSpeed(const NiPoint3 & arRotationSpeedMult);
    void RampToMovementDirection(const NiPoint3 & arDirectionEuler, float afTime);
    void RampToMovementSpeed(float afSpeedMult, float afTime);
    void RampToRotationSpeed(const NiPoint3 & arRotationSpeedMult, float afTime);
    void ClearForcedMovement();
private:
    MovementHandlerAgentDirectControl::StateData State;  // 0x20
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x48
    BSReadWriteLock Lock;  // 0x50
    NiPoint3 TargetMovementDirectionEuler;  // 0x58
    float fTargetMovementSpeedMult;  // 0x64
    NiPoint3 TargetMovementRotationSpeedMult;  // 0x68
};
