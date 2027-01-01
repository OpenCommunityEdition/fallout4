#include "bsmain/xinisetting.h"
#include "bsshader/shaders/bsdfprepassshader.h"

namespace { extern bool ForceZWrites; }

SettingT<INISettingCollection> fPipboyScreenGlassDepth("fPipboyScreenGlassDepth:Display", 0.4f);
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength("fPipboyScreenRefractionStrength:Display", 0.07f);
SettingT<INISettingCollection> fLODLandSpecPower("fLODLandSpecPower:TerrainManager", 0.22f);
SettingT<INISettingCollection> fLODLandSpecScale("fLODLandSpecScale:TerrainManager", 0.06f);

SettingT<INISettingCollection> sCharGenBoneTintMaskTexture("sCharGenBoneTintMaskTexture:Interface",
    "Interface/CharacterGen/SelectionTest_d.dds");

SettingT<INISettingCollection> sCharGenBoneTintScanTexture("sCharGenBoneTintScanTexture:Interface", "Effects/Gradients/CGScanGrad.dds");
SettingT<INISettingCollection> fCharGenBoneTintScanTime("fCharGenBoneTintScanTime:Interface", 1.0f);

BSDFPrePassShader::~BSDFPrePassShader() {
    pInstance = 0;
}

void BSDFPrePassShader::SetForceZWrites(bool aEnable) {
    ForceZWrites = aEnable;
}
