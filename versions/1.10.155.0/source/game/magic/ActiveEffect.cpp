#include "bscore/bsstring.h"
#include "game/magic/activeeffect.h"
#include "game/magic/activeeffect.local.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/spellitem.h"

namespace {

FindAppropriateDisplaceEffect::FindAppropriateDisplaceEffect(const MagicItem *apDisplacementSpell, const SpellItem *apCompareAgainst) :
                                                             pDisplacementSpell(apDisplacementSpell), pSpell(apCompareAgainst),
                                                             bFound(false) {}

}  // namespace

ActiveEffectReplaceTagsFunc::ActiveEffectReplaceTagsFunc(ActiveEffect *apEffect, const char *apBeginTagFormat,
                                                         const char *apEndTagFormat) : pEffect(apEffect),
                                                         pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat) {}
