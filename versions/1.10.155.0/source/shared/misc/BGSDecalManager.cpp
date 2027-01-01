#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> BGSDecalManager::fDecalLifetime("fDecalLifetime:Display", 30.0f);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxDecalsPerFrame("iMaxDecalsPerFrame:Display", 40);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxSkinDecalsPerFrame("iMaxSkinDecalsPerFrame:Display", 8);
SettingT<INIPrefSettingCollection> BGSDecalManager::iMaxDecals("uMaxDecals:Decals", 100u);
SettingT<INISettingCollection> BGSDecalManager::iMaxSkinDecalPerActor("uMaxSkinDecalPerActor:Decals", 25u);
SettingT<INISettingCollection> BGSDecalManager::iMaxSkinDecals("uMaxSkinDecals:Decals", 100u);
SettingT<INISettingCollection> BGSDecalManager::bDecalMultithreaded("bDecalMultithreaded:Decals", false);
SettingT<INISettingCollection> BGSDecalManager::bDecals("bDecals:Decals", true);
SettingT<INISettingCollection> BGSDecalManager::bSkinnedDecals("bSkinnedDecals:Decals", true);
SettingT<INISettingCollection> BGSDecalManager::bForceAllDecals("bForceAllDecals:Decals", false);
SettingT<INISettingCollection> BGSDecalManager::bAllowDecalsOnAlpha("bAllowDecalsOnAlpha:Decals", true);
SettingT<INISettingCollection> fDecalLODStart("fDecalLOD0:Display", 800.0f);
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
