#include "game/ai/actor.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void CombatPathingSearchPolicyStandard::Setup(Actor *apActor) {
    if (apActor) {
        bLargeActor = apActor->UsesLargeActorPathing();
        bCanWalk = apActor->DoesWalk();
        bCanSwim = apActor->FightsInWater();
        bCanFloat = apActor->DoesFloat();
    }
}
