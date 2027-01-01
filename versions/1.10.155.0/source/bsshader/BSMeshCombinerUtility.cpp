#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsmeshcombinerutility.h"

extern SettingT<INISettingCollection> bDisableComputeShaderOnCombinations;

#ifdef BETAVERSION
extern SettingT<INISettingCollection> bDataAvailableForPicking;
#endif

SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);

#ifdef BETAVERSION
SettingT<INISettingCollection> bDataAvailableForPicking("bCombinedObjectsAvailableForPicking:Display", false);

bool BSMeshCombinerUtility::NeedsDataCopiedBack() {
    return bDataAvailableForPicking.Bool();
}
#endif

bool BSMeshCombinerUtility::QComputeShaderEnabledS() {
    return ComputeShaderEnabledS && !bDisableComputeShaderOnCombinations.Bool();
}
