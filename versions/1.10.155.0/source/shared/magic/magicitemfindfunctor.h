#pragma once
#include "bscore/bscoretypes.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class EffectItem;

class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    virtual bool MatchCondition(EffectItem *) = 0;
    MagicItemFindFunctor() : uiIndexCount(0) { SetResult(-1); }
    unsigned int QFoundIndex() const { return QUIntResult(); }
    bool QFound() const { return QUIntResult() < 0xffffffff; }
    virtual BSContainer::ForEachResult operator()(EffectItem *apItem) {
        if (MatchCondition(apItem)) {;
            SetResult(uiIndexCount);
            return BSContainer::Stop;
        };
        ++uiIndexCount;
        return BSContainer::Continue;
    }
private:
    unsigned int uiIndexCount;  // 0x10
};
