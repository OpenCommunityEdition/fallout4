#include "game/magic/actormagiccaster.h"
#include "game/magic/actormagiccaster.local.h"
#include "game/magic/referenceeffectcontrollers.h"

namespace {

ClearControllerEnchantmentEffectsVisitor::ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController *apController) : pController(apController) {}

}  // namespace

void ActorMagicCaster::UpdateLight() {}
