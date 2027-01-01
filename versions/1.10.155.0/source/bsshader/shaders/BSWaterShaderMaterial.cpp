#include <math.h>
#include "bscore/memorymanager.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

void BSWaterShaderMaterial::CreateDefault() {
    if (!pWaterDefault) {
        BSWaterShaderMaterial kWaterShaderMaterial;
        pWaterDefault = static_cast<BSWaterShaderMaterial *>(BSMaterialManager::QInstance().RegisterMaterial(&kWaterShaderMaterial, false,
            false));
    }
}

void BSWaterShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pWaterDefault);
    pWaterDefault = 0;
}

BSWaterShaderMaterial::BSWaterShaderMaterial() : uwTexOffsetX(0), uwTexOffsetY(0), bUseDefaultReflectionTexture(false), bUseSSR(true) {}

BSWaterShaderMaterial::~BSWaterShaderMaterial() {
    spStaticReflectionMap = 0;
    spNormalMap01 = 0;
    spNormalMap02 = 0;
    spNormalMap03 = 0;
}

BSShaderMaterial *BSWaterShaderMaterial::Create() const {
    return new BSWaterShaderMaterial;
}

BSShaderMaterial *BSWaterShaderMaterial::GetDefault() const {
    return pWaterDefault;
}

unsigned int BSWaterShaderMaterial::GetType() const {
    return 3;
}

void BSWaterShaderMaterial::CopyMembers(const BSShaderMaterial *apSource) {
    BSShaderMaterial::CopyMembers(apSource);
    const BSWaterShaderMaterial *psource = static_cast<const BSWaterShaderMaterial *>(apSource);

    kShallowColor = psource->kShallowColor;
    kDeepColor = psource->kDeepColor;
    kReflectionColor = psource->kReflectionColor;
    kUnderwaterFogColor = psource->kUnderwaterFogColor;
    kLightSiltColor = psource->kLightSiltColor;
    kDarkSiltColor = psource->kDarkSiltColor;
    kVarAmounts = psource->kVarAmounts;
    kWaterParams = psource->kWaterParams;
    kWaterParams2 = psource->kWaterParams2;
    kWaterParams3 = psource->kWaterParams3;
    kWaterParams4 = psource->kWaterParams4;
    kNormalsScroll1 = psource->kNormalsScroll1;
    kNormalsScroll2 = psource->kNormalsScroll2;
    kNormalsScale = psource->kNormalsScale;
    kNormalsAmplitude = psource->kNormalsAmplitude;
    kReflectPlane = psource->kReflectPlane;
    uwTexOffsetX = psource->uwTexOffsetX;
    uwTexOffsetY = psource->uwTexOffsetY;
    bUpdateConstants = psource->bUpdateConstants;
    bUseDefaultReflectionTexture = psource->bUseDefaultReflectionTexture;

    spStaticReflectionMap = psource->spStaticReflectionMap;
    spNormalMap01 = psource->spNormalMap01;
    spNormalMap02 = psource->spNormalMap02;
    spNormalMap03 = psource->spNormalMap03;

    bUseSSR = psource->bUseSSR;
}

bool BSWaterShaderMaterial::DoIsCopy(const BSShaderMaterial *apMaterial) const {
    const BSWaterShaderMaterial *water = static_cast<const BSWaterShaderMaterial *>(apMaterial);
    float tolerance = 0.001f;
    return fabsf(kShallowColor.r - water->kShallowColor.r) < tolerance && fabsf(kShallowColor.g - water->kShallowColor.g) < tolerance
        && fabsf(kShallowColor.b - water->kShallowColor.b) < tolerance && fabsf(kShallowColor.a - water->kShallowColor.a) < tolerance
        && fabsf(kDeepColor.r - water->kDeepColor.r) < tolerance && fabsf(kDeepColor.g - water->kDeepColor.g) < tolerance
        && fabsf(kDeepColor.b - water->kDeepColor.b) < tolerance && fabsf(kDeepColor.a - water->kDeepColor.a) < tolerance
        && fabsf(kVarAmounts.r - water->kVarAmounts.r) < tolerance && fabsf(kVarAmounts.g - water->kVarAmounts.g) < tolerance
        && fabsf(kVarAmounts.b - water->kVarAmounts.b) < tolerance && fabsf(kVarAmounts.a - water->kVarAmounts.a) < tolerance
        && fabsf(kWaterParams.r - water->kWaterParams.r) < tolerance && fabsf(kWaterParams.g - water->kWaterParams.g) < tolerance
        && fabsf(kWaterParams.b - water->kWaterParams.b) < tolerance && fabsf(kWaterParams.a - water->kWaterParams.a) < tolerance
        && fabsf(kWaterParams2.r - water->kWaterParams2.r) < tolerance && fabsf(kWaterParams2.g - water->kWaterParams2.g) < tolerance
        && fabsf(kWaterParams2.b - water->kWaterParams2.b) < tolerance && fabsf(kWaterParams2.a - water->kWaterParams2.a) < tolerance
        && fabsf(kWaterParams3.r - water->kWaterParams3.r) < tolerance && fabsf(kWaterParams3.g - water->kWaterParams3.g) < tolerance
        && fabsf(kWaterParams3.b - water->kWaterParams3.b) < tolerance && fabsf(kWaterParams3.a - water->kWaterParams3.a) < tolerance
        && fabsf(kWaterParams4.r - water->kWaterParams4.r) < tolerance && fabsf(kWaterParams4.g - water->kWaterParams4.g) < tolerance
        && fabsf(kWaterParams4.b - water->kWaterParams4.b) < tolerance && fabsf(kWaterParams4.a - water->kWaterParams4.a) < tolerance
        && fabsf(kNormalsScale.r - water->kNormalsScale.r) < tolerance && fabsf(kNormalsScale.g - water->kNormalsScale.g) < tolerance
        && fabsf(kNormalsScale.b - water->kNormalsScale.b) < tolerance && fabsf(kNormalsScale.a - water->kNormalsScale.a) < tolerance
        && fabsf(kNormalsAmplitude.r - water->kNormalsAmplitude.r) < tolerance
        && fabsf(kNormalsAmplitude.g - water->kNormalsAmplitude.g) < tolerance
        && fabsf(kNormalsAmplitude.b - water->kNormalsAmplitude.b) < tolerance
        && fabsf(kNormalsAmplitude.a - water->kNormalsAmplitude.a) < tolerance && uwTexOffsetX == water->uwTexOffsetX
        && uwTexOffsetY == water->uwTexOffsetY && bUseSSR == water->bUseSSR;
}
