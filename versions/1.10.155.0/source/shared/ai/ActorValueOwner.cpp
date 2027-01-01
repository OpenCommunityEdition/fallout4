#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"

float ActorValueOwner::GetClampedActorValue(const ActorValueInfo &arInfo) const {
    return arInfo.ClampActorValue(GetActorValue(arInfo));
}

bool ActorValueOwner::GetIsPlayerOwner() const {
    return false;
}
