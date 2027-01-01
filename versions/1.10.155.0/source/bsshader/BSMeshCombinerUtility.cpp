#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsmeshcombinerutility.h"

extern SettingT<INISettingCollection> bDisableComputeShaderOnCombinations;

SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);

bool BSMeshCombinerUtility::QComputeShaderEnabledS() {
    return ComputeShaderEnabledS && !bDisableComputeShaderOnCombinations.Bool();
}
