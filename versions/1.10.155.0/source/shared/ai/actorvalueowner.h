#pragma once
#include "shared/sharedenums.h"

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
    virtual float GetActorValue(const ActorValueInfo & arInfo) const { return 0.0f; }
    virtual float GetPermanentActorValue(const ActorValueInfo & arInfo) const { return 0.0f; }
    virtual float GetBaseActorValue(const ActorValueInfo & arInfo) const { return 0.0f; }
    virtual void SetBaseActorValue(const ActorValueInfo & arInfo, float afValue) {}
    virtual void ModBaseActorValue(const ActorValueInfo & arInfo, float afDelta) {}
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo & arInfo, float afDelta) {}
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo & arInfo) const { return 0.0f; }
    virtual void RestoreActorValue(const ActorValueInfo & arInfo, float afAmount) {}
    virtual void SetActorValue(const ActorValueInfo & arInfo, float afValue) { SetBaseActorValue(arInfo, afValue); }
    virtual bool GetIsPlayerOwner() const;
    float GetClampedActorValue(const ActorValueInfo & arInfo) const;
};
