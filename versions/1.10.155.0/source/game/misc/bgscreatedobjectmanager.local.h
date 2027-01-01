#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "game/misc/bgscreatedobjectmanager.h"

class BSTArrayHeapAllocator;
class EffectItem;
class TESForm;

namespace {

struct FreeFunc {
    BSContainer::ForEachResult operator()(unsigned int, const BGSCreatedObjectManager::CreatedMagicItemData &);
    BSContainer::ForEachResult operator()(BGSCreatedObjectManager::CreatedMagicItemData &);
    BSContainer::ForEachResult operator()(TESForm *);
};

class MatchCreatedItemFunctor {
public:
    MatchCreatedItemFunctor(const BSTArray<EffectItem> &);
    bool operator()(const BGSCreatedObjectManager::CreatedMagicItemData &);
private:
    void operator=(MatchCreatedItemFunctor &);
    const BSTArray<EffectItem> &rEffectDataA;
};

}  // namespace
