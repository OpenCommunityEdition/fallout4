#include "game/magic/damageeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/magic/valuemodifiereffect.h"
#include "shared/magic/effectarchetype.h"

namespace {

ActiveEffectFactory::AutoAERegistrar damageRegistrar(EffectArchetypes::DAMAGE, DamageEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);

}  // namespace
