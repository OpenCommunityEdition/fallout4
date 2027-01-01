#pragma once

class Script;
class ScriptLocals;
class TESObjectREFR;
struct ConditionCheckParams;
struct FUNCTION_DATA;
struct SCRIPT_PARAMETER;

class FOScriptFunctions {
public:
    enum VATS_VALUE {
        VV_WEAPON_IS,
        VV_WEAPON_IN_LIST,
        VV_TARGET_IS,
        VV_TARGET_IN_LIST,
        VV_TARGET_DISTANCE,
        VV_TARGETED_PART,
        VV_VATS_ACTION,
        VV_IS_SUCCESS,
        VV_IS_CRITICAL,
        VV_CRITICAL_EFFECT_IS,
        VV_CRITICAL_EFFECT_IN_LIST,
        VV_IS_FATAL,
        VV_EXPLODE_PART,
        VV_DISMEMBER_PART,
        VV_CRIPPLE_PART,
        VV_WEAPON_TYPE_IS,
        VV_IS_STRANGER,
        VV_IS_PARALYZING_PALM,
        VV_PROJECTILE_TYPE_IS,
        VV_DELIVERY_TYPE_IS,
        VV_CASTING_TYPE_IS,
        VV_IS_SYNCEDANIM,
        VV_COUNT,
    };
    static bool GetParamIsTESForm(const FUNCTION_DATA &arFuncData, unsigned int aiParam);
    static bool GetVATSValueFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject,
                                     TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue,
                                     unsigned int &auiOffset);
    static bool GetVATSValueConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
};
