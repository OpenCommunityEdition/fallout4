#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_actorvalueowner.local.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.h"
#include "game/ai/processlists.h"
#include "game/gameenums.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadGame *pSaveLoadGame;
namespace DragonSoulGained { void NotifyOfDragonSoulGained(); }
namespace ActorUtils { bool CanAlterActorValue(Actor &arActor, const ActorValueInfo &arInfo); }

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

void Actor::SetCachedActorValueDirty(const ActorValueInfo &arInfo) {
    if (pCurrentProcess && pCurrentProcess->QCachedValues()) {
        if (arInfo.IsFlagSet(ActorValue::CACHE) ? true : false)
            pCurrentProcess->QCachedValues()->SetActorValueDirty(arInfo);
        if (arInfo.IsFlagSet(ActorValue::CACHE_PERMANENT) ? true : false)
            pCurrentProcess->QCachedValues()->SetPermanentActorValueDirty(arInfo);
    }
}

template <class T>
void Actor::AlterActorValue(const ActorValueInfo &arInfo, T &arFunctor, Actor *apSource) {
    if (ActorUtils::CanAlterActorValue(*this, arInfo)) {
        float foldValue = GetActorValue(arInfo);
        float fdelta = arFunctor();
        SetCachedActorValueDirty(arInfo);
        for (unsigned int i = 0; i < arInfo.QDependentActorValueCount(); ++i) {
            const ActorValueInfo *pdependentAV = arInfo.QDependentActorValue(i);
            if (pdependentAV) {
                SetCachedActorValueDirty(*pdependentAV);
                AVStorage.RemoveBaseActorValue(*pdependentAV);
            }
        }
        if (fdelta != 0.0f)
            HandleActorValueModified(arInfo, foldValue, fdelta, apSource);
    }
}

SetBaseActorValueFunctor::SetBaseActorValueFunctor(Actor *apOwner, const ActorValueInfo &arInfo, float afNewValue) : pOwner(apOwner),
                                                   pInfo(&arInfo), fNewValue(afNewValue) {}

float SetBaseActorValueFunctor::operator()() {
    float foldValue = 0.0f;
    pOwner->GetBaseActorValueDirect(*pInfo, foldValue);
    pOwner->SetBaseActorValueDirect(*pInfo, fNewValue);
    return fNewValue - foldValue;
}

void Actor::SetBaseActorValue(const ActorValueInfo &arInfo, float afValue) {
    SetBaseActorValueFunctor procedure(this, arInfo, afValue);
    AlterActorValue(arInfo, procedure, nullptr);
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

void Actor::ModBaseActorValue(const ActorValueInfo &arInfo, float afDelta) {
    ModBaseActorValueFunctor procedure(this, arInfo, afDelta);
    AlterActorValue(arInfo, procedure, nullptr);
}

ModActorValueFunctor::ModActorValueFunctor(Modifiers *apModifiers, ACTOR_VALUE_MODIFIER aeModifier, float afNewValue) :
                                           pModifiers(apModifiers), eModifier(aeModifier), fNewValue(afNewValue) {}

float ModActorValueFunctor::operator()() {
    float fValue = pModifiers->fModifiers[eModifier];
    pModifiers->fModifiers[eModifier] = fNewValue;
    return fNewValue - fValue;
}

const Modifiers *Actor::GetModifiers(const ActorValueInfo &arInfo) const {
    const Modifiers *presult = GetLocalModifiers(arInfo);
    if (!presult)
        presult = AVStorage.GetModifiers(arInfo);
    return presult;
}

Modifiers *Actor::AddModifiers(const ActorValueInfo &arInfo) {
    Modifiers *presult = GetLocalModifiers(arInfo);
    if (!presult)
        presult = AVStorage.AddModifiers(arInfo);
    return presult;
}

void Actor::DeleteModifiers(const ActorValueInfo &arInfo) {
    const Modifiers *presult = GetLocalModifiers(arInfo);
    if (!presult)
        AVStorage.DeleteModifiers(arInfo);
}

void Actor::ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo, float afDelta) {
    ModActorValue(aeModifier, arInfo, afDelta, nullptr);
}

float Actor::GetActorValueUncached(const ActorValueInfo &arInfo) const {
    float fvalue = GetBaseActorValue(arInfo);
    const Modifiers *pmodifiers = GetModifiers(arInfo);
    return (pmodifiers ? pmodifiers->GetSum() : 0.0f) + fvalue;
}

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo &arInfo) const {
    float fvalue = GetBaseActorValue(arInfo);
    const Modifiers *pmodifiers = GetModifiers(arInfo);
    return (pmodifiers ? pmodifiers->fModifiers[AVM_PERMANENT] : 0.0f) + fvalue;
}

float Actor::GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo) const {
    const Modifiers *pmodifiers = GetModifiers(arInfo);
    return pmodifiers ? pmodifiers->fModifiers[aeModifier] : 0.0f;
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

void Actor::InventoryWeightModified(Actor *apActor, float afOriginalValue, float afNewValue) {
    SpeedAffectingValueModified(apActor);
    if (apActor->QIsPlayer() && afNewValue > afOriginalValue) {
        unsigned int uimaxWeight = static_cast<unsigned int>(apActor->GetMaxCarryWeight());
        if (static_cast<unsigned int>(afOriginalValue) <= uimaxWeight && static_cast<unsigned int>(afNewValue) > uimaxWeight)
            pPlayer->CheckOverEncumbered(true);
    }
}

void Actor::SpeedMultModifiedCallback(Actor *apActor, const ActorValueInfo &, float, float, Actor *) {
    SpeedAffectingValueModified(apActor);
}

void Actor::CheckActorValueDamaged(const ActorValueInfo &arInfo) {
    float fpermanentValue = GetPermanentActorValue(arInfo);
    float fvalue = GetActorValue(arInfo);
    CheckActorValueDamaged(this, arInfo, fpermanentValue, fvalue - fpermanentValue);
}

namespace {

void EnduranceConditionModified(Actor &arActor, bool abCrippleStatusChanged, float afNewValue) {}

void BrainConditionModified(Actor &arActor, bool abCrippleStatusChanged, float afNewValue) {
    if (abCrippleStatusChanged) {
        if (afNewValue > 0.0f)
            arActor.SetBaseActorValue(ActorValue::QAGGRESSION(), static_cast<float>(arActor.GetActorBaseAggression()));
        else
            arActor.SetBaseActorValue(ActorValue::QAGGRESSION(), 3.0f);
    }
}

}  // namespace

void Actor::APModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    apActor->NotifyOfActorValueChanged(arInfo);
    if (PowerArmor::QActorInPowerArmor(*apActor))
        PowerArmor::HandleActionPointsModified(*apActor, afOriginalValue, afDelta);
}

void Actor::ItemChargeModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    if (apActor) {
        if (afOriginalValue > 0.0f && afOriginalValue + afDelta <= 0.0f) {
            MagicCaster *pcaster = nullptr;
            if (&arInfo == &ActorValue::QLEFT_ITEM_CHARGE())
                pcaster = apActor->GetMagicCaster(MagicSystem::LEFT_HAND);
            else if (&arInfo == &ActorValue::QRIGHT_ITEM_CHARGE())
                pcaster = apActor->GetMagicCaster(MagicSystem::RIGHT_HAND);
            if (pcaster && pcaster->QCurrentSpell() && pcaster->QCurrentSpell()->GetCastingType() == MagicSystem::CONCENTRATION)
                pcaster->InterruptCast(false);
        }
    }
}

void Actor::StaminaModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    apActor->NotifyOfActorValueChanged(arInfo);
}

void Actor::ExperienceModifiedCallback(Actor *apActor, const ActorValueInfo &arInfo, float afOriginalValue, float afDelta, Actor *) {
    if (apActor->QIsPlayer())
        pPlayer->OnExperienceModified(afOriginalValue, afDelta);
    apActor->NotifyOfActorValueChanged(arInfo);
}

void Actor::NotifyOfActorValueChanged(const ActorValueInfo &arValueInfo) {
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::Notify(ActorValueEvents::ActorValueChangedEvent(arValueInfo, this));
    for (unsigned int deriveIdx = 0; deriveIdx < arValueInfo.QDependentActorValueCount(); ++deriveIdx) {
        const ActorValueInfo *pdependentAV = arValueInfo.QDependentActorValue(deriveIdx);
        if (pdependentAV)
            BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::Notify(ActorValueEvents::ActorValueChangedEvent(*pdependentAV, this));
    }
}

void Actor::HandleRestoreActorValue(const ActorValueInfo &arInfo, float afSecondsElapsed) {
    float frate = GetRestoreActorValueRate(arInfo);
    if (frate > 0.0f)
        RestoreActorValue(arInfo, frate * afSecondsElapsed);
}

bool InterruptWardSpellsMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster && apCaster->QCurrentSpell() && apCaster->QCurrentSpell()->GetCastingType() == MagicSystem::CONCENTRATION &&
        apCaster->QCurrentSpell()->HasActorValueEffect(ActorValue::QWARD_POWER()))
        apCaster->InterruptCast(false);
    return true;
}

void Actor::ParalysisModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (afOriginalValue == 0.0f) {
        if (afDelta != 0.0f)
            apActor->SetParalyzed(true);
    } else if (afOriginalValue + afDelta == 0.0f) {
        apActor->SetParalyzed(false);
    }
}

void Actor::InvisibilityModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (apActor && afDelta != 0.0f) {
        if (afOriginalValue == 0.0f)
            apActor->SetInvisible(true);
        else if (afOriginalValue == -afDelta)
            apActor->SetInvisible(false);
    }
}

void Actor::ConfidenceModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (apActor && afDelta != 0.0f && apActor->QCombatController())
        apActor->QCombatController()->GetCombatState()->SetConfidence(static_cast<ACTOR_CONFIDENCE>(static_cast<unsigned int>(afOriginalValue + afDelta)));
}

void Actor::DamageResistanceModifiedCallback(Actor *apActor, const ActorValueInfo &, float, float afDelta, Actor *) {
    if (apActor && afDelta != 0.0f) {
        apActor->ResetArmorRating();
        ProcessLists::QInstance().ForEachHighActor([&apActor](Actor &arActor) -> BSContainer::ForEachResult {
            arActor.ResetDamagePerSecond(apActor);
            return BSContainer::Continue;
        });
    }
}

void Actor::CombatHealthRegenMultModifiedCallback(Actor *apActor, const ActorValueInfo &, float, float afDelta, Actor *) {
    if (apActor->pCurrentProcess && afDelta > 0.0f)
        apActor->pCurrentProcess->SetRegenDelay(ActorValue::QHEALTH(), 0.0f);
}

void Actor::DragonSoulsModifiedCallback(Actor *, const ActorValueInfo &, float, float afDelta, Actor *) {
    if (afDelta > 0.0f)
        DragonSoulGained::NotifyOfDragonSoulGained();
}

void Actor::BlockFlyingModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (afOriginalValue == 0.0f && afDelta > 0.0f)
        apActor->SetFlightBlocked(true);
    else if (afOriginalValue > 0.0f && afOriginalValue + afDelta <= 0.0f)
        apActor->SetFlightBlocked(false);
}

void Actor::TelekinesisModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta, Actor *) {
    if (apActor && apActor->QIsPlayer())
        pPlayer->SetTelekinesis(afOriginalValue + afDelta);
}

void Actor::ClearCachedActorValues(bool abResetBaseValues) {
    if (pCurrentProcess)
        pCurrentProcess->ClearCachedActorValues();
    if (abResetBaseValues)
        AVStorage.ClearBaseValues();
}

void Actor::HandleUpdatePlayerLevel() {
    if (!QIsPlayer())
        ClearBaseSkillsAndAttributes();
}

const ActorValueInfo &Actor::GetActionCostActorValue() const {
    return ActorValue::QACTION_POINTS();
}
