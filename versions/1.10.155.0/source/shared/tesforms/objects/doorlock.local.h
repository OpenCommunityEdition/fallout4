#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"

class BGSInventoryItem;
class GatherKeysFunctor;
class TESForm;
class TESKey;

class GatherKeysFunctor {
    GatherKeysFunctor(const GatherKeysFunctor &);
public:
    GatherKeysFunctor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
    const BSScrapArray<TESKey *> &QKeyData() const;
    bool QHasLockpick() const;
private:
    GatherKeysFunctor &operator=(const GatherKeysFunctor &);
    BSScrapArray<TESKey *> AllKeysA;
    const TESForm *pLockpick;
    bool bHasLockpick;
};
