#pragma once
#include "bscore/bscoretypes.h"
#include "game/misc/bgscreatedobjectmanager.h"

class BSTArrayHeapAllocator;
class EffectItem;
class TESForm;
template <class T, class U> class BSTArray;

namespace `anonymous-namespace' {

struct FreeFunc {
    BSContainer::ForEachResult operator()(unsigned int, const BGSCreatedObjectManager::CreatedMagicItemData &);
    BSContainer::ForEachResult operator()(BGSCreatedObjectManager::CreatedMagicItemData &);
    BSContainer::ForEachResult operator()(TESForm *);
};

class MatchCreatedItemFunctor {
public:
    MatchCreatedItemFunctor(const BSTArray<EffectItem, BSTArrayHeapAllocator> &);
    bool operator()(const BGSCreatedObjectManager::CreatedMagicItemData &);
private:
    void operator=(`anonymous-namespace'::MatchCreatedItemFunctor &);
    const BSTArray<EffectItem, BSTArrayHeapAllocator> & rEffectDataA;  // 0x0
};

}  // namespace `anonymous-namespace'
