#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshader.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#ifdef BETAVERSION
#include "bsdevices/xprefsettings.h"
#endif

namespace BSGraphics {
extern Renderer gRenderer;
}
enum {
    VC_EyePosition = 3,
    VC_TexcoordOffset = 5,
    VC_TextureProj = 9
};
enum {
    PC_MaterialData = 6,
    PC_LightingEffectParams = 27
};
enum {
    SAMPLER_EnvMask = 5
};

#ifdef BETAVERSION
SettingT<INIPrefSettingCollection> fBrightLightColorR("fBrightLightColorR:General", 1.0f);

SettingT<INIPrefSettingCollection> fBrightLightColorG("fBrightLightColorG:General", 1.0f);

SettingT<INIPrefSettingCollection> fBrightLightColorB("fBrightLightColorB:General", 1.0f);
#endif

BSLightingShader::~BSLightingShader() {
    pInstance = 0;
}

void BSLightingShader::Shutdown() {}

void BSLightingShader::IncrementFrameID() {
    ++uiFrameID;
}

unsigned int BSLightingShader::FindLoadedTechniqueID(unsigned int auiID) {
    return auiID;
}

void BSLightingShader::RestoreMaterial(const BSShaderMaterial *apShaderMaterial) {}

unsigned int BSLightingShader::GetBonesVertexConstant() const {
    return 2;
}

void BSLightingShader::GeometrySetupConstantAlpha(BSGraphics::ConstantGroup *apPerGeometryPS, BSLightingShaderProperty *apShaderProperty, bool abFadingMeshLOD) {
    float *pfdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apPerGeometryPS, PC_MaterialData, 4);
    pfdata[2] = apShaderProperty->fAlpha;
    if (abFadingMeshLOD) {
        pfdata[2] *= apShaderProperty->QFadeNode()->QMeshLODFadeAmount();
    }
}

void BSLightingShader::MaterialSetupConstantLightingEffectParams(BSGraphics::ConstantGroup *apPerMaterialPS, const BSLightingShaderMaterialBase *apMat) {
    float *pfdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apPerMaterialPS, PC_LightingEffectParams, 4);
    pfdata[0] = apMat->fSubSurfaceLightRolloff;
    pfdata[1] = apMat->fBackLightPower;
}

void BSLightingShader::GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup *apPerGeometryVS, DirectX::XMMATRIX &aInvworld, Space aeSpace) {
    if (aeSpace == MODELSPACE) {
        DirectX::XMFLOAT3 *peyePos = reinterpret_cast<DirectX::XMFLOAT3 *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apPerGeometryVS, VC_EyePosition, 4));
        DirectX::XMStoreFloat3(peyePos, DirectX::XMVector3TransformCoord(BSShaderManager::GetCurrentAccumulator()->QEyePosition(), aInvworld));
    } else {
        NiPoint3 *peyePos = reinterpret_cast<NiPoint3 *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apPerGeometryVS, VC_EyePosition, 4));
        *peyePos = BSShaderManager::GetCurrentAccumulator()->QEyePosition() - BSGraphics::gRenderer.QPosAdjust();
    }
}

void BSLightingShader::MaterialSetupConstantTextureTransform(BSGraphics::ConstantGroup *apPerMaterialVS, const BSLightingShaderMaterialBase *apMat) {
    NiColorA *ptextransform = reinterpret_cast<NiColorA *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apPerMaterialVS, VC_TexcoordOffset, 4));
    ptextransform->r = apMat->QTexCoordOffset().x;
    ptextransform->g = apMat->QTexCoordOffset().y;
    ptextransform->b = apMat->QTexCoordScale().x;
    ptextransform->a = apMat->QTexCoordScale().y;
}

void BSLightingShader::MaterialSetupEnvironmentMappingTexture(NiTexture *apTexture, const BSLightingShaderMaterialBase *apShaderMat) {
    MaterialSetupTexture(4, apTexture, apShaderMat, true);
}

void BSLightingShader::MaterialSetupEnvironmentMappingMaskTexture(NiTexture *apTexture, const BSLightingShaderMaterialBase *apShaderMat, bool abSpecular) {
    if (apTexture)
        MaterialSetupTexture(SAMPLER_EnvMask, apTexture, apShaderMat, false);
    else
        MaterialSetupTexture(SAMPLER_EnvMask, BSGraphics::gState.pDefaultTextureNormalMap, apShaderMat, false);
}

void BSLightingShader::GetTechniqueName(unsigned int auiTechniqueID, char *apBuffer, unsigned int auiBufferSize) {
    BSsprintf(apBuffer, auiBufferSize, "BSLighting");
    if (auiTechniqueID & 1)
        BSstrcat(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 2)
        BSstrcat(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 8)
        BSstrcat(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x20)
        BSstrcat(apBuffer, auiBufferSize, "Pipboy");
    if (auiTechniqueID & 0x80)
        BSstrcat(apBuffer, auiBufferSize, "Menu");
    switch (auiTechniqueID >> 8 & 0x3F) {
    case 0:
        break;
    case 1:
        BSstrcat(apBuffer, auiBufferSize, "Envmap");
        break;
    case 2:
        BSstrcat(apBuffer, auiBufferSize, "Glowmap");
        break;
    case 3:
        BSstrcat(apBuffer, auiBufferSize, "Parallax");
        break;
    case 4:
        BSstrcat(apBuffer, auiBufferSize, "Face");
        break;
    case 5:
        BSstrcat(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        BSstrcat(apBuffer, auiBufferSize, "Hair");
        break;
    case 7:
        BSstrcat(apBuffer, auiBufferSize, "ParallaxOcc");
        break;
    case 8:
        BSstrcat(apBuffer, auiBufferSize, "MTLand");
        break;
    case 19:
        BSstrcat(apBuffer, auiBufferSize, "MTLandLODBlend");
        break;
    case 9:
        BSstrcat(apBuffer, auiBufferSize, "LODLand");
        break;
    case 18:
        BSstrcat(apBuffer, auiBufferSize, "LODLandNoise");
        break;
    case 11:
        BSstrcat(apBuffer, auiBufferSize, "MultiLayerParallax");
        break;
    case 12:
        BSstrcat(apBuffer, auiBufferSize, "Tree");
        break;
    case 13:
        BSstrcat(apBuffer, auiBufferSize, "LODObj");
        break;
    case 15:
        BSstrcat(apBuffer, auiBufferSize, "LODObjHD");
        break;
    case 14:
        BSstrcat(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow");
        break;
    case 16:
        BSstrcat(apBuffer, auiBufferSize, "Eye");
        break;
    default:
        BSstrcat(apBuffer, auiBufferSize, "?");
        break;
    }
}

unsigned int BSLightingShader::GetTechniqueCount() {
    return 0x540000;
}

void BSLightingShader::GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup *apPerGeometryVS, const DirectX::XMMATRIX &aProjection) {
    __m128 *mat = reinterpret_cast<__m128 *>(BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apPerGeometryVS, VC_TextureProj, 12));
    DirectX::XMMATRIX m = DirectX::XMMatrixTranspose(aProjection);
    mat[0] = m.r[0];
    mat[1] = m.r[1];
    mat[2] = m.r[2];
}

void BSLightingShader::MaterialSetupPixelConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apGroup, uiConstant, 2);
    pdata[0] = x;
    pdata[1] = y;
}

void BSLightingShader::MaterialSetupPixelConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y, float z) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apGroup, uiConstant, 3);
    pdata[0] = x;
    pdata[1] = y;
    pdata[2] = z;
}

void BSLightingShader::MaterialSetupPixelConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y, float z, float w) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentPixelShader, apGroup, uiConstant, 4);
    pdata[0] = x;
    pdata[1] = y;
    pdata[2] = z;
    pdata[3] = w;
}

void BSLightingShader::MaterialSetupPixelConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, const NiColor &xyz) {
    MaterialSetupPixelConstant(apGroup, uiConstant, xyz.r, xyz.g, xyz.b);
}

void BSLightingShader::MaterialSetupPixelConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, const NiColorA &xyzw) {
    MaterialSetupPixelConstant(apGroup, uiConstant, xyzw.r, xyzw.g, xyzw.b, xyzw.a);
}

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apGroup, uiConstant, 2);
    pdata[0] = x;
    pdata[1] = y;
}

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y, float z) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apGroup, uiConstant, 3);
    pdata[0] = x;
    pdata[1] = y;
    pdata[2] = z;
}

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup *apGroup, unsigned int uiConstant, float x, float y, float z, float w) {
    float *pdata = BSGraphics::gRenderer.GetShaderConstantPointer(pCurrentVertexShader, apGroup, uiConstant, 4);
    pdata[0] = x;
    pdata[1] = y;
    pdata[2] = z;
    pdata[3] = w;
}
