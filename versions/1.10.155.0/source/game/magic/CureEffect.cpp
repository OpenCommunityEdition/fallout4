#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/cureeffect.h"
#include "game/magic/magictarget.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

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
