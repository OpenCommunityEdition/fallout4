#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

namespace {

bool SpellRequiresUpdate(const MagicItem &arSpell) {
    return arSpell.GetDelivery() == MagicSystem::AIMED && arSpell.GetCastingType() == MagicSystem::CONCENTRATION;
}

}  // namespace
