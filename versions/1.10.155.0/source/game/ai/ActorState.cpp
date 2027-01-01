#include "game/ai/actorstate.h"
#include "shared/misc/enums.h"

bool ActorState::SetWeaponMagicDrawn(bool abTF) {
    if (nWeaponState != (abTF ? 4 : 1))
        nWeaponState = abTF ? 3 : 0;
    return true;
}

bool ActorState::SetWeaponState(WEAPON_STATE aeState) {
    nWeaponState = aeState;
    return true;
}

bool ActorState::DoSetMoveMode(unsigned short anMoveMode) {
    nMoveMode = anMoveMode;
    return true;
}

bool ActorState::DoSetMoveModeBits(unsigned short asBits) {
    nMoveMode |= asBits;
    return true;
}

bool ActorState::DoClearMoveModeBits(unsigned short asBits) {
    nMoveMode &= ~static_cast<int>(asBits);
    return true;
}

unsigned short ActorState::DoGetMoveMode() const {
    return static_cast<unsigned short>(nMoveMode);
}

void ActorState::SetReloadingImpl(bool abValue) {}
