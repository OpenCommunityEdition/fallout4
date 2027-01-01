#pragma once
#include "game/magic/activeeffect.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/magicsystemdefs.h"

class Actor;
class EffectItem;
class MagicItem;

class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect, EffectArchetypes::ArchetypeID aeSpellType);
    CureEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect, MagicSystem::SpellType aeSpellType);
    static ActiveEffect * InstantiateCureDisease(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * InstantiateCureParalysis(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * InstantiateCureAddiction(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static ActiveEffect * InstantiateCurePoison(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
protected:
    virtual void Start();
private:
    MagicSystem::SpellType eSpellType;  // 0x98
    EffectArchetypes::ArchetypeID eArchetypeID;  // 0x9c
};
