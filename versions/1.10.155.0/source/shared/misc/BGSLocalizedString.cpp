#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bKeepDLStringBlocksLoaded("bKeepDLStringBlocksLoaded:General", false);
SettingT<INISettingCollection> bKeepILStringBlocksLoaded("bKeepILStringBlocksLoaded:General", true);
SettingT<INISettingCollection> bReconstructIDTags("bReconstructIDTags:General", false);

}  // namespace
