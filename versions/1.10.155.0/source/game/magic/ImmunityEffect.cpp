#include "game/magic/activeeffect.h"
#include "game/magic/immunityeffect.local.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"

namespace {

ActiveEffectFactory::AutoAERegistrar immunityRegistrar(EffectArchetypes::IMMUNITY, ImmunityEffect::Instantiate, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace
