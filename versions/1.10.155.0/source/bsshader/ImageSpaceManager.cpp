#include <math.h>
#include <string.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bssafesleep.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectambientocclusion.h"
#include "bsshader/imagespaceeffectblur.h"
#include "bsshader/imagespaceeffectblurcs.h"
#include "bsshader/imagespaceeffectbokehdepthoffield.h"
#include "bsshader/imagespaceeffectdepthoffield.h"
#include "bsshader/imagespaceeffectdepthoffieldsplitscreen.h"
#include "bsshader/imagespaceeffectfullscreencolor.h"
#include "bsshader/imagespaceeffectgethit.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/imagespaceeffecthdrcs.h"
#include "bsshader/imagespaceeffecthudglass.h"
#include "bsshader/imagespaceeffectmap.h"
#include "bsshader/imagespaceeffectmodmenu.h"
#include "bsshader/imagespaceeffectmotionblur.h"
#include "bsshader/imagespaceeffectnoise.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectpipboyscreen.h"
#include "bsshader/imagespaceeffectradialblur.h"
#include "bsshader/imagespaceeffectrainsplash.h"
#include "bsshader/imagespaceeffectrefraction.h"
#include "bsshader/imagespaceeffectscalableambientobscurance.h"
#include "bsshader/imagespaceeffectscalableambientobscurancecs.h"
#include "bsshader/imagespaceeffectsunbeams.h"
#include "bsshader/imagespaceeffecttemporalaa.h"
#include "bsshader/imagespaceeffectupsampledynamicresolution.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bsshader/imagespaceeffectvls.h"
#include "bsshader/imagespaceeffectwaterdisplacement.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "bsshader/shaders/bsimagespaceshaderalphablend.h"
#include "bsshader/shaders/bsimagespaceshaderambientocclusion.h"
#include "bsshader/shaders/bsimagespaceshaderambientocclusionblur.h"
#include "bsshader/shaders/bsimagespaceshaderblur.h"
#include "bsshader/shaders/bsimagespaceshaderblurcs.h"
#include "bsshader/shaders/bsimagespaceshaderbokehdepthoffield.h"
#include "bsshader/shaders/bsimagespaceshadercopy.h"
#include "bsshader/shaders/bsimagespaceshaderdepthoffield.h"
#include "bsshader/shaders/bsimagespaceshaderdoublevision.h"
#include "bsshader/shaders/bsimagespaceshaderfullscreencolor.h"
#include "bsshader/shaders/bsimagespaceshaderfxaa.h"
#include "bsshader/shaders/bsimagespaceshadergammacorrect.h"
#include "bsshader/shaders/bsimagespaceshaderhdr.h"
#include "bsshader/shaders/bsimagespaceshaderhdrcs.h"
#include "bsshader/shaders/bsimagespaceshaderhudglass.h"
#include "bsshader/shaders/bsimagespaceshaderlensflare.h"
#include "bsshader/shaders/bsimagespaceshaderlocalmap.h"
#include "bsshader/shaders/bsimagespaceshadermap.h"
#include "bsshader/shaders/bsimagespaceshadermodmenu.h"
#include "bsshader/shaders/bsimagespaceshadermotionblur.h"
#include "bsshader/shaders/bsimagespaceshadernoise.h"
#include "bsshader/shaders/bsimagespaceshaderpipboyscreen.h"
#include "bsshader/shaders/bsimagespaceshaderradialblur.h"
#include "bsshader/shaders/bsimagespaceshaderrainsplash.h"
#include "bsshader/shaders/bsimagespaceshaderrefraction.h"
#include "bsshader/shaders/bsimagespaceshadersaoblur.h"
#include "bsshader/shaders/bsimagespaceshadersaoblurcs.h"
#include "bsshader/shaders/bsimagespaceshadersaocameraz.h"
#include "bsshader/shaders/bsimagespaceshadersaocamerazandmipscs.h"
#include "bsshader/shaders/bsimagespaceshadersaocamerazcs.h"
#include "bsshader/shaders/bsimagespaceshadersaominify.h"
#include "bsshader/shaders/bsimagespaceshadersaominifycs.h"
#include "bsshader/shaders/bsimagespaceshadersaomipscs.h"
#include "bsshader/shaders/bsimagespaceshadersaorawao.h"
#include "bsshader/shaders/bsimagespaceshadersaorawaocs.h"
#include "bsshader/shaders/bsimagespaceshadersaorawaoeditor.h"
#include "bsshader/shaders/bsimagespaceshadersslrblur.h"
#include "bsshader/shaders/bsimagespaceshadersslrprepass.h"
#include "bsshader/shaders/bsimagespaceshadersslrraytracing.h"
#include "bsshader/shaders/bsimagespaceshadersunbeams.h"
#include "bsshader/shaders/bsimagespaceshadertemporalaa.h"
#include "bsshader/shaders/bsimagespaceshadertemporalaapipboy.h"
#include "bsshader/shaders/bsimagespaceshaderupsampledynamicresolution.h"
#include "bsshader/shaders/bsimagespaceshadervatstarget.h"
#include "bsshader/shaders/bsimagespaceshadervls.h"
#include "bsshader/shaders/bsimagespaceshaderwaterdisplacement.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsshader\\ImageSpaceShaderParam.h"
#undef BS_FILE
#define BS_FILE "ImageSpaceManager.cpp"
namespace BSGraphics { extern BSGraphics::RenderTargetManager gRenderTargetManager; }
namespace DirectX { namespace PackedVector { unsigned short XMConvertFloatToHalf(float Value); } }
namespace { extern ImageSpaceData PushedData; }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
extern MEM_CONTEXT etMemContextS;
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
namespace BSResource {
ErrorCode GetOrCreateStream(const char *apNameText, BSTSmartPointer<Stream> &arspStream, bool abWritable, Location *apLocation);
}
namespace BSGraphics {
extern Renderer gRenderer;
}

ImageSpaceBaseData ImageSpaceManager::kInitBaseData;
BSReadWriteLock ImageSpaceManager::kBaseDataLock;

ImageSpaceManager::~ImageSpaceManager() {
    Shutdown();
}

void ImageSpaceManager::Initialize() {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 171);
    if (!bIsReady) {
        InitEffects();
        InitGeometry();
        bIsReady = true;
        for (int i = 0; i < 72; ++i) {
            ImageSpaceEffect *peffect = pEffectList.GetAt(i);
            if (peffect)
                peffect->Setup(this, 0);
        }
        {
            AutoMemContext freeContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 40);
            delete[] BSImagespaceShader::DefaultParam.pfVertexConstantGroup;
            delete[] BSImagespaceShader::DefaultParam.pfPixelConstantGroup;
        }
        kRefractionTint.Set(0.0f, 0.0f, 0.0f, 0.3f);
        BSmemset(&kInitBaseData, 0, 88);
        kInitBaseData.fHDRDataA[6] = 1.0f;
        pBaseData = &kInitBaseData;
        ResetToBaseData();
        for (int j = 0; j < 4; ++j) {
            LUTData.pTextureA[j] = 0;
            LUTData.fWeightA[j] = 0.0f;
        }
        iMainTarget = 1;
        iSwapTarget = 2;
    } else {
        return;
    }
}

void ImageSpaceManager::InitEffects() {
    AutoMemContext tempMemContext43(MC_RENDER_IMAGESPACE, true, "ImageSpaceManager.cpp", 214);

    AddEffect(EFFECT_REFRACTION, new ImageSpaceEffectRefraction);
    AddEffect(EFFECT_GETHIT, new ImageSpaceEffectGetHit);
    AddEffect(EFFECT_SHADER_GAMMA_CORRECT_LUT, new BSImagespaceShaderGammaCorrectLUT);
    AddEffect(EFFECT_SHADER_FXAA, new BSImagespaceShaderFXAA);
    AddEffect(EFFECT_HDR, new ImageSpaceEffectHDR);
    AddEffect(EFFECT_HDR_CS, new ImageSpaceEffectHDRCS);
    AddEffect(EFFECT_DEPTH_OF_FIELD, new ImageSpaceEffectDepthOfField);
    AddEffect(EFFECT_DEPTH_OF_FIELD_SPLIT_SCREEN, new ImageSpaceEffectDepthOfFieldSplitScreen);

    AddEffect(EFFECT_BOKEH_DEPTH_OF_FIELD, new ImageSpaceEffectBokehDepthOfField);

    AddEffect(EFFECT_FULLSCREEN_BLUR, new ImageSpaceEffectFullScreenBlur);
    AddEffect(EFFECT_RADIAL_BLUR, new ImageSpaceEffectRadialBlur);
    AddEffect(EFFECT_ENDOFFRAME_END, new ImageSpaceEffectMap);
    AddEffect(EFFECT_WATER_DISPLACEMENT, new ImageSpaceEffectWaterDisplacement);
    AddEffect(EFFECT_NOISE, new ImageSpaceEffectNoise);
    AddEffect(EFFECT_PIPBOY_SCREEN, new ImageSpaceEffectPipboyScreen);
    AddEffect(EFFECT_HUD_GLASS, new ImageSpaceEffectHUDGlass);
    AddEffect(EFFECT_VATS_TARGET, new ImageSpaceEffectVatsTarget);
    AddEffect(EFFECT_MOD_MENU, new ImageSpaceEffectModMenu);
    AddEffect(EFFECT_AO, new ImageSpaceEffectAmbientOcclusion);
    AddEffect(EFFECT_SAO, new ImageSpaceEffectScalableAmbientObscurance);
    AddEffect(EFFECT_SAO_CS, new ImageSpaceEffectScalableAmbientObscuranceCS);
    ImageSpaceEffectScalableAmbientObscuranceCS::Init();
    AddEffect(EFFECT_MOTIONBLUR, new ImageSpaceEffectMotionBlur);
    AddEffect(EFFECT_SUNBEAMS, new ImageSpaceEffectSunbeams);
    AddEffect(EFFECT_FULLSCREEN_COLOR, new ImageSpaceEffectFullScreenColor);
    AddEffect(EFFECT_TEMPORAL_AA, new ImageSpaceEffectTemporalAA);
    AddEffect(EFFECT_UPSAMPLE_DYNAMIC_RESOLUTION, new ImageSpaceEffectUpsampleDynamicResolution);

    AddEffect(EFFECT_RAINSPLASH, new ImageSpaceEffectRainSplash);

    AddEffect(EFFECT_VLS_LIGHT, new ImageSpaceEffectVLSLight);
    AddEffect(EFFECT_VLS, new ImageSpaceEffectVLS);

    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *pblur = new ImageSpaceEffectBlur;
        pblur->SetRadius(i + 1);
        pblur->SetBrightPass(false);
        pEffectList.SetAt(EFFECT_BLUR_START + i, pblur);

        pblur = new ImageSpaceEffectBlur;
        pblur->SetRadius(i + 1);
        pblur->SetBrightPass(true);
        pEffectList.SetAt(EFFECT_BRIGHTPASS_BLUR3 + i, pblur);

        pblur = new ImageSpaceEffectBlur;
        pblur->SetRadius(i + 1);
        pblur->SetBrightPass(false);
        pblur->SetHDRPass(false);
        pEffectList.SetAt(EFFECT_NONHDR_BLUR3 + i, pblur);
    }

    for (int i = 0; i < 7; ++i) {
        ImageSpaceEffectBlur *pblur = new ImageSpaceEffectBlur;
        pblur->SetRadius(i + 1);
        pblur->SetBrightPass(false);
        pblur->SetComputeShader(true);
        pEffectList.SetAt(EFFECT_BLUR_CS_START + i, pblur);

        pblur = new ImageSpaceEffectBlur;
        pblur->SetRadius(i + 1);
        pblur->SetBrightPass(true);
        pblur->SetComputeShader(true);
        pEffectList.SetAt(EFFECT_BRIGHTPASS_BLUR3_480x270CS + i, pblur);
    }

    ImageSpaceEffectBlurCS *pblurcs = new ImageSpaceEffectBlurCS;
    pblurcs->SetRadius(7);
    pblurcs->SetBrightPass(true);
    pblurcs->SetBlurWidth(320);
    pblurcs->SetBlurHeight(180);
    pEffectList.SetAt(EFFECT_BRIGHTPASS_HDR_BLUR15_320x180CS, pblurcs);

    pblurcs = new ImageSpaceEffectBlurCS;
    pblurcs->SetRadius(7);
    pblurcs->SetBrightPass(true);
    pblurcs->SetBlurWidth(480);
    pblurcs->SetBlurHeight(270);
    pEffectList.SetAt(EFFECT_BRIGHTPASS_HDR_BLUR15_480x270CS, pblurcs);

    pblurcs = new ImageSpaceEffectBlurCS;
    pblurcs->SetRadius(7);
    pblurcs->SetBrightPass(true);
    pblurcs->SetBlurWidth(1024);
    pblurcs->SetBlurHeight(1024);
    pEffectList.SetAt(EFFECT_BRIGHTPASS_HDR_BLUR15_1024x1024CS, pblurcs);

    AddEffect(EFFECT_TOP_LEVEL_END, new BSImagespaceShaderCopy);
    AddEffect(EFFECT_SHADER_COPY_SCALE_BIAS, new BSImagespaceShaderCopyScaleBias);
    AddEffect(EFFECT_SHADER_COPY_VIS_ALPHA, new BSImagespaceShaderCopyVisAlpha);
    AddEffect(EFFECT_SHADER_REFRACTION, new BSImagespaceShaderRefraction);
    AddEffect(EFFECT_SHADER_DOUBLEVIS, new BSImagespaceShaderDoubleVision);
    AddEffect(EFFECT_SHADER_TEXTUREMASK, new BSImagespaceShaderTextureMask);
    AddEffect(EFFECT_SHADER_DEPTH_OF_FIELD, new BSImagespaceShaderDepthOfField);

    AddEffect(EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS1, new BSImagespaceShaderBokehDepthOfFieldPass1);
    AddEffect(EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS2, new BSImagespaceShaderBokehDepthOfFieldPass2);
    AddEffect(EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS3, new BSImagespaceShaderBokehDepthOfFieldPass3);
    AddEffect(EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS4, new BSImagespaceShaderBokehDepthOfFieldPass4);
    AddEffect(EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS4_FOGGED, new BSImagespaceShaderBokehDepthOfFieldPass4Fogged);

    AddEffect(EFFECT_SHADER_DISTANT_BLUR, new BSImagespaceShaderDistantBlur);
    AddEffect(EFFECT_SHADER_FULLSCREEN_COLOR, new BSImagespaceShaderFullScreenColor);
    AddEffect(EFFECT_SHADER_MAP, new BSImagespaceShaderMap);
    AddEffect(EFFECT_SHADER_RADIAL_BLUR, new BSImagespaceShaderRadialBlur);
    AddEffect(EFFECT_SHADER_RADIAL_BLUR_MED, new BSImagespaceShaderRadialBlurMedium);
    AddEffect(EFFECT_SHADER_RADIAL_BLUR_HIGH, new BSImagespaceShaderRadialBlurHigh);

    AddEffect(EFFECT_SHADER_GREYSCALE, new BSImagespaceShaderGreyScale);
    AddEffect(EFFECT_SHADER_DOWNSAMPLE_DEPTH, new BSImagespaceShaderDownsampleDepth);
    AddEffect(EFFECT_SHADER_COPY_STENCIL, new BSImagespaceShaderCopyStencil);
    AddEffect(EFFECT_SHADER_COPY_WATER_MASK, new BSImagespaceShaderCopyWaterMask);
    AddEffect(EFFECT_SHADER_COPY_SHADOWMAPTOARRAY, new BSImagespaceShaderCopyShadowMapToArray);

    AddEffect(EFFECT_SHADER_HDR_BLENDINSHADER_CINEMATIC, new BSImagespaceShaderHDRTonemapBlendCinematic);
    AddEffect(EFFECT_SHADER_HDR_BLENDINSHADER_CINEMATIC_FADE, new BSImagespaceShaderHDRTonemapBlendCinematicFade);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE16, new BSImagespaceShaderHDRDownSample16);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4, new BSImagespaceShaderHDRDownSample4);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE16LUM, new BSImagespaceShaderHDRDownSample16Lum);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4RGB2LUM, new BSImagespaceShaderHDRDownSample4RGB2Lum);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4_LIGHTADAPT, new BSImagespaceShaderHDRDownSample4LightAdapt);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4_LUMCLAMP, new BSImagespaceShaderHDRDownSample4LumClamp);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE16_LIGHTADAPT, new BSImagespaceShaderHDRDownSample16LightAdapt);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE16_LUMCLAMP, new BSImagespaceShaderHDRDownSample16LumClamp);

    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4CS, new BSImagespaceShaderHDRDownSample4CS);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE64RGB2LUMCS, new BSImagespaceShaderHDRDownSample64RGB2LumCS);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE4LUMCS, new BSImagespaceShaderHDRDownSample4LumCS);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE16LUMCS, new BSImagespaceShaderHDRDownSample16LumCS);
    AddEffect(EFFECT_SHADER_HDR_DOWNSAMPLE2_LIGHTADAPTCS, new BSImagespaceShaderHDRDownSample2LightAdaptCS);

    AddEffect(EFFECT_SHADER_BLUR_START, new BSImagespaceShaderBlur3);
    AddEffect(EFFECT_SHADER_BLUR5, new BSImagespaceShaderBlur5);
    AddEffect(EFFECT_SHADER_BLUR7, new BSImagespaceShaderBlur7);
    AddEffect(EFFECT_SHADER_BLUR9, new BSImagespaceShaderBlur9);
    AddEffect(EFFECT_SHADER_BLUR11, new BSImagespaceShaderBlur11);
    AddEffect(EFFECT_SHADER_BLUR13, new BSImagespaceShaderBlur13);
    AddEffect(EFFECT_SHADER_BLUR15, new BSImagespaceShaderBlur15);
    AddEffect(EFFECT_SHADER_HDR_BLURX15_320CS, new BSImagespaceShaderHDRBlurX15_320CS);
    AddEffect(EFFECT_SHADER_HDR_BLURX15_480CS, new BSImagespaceShaderHDRBlurX15_480CS);
    AddEffect(EFFECT_SHADER_HDR_BLURX15_1024CS, new BSImagespaceShaderHDRBlurX15_1024CS);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR_START, new BSImagespaceShaderNonHDRBlur3);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR5, new BSImagespaceShaderNonHDRBlur5);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR7, new BSImagespaceShaderNonHDRBlur7);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR9, new BSImagespaceShaderNonHDRBlur9);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR11, new BSImagespaceShaderNonHDRBlur11);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR13, new BSImagespaceShaderNonHDRBlur13);
    AddEffect(EFFECT_SHADER_NONHDR_BLUR15, new BSImagespaceShaderNonHDRBlur15);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR_START, new BSImagespaceShaderBrightPassBlur3);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR5, new BSImagespaceShaderBrightPassBlur5);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR7, new BSImagespaceShaderBrightPassBlur7);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR9, new BSImagespaceShaderBrightPassBlur9);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR11, new BSImagespaceShaderBrightPassBlur11);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR13, new BSImagespaceShaderBrightPassBlur13);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_BLUR15, new BSImagespaceShaderBrightPassBlur15);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_180CS, new BSImagespaceShaderBrightPassHDRBlurY15_180CS);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_270CS, new BSImagespaceShaderBrightPassHDRBlurY15_270CS);
    AddEffect(EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_1024CS, new BSImagespaceShaderBrightPassHDRBlurY15_1024CS);

    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_START, new BSImagespaceShaderWaterDisplacementClearSimulation);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_TEX_OFFSET, new BSImagespaceShaderWaterDisplacementTexOffset);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_WADING_RIPPLE, new BSImagespaceShaderWaterDisplacementWadingRipple);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_RAIN_RIPPLE, new BSImagespaceShaderWaterDisplacementRainRipple);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_WADING_HEIGHTMAP, new BSImagespaceShaderWaterWadingHeightmap);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_RAIN_HEIGHTMAP, new BSImagespaceShaderWaterRainHeightmap);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_BLEND_HEIGHTMAPS, new BSImagespaceShaderWaterBlendHeightmaps);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_SMOOTH_HEIGHTMAP, new BSImagespaceShaderWaterSmoothHeightmap);
    AddEffect(EFFECT_SHADER_WATER_DISPLACEMENT_NORMALS, new BSImagespaceShaderWaterDisplacementNormals);

    AddEffect(EFFECT_SHADER_NOISE_SCROLL_AND_BLEND, new BSImagespaceShaderNoiseScrollAndBlend);
    AddEffect(EFFECT_SHADER_NOISE_NORMALMAP, new BSImagespaceShaderNoiseNormalmap);

    AddEffect(EFFECT_SHADER_LOCAL_MAP, new BSImagespaceShaderLocalMap);
    AddEffect(EFFECT_SHADER_LOCAL_MAP_COMPANION, new BSImagespaceShaderLocalMapCompanion);

    AddEffect(EFFECT_SHADER_ALPHA_BLEND, new BSImagespaceShaderAlphaBlend);

    AddEffect(EFFECT_SHADER_PIPBOY_SCREEN, new BSImagespaceShaderPipboyScreen);
    AddEffect(EFFECT_SHADER_HUD_GLASS, new BSImagespaceShaderHUDGlass);
    AddEffect(EFFECT_SHADER_HUD_GLASS_DROPSHADOW, new BSImagespaceShaderHUDGlassDropShadow);
    AddEffect(EFFECT_SHADER_HUD_GLASS_BLURY, new BSImagespaceShaderHUDGlassBlurY);
    AddEffect(EFFECT_SHADER_HUD_GLASS_BLURX, new BSImagespaceShaderHUDGlassBlurX);
    AddEffect(EFFECT_SHADER_HUD_GLASS_MARKERS, new BSImagespaceShaderHUDGlassMarkers);
    AddEffect(EFFECT_SHADER_HUDGLASS_CLEAR, new BSImagespaceShaderHUDGlassClear);
    AddEffect(EFFECT_SHADER_HUDGLASS_COPY, new BSImagespaceShaderHUDGlassCopy);
    AddEffect(EFFECT_SHADER_VATS_TARGET_DEBUG, new BSImagespaceShaderVatsTargetDebug);
    AddEffect(EFFECT_SHADER_VATS_TARGET, new BSImagespaceShaderVatsTarget);
    AddEffect(EFFECT_SHADER_MOD_MENU_EFFECT, new BSImagespaceShaderModMenuEffect);
    AddEffect(EFFECT_SHADER_MOD_MENU_GLOW_COMPOSITE, new BSImagespaceShaderModMenuGlowComposite);

    AddEffect(EFFECT_SHADER_AO, new BSImagespaceShaderAmbientOcclusion);
    AddEffect(EFFECT_SHADER_AO_BLUR, new BSImagespaceShaderAmbientOcclusionBlur);

    AddEffect(EFFECT_SHADER_VLS_SPOTLIGHT, new BSImagespaceShaderVLSSpotLight);
    AddEffect(EFFECT_SHADER_VLS_APPLICATION, new BSImagespaceShaderVLSApplication);
    AddEffect(EFFECT_SHADER_VLS_COMPOSITE, new BSImagespaceShaderVLSComposite);

    AddEffect(EFFECT_SHADER_VLS_SLICE_COORD, new BSImagespaceShaderVLSSliceCoord);
    AddEffect(EFFECT_SHADER_VLS_SLICE_INTERP, new BSImagespaceShaderVLSSliceInterp);
    AddEffect(EFFECT_SHADER_VLS_SLICE_STENCIL, new BSImagespaceShaderVLSSliceStencil);
    AddEffect(EFFECT_SHADER_VLS_SLICE_SCATTER_RAY, new BSImagespaceShaderVLSSliceScatterRay);
    AddEffect(EFFECT_SHADER_VLS_SLICE_SCATTER_INTERP, new BSImagespaceShaderVLSSliceScatterInterp);
    AddEffect(EFFECT_SHADER_VLS_SCATTER_ACCUM, new BSImagespaceShaderVLSScatterAccum);

    AddEffect(EFFECT_SHADER_SAO_CAMERAZ, new BSImagespaceShaderSAOCameraZ);
    AddEffect(EFFECT_SHADER_SAO_MINIFY, new BSImagespaceShaderSAOMinify);
    AddEffect(EFFECT_SHADER_SAO_RAWAO, new BSImagespaceShaderSAORawAO);
    AddEffect(EFFECT_SHADER_SAO_BLUR_H, new BSImagespaceShaderSAOBlurH);
    AddEffect(EFFECT_SHADER_SAO_BLUR_V, new BSImagespaceShaderSAOBlurV);
    AddEffect(EFFECT_SHADER_SAO_RAWAO_EDITOR, new BSImagespaceShaderSAORawAOEditor);

    AddEffect(EFFECT_SHADER_SAO_CAMERAZ_CS, new BSImagespaceShaderSAOCameraZCS);
    AddEffect(EFFECT_SHADER_SAO_MINIFY_CS, new BSImagespaceShaderSAOMinifyCS);
    AddEffect(EFFECT_SHADER_SAO_CAMERAZ_AND_MIPS_CS, new BSImagespaceShaderSAOCameraAndMipsZCS);
    AddEffect(EFFECT_SHADER_SAO_MIPS_CS, new BSImagespaceShaderSAOMipsZCS);
    AddEffect(EFFECT_SHADER_SAO_RAWAO_CS, new BSImagespaceShaderSAORawAOCS);
    AddEffect(EFFECT_SHADER_SAO_BLUR_H_CS, new BSImagespaceShaderSAOBlurHCS);
    AddEffect(EFFECT_SHADER_SAO_BLUR_V_CS, new BSImagespaceShaderSAOBlurVCS);

    AddEffect(EFFECT_SHADER_MOTIONBLUR, new BSImagespaceShaderMotionBlur);
    AddEffect(EFFECT_SHADER_TEMPORAL_AA, new BSImagespaceShaderTemporalAA);
    AddEffect(EFFECT_SHADER_TEMPORAL_AA_MASKED, new BSImagespaceShaderTemporalAAPipboy);
    AddEffect(EFFECT_SHADER_TEMPORAL_AA_POWERARMOR, new BSImagespaceShaderTemporalAAPowerArmorPipboy);

    AddEffect(EFFECT_SHADER_GAMMA_CORRECT, new BSImagespaceShaderGammaCorrect);
    AddEffect(EFFECT_SHADER_GAMMA_LINEARIZE, new BSImagespaceShaderGammaLinearize);
    AddEffect(EFFECT_SHADER_GAMMA_CORRECT_RESIZE, new BSImagespaceShaderGammaCorrectResize);

    AddEffect(EFFECT_SHADER_SUNBEAMS, new BSImagespaceShaderSunbeams);
    AddEffect(EFFECT_SHADER_SSR_RAYTRACING, new BSImagespaceShaderSSLRRaytracing);
    AddEffect(EFFECT_SHADER_SSR_BLURH, new BSImagespaceShaderSSLRBlurH);
    AddEffect(EFFECT_SHADER_SSR_BLURV, new BSImagespaceShaderSSLRBlurV);
    AddEffect(EFFECT_SHADER_SSR_PREPASS, new BSImagespaceShaderSSLRPrepass);

    AddEffect(EFFECT_SHADER_DEPTH_OF_FIELD_FOGGED, new BSImagespaceShaderDepthOfFieldFogged);
    AddEffect(EFFECT_SHADER_DEPTH_OF_FIELD_SPLIT_SCREEN, new BSImagespaceShaderDepthOfFieldSplitScreen);
    AddEffect(EFFECT_SHADER_DISTANT_BLUR_FOGGED, new BSImagespaceShaderDistantBlurFogged);

    AddEffect(EFFECT_SHADER_LENSFLARE, new BSImagespaceShaderLensFlare);

    AddEffect(EFFECT_SHADER_RAINSPLASH_SPAWN, new BSImagespaceShaderRainSplash);
    AddEffect(EFFECT_SHADER_RAINSPLASH_UPDATE, new BSImagespaceShaderRainSplashUpdate);
    AddEffect(EFFECT_SHADER_RAINSPLASH_DRAW, new BSImagespaceShaderRainSplashDraw);

    AddEffect(EFFECT_SHADER_LENSFLAREVISIBILITY, new BSImagespaceShaderLensFlareVisibility);
    AddEffect(EFFECT_SHADER_UPSAMPLE_DYNAMIC_RESOLUTION, new BSImagespaceShaderUpsampleDynamicResolution);

    AddEffect(EFFECT_SHADER_CS_V_START, new BSImagespaceShaderBlurY3_270CS);
    AddEffect(EFFECT_SHADER_ISBlur5_V_270_CS, new BSImagespaceShaderBlurY5_270CS);
    AddEffect(EFFECT_SHADER_ISBlur7_V_270_CS, new BSImagespaceShaderBlurY7_270CS);
    AddEffect(EFFECT_SHADER_ISBlur9_V_270_CS, new BSImagespaceShaderBlurY9_270CS);
    AddEffect(EFFECT_SHADER_ISBlur11_V_270_CS, new BSImagespaceShaderBlurY11_270CS);
    AddEffect(EFFECT_SHADER_ISBlur13_V_270_CS, new BSImagespaceShaderBlurY13_270CS);
    AddEffect(EFFECT_SHADER_ISBlur15_V_270_CS, new BSImagespaceShaderBlurY15_270CS);

    AddEffect(EFFECT_SHADER_CS_H_START, new BSImagespaceShaderBlurX3_480CS);
    AddEffect(EFFECT_SHADER_ISBlur5_H_480_CS, new BSImagespaceShaderBlurX5_480CS);
    AddEffect(EFFECT_SHADER_ISBlur7_H_480_CS, new BSImagespaceShaderBlurX7_480CS);
    AddEffect(EFFECT_SHADER_ISBlur9_H_480_CS, new BSImagespaceShaderBlurX9_480CS);
    AddEffect(EFFECT_SHADER_ISBlur11_H_480_CS, new BSImagespaceShaderBlurX11_480CS);
    AddEffect(EFFECT_SHADER_ISBlur13_H_480_CS, new BSImagespaceShaderBlurX13_480CS);
    AddEffect(EFFECT_SHADER_ISBlur15_H_480_CS, new BSImagespaceShaderBlurX15_480CS);

    AddEffect(EFFECT_SHADER_BRIGHTPASS_CS_V_START, new BSImagespaceShaderBrightPassBlurY3_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur5_V_270_CS, new BSImagespaceShaderBrightPassBlurY5_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur7_V_270_CS, new BSImagespaceShaderBrightPassBlurY7_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur9_V_270_CS, new BSImagespaceShaderBrightPassBlurY9_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur11_V_270_CS, new BSImagespaceShaderBrightPassBlurY11_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur13_V_270_CS, new BSImagespaceShaderBrightPassBlurY13_270CS);
    AddEffect(EFFECT_SHADER_ISBrightPassBlur15_V_270_CS, new BSImagespaceShaderBrightPassBlurY15_270CS);
}

void ImageSpaceManager::UpdateDynamicGeometry() {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 618);
    BSDynamicTriShape *dynShape = spDynamicScreenTriShape->IsDynamicTriShape();
    void *result = dynShape->LockDynamicData();
    static_cast<ImageSpaceManager *>(result)->ScissorRect.m_left = 0;
    static_cast<unsigned short *>(result)[2] = 0;
    unsigned short uiValue = DirectX::PackedVector::XMConvertFloatToHalf(BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio() * 2.0f);
    static_cast<unsigned short *>(result)[3] = uiValue;
    unsigned short otherResult = DirectX::PackedVector::XMConvertFloatToHalf(BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio() * 2.0f);
    static_cast<unsigned short *>(result)[5] = 0;
    static_cast<unsigned short *>(result)[4] = otherResult;
    dynShape->UnlockDynamicData();
}

BSTriShape *ImageSpaceManager::CreatePartialScreenGeometry(unsigned int auiPixelsX, unsigned int auiPixelsY) {
    return CreatePartialScreenGeometry(static_cast<float>(auiPixelsX) / BSGraphics::gRenderTargetManager.QRenderTargetTextureWidth(0),
        static_cast<float>(auiPixelsY) / BSGraphics::gRenderTargetManager.QRenderTargetTextureHeight(0));
}

BSResource::ErrorCode ImageSpaceManager::GetOrCreateLUTDataTexture(NiPointer<NiTexture> &arspOutTexture, const BSFixedString &arFilename) {
    BSTextureDB::NameContext ctx(arFilename);
    BSResource::ID id(ctx.QName());
    TextureDB::HandleType h;
    BSResource::ErrorCode ec = TextureDB::QInstance().RequestUserCreate(id, h);

    if (ec == BSResource::EC_NOT_EXIST) {
        auto create = [&ec, &arFilename, &id](NiPointer<NiTexture> &arspTexture) {
            arspTexture = NiTexture::CreateEmpty(arFilename, false, false);

            BSTSmartPointer<BSResource::Stream> spstream;
            ec = BSResource::GetOrCreateStream(arFilename, spstream, false, nullptr);
            if (ec == BSResource::EC_NONE) {
                BSResourceNiBinaryStream stream(spstream, false, false);
                arspTexture->SetRendererTexture(BSGraphics::gRenderer.Create3DTextureFrom2D(stream));
            }

            if (!arspTexture->QRendererTexture()) {
                // The file is not there, or is not a texture.
                BSGraphics::gRenderer.IncRef(BSGraphics::gState.pDefaultImagespaceLUT);
                arspTexture->SetRendererTexture(BSGraphics::gState.pDefaultImagespaceLUT);
            }
        };
        TextureDB::QInstance().DemandUserCreate(h, create);
        arspOutTexture = h->QData();
    } else if (ec == BSResource::EC_BUSY) {
        // Another thread is creating it.
        BSSafeSleep sleeper;
        do
            sleeper.Sleep();
        while (BSResource::QBusy(h));
        arspOutTexture = BSResource::QAvailable(h) ? h->QData() : NiPointer<NiTexture>();
    } else if (ec == BSResource::EC_NONE) {
        arspOutTexture = h->QData();
    }
    return ec;
}

void ImageSpaceManager::Shutdown() {
    if (bIsReady) {
        ShutdownEffects();
        ShutdownGeometry();
        BSImagespaceShader::DefaultParam.ClearConstantGroup();
        ImageSpaceEffectHUDGlass::KillSDM();
        bIsReady = false;
        ImageSpaceBaseData *ptr = pConsoleBaseData;
        MemoryManager::Instance().Deallocate(ptr);
    } else {
        return;
    }
}

void ImageSpaceManager::ShutdownGeometry() {
    spScreenTriShape = 0;
    spPartialScreenTriShape = 0;
    spDynamicScreenTriShape = 0;
}

void ImageSpaceManager::AddEffect(ImageSpaceManager::ImageSpaceEffectEnum aiIndex, ImageSpaceEffect *apEffect) {
    pEffectList.SetAt(aiIndex, apEffect);
}

bool ImageSpaceManager::IsEffectActive(ImageSpaceManager::ImageSpaceEffectEnum aiEffect) const {
    ImageSpaceEffect *peffect = pEffectList.GetAt(aiEffect);
    if (peffect)
        return peffect->IsActive();
    return false;
}

void ImageSpaceManager::PrepareEndOfFrameEffects() {
    iLastEffect = EFFECT_NONE;
    iActiveEffectsCount = 0;
    for (int i = 0; i <= 21; ++i) {
        if (pEffectList.QBase()[i] && pEffectList.QBase()[i]->IsActive()) {
            ++iActiveEffectsCount;
            iLastEffect = static_cast<ImageSpaceManager::ImageSpaceEffectEnum>(i);
        }
    }
}

void ImageSpaceManager::PrepareEffectRange(int aiFirst, int aiLast) {
    iLastEffect = EFFECT_NONE;
    iActiveEffectsCount = 0;
    if (aiFirst <= aiLast) {
        int i = aiFirst;
        do {
            ImageSpaceEffect *peffect = pEffectList.GetAt(i);
            if (peffect && peffect->IsActive()) {
                ++iActiveEffectsCount;
                iLastEffect = static_cast<ImageSpaceEffectEnum>(i);
            }
        } while (++i <= aiLast);
    }
}

void ImageSpaceManager::RenderEndOfFrameEffects(int aiSourceTarget, int aiDestTarget) {
    RenderEffectRange(0, 21, aiSourceTarget, aiDestTarget);
}

void ImageSpaceManager::Gamma(int auiSrc, int auiDst, bool abResizeToFullResolution) {
    AutoMemContext memContext(MC_RENDER_IMAGESPACE, true, __FILE__, __LINE__);
    pInstance->RenderEffect(pInstance->pEffectList.QBase()[abResizeToFullResolution ? 16 : 14], auiSrc, auiDst, 0);
}

void ImageSpaceManager::RenderEffect(ImageSpaceManager::ImageSpaceEffectEnum aiEffect, int aiSourceTarget, int aiDestTarget,
    ImageSpaceEffectParam *apParam) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 1094);
    RenderEffect(pEffectList.GetAt(aiEffect), aiSourceTarget, aiDestTarget, apParam);
}

void ImageSpaceManager::RenderEffect(ImageSpaceEffect *apEffect, int aiSourceTarget, int aiDestTarget, ImageSpaceEffectParam *apParam) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 1141);
    ImageSpaceTexture src;
    ImageSpaceTexture dest;
    src.SetTextureRenderTarget(aiSourceTarget);
    dest.SetTextureRenderTarget(aiDestTarget);
    if (apEffect) {
        apEffect->SetTexture(0, &dest, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        apEffect->SetTexture(1, &src, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        NiPointer<BSTriShape> *geom = bEnablePartialRender ? &spPartialScreenTriShape : apEffect->UseDynamicResolution()
            && BSGraphics::gRenderTargetManager.GetUseDynamicResolutionViewportAsDefaultViewport() ? &spDynamicScreenTriShape : &spScreenTriShape;
        apEffect->Render(*geom, apParam);
        apEffect->SetTexture(0, 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        apEffect->SetTexture(1, 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
}

void ImageSpaceManager::RenderEffect(ImageSpaceManager::ImageSpaceEffectEnum aiEffect, NiTexture *apSourceBuffer, int aiDestTarget,
    ImageSpaceEffectParam *apParam) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 1175);
    RenderEffect(pEffectList.GetAt(aiEffect), apSourceBuffer, aiDestTarget, apParam);
}

void ImageSpaceManager::RenderEffect(ImageSpaceEffect *apEffect, NiTexture *apSourceBuffer, int aiDestTarget,
    ImageSpaceEffectParam *apParam) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 1241);
    ImageSpaceTexture src;
    ImageSpaceTexture dest;
    src.SetTexture(apSourceBuffer);
    dest.SetTextureRenderTarget(aiDestTarget);
    if (apEffect) {
        apEffect->SetTexture(0, &dest, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        apEffect->SetTexture(1, &src, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        NiPointer<BSTriShape> *selected = bEnablePartialRender ? &spPartialScreenTriShape : apEffect->UseDynamicResolution()
            && BSGraphics::gRenderTargetManager.GetUseDynamicResolutionViewportAsDefaultViewport() ? &spDynamicScreenTriShape : &spScreenTriShape;
        apEffect->Render(*selected, apParam);
        apEffect->SetTexture(0, 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
        apEffect->SetTexture(1, 0, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }
}

void ImageSpaceManager::SetBaseData(const ImageSpaceBaseData *apBaseData) {
    pBaseData = apBaseData;
}

void ImageSpaceManager::SetLUTData(const ImageSpaceLUTData *apLUTData) {
    if (apLUTData)
        UpdateLUTData(LUTData, *apLUTData);
}

void ImageSpaceManager::SetOverrideLUTData(const ImageSpaceLUTData *apLUTData) {
    if (apLUTData) {
        if (!pOverrideLUTData) {
            pOverrideLUTData = new ImageSpaceLUTData;
            for (unsigned int i = 0; i < 4; ++i) {
                pOverrideLUTData->fWeightA[i] = apLUTData->fWeightA[i];
                pOverrideLUTData->pFilenameA[i] = apLUTData->pFilenameA[i];
                if (apLUTData->pFilenameA[i].QLength()) {
                    GetOrCreateLUTDataTexture(pOverrideLUTData->spTextureA[i], apLUTData->pFilenameA[i]);
                    pOverrideLUTData->pTextureA[i] = pOverrideLUTData->spTextureA[i]->QRendererTexture();
                } else {
                    pOverrideLUTData->pTextureA[i] = BSGraphics::gState.pDefaultImagespaceLUT;
                }
            }
        } else {
            UpdateLUTData(*pOverrideLUTData, *apLUTData);
        }
    } else {
        delete pOverrideLUTData;
        pOverrideLUTData = 0;
    }
}

void ImageSpaceManager::SetOverrideBaseData(const ImageSpaceBaseData *apBaseData) {
    pOverRideBaseData = apBaseData;
}

void ImageSpaceManager::SetUnderwaterBaseData(const ImageSpaceBaseData *apBaseData) {
    pUnderwaterBaseData = apBaseData;
}

namespace {

ImageSpaceData PushedData;

}  // namespace

void ImageSpaceManager::PushEOFData() {
    BSmemcpy(&PushedData, 176, &kCurrentEOFData, 176);
}

void ImageSpaceManager::RestoreEOFData() {
    BSmemcpy(&kCurrentEOFData, 176, &PushedData, 176);
    if (kCurrentEOFData.kModData.fDataA[13] > 0.0f)
        UseBokehDepthOfField = true;
}

void ImageSpaceManager::ApplyModifier(const ImageSpaceBaseData &aMult, const ImageSpaceBaseData &aAdd, const ImageSpaceModData &aModData,
                                      float afStrength) {
    kCurrentEOFData.ApplyBaseModifier(aMult, aAdd, afStrength);
    kCurrentEOFData.ApplyModifierData(aModData);
    if (0.0f < aModData.fDataA[13])
        UseBokehDepthOfField = true;
}

void ImageSpaceManager::ApplyModData(const ImageSpaceModData &aModData) {
    kCurrentEOFData.ApplyModifierData(aModData);
}

void ImageSpaceManager::ApplyModDataLimited(const ImageSpaceModData &aModData) {
    kCurrentEOFData.ApplyModifierDataLimited(aModData);
}

void ImageSpaceManager::FinishApplyModifiers() {
    kCurrentEOFData.NormalizeColors();
}

void ImageSpaceManager::GetRadialBlurCenterFromWorldBound(const NiBound &aWorldBound, NiPoint2 &aCenter) {
    float fValue;
    ImageSpaceEffectRadialBlur::GetBoundParams(aWorldBound, aCenter, fValue);
}

void ImageSpaceManager::GetDepthOfFieldParamsFromWorldBound(const NiBound &aWorldBound, NiPoint2 &aParams) {
    NiPoint3 lookat = aWorldBound.m_kCenter;
    NiPoint3 c = BSShaderManager::spCamera->GetWorldLocation();
    float dy = lookat.y - c.y;
    float dx = lookat.x - c.x;
    float dz = lookat.z - c.z;
    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;
    aParams.x = NiSqrt(sum);
}

const NiPointer<BSTriShape> &ImageSpaceManager::SelectScreenShape(ImageSpaceEffect *apEffect) const {
    if (bEnablePartialRender)
        return spPartialScreenTriShape;
    if (apEffect->UseDynamicResolution() && BSGraphics::gRenderTargetManager.GetUseDynamicResolutionViewportAsDefaultViewport())
        return spDynamicScreenTriShape;
    return spScreenTriShape;
}
