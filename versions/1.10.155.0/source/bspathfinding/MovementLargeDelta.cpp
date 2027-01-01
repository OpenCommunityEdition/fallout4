#include "bscore/bscoretypes.h"
#include "bspathfinding/movementlargedelta.h"

extern const float DEG_TO_RAD;

namespace {

const float fMaxForwardAngleSC = DEG_TO_RAD * 15.0f;

}  // namespace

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

void ForEachPossibleFromState(IEnumVisitor &arVisitor) {
    CurrentState fromState;
    fromState.eFromSpeed = STANDING;
    fromState.eFromDirection = FROM_FACING_FORWARD;
    BSContainer::ForEachResult eres = arVisitor(fromState);
    if (eres == BSContainer::Continue) {
        for (unsigned int j = 1; eres == BSContainer::Continue && j < 3; ++j) {
            fromState.eFromSpeed = static_cast<SPEED>(j);
            for (unsigned int i = 0; eres == BSContainer::Continue && i < 4; ++i) {
                fromState.eFromDirection = static_cast<FROM_DIRECTION>(i);
                eres = arVisitor(fromState);
            }
        }
    }
}

void ForEachPossibleToState(IEnumVisitor &arVisitor) {
    DesiredState toState;
    toState.eToSpeed = STANDING;
    toState.eToDirection = TO_FACING_FORWARD;
    BSContainer::ForEachResult eres = arVisitor(toState);
    if (eres == BSContainer::Continue) {
        unsigned int i = 1;
        for (unsigned int j = 4; eres == BSContainer::Continue && j < 7; ++j) {
            toState.eToDirection = static_cast<TO_DIRECTION>(j);
            eres = arVisitor(toState);
        }
        BSContainer::ForEachResult groupResult = eres;
        for (; groupResult == BSContainer::Continue && i < 3; ++i) {
            toState.eToSpeed = static_cast<SPEED>(i);
            for (unsigned int index = 0; groupResult == BSContainer::Continue && index < 7; ++index) {
                toState.eToDirection = static_cast<TO_DIRECTION>(index);
                groupResult = arVisitor(toState);
            }
        }
    }
}

}  // namespace MovementLargeDelta
