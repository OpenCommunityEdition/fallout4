#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandsummonedeffect.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

CommandSummonedEffect::CommandSummonedEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell,
                                             apEffect) {}
