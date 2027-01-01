#include "game/ai/actor_magic.local.h"
#include "shared/magic/magicitem.h"

CastPowerItem::CastPowerItem() : pPower(0), fTimeRemaining(0.0f), pNext(0) {}

InterruptCastMagicCasterVisitor::InterruptCastMagicCasterVisitor(bool abRefund) : bRefund(abRefund) {}

namespace {

PreloadWornItemEnchantsVisitor::PreloadWornItemEnchantsVisitor() {}

UnloadWornItemEnchantsVisitor::UnloadWornItemEnchantsVisitor() {}

}  // namespace

UpdateMagicCasterVisitor::UpdateMagicCasterVisitor(float afDelta) : fDelta(afDelta) {}

void IsCastingMagicCasterVisitor::DefaultInit(MagicItem *apSpell) {
    pSpell = apSpell;
    bIgnoreReadyState = false;
    bFindAllCasters = false;
    ucCastersCasting = 0;
}

void IsCastingMagicCasterVisitor::SetFindAllCasters(bool abSetting) {
    bFindAllCasters = abSetting;
}
