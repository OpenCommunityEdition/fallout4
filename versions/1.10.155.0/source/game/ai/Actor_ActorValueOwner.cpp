#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_actorvalueowner.local.h"
#include "game/ai/actorstate.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;

SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);

namespace DragonSoulGained { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace DragonSoulGained

namespace DragonSoulGained {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfDragonSoulGained() {
    QEventSource().Notify(Event());
}

}  // namespace DragonSoulGained

SetBaseActorValueFunctor::SetBaseActorValueFunctor(Actor *apOwner, const ActorValueInfo &arInfo, float afNewValue) : pOwner(apOwner),
                                                   pInfo(&arInfo), fNewValue(afNewValue) {}

float SetBaseActorValueFunctor::operator()() {
    float foldValue = 0.0f;
    pOwner->GetBaseActorValueDirect(*pInfo, foldValue);
    pOwner->SetBaseActorValueDirect(*pInfo, fNewValue);
    return fNewValue - foldValue;
}

ModBaseActorValueFunctor::ModBaseActorValueFunctor(Actor *apOwner, const ActorValueInfo &arInfo, float afDelta) : pOwner(apOwner),
                                                   pInfo(&arInfo), fDelta(afDelta) {}

float ModBaseActorValueFunctor::operator()() {
    float foldBase = 0.0f;
    pOwner->GetBaseActorValueDirect(*pInfo, foldBase);
    float fnewBase = foldBase + fDelta;
    pOwner->SetBaseActorValueDirect(*pInfo, fnewBase);
    return fnewBase - foldBase;
}

ModActorValueFunctor::ModActorValueFunctor(Modifiers *apModifiers, ACTOR_VALUE_MODIFIER aeModifier, float afNewValue) :
                                           pModifiers(apModifiers), eModifier(aeModifier), fNewValue(afNewValue) {}

float ModActorValueFunctor::operator()() {
    float fValue = pModifiers->fModifiers[eModifier];
    pModifiers->fModifiers[eModifier] = fNewValue;
    return fNewValue - fValue;
}

void Actor::DeleteModifiers(const ActorValueInfo &arInfo) {
    Modifiers *presult = GetLocalModifiers(arInfo);
    if (!presult)
        AVStorage.DeleteModifiers(arInfo);
}

void Actor::ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo, float afDelta) {
    ModActorValue(aeModifier, arInfo, afDelta, 0);
}

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo &arInfo) const {
    float fbaseValue = GetBaseActorValue(arInfo);
    Modifiers *presult = GetLocalModifiers(arInfo);
    if (!presult)
        presult = const_cast<Modifiers *>(AVStorage.GetModifiers(arInfo));
    return (presult ? presult->fModifiers[0] : 0.0f) + fbaseValue;
}

float Actor::GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo) const {
    const Actor *base = this;
    const ActorValueInfo *rbx = &arInfo;
    Modifiers *presult = const_cast<Actor *>(base)->GetLocalModifiers(arInfo);
    if (!presult) {
        presult = const_cast<Modifiers *>(base->AVStorage.GetModifiers(*rbx));
        if (!presult)
            return 0.0f;
    }
    return presult->fModifiers[aeModifier];
}

void Actor::ArmorSkillModifiedCallback(Actor *apActor, const ActorValueInfo &arActorValueInfo, float afValue, float afValue2,
                                       Actor *apActor2) {
    if (apActor)
        apActor->ResetArmorRating();
}

void Actor::SpeedAffectingValueModified(Actor *apActor) {
    if (!pSaveLoadGame->GetSaveGameLoading())
        apActor->ForceUpdateCachedMovementType();
}

void Actor::CheckActorValueDamaged(const ActorValueInfo &arInfo) {
    float fpermanent = GetPermanentActorValue(arInfo);
    CheckActorValueDamaged(this, arInfo, fpermanent, GetActorValue(arInfo) - fpermanent);
}

namespace {

void EnduranceConditionModified(Actor &arActor, bool abCrippleStatusChanged, float afNewValue) {}

void BrainConditionModified(Actor &arActor, bool abCrippleStatusChanged, float afNewValue) {
    if (abCrippleStatusChanged) {
        if (afNewValue > 0.0f)
            arActor.SetBaseActorValue(ActorValue::QAGGRESSION(), arActor.GetActorBaseAggression());
        else
            arActor.SetBaseActorValue(ActorValue::QAGGRESSION(), 3.0f);
    }
}

}  // namespace

void Actor::StaminaModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    apActor->NotifyOfActorValueChanged(arInfo);
}

void Actor::ExperienceModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    if (apActor->QIsPlayer())
        pPlayer->OnExperienceModified(afOriginalValue, afDelta);
    apActor->NotifyOfActorValueChanged(arInfo);
}

void Actor::HandleRestoreActorValue(const ActorValueInfo &arInfo, float afSecondsElapsed) {
    float frate = GetRestoreActorValueRate(arInfo);
    if (frate > 0.0f)
        RestoreActorValue(arInfo, frate * afSecondsElapsed);
}

void Actor::BlockFlyingModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (afOriginalValue == 0.0f && afDelta > 0.0f) {
        apActor->SetFlightBlocked(true);
    } else if (afOriginalValue > 0.0f && afOriginalValue + afDelta <= 0.0f)
        apActor->SetFlightBlocked(false);
}

void Actor::TelekinesisModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (apActor && apActor->QIsPlayer())
        pPlayer->SetTelekinesis(afOriginalValue + afDelta);
}

void Actor::ClearCachedActorValues(bool abResetBaseValues) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        pAIProcess->ClearCachedActorValues();
    if (abResetBaseValues)
        AVStorage.ClearBaseValues();
}

const ActorValueInfo &Actor::GetActionCostActorValue() const {
    return ActorValue::QACTION_POINTS();
}
