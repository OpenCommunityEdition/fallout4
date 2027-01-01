#include "bscore/bstarray.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tempeffects/bsterraineffect.local.h"

EffectBoneFunctor::EffectBoneFunctor(BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> &arTerrainAdjustmentsA, BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> &arDynamicAdjustmentsA) : rTerrainAdjustmentsA(arTerrainAdjustmentsA), rDynamicAdjustmentsA(arDynamicAdjustmentsA) {}
