#pragma once
#include "shared/ai/tesconditiondef.h"

class TESForm;
struct FUNCTION_DATA;

class TESParameters {
public:
    static void InitItem(TESForm * apOwner, FUNCTION_DATA * apFuncData, CONDITION_PARAM_TYPE aeParamType);
    static void Copy(const FUNCTION_DATA & arFuncData, FUNCTION_DATA & arCopyToFuncData);
    static bool Compare(const FUNCTION_DATA & arFuncData, const FUNCTION_DATA & arCompareToFuncData);
    static unsigned int GetParamCount(const FUNCTION_DATA & arFuncData);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA & arFuncData, unsigned int aiParam, CONDITION_PARAM_TYPE aeParamType);
    static bool GetParamIsTESForm(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static bool GetParamIsReference(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static bool GetParamIsScriptVariable(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static bool GetParamIsVMScriptVariable(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static bool GetParamIsVMRefOrAliasScript(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static bool GetParamIsString(const FUNCTION_DATA & arFuncData, unsigned int aiParam);
    static void * GetParameter(const FUNCTION_DATA & arFuncData, unsigned int auiParam);
    static void SetParameter(FUNCTION_DATA & arFuncData, unsigned int auiParam, void * apData);
    static void SplitParameter(void * apParam, unsigned short & arusParam1, unsigned short & arusParam2);
};
