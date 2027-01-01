#include <stdlib.h>
#include "bscore/bscoremath.inl"
#include "bscore/bscoremessage.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/dialogue/menutopic.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudtargethealthmodel.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsscene.h"

extern float RAD_TO_DEG;
extern SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference;
namespace ActorUtils { bool IsLegendaryNPC(const Actor &arActor); }
Actor *GetAsActor(TESForm *apForm);
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayAngle;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayTime;

SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);

float HUDTargetHealthModel::GetAngleDeltaToPlayer(const NiPointer<Actor> &arspActor) const {
    float retAngle = 0.0f;
    NiPoint3 movedir = arspActor->GetLocationOnReference() - pPlayer->GetLocationOnReference();
    if (movedir.ValidZAngle()) {
        const float ftargetangle = movedir.GetUnclampedZAngleFromVector();
        retAngle = GetAngleDelta(PlayerCamera::QInstance().QCameraHeading(), ftargetangle);
    }
    return retAngle;
}

void HUDTargetHealthModel::UpdateHUDModel() {
    // Does the current target stay?
    UI_DEBUG_CALCULATION(currentHealthTargetExpired, [&]() { return HealthDisplayTimer.QIsActiveAndCountdownComplete(); });
    UI_DEBUG_CALCULATION(copyVatsEvent, [&]() { return VatsTargetEvent.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });
    UI_DEBUG_CALCULATION(vatsTargetCleared, [&]() {
        return eCurrentTargetType == EnemyHealthTargetType::VATS && copyVatsEvent().QEventReceived() && !copyVatsEvent().QHasValue();
    });
    UI_DEBUG_CALCULATION(copyAutoAimEvent, [&]() { return PlayerAutoAimActor.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });
    UI_DEBUG_CALCULATION(receivedAutoAimEvent, [&]() { return copyAutoAimEvent().QEventReceived(); });
    UI_DEBUG_CALCULATION(haveAutoAimHandle, [&]() { return copyAutoAimEvent().QHasValue() && copyAutoAimEvent().QValue() != BSUntypedPointerHandle<>::hNull; });
    UI_DEBUG_CALCULATION(autoAimTargetCleared, [&]() {
        return eCurrentTargetType == EnemyHealthTargetType::AUTO_AIM && receivedAutoAimEvent() && !haveAutoAimHandle();
    });
    UI_DEBUG_CALCULATION(clearCurrentHealthTarget, [&]() {
        return hCurrentHealthTarget.QHasValue() &&
               (currentHealthTargetExpired() || vatsTargetCleared() || eCurrentTargetType == EnemyHealthTargetType::ACTIVATE);
    });
    if (clearCurrentHealthTarget()) {
        hCurrentHealthTarget.ClearValue();
        eCurrentTargetType = EnemyHealthTargetType::NO_TARGET;
        HealthDisplayTimer.DeactivateTimer();
    }

    // The possible targets
    UI_DEBUG_CALCULATION(copyActivateEvent, [&]() { return PlayerActivatePickRef.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG); });

    UI_DEBUG_CALCULATION(hVatsTarget, [&]() { return copyVatsEvent().QValue(); });
    UI_DEBUG_CALCULATION(hAutoAimTarget, [&]() { return copyAutoAimEvent().QValue(); });
    UI_DEBUG_CALCULATION(hActivateTarget, [&]() { return copyActivateEvent().QValue(); });

    UI_DEBUG_CALCULATION(spVatsTarget, [&]() { return TESObjectREFRPtr(hVatsTarget()); });
    UI_DEBUG_CALCULATION(spAutoAimTarget, [&]() { return TESObjectREFRPtr(hAutoAimTarget()); });
    UI_DEBUG_CALCULATION(spActivateTarget, [&]() { return TESObjectREFRPtr(hActivateTarget()); });

    UI_DEBUG_CALCULATION(hasVatsTarget, [&]() { return copyVatsEvent().QHasValue() && spVatsTarget() != nullptr; });
    UI_DEBUG_CALCULATION(hasAutoAimTarget, [&]() { return copyAutoAimEvent().QHasValue() && spAutoAimTarget() != nullptr; });

    UI_DEBUG_CALCULATION(pickRefActor, [&]() { return GetAsActor(spActivateTarget()); });
    UI_DEBUG_CALCULATION(pickRefIsActor, [&]() { return pickRefActor() != nullptr; });
    UI_DEBUG_CALCULATION(pickRefActorIsTeammate, [&]() { return pickRefActor()->IsPlayerTeammate(); });
    UI_DEBUG_CALCULATION(actorDoingPlayerCommand, [&]() { return pPlayer->GetActorDoingPlayerCommand(); });
    UI_DEBUG_CALCULATION(targetIsActorDoingPlayerCommand, [&]() { return pickRefActor() == actorDoingPlayerCommand(); });
    UI_DEBUG_CALCULATION(targetActorCanDoFavor, [&]() { return pickRefActor()->GetCanDoFavor(true); });
    UI_DEBUG_CALCULATION(targetIsEssentialDown, [&]() { return pickRefActor()->IsEssentialDown(); });

    // Companions show their health only when they are down.
    UI_DEBUG_CALCULATION(validPickRefActor, [&]() { return targetIsActorDoingPlayerCommand() || pickRefActorIsTeammate() || targetActorCanDoFavor(); });
    UI_DEBUG_CALCULATION(allowPickRefTarget, [&]() { return validPickRefActor() && targetIsEssentialDown(); });
    UI_DEBUG_CALCULATION(hasActivateTarget, [&]() {
        return copyActivateEvent().QHasValue() && spActivateTarget() != nullptr && spActivateTarget()->IsActor() && allowPickRefTarget();
    });

    auto nextTargetTypeCandidate = [&]() -> EnemyHealthTargetType {
        EnemyHealthTargetType retval = EnemyHealthTargetType::NO_TARGET;
        if (hasVatsTarget())
            retval = EnemyHealthTargetType::VATS;
        else if (hasAutoAimTarget() && (!hasActivateTarget() || spAutoAimTarget() != spActivateTarget()))
            retval = EnemyHealthTargetType::AUTO_AIM;
        else if (hasActivateTarget())
            retval = EnemyHealthTargetType::ACTIVATE;
        return retval;
    };
    UI_DEBUG_CALCULATION(nextPossibleType, [&]() { return nextTargetTypeCandidate(); });
    UI_DEBUG_CALCULATION(updateHealthTarget, [&]() { return nextPossibleType() <= eCurrentTargetType; });

    auto getNextHealthTarget = [&]() -> BSPointerHandle<TESObjectREFR> {
        BSPointerHandle<TESObjectREFR> hnextTarget(BSUntypedPointerHandle<>::hNull);
        switch (nextPossibleType()) {
        case EnemyHealthTargetType::VATS:
            hnextTarget = hVatsTarget();
            break;
        case EnemyHealthTargetType::AUTO_AIM:
            hnextTarget = hAutoAimTarget();
            break;
        case EnemyHealthTargetType::ACTIVATE:
            hnextTarget = hActivateTarget();
            break;
        }
        return hnextTarget;
    };

    if (updateHealthTarget())
        eCurrentTargetType = nextPossibleType();

    UI_DEBUG_CALCULATION(healthTargetChanged, [&]() { return updateHealthTarget() && hCurrentHealthTarget.SetValueIfDifferent(getNextHealthTarget()); });
    healthTargetChanged();

    UI_DEBUG_CALCULATION(spCurrentHealthTarget, [&]() { return TESObjectREFRPtr(hCurrentHealthTarget.QValue()); });
    UI_DEBUG_CALCULATION(pactor, [&]() { return GetAsActor(spCurrentHealthTarget()); });

    UI_DEBUG_CALCULATION(inCombat, [&]() { return pactor()->IsInCombatWithActor(pPlayer); });
    UI_DEBUG_CALCULATION(isHostileToPlayer, [&]() { return pactor()->GetHostileToActor(pPlayer); });
    UI_DEBUG_CALCULATION(isDead, [&]() { return pactor()->IsDead(true); });

    UI_DEBUG_CALCULATION(angleToPlayer_Degrees, [&]() { return FloatToIntCeil(GetAngleDeltaToPlayer(NiPointer<Actor>(pactor())) * RAD_TO_DEG); });
    UI_DEBUG_CALCULATION(playerTurnedAway, [&]() { return abs(angleToPlayer_Degrees()) > iEnemyHealthDisplayAngle.Int(); });
    UI_DEBUG_CALCULATION(targetInjured, [&]() { return pactor()->IsActorValueDamaged(ActorValue::QHEALTH()); });
    UI_DEBUG_CALCULATION(currentSpeaker, [&]() { return MenuTopicManager::QInstance().QSpeaker(); });
    UI_DEBUG_CALCULATION(currentScene, [&]() { return pactor()->GetCurrentScene(); });
    UI_DEBUG_CALCULATION(isSpeechTarget, [&]() {
        return currentSpeaker() == hCurrentHealthTarget.QValue() && currentScene() != nullptr && currentScene()->QPlayerDialogueScene();
    });
    UI_DEBUG_CALCULATION(isVatsTarget, [&]() { return eCurrentTargetType == EnemyHealthTargetType::VATS; });
    UI_DEBUG_CALCULATION(isAutoAimTarget, [&]() { return eCurrentTargetType == EnemyHealthTargetType::AUTO_AIM; });

    UI_DEBUG_CALCULATION(enableWidget, [&]() {
        return hCurrentHealthTarget.QHasValue() && eCurrentTargetType != EnemyHealthTargetType::NO_TARGET && pactor() != nullptr &&
               (isVatsTarget() || (!isDead() && !playerTurnedAway() && !isSpeechTarget() && inCombat()) || hasActivateTarget());
    });

    // What the widget shows
    UI_DEBUG_CALCULATION(nextTargetName, [&]() { return BSFixedString(pactor()->GetDisplayFullName()); });

    UI_DEBUG_CALCULATION(evaluateColor, [&]() {
        return !CurrentEnemyHealthData.QHasValue() || healthTargetChanged() || updateHealthTarget() || !isDead();
    });
    UI_DEBUG_CALCULATION(calculateColor, [&]() { return isVatsTarget() ? isHostileToPlayer() : inCombat(); });
    UI_DEBUG_CALCULATION(nextColor, [&]() { return evaluateColor() ? calculateColor() : CurrentEnemyHealthData.QValue().UseHUDWarningColor; });

    UI_DEBUG_CALCULATION(healthActorValuePercentage, [&]() { return isDead() ? 0.0f : pactor()->GetActorValuePercentage(ActorValue::QHEALTH()); });
    UI_DEBUG_CALCULATION(calculatedEnemyHealth, [&]() {
        return healthActorValuePercentage() == 0.0f ? 0.0f : BSLimit(healthActorValuePercentage() * 100.0f, 1.0f, 100.0f);
    });
    UI_DEBUG_CALCULATION(copyForcedHealthEvent, [&]() { return ForcedEnemyHealthPercent.CopyEventData(); });
    UI_DEBUG_CALCULATION(forcedHealthPercent, [&]() -> float { return copyForcedHealthEvent().QValue(); });
    UI_DEBUG_CALCULATION(hasForcedHealthPercent, [&]() { return copyForcedHealthEvent().QHasValue(); });
    UI_DEBUG_CALCULATION(useForcedHealth, [&]() { return isVatsTarget() && hasForcedHealthPercent(); });
    UI_DEBUG_CALCULATION(nextEnemyHealth, [&]() { return useForcedHealth() ? forcedHealthPercent() : calculatedEnemyHealth(); });
    UI_DEBUG_CALCULATION(nextBackgroundHealth, [&]() { return useForcedHealth() ? calculatedEnemyHealth() : 0.0f; });

    UI_DEBUG_CALCULATION(deactivateTimer, [&]() {
        return !enableWidget() || isVatsTarget() ||
               (eCurrentTargetType == EnemyHealthTargetType::AUTO_AIM && hasAutoAimTarget() && receivedAutoAimEvent());
    });
    UI_DEBUG_CALCULATION(refreshTimer, [&]() { return !deactivateTimer() && (updateHealthTarget() || autoAimTargetCleared()); });

    if (refreshTimer())
        HealthDisplayTimer.StartCountdownMS(iEnemyHealthDisplayTime.Int());
    else if (HealthDisplayTimer.QIsActive() && deactivateTimer())
        HealthDisplayTimer.DeactivateTimer();

    UI_DEBUG_CALCULATION(showLegendaryIcon, [&]() { return ActorUtils::IsLegendaryNPC(mustDeref(pactor())); });
    UI_DEBUG_CALCULATION(showSkullIcon, [&]() { return pactor()->GetLevel() - pPlayer->GetLevel() >= iHUDEnemyHealthSkullIconLevelDifference.Int(); });

    if (enableWidget()) {
        HUDEnemyHealthDisplayData nextHealthData;
        nextHealthData.TargetName = nextTargetName();
        nextHealthData.EnemyHealth = nextEnemyHealth();
        nextHealthData.BackgroundHealth = nextBackgroundHealth();
        nextHealthData.UseHUDWarningColor = nextColor();
        nextHealthData.ShowLegendaryIcon = showLegendaryIcon();
        nextHealthData.ShowSkullIcon = showSkullIcon();
        CurrentEnemyHealthData.SetValueIfDifferent(nextHealthData);
    } else {
        hCurrentHealthTarget.ClearValue();
        eCurrentTargetType = EnemyHealthTargetType::NO_TARGET;
        CurrentEnemyHealthData.ClearValueIfHasValue();
    }

    SendDebugLogEvent();
}
