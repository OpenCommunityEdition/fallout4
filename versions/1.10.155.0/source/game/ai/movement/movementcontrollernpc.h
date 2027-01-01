#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/imovementdirectcontrol.h"
#include "game/ai/movement/imovementplannerdirectcontrol.h"
#include "shared/misc/enums.h"

class Actor;
class BGSAction;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BSPathingLocation;
class BSTArrayHeapAllocator;
class IMovementPlayIdleResult;
class MovementCorrection;
class MovementMessage;
class MovementMessagePlayIdle;
class NiPoint3;
struct ISelectIdleFilter;
struct IdleMovementData;
struct IdleResultMovementData;
struct IdleSelectionMovementData;
struct OptWarpToMessage;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerNPC : public MovementControllerAI, public IMovementMessageInterface, public IMovementMotionDrivenControl, public IMovementSelectIdle, public IMovementDirectControl, public IMovementPlannerDirectControl, public IMovementQueryAnimDeltas {
public:
    enum MOVEMENT_TYPE {
        MT_ANIMATION,
        MT_CONTROLS,
        MT_AI_LAND,
        MT_AI_FLIGHT,
        MT_AI_LAND_ROT_PLUS_ANIMATION,
        MT_CONTROLS_ROT_PLUS_ANIMATION,
        MT_NODE_FOLLOWING,
        MT_DIRECT_CONTROL,
        MT_PLANNER_CONTROL,
        MT_DIRECT_CONTROL_ROT_PLUS_ANIMATION,
        MT_AI_LAND_LOW,
        MT_AI_FLIGHT_LOW,
        MT_AI_STATIC_PATH,
        MT_UNUSED_1,
        MT_UNUSED_2,
        MT_CONTROLS_WITH_TWEENER,
    };
    enum QUEUED_MOVEMENT_TYPE_CHANGE {
        QMTC_NONE,
        QMTC_MOTION_DRIVEN,
        QMTC_ANIMATION_DRIVEN,
        QMTC_ANIMATION_DRIVEN_ALLOW_ROTATION,
    };
    MovementControllerNPC(Actor * apControlledActor);
    virtual ~MovementControllerNPC();
    virtual void Init();
    virtual bool SelectIdle(const IdleSelectionMovementData & arMovementDataC, ISelectIdleFilter & arFilter, IdleResultMovementData & arResultData);
    virtual bool RetrieveIdleData(const unsigned int aIdleFormIDC, const BSFixedString & arDynamicIdleNameC, const IMovementSelectIdle::MOVEMENT_IDLE_TYPE & arMovementType, IdleMovementData & arResultData) const;
    virtual void PlayIdle(const unsigned int aIdleFormIDC, const BSFixedString & arDynamicIdleNameC, const MovementCorrection & arCorrectionC, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspRequesterC);
    virtual bool StopIdle(float afIdleStopTime) const;
    virtual void FlushIdle();
    virtual bool IsWaitingForIdle() const;
    virtual bool IsPlayingPathingInterruptibleIdle() const;
    virtual bool GetAdjustedSpeedForIdle(const float afRequestedSpeedC, const float afCurrentDistToAnimC, const float (&arSyncAnimTimesC)[4], float & arfAdjustedSpeed) const;
    void SetSprinting(bool abSprinting);
    bool GetSprinting() const;
    void SetCrippled(bool abCrippled);
    void OnMoveToHigh();
    void OnMoveToNotHigh();
    virtual void SetMotionDriven();
    virtual void SetAnimationDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool GetMotionDriven() const;
    virtual bool GetAnimationDriven() const;
    virtual bool GetAllowRotation() const;
    virtual bool GetGraphDriven() const;
    virtual void SetAnimationDrivenMotionFeedbackAllowed(bool abAllowFeedback);
    virtual bool GetAnimationDrivenMotionFeedbackAllowed() const;
    void SetAIDriven();
    void SetControlsDriven();
    bool GetAIDriven() const;
    bool GetControlsDriven() const;
    void SetNodeFollowing();
    void SetFlying(bool abFlying);
    void SaveGame(BGSSaveFormBuffer & arStream) const;
    void LoadGame(BGSLoadFormBuffer & arStream);
    void FinishLoadGame();
    void ProcessMessages();
    bool HasNewPathMessage() const;
    bool ClearPendingMessagesOfType(unsigned int auiMessageType);
    MovementControllerNPC::MOVEMENT_TYPE QCurrentControllerState() const { return eMovementType; }
    bool AnyMessages() const { return spMessagesA.QSize() || WarpToMessagesA.QSize(); }
    virtual void SetDirectControl();
    virtual void SetMovementDirection(const NiPoint3 & arDirectionEuler);
    virtual void SetMovementSpeed(float afSpeedMult);
    virtual void SetMovementRotationSpeed(const NiPoint3 & arRotationSpeedMult);
    virtual void RampToMovementDirection(const NiPoint3 & arDirectionEuler, float afTime);
    virtual void RampToMovementSpeed(float afSpeedMult, float afTime);
    virtual void RampToRotationSpeed(const NiPoint3 & arRotationSpeedMult, float afTime);
    virtual void ClearDirectControl();
    virtual void SetPlannerDirectControl();
    virtual void SetTargetDirection(const NiPoint3 & arDirectionEuler);
    virtual void SetTargetSpeed(float afSpeedMult);
    virtual void SetTargetAngle(const NiPoint3 & arAngle);
    virtual void ClearPlannerDirectControl();
    void SetStaticPathingState(bool abStaticPath);
    bool QStaticPathingState() const;
private:
    void DoSetMotionDrivenLand();
    void DoSetMotionDrivenFlight();
    void DoSetAnimationDriven();
    void DoSetMotionDrivenControls();
    void DoSetMotionDrivenControlsWithTweener();
    void DoSetControlsDriven(bool abControlsDriven);
    void DoSetAnimationDrivenAllowPlannerRotation();
    void DoSetAnimationDrivenAllowControlsRotation();
    void DoSetNodeFollowing();
    void DoSetDirectControl();
    void DoSetPlannerDirectControl();
    void DoSetAnimationDrivenAllowDirectControlRotation();
    void DoSetMotionDrivenLandLow();
    void DoSetMotionDrivenFlightLow();
    void DoSetStaticPathing();
    void ForceCurrentMovementType(MovementControllerNPC::MOVEMENT_TYPE aeType);
    void ResetCurrentMovementType();
    BGSAction * GetActionForPathingIdleType(IMovementSelectIdle::MOVEMENT_IDLE_TYPE aeType) const;
    unsigned int GetActionEnumForPathingIdleType(IMovementSelectIdle::MOVEMENT_IDLE_TYPE aeType) const;
    bool GetChannelNameForEnum(IMovementSelectIdle::SYNC_CHANNEL aeChannel, BSFixedString & arOutChannelName) const;
    virtual void PreUpdateSmallDelta();
    virtual void PostUpdateSmallDelta();
    virtual void PostWarpToMessage(const BSPathingLocation & arLocation, const NiPoint3 & arEulerAngles);
    virtual void PostMessageA(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & aspMessage);
    virtual void SendMessageA(const MovementMessage & arMessage);
    virtual bool GetLastAnimDeltas(NiPoint3 & arOutDelta, NiPoint3 & arOutRotationDelta) const;
    virtual bool GetRemainingDeltas(float afTimeRemaining, NiPoint3 & arOutRemainingDelta, NiPoint3 & arOutRemainingRotDelta) const;
    virtual bool GetGraphMovementDelta(NiPoint3 & arOutDelta) const;
    virtual bool GetGraphRotationDelta(NiPoint3 & arOutRotationDelta) const;
    BSContainer::ForEachResult ProcessMessage(const MovementMessage & arMessage);
    BSContainer::ForEachResult ProcessMessageAndCheckProcessLevel(const MovementMessage & arMessage, PROCESS_TYPE aeCurrentProcessLevel);
    BSSpinLock MessageLock;  // 0x150
    BSTArray<BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spMessagesA;  // 0x158
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;  // 0x170
    BSTSmartPointer<MovementMessagePlayIdle, BSTSmartPointerIntrusiveRefCount> spIdleMessage;  // 0x188
    Actor * pActor;  // 0x190
    MovementControllerNPC::MOVEMENT_TYPE eMovementType;  // 0x198
    MovementControllerNPC::QUEUED_MOVEMENT_TYPE_CHANGE eQueuedChange;  // 0x19c
    bool bFlying;  // 0x1a0
    bool bControlsDriven;  // 0x1a1
    bool bDirectControl;  // 0x1a2
    bool bPlannerDirectControl;  // 0x1a3
    bool bSetLoaded;  // 0x1a4
    bool bFullSetLoaded;  // 0x1a5
    bool bStaticPath;  // 0x1a6
    bool bCurrentlyInSmallDeltaUpdate;  // 0x1a7
};
