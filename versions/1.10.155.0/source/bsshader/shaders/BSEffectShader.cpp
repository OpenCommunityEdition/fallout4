#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshader.h"
#include "bsshader/shaders/bseffectshader.h"
#include "shared/sky/sky.h"

SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);

BSEffectShader::BSEffectShader() : BSShader("Effect") {
    iShaderType = 0;
    pInstance = this;
}

BSEffectShader::~BSEffectShader() {
    pInstance = 0;
}

void BSEffectShader::Shutdown() {}

unsigned int BSEffectShader::GetBonesVertexConstant() const {
    return 2;
}

void BSEffectShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSstrcpy(apBuffer, auiBufferSize, "BSEffect");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 2)
        BSstrcat(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Tex");
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "I");
    if (auiTechniqueID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "Fo");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "Ab");
    if (auiTechniqueID & 0x40)
        BSstrcat(apBuffer, auiBufferSize, "Mb");
    if (auiTechniqueID & 0x80)
        BSstrcat(apBuffer, auiBufferSize, "Ptcl");
    if (auiTechniqueID & 0x100)
        BSstrcat(apBuffer, auiBufferSize, "Sptcl");
    if (auiTechniqueID & 0x200)
        BSstrcat(apBuffer, auiBufferSize, "Mem");
    if (auiTechniqueID & 0x400)
        BSstrcat(apBuffer, auiBufferSize, "Lit");
    if (auiTechniqueID & 0x800)
        BSstrcat(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x1000)
        BSstrcat(apBuffer, auiBufferSize, "Soft");
    bool bResult = auiTechniqueID & 0x2000 && auiTechniqueID & 0x4000;
    if (bResult) {
        BSstrcat(apBuffer, auiBufferSize, "Grayca");
    } else if (auiTechniqueID & 0x2000) {
        BSstrcat(apBuffer, auiBufferSize, "Grayc");
    } else if (auiTechniqueID & 0x4000)
        BSstrcat(apBuffer, auiBufferSize, "Graya");
    if (auiTechniqueID & 0x8000)
        BSstrcat(apBuffer, auiBufferSize, "Notexa");
    if (auiTechniqueID & 0x10000)
        BSstrcat(apBuffer, auiBufferSize, "Mbdecal");
    if (auiTechniqueID & 0x20000)
        BSstrcat(apBuffer, auiBufferSize, "At");
    if (auiTechniqueID & 0x40000)
        BSstrcat(apBuffer, auiBufferSize, "Sky");
    if (auiTechniqueID & 0x80000)
        BSstrcat(apBuffer, auiBufferSize, "Env");
    if (auiTechniqueID & 0x100000)
        BSstrcat(apBuffer, auiBufferSize, "Pip");
    if (auiTechniqueID & 0x200000)
        BSstrcat(apBuffer, auiBufferSize, "Rgbfo");
    if (auiTechniqueID & 0x400000)
        BSstrcat(apBuffer, auiBufferSize, "Dist");
    if (auiTechniqueID & 0x800000)
        BSstrcat(apBuffer, auiBufferSize, "N");
    if (auiTechniqueID & 0x1000000)
        BSstrcat(apBuffer, auiBufferSize, "Envr");
    if (auiTechniqueID & 0x2000000)
        BSstrcat(apBuffer, auiBufferSize, "Envs");
    if (auiTechniqueID & 0x4000000)
        BSstrcat(apBuffer, auiBufferSize, "Eye");
    if (auiTechniqueID & 0x8000000)
        BSstrcat(apBuffer, auiBufferSize, "Uimr");
    if (auiTechniqueID & 0x10000000)
        BSstrcat(apBuffer, auiBufferSize, "D");
    if (auiTechniqueID & 0x20000000)
        BSstrcat(apBuffer, auiBufferSize, "Mi");
    if (auiTechniqueID & 0x40000000)
        BSstrcat(apBuffer, auiBufferSize, "Pma");
}

void BSEffectShader::SetBloodParams(float afFalloffThreshold, float afAlphaToRGBScale) {
    fFalloffThreshold = afFalloffThreshold;
    fAlphaToRGBScale = afAlphaToRGBScale;
}
