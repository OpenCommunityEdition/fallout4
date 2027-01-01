#include "bspathfinding/movementlargedelta.h"

namespace MovementLargeDelta {

unsigned int GetUInt32(const CurrentState &arFromState) {
    return arFromState.eFromSpeed << 16 | arFromState.eFromDirection;
}

unsigned int GetUInt32(const DesiredState &arFromState) {
    return arFromState.eToSpeed << 16 | arFromState.eToDirection;
}

}  // namespace MovementLargeDelta
