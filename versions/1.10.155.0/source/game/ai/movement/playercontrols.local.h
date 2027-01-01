#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/playercontrols.h"
#include "shared/magic/magicsystemdefs.h"

class ActorMagicCaster;
class BSInputEnableLayer;
class ButtonEvent;
class INISettingCollection;
class InputEvent;
class MouseMoveEvent;
class ThumbstickEvent;
struct PlayerControlsData;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct MovementHandler : public PlayerInputHandler {
    MovementHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct LookHandler : public PlayerInputHandler {
    LookHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void PerFrameUpdate();
    float fThumbstickMaxedSec;  // 0x20
};

struct SprintHandler : public HeldStateHandler {
    SprintHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct AttackBlockHandler : public HeldStateHandler {
    enum POWER_ATTACK_STATE {
        PAS_NONE,
        PAS_LEFT,
        PAS_RIGHT,
        PAS_DUAL,
    };
    AttackBlockHandler(PlayerControlsData & arData);
    void ResetRightAttackHeldSeconds();
    float QRightAttackHeldSeconds() const;
    float QRightAttackLastHeldSeconds() const;
    bool QRightAttackHeld() const;
    bool QLeftAttackHeld() const;
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void UpdateHeldStateActive(const ButtonEvent *);
    virtual void SetHeldStateActive(bool abFlag);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool IsPlayerThrowingWeapon();
    virtual void PerFrameUpdate();
    void UpdateAttackTimer();
protected:
    bool PerformDualAttackCheck() const;
    void CheckForDualAttackInput(const ButtonEvent * apInputEvent, ButtonEvent & arOutInputEvent);
    void HandleDualAttackEvent(const ButtonEvent & arEvent);
    void HandlePowerAttacks(float afHeldSecs);
    void CastSpell(ActorMagicCaster * apCaster, bool abDual);
    void HandleMagicEvent(const ButtonEvent & arEvent, MagicSystem::CastingSource aeHand);
    void HandleLeftAttackEvent(const ButtonEvent & arEvent);
    void DoRightAttack();
    void HandleRightAttackEvent(const ButtonEvent & arEvent);
    unsigned __int64 uiDualAttackStartTime;  // 0x28
    BSFixedString strDebounceEvent;  // 0x30
    AttackBlockHandler::POWER_ATTACK_STATE eCheckForPowerAttack;  // 0x38
    unsigned int uiNumPowerAttacks;  // 0x3c
    SettingT<INISettingCollection> * pInitialDelay;  // 0x40
    SettingT<INISettingCollection> * pSubsequentDelay;  // 0x48
    float fAttackTimer;  // 0x50
    unsigned __int64 uiRightAttackTimestamp;  // 0x58
    float fRightAttackHeldSeconds;  // 0x60
    float fRightAttackLastHeldSeconds;  // 0x64
    float fRightAttackLatchEngage;  // 0x68
    float fRightAttackLatchRelease;  // 0x6c
    bool bDebounce;  // 0x70
    bool bCastAttemptMade;  // 0x71
    bool bLeftAttackButtonHeld;  // 0x72
    bool bRightAttackButtonHeld;  // 0x73
    bool bRightAttackQueued;  // 0x74
    bool bRightAttackPrevFrame;  // 0x75
    bool bSetAttackTimer;  // 0x76
    bool bCheckPostMeleeActions;  // 0x77
    bool bCheckPostThrowActions;  // 0x78
};

struct GrabRotationHandler : public HeldStateHandler {
    GrabRotationHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    unsigned char ucCurrentGrabRotAxis;  // 0x28
};

struct ReadyWeaponHandler : public PlayerInputHandler {
    ReadyWeaponHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool bActionTaken;  // 0x20
};

struct ActivateHandler : public HeldStateHandler {
    ActivateHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void HandleNormalActivate(const ButtonEvent * apEvent);
    void HandleLoopingActivate(const ButtonEvent * apEvent);
    void DisableInput();
    void ReenableInput();
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x28
    bool bPressRegistered;  // 0x30
    bool bButtonHoldDebounceGrab;  // 0x31
    bool bButtonHoldDebounceExitPowerArmor;  // 0x32
    bool bHeldButtonActionSuccess;  // 0x33
    bool bProcessingLoopingActivate;  // 0x34
};

struct AutoMoveHandler : public PlayerInputHandler {
    AutoMoveHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct ToggleRunHandler : public PlayerInputHandler {
    ToggleRunHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct RunHandler : public HeldStateHandler {
    RunHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool buttonPressed;  // 0x28
};

struct JumpHandler : public PlayerInputHandler {
    JumpHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
private:
    bool bDebounceAlternateExit;  // 0x20
};

struct SneakHandler : public PlayerInputHandler {
    SneakHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
};

struct TogglePOVHandler : public HeldStateHandler {
    TogglePOVHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void DebounceTogglePOV();
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x28
    bool bPressRegistered;  // 0x30
    bool NearbyWorkshop;  // 0x31
};

struct MeleeThrowHandler : public HeldStateHandler {
    MeleeThrowHandler(PlayerControlsData & arData);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool bButtonHoldDebounce;  // 0x28
    bool bPressRegistered;  // 0x29
    bool bQueueThrow;  // 0x2a
};
