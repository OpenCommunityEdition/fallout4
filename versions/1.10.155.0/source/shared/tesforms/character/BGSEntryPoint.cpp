#include "bscore/bscoretypes.h"
#include "game/ai/actor.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/character/bgsentrypoint.local.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

HandleEntryPointVisitor::HandleEntryPointVisitor(Actor *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType,
                                                 unsigned char acParameterNum, unsigned char acArgumentNum,
                                                 BGSObjectInstance **apFilterForms, void **apFunctionArguments) : pPerkOwner(apPerkOwner),
                                                 eFunctionType(aeFunctionType), pFilterForms(apFilterForms),
                                                 pFunctionArguments(apFunctionArguments), cParameterNum(acParameterNum),
                                                 cArgumentNum(acArgumentNum) {}

BSContainer::ForEachResult HandleEntryPointVisitor::operator()(BGSPerkEntry *apPerkEntry) {
    if (apPerkEntry) {
        ConditionCheckParams kConditionCheckParams;
        apPerkEntry->SetConditionParams(kConditionCheckParams, pFilterForms);
        if (apPerkEntry->CheckConditionFilters(cParameterNum, pFilterForms, kConditionCheckParams))
            BGSEntryPointFunction::ExecuteFunction(static_cast<BGSEntryPointFunction::ENTRY_POINT_FUNCTION>(apPerkEntry->GetFunction()),
                pPerkOwner, eFunctionType, cArgumentNum, pFunctionArguments, apPerkEntry->GetFunctionData());
    }
    return BSContainer::Continue;
}

}  // namespace
