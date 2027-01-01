#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/interactions.h"
#include "game/ai/refrinteraction.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> fHorseControlsDampenTimeMultiplierS("fHorseControlsDampenTimeMultiplier:Controls", 10.0f);

RefrInteraction::INTERACT_METHOD MountInteraction::QInteractMethod() const {
    return MOUNT;
}

SIT_SLEEP_STATE MountInteraction::QExpectedSitSleepState() const {
    return SIT_SLEEP_WAITING_FOR_SIT_ANIM;
}

BSPointerHandle<Actor> MountInteraction::GetTargetActorHandle() const {
    return BSPointerHandle<Actor>(hTargetRefr);
}

void MountInteraction::EndInteractionFinalizeImpl() {
    EndMountState();
}

bool MountInteraction::CanInteractionTeleport() const {
    return true;
}
