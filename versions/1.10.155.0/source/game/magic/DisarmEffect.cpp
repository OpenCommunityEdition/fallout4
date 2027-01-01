#include "game/ai/actor.h"
#include "game/magic/disarmeffect.local.h"
#include "game/magic/staggereffect.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

DisarmEffect::DisarmEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : StaggerEffect(apCaster, apSpell, apEffect) {}
