#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsperk.h"

class Actor;
class BGSObjectInstance;
class BGSPerkEntry;

namespace {

class HandleEntryPointVisitor : public PerkEntryVisitor {
public:
    HandleEntryPointVisitor(Actor *, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE, unsigned char, unsigned char, BGSObjectInstance **,
                            void **);
    virtual BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    Actor *pPerkOwner;
    BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE eFunctionType;
    BGSObjectInstance **pFilterForms;
    void **pFunctionArguments;
    unsigned char cParameterNum;
    unsigned char cArgumentNum;
};

}
