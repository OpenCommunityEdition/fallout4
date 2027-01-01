#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shaders/bsutilityshader.h"

namespace BSGraphics {
extern Renderer gRenderer;
}
enum {
    VC_ShadowFadeParam = 5
};
enum {
    PC_ShadowFadeParam = 5
};

BSUtilityShader::BSUtilityShader() : BSShader("Utility") {
    iShaderType = 1;
    pInstance = this;
}

BSUtilityShader::~BSUtilityShader() {
    pInstance = 0;
}

unsigned int BSUtilityShader::GetShaderDeclFromID(unsigned int auiID) {
    return auiID & 0x7F;
}

void BSUtilityShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

void BSUtilityShader::GeometrySetupConstantShadowFade(bool abLODFade, BSGraphics::ConstantGroup *apVertexGroup, BSGraphics::ConstantGroup *apPixelGroup) {
    float fshadowfade = abLODFade ? BSShadowLight::fFadeDistanceSquared : 100000000.0f;
    NiColorA *pfshadowfade = reinterpret_cast<NiColorA *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apVertexGroup, VC_ShadowFadeParam, 4));
    pfshadowfade->r = fshadowfade;
    pfshadowfade = reinterpret_cast<NiColorA *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apPixelGroup, PC_ShadowFadeParam, 4));
    pfshadowfade->b = fshadowfade;
}

unsigned int BSUtilityShader::GetBonesVertexConstant() const {
    return 10;
}

void BSUtilityShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSUtility");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 2)
        BSstrcat(apBuffer, auiBufferSize, "T");
    if (auiTechniqueID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "N");
    if (auiTechniqueID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "BT");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "L");
    if (auiTechniqueID & 0x80)
        BSstrcat(apBuffer, auiBufferSize, "At");
    bool bResult = auiTechniqueID & 0x200 && !(auiTechniqueID & 0x1000);
    if (bResult)
        BSstrcat(apBuffer, auiBufferSize, "Norm");
    if (auiTechniqueID & 0x400)
        BSstrcat(apBuffer, auiBufferSize, "NFall");
    if (auiTechniqueID & 0x800)
        BSstrcat(apBuffer, auiBufferSize, "NClamp");
    if (auiTechniqueID & 0x1000 && !(auiTechniqueID & 0x200))
        BSstrcat(apBuffer, auiBufferSize, "NClear");
    if (auiTechniqueID & 0x2000)
        BSstrcat(apBuffer, auiBufferSize, "Depth");
    if (auiTechniqueID & 0x4000)
        BSstrcat(apBuffer, auiBufferSize, "Sm");
    if (auiTechniqueID & 0x8000)
        BSstrcat(apBuffer, auiBufferSize, "Smclamp");
    if (auiTechniqueID & 0x10000)
        BSstrcat(apBuffer, auiBufferSize, "Smpb");
    if (auiTechniqueID & 0x20000)
        BSstrcat(apBuffer, auiBufferSize, "DbgCol");
    if (auiTechniqueID & 0x400000)
        BSstrcat(apBuffer, auiBufferSize, "Tint");
    if (auiTechniqueID & 0x40000)
        BSstrcat(apBuffer, auiBufferSize, "Pssm");
    if (auiTechniqueID & 0x80000)
        BSstrcat(apBuffer, auiBufferSize, "SilCol");
    if (auiTechniqueID & 0x100000)
        BSstrcat(apBuffer, auiBufferSize, "GryMsk");
    if (auiTechniqueID & 0x2000000)
        BSstrcat(apBuffer, auiBufferSize, "BaseTex");
    if (auiTechniqueID & 0x10000000)
        BSstrcat(apBuffer, auiBufferSize, "AdditionalAlphaMask");
    if (auiTechniqueID & 0x200 && auiTechniqueID & 0x1000)
        BSstrcat(apBuffer, auiBufferSize, "Stencil");
    if (auiTechniqueID & 0x80000000)
        BSstrcat(apBuffer, auiBufferSize, "Tess");
}

unsigned int BSUtilityShader::GetTechniqueCount() {
    return 0xFFFFFFFF;
}
