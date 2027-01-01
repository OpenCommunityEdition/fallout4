#include "shared/ai/actorvalue.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/scrollitem.h"

bool ScrollItem::GetSkillUsageData(MagicItem::SkillUsageData &arSkillUsageData) const {
    return false;
}

const ActorValueInfo *ScrollItem::GetAssociatedSkill() const {
    return 0;
}

MagicSystem::CastingType ScrollItem::GetCastingType() const {
    return MagicSystem::FIRE_AND_FORGET;
}

MagicSystem::SpellType ScrollItem::GetSpellType() const {
    return MagicSystem::SCROLL;
}
