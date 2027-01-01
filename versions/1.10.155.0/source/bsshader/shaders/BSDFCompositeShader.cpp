#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bsdfcompositeshader.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"

SettingT<INISettingCollection> fSSLRIntensity("fSSLRIntensity:SSLR", 1.0f);
SettingT<INISettingCollection> fSSLRBlendingPower("fSSLRBlendingPower:SSLR", 1.0f);
SettingT<INISettingCollection> fSSLRAngleThreshold("fSSLRAngleThreshold:SSLR", 0.2f);
SettingT<INISettingCollection> fSSLREdgeFadeFactor("fSSLREdgeFadeFactor:SSLR", 0.2f);
SettingT<INISettingCollection> fSSLRVerticalBlurPower("fSSLRVerticalBlurPower:SSLR", 10.0f);
SettingT<INISettingCollection> fSSLRVerticalAlignmentPower("fSSLRVerticalAlignmentPower:SSLR", 2.0f);
SettingT<INISettingCollection> fSSLRVerticalStretchingPower("fSSLRVerticalStretchingPower:SSLR", 1.0f);
SettingT<INISettingCollection> fSSLRRayStepScale("fSSLRRayStepScale:SSLR", 5.0f);
SettingT<INISettingCollection> bSSLRMipmapGeneration("bSSLRMipmapGeneration:SSLR", true);
SettingT<INISettingCollection> fSSSSSPower("fSSSSSPower:SSSSS", 4.0f);
SettingT<INISettingCollection> fSSSSSDepthCorrection("fSSSSSDepthCorrection:SSSSS", 2.5f);
SettingT<INISettingCollection> fSSSSS1stPersonDepthMultiplier("fSSSSS1stPersonDepthMultiplier:SSSSS", 9.0f);

BSDFCompositeShader::~BSDFCompositeShader() {
    pInstance = 0;
}

unsigned int BSDFCompositeShader::GetShaderDeclFromID(unsigned int auiID) {
    return auiID & 7;
}

void BSDFCompositeShader::SetupMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSDFCompositeShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSDFCompositeShader::GetBonesVertexConstant() const {
    return 3;
}

unsigned int BSDFCompositeShader::GetTechniqueCount() {
    return 0x200000;
}
