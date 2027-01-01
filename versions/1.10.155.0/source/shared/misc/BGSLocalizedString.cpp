#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/bgslocalizedstring.local.h"

extern SettingT<INISettingCollection> sLanguage;

namespace {

SettingT<INISettingCollection> bKeepDLStringBlocksLoaded("bKeepDLStringBlocksLoaded:General", false);
SettingT<INISettingCollection> bKeepILStringBlocksLoaded("bKeepILStringBlocksLoaded:General", true);
SettingT<INISettingCollection> bReconstructIDTags("bReconstructIDTags:General", false);

const char *GetCurrentLanguageSuffix() {
    return sLanguage.String();
}

StringFileInfo::Entry::Entry() : uiID(0), uiOffset(0) {}

}  // namespace
