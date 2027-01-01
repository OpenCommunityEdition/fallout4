#include <math.h>
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

void BSEffectShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pEffectDefault);
    pEffectDefault = 0;
}

BSEffectShaderMaterial::~BSEffectShaderMaterial() {
    spBaseTexture = 0;
    spGrayscaleTexture = 0;
    spEnvMap = 0;
    spNormalMap = 0;
}

BSShaderMaterial *BSEffectShaderMaterial::Create() const {
    return new BSEffectShaderMaterial;
}

BSShaderMaterial *BSEffectShaderMaterial::GetDefault() const {
    return pEffectDefault;
}

unsigned int BSEffectShaderMaterial::GetType() const {
    return 1;
}

bool BSEffectShaderMaterial::DoIsCopy(const BSShaderMaterial *apMaterial) const {
    return fabsf(kFalloffData.r - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kFalloffData.r) < 0.001f
        && fabsf(kFalloffData.g - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kFalloffData.g) < 0.001f
        && fabsf(kFalloffData.b - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kFalloffData.b) < 0.001f
        && fabsf(kFalloffData.a - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kFalloffData.a) < 0.001f
        && fabsf(fSoftFalloffDepth - static_cast<const BSEffectShaderMaterial *>(apMaterial)->fSoftFalloffDepth) <= 0.001f
        && fabsf(kBaseColor.r - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kBaseColor.r) < 0.001f
        && fabsf(kBaseColor.g - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kBaseColor.g) < 0.001f
        && fabsf(kBaseColor.b - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kBaseColor.b) < 0.001f
        && fabsf(kBaseColor.a - static_cast<const BSEffectShaderMaterial *>(apMaterial)->kBaseColor.a) < 0.001f
        && fabsf(fBaseColorScale - static_cast<const BSEffectShaderMaterial *>(apMaterial)->fBaseColorScale) <= 0.001f
        && ucTextureClampMode == static_cast<const BSEffectShaderMaterial *>(apMaterial)->ucTextureClampMode
        && ucLightingInfluence == static_cast<const BSEffectShaderMaterial *>(apMaterial)->ucLightingInfluence
        && ucEnvmapMinLOD == static_cast<const BSEffectShaderMaterial *>(apMaterial)->ucEnvmapMinLOD
        && fabsf(fEnvmapScale - static_cast<const BSEffectShaderMaterial *>(apMaterial)->fEnvmapScale) <= 0.001f
        && strTextureFilename == static_cast<const BSEffectShaderMaterial *>(apMaterial)->strTextureFilename
        && strGrayscaleTextureFilename == static_cast<const BSEffectShaderMaterial *>(apMaterial)->strGrayscaleTextureFilename
        && strEnvmapFilename == static_cast<const BSEffectShaderMaterial *>(apMaterial)->strEnvmapFilename
        && strNormalFilename == static_cast<const BSEffectShaderMaterial *>(apMaterial)->strNormalFilename
        && strEnvmapMaskFilename == static_cast<const BSEffectShaderMaterial *>(apMaterial)->strEnvmapMaskFilename;
}

void BSEffectShaderMaterial::LoadTextures(bool abCheckHD) {
    const char *textureFilename = strTextureFilename.QString();
    bool bResult = textureFilename && *textureFilename;
    if (bResult) {
        NiPointer<NiTexture> sptex;
        BSShaderManager::GetTexture(strTextureFilename.QString(), abCheckHD, sptex, false, true, true);
        if (sptex)
            spBaseTexture = sptex;
    }
    const char *grayscaleTextureFilename = strGrayscaleTextureFilename.QString();
    if (grayscaleTextureFilename && *grayscaleTextureFilename) {
        NiPointer<NiTexture> kPointer;
        BSShaderManager::GetTexture(strGrayscaleTextureFilename.QString(), abCheckHD, kPointer, false, true, true);
        if (kPointer)
            spGrayscaleTexture = kPointer;
    }
    const char *envmapFilename = strEnvmapFilename.QString();
    if (envmapFilename && *envmapFilename) {
        NiPointer<NiTexture> otherSptex;
        BSShaderManager::GetTexture(strEnvmapFilename.QString(), abCheckHD, otherSptex, true, true, true);
        if (otherSptex)
            spEnvMap = otherSptex;
    }
    const char *envmapMaskFilename = strEnvmapMaskFilename.QString();
    if (envmapMaskFilename && *envmapMaskFilename) {
        NiPointer<NiTexture> newSptex;
        BSShaderManager::GetTexture(strEnvmapMaskFilename.QString(), abCheckHD, newSptex, false, false, true);
        if (newSptex) {
            spEnvMapMask = newSptex;
        } else {
            NiTexture *ptmp = BSGraphics::gState.pDefaultTextureWhite;
            NiTexture *old = spEnvMapMask;
            spEnvMapMask = ptmp;
        }
        NiTexture *texture = newSptex;
    }
    const char *normalFilename = strNormalFilename.QString();
    if (normalFilename && *normalFilename) {
        NiPointer<NiTexture> nextSptex;
        BSShaderManager::GetTexture(strNormalFilename.QString(), abCheckHD, nextSptex, false, false, true);
        if (nextSptex) {
            NiTexture *pTexture = nextSptex;
            NiTexture *otherOld = spNormalMap;
            spNormalMap = pTexture;
        }
    }
}
