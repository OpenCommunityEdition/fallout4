#include "bsmain/xinisetting.h"
#include "game/misc/texturemanager.local.h"

namespace {

SettingT<INISettingCollection> fUpdateTextureTime("fUpdateTextureTime:General", 1.5f);
SettingT<INISettingCollection> bForceUpdateDiffuseOnly("bForceUpdateDiffuseOnly:General", true);
SettingT<INISettingCollection> iTextureDegradeDistance0("iTextureDegradeDistance0:General", 800);
SettingT<INISettingCollection> iTextureDegradeDistance1("iTextureDegradeDistance1:General", 1500);
SettingT<INISettingCollection> iTextureUpgradeDistance0("iTextureUpgradeDistance0:General", 600);
SettingT<INISettingCollection> iTextureUpgradeDistance1("iTextureUpgradeDistance1:General", 1200);
SettingT<INISettingCollection> fTextureUpgradeDisabledMinSpeed("fTextureUpgradeDisabledMinSpeed:General", 600.0f);
SettingT<INISettingCollection> bDegradeDetachedTextures("bDegradeDetachedTextures:General", true);

}  // namespace

SettingT<INISettingCollection> TextureUpdateStage::bUseTextureUpgrade("bUseTextureUpgrade:LOD", true);
