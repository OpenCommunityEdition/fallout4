#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/peakvaluemodifiereffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/bgskeyword.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar peakValueRegistrar(EffectArchetypes::PEAK_VALUE_MODIFIER, PeakValueModifierEffect::Instantiate, 0,
    ValueModifierEffect::CheckTarget);

}  // namespace

PeakValueModifierEffect::PeakValueModifierEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster,
                                                 apSpell, apEffect) {}

PeakValueModifierEffect::~PeakValueModifierEffect() {
    ClearTarget();
}

ActiveEffect *PeakValueModifierEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new PeakValueModifierEffect(apCaster, apSpell, apEffect);
}

BGSKeyword *PeakValueModifierEffect::GetKeyword() {
    return QEffectSetting()->GetAssociatedKeyword();
}

void PeakValueModifierEffect::OnAdd(MagicTarget *apOriginalTarget) {
    FindListPosition();
    ValueModifierEffect::OnAdd(apOriginalTarget);
}

void PeakValueModifierEffect::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    FindListPosition();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
}

int PeakValueModifierEffect::Compare(ActiveEffect *apCompare) {
    if (apCompare->QEffectSetting()->QEffectArchetype() == EffectArchetypes::PEAK_VALUE_MODIFIER &&
        IsPeakValueMatch(static_cast<PeakValueModifierEffect *>(apCompare)))
        return static_cast<int>(apCompare->GetMagnitude() - GetMagnitude());
    return ActiveEffect::Compare(apCompare);
}
