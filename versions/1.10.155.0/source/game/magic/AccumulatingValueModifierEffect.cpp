#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/magic/accumulatingvaluemodifiereffect.h"
#include "game/magic/accumulatingvaluemodifiereffect.local.h"
#include "game/magic/activeeffect.h"
#include "game/magic/valuemodifiereffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"

#undef BS_FILE
#define BS_FILE "Magic\\AccumulatingValueModifierEffect.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration;

ActiveEffect *AccumulatingValueModifierEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, BS_FILE, 64);
    return new AccumulatingValueModifierEffect(apCaster, apSpell, apEffect);
}

void AccumulatingValueModifierEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fAccumulatedMagnitude, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fMaximumMagnitude, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fHoldTimer, 4, 4);
}

FindMaxMagnitudeVisitor::FindMaxMagnitudeVisitor(AccumulatingValueModifierEffect *apIgnoreEffect) : spIgnoreEffect(apIgnoreEffect),
                                                 fMaxMagnitude(-1.0f) {}

float FindMaxMagnitudeVisitor::QMaxMagnitude() const {
    return fMaxMagnitude;
}

FinishActiveEffectVisitor::FinishActiveEffectVisitor(AccumulatingValueModifierEffect *apEndingEffect) : spEndingEffect(apEndingEffect),
                                                     bFound(false) {}

bool FinishActiveEffectVisitor::QFound() const {
    return bFound;
}

void AccumulatingValueModifierEffect::ModifyOnFinish(Actor *apActor, Actor *apActor2, float afValue) {
    SetMagnitude(fAccumulatedMagnitude);
    ValueModifierEffect::ModifyOnFinish(apActor, apActor2, GetMagnitude());
}

void AccumulatingValueModifierEffect::BeginHold() {
    fHoldTimer = fMagicAccumulatingModifierEffectHoldDuration.Float();
}
