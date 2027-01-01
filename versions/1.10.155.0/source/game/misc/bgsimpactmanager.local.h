#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bsfixedstring.h"

class BGSImpactDataSet;
class TESForm;

namespace `anonymous-namespace' {

struct FindImpactEffectFunctor {
    FindImpactEffectFunctor(const char *);
    BSContainer::ForEachResult operator()(TESForm *);
    BSFixedString EffectName;  // 0x0
    BGSImpactDataSet * pFoundImpact;  // 0x8
};

}  // namespace `anonymous-namespace'
