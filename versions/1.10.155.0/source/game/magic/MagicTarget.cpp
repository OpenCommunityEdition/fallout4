#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/magictarget.local.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemfindkeywordfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"

extern ActiveEffect *(*InstantiateFunctionsA[50])(Actor *, MagicItem *, EffectItem *);
extern bool (*CheckCastFunctionsA[50])(MagicCaster *, MagicItem *, EffectItem *, unsigned int &);
extern bool (*CheckTargetFunctionsA[50])(ActiveEffectFactory::CheckTargetArgs &);

namespace ActiveEffectFactory {

void RegisterActiveEffect(EffectArchetypes::ArchetypeID aeArchetype,
                          ActiveEffect *(*apInstantiateFunction)(Actor *, MagicItem *, EffectItem *),
                          bool (*apCheckCastFunction)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &),
                          bool (*apCheckTargetFunction)(CheckTargetArgs &)) {
    InstantiateFunctionsA[aeArchetype] = apInstantiateFunction;
    CheckCastFunctionsA[aeArchetype] = apCheckCastFunction;
    CheckTargetFunctionsA[aeArchetype] = apCheckTargetFunction;
}

}  // namespace ActiveEffectFactory

IsSpellTargetFunctor::IsSpellTargetFunctor(MagicItem *apSpell) : pCheckSpell(apSpell), bFound(false) {}

bool IsSpellTargetFunctor::QFound() const {
    return bFound;
}

IsSpellTypeTargetFunctor::IsSpellTypeTargetFunctor(MagicSystem::SpellType aeSpellType) : eSpellType(aeSpellType), bFound(false) {}

bool IsSpellTypeTargetFunctor::QFound() const {
    return bFound;
}

FindEffectKeywordOnTargetFunctor::FindEffectKeywordOnTargetFunctor(const BGSKeyword *apKeyword) : MagicItemFindKeywordFunctor(apKeyword),
                                                                   pSpell(0) {}

MagicItem *FindEffectKeywordOnTargetFunctor::QSpell() const {
    return pSpell;
}

namespace {

HasSameUsageEffect::HasSameUsageEffect(const EffectItem *apUsage) : pUsage(apUsage) {
    spFoundEffect = 0;
}

ResetElapsedTimeMatchingEffects::ResetElapsedTimeMatchingEffects(const MagicTarget::AddTargetData &arData, float afResistance) :
                                                                 rData(arData), fResistance(afResistance), bResetOne(false) {}

}  // namespace

MagicTarget::DispelFromBoundObject::DispelFromBoundObject(const MagicItem *apSpell,
                                                          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                                                          const TESBoundObject *apSource, const EffectItem *apSourceEffect,
                                                          MagicTarget *apTarget, MagicSystem::CastingSource aeSource) : pSpell(apSpell),
                                                          hCaster(ahCaster), pObject(apSource), pEffectItem(apSourceEffect),
                                                          pTarget(apTarget), eOnlyThisSource(aeSource) {}

namespace {

DispelEffectFunctor::DispelEffectFunctor(bool abDispelImmediately) : bDispelImmediately(abDispelImmediately) {}

}  // namespace

FindActiveEffectByIDFunctor::FindActiveEffectByIDFunctor(unsigned short ausID) : usID(ausID) {
    spFoundEffect = 0;
}
