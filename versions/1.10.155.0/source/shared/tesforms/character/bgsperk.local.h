#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BGSPerk;
class BGSPerkEntry;

namespace `anonymous-namespace' {

class InitItemsPerkVisitor {
    InitItemsPerkVisitor();
public:
    InitItemsPerkVisitor(BGSPerk *);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    BGSPerk * pPerk;  // 0x0
};

class ApplyPerkVisitor {
    ApplyPerkVisitor();
public:
    ApplyPerkVisitor(Actor *, unsigned char, unsigned char);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor * pActor;  // 0x0
    unsigned char cOldRank;  // 0x8
    unsigned char cNewRank;  // 0x9
};

class RemovePerkVisitor {
    RemovePerkVisitor();
public:
    RemovePerkVisitor(Actor *);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor * pActor;  // 0x0
};

class ApplyPerkEntryPointsVisitor {
    ApplyPerkEntryPointsVisitor();
public:
    ApplyPerkEntryPointsVisitor(Actor *, unsigned char);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor * pActor;  // 0x0
    unsigned char cRank;  // 0x8
};

}  // namespace `anonymous-namespace'

struct OlderPerkData {
    bool bTrait;  // 0x0
    unsigned char cLevel;  // 0x1
    unsigned char cNumRanks;  // 0x2
};

struct OldPerkData {
    bool bTrait;  // 0x0
    unsigned char cLevel;  // 0x1
    unsigned char cNumRanks;  // 0x2
    bool bPlayable;  // 0x3
};
