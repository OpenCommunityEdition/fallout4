#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BGSPerk;
struct ReferenceCountedPerk;

namespace {

class AddTemporaryPerkVisitor {
    AddTemporaryPerkVisitor(const AddTemporaryPerkVisitor &);
public:
    AddTemporaryPerkVisitor(Actor *, BGSPerk *);
    bool QFound() const;
    BSContainer::ForEachResult operator()(ReferenceCountedPerk &);
private:
    AddTemporaryPerkVisitor & operator=(const AddTemporaryPerkVisitor &);
    Actor * pActor;  // 0x0
    BGSPerk * pPerk;  // 0x8
    bool bFound;  // 0x10
};

class RemoveTemporaryPerkVisitor {
    RemoveTemporaryPerkVisitor(const RemoveTemporaryPerkVisitor &);
public:
    RemoveTemporaryPerkVisitor(Actor *, BGSPerk *);
    unsigned int QFoundIndex() const;
    BSContainer::ForEachResult operator()(ReferenceCountedPerk &);
private:
    RemoveTemporaryPerkVisitor & operator=(const RemoveTemporaryPerkVisitor &);
    Actor * pActor;  // 0x0
    BGSPerk * pPerk;  // 0x8
    unsigned int uiIndex;  // 0x10
    unsigned int uiFound;  // 0x14
};

}  // namespace
