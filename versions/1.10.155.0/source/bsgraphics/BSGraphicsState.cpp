#include <DirectXMath.h>
#include <math.h>
#include "bscore/bsrandom.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics {
extern Renderer gRenderer;
extern RenderTargetManager gRenderTargetManager;

enum CreateDefaultTextureMode {
    CREATE_DEFAULT_TEXTURE_MODE_COLOR,
    CREATE_DEFAULT_TEXTURE_MODE_RANDOM,
    CREATE_DEFAULT_TEXTURE_MODE_GRAYSCALE_PATTERN,
};
}

namespace BSGraphics {

State gState;
SettingT<INISettingCollection> bAsyncResourceCopies("bAsyncResourceCopies:Display", false);
SettingT<INISettingCollection> bEnableCameraCache("bEnableCameraCache:Display", true);
SettingT<INIPrefSettingCollection> iINIScreenWidth("iSize W:Display", 1280);
SettingT<INIPrefSettingCollection> iINIScreenHeight("iSize H:Display", 720);
SettingT<INISettingCollection> iINIScreenPosX("iLocation X:Display", 0);
SettingT<INISettingCollection> iINIScreenPosY("iLocation Y:Display", 0);
SettingT<INIPrefSettingCollection> bFullScreen("bFull Screen:Display", false);
SettingT<INIPrefSettingCollection> bBorderless("bBorderless:Display", false);
SettingT<INIPrefSettingCollection> bMaximizeWindow("bMaximizeWindow:Display", false);
SettingT<INIPrefSettingCollection> bTopMostWindow("bTopMostWindow:Display", false);
SettingT<INIPrefSettingCollection> iPresentInterval("iPresentInterval:Display", 1);

State::State() :
    iCurrentFrame(0),
    fOffsetX(0.0f),
    fOffsetY(0.0f),
    iCurrentFrameOffset(0),
    iPreviousFrameOffset(0),
    uiMultiSample(MULTISAMPLE_NONE),
    uiBackBufferWidth(0),
    uiBackBufferHeight(0),
    uiScreenWidth(0),
    uiScreenHeight(0),
    kFrameBufferViewport(0.0f, 0.0f, 0.0f, 0.0f),
    uiFrameCount(0),
    uiFrameID(0),
    bInsideFrame(false),
    bLetterbox(false),
    bAllowDepthBufferAsTexture(false),
    bShadows(true),
    bCompiledShaderThisFrame(false),
    TaaState(TAA_DISABLED),
    TaaDisableCounter(0),
    TrijuiceState(1),
    pDefaultImagespaceLUT(nullptr),
    PresentImmediateThreshold(0),
    PresentFlag(0),
    CommitTexturesOnCreation(true),
    ImmediateTextureLoads(false) {
    PresentImmediateThreshold = 0;
    kCameraDataCacheA.SetAllocSize(4);
}

State::~State() {
}

void State::SetCameraData(const NiCamera *apCamera, bool aAddJitter, const float aDepthNear, const float aDepthFar) {
    CameraStateData *pcameraStateData = FindCameraStateData(apCamera, aAddJitter);
    if (!pcameraStateData) {
        pcameraStateData = &CameraState;
        BuildCameraStateData(*pcameraStateData, apCamera, aAddJitter);
    } else if (!bEnableCameraCache.Bool()) {
        BuildCameraStateData(*pcameraStateData, apCamera, aAddJitter);
    }
    ApplyCameraStateData(*pcameraStateData, apCamera->GetViewPort(), aDepthNear, aDepthFar);
}

void State::CacheCameraData(const NiCamera *apCamera, bool aAddJitter) {
    CameraStateData *pcameraStateData = FindCameraStateData(apCamera, aAddJitter);
    if (!pcameraStateData) {
        unsigned int index = kCameraDataCacheA.Add();
        pcameraStateData = &kCameraDataCacheA[index];
    }
    BuildCameraStateData(*pcameraStateData, apCamera, aAddJitter);
}

void State::BuildCameraStateData(CameraStateData &arCameraStateData, const NiCamera *apCamera, bool aAddJitter) {
    const NiMatrix3 &rrotation = apCamera->GetWorldRotate();
    arCameraStateData.CamViewData.kViewUp = DirectX::XMVectorSet(rrotation.GetEntry(0, 1), rrotation.GetEntry(1, 1), rrotation.GetEntry(2, 1), 0.0f);
    arCameraStateData.CamViewData.kViewRight = DirectX::XMVectorSet(rrotation.GetEntry(0, 2), rrotation.GetEntry(1, 2), rrotation.GetEntry(2, 2), 0.0f);
    arCameraStateData.CamViewData.kViewDir = DirectX::XMVectorSet(rrotation.GetEntry(0, 0), rrotation.GetEntry(1, 0), rrotation.GetEntry(2, 0), 0.0f);

    CalculateCameraViewProj(arCameraStateData.CamViewData.kViewMat, arCameraStateData.CamViewData.kProjMat, arCameraStateData.CamViewData.kViewProjMat,
                            apCamera->GetWorldDirection(), apCamera->GetWorldUpVector(), apCamera->GetWorldRightVector(), apCamera->GetViewFrustum());
    arCameraStateData.CamViewData.kViewProjUnjittered = arCameraStateData.CamViewData.kViewProjMat;

    if (TaaState != TAA_DISABLED && aAddJitter) {
        // The jitter is for the size that the targets really have.
        float fwidthRatio = uiBackBufferWidth / floorf(uiBackBufferWidth * gRenderTargetManager.QGetDynamicWidthRatio());
        float fheightRatio = uiBackBufferHeight / floorf(uiBackBufferHeight * gRenderTargetManager.QGetDynamicHeightRatio());
        arCameraStateData.CamViewData.kProjMat = DirectX::XMMatrixMultiply(
            arCameraStateData.CamViewData.kProjMat, DirectX::XMMatrixTranslation(fOffsetX * fwidthRatio, fOffsetY * fheightRatio, 0.0f));
        arCameraStateData.CamViewData.kViewProjMat =
            DirectX::XMMatrixMultiply(arCameraStateData.CamViewData.kViewMat, arCameraStateData.CamViewData.kProjMat);
    }

    arCameraStateData.PosAdjust = apCamera->GetWorldTranslate();
    arCameraStateData.pReferenceCamera = apCamera;
    arCameraStateData.UseJitter = aAddJitter;
}

void State::ApplyCameraStateData(CameraStateData &arCameraStateData, const NiRect<float> &arViewport, const float aDepthNear, const float aDepthFar) {
    ViewData &rviewData = gRenderer.QViewData();
    rviewData.kViewMat = arCameraStateData.CamViewData.kViewMat;
    rviewData.kProjMat = arCameraStateData.CamViewData.kProjMat;
    rviewData.kViewProjMat = arCameraStateData.CamViewData.kViewProjMat;
    rviewData.kViewUp = arCameraStateData.CamViewData.kViewUp;
    rviewData.kViewRight = arCameraStateData.CamViewData.kViewRight;
    rviewData.kViewDir = arCameraStateData.CamViewData.kViewDir;
    rviewData.kPreviousViewProjUnjittered = arCameraStateData.CamViewData.kPreviousViewProjUnjittered;
    rviewData.kViewProjUnjittered = arCameraStateData.CamViewData.kViewProjUnjittered;

    gRenderer.SetPreviousPosAdjust(arCameraStateData.PreviousPosAdjust);
    gRenderer.SetPosAdjust(arCameraStateData.PosAdjust);
    SetCameraViewPort(arViewport, aDepthNear, aDepthFar);
    gRenderer.SetPerFrameConstants();
}

void State::UpdateAllPreviousFrameCameraData() {
    kCameraDataCacheA.ForEach([this](CameraStateData &aCameraStateData) -> BSContainer::ForEachResult {
        UpdatePreviousFrameCameraData(aCameraStateData);
        return BSContainer::Continue;
    });
}

void State::UpdatePreviousFrameCameraData(CameraStateData &arCameraStateData) {
    arCameraStateData.CamViewData.kPreviousViewProjUnjittered = arCameraStateData.CamViewData.kCurrentViewProjUnjittered;
    arCameraStateData.CamViewData.kCurrentViewProjUnjittered = arCameraStateData.CamViewData.kViewProjUnjittered;
    arCameraStateData.PreviousPosAdjust = arCameraStateData.CurrentPosAdjust;
    arCameraStateData.CurrentPosAdjust = arCameraStateData.PosAdjust;
}

CameraStateData *State::FindCameraStateData(const NiCamera *apCamera, bool aAddJitter) {
    CameraStateData *pcameraStateData = nullptr;
    kCameraDataCacheA.ForEach([&](CameraStateData &aCameraStateData) -> BSContainer::ForEachResult {
        if (aCameraStateData.pReferenceCamera == apCamera && aCameraStateData.UseJitter == aAddJitter) {
            pcameraStateData = &aCameraStateData;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
    return pcameraStateData;
}

void State::CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat, DirectX::XMMATRIX &aViewProjMat,
                                    const NiPoint3 &kWorldDir, const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight, const NiFrustum &kFrustum) const {
    aViewMat.r[0].m128_f32[0] = kWorldRight.x;
    aViewMat.r[0].m128_f32[1] = kWorldUp.x;
    aViewMat.r[0].m128_f32[2] = kWorldDir.x;
    aViewMat.r[0].m128_f32[3] = 0.0f;
    aViewMat.r[1].m128_f32[0] = kWorldRight.y;
    aViewMat.r[1].m128_f32[1] = kWorldUp.y;
    aViewMat.r[1].m128_f32[2] = kWorldDir.y;
    aViewMat.r[1].m128_f32[3] = 0.0f;
    aViewMat.r[2].m128_f32[0] = kWorldRight.z;
    aViewMat.r[2].m128_f32[1] = kWorldUp.z;
    aViewMat.r[2].m128_f32[2] = kWorldDir.z;
    aViewMat.r[2].m128_f32[3] = 0.0f;
    aViewMat.r[3].m128_f32[0] = 0.0f;
    aViewMat.r[3].m128_f32[1] = 0.0f;
    aViewMat.r[3].m128_f32[2] = 0.0f;
    aViewMat.r[3].m128_f32[3] = 1.0f;

    float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
    float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
    float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
    float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
    float fInvFmN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);
    if (kFrustum.m_bOrtho) {
        aProjMat.r[0].m128_f32[0] = 2.0f / fRmL;
        aProjMat.r[1].m128_f32[0] = 0.0f;
        aProjMat.r[2].m128_f32[0] = 0.0f;
        aProjMat.r[3].m128_f32[0] = -fRpL / fRmL;
        aProjMat.r[0].m128_f32[1] = 0.0f;
        aProjMat.r[1].m128_f32[1] = 2.0f / fTmB;
        aProjMat.r[2].m128_f32[1] = 0.0f;
        aProjMat.r[3].m128_f32[1] = -fTpB / fTmB;
        aProjMat.r[0].m128_f32[2] = 0.0f;
        aProjMat.r[1].m128_f32[2] = 0.0f;
        aProjMat.r[2].m128_f32[2] = fInvFmN;
        aProjMat.r[3].m128_f32[2] = -(kFrustum.m_fNear * fInvFmN);
        aProjMat.r[0].m128_f32[3] = 0.0f;
        aProjMat.r[1].m128_f32[3] = 0.0f;
        aProjMat.r[2].m128_f32[3] = 0.0f;
        aProjMat.r[3].m128_f32[3] = 1.0f;
    } else {
        aProjMat.r[0].m128_f32[0] = 2.0f / fRmL;
        aProjMat.r[1].m128_f32[0] = 0.0f;
        aProjMat.r[2].m128_f32[0] = -fRpL / fRmL;
        aProjMat.r[3].m128_f32[0] = 0.0f;
        aProjMat.r[0].m128_f32[1] = 0.0f;
        aProjMat.r[1].m128_f32[1] = 2.0f / fTmB;
        aProjMat.r[2].m128_f32[1] = -fTpB / fTmB;
        aProjMat.r[3].m128_f32[1] = 0.0f;
        aProjMat.r[0].m128_f32[2] = 0.0f;
        aProjMat.r[1].m128_f32[2] = 0.0f;
        aProjMat.r[2].m128_f32[2] = kFrustum.m_fFar * fInvFmN;
        aProjMat.r[3].m128_f32[2] = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);
        aProjMat.r[0].m128_f32[3] = 0.0f;
        aProjMat.r[1].m128_f32[3] = 0.0f;
        aProjMat.r[2].m128_f32[3] = 1.0f;
        aProjMat.r[3].m128_f32[3] = 0.0f;
    }

    aViewProjMat = DirectX::XMMatrixMultiply(aViewMat, aProjMat);
}

void State::UpdateTemporalData() {
    if (TaaState == TAA_DISABLED || TaaDisableCounter > 0) {
        fOffsetX = 0.0f;
        fOffsetY = 0.0f;
    } else {
        iCurrentFrame = (iCurrentFrame + 1) & 7;
        fOffsetX = (Halton(2.0f, static_cast<float>(iCurrentFrame + 1)) * 2.0f - 1.0f) / static_cast<float>(uiBackBufferWidth);
        fOffsetY = (Halton(3.0f, static_cast<float>(iCurrentFrame + 1)) * 2.0f - 1.0f) / static_cast<float>(uiBackBufferHeight);
        iCurrentFrameOffset = iCurrentFrame & 1;
        iPreviousFrameOffset = iCurrentFrameOffset ? 1 : 0;
    }
}

float State::Halton(float base, float index) {
    float result = 0.0f;
    float f = 1.0f / base;
    while (index > 0.0f) {
        result += f * fmodf(index, base);
        index = floorf(index / base);
        f /= base;
    }
    return result;
}

void State::SetCameraViewPort(const NiRect<float> &kPort, float afNearDepth, float afFarDepth) {
    ViewData &rviewData = gRenderer.QViewData();
    rviewData.kViewPort = kPort;
    rviewData.kViewDepthRange.x = afNearDepth;
    rviewData.kViewDepthRange.y = afFarDepth;

    // The size of the whole target is that of the view port that it has now, without what the camera leaves out.
    RendererShadowState &shadowState = GetRendererShadowState();
    gRenderer.UpdateViewPort(shadowState,
                             static_cast<unsigned int>(shadowState.ViewPort.Width / (rviewData.kViewPort.m_right - rviewData.kViewPort.m_left)),
                             static_cast<unsigned int>(shadowState.ViewPort.Height / (rviewData.kViewPort.m_top - rviewData.kViewPort.m_bottom)), true);
}

void State::SetScreenSpaceCameraData(const NiRect<float> *apPort) {
    float fWidth = static_cast<float>(uiBackBufferWidth);
    float fHeight = static_cast<float>(uiBackBufferHeight);
    ViewData &rviewData = gRenderer.QViewData();

    rviewData.kViewMat.r[0].m128_f32[0] = 1.0f;
    rviewData.kViewMat.r[0].m128_f32[1] = 0.0f;
    rviewData.kViewMat.r[0].m128_f32[2] = 0.0f;
    rviewData.kViewMat.r[0].m128_f32[3] = 0.0f;
    rviewData.kViewMat.r[1].m128_f32[0] = 0.0f;
    rviewData.kViewMat.r[1].m128_f32[1] = -1.0f;
    rviewData.kViewMat.r[1].m128_f32[2] = 0.0f;
    rviewData.kViewMat.r[1].m128_f32[3] = 0.0f;
    rviewData.kViewMat.r[2].m128_f32[0] = 0.0f;
    rviewData.kViewMat.r[2].m128_f32[1] = 0.0f;
    rviewData.kViewMat.r[2].m128_f32[2] = 1.0f;
    rviewData.kViewMat.r[2].m128_f32[3] = 0.0f;
    rviewData.kViewMat.r[3].m128_f32[0] = -0.5f;
    rviewData.kViewMat.r[3].m128_f32[1] = 0.5f;
    rviewData.kViewMat.r[3].m128_f32[2] = 1.0f;
    rviewData.kViewMat.r[3].m128_f32[3] = 1.0f;

    rviewData.kViewUp = DirectX::XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
    rviewData.kViewRight = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);

    // Orthographic, from 1 to 10000.
    rviewData.kProjMat.r[0].m128_f32[0] = 2.0f;
    rviewData.kProjMat.r[1].m128_f32[0] = 0.0f;
    rviewData.kProjMat.r[2].m128_f32[0] = 0.0f;
    rviewData.kProjMat.r[3].m128_f32[0] = -1.0f / fWidth;
    rviewData.kProjMat.r[0].m128_f32[1] = 0.0f;
    rviewData.kProjMat.r[1].m128_f32[1] = 2.0f;
    rviewData.kProjMat.r[2].m128_f32[1] = 0.0f;
    rviewData.kProjMat.r[3].m128_f32[1] = 1.0f / fHeight;
    rviewData.kProjMat.r[0].m128_f32[2] = 0.0f;
    rviewData.kProjMat.r[1].m128_f32[2] = 0.0f;
    rviewData.kProjMat.r[2].m128_f32[2] = 1.0f / 9999.0f;
    rviewData.kProjMat.r[3].m128_f32[2] = -1.0f / 9999.0f;
    rviewData.kProjMat.r[0].m128_f32[3] = 0.0f;
    rviewData.kProjMat.r[1].m128_f32[3] = 0.0f;
    rviewData.kProjMat.r[2].m128_f32[3] = 0.0f;
    rviewData.kProjMat.r[3].m128_f32[3] = 1.0f;

    if (apPort) {
        SetCameraViewPort(*apPort, 0.0f, 1.0f);
    } else {
        NiRect<float> port(0.0f, fWidth, 0.0f, fHeight);
        SetCameraViewPort(port, 0.0f, 1.0f);
    }

    rviewData.kViewProjMat = DirectX::XMMatrixMultiply(rviewData.kViewMat, rviewData.kProjMat);
    gRenderer.SetPerFrameConstants();
}

void CreateDefaultTexture(NiPointer<NiTexture> &aNiTexture, const char *apName, unsigned int auiWidth, unsigned int auiHeight,
                          CreateDefaultTextureMode aeMode, unsigned int r, unsigned int g, unsigned int b, unsigned int a, unsigned int *auiPattern) {
    NiTexture *ptex = NiTexture::CreateEmpty(BSFixedString(apName), false, false);
    MemoryManager::AutoScrapBuffer buffer(auiWidth * auiHeight * 4, 8);
    unsigned char *ppixels = static_cast<unsigned char *>(buffer.QPtr());
    for (unsigned int j = 0; j < auiHeight; j++) {
        for (unsigned int i = 0; i < auiWidth; i++) {
            if (aeMode == CREATE_DEFAULT_TEXTURE_MODE_RANDOM) {
                unsigned int uirand = BSRandom::UnsignedInt(0, 256);
                r = g = b = a = uirand;
            } else if (aeMode == CREATE_DEFAULT_TEXTURE_MODE_GRAYSCALE_PATTERN) {
                r = g = b = a = auiPattern[i + j * auiWidth];
            }
            *ppixels++ = static_cast<unsigned char>(r);
            *ppixels++ = static_cast<unsigned char>(g);
            *ppixels++ = static_cast<unsigned char>(b);
            *ppixels++ = static_cast<unsigned char>(a);
        }
    }
    ptex->SetRendererTexture(gRenderer.CreateTextureFromBuffer(auiWidth, auiHeight, static_cast<char *>(buffer.QPtr()), false, false, USAGE_DEFAULT,
                                                               FORMAT_R8G8B8A8_UNORM, false));
    aNiTexture = ptex;
}

void State::CreateDefaultTextures() {
    AutoMemContext tempMemContext23(MC_GB_TEXTURE, true, "BSGraphicsState.cpp", 664);

    // Ordered dithering.
    unsigned int ditherpattern[64] = {
        0,  32, 8,  40, 2,  34, 10, 42,
        48, 16, 56, 24, 50, 18, 58, 26,
        12, 44, 4,  36, 14, 46, 6,  38,
        60, 28, 52, 20, 62, 30, 54, 22,
        3,  35, 11, 43, 1,  33, 9,  41,
        51, 19, 59, 27, 49, 17, 57, 25,
        15, 47, 7,  39, 13, 45, 5,  37,
        63, 31, 55, 23, 61, 29, 53, 21,
    };
    CreateDefaultTexture(pDefaultTextureWhiteNoiseMapSmall, "DefaultTexture_WhiteNoiseMapSmall", 8, 8, CREATE_DEFAULT_TEXTURE_MODE_GRAYSCALE_PATTERN, 0, 0, 0, 0,
                         ditherpattern);
    CreateDefaultTexture(pDefaultTextureWhiteNoiseMap, "DefaultTexture_WhiteNoiseMap", 128, 128, CREATE_DEFAULT_TEXTURE_MODE_RANDOM, 0, 0, 0, 0, nullptr);

    CreateDefaultTexture(pDefaultTextureNormalMap, "DefaultTexture_NormalMap", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 128, 128, 255, 255, nullptr);
    CreateDefaultTexture(pDefaultTextureDiffuseMap, "DefaultTexture_DiffuseMap", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 128, 0, 255, 255, nullptr);
    CreateDefaultTexture(pDefaultTextureBlack, "DefaultTexture_Black", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 0, 0, 0, 255, nullptr);
    CreateDefaultTexture(pDefaultTextureWhite, "DefaultTexture_White", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 255, 255, 255, 255, nullptr);
    CreateDefaultTexture(pDefaultTextureGrey, "DefaultTexture_Grey", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 128, 128, 128, 128, nullptr);
    CreateDefaultTexture(pDefaultFaceDetailMap, "DefaultTexture_FaceDetailMap", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 64, 64, 64, 64, nullptr);
    CreateDefaultTexture(pDefaultSplineMap, "DefaultTexture_SplineMap", 1, 1, CREATE_DEFAULT_TEXTURE_MODE_COLOR, 128, 128, 128, 255, nullptr);

    unsigned int uipattern[16] = {
        0x00, 0x88, 0x22, 0xAA,
        0xCC, 0x44, 0xEE, 0x66,
        0x33, 0xBB, 0x11, 0x99,
        0xFF, 0x77, 0xDD, 0x55,
    };
    CreateDefaultTexture(pDefaultTextureDissolvePattern, "DefaultTexture_DissolvePattern", 4, 4, CREATE_DEFAULT_TEXTURE_MODE_GRAYSCALE_PATTERN, 0, 0, 0, 0,
                         uipattern);

    pDefaultHeightMap = static_cast<NiTexture *>(pDefaultTextureBlack);
    pDefaultTexEffectMap = static_cast<NiTexture *>(pDefaultTextureBlack);
}

bool State::GetIsDefaultTexture(NiTexture *apTexture) const {
    return apTexture == pDefaultTextureBlack ||
           apTexture == pDefaultHeightMap ||
           apTexture == pDefaultReflectionCubeMap ||
           apTexture == pDefaultTextureGrey ||
           apTexture == pDefaultFaceDetailMap ||
           apTexture == pDefaultHighFreqNormalMap ||
           apTexture == pDefaultTexEffectMap ||
           apTexture == pDefaultTextureWhite ||
           apTexture == pDefaultTextureWhiteNoiseMap ||
           apTexture == pDefaultTextureWhiteNoiseMapSmall ||
           apTexture == pDefaultTextureNormalMap ||
           apTexture == pRotatedPoissonDiscLookupMap ||
           apTexture == pDefaultSplineMap ||
           apTexture == pDefaultTextureDiffuseMap ||
           apTexture == pDefaultTextureDissolvePattern;
}

void State::DestroyDefaultTextures() {
    pDefaultTextureBlack = nullptr;
    pDefaultHeightMap = nullptr;
    pDefaultReflectionCubeMap = nullptr;
    pDefaultTextureGrey = nullptr;
    pDefaultFaceDetailMap = nullptr;
    pDefaultHighFreqNormalMap = nullptr;
    pDefaultTexEffectMap = nullptr;
    pDefaultTextureWhite = nullptr;
    pDefaultTextureWhiteNoiseMap = nullptr;
    pDefaultTextureWhiteNoiseMapSmall = nullptr;
    pDefaultTextureNormalMap = nullptr;
    pRotatedPoissonDiscLookupMap = nullptr;
    pDefaultSplineMap = nullptr;
    pDefaultTextureDiffuseMap = nullptr;
    pDefaultTextureDissolvePattern = nullptr;
}

}  // namespace BSGraphics
