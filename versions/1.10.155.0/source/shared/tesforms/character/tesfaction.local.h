#pragma once
#include "bscore/bscoretypes.h"

class TESFaction;
struct GROUP_REACTION;

namespace {

struct ReactionsFunctor {
private:
    ReactionsFunctor(const ReactionsFunctor &);
public:
    ReactionsFunctor(TESFaction &);
    BSContainer::ForEachResult operator()(GROUP_REACTION *);
private:
    ReactionsFunctor &operator=(const ReactionsFunctor &);
public:
    TESFaction &rFaction;
};

}
