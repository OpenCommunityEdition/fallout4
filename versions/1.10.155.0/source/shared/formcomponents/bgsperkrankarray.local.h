#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsperk.h"

class TESForm;
struct PerkRankData;

namespace `anonymous-namespace' {

class InitItemPerkRankDataVisitor : public PerkRankVisitor {
public:
    InitItemPerkRankDataVisitor(TESForm *);
    virtual BSContainer::ForEachResult operator()(PerkRankData *);
private:
    TESForm * pOwner;  // 0x8
};

}  // namespace `anonymous-namespace'
