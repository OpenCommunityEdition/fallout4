#include "bscore/bscoretypes.h"
#include "game/ai/actor.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/character/bgsentrypoint.h"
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

void BGSEntryPoint::SetConditionParams(BGSEntryPoint::ENTRY_POINT aeEntryPoint, ConditionCheckParams &arParams,
    BGSObjectInstance **apFilterForms) {
    arParams.ClearExtraForms();
    for (unsigned int i = 0; i < EntryPoints[aeEntryPoint].FilterParameters.cCount; ++i) {
        if (EntryPoints[aeEntryPoint].FilterParameters.pParameters[i].bConditionExtraForm)
            arParams.AddExtraForm(apFilterForms[i]->QObject());
    }
}
