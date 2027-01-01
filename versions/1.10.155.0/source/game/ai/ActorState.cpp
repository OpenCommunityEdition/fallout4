#include "game/ai/actorstate.h"

bool ActorState::DoSetMoveMode(unsigned short anMoveMode) {
    nMoveMode = anMoveMode;
    return true;
}

unsigned short ActorState::DoGetMoveMode() const {
    return static_cast<unsigned short>(nMoveMode);
}

void ActorState::SetReloadingImpl(bool abValue) {}
