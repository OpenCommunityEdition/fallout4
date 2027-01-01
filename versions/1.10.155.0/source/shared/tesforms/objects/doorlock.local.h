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
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    const BSScrapArray<TESKey *> & QKeyData() const;
    bool QHasLockpick() const;
private:
    GatherKeysFunctor & operator=(const GatherKeysFunctor &);
    BSScrapArray<TESKey *> AllKeysA;  // 0x0
    const TESForm * pLockpick;  // 0x20
    bool bHasLockpick;  // 0x28
};
