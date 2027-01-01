#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BGSPerk;
class BGSPerkEntry;

namespace {

class InitItemsPerkVisitor {
    InitItemsPerkVisitor();
public:
    InitItemsPerkVisitor(BGSPerk *);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    BGSPerk *pPerk;
};

class ApplyPerkVisitor {
    ApplyPerkVisitor();
public:
    ApplyPerkVisitor(Actor *, unsigned char, unsigned char);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor *pActor;
    unsigned char cOldRank;
    unsigned char cNewRank;
};

class RemovePerkVisitor {
    RemovePerkVisitor();
public:
    RemovePerkVisitor(Actor *);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor *pActor;
};

class ApplyPerkEntryPointsVisitor {
    ApplyPerkEntryPointsVisitor();
public:
    ApplyPerkEntryPointsVisitor(Actor *, unsigned char);
    BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor *pActor;
    unsigned char cRank;
};

}

struct OlderPerkData {
    bool bTrait;
    unsigned char cLevel;
    unsigned char cNumRanks;
};

struct OldPerkData {
    bool bTrait;
    unsigned char cLevel;
    unsigned char cNumRanks;
    bool bPlayable;
};
