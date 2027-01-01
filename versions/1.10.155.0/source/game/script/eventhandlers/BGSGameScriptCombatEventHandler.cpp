#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.local.h"
#include "shared/formcomponents/tesform.h"

namespace GameScript { bool SaveEmptyMap(BSStorage &); }
namespace GameScript { bool SaveEmptySet(BSStorage &); }

namespace GameScript { namespace {

void HitFilter::ChangeCause(unsigned __int64 aNewCause) {
    hCauseHandle = aNewCause;
}

HitFilter::HitFilter(unsigned __int64 ahCauseFilter, const TESForm *apSourceFilter, const TESForm *apProjectileFilter, CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter, CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter) : hCauseHandle(ahCauseFilter), uiSourceFormID(apSourceFilter ? apSourceFilter->GetFormID() : 0), uiProjectileFormID(apProjectileFilter ? apProjectileFilter->GetFormID() : 0), ePowerHit(aePowerHitFilter), eSneakHit(aeSneakHitFilter), eBashHit(aeBashHitFilter), eBlockHit(aeBlockHitFilter), bMatchFilter(abMatchFilter) {}

void MagicEffectApplyFilter::ChangeCaster(unsigned __int64 aNewCaster) {
    hCasterHandle = aNewCaster;
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

bool HitRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptyMap(arStorage);
}

bool MagicEffectApplyRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptyMap(arStorage);
}

bool RadiationDamageRegistrationList::SaveEmpty(BSStorage &arStorage) {
    return SaveEmptySet(arStorage);
}

}}  // namespace GameScript::Internal
