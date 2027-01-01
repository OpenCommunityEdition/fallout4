#include "f4_common.h"


// @f4 0x1427db1a0
// ImageSpaceManager::CreatePartialScreenGeometry   imagespacemanager.cpp:693
namespace f4m_1427db1b0 {
extern uint32_t BSGraphics_gRenderTargetManager;
extern uint32_t DAT_14384fd34;
void ImageSpaceManager_CreatePartialScreenGeometry(void* object, float x, float y);

// Runs ImageSpaceManager_CreatePartialScreenGeometry with the position scaled by the screen size at 0x14384fd30.
void ImageSpaceManager_CreatePartialScreenGeometry_2(void* object, uint32_t x, uint32_t y)
{
    ImageSpaceManager_CreatePartialScreenGeometry(object, static_cast<float>(x) / static_cast<float>(BSGraphics_gRenderTargetManager), static_cast<float>(y) / static_cast<float>(DAT_14384fd34));
}
}   // namespace f4m_1427db1b0

// @f4 0x1427db4c0
// ImageSpaceManager::InitEffects   imagespacemanager.cpp:213
namespace f4m_1427db4d0 {
extern __declspec(thread) int32_t etMemContextS;
struct AllocationContext {
    explicit AllocationContext(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
    int32_t previous;
};
extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void *, int32_t *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
struct ImageSpaceEffect {
    void **dispatch;
};
struct ShaderState {
    uint8_t shaderData[0x118];
};
template <size_t Size> struct ScreenEffect : ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ImageSpaceEffect)];
};
template <size_t Size> struct ScreenShader : ShaderState, ImageSpaceEffect {
    uint8_t effectData[Size - sizeof(ShaderState) - sizeof(ImageSpaceEffect)];
};
template <class T> struct EffectArray {
    void *arrayVtable;
    T *effects;
    uint16_t capacity, size, used, growBy;
    void SetAt(unsigned index, const T &element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != T(0))
                used++;
        } else {
            if (element != T(0)) {
                if (effects[index] == T(0))
                    used++;
            } else {
                if (effects[index] != T(0))
                    used--;
            }
        }
        effects[index] = element;
    }
};
struct ImageSpaceManager {
    void *managerState[2];
    EffectArray<ImageSpaceEffect *> effects;
    void Set(unsigned index, ImageSpaceEffect *effect) { effects.SetAt(index, effect); }
};
void ImageSpaceEffectScalableAmbientObscuranceCS_Init();
void ImageSpaceManager_AddEffect(ImageSpaceManager *, unsigned, ImageSpaceEffect *);
template <class T> inline T *Create(T *(*construct)(void *)) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void *memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false);
    return memory ? construct(memory) : 0;
}
struct ImageSpaceEffectRefraction : ScreenEffect<0xd8> {};
ImageSpaceEffectRefraction *ImageSpaceEffectRefraction_ctor(void *);
struct ImageSpaceEffectGetHit : ScreenEffect<0x108> {};
ImageSpaceEffectGetHit *ImageSpaceEffectGetHit_ctor(void *);
struct BSImagespaceShaderGammaCorrectLUT : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectLUT *BSImagespaceShaderGammaCorrectLUT_ctor(void *);
struct BSImagespaceShaderFXAA : ScreenShader<0x2d0> {};
BSImagespaceShaderFXAA *BSImagespaceShaderFXAA_ctor(void *);
struct ImageSpaceEffectHDR : ScreenEffect<0xb0> {};
ImageSpaceEffectHDR *ImageSpaceEffectHDR_ctor(void *);
struct ImageSpaceEffectHDRCS : ScreenEffect<0xb0> {};
ImageSpaceEffectHDRCS *ImageSpaceEffectHDRCS_ctor(void *);
struct ImageSpaceEffectDepthOfField : ScreenEffect<0x170> {};
ImageSpaceEffectDepthOfField *ImageSpaceEffectDepthOfField_ctor(void *);
struct ImageSpaceEffectDepthOfFieldSplitScreen : ScreenEffect<0x1b8> {};
ImageSpaceEffectDepthOfFieldSplitScreen *ImageSpaceEffectDepthOfFieldSplitScreen_ctor(void *);
struct ImageSpaceEffectBokehDepthOfField : ScreenEffect<0xc8> {};
ImageSpaceEffectBokehDepthOfField *ImageSpaceEffectBokehDepthOfField_ctor(void *);
struct ImageSpaceEffectFullScreenBlur : ScreenEffect<0x128> {};
ImageSpaceEffectFullScreenBlur *ImageSpaceEffectFullScreenBlur_ctor(void *);
struct ImageSpaceEffectRadialBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectRadialBlur *ImageSpaceEffectRadialBlur_ctor(void *);
struct ImageSpaceEffectMap : ScreenEffect<0xb0> {};
ImageSpaceEffectMap *ImageSpaceEffectMap_ctor(void *);
struct ImageSpaceEffectWaterDisplacement : ScreenEffect<0xd0> {};
ImageSpaceEffectWaterDisplacement *ImageSpaceEffectWaterDisplacement_ctor(void *);
struct ImageSpaceEffectNoise : ScreenEffect<0x378> {};
ImageSpaceEffectNoise *ImageSpaceEffectNoise_ctor(void *);
struct ImageSpaceEffectPipboyScreen : ScreenEffect<0xc0> {};
ImageSpaceEffectPipboyScreen *ImageSpaceEffectPipboyScreen_ctor(void *);
struct ImageSpaceEffectHUDGlass : ScreenEffect<0x118> {};
ImageSpaceEffectHUDGlass *ImageSpaceEffectHUDGlass_ctor(void *);
struct ImageSpaceEffectVatsTarget : ScreenEffect<0xc0> {};
ImageSpaceEffectVatsTarget *ImageSpaceEffectVatsTarget_ctor(void *);
struct ImageSpaceEffectModMenu : ScreenEffect<0xc0> {};
ImageSpaceEffectModMenu *ImageSpaceEffectModMenu_ctor(void *);
struct ImageSpaceEffectAmbientOcclusion : ScreenEffect<0xb0> {};
ImageSpaceEffectAmbientOcclusion *ImageSpaceEffectAmbientOcclusion_ctor(void *);
struct ImageSpaceEffectScalableAmbientObscurance : ScreenEffect<0xb8> {};
ImageSpaceEffectScalableAmbientObscurance *ImageSpaceEffectScalableAmbientObscurance_ctor(void *);
struct ImageSpaceEffectScalableAmbientObscuranceCS : ScreenEffect<0x128> {};
ImageSpaceEffectScalableAmbientObscuranceCS *ImageSpaceEffectScalableAmbientObscuranceCS_ctor(void *);
struct ImageSpaceEffectMotionBlur : ScreenEffect<0xb0> {};
ImageSpaceEffectMotionBlur *ImageSpaceEffectMotionBlur_ctor(void *);
struct ImageSpaceEffectSunbeams : ScreenEffect<0xb0> {};
ImageSpaceEffectSunbeams *ImageSpaceEffectSunbeams_ctor(void *);
struct ImageSpaceEffectFullScreenColor : ScreenEffect<0xb0> {};
ImageSpaceEffectFullScreenColor *ImageSpaceEffectFullScreenColor_ctor(void *);
struct ImageSpaceEffectTemporalAA : ScreenEffect<0xc0> {};
ImageSpaceEffectTemporalAA *ImageSpaceEffectTemporalAA_ctor(void *);
struct ImageSpaceEffectUpsampleDynamicResolution : ScreenEffect<0xb0> {};
ImageSpaceEffectUpsampleDynamicResolution *ImageSpaceEffectUpsampleDynamicResolution_ctor(void *);
struct ImageSpaceEffectRainSplash : ScreenEffect<0x100> {};
ImageSpaceEffectRainSplash *ImageSpaceEffectRainSplash_ctor(void *);
struct ImageSpaceEffectVLSLight : ScreenEffect<0x1f0> {};
ImageSpaceEffectVLSLight *ImageSpaceEffectVLSLight_ctor(void *);
struct ImageSpaceEffectVLS : ScreenEffect<0xb0> {};
ImageSpaceEffectVLS *ImageSpaceEffectVLS_ctor(void *);
struct ImageSpaceEffectBlur : ScreenEffect<0xb8> {
    void SetComputeMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[15])(this, value);
    }
    void SetScaleMode(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[14])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlur *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlur *ImageSpaceEffectBlur_ctor(void *);
struct ImageSpaceEffectBlurCS : ScreenEffect<0xc0> {
    void SetHeight(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[16])(this, value);
    }
    void SetWidth(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[15])(this, value);
    }
    void SetHorizontal(bool value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, bool)>(dispatch[13])(this, value);
    }
    void SetRadius(unsigned value) {
        reinterpret_cast<void (*)(ImageSpaceEffectBlurCS *, unsigned)>(dispatch[12])(this, value);
    }
};
ImageSpaceEffectBlurCS *ImageSpaceEffectBlurCS_ctor(void *);
struct BSImagespaceShaderCopy : ScreenShader<0x240> {};
BSImagespaceShaderCopy *BSImagespaceShaderCopy_ctor(void *);
struct BSImagespaceShaderCopyScaleBias : ScreenShader<0x240> {};
BSImagespaceShaderCopyScaleBias *BSImagespaceShaderCopyScaleBias_ctor(void *);
struct BSImagespaceShaderCopyVisAlpha : ScreenShader<0x240> {};
BSImagespaceShaderCopyVisAlpha *BSImagespaceShaderCopyVisAlpha_ctor(void *);
struct BSImagespaceShaderRefraction : ScreenShader<0x240> {};
BSImagespaceShaderRefraction *BSImagespaceShaderRefraction_ctor(void *);
struct BSImagespaceShaderDoubleVision : ScreenShader<0x240> {};
BSImagespaceShaderDoubleVision *BSImagespaceShaderDoubleVision_ctor(void *);
struct BSImagespaceShaderTextureMask : ScreenShader<0x240> {};
BSImagespaceShaderTextureMask *BSImagespaceShaderTextureMask_ctor(void *);
struct BSImagespaceShaderDepthOfField : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfField *BSImagespaceShaderDepthOfField_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass1 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass1 *BSImagespaceShaderBokehDepthOfFieldPass1_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass2 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass2 *BSImagespaceShaderBokehDepthOfFieldPass2_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass3 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass3 *BSImagespaceShaderBokehDepthOfFieldPass3_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4 : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4 *BSImagespaceShaderBokehDepthOfFieldPass4_ctor(void *);
struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged : ScreenShader<0x240> {};
BSImagespaceShaderBokehDepthOfFieldPass4Fogged *BSImagespaceShaderBokehDepthOfFieldPass4Fogged_ctor(void *);
struct BSImagespaceShaderDistantBlur : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlur *BSImagespaceShaderDistantBlur_ctor(void *);
struct BSImagespaceShaderFullScreenColor : ScreenShader<0x240> {};
BSImagespaceShaderFullScreenColor *BSImagespaceShaderFullScreenColor_ctor(void *);
struct BSImagespaceShaderMap : ScreenShader<0x240> {};
BSImagespaceShaderMap *BSImagespaceShaderMap_ctor(void *);
struct BSImagespaceShaderRadialBlur : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlur *BSImagespaceShaderRadialBlur_ctor(void *);
struct BSImagespaceShaderRadialBlurMedium : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurMedium *BSImagespaceShaderRadialBlurMedium_ctor(void *);
struct BSImagespaceShaderRadialBlurHigh : ScreenShader<0x240> {};
BSImagespaceShaderRadialBlurHigh *BSImagespaceShaderRadialBlurHigh_ctor(void *);
struct BSImagespaceShaderGreyScale : ScreenShader<0x240> {};
BSImagespaceShaderGreyScale *BSImagespaceShaderGreyScale_ctor(void *);
struct BSImagespaceShaderDownsampleDepth : ScreenShader<0x240> {};
BSImagespaceShaderDownsampleDepth *BSImagespaceShaderDownsampleDepth_ctor(void *);
struct BSImagespaceShaderCopyStencil : ScreenShader<0x240> {};
BSImagespaceShaderCopyStencil *BSImagespaceShaderCopyStencil_ctor(void *);
struct BSImagespaceShaderCopyWaterMask : ScreenShader<0x240> {};
BSImagespaceShaderCopyWaterMask *BSImagespaceShaderCopyWaterMask_ctor(void *);
struct BSImagespaceShaderCopyShadowMapToArray : ScreenShader<0x240> {};
BSImagespaceShaderCopyShadowMapToArray *BSImagespaceShaderCopyShadowMapToArray_ctor(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematic : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematic *BSImagespaceShaderHDRTonemapBlendCinematic_ctor(void *);
struct BSImagespaceShaderHDRTonemapBlendCinematicFade : ScreenShader<0x240> {};
BSImagespaceShaderHDRTonemapBlendCinematicFade *BSImagespaceShaderHDRTonemapBlendCinematicFade_ctor(void *);
struct BSImagespaceShaderHDRDownSample16 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16 *BSImagespaceShaderHDRDownSample16_ctor(void *);
struct BSImagespaceShaderHDRDownSample4 : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4 *BSImagespaceShaderHDRDownSample4_ctor(void *);
struct BSImagespaceShaderHDRDownSample16Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16Lum *BSImagespaceShaderHDRDownSample16Lum_ctor(void *);
struct BSImagespaceShaderHDRDownSample4RGB2Lum : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4RGB2Lum *BSImagespaceShaderHDRDownSample4RGB2Lum_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LightAdapt *BSImagespaceShaderHDRDownSample4LightAdapt_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumClamp *BSImagespaceShaderHDRDownSample4LumClamp_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LightAdapt : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LightAdapt *BSImagespaceShaderHDRDownSample16LightAdapt_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LumClamp : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumClamp *BSImagespaceShaderHDRDownSample16LumClamp_ctor(void *);
struct BSImagespaceShaderHDRDownSample4CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4CS *BSImagespaceShaderHDRDownSample4CS_ctor(void *);
struct BSImagespaceShaderHDRDownSample64RGB2LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample64RGB2LumCS *BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample4LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample4LumCS *BSImagespaceShaderHDRDownSample4LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample16LumCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample16LumCS *BSImagespaceShaderHDRDownSample16LumCS_ctor(void *);
struct BSImagespaceShaderHDRDownSample2LightAdaptCS : ScreenShader<0x240> {};
BSImagespaceShaderHDRDownSample2LightAdaptCS *BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor(void *);
struct BSImagespaceShaderBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBlur3 *BSImagespaceShaderBlur3_ctor(void *);
struct BSImagespaceShaderBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBlur5 *BSImagespaceShaderBlur5_ctor(void *);
struct BSImagespaceShaderBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBlur7 *BSImagespaceShaderBlur7_ctor(void *);
struct BSImagespaceShaderBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBlur9 *BSImagespaceShaderBlur9_ctor(void *);
struct BSImagespaceShaderBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBlur11 *BSImagespaceShaderBlur11_ctor(void *);
struct BSImagespaceShaderBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBlur13 *BSImagespaceShaderBlur13_ctor(void *);
struct BSImagespaceShaderBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBlur15 *BSImagespaceShaderBlur15_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_320CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_320CS *BSImagespaceShaderHDRBlurX15_320CS_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_480CS *BSImagespaceShaderHDRBlurX15_480CS_ctor(void *);
struct BSImagespaceShaderHDRBlurX15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderHDRBlurX15_1024CS *BSImagespaceShaderHDRBlurX15_1024CS_ctor(void *);
struct BSImagespaceShaderNonHDRBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur3 *BSImagespaceShaderNonHDRBlur3_ctor(void *);
struct BSImagespaceShaderNonHDRBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur5 *BSImagespaceShaderNonHDRBlur5_ctor(void *);
struct BSImagespaceShaderNonHDRBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur7 *BSImagespaceShaderNonHDRBlur7_ctor(void *);
struct BSImagespaceShaderNonHDRBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur9 *BSImagespaceShaderNonHDRBlur9_ctor(void *);
struct BSImagespaceShaderNonHDRBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur11 *BSImagespaceShaderNonHDRBlur11_ctor(void *);
struct BSImagespaceShaderNonHDRBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur13 *BSImagespaceShaderNonHDRBlur13_ctor(void *);
struct BSImagespaceShaderNonHDRBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderNonHDRBlur15 *BSImagespaceShaderNonHDRBlur15_ctor(void *);
struct BSImagespaceShaderBrightPassBlur3 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur3 *BSImagespaceShaderBrightPassBlur3_ctor(void *);
struct BSImagespaceShaderBrightPassBlur5 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur5 *BSImagespaceShaderBrightPassBlur5_ctor(void *);
struct BSImagespaceShaderBrightPassBlur7 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur7 *BSImagespaceShaderBrightPassBlur7_ctor(void *);
struct BSImagespaceShaderBrightPassBlur9 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur9 *BSImagespaceShaderBrightPassBlur9_ctor(void *);
struct BSImagespaceShaderBrightPassBlur11 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur11 *BSImagespaceShaderBrightPassBlur11_ctor(void *);
struct BSImagespaceShaderBrightPassBlur13 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur13 *BSImagespaceShaderBrightPassBlur13_ctor(void *);
struct BSImagespaceShaderBrightPassBlur15 : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlur15 *BSImagespaceShaderBrightPassBlur15_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_180CS *BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_270CS *BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassHDRBlurY15_1024CS *BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor(void *);
struct BSImagespaceShaderWaterDisplacementClearSimulation : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementClearSimulation *BSImagespaceShaderWaterDisplacementClearSimulation_ctor(void *);
struct BSImagespaceShaderWaterDisplacementTexOffset : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementTexOffset *BSImagespaceShaderWaterDisplacementTexOffset_ctor(void *);
struct BSImagespaceShaderWaterDisplacementWadingRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementWadingRipple *BSImagespaceShaderWaterDisplacementWadingRipple_ctor(void *);
struct BSImagespaceShaderWaterDisplacementRainRipple : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementRainRipple *BSImagespaceShaderWaterDisplacementRainRipple_ctor(void *);
struct BSImagespaceShaderWaterWadingHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterWadingHeightmap *BSImagespaceShaderWaterWadingHeightmap_ctor(void *);
struct BSImagespaceShaderWaterRainHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterRainHeightmap *BSImagespaceShaderWaterRainHeightmap_ctor(void *);
struct BSImagespaceShaderWaterBlendHeightmaps : ScreenShader<0x240> {};
BSImagespaceShaderWaterBlendHeightmaps *BSImagespaceShaderWaterBlendHeightmaps_ctor(void *);
struct BSImagespaceShaderWaterSmoothHeightmap : ScreenShader<0x240> {};
BSImagespaceShaderWaterSmoothHeightmap *BSImagespaceShaderWaterSmoothHeightmap_ctor(void *);
struct BSImagespaceShaderWaterDisplacementNormals : ScreenShader<0x240> {};
BSImagespaceShaderWaterDisplacementNormals *BSImagespaceShaderWaterDisplacementNormals_ctor(void *);
struct BSImagespaceShaderNoiseScrollAndBlend : ScreenShader<0x240> {};
BSImagespaceShaderNoiseScrollAndBlend *BSImagespaceShaderNoiseScrollAndBlend_ctor(void *);
struct BSImagespaceShaderNoiseNormalmap : ScreenShader<0x240> {};
BSImagespaceShaderNoiseNormalmap *BSImagespaceShaderNoiseNormalmap_ctor(void *);
struct BSImagespaceShaderLocalMap : ScreenShader<0x240> {};
BSImagespaceShaderLocalMap *BSImagespaceShaderLocalMap_ctor(void *);
struct BSImagespaceShaderLocalMapCompanion : ScreenShader<0x240> {};
BSImagespaceShaderLocalMapCompanion *BSImagespaceShaderLocalMapCompanion_ctor(void *);
struct BSImagespaceShaderAlphaBlend : ScreenShader<0x240> {};
BSImagespaceShaderAlphaBlend *BSImagespaceShaderAlphaBlend_ctor(void *);
struct BSImagespaceShaderPipboyScreen : ScreenShader<0x240> {};
BSImagespaceShaderPipboyScreen *BSImagespaceShaderPipboyScreen_ctor(void *);
struct BSImagespaceShaderHUDGlass : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlass *BSImagespaceShaderHUDGlass_ctor(void *);
struct BSImagespaceShaderHUDGlassDropShadow : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassDropShadow *BSImagespaceShaderHUDGlassDropShadow_ctor(void *);
struct BSImagespaceShaderHUDGlassBlurY : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurY *BSImagespaceShaderHUDGlassBlurY_ctor(void *);
struct BSImagespaceShaderHUDGlassBlurX : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassBlurX *BSImagespaceShaderHUDGlassBlurX_ctor(void *);
struct BSImagespaceShaderHUDGlassMarkers : ScreenShader<0x260> {};
BSImagespaceShaderHUDGlassMarkers *BSImagespaceShaderHUDGlassMarkers_ctor(void *);
struct BSImagespaceShaderHUDGlassClear : ScreenShader<0x240> {};
BSImagespaceShaderHUDGlassClear *BSImagespaceShaderHUDGlassClear_ctor(void *);
struct BSImagespaceShaderHUDGlassCopy : ScreenShader<0x250> {};
BSImagespaceShaderHUDGlassCopy *BSImagespaceShaderHUDGlassCopy_ctor(void *);
struct BSImagespaceShaderVatsTargetDebug : ScreenShader<0x240> {};
BSImagespaceShaderVatsTargetDebug *BSImagespaceShaderVatsTargetDebug_ctor(void *);
struct BSImagespaceShaderVatsTarget : ScreenShader<0x240> {};
BSImagespaceShaderVatsTarget *BSImagespaceShaderVatsTarget_ctor(void *);
struct BSImagespaceShaderModMenuEffect : ScreenShader<0x240> {};
BSImagespaceShaderModMenuEffect *BSImagespaceShaderModMenuEffect_ctor(void *);
struct BSImagespaceShaderModMenuGlowComposite : ScreenShader<0x240> {};
BSImagespaceShaderModMenuGlowComposite *BSImagespaceShaderModMenuGlowComposite_ctor(void *);
struct BSImagespaceShaderAmbientOcclusion : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusion *BSImagespaceShaderAmbientOcclusion_ctor(void *);
struct BSImagespaceShaderAmbientOcclusionBlur : ScreenShader<0x240> {};
BSImagespaceShaderAmbientOcclusionBlur *BSImagespaceShaderAmbientOcclusionBlur_ctor(void *);
struct BSImagespaceShaderVLSSpotLight : ScreenShader<0x240> {};
BSImagespaceShaderVLSSpotLight *BSImagespaceShaderVLSSpotLight_ctor(void *);
struct BSImagespaceShaderVLSApplication : ScreenShader<0x240> {};
BSImagespaceShaderVLSApplication *BSImagespaceShaderVLSApplication_ctor(void *);
struct BSImagespaceShaderVLSComposite : ScreenShader<0x240> {};
BSImagespaceShaderVLSComposite *BSImagespaceShaderVLSComposite_ctor(void *);
struct BSImagespaceShaderVLSSliceCoord : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceCoord *BSImagespaceShaderVLSSliceCoord_ctor(void *);
struct BSImagespaceShaderVLSSliceInterp : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceInterp *BSImagespaceShaderVLSSliceInterp_ctor(void *);
struct BSImagespaceShaderVLSSliceStencil : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceStencil *BSImagespaceShaderVLSSliceStencil_ctor(void *);
struct BSImagespaceShaderVLSSliceScatterRay : ScreenShader<0x248> {};
BSImagespaceShaderVLSSliceScatterRay *BSImagespaceShaderVLSSliceScatterRay_ctor(void *);
struct BSImagespaceShaderVLSSliceScatterInterp : ScreenShader<0x240> {};
BSImagespaceShaderVLSSliceScatterInterp *BSImagespaceShaderVLSSliceScatterInterp_ctor(void *);
struct BSImagespaceShaderVLSScatterAccum : ScreenShader<0x248> {};
BSImagespaceShaderVLSScatterAccum *BSImagespaceShaderVLSScatterAccum_ctor(void *);
struct BSImagespaceShaderSAOCameraZ : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZ *BSImagespaceShaderSAOCameraZ_ctor(void *);
struct BSImagespaceShaderSAOMinify : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinify *BSImagespaceShaderSAOMinify_ctor(void *);
struct BSImagespaceShaderSAORawAO : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAO *BSImagespaceShaderSAORawAO_ctor(void *);
struct BSImagespaceShaderSAOBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurH *BSImagespaceShaderSAOBlurH_ctor(void *);
struct BSImagespaceShaderSAOBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurV *BSImagespaceShaderSAOBlurV_ctor(void *);
struct BSImagespaceShaderSAORawAOEditor : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOEditor *BSImagespaceShaderSAORawAOEditor_ctor(void *);
struct BSImagespaceShaderSAOCameraZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraZCS *BSImagespaceShaderSAOCameraZCS_ctor(void *);
struct BSImagespaceShaderSAOMinifyCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMinifyCS *BSImagespaceShaderSAOMinifyCS_ctor(void *);
struct BSImagespaceShaderSAOCameraAndMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOCameraAndMipsZCS *BSImagespaceShaderSAOCameraAndMipsZCS_ctor(void *);
struct BSImagespaceShaderSAOMipsZCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOMipsZCS *BSImagespaceShaderSAOMipsZCS_ctor(void *);
struct BSImagespaceShaderSAORawAOCS : ScreenShader<0x240> {};
BSImagespaceShaderSAORawAOCS *BSImagespaceShaderSAORawAOCS_ctor(void *);
struct BSImagespaceShaderSAOBlurHCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurHCS *BSImagespaceShaderSAOBlurHCS_ctor(void *);
struct BSImagespaceShaderSAOBlurVCS : ScreenShader<0x240> {};
BSImagespaceShaderSAOBlurVCS *BSImagespaceShaderSAOBlurVCS_ctor(void *);
struct BSImagespaceShaderMotionBlur : ScreenShader<0x240> {};
BSImagespaceShaderMotionBlur *BSImagespaceShaderMotionBlur_ctor(void *);
struct BSImagespaceShaderTemporalAA : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAA *BSImagespaceShaderTemporalAA_ctor(void *);
struct BSImagespaceShaderTemporalAAPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPipboy *BSImagespaceShaderTemporalAAPipboy_ctor(void *);
struct BSImagespaceShaderTemporalAAPowerArmorPipboy : ScreenShader<0x240> {};
BSImagespaceShaderTemporalAAPowerArmorPipboy *BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor(void *);
struct BSImagespaceShaderGammaCorrect : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrect *BSImagespaceShaderGammaCorrect_ctor(void *);
struct BSImagespaceShaderGammaLinearize : ScreenShader<0x240> {};
BSImagespaceShaderGammaLinearize *BSImagespaceShaderGammaLinearize_ctor(void *);
struct BSImagespaceShaderGammaCorrectResize : ScreenShader<0x240> {};
BSImagespaceShaderGammaCorrectResize *BSImagespaceShaderGammaCorrectResize_ctor(void *);
struct BSImagespaceShaderSunbeams : ScreenShader<0x240> {};
BSImagespaceShaderSunbeams *BSImagespaceShaderSunbeams_ctor(void *);
struct BSImagespaceShaderSSLRRaytracing : ScreenShader<0x240> {};
BSImagespaceShaderSSLRRaytracing *BSImagespaceShaderSSLRRaytracing_ctor(void *);
struct BSImagespaceShaderSSLRBlurH : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurH *BSImagespaceShaderSSLRBlurH_ctor(void *);
struct BSImagespaceShaderSSLRBlurV : ScreenShader<0x240> {};
BSImagespaceShaderSSLRBlurV *BSImagespaceShaderSSLRBlurV_ctor(void *);
struct BSImagespaceShaderSSLRPrepass : ScreenShader<0x240> {};
BSImagespaceShaderSSLRPrepass *BSImagespaceShaderSSLRPrepass_ctor(void *);
struct BSImagespaceShaderDepthOfFieldFogged : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldFogged *BSImagespaceShaderDepthOfFieldFogged_ctor(void *);
struct BSImagespaceShaderDepthOfFieldSplitScreen : ScreenShader<0x240> {};
BSImagespaceShaderDepthOfFieldSplitScreen *BSImagespaceShaderDepthOfFieldSplitScreen_ctor(void *);
struct BSImagespaceShaderDistantBlurFogged : ScreenShader<0x240> {};
BSImagespaceShaderDistantBlurFogged *BSImagespaceShaderDistantBlurFogged_ctor(void *);
struct BSImagespaceShaderLensFlare : ScreenShader<0x350> {};
BSImagespaceShaderLensFlare *BSImagespaceShaderLensFlare_ctor(void *);
struct BSImagespaceShaderRainSplash : ScreenShader<0x240> {};
BSImagespaceShaderRainSplash *BSImagespaceShaderRainSplash_ctor(void *);
struct BSImagespaceShaderRainSplashUpdate : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashUpdate *BSImagespaceShaderRainSplashUpdate_ctor(void *);
struct BSImagespaceShaderRainSplashDraw : ScreenShader<0x240> {};
BSImagespaceShaderRainSplashDraw *BSImagespaceShaderRainSplashDraw_ctor(void *);
struct BSImagespaceShaderLensFlareVisibility : ScreenShader<0x240> {};
BSImagespaceShaderLensFlareVisibility *BSImagespaceShaderLensFlareVisibility_ctor(void *);
struct BSImagespaceShaderUpsampleDynamicResolution : ScreenShader<0x240> {};
BSImagespaceShaderUpsampleDynamicResolution *BSImagespaceShaderUpsampleDynamicResolution_ctor(void *);
struct BSImagespaceShaderBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY3_270CS *BSImagespaceShaderBlurY3_270CS_ctor(void *);
struct BSImagespaceShaderBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY5_270CS *BSImagespaceShaderBlurY5_270CS_ctor(void *);
struct BSImagespaceShaderBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY7_270CS *BSImagespaceShaderBlurY7_270CS_ctor(void *);
struct BSImagespaceShaderBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY9_270CS *BSImagespaceShaderBlurY9_270CS_ctor(void *);
struct BSImagespaceShaderBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY11_270CS *BSImagespaceShaderBlurY11_270CS_ctor(void *);
struct BSImagespaceShaderBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY13_270CS *BSImagespaceShaderBlurY13_270CS_ctor(void *);
struct BSImagespaceShaderBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurY15_270CS *BSImagespaceShaderBlurY15_270CS_ctor(void *);
struct BSImagespaceShaderBlurX3_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX3_480CS *BSImagespaceShaderBlurX3_480CS_ctor(void *);
struct BSImagespaceShaderBlurX5_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX5_480CS *BSImagespaceShaderBlurX5_480CS_ctor(void *);
struct BSImagespaceShaderBlurX7_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX7_480CS *BSImagespaceShaderBlurX7_480CS_ctor(void *);
struct BSImagespaceShaderBlurX9_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX9_480CS *BSImagespaceShaderBlurX9_480CS_ctor(void *);
struct BSImagespaceShaderBlurX11_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX11_480CS *BSImagespaceShaderBlurX11_480CS_ctor(void *);
struct BSImagespaceShaderBlurX13_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX13_480CS *BSImagespaceShaderBlurX13_480CS_ctor(void *);
struct BSImagespaceShaderBlurX15_480CS : ScreenShader<0x240> {};
BSImagespaceShaderBlurX15_480CS *BSImagespaceShaderBlurX15_480CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY3_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY3_270CS *BSImagespaceShaderBrightPassBlurY3_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY5_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY5_270CS *BSImagespaceShaderBrightPassBlurY5_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY7_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY7_270CS *BSImagespaceShaderBrightPassBlurY7_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY9_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY9_270CS *BSImagespaceShaderBrightPassBlurY9_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY11_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY11_270CS *BSImagespaceShaderBrightPassBlurY11_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY13_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY13_270CS *BSImagespaceShaderBrightPassBlurY13_270CS_ctor(void *);
struct BSImagespaceShaderBrightPassBlurY15_270CS : ScreenShader<0x240> {};
BSImagespaceShaderBrightPassBlurY15_270CS *BSImagespaceShaderBrightPassBlurY15_270CS_ctor(void *);

void ImageSpaceManager_InitEffects(ImageSpaceManager *manager) {
    AllocationContext context(31);
    manager->Set(5, Create(ImageSpaceEffectRefraction_ctor));
    manager->Set(11, Create(ImageSpaceEffectGetHit_ctor));
    manager->Set(15, Create(BSImagespaceShaderGammaCorrectLUT_ctor));
    manager->Set(17, Create(BSImagespaceShaderFXAA_ctor));
    manager->Set(3, Create(ImageSpaceEffectHDR_ctor));
    manager->Set(4, Create(ImageSpaceEffectHDRCS_ctor));
    manager->Set(6, Create(ImageSpaceEffectDepthOfField_ctor));
    manager->Set(7, Create(ImageSpaceEffectDepthOfFieldSplitScreen_ctor));
    manager->Set(20, Create(ImageSpaceEffectBokehDepthOfField_ctor));
    manager->Set(9, Create(ImageSpaceEffectFullScreenBlur_ctor));
    manager->Set(8, Create(ImageSpaceEffectRadialBlur_ctor));
    manager->Set(22, Create(ImageSpaceEffectMap_ctor));
    manager->Set(61, Create(ImageSpaceEffectWaterDisplacement_ctor));
    manager->Set(62, Create(ImageSpaceEffectNoise_ctor));
    manager->Set(66, Create(ImageSpaceEffectPipboyScreen_ctor));
    manager->Set(67, Create(ImageSpaceEffectHUDGlass_ctor));
    manager->Set(12, Create(ImageSpaceEffectVatsTarget_ctor));
    manager->Set(68, Create(ImageSpaceEffectModMenu_ctor));
    manager->Set(69, Create(ImageSpaceEffectAmbientOcclusion_ctor));
    manager->Set(70, Create(ImageSpaceEffectScalableAmbientObscurance_ctor));
    manager->Set(71, Create(ImageSpaceEffectScalableAmbientObscuranceCS_ctor));
    ImageSpaceEffectScalableAmbientObscuranceCS_Init();
    manager->Set(10, Create(ImageSpaceEffectMotionBlur_ctor));
    manager->Set(2, Create(ImageSpaceEffectSunbeams_ctor));
    manager->Set(13, Create(ImageSpaceEffectFullScreenColor_ctor));
    manager->Set(18, Create(ImageSpaceEffectTemporalAA_ctor));
    manager->Set(21, Create(ImageSpaceEffectUpsampleDynamicResolution_ctor));
    manager->Set(63, Create(ImageSpaceEffectRainSplash_ctor));
    manager->Set(64, Create(ImageSpaceEffectVLSLight_ctor));
    manager->Set(65, Create(ImageSpaceEffectVLS_ctor));
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        manager->Set(23 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        manager->Set(37 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetScaleMode(false);
        manager->Set(30 + i, blur);
    }
    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(false);
        blur->SetComputeMode(true);
        manager->Set(47 + i, blur);
        blur = Create(ImageSpaceEffectBlur_ctor);
        blur->SetRadius(i + 1);
        blur->SetHorizontal(true);
        blur->SetComputeMode(true);
        manager->Set(54 + i, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(320);
        blur->SetHeight(180);
        manager->Set(44, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(480);
        blur->SetHeight(270);
        manager->Set(45, blur);
    }
    {
        ImageSpaceEffectBlurCS *blur = Create(ImageSpaceEffectBlurCS_ctor);
        blur->SetRadius(7);
        blur->SetHorizontal(true);
        blur->SetWidth(1024);
        blur->SetHeight(1024);
        manager->Set(46, blur);
    }
    manager->Set(72, Create(BSImagespaceShaderCopy_ctor));
    manager->Set(73, Create(BSImagespaceShaderCopyScaleBias_ctor));
    manager->Set(74, Create(BSImagespaceShaderCopyVisAlpha_ctor));
    manager->Set(80, Create(BSImagespaceShaderRefraction_ctor));
    manager->Set(81, Create(BSImagespaceShaderDoubleVision_ctor));
    manager->Set(82, Create(BSImagespaceShaderTextureMask_ctor));
    manager->Set(86, Create(BSImagespaceShaderDepthOfField_ctor));
    manager->Set(89, Create(BSImagespaceShaderBokehDepthOfFieldPass1_ctor));
    manager->Set(90, Create(BSImagespaceShaderBokehDepthOfFieldPass2_ctor));
    manager->Set(91, Create(BSImagespaceShaderBokehDepthOfFieldPass3_ctor));
    manager->Set(92, Create(BSImagespaceShaderBokehDepthOfFieldPass4_ctor));
    manager->Set(93, Create(BSImagespaceShaderBokehDepthOfFieldPass4Fogged_ctor));
    manager->Set(94, Create(BSImagespaceShaderDistantBlur_ctor));
    manager->Set(205, Create(BSImagespaceShaderFullScreenColor_ctor));
    manager->Set(83, Create(BSImagespaceShaderMap_ctor));
    manager->Set(96, Create(BSImagespaceShaderRadialBlur_ctor));
    manager->Set(97, Create(BSImagespaceShaderRadialBlurMedium_ctor));
    manager->Set(98, Create(BSImagespaceShaderRadialBlurHigh_ctor));
    manager->Set(75, Create(BSImagespaceShaderGreyScale_ctor));
    manager->Set(76, Create(BSImagespaceShaderDownsampleDepth_ctor));
    manager->Set(77, Create(BSImagespaceShaderCopyStencil_ctor));
    manager->Set(78, Create(BSImagespaceShaderCopyWaterMask_ctor));
    manager->Set(79, Create(BSImagespaceShaderCopyShadowMapToArray_ctor));
    manager->Set(99, Create(BSImagespaceShaderHDRTonemapBlendCinematic_ctor));
    manager->Set(100, Create(BSImagespaceShaderHDRTonemapBlendCinematicFade_ctor));
    manager->Set(101, Create(BSImagespaceShaderHDRDownSample16_ctor));
    manager->Set(102, Create(BSImagespaceShaderHDRDownSample4_ctor));
    manager->Set(103, Create(BSImagespaceShaderHDRDownSample16Lum_ctor));
    manager->Set(104, Create(BSImagespaceShaderHDRDownSample4RGB2Lum_ctor));
    manager->Set(106, Create(BSImagespaceShaderHDRDownSample4LightAdapt_ctor));
    manager->Set(105, Create(BSImagespaceShaderHDRDownSample4LumClamp_ctor));
    manager->Set(108, Create(BSImagespaceShaderHDRDownSample16LightAdapt_ctor));
    manager->Set(107, Create(BSImagespaceShaderHDRDownSample16LumClamp_ctor));
    manager->Set(109, Create(BSImagespaceShaderHDRDownSample4CS_ctor));
    manager->Set(110, Create(BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor));
    manager->Set(111, Create(BSImagespaceShaderHDRDownSample4LumCS_ctor));
    manager->Set(112, Create(BSImagespaceShaderHDRDownSample16LumCS_ctor));
    manager->Set(113, Create(BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor));
    manager->Set(114, Create(BSImagespaceShaderBlur3_ctor));
    manager->Set(115, Create(BSImagespaceShaderBlur5_ctor));
    manager->Set(116, Create(BSImagespaceShaderBlur7_ctor));
    manager->Set(117, Create(BSImagespaceShaderBlur9_ctor));
    manager->Set(118, Create(BSImagespaceShaderBlur11_ctor));
    manager->Set(119, Create(BSImagespaceShaderBlur13_ctor));
    manager->Set(120, Create(BSImagespaceShaderBlur15_ctor));
    ImageSpaceManager_AddEffect(manager, 121, Create(BSImagespaceShaderHDRBlurX15_320CS_ctor));
    ImageSpaceManager_AddEffect(manager, 122, Create(BSImagespaceShaderHDRBlurX15_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 123, Create(BSImagespaceShaderHDRBlurX15_1024CS_ctor));
    ImageSpaceManager_AddEffect(manager, 124, Create(BSImagespaceShaderNonHDRBlur3_ctor));
    ImageSpaceManager_AddEffect(manager, 125, Create(BSImagespaceShaderNonHDRBlur5_ctor));
    ImageSpaceManager_AddEffect(manager, 126, Create(BSImagespaceShaderNonHDRBlur7_ctor));
    ImageSpaceManager_AddEffect(manager, 127, Create(BSImagespaceShaderNonHDRBlur9_ctor));
    ImageSpaceManager_AddEffect(manager, 128, Create(BSImagespaceShaderNonHDRBlur11_ctor));
    ImageSpaceManager_AddEffect(manager, 129, Create(BSImagespaceShaderNonHDRBlur13_ctor));
    ImageSpaceManager_AddEffect(manager, 130, Create(BSImagespaceShaderNonHDRBlur15_ctor));
    ImageSpaceManager_AddEffect(manager, 131, Create(BSImagespaceShaderBrightPassBlur3_ctor));
    ImageSpaceManager_AddEffect(manager, 132, Create(BSImagespaceShaderBrightPassBlur5_ctor));
    ImageSpaceManager_AddEffect(manager, 133, Create(BSImagespaceShaderBrightPassBlur7_ctor));
    ImageSpaceManager_AddEffect(manager, 134, Create(BSImagespaceShaderBrightPassBlur9_ctor));
    ImageSpaceManager_AddEffect(manager, 135, Create(BSImagespaceShaderBrightPassBlur11_ctor));
    ImageSpaceManager_AddEffect(manager, 136, Create(BSImagespaceShaderBrightPassBlur13_ctor));
    ImageSpaceManager_AddEffect(manager, 137, Create(BSImagespaceShaderBrightPassBlur15_ctor));
    ImageSpaceManager_AddEffect(manager, 138, Create(BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor));
    ImageSpaceManager_AddEffect(manager, 139, Create(BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 140, Create(BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor));
    ImageSpaceManager_AddEffect(manager, 141, Create(BSImagespaceShaderWaterDisplacementClearSimulation_ctor));
    ImageSpaceManager_AddEffect(manager, 142, Create(BSImagespaceShaderWaterDisplacementTexOffset_ctor));
    ImageSpaceManager_AddEffect(manager, 143, Create(BSImagespaceShaderWaterDisplacementWadingRipple_ctor));
    ImageSpaceManager_AddEffect(manager, 144, Create(BSImagespaceShaderWaterDisplacementRainRipple_ctor));
    ImageSpaceManager_AddEffect(manager, 145, Create(BSImagespaceShaderWaterWadingHeightmap_ctor));
    ImageSpaceManager_AddEffect(manager, 146, Create(BSImagespaceShaderWaterRainHeightmap_ctor));
    ImageSpaceManager_AddEffect(manager, 147, Create(BSImagespaceShaderWaterBlendHeightmaps_ctor));
    ImageSpaceManager_AddEffect(manager, 148, Create(BSImagespaceShaderWaterSmoothHeightmap_ctor));
    ImageSpaceManager_AddEffect(manager, 149, Create(BSImagespaceShaderWaterDisplacementNormals_ctor));
    ImageSpaceManager_AddEffect(manager, 150, Create(BSImagespaceShaderNoiseScrollAndBlend_ctor));
    ImageSpaceManager_AddEffect(manager, 151, Create(BSImagespaceShaderNoiseNormalmap_ctor));
    ImageSpaceManager_AddEffect(manager, 152, Create(BSImagespaceShaderLocalMap_ctor));
    ImageSpaceManager_AddEffect(manager, 153, Create(BSImagespaceShaderLocalMapCompanion_ctor));
    ImageSpaceManager_AddEffect(manager, 154, Create(BSImagespaceShaderAlphaBlend_ctor));
    ImageSpaceManager_AddEffect(manager, 155, Create(BSImagespaceShaderPipboyScreen_ctor));
    ImageSpaceManager_AddEffect(manager, 156, Create(BSImagespaceShaderHUDGlass_ctor));
    ImageSpaceManager_AddEffect(manager, 157, Create(BSImagespaceShaderHUDGlassDropShadow_ctor));
    ImageSpaceManager_AddEffect(manager, 158, Create(BSImagespaceShaderHUDGlassBlurY_ctor));
    ImageSpaceManager_AddEffect(manager, 159, Create(BSImagespaceShaderHUDGlassBlurX_ctor));
    ImageSpaceManager_AddEffect(manager, 160, Create(BSImagespaceShaderHUDGlassMarkers_ctor));
    ImageSpaceManager_AddEffect(manager, 206, Create(BSImagespaceShaderHUDGlassClear_ctor));
    ImageSpaceManager_AddEffect(manager, 207, Create(BSImagespaceShaderHUDGlassCopy_ctor));
    ImageSpaceManager_AddEffect(manager, 161, Create(BSImagespaceShaderVatsTargetDebug_ctor));
    ImageSpaceManager_AddEffect(manager, 162, Create(BSImagespaceShaderVatsTarget_ctor));
    ImageSpaceManager_AddEffect(manager, 163, Create(BSImagespaceShaderModMenuEffect_ctor));
    ImageSpaceManager_AddEffect(manager, 164, Create(BSImagespaceShaderModMenuGlowComposite_ctor));
    ImageSpaceManager_AddEffect(manager, 165, Create(BSImagespaceShaderAmbientOcclusion_ctor));
    ImageSpaceManager_AddEffect(manager, 166, Create(BSImagespaceShaderAmbientOcclusionBlur_ctor));
    ImageSpaceManager_AddEffect(manager, 167, Create(BSImagespaceShaderVLSSpotLight_ctor));
    ImageSpaceManager_AddEffect(manager, 168, Create(BSImagespaceShaderVLSApplication_ctor));
    ImageSpaceManager_AddEffect(manager, 169, Create(BSImagespaceShaderVLSComposite_ctor));
    ImageSpaceManager_AddEffect(manager, 170, Create(BSImagespaceShaderVLSSliceCoord_ctor));
    ImageSpaceManager_AddEffect(manager, 171, Create(BSImagespaceShaderVLSSliceInterp_ctor));
    ImageSpaceManager_AddEffect(manager, 172, Create(BSImagespaceShaderVLSSliceStencil_ctor));
    ImageSpaceManager_AddEffect(manager, 173, Create(BSImagespaceShaderVLSSliceScatterRay_ctor));
    ImageSpaceManager_AddEffect(manager, 174, Create(BSImagespaceShaderVLSSliceScatterInterp_ctor));
    ImageSpaceManager_AddEffect(manager, 175, Create(BSImagespaceShaderVLSScatterAccum_ctor));
    ImageSpaceManager_AddEffect(manager, 176, Create(BSImagespaceShaderSAOCameraZ_ctor));
    ImageSpaceManager_AddEffect(manager, 177, Create(BSImagespaceShaderSAOMinify_ctor));
    ImageSpaceManager_AddEffect(manager, 178, Create(BSImagespaceShaderSAORawAO_ctor));
    ImageSpaceManager_AddEffect(manager, 179, Create(BSImagespaceShaderSAOBlurH_ctor));
    ImageSpaceManager_AddEffect(manager, 180, Create(BSImagespaceShaderSAOBlurV_ctor));
    ImageSpaceManager_AddEffect(manager, 181, Create(BSImagespaceShaderSAORawAOEditor_ctor));
    ImageSpaceManager_AddEffect(manager, 182, Create(BSImagespaceShaderSAOCameraZCS_ctor));
    ImageSpaceManager_AddEffect(manager, 183, Create(BSImagespaceShaderSAOMinifyCS_ctor));
    ImageSpaceManager_AddEffect(manager, 184, Create(BSImagespaceShaderSAOCameraAndMipsZCS_ctor));
    ImageSpaceManager_AddEffect(manager, 185, Create(BSImagespaceShaderSAOMipsZCS_ctor));
    ImageSpaceManager_AddEffect(manager, 186, Create(BSImagespaceShaderSAORawAOCS_ctor));
    ImageSpaceManager_AddEffect(manager, 187, Create(BSImagespaceShaderSAOBlurHCS_ctor));
    ImageSpaceManager_AddEffect(manager, 188, Create(BSImagespaceShaderSAOBlurVCS_ctor));
    ImageSpaceManager_AddEffect(manager, 189, Create(BSImagespaceShaderMotionBlur_ctor));
    ImageSpaceManager_AddEffect(manager, 190, Create(BSImagespaceShaderTemporalAA_ctor));
    ImageSpaceManager_AddEffect(manager, 191, Create(BSImagespaceShaderTemporalAAPipboy_ctor));
    ImageSpaceManager_AddEffect(manager, 192, Create(BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor));
    ImageSpaceManager_AddEffect(manager, 14, Create(BSImagespaceShaderGammaCorrect_ctor));
    ImageSpaceManager_AddEffect(manager, 193, Create(BSImagespaceShaderGammaLinearize_ctor));
    ImageSpaceManager_AddEffect(manager, 16, Create(BSImagespaceShaderGammaCorrectResize_ctor));
    ImageSpaceManager_AddEffect(manager, 194, Create(BSImagespaceShaderSunbeams_ctor));
    ImageSpaceManager_AddEffect(manager, 196, Create(BSImagespaceShaderSSLRRaytracing_ctor));
    ImageSpaceManager_AddEffect(manager, 197, Create(BSImagespaceShaderSSLRBlurH_ctor));
    ImageSpaceManager_AddEffect(manager, 198, Create(BSImagespaceShaderSSLRBlurV_ctor));
    ImageSpaceManager_AddEffect(manager, 195, Create(BSImagespaceShaderSSLRPrepass_ctor));
    ImageSpaceManager_AddEffect(manager, 87, Create(BSImagespaceShaderDepthOfFieldFogged_ctor));
    ImageSpaceManager_AddEffect(manager, 88, Create(BSImagespaceShaderDepthOfFieldSplitScreen_ctor));
    ImageSpaceManager_AddEffect(manager, 95, Create(BSImagespaceShaderDistantBlurFogged_ctor));
    ImageSpaceManager_AddEffect(manager, 199, Create(BSImagespaceShaderLensFlare_ctor));
    ImageSpaceManager_AddEffect(manager, 200, Create(BSImagespaceShaderRainSplash_ctor));
    ImageSpaceManager_AddEffect(manager, 201, Create(BSImagespaceShaderRainSplashUpdate_ctor));
    ImageSpaceManager_AddEffect(manager, 202, Create(BSImagespaceShaderRainSplashDraw_ctor));
    ImageSpaceManager_AddEffect(manager, 203, Create(BSImagespaceShaderLensFlareVisibility_ctor));
    ImageSpaceManager_AddEffect(manager, 204, Create(BSImagespaceShaderUpsampleDynamicResolution_ctor));
    ImageSpaceManager_AddEffect(manager, 208, Create(BSImagespaceShaderBlurY3_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 209, Create(BSImagespaceShaderBlurY5_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 210, Create(BSImagespaceShaderBlurY7_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 211, Create(BSImagespaceShaderBlurY9_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 212, Create(BSImagespaceShaderBlurY11_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 213, Create(BSImagespaceShaderBlurY13_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 214, Create(BSImagespaceShaderBlurY15_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 216, Create(BSImagespaceShaderBlurX3_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 217, Create(BSImagespaceShaderBlurX5_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 218, Create(BSImagespaceShaderBlurX7_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 219, Create(BSImagespaceShaderBlurX9_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 220, Create(BSImagespaceShaderBlurX11_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 221, Create(BSImagespaceShaderBlurX13_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 222, Create(BSImagespaceShaderBlurX15_480CS_ctor));
    ImageSpaceManager_AddEffect(manager, 224, Create(BSImagespaceShaderBrightPassBlurY3_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 225, Create(BSImagespaceShaderBrightPassBlurY5_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 226, Create(BSImagespaceShaderBrightPassBlurY7_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 227, Create(BSImagespaceShaderBrightPassBlurY9_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 228, Create(BSImagespaceShaderBrightPassBlurY11_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 229, Create(BSImagespaceShaderBrightPassBlurY13_270CS_ctor));
    ImageSpaceManager_AddEffect(manager, 230, Create(BSImagespaceShaderBrightPassBlurY15_270CS_ctor));
    context.Leave();
}
}   // namespace f4m_1427db4d0

// @f4 0x1427fd000
// BSImagespaceShaderFXAA::~BSImagespaceShaderFXAA
namespace f4m_1427fd010 {
// BSImagespaceShaderFXAA_dtor: runs ImageSpaceShaderParam_dtor on its part at +0x240, then BSImagespaceShader_dtor on itself.
// src: reasoned (name unknown)
struct Inner_1427fd010 {
    uint64_t unk00;  // 00

    void ImageSpaceShaderParam_dtor();
};

struct Object_1427fd010 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    Inner_1427fd010 part;  // 240

    void BSImagespaceShader_dtor();
    void BSImagespaceShaderFXAA_dtor();
};

void Object_1427fd010::BSImagespaceShaderFXAA_dtor()
{
    part.ImageSpaceShaderParam_dtor();
    BSImagespaceShader_dtor();
}
}   // namespace f4m_1427fd010

// @f4 0x1427fddb0
// NiTArray<ImageSpaceEffect *,NiTMallocInterface<ImageSpaceEffect *> >::`scalar deleting destructor'
namespace f4m_1427fddc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143086cb0[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_143086cb0;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427fddc0

// @f4 0x1427fde20
// NiTPrimitiveArray<ImageSpaceEffect *>::`scalar deleting destructor'
namespace f4m_1427fde30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143086cb0[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTPrimitiveArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_143086cb0;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427fde30

// @f4 0x1427fde90
// BSImagespaceShaderAlphaBlend::`scalar deleting destructor'
namespace f4m_1427fdea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderAlphaBlend_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fdea0

// @f4 0x1427fdef0
// BSImagespaceShaderAmbientOcclusion::`scalar deleting destructor'
namespace f4m_1427fdf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderAmbientOcclusion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fdf00

// @f4 0x1427fdf50
// BSImagespaceShaderAmbientOcclusionBlur::`scalar deleting destructor'
namespace f4m_1427fdf60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void BSImagespaceShader_dtor(void* object);

// src: reasoned name (scalar deleting destructor: destroys the object and frees it to the heap when bit 0 is set)
void* ScalarDeletingDestructor_1428c8290(void* object, unsigned int flags)
{
    BSImagespaceShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1427fdf60

// @f4 0x1427fdfb0
// BSImagespaceShaderBlur11::`scalar deleting destructor'
namespace f4m_1427fdfc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur11_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fdfc0

// @f4 0x1427fe010
// BSImagespaceShaderBlur13::`scalar deleting destructor'
namespace f4m_1427fe020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur13_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe020

// @f4 0x1427fe070
// BSImagespaceShaderBlur15::`scalar deleting destructor'
namespace f4m_1427fe080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur15_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe080

// @f4 0x1427fe0d0
// BSImagespaceShaderBlur3::`scalar deleting destructor'
namespace f4m_1427fe0e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe0e0

// @f4 0x1427fe130
// BSImagespaceShaderBlur5::`scalar deleting destructor'
namespace f4m_1427fe140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur5_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe140

// @f4 0x1427fe190
// BSImagespaceShaderBlur7::`scalar deleting destructor'
namespace f4m_1427fe1a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur7_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe1a0

// @f4 0x1427fe1f0
// BSImagespaceShaderBlur9::`scalar deleting destructor'
namespace f4m_1427fe200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBlur9_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe200

// @f4 0x1427fe250
// BSImagespaceShaderBlurX11_480CS::`scalar deleting destructor'
namespace f4m_1427fe260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX11_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe260

// @f4 0x1427fe2b0
// BSImagespaceShaderBlurX13_480CS::`scalar deleting destructor'
namespace f4m_1427fe2c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX13_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe2c0

// @f4 0x1427fe310
// BSImagespaceShaderBlurX15_480CS::`scalar deleting destructor'
namespace f4m_1427fe320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX15_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe320

// @f4 0x1427fe370
// BSImagespaceShaderBlurX3_480CS::`scalar deleting destructor'
namespace f4m_1427fe380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX3_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe380

// @f4 0x1427fe3d0
// BSImagespaceShaderBlurX5_480CS::`scalar deleting destructor'
namespace f4m_1427fe3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX5_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe3e0

// @f4 0x1427fe430
// BSImagespaceShaderBlurX7_480CS::`scalar deleting destructor'
namespace f4m_1427fe440 {
class BSImagespaceShaderBlurX7_480CS;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSImagespaceComputeShader_dtor(BSImagespaceShaderBlurX7_480CS* shader);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSImagespaceShaderBlurX7_480CS* BSImagespaceShaderBlurX7_480CS_scalar_deleting_destructor(BSImagespaceShaderBlurX7_480CS* shader, uint32_t flags)
{
    BSImagespaceComputeShader_dtor(shader);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, shader, false);
    }
    return shader;
}
}   // namespace f4m_1427fe440

// @f4 0x1427fe490
// BSImagespaceShaderBlurX9_480CS::`scalar deleting destructor'
namespace f4m_1427fe4a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurX9_480CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe4a0

// @f4 0x1427fe4f0
// BSImagespaceShaderBlurY11_270CS::`scalar deleting destructor'
namespace f4m_1427fe500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY11_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe500

// @f4 0x1427fe550
// BSImagespaceShaderBlurY13_270CS::`scalar deleting destructor'
namespace f4m_1427fe560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY13_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe560

// @f4 0x1427fe5b0
// BSImagespaceShaderBlurY15_270CS::`scalar deleting destructor'
namespace f4m_1427fe5c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY15_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe5c0

// @f4 0x1427fe610
// BSImagespaceShaderBlurY3_270CS::`scalar deleting destructor'
namespace f4m_1427fe620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY3_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe620

// @f4 0x1427fe670
// BSImagespaceShaderBlurY5_270CS::`scalar deleting destructor'
namespace f4m_1427fe680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY5_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe680

// @f4 0x1427fe6d0
// BSImagespaceShaderBlurY7_270CS::`scalar deleting destructor'
namespace f4m_1427fe6e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY7_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe6e0

// @f4 0x1427fe730
// BSImagespaceShaderBlurY9_270CS::`scalar deleting destructor'
namespace f4m_1427fe740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBlurY9_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe740

// @f4 0x1427fe790
// BSImagespaceShaderBokehDepthOfFieldPass1::`scalar deleting destructor'
namespace f4m_1427fe7a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe7a0

// @f4 0x1427fe7f0
// BSImagespaceShaderBokehDepthOfFieldPass2::`scalar deleting destructor'
namespace f4m_1427fe800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe800

// @f4 0x1427fe850
// BSImagespaceShaderBokehDepthOfFieldPass3::`scalar deleting destructor'
namespace f4m_1427fe860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe860

// @f4 0x1427fe8b0
// BSImagespaceShaderBokehDepthOfFieldPass4::`scalar deleting destructor'
namespace f4m_1427fe8c0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

extern "C" {
void BSImagespaceShader_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, uint32_t* state);
void MemoryManager_Deallocate(void* a, void* ptr, bool aligned);
}

// Scalar deleting destructor of BSImagespaceShaderBokehDepthOfFieldPass4.
// src: RTTI owner; reasoned from the destructor call and the flags&1 delete.
void* BSImagespaceShaderBokehDepthOfFieldPass4_ScalarDeletingDestructor(void* self, uint32_t flags)
{
    BSImagespaceShader_dtor(self);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427fe8c0

// @f4 0x1427fe910
// BSImagespaceShaderBokehDepthOfFieldPass4Fogged::`scalar deleting destructor'
namespace f4m_1427fe920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBokehDepthOfFieldPass4Fogged_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe920

// @f4 0x1427fe970
// BSImagespaceShaderBrightPassBlur11::`scalar deleting destructor'
namespace f4m_1427fe980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur11_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe980

// @f4 0x1427fe9d0
// BSImagespaceShaderBrightPassBlur13::`scalar deleting destructor'
namespace f4m_1427fe9e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur13_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fe9e0

// @f4 0x1427fea30
// BSImagespaceShaderBrightPassBlur15::`scalar deleting destructor'
namespace f4m_1427fea40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur15_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fea40

// @f4 0x1427fea90
// BSImagespaceShaderBrightPassBlur3::`scalar deleting destructor'
namespace f4m_1427feaa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427feaa0

// @f4 0x1427feaf0
// BSImagespaceShaderBrightPassBlur5::`scalar deleting destructor'
namespace f4m_1427feb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur5_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427feb00

// @f4 0x1427feb50
// BSImagespaceShaderBrightPassBlur7::`scalar deleting destructor'
namespace f4m_1427feb60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BSImagespaceShaderBrightPassBlur7
{
public:
    BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7_scalar_deleting_destructor(uint32_t flags);
};

void BSImagespaceShader_dtor(BSImagespaceShaderBrightPassBlur7* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7::BSImagespaceShaderBrightPassBlur7_scalar_deleting_destructor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1427feb60

// @f4 0x1427febb0
// BSImagespaceShaderBrightPassBlur9::`scalar deleting destructor'
namespace f4m_1427febc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlur9_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427febc0

// @f4 0x1427fec10
// BSImagespaceShaderBrightPassBlurY11_270CS::`scalar deleting destructor'
namespace f4m_1427fec20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY11_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fec20

// @f4 0x1427fec70
// BSImagespaceShaderBrightPassBlurY13_270CS::`scalar deleting destructor'
namespace f4m_1427fec80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY13_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fec80

// @f4 0x1427fecd0
// BSImagespaceShaderBrightPassBlurY15_270CS::`scalar deleting destructor'
namespace f4m_1427fece0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY15_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fece0

// @f4 0x1427fed30
// BSImagespaceShaderBrightPassBlurY3_270CS::`scalar deleting destructor'
namespace f4m_1427fed40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY3_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fed40

// @f4 0x1427fed90
// BSImagespaceShaderBrightPassBlurY5_270CS::`scalar deleting destructor'
namespace f4m_1427feda0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY5_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427feda0

// @f4 0x1427fedf0
// BSImagespaceShaderBrightPassBlurY7_270CS::`scalar deleting destructor'
namespace f4m_1427fee00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY7_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fee00

// @f4 0x1427fee50
// BSImagespaceShaderBrightPassBlurY9_270CS::`scalar deleting destructor'
namespace f4m_1427fee60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassBlurY9_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fee60

// @f4 0x1427feeb0
// BSImagespaceShaderBrightPassHDRBlurY15_1024CS::`scalar deleting destructor'
namespace f4m_1427feec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427feec0

// @f4 0x1427fef10
// BSImagespaceShaderBrightPassHDRBlurY15_180CS::`scalar deleting destructor'
namespace f4m_1427fef20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_180CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fef20

// @f4 0x1427fef70
// BSImagespaceShaderBrightPassHDRBlurY15_270CS::`scalar deleting destructor'
namespace f4m_1427fef80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderBrightPassHDRBlurY15_270CS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fef80

// @f4 0x1427fefd0
// BSImagespaceShaderCopy::`scalar deleting destructor'
namespace f4m_1427fefe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderCopy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427fefe0

// @f4 0x142800000
// BSImagespaceShaderHUDGlassDropShadow::`scalar deleting destructor'
namespace f4m_142800010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassDropShadow_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800010

// @f4 0x142800060
// BSImagespaceShaderHUDGlassMarkers::`scalar deleting destructor'
namespace f4m_142800070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderHUDGlassMarkers_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800070

// @f4 0x1428000c0
// BSImagespaceShaderLocalMap::`scalar deleting destructor'
namespace f4m_1428000d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[1];

void BSImagespaceShader_dtor(void* self, int flags);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* shader, unsigned int flags);

// Constructs a local-map imagespace shader and registers it with the global
// shader list when the low flag bit is set.
// src: RTTI (??_7BSImagespaceShaderLocalMap@@6B@ slot 0)
void* BSImagespaceShaderLocalMap_Create(void* self, int flags)
{
    BSImagespaceShader_dtor(self, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1428000d0

// @f4 0x142800120
// BSImagespaceShaderLocalMapCompanion::`scalar deleting destructor'
namespace f4m_142800130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderLocalMapCompanion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800130

// @f4 0x142800180
// BSImagespaceShaderMap::`scalar deleting destructor'
namespace f4m_142800190 {
// An imagespace shader: the base object whose destructor this map chains to.
class BSImagespaceShader {};

// The memory manager's guard word; its owning-thread state lives at DAT_1438cce00
// and DAT_1438cc980 is the manager object itself.
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

void BSImagespaceShader_dtor(BSImagespaceShader* shader);
void MemoryManager_UpdateInitState(void* owner, int32_t* lockState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A registered imagespace shader map; slot 0 is its deleting destructor.
class BSImagespaceShaderMap : public BSImagespaceShader {
public:
    void* BSImagespaceShaderMap_scalar_deleting_destructor(uint32_t flags);
};

void* BSImagespaceShaderMap::BSImagespaceShaderMap_scalar_deleting_destructor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142800190

// @f4 0x1428001e0
// BSImagespaceShaderModMenuEffect::`scalar deleting destructor'
namespace f4m_1428001f0 {
struct MemoryManager;
struct HeapObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSImagespaceShader_dtor(HeapObject* object);

HeapObject* BSImagespaceShaderModMenuEffect_scalar_deleting_destructor(HeapObject* object, uint32_t destroyFlags)
{
    BSImagespaceShader_dtor(object);
    if (destroyFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1428001f0

// @f4 0x142800240
// BSImagespaceShaderModMenuGlowComposite::`scalar deleting destructor'
namespace f4m_142800250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderModMenuGlowComposite_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800250

// @f4 0x1428002a0
// BSImagespaceShaderMotionBlur::`scalar deleting destructor'
namespace f4m_1428002b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderMotionBlur_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428002b0

// @f4 0x142800300
// BSImagespaceShaderNoiseNormalmap::`scalar deleting destructor'
namespace f4m_142800310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNoiseNormalmap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800310

// @f4 0x142800360
// BSImagespaceShaderNoiseScrollAndBlend::`scalar deleting destructor'
namespace f4m_142800370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNoiseScrollAndBlend_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800370

// @f4 0x1428003c0
// BSImagespaceShaderNonHDRBlur11::`scalar deleting destructor'
namespace f4m_1428003d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BSImagespaceShaderNonHDRBlur11
{
public:
    BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11_scalar_deleting_destructor(uint32_t flags);
};

void BSImagespaceShader_dtor(BSImagespaceShaderNonHDRBlur11* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11::BSImagespaceShaderNonHDRBlur11_scalar_deleting_destructor(uint32_t flags)
{
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1428003d0

// @f4 0x142800420
// BSImagespaceShaderNonHDRBlur13::`scalar deleting destructor'
namespace f4m_142800430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur13_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800430

// @f4 0x142800480
// BSImagespaceShaderNonHDRBlur15::`scalar deleting destructor'
namespace f4m_142800490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur15_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800490

// @f4 0x1428004e0
// BSImagespaceShaderNonHDRBlur3::`scalar deleting destructor'
namespace f4m_1428004f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428004f0

// @f4 0x142800540
// BSImagespaceShaderNonHDRBlur5::`scalar deleting destructor'
namespace f4m_142800550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur5_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800550

// @f4 0x1428005a0
// BSImagespaceShaderNonHDRBlur7::`scalar deleting destructor'
namespace f4m_1428005b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur7_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428005b0

// @f4 0x142800600
// BSImagespaceShaderNonHDRBlur9::`scalar deleting destructor'
namespace f4m_142800610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderNonHDRBlur9_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800610

// @f4 0x142800660
// BSImagespaceShaderPipboyScreen::`scalar deleting destructor'
namespace f4m_142800670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderPipboyScreen_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800670

// @f4 0x1428006c0
// BSImagespaceShaderRadialBlur::`scalar deleting destructor'
namespace f4m_1428006d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlur_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428006d0

// @f4 0x142800720
// BSImagespaceShaderRadialBlurHigh::`scalar deleting destructor'
namespace f4m_142800730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlurHigh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800730

// @f4 0x142800780
// BSImagespaceShaderRadialBlurMedium::`scalar deleting destructor'
namespace f4m_142800790 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRadialBlurMedium_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800790

// @f4 0x1428007e0
// BSImagespaceShaderRainSplash::`scalar deleting destructor'
namespace f4m_1428007f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplash_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428007f0

// @f4 0x142800840
// BSImagespaceShaderRainSplashDraw::`scalar deleting destructor'
namespace f4m_142800850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplashDraw_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800850

// @f4 0x1428008a0
// BSImagespaceShaderRainSplashUpdate::`scalar deleting destructor'
namespace f4m_1428008b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRainSplashUpdate_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428008b0

// @f4 0x142800900
// BSImagespaceShaderRefraction::`scalar deleting destructor'
namespace f4m_142800910 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderRefraction_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800910

// @f4 0x142800960
// BSImagespaceShaderSAOBlurH::`scalar deleting destructor'
namespace f4m_142800970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurH_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800970

// @f4 0x1428009c0
// BSImagespaceShaderSAOBlurHCS::`scalar deleting destructor'
namespace f4m_1428009d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurHCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428009d0

// @f4 0x142800a20
// BSImagespaceShaderSAOBlurV::`scalar deleting destructor'
namespace f4m_142800a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurV_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800a30

// @f4 0x142800a80
// BSImagespaceShaderSAOBlurVCS::`scalar deleting destructor'
namespace f4m_142800a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOBlurVCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800a90

// @f4 0x142800ae0
// BSImagespaceShaderSAOCameraAndMipsZCS::`scalar deleting destructor'
namespace f4m_142800af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraAndMipsZCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800af0

// @f4 0x142800b40
// BSImagespaceShaderSAOCameraZ::`scalar deleting destructor'
namespace f4m_142800b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraZ_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800b50

// @f4 0x142800ba0
// BSImagespaceShaderSAOCameraZCS::`scalar deleting destructor'
namespace f4m_142800bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOCameraZCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800bb0

// @f4 0x142800c00
// BSImagespaceShaderSAOMinify::`scalar deleting destructor'
namespace f4m_142800c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAOMinify_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800c10

// @f4 0x142800c60
// BSImagespaceShaderSAOMinifyCS::`scalar deleting destructor'
namespace f4m_142800c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOMinifyCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800c70

// @f4 0x142800cc0
// BSImagespaceShaderSAOMipsZCS::`scalar deleting destructor'
namespace f4m_142800cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceComputeShader_dtor(void*, int);

void* BSImagespaceShaderSAOMipsZCS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceComputeShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800cd0

// @f4 0x142800d20
// BSImagespaceShaderSAORawAO::`scalar deleting destructor'
namespace f4m_142800d30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAORawAO_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800d30

// @f4 0x142800d80
// BSImagespaceShaderSAORawAOCS::`scalar deleting destructor'
namespace f4m_142800d90 {
struct MemoryManager;
struct BSImagespaceShaderSAORawAOCS;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void BSImagespaceComputeShader_dtor(BSImagespaceShaderSAORawAOCS* shader);

struct BSImagespaceShaderSAORawAOCS
{
    BSImagespaceShaderSAORawAOCS* BSImagespaceShaderSAORawAOCS_scalar_deleting_destructor(uint32_t deleteFlags);
};

BSImagespaceShaderSAORawAOCS* BSImagespaceShaderSAORawAOCS::BSImagespaceShaderSAORawAOCS_scalar_deleting_destructor(uint32_t deleteFlags)
{
    BSImagespaceComputeShader_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142800d90

// @f4 0x142800de0
// BSImagespaceShaderSAORawAOEditor::`scalar deleting destructor'
namespace f4m_142800df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSAORawAOEditor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800df0

// @f4 0x142800e40
// BSImagespaceShaderSSLRBlurH::`scalar deleting destructor'
namespace f4m_142800e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRBlurH_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800e50

// @f4 0x142800ea0
// BSImagespaceShaderSSLRBlurV::`scalar deleting destructor'
namespace f4m_142800eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRBlurV_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800eb0

// @f4 0x142800f00
// BSImagespaceShaderSSLRPrepass::`scalar deleting destructor'
namespace f4m_142800f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRPrepass_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800f10

// @f4 0x142800f60
// BSImagespaceShaderSSLRRaytracing::`scalar deleting destructor'
namespace f4m_142800f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSSLRRaytracing_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800f70

// @f4 0x142800fc0
// BSImagespaceShaderSunbeams::`scalar deleting destructor'
namespace f4m_142800fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderSunbeams_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142800fd0

// @f4 0x142802000
// BSImagespaceShaderBlur5::GetImagespaceFXMacros   bsimagespaceshaderblur.h:97
namespace f4m_142802010 {
struct Table;
extern const Table DAT_1430875c8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur5_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_1430875c8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802010

// @f4 0x142802030
// BSImagespaceShaderBlur7::GetImagespaceFXMacros   bsimagespaceshaderblur.h:135
namespace f4m_142802040 {
struct Table;
extern const Table DAT_143087728;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderBlur7_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087728;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802040

// @f4 0x142802060
// BSImagespaceShaderBlur9::GetImagespaceFXMacros   bsimagespaceshaderblur.h:175
namespace f4m_142802070 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    const char* unknown010;
    unsigned char* unknown018;
    void* unknown020;
    void* unknown028;
};

extern unsigned char DAT_143087888[];
extern unsigned char DAT_142c4bb83[];

Descriptor* BSImagespaceShaderBlur9_GetImagespaceFXMacros(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087888;
    descriptor->unknown010 = "COLORRANGE";
    descriptor->unknown018 = DAT_142c4bb83;
    descriptor->unknown020 = nullptr;
    descriptor->unknown028 = nullptr;
    return descriptor;
}
}   // namespace f4m_142802070

// @f4 0x1428020a0
// BSImagespaceShaderBlurX11_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:241
namespace f4m_1428020b0 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428020b0

// @f4 0x1428020e0
// BSImagespaceShaderBlurX13_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:200
namespace f4m_1428020f0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428020f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428020f0

// @f4 0x142802120
// BSImagespaceShaderBlurX15_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:157
namespace f4m_142802130 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802130(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802130

// @f4 0x142802160
// BSImagespaceShaderBlurX3_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:385
namespace f4m_142802170 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802170(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802170

// @f4 0x1428021a0
// BSImagespaceShaderBlurX5_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:352
namespace f4m_1428021b0 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428021b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428021b0

// @f4 0x1428021e0
// BSImagespaceShaderBlurX7_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:317
namespace f4m_1428021f0 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428021f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428021f0

// @f4 0x142802220
// BSImagespaceShaderBlurX9_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:280
namespace f4m_142802230 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802230(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802230

// @f4 0x142802260
// BSImagespaceShaderBlurY11_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:514
namespace f4m_142802270 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802270(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802270

// @f4 0x1428022a0
// BSImagespaceShaderBlurY13_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:473
namespace f4m_1428022b0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428022b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428022b0

// @f4 0x1428022e0
// BSImagespaceShaderBlurY15_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:430
namespace f4m_1428022f0 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428022f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428022f0

// @f4 0x142802320
// BSImagespaceShaderBlurY3_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:658
namespace f4m_142802330 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802330(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802330

// @f4 0x142802360
// BSImagespaceShaderBlurY5_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:625
namespace f4m_142802370 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_142802370(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802370

// @f4 0x1428023a0
// BSImagespaceShaderBlurY7_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:590
namespace f4m_1428023b0 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428023b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428023b0

// @f4 0x1428023e0
// BSImagespaceShaderBlurY9_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:553
namespace f4m_1428023f0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428023f0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428023f0

// @f4 0x142802420
// BSImagespaceShaderBokehDepthOfFieldPass1::GetImagespaceFXMacros   bsimagespaceshaderbokehdepthoffield.h:72
namespace f4m_142802430 {
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_143094680[];  // "COC_GENERATION"

struct ShaderMacro
{
    const char* Name;
    const char* Definition;
};

// BSImagespaceShaderBokehDepthOfFieldPass1::GetImagespaceFXMacros  // src: PDB 1.10.155
ShaderMacro* BSImagespaceShaderBokehDepthOfFieldPass1_GetImagespaceFXMacros(void* aSelf, ShaderMacro* apMacros)
{
    apMacros[0].Name = DAT_143094680;
    apMacros[0].Definition = (const char*)DAT_142c4bb83;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace f4m_142802430

// @f4 0x142802450
// BSImagespaceShaderBokehDepthOfFieldPass2::GetImagespaceFXMacros   bsimagespaceshaderbokehdepthoffield.h:105
namespace f4m_142802460 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HORIZONTAL_BLUR" entry.  src: STRING "HORIZONTAL_BLUR"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass2_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "HORIZONTAL_BLUR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802460

// @f4 0x142802480
// BSImagespaceShaderBokehDepthOfFieldPass3::GetImagespaceFXMacros   bsimagespaceshaderbokehdepthoffield.h:138
namespace f4m_142802490 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VERTICAL_BLUR" entry.  src: STRING "VERTICAL_BLUR"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass3_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VERTICAL_BLUR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802490

// @f4 0x1428024b0
// BSImagespaceShaderBokehDepthOfFieldPass4::GetImagespaceFXMacros   bsimagespaceshaderbokehdepthoffield.h:176
namespace f4m_1428024c0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COMPOSITE" entry.  src: STRING "COMPOSITE"
Descriptor* BSImagespaceShaderBokehDepthOfFieldPass4_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COMPOSITE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428024c0

// @f4 0x1428024e0
// BSImagespaceShaderBokehDepthOfFieldPass4Fogged::GetImagespaceFXMacros   bsimagespaceshaderbokehdepthoffield.h:216
namespace f4m_1428024f0 {
struct ShaderMacro_1428024f0 {
    const char* name;
    const char* value;
    ShaderMacro_1428024f0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428024f0 {
    ShaderMacro_1428024f0 entries[3];
};

extern const char DAT_142dc68f0[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308c508[];

struct BSImagespaceShaderBokehDepthOfFieldPass4Fogged {
    ShaderMacroTable_1428024f0 BSImagespaceShaderBokehDepthOfFieldPass4Fogged_GetImagespaceFXMacros();
};

ShaderMacroTable_1428024f0 BSImagespaceShaderBokehDepthOfFieldPass4Fogged::BSImagespaceShaderBokehDepthOfFieldPass4Fogged_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428024f0 defines = { {
        ShaderMacro_1428024f0(DAT_142dc68f0, DAT_142c4bb83),
        ShaderMacro_1428024f0(DAT_14308c508, DAT_142c4bb83),
        ShaderMacro_1428024f0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428024f0

// @f4 0x142802520
// BSImagespaceShaderBrightPassBlur11::GetImagespaceFXMacros   bsimagespaceshaderblur.h:801
namespace f4m_142802530 {
extern const char DAT_143087464[];
extern const char DAT_143087a08[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BSImagespaceShaderBrightPassBlur11_GetImagespaceFXMacros(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087a08;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802530

// @f4 0x142802560
// BSImagespaceShaderBrightPassBlur13::GetImagespaceFXMacros   bsimagespaceshaderblur.h:848
namespace f4m_142802570 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802570(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802570

// @f4 0x1428025a0
// BSImagespaceShaderBrightPassBlur15::GetImagespaceFXMacros   bsimagespaceshaderblur.h:897
namespace f4m_1428025b0 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428025b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428025b0

// @f4 0x1428025e0
// BSImagespaceShaderBrightPassBlur3::GetImagespaceFXMacros   bsimagespaceshaderblur.h:633
namespace f4m_1428025f0 {
// A shader preprocessor define (D3D_SHADER_MACRO layout).
struct ShaderMacro1428025f0 {
    const char* name;
    const char* definition;
};

// Stand-in for BSImagespaceShaderBrightPassBlur3.
struct BrightPassBlur3Shader1428025f0 {
    ShaderMacro1428025f0* BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros(ShaderMacro1428025f0* defines);
};

// src: RTTI - BSImagespaceShaderBrightPassBlur3, virtual function slot 17: the shader's defines, null-terminated.
ShaderMacro1428025f0* BrightPassBlur3Shader1428025f0::BSImagespaceShaderBrightPassBlur3_GetImagespaceFXMacros(ShaderMacro1428025f0* defines)
{
    defines[0].name = "TEXTAP";
    defines[0].definition = "3";
    defines[1].name = "BRIGHTPASS";
    defines[1].definition = "";
    defines[2].name = NULL;
    defines[2].definition = NULL;
    return defines;
}
}   // namespace f4m_1428025f0

// @f4 0x142802620
// BSImagespaceShaderBrightPassBlur5::GetImagespaceFXMacros   bsimagespaceshaderblur.h:672
namespace f4m_142802630 {
struct ShaderDefine
{
    const char* name;
    const char* definition;
};

extern const char DAT_1430875c8[];
extern const char DAT_142c4bb83[];

struct ImageSpaceShaderTechnique
{
    ShaderDefine* GetDefines(ShaderDefine* defines);
};

// src: reasoned name (fills the shader define list ending in a null entry)
ShaderDefine* ImageSpaceShaderTechnique::GetDefines(ShaderDefine* defines)
{
    defines[0].name = "TEXTAP";
    defines[0].definition = DAT_1430875c8;
    defines[1].name = "BRIGHTPASS";
    defines[1].definition = DAT_142c4bb83;
    defines[2].name = 0;
    defines[2].definition = 0;
    return defines;
}
}   // namespace f4m_142802630

// @f4 0x142802660
// BSImagespaceShaderBrightPassBlur7::GetImagespaceFXMacros   bsimagespaceshaderblur.h:713
namespace f4m_142802670 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802670(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802670

// @f4 0x1428026a0
// BSImagespaceShaderBrightPassBlur9::GetImagespaceFXMacros   bsimagespaceshaderblur.h:756
namespace f4m_1428026b0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428026b0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143088790;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428026b0

// @f4 0x1428026e0
// BSImagespaceShaderBrightPassBlurY11_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:902
namespace f4m_1428026f0 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    const char* unknown010;
    unsigned char* unknown018;
    const char* unknown020;
    unsigned char* unknown028;
    void* unknown030;
    void* unknown038;
};

extern unsigned char DAT_143087a08[];
extern unsigned char DAT_143089ef4[];
extern unsigned char DAT_142c4bb83[];

Descriptor* BSImagespaceShaderBrightPassBlurY11_270CS_GetImagespaceFXMacros(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087a08;
    descriptor->unknown010 = "GRIDSIZE_Y";
    descriptor->unknown018 = DAT_143089ef4;
    descriptor->unknown020 = "BRIGHTPASS";
    descriptor->unknown028 = DAT_142c4bb83;
    descriptor->unknown030 = nullptr;
    descriptor->unknown038 = nullptr;
    return descriptor;
}
}   // namespace f4m_1428026f0

// @f4 0x142802730
// BSImagespaceShaderBrightPassBlurY13_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:858
namespace f4m_142802740 {
extern const char DAT_143087464[];
extern const char DAT_143087b78[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802740(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087b78;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802740

// @f4 0x142802780
// BSImagespaceShaderBrightPassBlurY15_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:812
namespace f4m_142802790 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802790(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802790

// @f4 0x1428027d0
// BSImagespaceShaderBrightPassBlurY3_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:1058
namespace f4m_1428027e0 {
extern const char DAT_143087464[];
extern const char DAT_143087460[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428027e0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087460;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_1428027e0

// @f4 0x142802820
// BSImagespaceShaderBrightPassBlurY5_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:1022
namespace f4m_142802830 {
extern const char DAT_143087464[];
extern const char DAT_1430875c8[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802830(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_1430875c8;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802830

// @f4 0x142802870
// BSImagespaceShaderBrightPassBlurY7_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:984
namespace f4m_142802880 {
extern const char DAT_143087464[];
extern const char DAT_143087728[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];
extern const char DAT_143088790[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802880(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087728;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = DAT_143088790;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802880

// @f4 0x1428028c0
// BSImagespaceShaderBrightPassBlurY9_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:944
namespace f4m_1428028d0 {
extern const char DAT_143087464[];
extern const char DAT_143087888[];
extern const char DAT_143089ef8[];
extern const char DAT_143089ef4[];

// src: REASONED stores four referenced strings and clears the two unused descriptor slots.
const char** BuildStringDescriptor_1428028d0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087888;
    fields[2] = DAT_143089ef8;
    fields[3] = DAT_143089ef4;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428028d0

// @f4 0x142802900
// BSImagespaceShaderBrightPassHDRBlurY15_1024CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:763
namespace f4m_142802910 {
struct ShaderMacro_142802910 {
    const char* name;
    const char* value;

    ShaderMacro_142802910(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802910 {
    ShaderMacro_142802910 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_1430893f8[];   // "1010"
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS {
    ShaderMacroTable_142802910 BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros();
};

ShaderMacroTable_142802910 BSImagespaceShaderBrightPassHDRBlurY15_1024CS::BSImagespaceShaderBrightPassHDRBlurY15_1024CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_142802910 defines = { {
        ShaderMacro_142802910(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802910(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802910(DAT_143089ef8, DAT_1430893f8),
        ShaderMacro_142802910(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802910(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802910

// @f4 0x142802960
// BSImagespaceShaderBrightPassHDRBlurY15_180CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:697
namespace f4m_142802970 {
struct ShaderMacro_142802970 {
    const char* name;
    const char* value;

    ShaderMacro_142802970(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802970 {
    ShaderMacro_142802970 entries[5];
};

extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];
extern const char DAT_143089ef8[];
extern const char DAT_14308a8a4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_180CS {
    ShaderMacroTable_142802970 BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros();
};

ShaderMacroTable_142802970 BSImagespaceShaderBrightPassHDRBlurY15_180CS::BSImagespaceShaderBrightPassHDRBlurY15_180CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_142802970 defines = { {
        ShaderMacro_142802970(DAT_143087464, DAT_143087ce8),
        ShaderMacro_142802970(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_142802970(DAT_143089ef8, DAT_14308a8a4),
        ShaderMacro_142802970(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_142802970(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802970

// @f4 0x1428029c0
// BSImagespaceShaderBrightPassHDRBlurY15_270CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:730
namespace f4m_1428029d0 {
struct ShaderMacro_1428029d0 {
    const char* name;
    const char* value;

    ShaderMacro_1428029d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428029d0 {
    ShaderMacro_1428029d0 entries[5];
};

extern const char DAT_143087464[];   // "TEXTAP"
extern const char DAT_143087ce8[];
extern const char DAT_142c4bb83[];
extern const char DAT_143088790[];   // "BRIGHTPASS"
extern const char DAT_143089ef8[];   // "GRIDSIZE_Y"
extern const char DAT_143089ef4[];
extern const char DAT_143089154[];

struct BSImagespaceShaderBrightPassHDRBlurY15_270CS {
    ShaderMacroTable_1428029d0 BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros();
};

ShaderMacroTable_1428029d0 BSImagespaceShaderBrightPassHDRBlurY15_270CS::BSImagespaceShaderBrightPassHDRBlurY15_270CS_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428029d0 defines = { {
        ShaderMacro_1428029d0(DAT_143087464, DAT_143087ce8),
        ShaderMacro_1428029d0(DAT_143088790, DAT_142c4bb83),
        ShaderMacro_1428029d0(DAT_143089ef8, DAT_143089ef4),
        ShaderMacro_1428029d0(DAT_143089154, DAT_142c4bb83),
        ShaderMacro_1428029d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428029d0

// @f4 0x142802a20
// BSImagespaceShaderCopy::GetImagespaceFXMacros   bsimagespaceshadercopy.h:67
namespace f4m_142802a30 {
struct Pair142802a30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142802a30* BSImagespaceShaderCopy_GetImagespaceFXMacros(void* self, Pair142802a30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a30

// @f4 0x142802a30
// BSImagespaceShaderCopyScaleBias::GetImagespaceFXMacros   bsimagespaceshadercopy.h:107
namespace f4m_142802a40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SCALE_BIAS" entry.  src: STRING "SCALE_BIAS"
Descriptor* BSImagespaceShaderCopyScaleBias_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "SCALE_BIAS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a40

// @f4 0x142802a60
// BSImagespaceShaderCopyShadowMapToArray::GetImagespaceFXMacros   bsimagespaceshadercopy.h:501
namespace f4m_142802a70 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_DEPTH" entry.  src: STRING "COPY_DEPTH"
Descriptor* BSImagespaceShaderCopyShadowMapToArray_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COPY_DEPTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802a70

// @f4 0x142802a90
// BSImagespaceShaderCopyStencil::GetImagespaceFXMacros   bsimagespaceshadercopy.h:335
namespace f4m_142802aa0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL" entry.  src: STRING "COPY_STENCIL"
Descriptor* BSImagespaceShaderCopyStencil_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COPY_STENCIL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802aa0

// @f4 0x142802ac0
// BSImagespaceShaderCopyVisAlpha::GetImagespaceFXMacros   bsimagespaceshadercopy.h:138
namespace f4m_142802ad0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VIS_ALPHA" entry.  src: STRING "VIS_ALPHA"
Descriptor* BSImagespaceShaderCopyVisAlpha_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VIS_ALPHA";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802ad0

// @f4 0x142802af0
// BSImagespaceShaderCopyWaterMask::GetImagespaceFXMacros   bsimagespaceshadercopy.h:418
namespace f4m_142802b00 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY_STENCIL_AND_WATER_MAT_ID" entry.  src: STRING "COPY_STENCIL_AND_WATER_MAT_ID"
Descriptor* BSImagespaceShaderCopyWaterMask_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COPY_STENCIL_AND_WATER_MAT_ID";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b00

// @f4 0x142802b20
// BSImagespaceShaderDepthOfField::GetImagespaceFXMacros   bsimagespaceshaderdepthoffield.h:57
namespace f4m_142802b30 {
struct Pair142802b30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142802b30* BSImagespaceShaderDepthOfField_GetImagespaceFXMacros(void* self, Pair142802b30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b30

// @f4 0x142802b30
// BSImagespaceShaderDepthOfFieldFogged::GetImagespaceFXMacros   bsimagespaceshaderdepthoffield.h:94
namespace f4m_142802b40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "FOGGED" entry.  src: STRING "FOGGED"
Descriptor* BSImagespaceShaderDepthOfFieldFogged_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "FOGGED";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b40

// @f4 0x142802b60
// BSImagespaceShaderDepthOfFieldSplitScreen::GetImagespaceFXMacros   bsimagespaceshaderdepthoffield.h:132
namespace f4m_142802b70 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderDepthOfFieldSplitScreen_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802b70

// @f4 0x142802b70
// BSImagespaceShaderDistantBlur::GetImagespaceFXMacros   bsimagespaceshaderdepthoffield.h:168
namespace f4m_142802b80 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DISTANT" entry.  src: STRING "DISTANT"
Descriptor* BSImagespaceShaderDistantBlur_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DISTANT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802b80

// @f4 0x142802ba0
// BSImagespaceShaderDistantBlurFogged::GetImagespaceFXMacros   bsimagespaceshaderdepthoffield.h:206
namespace f4m_142802bb0 {
// D3D_SHADER_MACRO-style entry: define name and value.
struct ShaderMacro_142802bb0 {
    const char* name;
    const char* value;
    ShaderMacro_142802bb0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_142802bb0 {
    ShaderMacro_142802bb0 entries[3];
};

extern const char DAT_14308c7c8[];  // "DISTANT"
extern const char DAT_14308c508[];  // "FOGGED"
extern const char DAT_142c4bb83[];  // ""

// src: RTTI owner, virtual function slot 17 (returns the shader's define table)
struct BSImagespaceShaderDistantBlurFogged {
    ShaderMacroTable_142802bb0 BSImagespaceShaderDistantBlurFogged_GetImagespaceFXMacros();
};

ShaderMacroTable_142802bb0 BSImagespaceShaderDistantBlurFogged::BSImagespaceShaderDistantBlurFogged_GetImagespaceFXMacros()
{
    ShaderMacroTable_142802bb0 defines = { {
        ShaderMacro_142802bb0(DAT_14308c7c8, DAT_142c4bb83),
        ShaderMacro_142802bb0(DAT_14308c508, DAT_142c4bb83),
        ShaderMacro_142802bb0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_142802bb0

// @f4 0x142802be0
// BSImagespaceShaderDoubleVision::GetImagespaceFXMacros   bsimagespaceshaderdoublevision.h:49
namespace f4m_142802bf0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderDoubleVision_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802bf0

// @f4 0x142802bf0
// BSImagespaceShaderDownsampleDepth::GetImagespaceFXMacros   bsimagespaceshadercopy.h:259
namespace f4m_142802c00 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE_DEPTH" entry.  src: STRING "DOWNSAMPLE_DEPTH"
Descriptor* BSImagespaceShaderDownsampleDepth_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE_DEPTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c00

// @f4 0x142802c20
// BSImagespaceShaderFXAA::GetImagespaceFXMacros   bsimagespaceshaderfxaa.h:53
namespace f4m_142802c30 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderFXAA_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c30

// @f4 0x142802c30
// BSImagespaceShaderFullScreenColor::GetImagespaceFXMacros   bsimagespaceshaderfullscreencolor.h:47
namespace f4m_142802c40 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderFullScreenColor_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c40

// @f4 0x142802c40
// BSImagespaceShaderGammaCorrect::GetImagespaceFXMacros   bsimagespaceshadergammacorrect.h:39
namespace f4m_142802c50 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderGammaCorrect_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142802c50

// @f4 0x142802c50
// BSImagespaceShaderGammaCorrectLUT::GetImagespaceFXMacros   bsimagespaceshadergammacorrect.h:144
namespace f4m_142802c60 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "LUT" entry.  src: STRING "LUT"
Descriptor* BSImagespaceShaderGammaCorrectLUT_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "LUT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c60

// @f4 0x142802c80
// BSImagespaceShaderGammaCorrectResize::GetImagespaceFXMacros   bsimagespaceshadergammacorrect.h:67
namespace f4m_142802c90 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RESIZE" entry.  src: STRING "RESIZE"
Descriptor* BSImagespaceShaderGammaCorrectResize_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "RESIZE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802c90

// @f4 0x142802cb0
// BSImagespaceShaderGammaLinearize::GetImagespaceFXMacros   bsimagespaceshadergammacorrect.h:114
namespace f4m_142802cc0 {
typedef void (*Callback)();
struct CallbackDescriptor142802cc0 { const void* first; const void* second; void* firstValue; void* secondValue; };
extern const char DAT_14308d6d8[];
extern const char DAT_142c4bb83[];

CallbackDescriptor142802cc0* BSImagespaceShaderGammaLinearize_GetImagespaceFXMacros(void*, CallbackDescriptor142802cc0* out)
{
    out->first = DAT_14308d6d8;
    out->second = DAT_142c4bb83;
    out->firstValue = nullptr;
    out->secondValue = nullptr;
    return out;
}
}   // namespace f4m_142802cc0

// @f4 0x142802ce0
// BSImagespaceShaderGreyScale::GetImagespaceFXMacros   bsimagespaceshadercopy.h:196
namespace f4m_142802cf0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "GREYSCALE" entry.  src: STRING "GREYSCALE"
Descriptor* BSImagespaceShaderGreyScale_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "GREYSCALE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802cf0

// @f4 0x142802d10
// BSImagespaceShaderHDRBlurX15_1024CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:111
namespace f4m_142802d20 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430893f8[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802d20(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430893f8;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802d20

// @f4 0x142802d60
// BSImagespaceShaderHDRBlurX15_320CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:50
namespace f4m_142802d70 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_143089144[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802d70(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_143089144;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802d70

// @f4 0x142802db0
// BSImagespaceShaderHDRBlurX15_480CS::GetImagespaceFXMacros   bsimagespaceshaderblurcs.h:81
namespace f4m_142802dc0 {
extern const char DAT_143087464[];
extern const char DAT_143087ce8[];
extern const char DAT_143089148[];
extern const char DAT_1430892a8[];
extern const char DAT_143089154[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802dc0(const void*, const char** fields) {
    fields[0] = DAT_143087464;
    fields[1] = DAT_143087ce8;
    fields[2] = DAT_143089148;
    fields[3] = DAT_1430892a8;
    fields[4] = DAT_143089154;
    fields[5] = DAT_142c4bb83;
    fields[6] = nullptr;
    fields[7] = nullptr;
    return fields;
}
}   // namespace f4m_142802dc0

// @f4 0x142802e00
// BSImagespaceShaderHDRDownSample16::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:199
namespace f4m_142802e10 {
struct Table;
extern const Table DAT_142d01c28;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample16_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c28;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802e10

// @f4 0x142802e30
// BSImagespaceShaderHDRDownSample16LightAdapt::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:396
namespace f4m_142802e40 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample16LightAdapt {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample16LightAdapt::BSImagespaceShaderHDRDownSample16LightAdapt_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802e40

// @f4 0x142802e80
// BSImagespaceShaderHDRDownSample16Lum::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:109
namespace f4m_142802e90 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c28[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802e90(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c28;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802e90

// @f4 0x142802ec0
// BSImagespaceShaderHDRDownSample16LumCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:108
namespace f4m_142802ed0 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c28[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142802ed0(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c28;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142802ed0

// @f4 0x142802f00
// BSImagespaceShaderHDRDownSample16LumClamp::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:294
namespace f4m_142802f10 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_142d01c28[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class ImageSpaceShader {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros();
};
ShaderDefines ImageSpaceShader::BSImagespaceShaderHDRDownSample16LumClamp_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_142d01c28),
        ShaderMacro("LUMCLAMP", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f10

// @f4 0x142802f50
// BSImagespaceShaderHDRDownSample2LightAdaptCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:182
namespace f4m_142802f60 {
struct ShaderMacro {
    const char* name;
    const char* value;
    ShaderMacro() {}
    ShaderMacro(const char* key, const char* text) : name(key), value(text) {}
};
struct ShaderDefines {
    ShaderMacro macros[4];
};

extern const char DAT_14308ee08[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];

class BSImagespaceShaderHDRDownSample2LightAdaptCS {
public:
    ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros();
};
ShaderDefines BSImagespaceShaderHDRDownSample2LightAdaptCS::BSImagespaceShaderHDRDownSample2LightAdaptCS_GetImagespaceFXMacros()
{
    ShaderDefines result = { {
        ShaderMacro("DOWNSAMPLE", DAT_14308ee08),
        ShaderMacro("DOWNADAPT", DAT_142c4bb83),
        ShaderMacro(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro(NULL, NULL)
    } };
    return result;
}
}   // namespace f4m_142802f60

// @f4 0x142802fa0
// BSImagespaceShaderHDRDownSample4::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:60
namespace f4m_142802fb0 {
struct Table;
extern const Table DAT_142d01c20;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample4_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802fb0

// @f4 0x142802fd0
// BSImagespaceShaderHDRDownSample4CS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:47
namespace f4m_142802fe0 {
struct Table;
extern const Table DAT_142d01c20;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DOWNSAMPLE" entry.  src: STRING "DOWNSAMPLE"
Descriptor* BSImagespaceShaderHDRDownSample4CS_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DOWNSAMPLE";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142802fe0

// @f4 0x142803000
// BSImagespaceShaderHDRDownSample4LightAdapt::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:343
namespace f4m_142803010 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308e280[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803010(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308e280;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803010

// @f4 0x142803040
// BSImagespaceShaderHDRDownSample4LumCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:77
namespace f4m_142803050 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308db48[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803050(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308db48;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803050

// @f4 0x142803080
// BSImagespaceShaderHDRDownSample4LumClamp::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:243
namespace f4m_142803090 {
extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_14308df80[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803090(const void*, const char** fields) {
    fields[0] = DAT_14308d9c8;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308df80;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803090

// @f4 0x1428030c0
// BSImagespaceShaderHDRDownSample4RGB2Lum::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:147
namespace f4m_1428030d0 {
struct ShaderMacro_1428030d0 {
    const char* name;
    const char* value;
    ShaderMacro_1428030d0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428030d0 {
    ShaderMacro_1428030d0 entries[4];
};

extern const char DAT_14308d9c8[];
extern const char DAT_142d01c20[];
extern const char DAT_142c4bb83[];
extern const char DAT_14308db48[];
extern const char DAT_14308dca8[];

struct BSImagespaceShaderHDRDownSample4RGB2Lum {
    ShaderMacroTable_1428030d0 BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros();
};

ShaderMacroTable_1428030d0 BSImagespaceShaderHDRDownSample4RGB2Lum::BSImagespaceShaderHDRDownSample4RGB2Lum_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428030d0 defines = { {
        ShaderMacro_1428030d0(DAT_14308d9c8, DAT_142d01c20),
        ShaderMacro_1428030d0(DAT_14308db48, DAT_142c4bb83),
        ShaderMacro_1428030d0(DAT_14308dca8, DAT_142c4bb83),
        ShaderMacro_1428030d0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428030d0

// @f4 0x142803110
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros   bsimagespaceshaderhdrcs.h:139
namespace f4m_142803120 {
// src: PC_PDB_2019 0x142803120
// BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros (BSShader/ImageSpaceManager.cpp):
// fills the compute shader's preprocessor macros and ends the list with an empty entry.

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::ShaderMacro)
    struct ShaderMacro
    {
        const char* Name;          // 00
        const char* Definition;    // 08
    };
}

// src: PC_PDB_2019 (BSImagespaceShaderHDRDownSample64RGB2LumCS, reduced)
class BSImagespaceShaderHDRDownSample64RGB2LumCS
{
public:
    virtual BSGraphics::ShaderMacro* GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros);
};

BSGraphics::ShaderMacro* BSImagespaceShaderHDRDownSample64RGB2LumCS::GetImagespaceFXMacros(BSGraphics::ShaderMacro* apMacros)
{
    int i = 0;
    apMacros[i].Name = "DOWNSAMPLE";
    apMacros[i++].Definition = "64";
    apMacros[i].Name = "LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = "RGB2LUM";
    apMacros[i++].Definition = "";
    apMacros[i].Name = 0;
    apMacros[i].Definition = 0;
    return apMacros;
}
}   // namespace f4m_142803120

// @f4 0x142803160
// BSImagespaceShaderHDRTonemapBlendCinematic::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:439
namespace f4m_142803170 {
struct Table;
extern const Table DAT_142d01c20;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLEND" entry.  src: STRING "BLEND"
Descriptor* BSImagespaceShaderHDRTonemapBlendCinematic_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "BLEND";
    out->table = &DAT_142d01c20;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803170

// @f4 0x142803190
// BSImagespaceShaderHDRTonemapBlendCinematicFade::GetImagespaceFXMacros   bsimagespaceshaderhdr.h:472
namespace f4m_1428031a0 {
extern const char DAT_14308e588[];
extern const char DAT_142d01c20[];
extern const char DAT_14308e700[];
extern const char DAT_142c4bb83[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428031a0(const void*, const char** fields) {
    fields[0] = DAT_14308e588;
    fields[1] = DAT_142d01c20;
    fields[2] = DAT_14308e700;
    fields[3] = DAT_142c4bb83;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428031a0

// @f4 0x1428031d0
// BSImagespaceShaderHUDGlass::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:46
namespace f4m_1428031e0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderHUDGlass_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428031e0

// @f4 0x1428031e0
// BSImagespaceShaderHUDGlassBlurX::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:118
namespace f4m_1428031f0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLURX" entry.  src: STRING "BLURX"
Descriptor* BSImagespaceShaderHUDGlassBlurX_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "BLURX";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428031f0

// @f4 0x142803210
// BSImagespaceShaderHUDGlassBlurY::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:93
namespace f4m_142803220 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "BLURY" entry.  src: STRING "BLURY"
Descriptor* BSImagespaceShaderHUDGlassBlurY_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "BLURY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803220

// @f4 0x142803240
// BSImagespaceShaderHUDGlassClear::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:195
namespace f4m_142803250 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "CLEAR" entry.  src: STRING "CLEAR"
Descriptor* BSImagespaceShaderHUDGlassClear_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "CLEAR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803250

// @f4 0x142803270
// BSImagespaceShaderHUDGlassCopy::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:223
namespace f4m_142803280 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COPY" entry.  src: STRING "COPY"
Descriptor* BSImagespaceShaderHUDGlassCopy_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COPY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803280

// @f4 0x1428032a0
// BSImagespaceShaderHUDGlassDropShadow::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:68
namespace f4m_1428032b0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "DROPSHADOW" entry.  src: STRING "DROPSHADOW"
Descriptor* BSImagespaceShaderHUDGlassDropShadow_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "DROPSHADOW";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428032b0

// @f4 0x1428032d0
// BSImagespaceShaderHUDGlassMarkers::GetImagespaceFXMacros   bsimagespaceshaderhudglass.h:147
namespace f4m_1428032e0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MARKERS" entry.  src: STRING "MARKERS"
Descriptor* BSImagespaceShaderHUDGlassMarkers_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "MARKERS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428032e0

// @f4 0x142803300
// BSImagespaceShaderLocalMap::GetImagespaceFXMacros   bsimagespaceshaderlocalmap.h:46
namespace f4m_142803310 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderLocalMap_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803310

// @f4 0x142803310
// BSImagespaceShaderLocalMapCompanion::GetImagespaceFXMacros   bsimagespaceshaderlocalmap.h:75
namespace f4m_142803320 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SINGLE_CHANNEL" entry.  src: STRING "SINGLE_CHANNEL"
Descriptor* BSImagespaceShaderLocalMapCompanion_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "SINGLE_CHANNEL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803320

// @f4 0x142803340
// BSImagespaceShaderMap::GetImagespaceFXMacros   bsimagespaceshadermap.h:45
namespace f4m_142803350 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderMap_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803350

// @f4 0x142803350
// BSImagespaceShaderModMenuEffect::GetImagespaceFXMacros   bsimagespaceshadermodmenu.h:53
namespace f4m_142803360 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderModMenuEffect_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803360

// @f4 0x142803360
// BSImagespaceShaderModMenuGlowComposite::GetImagespaceFXMacros   bsimagespaceshadermodmenu.h:86
namespace f4m_142803370 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderModMenuGlowComposite_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803370

// @f4 0x142803370
// BSImagespaceShaderMotionBlur::GetImagespaceFXMacros   bsimagespaceshadermotionblur.h:49
namespace f4m_142803380 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderMotionBlur_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803380

// @f4 0x142803380
// BSImagespaceShaderNoiseNormalmap::GetImagespaceFXMacros   bsimagespaceshadernoise.h:108
namespace f4m_142803390 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NORMALMAP" entry.  src: STRING "NORMALMAP"
Descriptor* BSImagespaceShaderNoiseNormalmap_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "NORMALMAP";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803390

// @f4 0x1428033b0
// BSImagespaceShaderNoiseScrollAndBlend::GetImagespaceFXMacros   bsimagespaceshadernoise.h:67
namespace f4m_1428033c0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SCROLL_AND_BLEND" entry.  src: STRING "SCROLL_AND_BLEND"
Descriptor* BSImagespaceShaderNoiseScrollAndBlend_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "SCROLL_AND_BLEND";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428033c0

// @f4 0x1428033e0
// BSImagespaceShaderNonHDRBlur11::GetImagespaceFXMacros   bsimagespaceshaderblur.h:500
namespace f4m_1428033f0 {
struct Table;
extern const Table DAT_143087a08;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur11_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087a08;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428033f0

// @f4 0x142803410
// BSImagespaceShaderNonHDRBlur13::GetImagespaceFXMacros   bsimagespaceshaderblur.h:544
namespace f4m_142803420 {
struct Table;
extern const Table DAT_143087b78;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur13_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087b78;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803420

// @f4 0x142803440
// BSImagespaceShaderNonHDRBlur15::GetImagespaceFXMacros   bsimagespaceshaderblur.h:590
namespace f4m_142803450 {
struct Table;
extern const Table DAT_143087ce8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur15_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087ce8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803450

// @f4 0x142803470
// BSImagespaceShaderNonHDRBlur3::GetImagespaceFXMacros   bsimagespaceshaderblur.h:343
namespace f4m_142803480 {
struct Table;
extern const Table DAT_143087460;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur3_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087460;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803480

// @f4 0x1428034a0
// BSImagespaceShaderNonHDRBlur5::GetImagespaceFXMacros   bsimagespaceshaderblur.h:380
namespace f4m_1428034b0 {
struct Table;
extern const Table DAT_1430875c8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur5_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_1430875c8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428034b0

// @f4 0x1428034d0
// BSImagespaceShaderNonHDRBlur7::GetImagespaceFXMacros   bsimagespaceshaderblur.h:418
namespace f4m_1428034e0 {
struct Table;
extern const Table DAT_143087728;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur7_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087728;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428034e0

// @f4 0x142803500
// BSImagespaceShaderNonHDRBlur9::GetImagespaceFXMacros   bsimagespaceshaderblur.h:458
namespace f4m_142803510 {
struct Table;
extern const Table DAT_143087888;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* BSImagespaceShaderNonHDRBlur9_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087888;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803510

// @f4 0x142803530
// BSImagespaceShaderPipboyScreen::GetImagespaceFXMacros   bsimagespaceshaderpipboyscreen.h:53
namespace f4m_142803540 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderPipboyScreen_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803540

// @f4 0x142803540
// BSImagespaceShaderRadialBlur::GetImagespaceFXMacros   bsimagespaceshaderradialblur.h:48
namespace f4m_142803550 {
struct Table;
extern const Table DAT_14308ee08;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlur_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308ee08;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803550

// @f4 0x142803570
// BSImagespaceShaderRadialBlurHigh::GetImagespaceFXMacros   bsimagespaceshaderradialblur.h:102
namespace f4m_142803580 {
struct Table;
extern const Table DAT_14308f994;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlurHigh_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308f994;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803580

// @f4 0x1428035a0
// BSImagespaceShaderRadialBlurMedium::GetImagespaceFXMacros   bsimagespaceshaderradialblur.h:75
namespace f4m_1428035b0 {
struct Table;
extern const Table DAT_14308f834;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NUM_STEPS" entry.  src: STRING "NUM_STEPS"
Descriptor* BSImagespaceShaderRadialBlurMedium_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "NUM_STEPS";
    out->table = &DAT_14308f834;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428035b0

// @f4 0x1428035d0
// BSImagespaceShaderRainSplash::GetImagespaceFXMacros   bsimagespaceshaderrainsplash.h:78
namespace f4m_1428035e0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderRainSplash_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428035e0

// @f4 0x1428035e0
// BSImagespaceShaderRainSplashDraw::GetImagespaceFXMacros   bsimagespaceshaderrainsplash.h:167
namespace f4m_1428035f0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderRainSplashDraw_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428035f0

// @f4 0x1428035f0
// BSImagespaceShaderRainSplashUpdate::GetImagespaceFXMacros   bsimagespaceshaderrainsplash.h:106
namespace f4m_142803600 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderRainSplashUpdate_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803600

// @f4 0x142803600
// BSImagespaceShaderRefraction::GetImagespaceFXMacros   bsimagespaceshaderrefraction.h:49
namespace f4m_142803610 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderRefraction_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803610

// @f4 0x142803610
// BSImagespaceShaderSAOBlurH::GetImagespaceFXMacros   bsimagespaceshadersaoblur.h:46
namespace f4m_142803620 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "AXIS_H" entry.  src: STRING "AXIS_H"
Descriptor* BSImagespaceShaderSAOBlurH_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "AXIS_H";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803620

// @f4 0x142803640
// BSImagespaceShaderSAOBlurHCS::GetImagespaceFXMacros   bsimagespaceshadersaoblurcs.h:47
namespace f4m_142803650 {
extern const char DAT_143092fc4[];
extern const char DAT_142c4bb83[];
extern const char DAT_143093918[];
extern const char DAT_143093914[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_142803650(const void*, const char** fields) {
    fields[0] = DAT_143092fc4;
    fields[1] = DAT_142c4bb83;
    fields[2] = DAT_143093918;
    fields[3] = DAT_143093914;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_142803650

// @f4 0x142803680
// BSImagespaceShaderSAOBlurV::GetImagespaceFXMacros   bsimagespaceshadersaoblur.h:73
namespace f4m_142803690 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "AXIS_V" entry.  src: STRING "AXIS_V"
Descriptor* BSImagespaceShaderSAOBlurV_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "AXIS_V";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803690

// @f4 0x1428036b0
// BSImagespaceShaderSAOBlurVCS::GetImagespaceFXMacros   bsimagespaceshadersaoblurcs.h:75
namespace f4m_1428036c0 {
extern const char DAT_143093114[];
extern const char DAT_142c4bb83[];
extern const char DAT_143093918[];
extern const char DAT_143093a78[];

// src: REASONED stores the referenced strings and clears the two terminating descriptor slots.
const char** BuildStringDescriptor_1428036c0(const void*, const char** fields) {
    fields[0] = DAT_143093114;
    fields[1] = DAT_142c4bb83;
    fields[2] = DAT_143093918;
    fields[3] = DAT_143093a78;
    fields[4] = nullptr;
    fields[5] = nullptr;
    return fields;
}
}   // namespace f4m_1428036c0

// @f4 0x1428036f0
// BSImagespaceShaderSAOCameraAndMipsZCS::GetImagespaceFXMacros   bsimagespaceshadersaocamerazandmipscs.h:45
namespace f4m_142803700 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOCameraAndMipsZCS_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803700

// @f4 0x142803700
// BSImagespaceShaderSAOCameraZ::GetImagespaceFXMacros   bsimagespaceshadersaocameraz.h:46
namespace f4m_142803710 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOCameraZ_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803710

// @f4 0x142803710
// BSImagespaceShaderSAOCameraZCS::GetImagespaceFXMacros   bsimagespaceshadersaocamerazcs.h:44
namespace f4m_142803720 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOCameraZCS_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803720

// @f4 0x142803720
// BSImagespaceShaderSAOMinify::GetImagespaceFXMacros   bsimagespaceshadersaominify.h:44
namespace f4m_142803730 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOMinify_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803730

// @f4 0x142803730
// BSImagespaceShaderSAOMinifyCS::GetImagespaceFXMacros   bsimagespaceshadersaominifycs.h:38
namespace f4m_142803740 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOMinifyCS_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803740

// @f4 0x142803740
// BSImagespaceShaderSAOMipsZCS::GetImagespaceFXMacros   bsimagespaceshadersaomipscs.h:44
namespace f4m_142803750 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSAOMipsZCS_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803750

// @f4 0x142803750
// BSImagespaceShaderSAORawAO::GetImagespaceFXMacros   bsimagespaceshadersaorawao.h:59
namespace f4m_142803760 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* BSImagespaceShaderSAORawAO_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "MOTION_VECTORS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803760

// @f4 0x142803780
// BSImagespaceShaderSAORawAOCS::GetImagespaceFXMacros   bsimagespaceshadersaorawaocs.h:57
namespace f4m_142803790 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MOTION_VECTORS" entry.  src: STRING "MOTION_VECTORS"
Descriptor* BSImagespaceShaderSAORawAOCS_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "MOTION_VECTORS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803790

// @f4 0x1428037b0
// BSImagespaceShaderSAORawAOEditor::GetImagespaceFXMacros   bsimagespaceshadersaorawaoeditor.h:52
namespace f4m_1428037c0 {
struct ShaderMacro_1428037c0 {
    const char* name;
    const char* value;
    ShaderMacro_1428037c0(const char* name, const char* value)
        : name(name), value(value) {}
};

struct ShaderMacroTable_1428037c0 {
    ShaderMacro_1428037c0 entries[3];
};

extern const char DAT_143092e58[];   // "MOTION_VECTORS"
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142e0aebc[];   // "EDITOR"

struct BSImagespaceShaderSAORawAOEditor {
    ShaderMacroTable_1428037c0 BSImagespaceShaderSAORawAOEditor_GetImagespaceFXMacros();
};

ShaderMacroTable_1428037c0 BSImagespaceShaderSAORawAOEditor::BSImagespaceShaderSAORawAOEditor_GetImagespaceFXMacros()
{
    ShaderMacroTable_1428037c0 defines = { {
        ShaderMacro_1428037c0(DAT_143092e58, DAT_142c4bb83),
        ShaderMacro_1428037c0(DAT_142e0aebc, DAT_142c4bb83),
        ShaderMacro_1428037c0(0, 0)
    } };
    return defines;
}
}   // namespace f4m_1428037c0

// @f4 0x1428037f0
// BSImagespaceShaderSSLRBlurH::GetImagespaceFXMacros   bsimagespaceshadersslrblur.h:133
namespace f4m_142803800 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HORIZONTAL" entry.  src: STRING "HORIZONTAL"
Descriptor* BSImagespaceShaderSSLRBlurH_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "HORIZONTAL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803800

// @f4 0x142803820
// BSImagespaceShaderSSLRBlurV::GetImagespaceFXMacros   bsimagespaceshadersslrblur.h:212
namespace f4m_142803830 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VERTICAL" entry.  src: STRING "VERTICAL"
Descriptor* BSImagespaceShaderSSLRBlurV_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VERTICAL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803830

// @f4 0x142803850
// BSImagespaceShaderSunbeams::GetImagespaceFXMacros   bsimagespaceshadersunbeams.h:48
namespace f4m_142803860 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderSunbeams_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803860

// @f4 0x142803860
// BSImagespaceShaderTemporalAAPowerArmorPipboy::GetImagespaceFXMacros   bsimagespaceshadertemporalaapipboy.h:91
namespace f4m_142803870 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "POWERARMOR_PIPBOY" entry.  src: STRING "POWERARMOR_PIPBOY"
Descriptor* BSImagespaceShaderTemporalAAPowerArmorPipboy_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "POWERARMOR_PIPBOY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803870

// @f4 0x142803890
// BSImagespaceShaderTextureMask::GetImagespaceFXMacros   bsimagespaceshadercopy.h:170
namespace f4m_1428038a0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "MASK" entry.  src: STRING "MASK"
Descriptor* BSImagespaceShaderTextureMask_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "MASK";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428038a0

// @f4 0x1428038c0
// BSImagespaceShaderUpsampleDynamicResolution::GetImagespaceFXMacros   bsimagespaceshaderupsampledynamicresolution.h:47
namespace f4m_1428038d0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderUpsampleDynamicResolution_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428038d0

// @f4 0x1428038d0
// BSImagespaceShaderVLSApplication::GetImagespaceFXMacros   bsimagespaceshadervls.h:1414
namespace f4m_1428038e0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "APPLICATION" entry.  src: STRING "APPLICATION"
Descriptor* BSImagespaceShaderVLSApplication_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "APPLICATION";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428038e0

// @f4 0x142803900
// BSImagespaceShaderVLSComposite::GetImagespaceFXMacros   bsimagespaceshadervls.h:1443
namespace f4m_142803910 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "COMPOSITE" entry.  src: STRING "COMPOSITE"
Descriptor* BSImagespaceShaderVLSComposite_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "COMPOSITE";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803910

// @f4 0x142803930
// BSImagespaceShaderVLSScatterAccum::GetImagespaceFXMacros   bsimagespaceshadervls.h:884
namespace f4m_142803940 {
struct ShaderVariant
{
    const char* name;
    const char* options;
    const void* vertexShader;
    const void* pixelShader;
};

struct Shader;

ShaderVariant* BSImagespaceShaderVLSScatterAccum_GetImagespaceFXMacros(const Shader*, ShaderVariant* variant)
{
    variant->name = "VLS_SCATTER_ACCUM";
    variant->options = "";
    variant->vertexShader = 0;
    variant->pixelShader = 0;
    return variant;
}
}   // namespace f4m_142803940

// @f4 0x142803960
// BSImagespaceShaderVLSSliceCoord::GetImagespaceFXMacros   bsimagespaceshadervls.h:71
namespace f4m_142803970 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderVLSSliceCoord_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803970

// @f4 0x142803970
// BSImagespaceShaderVLSSliceInterp::GetImagespaceFXMacros   bsimagespaceshadervls.h:175
namespace f4m_142803980 {
struct ShaderDefines_142803980 {
    const char* defineName;
    const char* defineValue;
    const char* terminatorName;
    const char* terminatorValue;
};

extern const char DAT_142c4bb83[];
extern const char DAT_143091680[];

struct BSImagespaceShaderVLSSliceInterp {
    ShaderDefines_142803980 BSImagespaceShaderVLSSliceInterp_GetImagespaceFXMacros();
};

ShaderDefines_142803980 BSImagespaceShaderVLSSliceInterp::BSImagespaceShaderVLSSliceInterp_GetImagespaceFXMacros()
{
    ShaderDefines_142803980 defines = {
        DAT_143091680, DAT_142c4bb83, 0, 0
    };
    return defines;
}
}   // namespace f4m_142803980

// @f4 0x1428039a0
// BSImagespaceShaderVLSSliceScatterInterp::GetImagespaceFXMacros   bsimagespaceshadervls.h:683
namespace f4m_1428039b0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_SLICE_SCATTER_INTERP" entry.  src: STRING "VLS_SLICE_SCATTER_INTERP"
Descriptor* BSImagespaceShaderVLSSliceScatterInterp_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VLS_SLICE_SCATTER_INTERP";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428039b0

// @f4 0x1428039d0
// BSImagespaceShaderVLSSliceScatterRay::GetImagespaceFXMacros   bsimagespaceshadervls.h:388
namespace f4m_1428039e0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_SLICE_SCATTER_RAY" entry.  src: STRING "VLS_SLICE_SCATTER_RAY"
Descriptor* BSImagespaceShaderVLSSliceScatterRay_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VLS_SLICE_SCATTER_RAY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_1428039e0

// @f4 0x142803a00
// BSImagespaceShaderVLSSliceStencil::GetImagespaceFXMacros   bsimagespaceshadervls.h:275
namespace f4m_142803a10 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "SLICE_STENCIL" entry.  src: STRING "SLICE_STENCIL"
Descriptor* BSImagespaceShaderVLSSliceStencil_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "SLICE_STENCIL";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a10

// @f4 0x142803a30
// BSImagespaceShaderVLSSpotLight::GetImagespaceFXMacros   bsimagespaceshadervls.h:1318
namespace f4m_142803a40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VLS_LIGHT" entry.  src: STRING "VLS_LIGHT"
Descriptor* BSImagespaceShaderVLSSpotLight_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VLS_LIGHT";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a40

// @f4 0x142803a60
// BSImagespaceShaderVatsTarget::GetImagespaceFXMacros   bsimagespaceshadervatstarget.h:89
namespace f4m_142803a70 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShaderVatsTarget_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_142803a70

// @f4 0x142803a70
// BSImagespaceShaderVatsTargetDebug::GetImagespaceFXMacros   bsimagespaceshadervatstarget.h:57
namespace f4m_142803a80 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VATS_DEBUG_COLOR" entry.  src: STRING "VATS_DEBUG_COLOR"
Descriptor* BSImagespaceShaderVatsTargetDebug_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VATS_DEBUG_COLOR";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803a80

// @f4 0x142803aa0
// BSImagespaceShaderWaterBlendHeightmaps::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:225
namespace f4m_142803ab0 {
struct ShaderTechnique
{
    const char* name;
    const char* defines;
    const char* vertexEntry;
    const char* pixelEntry;
};

struct BSImagespaceShaderWaterBlendHeightmaps
{
    ShaderTechnique BSImagespaceShaderWaterBlendHeightmaps_GetImagespaceFXMacros() const;
};

ShaderTechnique BSImagespaceShaderWaterBlendHeightmaps::BSImagespaceShaderWaterBlendHeightmaps_GetImagespaceFXMacros() const
{
    ShaderTechnique technique = { "BLEND_HEIGHTMAPS", "", 0, 0 };
    return technique;
}
}   // namespace f4m_142803ab0

// @f4 0x142803ad0
// BSImagespaceShaderWaterDisplacementClearSimulation::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:57
namespace f4m_142803ae0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "CLEAR_SIMULATION" entry.  src: STRING "CLEAR_SIMULATION"
Descriptor* BSImagespaceShaderWaterDisplacementClearSimulation_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "CLEAR_SIMULATION";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803ae0

// @f4 0x142803b00
// BSImagespaceShaderWaterDisplacementNormals::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:285
namespace f4m_142803b10 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "NORMALS" entry.  src: STRING "NORMALS"
Descriptor* BSImagespaceShaderWaterDisplacementNormals_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "NORMALS";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b10

// @f4 0x142803b30
// BSImagespaceShaderWaterDisplacementRainRipple::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:134
namespace f4m_142803b40 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RIPPLE_MAKER_RAIN" entry.  src: STRING "RIPPLE_MAKER_RAIN"
Descriptor* BSImagespaceShaderWaterDisplacementRainRipple_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "RIPPLE_MAKER_RAIN";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b40

// @f4 0x142803b60
// BSImagespaceShaderWaterDisplacementTexOffset::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:87
namespace f4m_142803b70 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXCOORD_OFFSET" entry.  src: STRING "TEXCOORD_OFFSET"
Descriptor* BSImagespaceShaderWaterDisplacementTexOffset_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "TEXCOORD_OFFSET";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803b70

// @f4 0x142803b90
// BSImagespaceShaderWaterDisplacementWadingRipple::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:112
namespace f4m_142803ba0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "RIPPLE_MAKER_WADING" entry.  src: STRING "RIPPLE_MAKER_WADING"
Descriptor* BSImagespaceShaderWaterDisplacementWadingRipple_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "RIPPLE_MAKER_WADING";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803ba0

// @f4 0x142803bc0
// BSImagespaceShaderWaterRainHeightmap::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:194
namespace f4m_142803bd0 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_RAIN" entry.  src: STRING "HEIGHTMAP_RAIN"
Descriptor* BSImagespaceShaderWaterRainHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_RAIN";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803bd0

// @f4 0x142803bf0
// BSImagespaceShaderWaterSmoothHeightmap::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:255
namespace f4m_142803c00 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_SMOOTH" entry.  src: STRING "HEIGHTMAP_SMOOTH"
Descriptor* BSImagespaceShaderWaterSmoothHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_SMOOTH";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803c00

// @f4 0x142803c20
// BSImagespaceShaderWaterWadingHeightmap::GetImagespaceFXMacros   bsimagespaceshaderwaterdisplacement.h:164
namespace f4m_142803c30 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "HEIGHTMAP_WADING" entry.  src: STRING "HEIGHTMAP_WADING"
Descriptor* BSImagespaceShaderWaterWadingHeightmap_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "HEIGHTMAP_WADING";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142803c30

// @f4 0x142803c50
// ImageSpaceManager::GetLUTData   imagespacemanager.h:510
namespace f4m_142803c60 {
struct Object_142803c60 {
    char pad00[0x130];
    char inlineData[0x70];  // 130
    void* data;             // 1A0
};

// The data pointer at +0x1a0, or the inline storage at +0x130 when it is null.
void* ImageSpaceManager_GetLUTData(Object_142803c60* object)
{
    void* data = object->data;
    if (!data) {
        data = object->inlineData;
    }
    return data;
}
}   // namespace f4m_142803c60

// @f4 0x142803c70
// BSGraphics::Renderer::GetShaderConstantGroup   bsgraphicsrenderer.inl:1574
namespace f4m_142803c80 {
// The lookup result.  src: reasoned name
struct LookupResult {
    void* source;   // +0x00
    void* value;    // +0x08
};

// The per-thread context objects, at TLS offsets 0xB18 and 0xB20.  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pContext;
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The context's virtual table; slot 0x70 builds a value.  src: reasoned name
struct ContextVtable {
    void* unknown00[0x0E];
    void (*build)(void* self, void* source, uint32_t first, uint32_t second,
                  uint32_t reserved, void** out);  // +0x70
};

// The value the context writes; the first word is what the caller keeps.
// src: reasoned name
struct ValueSlot {
    void* value;   // +0x00
    void* unused;  // +0x08
};

struct Context {
    ContextVtable* vtable;  // +0x00
};

// Initialises the request's base part.  src: reasoned name
extern "C" void BSGraphics_CheckCurrentThread(void* self);

// Looks the request up in the thread's context.  src: reasoned name
extern "C" LookupResult* BSGraphics_Context_GetConstantBuffer(void* context, void* key, uint32_t flags);

// Resolves the request and fills in the value the context builds for it.
// src: reasoned name
LookupResult* BSGraphics_Renderer_GetShaderConstantGroup(void* self, void* key, uint32_t flags)
{
    BSGraphics_CheckCurrentThread(self);

    LookupResult* result = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, key, flags);

    if (result->source != NULL)
    {
        Context* context = static_cast<Context*>(BSGraphics_pContext);
        ValueSlot slot;
        context->vtable->build(context, result->source, 0, 4, 0, &slot.value);
        result->value = slot.value;
    }

    return result;
}
}   // namespace f4m_142803c80

// @f4 0x142803d10
// BSGraphics::Renderer::GetShaderConstantGroup   bsgraphicsrenderer.inl:1507
namespace f4m_142803d20 {
struct Result1;
struct Localm18;
class Type_146a8cb18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
Result1* BSGraphics_Context_GetConstantBuffer_2(unsigned __int64, unsigned __int64, unsigned int);

Result1* BSGraphics_Renderer_GetShaderConstantGroup_2(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	BSGraphics_CheckCurrentThread();
	Result1* r1 = BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, auiArg1, (unsigned int)auiArg2);
	unsigned __int64 v0 = r1->u0;
	if (v0)
	{
	BSGraphics_pContext->V14(v0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace f4m_142803d20

// @f4 0x142803e50
// ImageSpaceEffect::IsActive   imagespaceeffect.h:73
namespace f4m_142803e60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int ImageSpaceEffect_IsActive(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142803e60

// @f4 0x142803e60
// BSImagespaceShader::PostRender   bsimagespaceshader.h:71
namespace f4m_142803e70 {
class BSImagespaceShaderVatsTargetDebug;

void BSImagespaceShader_PostRender(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142803e70

// @f4 0x142803e70
// BSImagespaceShaderAlphaBlend::PostRender   bsimagespaceshaderalphablend.h:96
namespace f4m_142803e80 {
class BSImagespaceShaderAlphaBlend;

void BSImagespaceShaderAlphaBlend_PostRender(BSImagespaceShaderAlphaBlend*)
{
}
}   // namespace f4m_142803e80

// @f4 0x142803e80
// BSImagespaceShaderMap::PostRender   bsimagespaceshadermap.h:55
namespace f4m_142803e90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
struct BSImagespaceShaderMap
{
    void PostRender();
};

// src: PC_PDB_2019 0x142803e90
void BSImagespaceShaderMap::PostRender()
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803e90

// @f4 0x142803ed0
// BSImagespaceShaderNoiseNormalmap::PostRender   bsimagespaceshadernoise.h:120
namespace f4m_142803ee0 {
extern unsigned tls_index;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pContext;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* BSGraphics_pCurContext;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext  // src: CommonLibF4

namespace BSGraphics
{
// src: PDB 1.10.155
enum AlphaBlendWriteMode : int
{
    ALPHA_BLEND_WRITE_MODE_DISABLED = 0x0,
    ALPHA_BLEND_WRITE_MODE_RGB = 0x1,
    ALPHA_BLEND_WRITE_MODE_RGBA = 0x2,
    ALPHA_BLEND_WRITE_MODE_COUNT = 0xD,
    ALPHA_BLEND_WRITE_MODE_DEFAULT = 0x1,
};
}

// Per-renderer blend/dirty state, kept in sync through the shadow copy.
struct BSGraphicsRendererShadowState
{
    int uiDirty;                              // 0000
    char pad_0004[0xCC];
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 00D0  // src: PDB 1.10.155
};

// BSGraphics::Renderer  // src: PDB 1.10.155
struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

// BSImagespaceShaderNoiseNormalmap::PostRender  // src: PDB 1.10.155
// Restores the RGB write mode when the renderer left the blend state elsewhere.
void BSImagespaceShaderNoiseNormalmap_PostRender(void* thisPtr)
{
    BSGraphicsRendererShadowState* shadowState;
    if (BSGraphics_pCurContext != nullptr)
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pCurContext)->shadowState;
    else
        shadowState = &((BSGraphicsRenderer*)BSGraphics_pDefaultContext)->shadowState;

    if (shadowState->eAlphaBlendWriteMode != BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB)
    {
        shadowState->uiDirty |= 0x10;
        shadowState->eAlphaBlendWriteMode = BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB;
    }
}
}   // namespace f4m_142803ee0

// @f4 0x142803f20
// BSImagespaceShaderNoiseScrollAndBlend::PostRender   bsimagespaceshadernoise.h:79
namespace f4m_142803f30 {
struct ShaderSamplerState_142803f30 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803f30 {
    char unknown[0x1b70];
    ShaderSamplerState_142803f30 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803f30* BSGraphics_pCurContext;
extern ShaderRenderContext_142803f30* BSGraphics_pDefaultContext;

struct BSImagespaceShaderNoiseScrollAndBlend {
    void BSImagespaceShaderNoiseScrollAndBlend_PostRender();
};

void BSImagespaceShaderNoiseScrollAndBlend::BSImagespaceShaderNoiseScrollAndBlend_PostRender()
{
    ShaderRenderContext_142803f30* local = BSGraphics_pCurContext;
    ShaderSamplerState_142803f30& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(1);
}
}   // namespace f4m_142803f30

// @f4 0x142803f70
// BSImagespaceShader::PreRender   bsimagespaceshader.h:70
namespace f4m_142803f80 {
class BSImagespaceShaderVatsTargetDebug;

void BSImagespaceShader_PreRender(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142803f80

// @f4 0x142803f80
// BSImagespaceShaderAlphaBlend::PreRender   bsimagespaceshaderalphablend.h:93
namespace f4m_142803f90 {
class BSImagespaceShaderAlphaBlend;

void BSImagespaceShaderAlphaBlend_PreRender(BSImagespaceShaderAlphaBlend*)
{
}
}   // namespace f4m_142803f90

// @f4 0x142803f90
// BSImagespaceShaderCopyScaleBias::PreRender   bsimagespaceshadercopy.h:115
namespace f4m_142803fa0 {
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyScaleBias_PreRender(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}
}   // namespace f4m_142803fa0

// @f4 0x142803fb0
// BSImagespaceShaderCopyVisAlpha::PreRender   bsimagespaceshadercopy.h:146
namespace f4m_142803fc0 {
extern "C" void ImageSpaceTexture_SetClampMode(void* rcx, uint32_t edx);

void BSImagespaceShaderCopyVisAlpha_PreRender(void* rcx) {
    void* ptr_160 = *(void**)((uint8_t*)rcx + 0x160);
    void* ptr_8 = *(void**)((uint8_t*)ptr_160 + 0x8);
    uint32_t edx = 3;

    ImageSpaceTexture_SetClampMode(ptr_8, edx);
}
}   // namespace f4m_142803fc0

// @f4 0x142803fd0
// BSImagespaceShaderMap::PreRender   bsimagespaceshadermap.h:51
namespace f4m_142803fe0 {
struct ShaderSamplerState_142803fe0 {
    uint32_t dirtyFlags;
    char unknown[0xcc];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
};

struct ShaderRenderContext_142803fe0 {
    char unknown[0x1b70];
    ShaderSamplerState_142803fe0 samplerState;
};

extern __declspec(thread) ShaderRenderContext_142803fe0* BSGraphics_pCurContext;
extern ShaderRenderContext_142803fe0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderMap {
    void BSImagespaceShaderMap_PreRender();
};

void BSImagespaceShaderMap::BSImagespaceShaderMap_PreRender()
{
    ShaderRenderContext_142803fe0* local = BSGraphics_pCurContext;
    ShaderSamplerState_142803fe0& state = local ? local->samplerState : BSGraphics_pDefaultContext->samplerState;
    state.SetSamplerMode(2);
}
}   // namespace f4m_142803fe0

// @f4 0x142806400
// BSImagespaceShaderGammaCorrectResize::SetupGeometry   bsimagespaceshadergammacorrect.h:74
namespace f4m_142806410 {

struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderGammaCorrectResize {
    void BSImagespaceShaderGammaCorrectResize_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderGammaCorrectResize::BSImagespaceShaderGammaCorrectResize_SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &DAT_146722240.x;
    float* scale = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    scale[0] = DAT_143850cb8;
    scale[1] = DAT_143850cbc;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142806410

// @f4 0x142806560
// BSImagespaceShaderHUDGlassClear::SetupGeometry   bsimagespaceshaderhudglass.h:202
namespace f4m_142806570 {
class BSImagespaceShaderHUDGlassClear;

void BSImagespaceShaderHUDGlassClear_SetupGeometry(BSImagespaceShaderHUDGlassClear*)
{
}
}   // namespace f4m_142806570

// @f4 0x142806570
// BSImagespaceShaderHUDGlassMarkers::SetupGeometry   bsimagespaceshaderhudglass.h:159
namespace f4m_142806580 {
struct MarkerColor {
  float r, g, b, a;
};
struct MarkerLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  MarkerColor &at(unsigned char offset) {
    return *reinterpret_cast<MarkerColor *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct MarkerBindings {
  char header[0x14];
  unsigned textureDirty;
  DirtyMask stateDirty;
  char rasterState[0x3a0 - 0x1c];
  unsigned textureMode[16];

  void *textures[16];
  unsigned minMip[16];
  char otherBindings[0x630 - 0x4a0];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct MarkerRenderer {
  char rendererData[0x1b70];
  MarkerBindings bindings;
};

extern MarkerRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) MarkerRenderer *BSGraphics_pCurContext;
extern MarkerLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern MarkerColor DAT_146722240, DAT_146722200;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_2(MarkerRenderer *, MarkerLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer(MarkerRenderer *, MarkerLayout *, unsigned);

static inline MarkerBindings &currentBindings() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.buffer, 0);
}

struct MarkerTexture {
  void *view;
  char resource[0x34];
  unsigned char currentMipLevel;
};
struct BSRenderPass;
struct BSImagespaceShaderHUDGlassMarkers {
  char shaderState[0x240];
  MarkerTexture *texture;
  float scale[2];
  MarkerColor color;
  void SetupGeometry(BSRenderPass *pass);
};

// src: RTTI BSImagespaceShaderHUDGlassMarkers, geometry setup virtual.
void BSImagespaceShaderHUDGlassMarkers::SetupGeometry(BSRenderPass *pass) {
  MarkerLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, layout, 2);
  mapConstants(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &pixel = *BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
  mapConstants(pixel);
  unsigned char slot = BSShader_pCurrentVertexShader->offsets[16];
  MarkerColor &uv = slot != 255 ? vertex.at(slot) : DAT_146722200;
  uv.r = scale[0];
  uv.g = scale[1];
  slot = BSShader_pCurrentPixelShader->offsets[0];
  MarkerColor &color = slot != 255 ? pixel.at(slot) : DAT_146722240;
  color.r = this->color.r;
  color.g = this->color.g;
  color.b = this->color.b;
  color.a = this->color.a;
  BSGraphics_CheckCurrentThread();
  unmapConstants(vertex);
  unmapConstants(pixel);
  BSGraphics_CheckCurrentThread();
  MarkerBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  MarkerBindings &mode = currentBindings();
  if (mode.textureMode[0] != 1) {
    mode.stateDirty.set(0);
    mode.textureMode[0] = 1;
  }
  MarkerTexture *value = texture;
  const unsigned slotIndex = 0;
  void *resource = value ? value->view : 0;
  MarkerBindings &pipeline = currentBindings();
  if (pipeline.textures[slotIndex] != resource) {
    pipeline.textureDirty |= 1u << slotIndex;
    pipeline.textures[slotIndex] = resource;
    if (value && pipeline.minMip[slotIndex] != value->currentMipLevel) {
      pipeline.minMip[slotIndex] = value->currentMipLevel;
      pipeline.stateDirty.set(slotIndex);
    }
  }
}
}   // namespace f4m_142806580

// @f4 0x142806830
// BSImagespaceShaderSSLRBlurH::SetupGeometry   bsimagespaceshadersslrblur.h:114
namespace f4m_142806840 {
class BSImagespaceShaderSSLRBlurH;

void BSImagespaceShaderSSLRBlurH_SetupGeometry(BSImagespaceShaderSSLRBlurH*)
{
}
}   // namespace f4m_142806840

// @f4 0x142806840
// BSImagespaceShaderSSLRBlurV::SetupGeometry   bsimagespaceshadersslrblur.h:193
namespace f4m_142806850 {
class BSImagespaceShaderSSLRBlurV;

void BSImagespaceShaderSSLRBlurV_SetupGeometry(BSImagespaceShaderSSLRBlurV*)
{
}
}   // namespace f4m_142806850

// @f4 0x142806850
// BSImagespaceShaderSSLRPrepass::SetupGeometry   bsimagespaceshadersslrprepass.h:168
namespace f4m_142806860 {
class BSImagespaceShaderSSLRPrepass;

void BSImagespaceShaderSSLRPrepass_SetupGeometry(BSImagespaceShaderSSLRPrepass*)
{
}
}   // namespace f4m_142806860

// @f4 0x142806860
// BSImagespaceShaderSSLRRaytracing::SetupGeometry   bsimagespaceshadersslrraytracing.h:164
namespace f4m_142806870 {
class BSImagespaceShaderSSLRRaytracing;

void BSImagespaceShaderSSLRRaytracing_SetupGeometry(BSImagespaceShaderSSLRRaytracing*)
{
}
}   // namespace f4m_142806870

// @f4 0x142807730
// BSImagespaceShaderVLSSliceScatterInterp::SetupGeometry   bsimagespaceshadervls.h:692
namespace f4m_142807740 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceScatterInterp {
    void BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceScatterInterp::BSImagespaceShaderVLSSliceScatterInterp_SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 512.0f;
        size[1] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142807740

// @f4 0x1428081d0
// BSImagespaceShaderVLSSliceStencil::SetupGeometry   bsimagespaceshadervls.h:283
namespace f4m_1428081e0 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct BSImagespaceShaderVLSSliceStencil {
    void BSImagespaceShaderVLSSliceStencil_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();

void BSImagespaceShaderVLSSliceStencil::BSImagespaceShaderVLSSliceStencil_SetupGeometry(uint32_t)
{
    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    uint8_t index = BSShader_pCurrentPixelShader->GetParameterIndex(0);
    if (index != UINT8_MAX) {
        float* size = slot->constants + index;
        size[0] = 0.0f;
        size[1] = 0.0f;
        size[2] = 512.0f;
        size[3] = 128.0f;
    }

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_1428081e0

// @f4 0x142808310
// BSImagespaceShaderCopyShadowMapToArray::SetupTechnique   bsimagespaceshadercopy.h:444
namespace f4m_142808320 {
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyShadowMapToArray_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808320

// @f4 0x142808330
// BSImagespaceShaderCopyStencil::SetupTechnique   bsimagespaceshadercopy.h:286
namespace f4m_142808340 {
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyStencil_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808340

// @f4 0x142808350
// BSImagespaceShaderCopyWaterMask::SetupTechnique   bsimagespaceshadercopy.h:364
namespace f4m_142808360 {
void* BSShader_BeginTechnique(void* object, void* a, void* b, void* c, uint32_t d);

// Calls BSShader_BeginTechnique with every other argument zero.
void* BSImagespaceShaderCopyWaterMask_SetupTechnique(void* object)
{
    return BSShader_BeginTechnique(object, 0, 0, 0, 0);
}
}   // namespace f4m_142808360

// @f4 0x142808370
// BSImagespaceShaderDownsampleDepth::SetupTechnique   bsimagespaceshadercopy.h:222
namespace f4m_142808380 {
struct ShaderState_142808380 {
    unsigned dirtyFlags;
    char unknown[0xcc];
    unsigned samplerMode;
};

struct ShaderContext_142808380 {
    char unknown[0x1b70];
    ShaderState_142808380 state;
};

struct BSImagespaceShaderDownsampleDepth;
bool BSShader_BeginTechnique(BSImagespaceShaderDownsampleDepth*, unsigned, unsigned, unsigned, unsigned);
extern __declspec(thread) ShaderContext_142808380* BSGraphics_pCurContext;
extern ShaderContext_142808380* BSGraphics_pDefaultContext;
extern unsigned BSImagespaceShader_kAlphaBlendWriteMode;

struct BSImagespaceShaderDownsampleDepth {
    bool BSImagespaceShaderDownsampleDepth_SetupTechnique();
};

bool BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth_SetupTechnique()
{
    const bool active = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (active) {
        ShaderState_142808380& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        const unsigned mode = BSImagespaceShader_kAlphaBlendWriteMode;
        if (state.samplerMode != mode) {
            state.dirtyFlags |= 0x10;
            state.samplerMode = mode;
        }
    }
    return active;
}
}   // namespace f4m_142808380

// @f4 0x1428083e0
// BSImagespaceShaderSSLRBlurH::SetupTechnique   bsimagespaceshadersslrblur.h:69
namespace f4m_1428083f0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

struct ContextMethods {
    void* deviceMethods[7];
    void (*VSSetConstantBuffers)(void*, unsigned, unsigned, void**);
    void* shaderMethods[7];
    void (*Unmap)(void*, void*, unsigned);
};
struct DeviceContext {
    ContextMethods* methods;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};
struct VertexShaderInfo {
    unsigned char shaderData[0x69];
    unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern VertexShaderInfo* BSShader_pCurrentVertexShader;
extern void* BSShader_pCurrentPixelShader;
extern char BSGraphics_gRenderer;
extern float DAT_146722200[];

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShader;
extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_2(void* self, void* apShader, int aeLevel);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* self);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* self);
extern void BSGraphics_CheckCurrentThread();

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428083f0
bool BSImagespaceShaderSSLRBlurH::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 5, false);
        if (BSShader_pCurrentVertexShader->constantIndex != 0xff) {
            ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup_2(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
            unsigned char index = BSShader_pCurrentVertexShader->constantIndex;
            float* constants = index != 0xff ? group->data + index : DAT_146722200;
            constants[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            constants[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            BSGraphics_CheckCurrentThread();
            if (group->buffer)
                BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
            BSGraphics_CheckCurrentThread();
            RenderPassState& state = CurrentPassState();
            if (group->buffer != state.geometryConstantBuffer) {
                BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
                state.geometryConstantBuffer = group->buffer;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428083f0

// @f4 0x142808690
// BSImagespaceShaderSSLRBlurV::SetupTechnique   bsimagespaceshadersslrblur.h:162
namespace f4m_1428086a0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xa8 - 0x1c];
    unsigned int depthMode;
    unsigned char depthState[0xc8 - 0xac];
    unsigned int blendMode;
    unsigned char blendState[4];
    unsigned int writeMode;
    unsigned char pipelineBindings[0x360 - 0xd4];
    unsigned addressMode[16];
    unsigned filterMode[16];
    unsigned char otherBindings[0x620 - 0x3e0];
    void* geometryConstantBuffer;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;
extern void* BSShader_pCurrentPixelShader;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;

class BSShader;
extern bool BSShader_BeginTechnique(BSShader* self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* self, unsigned int aStage, int aRenderTarget, bool aCopy);

class BSShader {
public:
    virtual void Destroy();
    unsigned char shaderData[0x110];
};
class BSImagespaceShader : public BSShader {
public:
    unsigned char effectData[0x118];
};
class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    virtual bool SetupTechnique(unsigned int);
};

// src: PC_PDB_2019 0x1428086a0
bool BSImagespaceShaderSSLRBlurV::SetupTechnique(unsigned int)
{
    bool success = BSShader_BeginTechnique(this, 0, 0, 0, 0);
    if (!BSShader_pCurrentPixelShader)
        return success;
    {
        {
            RenderPassState& state = CurrentPassState();
            if (state.depthMode != 0) {
                state.dirty |= 4;
                state.depthMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.blendMode != 0) {
                state.dirty |= 0x10;
                state.blendMode = 0;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.writeMode != 2) {
                state.dirty |= 0x10;
                state.writeMode = 2;
            }
        }
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 6, false);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 5, false);
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[0] != 0) {
                state.samplerDirty |= 1;
                state.addressMode[0] = 0;
            }
            if (state.filterMode[0] != 1) {
                state.samplerDirty |= 1;
                state.filterMode[0] = 1;
            }
        }
        {
            RenderPassState& state = CurrentPassState();
            if (state.addressMode[1] != 0) {
                state.samplerDirty |= 2;
                state.addressMode[1] = 0;
            }
            if (state.filterMode[1] != 1) {
                state.samplerDirty |= 2;
                state.filterMode[1] = 1;
            }
        }
    }
    return success;
}
}   // namespace f4m_1428086a0

// @f4 0x142808830
// BSImagespaceShaderSSLRPrepass::SetupTechnique   bsimagespaceshadersslrprepass.h:84
namespace f4m_142808840 {
// Sets up the render state for an image-space pass: fills the pass's pixel constants
// (target size, a screen value and three fixed colour rows), binds the constant buffer
// and sets the depth, stencil, raster and sampler states the pass needs.

struct ShaderLayout {
    uint8_t header[0x58];
    uint8_t sizeSlot;
    uint8_t colorSlotA;
    uint8_t colorSlotB;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Device;
struct DeviceOps {
    void* methods[15];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x14];
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint32_t stencilMode;
    uint32_t unkB0;
    uint32_t stencilRef;
    uint8_t unkB8[0x10];
    uint32_t alphaBlend;
    uint32_t unkCC;
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    uint8_t unk3E0[0x258];
    void* pixelBuffers[3];

    void SetDepthMode(uint32_t mode)
    {
        if (depthMode != mode) {
            dirty |= 4;
            depthMode = mode;
        }
    }
    void SetStencil(uint32_t mode, uint32_t ref)
    {
        if (stencilMode != mode || stencilRef != ref) {
            dirty |= 4;
            stencilMode = mode;
            stencilRef = ref;
        }
    }
    void SetAlphaBlend(uint32_t mode)
    {
        if (alphaBlend != mode) {
            dirty |= 0x10;
            alphaBlend = mode;
        }
    }
    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

struct Float2 {
    float x;
    float y;
};

struct ScreenInfo {
    uint8_t unk000[0x170];
    Float2 value;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern ScreenInfo* BSShaderManager_spCamera;
extern uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;
extern float DAT_1438c9d88;
extern float DAT_1438c9db8;
extern float DAT_1438c9dd0;
extern float DAT_1438c9de8;
extern float DAT_1438c9e00;
extern float DAT_1438c9e30;
extern float DAT_1438c9da0;
extern float DAT_1438c9e18;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup(void* owner, ShaderLayout* layout, uint32_t index);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* target);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* target);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureDepth(void* target, uint32_t a, uint32_t b);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* target);

static inline RenderState& State()
{
    if (BSGraphics_pCurContext)
        return BSGraphics_pCurContext->state;
    return BSGraphics_pDefaultContext->state;
}

bool BSImagespaceShaderSSLRPrepass_SetupTechnique(void* pass)
{
    bool ready = BSShader_BeginTechnique(pass, 0, 0, 0, 0);
    if (ready)
        State().SetRasterMode(BSImagespaceShader_kAlphaBlendWriteMode);
    if (BSShader_pCurrentPixelShader) {
        ConstantGroup* group = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
        if (BSShader_pCurrentPixelShader->sizeSlot != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->sizeSlot];
            c[0] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager);
            c[1] = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager);
            float y = BSShaderManager_spCamera->value.y;
            c[2] = BSShaderManager_spCamera->value.x;
            c[3] = y;
        }
        if (BSShader_pCurrentPixelShader->colorSlotA != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotA];
            c[0] = DAT_1438c9d88;
            c[1] = DAT_1438c9db8;
            c[2] = DAT_1438c9dd0;
            c[3] = DAT_1438c9de8;
        }
        if (BSShader_pCurrentPixelShader->colorSlotB != 0xff) {
            float* c = &group->data[BSShader_pCurrentPixelShader->colorSlotB];
            c[0] = DAT_1438c9e00;
            c[1] = DAT_1438c9e30;
            c[2] = DAT_1438c9da0;
            c[3] = DAT_1438c9e18;
        }
        BSGraphics_CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, group->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = State();
        if (group->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, group);
            state.pixelBuffers[0] = group->buffer;
        }
        State().SetDepthMode(0);
        State().SetAlphaBlend(0);
        State().SetRasterMode(2);
        BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 0, 1);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1b, 0);
        BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1d, 0);
        State().SetSampler(0, 0, 0);
        State().SetSampler(1, 0, 0);
        State().SetSampler(2, 0, 2);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        State().SetDepthMode(0);
        State().SetStencil(0xc, 0);
    }
    return ready;
}
}   // namespace f4m_142808840

// @f4 0x142808cc0
// BSImagespaceShaderSSLRRaytracing::SetupTechnique   bsimagespaceshadersslrraytracing.h:82
namespace f4m_142808cd0 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_142808cd0
{
    uint32_t dirtyFlags;           // 0x000
    uint32_t unk004[5];                  // 0x004
    uint32_t samplerChangedMask;           // 0x018
    uint8_t unk01c[0xa8 - 0x1c];
    uint32_t unk0a8;                     // 0x0a8 (flag 4)
    uint8_t unk0ac[0xc8 - 0xac];
    uint32_t unk0c8;                     // 0x0c8 (flag 0x10)
    uint32_t unk0cc;                     // 0x0cc
    uint32_t unk0d0;                     // 0x0d0 (flag 0x10)
    uint8_t unk0d4[0x360 - 0xd4];
    uint32_t samplerWrapModes[16];    // 0x360
    uint32_t samplerFilters[16];     // 0x3a0
    uint8_t unk3e0[0x638 - 0x3e0];
    void* activeShader;                 // 0x638
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_142808cd0
{
    uint8_t unk0000[0x1b70];
    ShadowState_142808cd0 stateBlock;     // 0x1b70
};

// A compiled shader with its constant buffer.
struct ShaderProgram
{
    void* shader;                        // 0x00
    float* constants;                    // 0x08
};

// The device context the renderer issues its calls through.
class RendererDeviceContext
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void SetShader(void* shader, void* classInstances);              // 0x78
    virtual void SetConstants(int start, int count, ShaderProgram* program); // 0x80
};

// The pass's shader description: the constant slot of each parameter group.
struct PassShaderInfo
{
    uint8_t unk00[0x58];
    uint8_t viewportSlot;                // 0x58
    uint8_t colorScaleSlot;              // 0x59
    uint8_t colorBiasSlot;               // 0x5a
};

// The camera's near and far planes.
struct RenderCameraState
{
    uint8_t unk000[0x170];
    float nearPlane;                     // 0x170
    float farPlane;                      // 0x174
};

extern __declspec(thread) RenderContext_142808cd0* BSGraphics_pCurContext;
extern __declspec(thread) RendererDeviceContext* BSGraphics_pContext;
extern RenderContext_142808cd0* BSGraphics_pDefaultContext;

extern const uint32_t BSImagespaceShader_kAlphaBlendWriteMode;
extern PassShaderInfo* BSShader_pCurrentPixelShader;
extern RenderCameraState* BSShaderManager_spCamera;
extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern const float DAT_1438c9d88;
extern const float DAT_1438c9db8;
extern const float DAT_1438c9dd0;
extern const float DAT_1438c9de8;
extern const float DAT_1438c9e00;
extern const float DAT_1438c9e30;
extern const float DAT_1438c9da0;
extern const float DAT_1438c9e18;

bool BSShader_BeginTechnique(void* pass, void* arg1, void* arg2, void* arg3, int flags);
ShaderProgram* BSGraphics_Renderer_GetShaderConstantGroup(void* cache, PassShaderInfo* info, int flags);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(void* state);
uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(void* state);
void BSGraphics_CheckCurrentThread();
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* state, int slot, int mode, int flags);

static inline ShadowState_142808cd0* GetShadowState()
{
    RenderContext_142808cd0* context = BSGraphics_pCurContext;
    return context != NULL ? &context->stateBlock : &BSGraphics_pDefaultContext->stateBlock;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

static inline void SetShadowStateC8(uint32_t value)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->unk0c8 != value)
    {
        state->dirtyFlags |= 0x10;
        state->unk0c8 = value;
    }
}

static inline void SetShadowStateD0(const uint32_t& value)
{
    ShadowState_142808cd0* state = GetShadowState();
    const uint32_t mode = value;
    if (state->unk0d0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unk0d0 = mode;
    }
}

static inline void SetSampler(uint32_t slot, uint32_t addressMode, uint32_t filterMode)
{
    ShadowState_142808cd0* state = GetShadowState();
    if (state->samplerWrapModes[slot] != addressMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerWrapModes[slot] = addressMode;
    }
    if (state->samplerFilters[slot] != filterMode)
    {
        state->samplerChangedMask |= 1 << slot;
        state->samplerFilters[slot] = filterMode;
    }
}

// Sets up the pass: its rasterizer state, the shader and its constants
// (viewport size, camera planes, color scale and bias), and the samplers.
bool BSImagespaceShaderSSLRRaytracing_SetupTechnique(void* pass)
{
    const bool ready = BSShader_BeginTechnique(pass, NULL, NULL, NULL, 0);
    if (ready)
        SetShadowStateD0(BSImagespaceShader_kAlphaBlendWriteMode);

    if (BSShader_pCurrentPixelShader == NULL)
        return ready;

    ShaderProgram* program = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
    const uint8_t viewportSlot = BSShader_pCurrentPixelShader->viewportSlot;
    if (viewportSlot != 0xff)
    {
        float* values = &program->constants[viewportSlot];
        values[0] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager));
        values[1] = static_cast<float>(BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager));
        const RenderCameraState* camera = BSShaderManager_spCamera;
        const float nearPlane = camera->nearPlane;
        const float farPlane = camera->farPlane;
        values[2] = nearPlane;
        values[3] = farPlane;
    }
    const uint8_t colorScaleSlot = BSShader_pCurrentPixelShader->colorScaleSlot;
    if (colorScaleSlot != 0xff)
    {
        float* values = &program->constants[colorScaleSlot];
        values[0] = DAT_1438c9d88;
        values[1] = DAT_1438c9db8;
        values[2] = DAT_1438c9dd0;
        values[3] = DAT_1438c9de8;
    }
    const uint8_t colorBiasSlot = BSShader_pCurrentPixelShader->colorBiasSlot;
    if (colorBiasSlot != 0xff)
    {
        float* values = &program->constants[colorBiasSlot];
        values[0] = DAT_1438c9e00;
        values[1] = DAT_1438c9e30;
        values[2] = DAT_1438c9da0;
        values[3] = DAT_1438c9e18;
    }

    BSGraphics_CheckCurrentThread();
    if (program->shader != NULL)
        BSGraphics_pContext->SetShader(program->shader, NULL);
    BSGraphics_CheckCurrentThread();

    ShadowState_142808cd0* state = GetShadowState();
    if (program->shader != state->activeShader)
    {
        BSGraphics_pContext->SetConstants(0, 1, program);
        state->activeShader = program->shader;
    }

    SetShadowStateA8(0);
    SetShadowStateC8(0);
    SetShadowStateD0(2);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 0, 40, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 1, 4, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 2, 8, 0);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 3, 2, 0);
    SetSampler(0, 0, 0);
    SetSampler(1, 0, 2);
    SetSampler(2, 0, 0);
    SetSampler(3, 0, 2);
    return ready;
}
}   // namespace f4m_142808cd0
