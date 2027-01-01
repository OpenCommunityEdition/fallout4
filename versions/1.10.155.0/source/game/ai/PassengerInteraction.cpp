#include "game/ai/actor.h"
#include "game/ai/passengerinteraction.h"
#include "game/ai/refrinteraction.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

PassengerInteraction::PassengerInteraction() {
    pSeatKeyword = 0;
}

PassengerInteraction::PassengerInteraction(Actor &arRider, TESObjectREFR &arTargetMount) : RefrInteraction(arRider, arTargetMount),
    pSeatKeyword(0) {
}

RefrInteraction::INTERACT_METHOD PassengerInteraction::QInteractMethod() const {
    return PASSENGER_MOUNT;
}

SIT_SLEEP_STATE PassengerInteraction::QExpectedSitSleepState() const {
    return SIT_SLEEP_WAITING_FOR_SIT_ANIM;
}

bool PassengerInteraction::CanInteractionTeleport() const {
    return false;
}
