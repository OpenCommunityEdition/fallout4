#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace { float ParseColorHelper(const char *apColorDef); }
#undef BS_FILE
#define BS_FILE "BSShaderData.cpp"
namespace { extern const char *BLEND_MODE_NONE; }
namespace { extern const char *BLEND_MODE_STANDARD; }
namespace { extern const char *BLEND_MODE_ADDITIVE; }
namespace { extern const char *BLEND_MODE_MULTIPLICATIVE; }

void BSShaderData::Convert(NiAVObject *apTarget, unsigned int auiProperties) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 275);
    if ((static_cast<unsigned char>(auiProperties) & 1) != 0)
        AddShaderProperty(apTarget, false);
    if ((static_cast<unsigned char>(auiProperties) & 4) != 0)
        AddAlphaProperty(apTarget);
}

void BSShaderData::SetupWaterShaderFlags(BSWaterShaderProperty *apShaderProp) {
    if (bReflectionsEnabled)
        apShaderProp->uiWaterFlags |= 0x40;
    else
        apShaderProp->uiWaterFlags &= ~0x40;
    if (bRefractionsEnabled)
        apShaderProp->uiWaterFlags |= 0x80;
    else
        apShaderProp->uiWaterFlags &= ~0x80;
    if (bDepthEnabled)
        apShaderProp->uiWaterFlags |= 4;
    else
        apShaderProp->uiWaterFlags &= ~0x4;
    if (bVertexUVEnabled)
        apShaderProp->uiWaterFlags |= 0x100;
    else
        apShaderProp->uiWaterFlags &= ~0x100;
    if (bVertexAlphaDepthEnabled)
        apShaderProp->uiWaterFlags |= 0x200;
    else
        apShaderProp->uiWaterFlags &= ~0x200;
}

void BSShaderData::SetupTexturesTallGrassShader(BSGrassShaderProperty *pTGShaderProp) {
    if (spTextureSet)
        pTGShaderProp->SetTextureFile(BSFixedString(spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_DIFFUSE)));
}

void BSShaderData::SetupDataSkyShader(BSSkyShaderProperty *pSkyShaderProp) {
    pSkyShaderProp->SetSkyObjectType(iSkyTYpe);
}

void BSShaderData::SetupDataEffectMaterial(BSEffectShaderProperty *apShaderProp) {
    BSEffectShaderMaterial mat;
    if (spTextureSet) {
        mat.strTextureFilename << spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_DIFFUSE);
        mat.strGrayscaleTextureFilename << spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_NORMAL);
        mat.strEnvmapFilename << spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_GLOW);
        mat.strNormalFilename << spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_HEIGHT);
        mat.strEnvmapMaskFilename << spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_ENV);
        mat.ucTextureClampMode = eClampMode;
    }
    mat.kFalloffData = FalloffData;
    NiColorA basecolor(EmittanceColor.r, EmittanceColor.g, EmittanceColor.b, fAlpha);
    mat.kBaseColor = basecolor;
    mat.fBaseColorScale = fEmittanceColorScale;
    mat.ucLightingInfluence = static_cast<unsigned char>(fLightingInfluence * 255.0f);
    mat.ucEnvmapMinLOD = ucEnvmapMinLOD;
    mat.fSoftFalloffDepth = fSoftDepth;
    mat.fEnvmapScale = fEnvironmentMappingMaskScale;
    apShaderProp->SetMaterial(&mat, true);
}

namespace {

char ConvertToColorIndexByte(char acInput) {
    if (acInput >= 'A' && acInput <= 'F')
        acInput -= 'A' - 10;
    else if (acInput >= 'a' && acInput <= 'f')
        acInput -= 'a' - 10;
    else
        acInput -= '0';
    return acInput;
}

float ParseColorHelper(const char *apColorDef) {
    char sixteens = apColorDef[1];
    if (static_cast<unsigned char>(sixteens - 65) <= 5) {
        sixteens += 201;
    } else if (static_cast<unsigned char>(sixteens - 97) <= 5)
        sixteens += 169;
    else
        sixteens += 208;
    char ones = *apColorDef;
    if (static_cast<unsigned char>(ones - 65) <= 5) {
        ones += 201;
    } else if (static_cast<unsigned char>(ones - 97) <= 5)
        ones += 169;
    else
        ones += 208;
    int iValue = (ones << 4) + sixteens;
    return iValue * 0.003921569f;
}

void ParseColor(const char *apColorDef, NiColor &arColor) {
    if (*apColorDef == '#')
        ++apColorDef;
    if (!BSstricmp(apColorDef, "fff")) {
        arColor = NiColor::WHITE;
    } else if (!BSstricmp(apColorDef, "000")) {
        arColor = NiColor::BLACK;
    } else {
        arColor.r = ParseColorHelper(apColorDef);
        arColor.g = ParseColorHelper(&apColorDef[2]);
        arColor.b = ParseColorHelper(&apColorDef[4]);
    }
}

void ComponentConvert(float afValue, char *apDest) {
    *apDest = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(afValue * 255.0f)) >> 4) & 0xF];
    apDest[1] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(afValue * 255.0f)) & 0xF];
}

const char *ToHTMLColor(const NiColor &arColor, char *apDest) {
    *apDest = 35;
    apDest[7] = 0;
    float fR = arColor.r;
    apDest[1] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fR * 255.0f)) >> 4) & 0xF];
    apDest[2] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fR * 255.0f)) & 0xF];
    float fG = arColor.g;
    apDest[3] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fG * 255.0f)) >> 4) & 0xF];
    apDest[4] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fG * 255.0f)) & 0xF];
    float fB = arColor.b;
    apDest[5] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fB * 255.0f)) >> 4) & 0xF];
    apDest[6] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fB * 255.0f)) & 0xF];
    return apDest;
}

const char *ALPHA_MODE_BLEND_NAMES[] = { ::BLEND_MODE_NONE, ::BLEND_MODE_STANDARD, ::BLEND_MODE_ADDITIVE, ::BLEND_MODE_MULTIPLICATIVE };

void LoadJSONTexture(const char *apFieldName, BSShaderProperty::TextureTypeEnum aeType, const Json::Value &arRoot,
    BSShaderTextureSet *aspTextureSet) {
    if (arRoot.isMember(apFieldName)) {
        const char *ptexFile = arRoot[apFieldName].asCString();
        bool bResult = ptexFile && *ptexFile;
        if (bResult) {
            if (*ptexFile == '\\' || *ptexFile == '/')
                ++ptexFile;
            char tempPath[260];
            char *pcurr = tempPath;
            while (*ptexFile) {
                if (*ptexFile == '\\' && ptexFile[1] == '\\') {
                    *pcurr++ = '\\';
                    ptexFile += 2;
                } else {
                    *pcurr++ = *ptexFile++;
                }
            }
            *pcurr = '\0';
            aspTextureSet->SetTextureFilename(aeType, tempPath);
        } else {
            aspTextureSet->SetTextureFilename(aeType, "");
        }
    }
}

}  // namespace
