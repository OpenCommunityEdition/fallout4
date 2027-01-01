#pragma once
#include "bscore/bscoretypes.h"

class TESFaction;
struct GROUP_REACTION;

namespace `anonymous-namespace' {

struct ReactionsFunctor {
private:
    ReactionsFunctor(const `anonymous-namespace'::ReactionsFunctor &);
public:
    ReactionsFunctor(TESFaction &);
    BSContainer::ForEachResult operator()(GROUP_REACTION *);
private:
    `anonymous-namespace'::ReactionsFunctor & operator=(const `anonymous-namespace'::ReactionsFunctor &);
public:
    TESFaction & rFaction;  // 0x0
};

}  // namespace `anonymous-namespace'
