#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsspring.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class ButtonEvent;
class HeldStateHandler;
class InputEvent;
class MagicItem;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class NiPoint2;
class NiPoint3;
class PlayerControls;
class PlayerInputHandler;
class QuickContainerStateEvent;
class UserEventEnabledEvent;
struct ActivateHandler;
struct AttackBlockHandler;
struct AutoMoveHandler;
struct GrabRotationHandler;
struct JumpHandler;
struct LookHandler;
struct MeleeThrowHandler;
struct MovementHandler;
struct PlayerControlsData;
struct PlayerControlsMovementData;
struct ReadyWeaponHandler;
struct RunHandler;
struct SneakHandler;
struct SprintHandler;
struct TESFurnitureEvent;
struct TogglePOVHandler;
struct ToggleRunHandler;
template <class T, class U> class BSPointerHandle;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

namespace SpellAttack {

struct Event {
    Event(MagicItem * apSpell) : pAttackItem(apSpell) {}
    MagicItem * pAttackItem;  // 0x0
};

}  // namespace SpellAttack

struct PlayerControlsData {
    PlayerControlsData()
        : MoveInputVec(NiPoint2::ZERO), LookInputVec(NiPoint2::ZERO), LookInputVecNormalized(NiPoint2::ZERO), PrevMoveVec(NiPoint2::ZERO),
          PrevLookVec(NiPoint2::ZERO), bAutoMove(false), bRunning(false), bTogglePOV(false), bVanityModeEnabled(false), bCheckHeldStates(false),
          bSetupHeldStatesForRelease(false) {}
    NiPoint2 MoveInputVec;  // 0x0
    NiPoint2 LookInputVec;  // 0x8
    NiPoint2 LookInputVecNormalized;  // 0x10
    NiPoint2 PrevMoveVec;  // 0x18
    NiPoint2 PrevLookVec;  // 0x20
    BSSpring::SpringState<NiPoint3> RotationSpeedSpring;  // 0x28
    bool bAutoMove;  // 0x44
    bool bRunning;  // 0x45
    bool bTogglePOV;  // 0x46
    bool bVanityModeEnabled;  // 0x47
    bool bCheckHeldStates;  // 0x48
    bool bSetupHeldStatesForRelease;  // 0x49
};

class PlayerInputHandler : public BSInputEventUser {
public:
    virtual void PerFrameUpdate() {}
private:
    PlayerInputHandler(const PlayerInputHandler & arData);
public:
    PlayerInputHandler(PlayerControlsData & arData) : rData(arData), InQuickContainer(false) {}
    virtual ~PlayerInputHandler() {}
    void SetInQuickContainer(bool aInQuickContainer) { InQuickContainer = aInQuickContainer; }
    bool QInQuickContainer() const { return InQuickContainer; }
private:
    PlayerInputHandler & operator=(const PlayerInputHandler &);
protected:
    PlayerControlsData & rData;  // 0x10
private:
    bool InQuickContainer;  // 0x18
};

class HeldStateHandler : public PlayerInputHandler {
public:
    virtual void UpdateHeldStateActive(const ButtonEvent * apEvent);
    virtual void SetHeldStateActive(bool abFlag) { bHeldStateActive = abFlag; }
protected:
    HeldStateHandler(const HeldStateHandler & arData);
public:
    HeldStateHandler(PlayerControlsData & arData) : PlayerInputHandler(arData), bHeldStateActive(false), bTriggerReleaseEvent(false) {}
    bool QHeldStateActive() const { return bHeldStateActive; }
    bool QTriggerForceRelease() const { return bTriggerReleaseEvent; }
    void SetTriggerForceRelease(bool abProcRelease) { bTriggerReleaseEvent = abProcRelease; }
protected:
    HeldStateHandler & operator=(const HeldStateHandler &);
    bool bHeldStateActive;  // 0x20
    bool bTriggerReleaseEvent;  // 0x21
};

class PlayerControls : public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<MenuModeChangeEvent>, public BSTSingletonSDM<PlayerControls, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<TESFurnitureEvent>, public BSTEventSink<UserEventEnabledEvent>, public IMovementPlayerControls, private BSTEventSink<QuickContainerStateEvent> {
public:
    enum LERP_GRAPH {
        LG_MOVEMENT_THIRD,
        LG_MOVEMENT_FIRST,
        LG_LOOKING,
        LG_COUNT,
    };
    PlayerControls();
    virtual ~PlayerControls();
    virtual BSEventNotifyControl ProcessEvent(const QuickContainerStateEvent &, BSTEventSource<QuickContainerStateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    const NiPoint2 & QMoveInputVec() const { return Data.MoveInputVec; }
    const NiPoint2 & QLookInputVec() const { return Data.LookInputVec; }
    const NiPoint2 & QLookInputVecNormalized() const { return Data.LookInputVecNormalized; }
    bool QTogglePOV() const { return Data.bTogglePOV; }
    bool QVanityModeDisabled() const { return Data.bVanityModeEnabled == false; }
    bool QAllowChangePOV() const;
    bool QIsRunning() const;
    void SetBlockPlayerInput(bool abFlag) { bBlockPlayerInput = abFlag; }
    bool QBlockPlayerInput() const { return bBlockPlayerInput; }
    void ClearLerpGraph(PlayerControls::LERP_GRAPH aeGraphID);
    bool AddLerpGraphPoint(PlayerControls::LERP_GRAPH aeGraphID, float afInputVal, float afGraphVal);
    float GetLerpGraphValue(PlayerControls::LERP_GRAPH aeGraphID, float afInputVal) const;
    bool CanPerformAction(DEFAULT_OBJECT aeAction) const;
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
    void SetupHeldStatesForForceRelease();
    void ForceReleaseHeldStateHandlers();
    void ClearMovement() { Data.MoveInputVec = NiPoint2::ZERO; }
    void ClearAutoMove() { Data.bAutoMove = false; }
    void ClearTogglePOV();
    void SetCameraAutoRotation(float aDirectionX, float aDirectionY);
    void GetCameraAutoRotation(float & arDirectionX, float & arDirectionY) {
        arDirectionX = CameraAutoRotationX;
        arDirectionY = CameraAutoRotationY;
    }
    void ProcessLookInput(NiPoint2 & arInput, NiPoint2 * apLookNormalized);
    void ResetRightAttackHeldSeconds();
    float GetRightAttackHeldSeconds() const;
    float GetRightAttackLastHeldSeconds() const;
    bool GetRightAttackHeld() const;
    bool GetLeftAttackHeld() const;
    void RegisterActor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arHandle);
    void UnregisterActor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arHandle);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
protected:
    void InitLerpGraph(PlayerControls::LERP_GRAPH aeGraphID);
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    bool ShouldProcessPlayerInput() const;
    void NotifyHandlers(const InputEvent * apEvent);
    void ProcessQueuedHandlers();
    void PerFrameReset();
    void HandleMovementInput();
    void HandleLookingInput();
    virtual void GetControllerOutput(const unsigned int aeNumericID, PlayerControlsMovementData & arNormalizedOutputData);
private:
    void RegisterHandlers();
    void UnregisterHandlers();
    void RegisterHandler(PlayerInputHandler * apHandler, bool abIsHeldStateHandler);
    void UnregisterHandler(PlayerInputHandler * apHandler);
    void CalculateCameraLockedMovement(const Actor & arActor, PlayerControlsMovementData & arNormalizedOutputData);
    void CalculateScreenSpaceMovement(const Actor & arActor, PlayerControlsMovementData & arNormalizedOutputData);
protected:
    static const unsigned int c_uiMaxLerpGraphPoints;
    PlayerControlsData Data;  // 0x44
    BSTArray<PlayerInputHandler *, BSTArrayHeapAllocator> HandlersA;  // 0x90
    BSTArray<HeldStateHandler *, BSTArrayHeapAllocator> HeldStateHandlersA;  // 0xa8
    unsigned int uiTopGraphPoint[3];  // 0xc0
    float pfGraphPointsA[3][10][2];  // 0xcc
private:
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActionInterestedActorA;  // 0x1c0
    BSSpinLock ActorArraySpinLock;  // 0x1d8
    MovementHandler * pMovementHandler;  // 0x1e0
    LookHandler * pLookHandler;  // 0x1e8
    SprintHandler * pSprintHandler;  // 0x1f0
    ReadyWeaponHandler * pReadyWeaponHandler;  // 0x1f8
    AutoMoveHandler * pAutoMoveHandler;  // 0x200
    ToggleRunHandler * pToggleRunHandler;  // 0x208
    ActivateHandler * pActivateHandler;  // 0x210
    JumpHandler * pJumpHandler;  // 0x218
    AttackBlockHandler * pAttackHandler;  // 0x220
    RunHandler * pRunHandler;  // 0x228
    SneakHandler * pSneakHandler;  // 0x230
    TogglePOVHandler * pTogglePOVHandler;  // 0x238
    MeleeThrowHandler * pMeleeThrowHandler;  // 0x240
    GrabRotationHandler * pGrabRotationHandler;  // 0x248
    bool bNotifyingHandlers;  // 0x250
    bool bBlockPlayerInput;  // 0x251
    float CameraAutoRotationX;  // 0x254
    float CameraAutoRotationY;  // 0x258
};

#ifdef BETAVERSION
namespace PlayerControlsUtils {

struct DebugData {
    NiPoint2 InitialLook;
    NiPoint2 FinalLook;
};

}  // namespace PlayerControlsUtils
#endif
