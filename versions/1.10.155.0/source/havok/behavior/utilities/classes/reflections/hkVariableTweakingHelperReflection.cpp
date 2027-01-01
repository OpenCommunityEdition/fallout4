#include "havok/behavior/utilities/variables/hkvariabletweakinghelper.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkVariableTweakingHelperClass;
extern hkClass hkVariableTweakingHelperBoolVariableInfoClass;
extern hkClass hkVariableTweakingHelperIntVariableInfoClass;
extern hkClass hkVariableTweakingHelperRealVariableInfoClass;
extern hkClass hkVariableTweakingHelperVector4VariableInfoClass;

const hkClass &hkVariableTweakingHelper::BoolVariableInfo::staticClass() {
    return hkVariableTweakingHelperBoolVariableInfoClass;
}

const hkClass &hkVariableTweakingHelper::IntVariableInfo::staticClass() {
    return hkVariableTweakingHelperIntVariableInfoClass;
}

const hkClass &hkVariableTweakingHelper::RealVariableInfo::staticClass() {
    return hkVariableTweakingHelperRealVariableInfoClass;
}

const hkClass &hkVariableTweakingHelper::Vector4VariableInfo::staticClass() {
    return hkVariableTweakingHelperVector4VariableInfoClass;
}

const hkClass &hkVariableTweakingHelper::staticClass() {
    return hkVariableTweakingHelperClass;
}
