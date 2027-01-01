#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectnoise.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

static unsigned char permutation[256];


void ImageSpaceEffectNoise::Render(BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
    if (bParamsChanged)
        bParamsChanged = UpdateParams(apParam);
    ImageSpaceEffect *peffect = *pEffectList.QBase();
    ImageSpaceEffectParam *constants = *pEffectParamList.QBase();
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(0, fTexScroll0.r, fTexScroll0.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(1, fTexScroll1.r, fTexScroll1.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(2, fTexScroll2.r, fTexScroll2.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(3, fNoiseScale, 0.0f, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(4, fTexScale.r, fTexScale.g, fTexScale.b, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(5, fAmplitude.r, fAmplitude.g, fAmplitude.b, 0.0f);
    peffect->SetTexture(0, &pTexBuffer, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->SetTexture(1, pTextures.GetAt(1), BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    (*pTextures.QBase())->SetClampMode(BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    pTextures.GetAt(1)->SetClampMode(BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    peffect->Render(apGeometry, constants);
    peffect = pEffectList.GetAt(1);
    constants = pEffectParamList.GetAt(1);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(0, fTexScroll0.r, fTexScroll0.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(1, fTexScroll1.r, fTexScroll1.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(2, fTexScroll2.r, fTexScroll2.g, 0.0f, 0.0f);
    static_cast<ImageSpaceShaderParam *>(constants)->SetPixelConstant(3, fNoiseScale, 0.0f, 0.0f, 0.0f);
    peffect->SetTexture(0, *pTextures.QBase(), BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    peffect->SetTexture(1, &pTexBuffer, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    (*pTextures.QBase())->SetClampMode(BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    pTextures.GetAt(1)->SetClampMode(BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    peffect->Render(apGeometry, constants);
}

bool ImageSpaceEffectNoise::UpdateParams(ImageSpaceEffectParam *apImageSpaceEffectParam) {
    if (!bIsLoaded)
        InitializeUtilityBuffers();
    return true;
}

void ImageSpaceEffectNoise::InitializeUtilityBuffers() {
    unsigned int modseed = static_cast<unsigned int>(BSShaderManager::QState().fTimerValues[1]) * 1402024253 + 586950981 >> 24;
    for (unsigned int i = 0; i < 256; ++i)
        p[i] = p[i + 256] = permutation[i + modseed & 0xFF];
    bIsLoaded = true;
}

void ImageSpaceEffectNoise::InitTables(const unsigned int aiSeed) {
    const unsigned int modseed = (aiSeed * 0x5391313D + 0x22FC2945) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
        p[i] = p[256 + i] = permutation[(i + modseed) & 255];
}

void ImageSpaceEffectNoise::ReshufflePermutationTable(const unsigned int aiSeed) {
    const unsigned int modseed = (aiSeed * 0x5391313D + 0x22FC2945) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
        p[i] = p[256 + i] = permutation[(i + modseed) & 255];
}

float fade(float t) {
    return ((t * 6.0f - 15.0f) * t + 10.0f) * (t * t * t);
}

float lerp(float t, float a, float b) {
    return (b - a) * t + a;
}

float grad(int hash, float x, float y, float z) {
    int h = hash & 0xF;
    float u;
    if (h < 8)
        u = x;
    else
        u = y;
    float v;
    if (h < 4)
        v = y;
    else
        v = h == 12 || h == 14 ? x : z;
    return (!(h & 1) ? u : -u) + (!(h & 2) ? v : -v);
}

float grad(int hash, float x, float y) {
    switch (hash & 7) {
    case 0:
        return x + y;
    case 1:
        return x - y;
    case 2:
        return y - x;
    case 3:
        return -x - y;
    case 4:
        return x;
    case 5:
        return -x;
    case 6:
        return y;
    default:
        return -y;
    }
}

int ImageSpaceEffectNoise::TileMod(const int index, const unsigned int frequency) {
    return (index >= 0 ? index : abs(index) * (frequency - 1)) % frequency;
}

float ImageSpaceEffectNoise::Bias(float a, float b) {
    return powf(a, logf(b) * -1.442695f);
}

float ImageSpaceEffectNoise::Gain(float a, float b) {
    if (a < 0.001f)
        return 0.0f;
    if (a > 0.999f)
        return 1.0f;
    float fLogf = logf(1.0f - b);
    if (a < 0.5f)
        return powf(a * 2.0f, fLogf * -1.442695f) * 0.5f;
    return 1.0f - powf((1.0f - a) * 2.0f, fLogf * -1.442695f) * 0.5f;
}
