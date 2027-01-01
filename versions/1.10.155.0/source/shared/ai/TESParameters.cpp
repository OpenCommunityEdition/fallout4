#include "shared/ai/tesconditionitem.h"
#include "shared/ai/tesparameters.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tesparameters.local.h"
#endif

extern SCRIPT_FUNCTION scriptFunctions[819];

namespace {

#ifdef BETAVERSION
VMConditionalVariableExistsFunc::VMConditionalVariableExistsFunc(BSFixedString &arVarName, BSScript::IVirtualMachine &arVM) : rVM(arVM),
                                                                 sVarName(arVarName) {}
#endif

}  // namespace

bool TESParameters::GetParamIsScriptVariable(const FUNCTION_DATA &arFuncData, unsigned int aiParam) {
    if (aiParam < scriptFunctions[arFuncData.iFunction].sParamCount
        && scriptFunctions[arFuncData.iFunction].pParameters[aiParam].eParamType == SCRIPT_PARAM_SCRIPT_VAR)
        return true;
    return false;
}

bool TESParameters::GetParamIsVMScriptVariable(const FUNCTION_DATA &arFuncData, unsigned int aiParam) {
    unsigned int n = arFuncData.iFunction;
    if (aiParam < scriptFunctions[n].sParamCount) {
        SCRIPT_PARAMETER *pSCRIPT_PARAMETER = scriptFunctions[n].pParameters;
        if (pSCRIPT_PARAMETER[aiParam].eParamType == SCRIPT_PARAM_VM_SCRIPT_VAR)
            return true;
    }
    return false;
}

bool TESParameters::GetParamIsVMRefOrAliasScript(const FUNCTION_DATA &arFuncData, unsigned int aiParam) {
    return aiParam < scriptFunctions[arFuncData.iFunction].sParamCount
        && scriptFunctions[arFuncData.iFunction].pParameters[aiParam].eParamType == SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT;
}

bool TESParameters::GetParamIsString(const FUNCTION_DATA &arFuncData, unsigned int aiParam) {
    unsigned short kind = arFuncData.iFunction;
    if (aiParam < scriptFunctions[kind].sParamCount) {
        SCRIPT_PARAM_TYPE eValue = scriptFunctions[kind].pParameters[aiParam].eParamType;
        if (!eValue || eValue == SCRIPT_PARAM_VM_SCRIPT_VAR || eValue == SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT)
            return true;
    }
    return false;
}
