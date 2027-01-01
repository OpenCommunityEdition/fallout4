#include <string.h>
#include "bscore/win32/bsstring_win32.h"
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

void BSDFCompositeShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSDFComposite");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Tx");
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "Base");
    if (auiTechniqueID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "Geom");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "Envmap");
    if (auiTechniqueID & 0x800)
        BSstrcat(apBuffer, auiBufferSize, "Sslr");
    if (auiTechniqueID & 0x1000)
        BSstrcat(apBuffer, auiBufferSize, "Decal");
    if (auiTechniqueID & 0x10000)
        BSstrcat(apBuffer, auiBufferSize, "Tilelight");
    if (auiTechniqueID & 0x20000)
        BSstrcat(apBuffer, auiBufferSize, "Wetness");
    if (auiTechniqueID & 0x200)
        BSstrcat(apBuffer, auiBufferSize, "ApplyAO");
}

unsigned int BSDFCompositeShader::GetTechniqueCount() {
    return 0x200000;
}
