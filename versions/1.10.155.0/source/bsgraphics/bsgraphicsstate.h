#pragma once
#include <directxmath.h>
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsenums.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTArrayHeapAllocator;
class NiCamera;
class NiFrustum;
class NiPoint3;
class NiTexture;
namespace BSGraphics { class Texture; struct CameraStateData; struct FogStateType; }

namespace BSGraphics {

struct FogStateType {
    FogStateType() : Power(0.0f), Clamp(0.0f), HighDensityScale(0.0f), fpadding(0.0f) {}
    NiPoint4 RangeData;  // 0x0
    NiColor NearLowColor;  // 0x10
    float Power;  // 0x1c
    NiColor NearHighColor;  // 0x20
    float Clamp;  // 0x2c
    NiColor FarLowColor;  // 0x30
    float HighDensityScale;  // 0x3c
    NiColor FarHighColor;  // 0x40
    float fpadding;  // 0x4c
    NiPoint4 HighLowRangeData;  // 0x50
};

struct CameraStateData {
    CameraStateData() : pReferenceCamera(0), UseJitter(true) {}
    BSGraphics::ViewData CamViewData;  // 0x0
    NiPoint3 PosAdjust;  // 0x210
    NiPoint3 CurrentPosAdjust;  // 0x21c
    NiPoint3 PreviousPosAdjust;  // 0x228
    const NiCamera * pReferenceCamera;  // 0x238
    bool UseJitter;  // 0x240
};

class State {
public:
    State();
    ~State();
    void SetCameraData(const NiCamera * apCamera, bool aAddJitter, const float aDepthNear, const float aDepthFar);
    void CacheCameraData(const NiCamera * apCamera, bool aAddJitter);
    void UpdateAllPreviousFrameCameraData();
    void SetFogState(const BSGraphics::FogStateType & aFogState) { FogState = aFogState; }
    void CalculateCameraViewProj(DirectX::XMMATRIX & aViewMat, DirectX::XMMATRIX & aProjMat, DirectX::XMMATRIX & aViewProjMat, const NiPoint3 & kWorldDir, const NiPoint3 & kWorldUp, const NiPoint3 & kWorldRight, const NiFrustum & kFrustum) const;
    void SetScreenSpaceCameraData(const NiRect<float> * apPort);
    void SetCameraViewPort(const NiRect<float> & kPort, float afNearDepth, float afFarDepth);
    float GetBackBufferAspectRatio() const { return static_cast<float>(uiBackBufferWidth) / static_cast<float>(uiBackBufferHeight); }
    bool GetWideScreen() const;
    void CreateDefaultTextures();
    void DestroyDefaultTextures();
    bool GetIsDefaultTexture(NiTexture * apTexture) const;
    void SetCommitTexturesOnCreation(bool aCommit) { CommitTexturesOnCreation = aCommit; }
    bool QCommitTexturesOnCreation() const { return CommitTexturesOnCreation; }
    void SetImmediateTextureLoads(bool abVal) { ImmediateTextureLoads = abVal; }
    bool QImmediateTextureLoads() const { return ImmediateTextureLoads; }
    void UpdateTemporalData();
    static float Halton(float base, float index);
private:
    void BuildCameraStateData(BSGraphics::CameraStateData & arCameraStateData, const NiCamera * apCamera, bool aAddJitter);
    void ApplyCameraStateData(BSGraphics::CameraStateData & arCameraStateData, const NiRect<float> & arViewport, const float aDepthNear, const float aDepthFar);
    void UpdatePreviousFrameCameraData(BSGraphics::CameraStateData & arCameraStateData);
    BSGraphics::CameraStateData * FindCameraStateData(const NiCamera * apCamera, bool aAddJitter);
public:
    unsigned int iCurrentFrame;  // 0x0
    float fOffsetX;  // 0x4
    float fOffsetY;  // 0x8
    unsigned int iCurrentFrameOffset;  // 0xc
    unsigned int iPreviousFrameOffset;  // 0x10
    BSGraphics::FogStateType FogState;  // 0x14
    BSGraphics::MultiSampleLevel uiMultiSample;  // 0x74
    unsigned int uiBackBufferWidth;  // 0x78
    unsigned int uiBackBufferHeight;  // 0x7c
    unsigned int uiScreenWidth;  // 0x80
    unsigned int uiScreenHeight;  // 0x84
    NiRect<float> kFrameBufferViewport;  // 0x88
    unsigned int uiFrameCount;  // 0x98
    unsigned int uiFrameID;  // 0x9c
    bool bInsideFrame;  // 0xa0
    bool bLetterbox;  // 0xa1
    bool bAllowDepthBufferAsTexture;  // 0xa2
    bool bShadows;  // 0xa3
    bool bCompiledShaderThisFrame;  // 0xa4
    BSGraphics::TAA_STATE TaaState;  // 0xa8
    unsigned int TaaDisableCounter;  // 0xac
    unsigned int TrijuiceState;  // 0xb0
    NiPointer<NiTexture> pDefaultTextureBlack;  // 0xb8
    NiPointer<NiTexture> pDefaultTextureWhite;  // 0xc0
    NiPointer<NiTexture> pDefaultTextureGrey;  // 0xc8
    NiPointer<NiTexture> pDefaultHeightMap;  // 0xd0
    NiPointer<NiTexture> pDefaultReflectionCubeMap;  // 0xd8
    NiPointer<NiTexture> pDefaultFaceDetailMap;  // 0xe0
    NiPointer<NiTexture> pDefaultHighFreqNormalMap;  // 0xe8
    NiPointer<NiTexture> pDefaultTexEffectMap;  // 0xf0
    NiPointer<NiTexture> pDefaultTextureWhiteNoiseMap;  // 0xf8
    NiPointer<NiTexture> pDefaultTextureWhiteNoiseMapSmall;  // 0x100
    NiPointer<NiTexture> pDefaultTextureNormalMap;  // 0x108
    NiPointer<NiTexture> pDefaultTextureDiffuseMap;  // 0x110
    NiPointer<NiTexture> pDefaultSplineMap;  // 0x118
    NiPointer<NiTexture> pDefaultTextureDissolvePattern;  // 0x120
    BSGraphics::Texture * pDefaultImagespaceLUT;  // 0x128
    NiPointer<NiTexture> pRotatedPoissonDiscLookupMap;  // 0x130
    unsigned int PresentImmediateThreshold;  // 0x138
    unsigned int PresentFlag;  // 0x13c
private:
    BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator> kCameraDataCacheA;  // 0x140
    BSGraphics::CameraStateData CameraState;  // 0x160
    bool CommitTexturesOnCreation;  // 0x3b0
    bool ImmediateTextureLoads;  // 0x3b1
};

extern State gState;

}  // namespace BSGraphics
