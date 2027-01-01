#pragma once
#include "bscore/bscoretypes.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class EffectItem;

class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    virtual bool MatchCondition(EffectItem *) = 0;
    MagicItemFindFunctor();
    unsigned int QFoundIndex() const;
    bool QFound() const;
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
private:
    unsigned int uiIndexCount;  // 0x10
};
