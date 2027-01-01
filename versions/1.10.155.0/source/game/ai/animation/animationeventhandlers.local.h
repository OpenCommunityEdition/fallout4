#pragma once
#include "bsanimation/ihandlerfunctor.h"

class Actor;
class BGSEquipIndex;
class BSFixedString;

class WeaponSwingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackWinStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackWinEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class RecoilStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class LeftHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class RightHandSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class VoiceSpellFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class LeftHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class RightHandSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class VoiceSpellCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponBeginDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class CameraOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class CameraOverrideStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HitFrameHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AnticipateAttackHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class StaggeredStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PlayerChairEnterHandler : public ChairEnterHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class PlayerTerminalEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class BedEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PlayerBedEnterHandler : public BedEnterHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ChairFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class BedFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PlayerFurnitureExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class KillActorHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HeadTrackingOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HeadTrackingOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HeadTrackingRotationOnHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HeadTrackingRotationOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightTakeOffHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightCruisingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightHoveringHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightLandingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightPerchingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightLandHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightLandEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightActionHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightActionEntryEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightActionEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FlightActionGrabHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class FlightActionReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class BowDrawnHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class BowReleaseHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ArrowAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ArrowDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class BowZoomStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class BowZoomStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class InterruptCastHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class EndSummonAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PickNewIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DoNotInterruptAnimationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DeathStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class ActionActivateDoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class StopMountCameraHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PairedStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class CameraShakeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class KillMoveStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class KillMoveEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DeathEmoteHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class RemoveRagdollHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class GetUpStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class GetUpEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class RagdollAndGetUpHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class NPCAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class NPCDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class EnableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DisableCharacterBumperHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class EnableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DisableCollisionHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class StartFloatingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class StopFloatingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AnimationObjectLoadHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AnimationObjectDrawHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class EnableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DisableCharacterPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class JumpAnimEventHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class IdleDialogueEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class IdleDialogueExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AnimatedCameraStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AnimatedCameraDeltaStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AnimatedCameraEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PitchOverrideStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PitchOverrideEndHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class ZeroPitchHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponFireHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ReloadStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ReloadCompleteHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class SightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class PlayerSightedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
public:
    void HandleAttackStateChange(Actor & arActor, const BSFixedString & arPayload, BGSEquipIndex aEquipIndex);
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler0 : public AttackStateChangeHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler1 : public AttackStateChangeHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler2 : public AttackStateChangeHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler3 : public AttackStateChangeHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AttackStateChangeHandler4 : public AttackStateChangeHandler {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class RelaxedStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AlertStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class ReadyStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class GunDownStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class SneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class PlayerSneakStateChangeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class LoopingActivateHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class UncullBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class CullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class UncullFurnitureBoneHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class CullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class UncullWeaponsHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class IdleFlavorHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class PerformActivationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AttachReferenceHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PipboyBootSequenceHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class FaceEmotionalIdleHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class UseStimpakHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class UseStealthBoyHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class HolotapeLoadedHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AwakeSoundFadeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class AwakeSoundStopHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AwakeSoundPauseHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class AwakeSoundResumeHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PairedAttackDialogueHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class WeaponAttachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class WeaponDetachHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class StartPCapVoiceHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class SandManKillHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class KnockdownHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class KnockdownTargetHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class SyncDeferDeathHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor & arActor, const BSFixedString & arPayload);
};

class SyncEarlyExitHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class PlayerFastEquipSoundHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class DesyncInteractionHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};

class UpdateSightedHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor &, const BSFixedString &);
};
