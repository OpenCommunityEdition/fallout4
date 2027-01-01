#include "game/ai/actor.h"
#include "shared/tesforms/character/bgsentrypoint.local.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

namespace {

HandleEntryPointVisitor::HandleEntryPointVisitor(Actor *apPerkOwner, BGSEntryPointFunction::ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acParameterNum, unsigned char acArgumentNum, BGSObjectInstance **apFilterForms, void **apFunctionArguments) : pPerkOwner(apPerkOwner), eFunctionType(aeFunctionType), pFilterForms(apFilterForms), pFunctionArguments(apFunctionArguments), cParameterNum(acParameterNum), cArgumentNum(acArgumentNum) {}

}  // namespace
