#pragma once
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementCorrectionData;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

class MovementTweenerAgentFixedDelta : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    struct StateData {
        StateData() : fCurrentTime(0.0f) {}
        void Init() { fCurrentTime = 0.0f; }
        float fCurrentTime;  // 0x0
    };
    MovementTweenerAgentFixedDelta();
    virtual ~MovementTweenerAgentFixedDelta();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void Update(const MovementHandlerOutputDataSmallDelta & arUpdateData, MovementTweenerAgentOutputData & arRetData);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    virtual void SetCorrectionData(const MovementCorrectionData & arCorrection);
    virtual bool GetTweenerActive() const;
    virtual float GetTweenerTimeRemaining() const;
private:
    void SetCorrection(const NiPoint3 & arTranslation, const NiPoint3 & arRotation, const NiPoint3 & arStartVelocity, const NiPoint3 & arEndVelocity, const NiPoint3 & arStartRotSpeed, const NiPoint3 & arEndRotSpeed, float afStartTime, float afEndTime, float afStartRotateTime, float afEndRotateTime, float afClipTime);
    MovementTweenerAgentFixedDelta::StateData State;  // 0x30
    unsigned int MyID;  // 0x34
    NiPoint3 NormalizedTranslation;  // 0x38
    NiPoint3 StartVelocity;  // 0x44
    NiPoint3 EndVelocity;  // 0x50
    NiPoint3 NormalizedRotation;  // 0x5c
    NiPoint3 StartRotSpeed;  // 0x68
    NiPoint3 EndRotSpeed;  // 0x74
    float fStartTime;  // 0x80
    float fEndTime;  // 0x84
    float fStartRotateTime;  // 0x88
    float fEndRotateTime;  // 0x8c
    float fClipTime;  // 0x90
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x98
};
