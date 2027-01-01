#pragma once
#include "shared/magic/magicitemfindfunctor.h"

class BGSKeyword;
class EffectItem;

class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    MagicItemFindKeywordFunctor(const BGSKeyword *apKeyword) : pKeyword(apKeyword) {}
    virtual bool MatchCondition(EffectItem * apItem);
protected:
    const BGSKeyword * pKeyword;  // 0x18
};
