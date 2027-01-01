#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);

SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera",
    "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");

SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera",
    "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");

SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 0.000035f);
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 0.000045f);
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);
