#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class BSTriShape;
class ImageSpaceEffectNoise;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiColorA;

class ImageSpaceEffectNoise : public ImageSpaceEffect {
public:
    enum etNoiseType {
        NOISE_TYPE_PERLIN,
        NOISE_TYPE_FBM,
        NOISE_TYPE_RIDGED_MULTIFRACTAL,
        NOISE_TYPE_COUNT,
    };
    enum EffectListEnum {
        EFFECT_NOISE_SCROLL_AND_BLEND,
        EFFECT_NOISE_NORMALMAP,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_NOISEMAP,
        TEXTURE_BUFFER,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectNoise();
    virtual ~ImageSpaceEffectNoise();
    static ImageSpaceEffectNoise * GetInstance();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual void Shutdown() {}
    void InitializeUtilityBuffers();
    void InitTables(const unsigned int aiSeed);
    void DefaultPermutationTable();
    void ReshufflePermutationTable(const unsigned int aiSeed);
    virtual bool IsActive() const { return true; }
    bool IsLoaded() { return bIsLoaded; }
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectNoise"; }
#endif
private:
    float ImprovedNoise2(float x, float y, const unsigned int frequencyX, const unsigned int frequencyY, const bool tileX, const bool tileY);
    float ImprovedNoise3(float x, float y, float z, const unsigned int frequencyX, const unsigned int frequencyY, const unsigned int frequencyZ, const bool tileX, const bool tileY, const bool tileZ);
    int TileMod(const int index, const unsigned int frequency);
    float Bias(const float a, const float b);
    float Gain(const float a, const float b);
public:
    static float fNoiseScale;
    static NiColorA fTexScroll0;
    static NiColorA fTexScroll1;
    static NiColorA fTexScroll2;
    static NiColorA fTexScale;
    static NiColorA fAmplitude;
private:
    static ImageSpaceEffectNoise * pInstance;
public:
    ImageSpaceTexture pNoiseMap;  // 0xb0
    ImageSpaceTexture pTexBuffer;  // 0xd8
    ImageSpaceTexture pPermutedTex2D;  // 0x100
    ImageSpaceTexture pPermutedGradientTex;  // 0x128
private:
    unsigned char p[512];  // 0x150
    float fTexRatio0[4];  // 0x350
    float fTexRatio1[4];  // 0x360
    bool bIsLoaded;  // 0x370
};
