#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BGSPerk;
struct ReferenceCountedPerk;

namespace `anonymous-namespace' {

class AddTemporaryPerkVisitor {
    AddTemporaryPerkVisitor(const `anonymous-namespace'::AddTemporaryPerkVisitor &);
public:
    AddTemporaryPerkVisitor(Actor *, BGSPerk *);
    bool QFound() const;
    BSContainer::ForEachResult operator()(ReferenceCountedPerk &);
private:
    `anonymous-namespace'::AddTemporaryPerkVisitor & operator=(const `anonymous-namespace'::AddTemporaryPerkVisitor &);
    Actor * pActor;  // 0x0
    BGSPerk * pPerk;  // 0x8
    bool bFound;  // 0x10
};

class RemoveTemporaryPerkVisitor {
    RemoveTemporaryPerkVisitor(const `anonymous-namespace'::RemoveTemporaryPerkVisitor &);
public:
    RemoveTemporaryPerkVisitor(Actor *, BGSPerk *);
    unsigned int QFoundIndex() const;
    BSContainer::ForEachResult operator()(ReferenceCountedPerk &);
private:
    `anonymous-namespace'::RemoveTemporaryPerkVisitor & operator=(const `anonymous-namespace'::RemoveTemporaryPerkVisitor &);
    Actor * pActor;  // 0x0
    BGSPerk * pPerk;  // 0x8
    unsigned int uiIndex;  // 0x10
    unsigned int uiFound;  // 0x14
};

}  // namespace `anonymous-namespace'
