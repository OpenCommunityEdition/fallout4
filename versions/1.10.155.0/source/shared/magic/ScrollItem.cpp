#include "bsmain/queuedfiles.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/scrollitem.h"
#include "shared/magic/spellitem.h"

ScrollItem::ScrollItem() {
    SetFormType(SCRL_ID);
    SpellItem::InitializeData();
}

void ScrollItem::InitItemImpl() {
    bool skip = (GetFormFlags() >> 3 & 1) != 0;
    if (!skip)
        SpellItem::InitItemImpl();
}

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
