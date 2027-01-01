#pragma once
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class NiPoint3A;
struct MovementCorrectionData;
struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    struct StateData {
        StateData() : PreviousLocation(NiPoint3::ZERO), PreviousEuler(NiPoint3::ZERO), fCurrentTime(0.0f) {}
        void Init() {
            fCurrentTime = 0.0f;
            PreviousLocation.x = NiPoint3::ZERO.x;
            PreviousLocation.y = NiPoint3::ZERO.y;
            PreviousLocation.z = NiPoint3::ZERO.z;
            PreviousEuler.x = NiPoint3::ZERO.x;
            PreviousEuler.y = NiPoint3::ZERO.y;
            PreviousEuler.z = NiPoint3::ZERO.z;
        }
        NiPoint3 PreviousLocation;  // 0x0
        NiPoint3 PreviousEuler;  // 0xc
        float fCurrentTime;  // 0x18
    };
    MovementTweenerAgentTargetPosAndVel();
    virtual ~MovementTweenerAgentTargetPosAndVel();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead & arInitStream);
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
    void SetCorrection(const NiPoint3 & arGoalLocation, const NiPoint3 & arGoalRotation, const NiPoint3 & arEndVelocity, const NiPoint3 & arEndRotSpeed, float afStartTime, float afEndTime, float afStartRotatetime, float afEndRotateTime, float afClipTime);
    void GetCorrectionLocations(NiPoint3A & arOutDeltaToGoal, NiPoint3A & arOutDeltaRotToGoal);
    MovementTweenerAgentTargetPosAndVel::StateData State;  // 0x30
    NiPoint3 GoalLocation;  // 0x4c
    NiPoint3 EndVelocity;  // 0x58
    NiPoint3 GoalRotation;  // 0x64
    NiPoint3 EndRotSpeed;  // 0x70
    unsigned int MyID;  // 0x7c
    float fStartTime;  // 0x80
    float fEndTime;  // 0x84
    float fStartTimeRotate;  // 0x88
    float fEndTimeRotate;  // 0x8c
    float fClipTime;  // 0x90
    bool UpdateToFaceTarget;  // 0x94
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x98
};
