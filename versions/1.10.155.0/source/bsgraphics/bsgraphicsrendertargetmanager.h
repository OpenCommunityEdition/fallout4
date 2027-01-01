#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bstlist.h"
#include "bsgraphics/bsgraphicstypes.h"

class NiPoint3;
template <class T> class BSTListHeapAllocator;
namespace BSGraphics { class Texture; }

namespace BSGraphics {

class RenderTargetManager {
public:
    enum TARGET_PERSISTENCY : char {
        TARGET_PERSISTENCY_SHARED,
        TARGET_PERSISTENCY_ALWAYS,
        TARGET_PERSISTENCY_NEVER,
    };
    struct TargetHandle {
        TargetHandle() : TargetId(0xFFFFFFFF), AcquireCount(0), Reserved(-1) {}
        unsigned int TargetId;  // 0x0
        BSTAtomicValue<int> AcquireCount;  // 0x4
        BSTAtomicValue<int> Reserved;  // 0x8
    };
    template <class T>
    struct TTargetHandles {
        T Properties;
        BSTList<BSGraphics::RenderTargetManager::TargetHandle *, BSTListHeapAllocator> TargetHandleL;
    };
    struct Persistency {
        BSGraphics::RenderTargetManager::TARGET_PERSISTENCY m_Persistency;  // 0x0
        bool m_KeepTarget;  // 0x1
    };
    typedef BSTList<BSGraphics::RenderTargetManager::TargetHandle *, BSTListHeapAllocator> TargetHandleList;
    typedef void (*CreateFunc)();
    RenderTargetManager();
    ~RenderTargetManager();
    void SetFrameBufferProperties(const BSGraphics::RenderTargetProperties & arProperties);
    void CreateRenderTarget(int aIndex, const BSGraphics::RenderTargetProperties & arProperties, BSGraphics::RenderTargetManager::TARGET_PERSISTENCY aPersistent);
    void CreateDepthStencilTarget(int aIndex, const BSGraphics::DepthStencilTargetProperties & arProperties, BSGraphics::RenderTargetManager::TARGET_PERSISTENCY aPersistent);
    void CreateCubeMapRenderTarget(int aIndex, const BSGraphics::CubeMapRenderTargetProperties & arProperties, BSGraphics::RenderTargetManager::TARGET_PERSISTENCY aPersistent);
    void SetRenderTargetPersistency(int aIndex, bool aPersistent);
    unsigned int QRenderTargetTextureWidth(int aIndex) const { return pRenderTargetDataA[aIndex].uiWidth; }
    unsigned int QRenderTargetTextureHeight(int aIndex) const { return pRenderTargetDataA[aIndex].uiHeight; }
    unsigned int QRenderTargetRenderingWidth(int aiIndex) const {
        return static_cast<__int64>(static_cast<float>(pRenderTargetDataA[aiIndex].uiWidth) * fDynamicWidthRatio);
    }
    unsigned int QRenderTargetRenderingHeight(int aiIndex) const {
        return static_cast<__int64>(static_cast<float>(pRenderTargetDataA[aiIndex].uiHeight) * fDynamicHeightRatio);
    }
    unsigned int QCurrentRenderTargetWidth() const;
    unsigned int QCurrentRenderTargetHeight() const;
    const BSGraphics::RenderTargetProperties * QRenderTargetProperties(int);
    int QCurrentRenderTarget() const;
    int QCurrentPlatformRenderTarget() const;
    unsigned int QDepthStencilTargetWidth(int aIndex) const { return pDepthStencilTargetDataA[aIndex].uiWidth; }
    unsigned int QDepthStencilTargetHeight(int aIndex) const { return pDepthStencilTargetDataA[aIndex].uiHeight; }
    int QCurrentDepthStencilTarget() const;
    int QCurrentPlatformDepthStencilTarget() const;
    unsigned int QShadowMapArrayDepthStencil();
    unsigned int QCubeMapRenderTargetWidth(int) const;
    unsigned int QCubeMapRenderTargetHeight(int) const;
    unsigned int QCurrentCubeMapRenderTargetWidth() const;
    unsigned int QCurrentCubeMapRenderTargetHeight() const;
    int QCurrentCubeMapRenderTarget() const;
    int QCurrentPlatformCubeMapRenderTarget() const;
    void SetCurrentRenderTarget(int aIndex, int aRenderTarget, BSGraphics::SetRenderTargetMode aMode);
    void SetCurrentDepthStencilTarget(int aDepthStencilTarget, BSGraphics::SetRenderTargetMode aMode, int aSlice, bool abUseHTILE);
    void SetCurrentCubeMapRenderTarget(int aRenderTarget, BSGraphics::SetRenderTargetMode aMode, int aView);
    void SetCurrentViewportCustomDimensions(unsigned int aiWidth, unsigned int aiHeight);
    void SetCurrentViewportDefault();
    void SetCurrentViewportForceToRenderTargetDimensions();
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool aUseDynamicResolutionViewport);
    bool GetUseDynamicResolutionViewportAsDefaultViewport() const { return bUseDynamicResolutionViewportAsDefaultViewport; }
    void UpdateDynamicResolution(NiPoint3 aCurrentWorldPos, NiPoint3 aPreviousWorldPos, NiPoint3 aCurrentWorldDir, NiPoint3 aPreviousWorldDir);
    float QGetDynamicWidthRatio() { return fDynamicWidthRatio; }
    void SetDynamicWidthRatio(float afDynamicWidthRatio) {
        *reinterpret_cast<unsigned int *>(&afDynamicWidthRatio) &= 0xFFFFC000;
        fDynamicWidthRatio = afDynamicWidthRatio;
    }
    float QGetDynamicHeightRatio() { return fDynamicHeightRatio; }
    void SetDynamicHeightRatio(float afDynamicHeightRatio) {
        *reinterpret_cast<unsigned int *>(&afDynamicHeightRatio) &= 0xFFFFC000;
        fDynamicHeightRatio = afDynamicHeightRatio;
    }
    bool QIsDynamicResolutionCurrentlyActivated() { return bIsDynamicResolutionCurrentlyActivated; }
    void SetLowestWidthRatio(float afLowestWidthRatio) { fLowestWidthRatio = afLowestWidthRatio; }
    void SetLowestHeightRatio(float afLowestHeightRatio) { fLowestHeightRatio = afLowestHeightRatio; }
    void SetFreezeDynamicResolution(bool abFreezeDynamicResolution) { bFreezeResolution = abFreezeDynamicResolution; }
    bool QGetFreezeDynamicResolution() { return bFreezeResolution; }
    bool QGetEnableDynamicResolution() { return uiDynamicResolutionDisabled.Get() == 0; }
    void SetEnableDynamicResolution(bool abEnableDynamicResolution);
    float QIncreaseSpeed() { return fRatioIncreasePerSeconds; }
    float QDecreaseSpeed() { return fRatioDecreasePerSeconds; }
    void SetIncreaseSpeedRatio(float afRatioIncreasePerSeconds) { fRatioIncreasePerSeconds = afRatioIncreasePerSeconds; }
    void SetDecreaseSpeedRatio(float afRatioDecreasePerSeconds) { fRatioDecreasePerSeconds = afRatioDecreasePerSeconds; }
    void SetIncreaseResolution(bool abIncreaseResolution) { bIncreaseResolution = abIncreaseResolution; }
    void SetMovementDelta(float afMovementDelta) { fMovementDelta = afMovementDelta; }
    void SetOnlyIncreaseWhenMoving(bool abOnlyIncreaeWhenMoving) { bUpdateResolutionOnlyWhenMoving = abOnlyIncreaeWhenMoving; }
    bool QOnlyIncreaseWhenMoving() { return bUpdateResolutionOnlyWhenMoving; }
    void SetNbFramePause(int aiNbFramesPause) { iNbFramePause = aiNbFramesPause; }
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, BSGraphics::TextureAddressMode aMode, bool aCopy);
    void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
    void SetTextureDepth(unsigned int aStage, int aDepthTarget, BSGraphics::TextureAddressMode aMode);
    void SetTextureDepth(unsigned int aStage, int aDepthTarget);
    void SetTextureStencil(unsigned int aStage, int aStencilTarget, BSGraphics::TextureAddressMode aMode);
    void SetTextureStencil(unsigned int aStage, int aStencilTarget);
    void SetTextureCubeMap(unsigned int aStage, int aCubemapTarget);
    void SetVSTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
    void SetVSTextureRenderTarget(unsigned int aStage, int aRenderTarget, BSGraphics::TextureAddressMode aeMode, bool aCopy);
    void SetVSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget);
    void SetVSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget, BSGraphics::TextureAddressMode aeMode);
    void SetCSTextureRenderTarget(unsigned int aStage, int aTarget, bool aCopy);
    void SetCSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget);
    void SetCSTextureDepthStencilHTILE(unsigned int, int);
    void SetCSUnorderedAccessTarget(unsigned int aIndex, int aTarget);
    void CopyRenderTargetToRenderTargetCopy(int aTarget, int aTargetCopy);
    void DecompressDepthStencilTarget(int aTarget);
    void ResummarizeHTileDepthStencilTarget(int aTarget);
    void SaveRenderTargetToFile(int aTarget, const char * apFilename, BSGraphics::TextureFileFormat eFormat, bool aSaveAlphaChannel);
    BSGraphics::Texture * SaveRenderTargetToTexture(int aTarget, bool aForceSRGB, bool aMipMaps, BSGraphics::Usage aeUsage);
    void AliasRenderTarget(int aTargetSrc, int aTargetAlias);
    void CopyRenderTargetToTexture(int aTarget, BSGraphics::Texture * apTexture, bool aMipMaps, bool acceptSrgbConversion);
    void CopyRenderTargetToClipboard(int aTarget);
    void GenerateMipsForRenderTarget(int aTarget);
    void AcquireRenderTarget(int aRenderTarget);
    void ReleaseRenderTarget(int aRenderTarget);
    void AcquireDepthStencil(int aDepthTarget);
    void ReleaseDepthStencil(int aDepthTarget);
    void AcquireCubemap(int aCubemapTarget);
    void ReleaseCubemap(int aCubemapTarget);
    bool QIsAcquiredRenderTarget(int aRenderTarget) const;
    bool QIsAcquiredDepthStencil(int aDepthStencilTarget) const;
    bool QIsAcquiredCubemap(int aCubemapTarget) const;
    void SyncRenderTarget(int aTarget, unsigned int aSlot);
    void SyncDepthTarget(const int aDepthTarget);
    void DestroyRenderTargets();
    unsigned int GetPlatformTargetFromRenderTarget(int aTarget);
    unsigned int GetPlatformTargetFromDepthStencilTarget(int aTarget);
    void SetRecreateRenderTargetsCallback(void (*apFunc)()) { Create = apFunc; }
    void RecreateRenderTargets() {
        DestroyRenderTargets();
        if (Create)
            Create();
    }
private:
    bool MustBeKept(BSGraphics::RenderTargetManager::Persistency aPersistency);
    void InitializeTargets();
    unsigned int CreateTarget(const BSGraphics::CubeMapRenderTargetProperties & arProps);
    unsigned int CreateTarget(const BSGraphics::DepthStencilTargetProperties & arProps);
    unsigned int CreateTarget(const BSGraphics::RenderTargetProperties & arProps);
    void DestroyTarget(unsigned int aTarget, const BSGraphics::CubeMapRenderTargetProperties * apProps);
    void DestroyTarget(unsigned int aTarget, const BSGraphics::DepthStencilTargetProperties * apProps);
    void DestroyTarget(unsigned int aTarget, const BSGraphics::RenderTargetProperties * apProps);
    template <class T>
    void AcquireTarget(int aTarget, BSGraphics::RenderTargetManager::Persistency aPersistency, const T & arProperties, unsigned int & arId, BSGraphics::RenderTargetManager::TargetHandle *& apReservationA, BSGraphics::RenderTargetManager::TTargetHandles<T> * apTargetHandle);
    template <class T>
    void ReleaseTarget(int aTarget, BSGraphics::RenderTargetManager::Persistency aPersistency, unsigned int & arId, BSGraphics::RenderTargetManager::TargetHandle * apReservationA);
public:
    static const int MAX_RENDER_TARGETS;
    static const int MAX_DEPTH_STENCIL_TARGETS;
    static const int MAX_CUBEMAP_RENDER_TARGETS;
private:
    BSGraphics::RenderTargetProperties pRenderTargetDataA[100];  // 0x0
    BSGraphics::DepthStencilTargetProperties pDepthStencilTargetDataA[12];  // 0xc80
    BSGraphics::CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];  // 0xda0
    unsigned int RenderTargetIdA[100];  // 0xdc4
    unsigned int DepthStencilTargetIdA[12];  // 0xf54
    unsigned int CubeMapRenderTargetIdA[1];  // 0xf84
#ifdef BETAVERSION
    bool Creating;
#endif
    float fDynamicWidthRatio;  // 0xf88
    float fDynamicHeightRatio;  // 0xf8c
    float fLowestWidthRatio;  // 0xf90
    float fLowestHeightRatio;  // 0xf94
    float fRatioIncreasePerSeconds;  // 0xf98
    float fRatioDecreasePerSeconds;  // 0xf9c
    float fMovementDelta;  // 0xfa0
    bool bIncreaseResolution;  // 0xfa4
    bool bFreezeResolution;  // 0xfa5
    bool bUpdateResolutionOnlyWhenMoving;  // 0xfa6
    bool bUseDynamicResolutionViewportAsDefaultViewport;  // 0xfa7
    bool bIsDynamicResolutionCurrentlyActivated;  // 0xfa8
    unsigned int iNbFramePause;  // 0xfac
    unsigned int iNbFramesSinceLastIncrease;  // 0xfb0
    BSTAtomicValue<unsigned int> uiDynamicResolutionDisabled;  // 0xfb4
    void (*Create)();  // 0xfb8
};

}  // namespace BSGraphics
