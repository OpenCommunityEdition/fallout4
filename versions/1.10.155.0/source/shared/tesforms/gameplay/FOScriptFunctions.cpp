#include "shared/tesforms/objects/bgsprojectile.h"

namespace {

BGSProjectile::BGSProjectileFlags GetMotionTypeFromOffset(int aiOffset) {
    return static_cast<BGSProjectile::BGSProjectileFlags>(1 << (aiOffset + 16));
}

}  // namespace
