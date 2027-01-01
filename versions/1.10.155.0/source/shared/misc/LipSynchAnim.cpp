#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fDialogueLookingExaggeration("fDialogueLookingExaggeration:Audio", 0.0f);
SettingT<INISettingCollection> fDialogueHeadPitchExaggeration("fDialogueHeadPitchExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadRollExaggeration("fDialogueHeadRollExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadYawExaggeration("fDialogueHeadYawExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> bEnableLipLookup("bEnableLipLookup", true);

}  // namespace
