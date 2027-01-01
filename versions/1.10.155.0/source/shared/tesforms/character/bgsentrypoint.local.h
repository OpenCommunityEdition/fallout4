#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsperk.h"

class Actor;
class BGSObjectInstance;
class BGSPerkEntry;

namespace `anonymous-namespace' {

class HandleEntryPointVisitor : public PerkEntryVisitor {
public:
    HandleEntryPointVisitor(Actor *, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE, unsigned char, unsigned char, BGSObjectInstance **, void **);
    virtual BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor * pPerkOwner;  // 0x8
    BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE eFunctionType;  // 0x10
    BGSObjectInstance ** pFilterForms;  // 0x18
    void ** pFunctionArguments;  // 0x20
    unsigned char cParameterNum;  // 0x28
    unsigned char cArgumentNum;  // 0x29
};

}  // namespace `anonymous-namespace'
