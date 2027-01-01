#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/cureeffect.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

namespace {

ActiveEffectFactory::AutoAERegistrar cureDiseaseRegistrar(EffectArchetypes::CURE_DISEASE, CureEffect::InstantiateCureDisease, 0,
    ActiveEffect::CheckTargetActorsOnly);

ActiveEffectFactory::AutoAERegistrar cureParalysisRegistrar(EffectArchetypes::CURE_PARALYSIS, CureEffect::InstantiateCureParalysis, 0,
    ActiveEffect::CheckTargetActorsOnly);

ActiveEffectFactory::AutoAERegistrar cureAddictionRegistrar(EffectArchetypes::CURE_ADDICTION, CureEffect::InstantiateCureAddiction, 0,
    ActiveEffect::CheckTargetActorsOnly);

ActiveEffectFactory::AutoAERegistrar curePoisonRegistrar(EffectArchetypes::CURE_POISON, CureEffect::InstantiateCurePoison, 0,
    ActiveEffect::CheckTargetActorsOnly);

}  // namespace

CureEffect::CureEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect, MagicSystem::SpellType aeSpellType) :
                       ActiveEffect(apCaster, apSpell, apEffect), eSpellType(aeSpellType), eArchetypeID(EffectArchetypes::ARCHETYPE_NONE) {}

CureEffect::CureEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect, EffectArchetypes::ArchetypeID aeSpellType) :
                       ActiveEffect(apCaster, apSpell, apEffect), eSpellType(MagicSystem::SPELL), eArchetypeID(aeSpellType) {}

void CureEffect::Start() {
    if (eArchetypeID == EffectArchetypes::ARCHETYPE_NONE)
        QTarget()->Dispel(eSpellType);
    else
        QTarget()->Dispel(eArchetypeID, 0);
}
