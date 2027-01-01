#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsperk.h"

class TESForm;
struct PerkRankData;

namespace {

class InitItemPerkRankDataVisitor : public PerkRankVisitor {
public:
    InitItemPerkRankDataVisitor(TESForm *);
    virtual BSContainer::ForEachResult operator()(PerkRankData *);
private:
    TESForm *pOwner;
};

}
