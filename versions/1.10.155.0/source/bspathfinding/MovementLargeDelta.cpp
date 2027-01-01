#include "bspathfinding/movementlargedelta.h"

namespace MovementLargeDelta {

void DesiredState::Clear() {
    eToSpeed = STANDING;
    eToDirection = TO_FACING_FORWARD;
}

void IdleSelectionData::Clear() {
    FromState.eFromSpeed = STANDING;
    FromState.eFromDirection = FROM_FACING_FORWARD;
    ToState.eToSpeed = STANDING;
    ToState.eToDirection = TO_FACING_FORWARD;
}

IEnumVisitor::~IEnumVisitor() {}

unsigned int GetUInt32(const CurrentState &arFromState) {
    return arFromState.eFromSpeed << 16 | arFromState.eFromDirection;
}

unsigned int GetUInt32(const DesiredState &arFromState) {
    return arFromState.eToSpeed << 16 | arFromState.eToDirection;
}

}  // namespace MovementLargeDelta
