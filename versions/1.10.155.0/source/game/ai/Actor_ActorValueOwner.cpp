#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_actorvalueowner.local.h"
#include "game/ai/actorvaluestorage.h"
#include "shared/ai/actorvalue.h"
#include "shared/sharedenums.h"

SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);

SetBaseActorValueFunctor::SetBaseActorValueFunctor(Actor *apOwner, const ActorValueInfo &arInfo, float afNewValue) : pOwner(apOwner), pInfo(&arInfo), fNewValue(afNewValue) {}

ModBaseActorValueFunctor::ModBaseActorValueFunctor(Actor *apOwner, const ActorValueInfo &arInfo, float afDelta) : pOwner(apOwner), pInfo(&arInfo), fDelta(afDelta) {}

ModActorValueFunctor::ModActorValueFunctor(Modifiers *apModifiers, ACTOR_VALUE_MODIFIER aeModifier, float afNewValue) : pModifiers(apModifiers), eModifier(aeModifier), fNewValue(afNewValue) {}

float ModActorValueFunctor::operator()() {
    float fValue = pModifiers->fModifiers[eModifier];
    pModifiers->fModifiers[eModifier] = fNewValue;
    return fNewValue - fValue;
}
