#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bswatershader.h"

SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);

BSWaterShader::BSWaterShader() : BSShader("Water") {
    iShaderType = 10;
    pInstance = this;
}

BSWaterShader::~BSWaterShader() {
    pInstance = 0;
}

void BSWaterShader::Shutdown() {}

void BSWaterShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSWaterShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSWater");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 2)
        BSstrcat(apBuffer, auiBufferSize, "NTex");
    if (auiTechniqueID & 0x80)
        BSstrcat(apBuffer, auiBufferSize, "Va");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "Int");
    if (auiTechniqueID & 0x40)
        BSstrcat(apBuffer, auiBufferSize, "Disp");
    if (auiTechniqueID & 4) {
        if (auiTechniqueID & 0x100)
            BSstrcat(apBuffer, auiBufferSize, "Cube");
        else
            BSstrcat(apBuffer, auiBufferSize, "Refl");
        if (auiTechniqueID & 0x200)
            BSstrcat(apBuffer, auiBufferSize, "SSLR");
    }
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "Refr");
    if (auiTechniqueID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "Dpth");
    if (auiTechniqueID & 0x1000)
        BSstrcat(apBuffer, auiBufferSize, "Underwater");
    unsigned int uiuniquefeature = auiTechniqueID >> 13 & 0xF;
    if (uiuniquefeature < 8 ? uiuniquefeature : 0) {
        BSstrcat(apBuffer, auiBufferSize, "Specular");
    } else {
        switch (uiuniquefeature) {
        case 8:
            BSstrcat(apBuffer, auiBufferSize, "LOD");
            break;
        case 9:
            BSstrcat(apBuffer, auiBufferSize, "Stencil");
            break;
        case 10:
            BSstrcat(apBuffer, auiBufferSize, "StencilDisp");
            break;
        case 11:
            BSstrcat(apBuffer, auiBufferSize, "Simple");
            break;
        }
    }
}

unsigned int BSWaterShader::GetTechniqueCount() {
    return 0x1A000;
}
