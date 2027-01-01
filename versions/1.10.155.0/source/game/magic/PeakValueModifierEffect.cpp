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

PeakValueModifierEffect::PeakValueModifierEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ValueModifierEffect(apCaster,
                                                 apSpell, apEffect) {
    spNext = 0;
}

PeakValueModifierEffect::~PeakValueModifierEffect() {
    ClearTarget();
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
