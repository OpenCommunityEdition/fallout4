#include "bscore/bstarray.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/bgscreatedobjectmanager.local.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

namespace { bool MatchesHelper(MagicItem *, const BSTArray<EffectItem, BSTArrayHeapAllocator> &); }

namespace {

MatchCreatedItemFunctor::MatchCreatedItemFunctor(const BSTArray<EffectItem, BSTArrayHeapAllocator> &arEffectDataA) : rEffectDataA(arEffectDataA) {}

bool MatchCreatedItemFunctor::operator()(const BGSCreatedObjectManager::CreatedMagicItemData &arData) {
    return MatchesHelper(arData.pCreatedItem, rEffectDataA);
}

}  // namespace
