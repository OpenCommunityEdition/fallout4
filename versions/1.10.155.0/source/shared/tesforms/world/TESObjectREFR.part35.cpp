// @f4 0x14042e830
// ActorValueOwner::SetActorValue   actorvalueowner.h:58
#include "ActorValueOwner.h"

// src: PC_PDB_2019 ActorValueOwner; retail dispatch to SetBaseActorValue.
void ActorValueOwner::SetActorValue(const ActorValueInfo& arInfo, float afValue)
{
    SetBaseActorValue(arInfo, afValue);
}
