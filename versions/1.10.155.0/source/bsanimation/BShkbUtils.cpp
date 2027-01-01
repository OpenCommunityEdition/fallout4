#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bRandomizeGraphSeedS("bRandomizeGraphSeed:Animation", true);
SettingT<INISettingCollection> bShowPoseTransformWarningsS("bShowPoseTransformWarnings:Animation", false);
SettingT<INISettingCollection> bIgnoreNIFFlagsS("bIgnoreNIFFlags:Animation", false);

}  // namespace
