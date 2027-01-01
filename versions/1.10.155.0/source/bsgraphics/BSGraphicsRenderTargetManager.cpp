#include "bscore/bstarray.h"
#include "bscore/bstlist.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

using namespace BSGraphics;
namespace BSGraphics {
extern Renderer gRenderer;
}
namespace {
RenderTargetManager::TTargetHandles<RenderTargetProperties> *RenderTargetA[100];
RenderTargetManager::TargetHandle *RenderTargetReservationA[100];
RenderTargetManager::Persistency RenderTargetPersistencyA[100];
RenderTargetManager::TTargetHandles<DepthStencilTargetProperties> *DepthStencilTargetA[12];
RenderTargetManager::TargetHandle *DepthStencilTargetReservationA[12];
RenderTargetManager::Persistency DepthStencilTargetPersistencyA[12];
RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties> *CubeMapRenderTargetA[1];
RenderTargetManager::TargetHandle *CubeMapRenderTargetReservationA[1];
RenderTargetManager::Persistency CubeMapRenderTargetPersistencyA[1];
}

SettingT<INISettingCollection> bForceAllRenderTarget("bForceAllRenderTarget:Display", true);

namespace {

BSTArray<RenderTargetManager::TTargetHandles<RenderTargetProperties> *, BSTArrayHeapAllocator> RenderTargetHandleA;
BSTArray<RenderTargetManager::TTargetHandles<DepthStencilTargetProperties> *, BSTArrayHeapAllocator> DepthStencilTargetHandleA;
BSTArray<RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator> CubeMapRenderTargetHandleA;

// The handles of the targets that are the same as arProps, or null.
template <class T>
void FindHandles(RenderTargetManager::TTargetHandles<T> *&aprHandles, const T &arProps,
                 BSTArray<RenderTargetManager::TTargetHandles<T> *, BSTArrayHeapAllocator> &arList) {
    aprHandles = nullptr;
    arList.ForEach([&](RenderTargetManager::TTargetHandles<T> *apHandles) -> BSContainer::ForEachResult {
        if (apHandles->Properties == arProps) {
            aprHandles = apHandles;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
}

// Takes a target that nobody has, or that aTarget had before.
bool AcquireTarget(RenderTargetManager::TargetHandle &arHandle, int aTarget, unsigned int &arId, RenderTargetManager::TargetHandle *&apReservation) {
    int iold = arHandle.Reserved.CAS(-1, aTarget);
    if (iold == aTarget || iold == -1) {
        arId = arHandle.TargetId;
        apReservation = &arHandle;
        return true;
    }
    return false;
}

void ReleaseTarget(RenderTargetManager::TargetHandle &arHandle, int aTarget, unsigned int &arId) {
    arHandle.Reserved.CAS(aTarget, -1);
    arId = 0xFFFFFFFF;
}

}  // namespace

namespace BSGraphics {

RenderTargetManager gRenderTargetManager;

RenderTargetManager::RenderTargetManager() :
    fDynamicWidthRatio(1.0f),
    fDynamicHeightRatio(1.0f),
    fLowestWidthRatio(0.8333333f),
    fLowestHeightRatio(1.0f),
    fRatioIncreasePerSeconds(0.029166667f),
    fRatioDecreasePerSeconds(0.07083333f),
    fMovementDelta(0.2f),
    bIncreaseResolution(true),
    bFreezeResolution(false),
    bUpdateResolutionOnlyWhenMoving(true),
    bUseDynamicResolutionViewportAsDefaultViewport(true),
    bIsDynamicResolutionCurrentlyActivated(false),
    iNbFramePause(30),
    uiDynamicResolutionDisabled(0),
    Create(nullptr) {
    InitializeTargets();
}

RenderTargetManager::~RenderTargetManager() {
}

void RenderTargetManager::SetFrameBufferProperties(const RenderTargetProperties &arProperties) {
    pRenderTargetDataA[0] = arProperties;
}

void RenderTargetManager::CreateRenderTarget(int aIndex, const RenderTargetProperties &arProperties, TARGET_PERSISTENCY aPersistent) {
    if (bForceAllRenderTarget.Bool())
        aPersistent = TARGET_PERSISTENCY_ALWAYS;

    pRenderTargetDataA[aIndex] = arProperties;
    if (arProperties.iMipLevel >= 0)
        pRenderTargetDataA[aIndex].uiTextureTarget = RenderTargetIdA[arProperties.uiTextureTarget];
    RenderTargetPersistencyA[aIndex].m_Persistency = aPersistent;
    switch (aPersistent) {
    case TARGET_PERSISTENCY_ALWAYS:
        RenderTargetIdA[aIndex] = gRenderer.CreateRenderTarget(aIndex, L"Render target", pRenderTargetDataA[aIndex]);
        RenderTargetReservationA[aIndex] = reinterpret_cast<TargetHandle *>(-1);
        break;
    case TARGET_PERSISTENCY_SHARED: {
        RenderTargetIdA[aIndex] = 0xFFFFFFFF;
        RenderTargetReservationA[aIndex] = nullptr;
        TTargetHandles<RenderTargetProperties> *phandles;
        FindHandles(phandles, arProperties, RenderTargetHandleA);
        if (!phandles) {
            phandles = new TTargetHandles<RenderTargetProperties>;
            phandles->Properties = arProperties;
            RenderTargetHandleA.Add(phandles);
        }
        RenderTargetA[aIndex] = phandles;
        break;
    }
    case TARGET_PERSISTENCY_NEVER:
        RenderTargetReservationA[aIndex] = nullptr;
        RenderTargetA[aIndex] = nullptr;
        break;
    }
}

void RenderTargetManager::SetRenderTargetPersistency(int aIndex, bool aPersistent) {
    if (RenderTargetReservationA[aIndex] != reinterpret_cast<TargetHandle *>(-1))
        RenderTargetPersistencyA[aIndex].m_KeepTarget = aPersistent;
}

void RenderTargetManager::CreateDepthStencilTarget(int aIndex, const DepthStencilTargetProperties &arProperties, TARGET_PERSISTENCY aPersistent) {
    if (bForceAllRenderTarget.Bool())
        aPersistent = TARGET_PERSISTENCY_ALWAYS;

    pDepthStencilTargetDataA[aIndex] = arProperties;
    DepthStencilTargetPersistencyA[aIndex].m_Persistency = aPersistent;
    switch (aPersistent) {
    case TARGET_PERSISTENCY_ALWAYS:
        DepthStencilTargetIdA[aIndex] = gRenderer.CreateDepthStencilTarget(aIndex, L"Depth/stencil target", pDepthStencilTargetDataA[aIndex]);
        DepthStencilTargetReservationA[aIndex] = reinterpret_cast<TargetHandle *>(-1);
        break;
    case TARGET_PERSISTENCY_SHARED: {
        DepthStencilTargetIdA[aIndex] = 0xFFFFFFFF;
        DepthStencilTargetReservationA[aIndex] = nullptr;
        TTargetHandles<DepthStencilTargetProperties> *phandles;
        FindHandles(phandles, arProperties, DepthStencilTargetHandleA);
        if (!phandles) {
            phandles = new TTargetHandles<DepthStencilTargetProperties>;
            phandles->Properties = arProperties;
            DepthStencilTargetHandleA.Add(phandles);
        }
        DepthStencilTargetA[aIndex] = phandles;
        break;
    }
    case TARGET_PERSISTENCY_NEVER:
        DepthStencilTargetReservationA[aIndex] = nullptr;
        DepthStencilTargetA[aIndex] = nullptr;
        break;
    }
}

void RenderTargetManager::CreateCubeMapRenderTarget(int aIndex, const CubeMapRenderTargetProperties &arProperties, TARGET_PERSISTENCY aPersistent) {
    if (bForceAllRenderTarget.Bool())
        aPersistent = TARGET_PERSISTENCY_ALWAYS;

    pCubeMapRenderTargetDataA[aIndex] = arProperties;
    CubeMapRenderTargetPersistencyA[aIndex].m_Persistency = aPersistent;
    switch (aPersistent) {
    case TARGET_PERSISTENCY_ALWAYS:
        CubeMapRenderTargetIdA[aIndex] = gRenderer.CreateCubeMapRenderTarget(aIndex, L"Cubemap target", pCubeMapRenderTargetDataA[aIndex]);
        break;
    case TARGET_PERSISTENCY_SHARED: {
        CubeMapRenderTargetIdA[aIndex] = 0xFFFFFFFF;
        CubeMapRenderTargetReservationA[aIndex] = nullptr;
        TTargetHandles<CubeMapRenderTargetProperties> *phandles;
        FindHandles(phandles, arProperties, CubeMapRenderTargetHandleA);
        if (!phandles) {
            phandles = new TTargetHandles<CubeMapRenderTargetProperties>;
            phandles->Properties = arProperties;
            CubeMapRenderTargetHandleA.Add(phandles);
        }
        CubeMapRenderTargetA[aIndex] = phandles;
        break;
    }
    case TARGET_PERSISTENCY_NEVER:
        CubeMapRenderTargetReservationA[aIndex] = nullptr;
        CubeMapRenderTargetA[aIndex] = nullptr;
        break;
    }
}

void RenderTargetManager::SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.CurrentCubeMapRenderTargetIndex = -1;
    if (aIndex == 0)
        rshadowState.CurrentRenderTargetIndex = aRenderTarget;
    int target = -1;
    if (aRenderTarget != -1)
        target = RenderTargetIdA[aRenderTarget];
    gRenderer.SetRenderTarget(rshadowState, aIndex, target, aMode);
}

void RenderTargetManager::SetCurrentViewportCustomDimensions(unsigned int aiWidth, unsigned int aiHeight) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    gRenderer.UpdateViewPort(rshadowState, aiWidth, aiHeight, false);
}

void RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport(bool aUseDynamicResolutionViewport) {
    bUseDynamicResolutionViewportAsDefaultViewport = aUseDynamicResolutionViewport;
}

void RenderTargetManager::SetCurrentViewportDefault() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    gRenderer.UpdateViewPort(rshadowState, 0, 0, !bUseDynamicResolutionViewportAsDefaultViewport);
}

void RenderTargetManager::SetCurrentViewportForceToRenderTargetDimensions() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    gRenderer.UpdateViewPort(rshadowState, 0, 0, true);
}

void RenderTargetManager::SetEnableDynamicResolution(bool abEnableDynamicResolution) {
    if (!abEnableDynamicResolution) {
        uiDynamicResolutionDisabled++;
    } else {
        if (uiDynamicResolutionDisabled > 0)
            uiDynamicResolutionDisabled--;
    }
}

void RenderTargetManager::UpdateDynamicResolution(NiPoint3 aCurrentWorldPos, NiPoint3 aPreviousWorldPos, NiPoint3 aCurrentWorldDir,
                                                  NiPoint3 aPreviousWorldDir) {
    if (!QGetEnableDynamicResolution()) {
        fDynamicHeightRatio = 1.0f;
        fDynamicWidthRatio = 1.0f;
        bIncreaseResolution = true;
    } else {
        bool isMoving = false;
        if (!aCurrentWorldPos.CloseEnough(aPreviousWorldPos, fMovementDelta) || !aCurrentWorldDir.CloseEnough(aPreviousWorldDir, fMovementDelta * 0.05f))
            isMoving = true;

        if (!bFreezeResolution) {
            if (bIncreaseResolution) {
                if (iNbFramesSinceLastIncrease >= iNbFramePause && (!bUpdateResolutionOnlyWhenMoving || isMoving)) {
                    SetDynamicHeightRatio(fDynamicHeightRatio + fRatioIncreasePerSeconds);
                    SetDynamicWidthRatio(fDynamicWidthRatio + fRatioIncreasePerSeconds);
                    fDynamicHeightRatio = fDynamicHeightRatio > 1.0f ? 1.0f : fDynamicHeightRatio;
                    fDynamicWidthRatio = fDynamicWidthRatio > 1.0f ? 1.0f : fDynamicWidthRatio;
                    iNbFramesSinceLastIncrease = 0;
                } else {
                    iNbFramesSinceLastIncrease++;
                }
            } else {
                fDynamicHeightRatio -= fRatioDecreasePerSeconds;
                fDynamicWidthRatio -= fRatioDecreasePerSeconds;
                SetDynamicHeightRatio(fDynamicHeightRatio < fLowestHeightRatio ? fLowestHeightRatio : fDynamicHeightRatio);
                SetDynamicWidthRatio(fDynamicWidthRatio < fLowestWidthRatio ? fLowestWidthRatio : fDynamicWidthRatio);
            }
        } else {
            SetDynamicHeightRatio(fLowestHeightRatio);
            SetDynamicWidthRatio(fLowestWidthRatio);
        }
    }

    if (fDynamicHeightRatio != 1.0f || fDynamicWidthRatio != 1.0f)
        bIsDynamicResolutionCurrentlyActivated = true;
    else
        bIsDynamicResolutionCurrentlyActivated = false;
}

void RenderTargetManager::SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abUseHTILE) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.CurrentDepthStencilTargetIndex = aDepthStencilTarget;
    gRenderer.SetDepthStencilTarget(rshadowState, DepthStencilTargetIdA[aDepthStencilTarget], aMode, aSlice, abUseHTILE);
}

void RenderTargetManager::SetCurrentCubeMapRenderTarget(int aRenderTarget, SetRenderTargetMode aMode, int aView) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.CurrentCubeMapRenderTargetIndex = aRenderTarget;
    int target = aRenderTarget == -1 ? -1 : CubeMapRenderTargetIdA[aRenderTarget];
    gRenderer.SetCubeMapRenderTarget(rshadowState, target, aMode, aView);
}

unsigned int RenderTargetManager::QCurrentRenderTargetWidth() const {
    RendererShadowState &rshadowState = GetRendererShadowState();
    return rshadowState.CurrentRenderTargetIndex >= 0       ? pRenderTargetDataA[rshadowState.CurrentRenderTargetIndex].uiWidth
           : rshadowState.CurrentDepthStencilTargetIndex > 0 ? pDepthStencilTargetDataA[rshadowState.CurrentDepthStencilTargetIndex].uiWidth
                                                             : 0;
}

unsigned int RenderTargetManager::QCurrentRenderTargetHeight() const {
    RendererShadowState &rshadowState = GetRendererShadowState();
    return rshadowState.CurrentRenderTargetIndex >= 0       ? pRenderTargetDataA[rshadowState.CurrentRenderTargetIndex].uiHeight
           : rshadowState.CurrentDepthStencilTargetIndex > 0 ? pDepthStencilTargetDataA[rshadowState.CurrentDepthStencilTargetIndex].uiHeight
                                                             : 0;
}

int RenderTargetManager::QCurrentRenderTarget() const {
    return GetRendererShadowState().CurrentRenderTargetIndex;
}

int RenderTargetManager::QCurrentPlatformRenderTarget() const {
    return RenderTargetIdA[GetRendererShadowState().CurrentRenderTargetIndex];
}

int RenderTargetManager::QCurrentDepthStencilTarget() const {
    return GetRendererShadowState().CurrentDepthStencilTargetIndex;
}

int RenderTargetManager::QCurrentPlatformDepthStencilTarget() const {
    return DepthStencilTargetIdA[GetRendererShadowState().CurrentDepthStencilTargetIndex];
}

unsigned int RenderTargetManager::QShadowMapArrayDepthStencil() {
    return 6;
}

unsigned int RenderTargetManager::QCurrentCubeMapRenderTargetWidth() const {
    RendererShadowState &rshadowState = GetRendererShadowState();
    return pCubeMapRenderTargetDataA[rshadowState.CurrentCubeMapRenderTargetIndex].uiWidth;
}

unsigned int RenderTargetManager::QCurrentCubeMapRenderTargetHeight() const {
    RendererShadowState &rshadowState = GetRendererShadowState();
    return pCubeMapRenderTargetDataA[rshadowState.CurrentCubeMapRenderTargetIndex].uiHeight;
}

int RenderTargetManager::QCurrentCubeMapRenderTarget() const {
    return GetRendererShadowState().CurrentCubeMapRenderTargetIndex;
}

int RenderTargetManager::QCurrentPlatformCubeMapRenderTarget() const {
    return CubeMapRenderTargetIdA[GetRendererShadowState().CurrentCubeMapRenderTargetIndex];
}

void RenderTargetManager::SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy) {
    gRenderer.SetTextureRenderTarget(aStage, RenderTargetIdA[aRenderTarget], aCopy);
}

void RenderTargetManager::SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, TextureAddressMode aMode, bool aCopy) {
    gRenderer.SetTextureRenderTarget(aStage, RenderTargetIdA[aRenderTarget], aCopy);
    gRenderer.SetTextureAddressMode(aStage, aMode);
}

void RenderTargetManager::SetTextureDepth(unsigned int aStage, int aDepthTarget) {
    gRenderer.SetTextureDepth(aStage, DepthStencilTargetIdA[aDepthTarget]);
}

void RenderTargetManager::SetTextureDepth(unsigned int aStage, int aDepthTarget, TextureAddressMode aMode) {
    gRenderer.SetTextureDepth(aStage, DepthStencilTargetIdA[aDepthTarget]);
    gRenderer.SetTextureAddressMode(aStage, aMode);
}

void RenderTargetManager::SetTextureStencil(unsigned int aStage, int aStencilTarget) {
    gRenderer.SetTextureStencil(aStage, DepthStencilTargetIdA[aStencilTarget]);
}

void RenderTargetManager::SetTextureStencil(unsigned int aStage, int aStencilTarget, TextureAddressMode aMode) {
    gRenderer.SetTextureStencil(aStage, DepthStencilTargetIdA[aStencilTarget]);
    gRenderer.SetTextureAddressMode(aStage, aMode);
}

void RenderTargetManager::SetTextureCubeMap(unsigned int aStage, int aCubemapTarget) {
    gRenderer.SetTextureCubeMapRenderTarget(aStage, CubeMapRenderTargetIdA[aCubemapTarget]);
}

void RenderTargetManager::AcquireRenderTarget(int aRenderTarget) {
    AcquireTarget(aRenderTarget, RenderTargetPersistencyA[aRenderTarget], pRenderTargetDataA[aRenderTarget], RenderTargetIdA[aRenderTarget],
                  RenderTargetReservationA[aRenderTarget], RenderTargetA[aRenderTarget]);
}

void RenderTargetManager::AcquireDepthStencil(int aDepthTarget) {
    AcquireTarget(aDepthTarget, DepthStencilTargetPersistencyA[aDepthTarget], pDepthStencilTargetDataA[aDepthTarget], DepthStencilTargetIdA[aDepthTarget],
                  DepthStencilTargetReservationA[aDepthTarget], DepthStencilTargetA[aDepthTarget]);
}

void RenderTargetManager::AcquireCubemap(int aCubemapTarget) {
    AcquireTarget(aCubemapTarget, CubeMapRenderTargetPersistencyA[aCubemapTarget], pCubeMapRenderTargetDataA[aCubemapTarget], CubeMapRenderTargetIdA[aCubemapTarget],
                  CubeMapRenderTargetReservationA[aCubemapTarget], CubeMapRenderTargetA[aCubemapTarget]);
}

bool RenderTargetManager::QIsAcquiredRenderTarget(int aRenderTarget) const {
    return RenderTargetIdA[aRenderTarget] != 0xFFFFFFFF;
}

bool RenderTargetManager::QIsAcquiredDepthStencil(int aDepthStencilTarget) const {
    return DepthStencilTargetIdA[aDepthStencilTarget] != 0xFFFFFFFF;
}

bool RenderTargetManager::QIsAcquiredCubemap(int aCubemapTarget) const {
    return CubeMapRenderTargetIdA[aCubemapTarget] != 0xFFFFFFFF;
}

void RenderTargetManager::SetVSTextureRenderTarget(unsigned int aStage, int aRenderTarget, TextureAddressMode aeMode, bool aCopy) {
    gRenderer.SetVSTextureRenderTarget(aStage, RenderTargetIdA[aRenderTarget], aCopy);
    gRenderer.SetVSTextureAddressMode(aStage, aeMode);
}

void RenderTargetManager::SetVSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget, TextureAddressMode aeMode) {
    gRenderer.SetVSTextureDepthStencil(aStage, DepthStencilTargetIdA[aDepthStencilTarget]);
    gRenderer.SetVSTextureAddressMode(aStage, aeMode);
}

void RenderTargetManager::SetVSTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy) {
    gRenderer.SetVSTextureRenderTarget(aStage, RenderTargetIdA[aRenderTarget], aCopy);
}

void RenderTargetManager::SetVSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget) {
    gRenderer.SetVSTextureDepthStencil(aStage, DepthStencilTargetIdA[aDepthStencilTarget]);
}

void RenderTargetManager::SetCSTextureRenderTarget(unsigned int aStage, int aTarget, bool aCopy) {
    gRenderer.SetCSTextureRenderTarget(aStage, RenderTargetIdA[aTarget], aCopy);
}

void RenderTargetManager::SetCSTextureDepthStencil(unsigned int aStage, int aDepthStencilTarget) {
    gRenderer.SetCSTextureDepthStencil(aStage, DepthStencilTargetIdA[aDepthStencilTarget]);
}

void RenderTargetManager::CopyRenderTargetToRenderTargetCopy(int aTarget, int aTargetCopy) {
    gRenderer.CopyRenderTargetToRenderTargetCopy(RenderTargetIdA[aTarget], RenderTargetIdA[aTargetCopy]);
}

void RenderTargetManager::DecompressDepthStencilTarget(int aTarget) {
}

void RenderTargetManager::ResummarizeHTileDepthStencilTarget(int aTarget) {
}

void RenderTargetManager::SaveRenderTargetToFile(int aTarget, const char *apFilename, TextureFileFormat eFormat, bool aSaveAlphaChannel) {
    gRenderer.SaveRenderTargetToFile(RenderTargetIdA[aTarget], apFilename, eFormat, aSaveAlphaChannel);
}

Texture *RenderTargetManager::SaveRenderTargetToTexture(int aTarget, bool aForceSRGB, bool aMipMaps, Usage aeUsage) {
    return gRenderer.SaveRenderTargetToTexture(RenderTargetIdA[aTarget], aForceSRGB, aMipMaps, aeUsage);
}

void RenderTargetManager::AliasRenderTarget(int aTargetSrc, int aTargetAlias) {
    gRenderer.AliasRenderTarget(RenderTargetIdA[aTargetSrc], RenderTargetIdA[aTargetAlias]);
}

void RenderTargetManager::CopyRenderTargetToTexture(int aTarget, Texture *apTexture, bool aMipMaps, bool acceptSrgbConversion) {
    gRenderer.CopyRenderTargetToTexture(RenderTargetIdA[aTarget], apTexture, aMipMaps, acceptSrgbConversion);
}

void RenderTargetManager::CopyRenderTargetToClipboard(int aTarget) {
    gRenderer.CopyRenderTargetToClipboard(RenderTargetIdA[aTarget]);
}

void RenderTargetManager::GenerateMipsForRenderTarget(int aTarget) {
    gRenderer.GenerateMipsForRenderTarget(RenderTargetIdA[aTarget]);
}

void RenderTargetManager::SyncRenderTarget(int aTarget, unsigned int aSlot) {
}

void RenderTargetManager::SyncDepthTarget(const int aDepthTarget) {
}

unsigned int RenderTargetManager::GetPlatformTargetFromRenderTarget(int aTarget) {
    return RenderTargetIdA[aTarget];
}

unsigned int RenderTargetManager::GetPlatformTargetFromDepthStencilTarget(int aTarget) {
    return DepthStencilTargetIdA[aTarget];
}

template <class T>
void RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency, const T &arProperties, unsigned int &arId, TargetHandle *&apReservationA,
                                        TTargetHandles<T> *apTargetHandle) {
    if (apReservationA != reinterpret_cast<TargetHandle *>(-1)) {
        if (arId == 0xFFFFFFFF) {
            if (aPersistency.m_Persistency == TARGET_PERSISTENCY_NEVER) {
                arId = CreateTarget(arProperties);
            } else if (!apReservationA || !::AcquireTarget(*apReservationA, aTarget, arId, apReservationA)) {
                bool bfound = false;
                for (TargetHandle *phandle : apTargetHandle->TargetHandleL) {
                    if (phandle->Reserved == -1 && ::AcquireTarget(*phandle, aTarget, arId, apReservationA)) {
                        bfound = true;
                        break;
                    }
                }

                if (!bfound) {
                    TargetHandle *handle = new TargetHandle;
                    handle->TargetId = CreateTarget(arProperties);
                    ::AcquireTarget(*handle, aTarget, arId, apReservationA);
                    apTargetHandle->TargetHandleL.AddBack(handle);
                }
            }
        }

        if (apReservationA != reinterpret_cast<TargetHandle *>(-1) && aPersistency.m_Persistency != TARGET_PERSISTENCY_NEVER)
            apReservationA->AcquireCount++;
    }
}

unsigned int RenderTargetManager::CreateTarget(const RenderTargetProperties &arProps) {
    return gRenderer.CreateRenderTarget(-1, L"Shared target", arProps);
}

unsigned int RenderTargetManager::CreateTarget(const DepthStencilTargetProperties &arProps) {
    return gRenderer.CreateDepthStencilTarget(-1, L"Shared target", arProps);
}

unsigned int RenderTargetManager::CreateTarget(const CubeMapRenderTargetProperties &arProps) {
    return gRenderer.CreateCubeMapRenderTarget(-1, L"Shared target", arProps);
}

void RenderTargetManager::DestroyTarget(unsigned int aTarget, const RenderTargetProperties *apProps) {
    gRenderer.DestroyRenderTarget(aTarget);
}

void RenderTargetManager::DestroyTarget(unsigned int aTarget, const DepthStencilTargetProperties *apProps) {
    gRenderer.DestroyDepthStencilTarget(aTarget);
}

void RenderTargetManager::DestroyTarget(unsigned int aTarget, const CubeMapRenderTargetProperties *apProps) {
    gRenderer.DestroyCubeMapRenderTarget(aTarget);
}

bool RenderTargetManager::MustBeKept(Persistency aPersistency) {
    return aPersistency.m_Persistency == TARGET_PERSISTENCY_ALWAYS || aPersistency.m_KeepTarget;
}

void RenderTargetManager::DestroyRenderTargets() {
    for (int i = 1; i < 100; i++) {
        switch (RenderTargetPersistencyA[i].m_Persistency) {
        case TARGET_PERSISTENCY_ALWAYS:
        case TARGET_PERSISTENCY_NEVER:
            if (RenderTargetIdA[i] != 0xFFFFFFFF)
                DestroyTarget(RenderTargetIdA[i], &pRenderTargetDataA[i]);
            break;
        case TARGET_PERSISTENCY_SHARED: {
            TTargetHandles<RenderTargetProperties> *phandles = RenderTargetA[i];
            for (TargetHandle *phandle : phandles->TargetHandleL)
                DestroyTarget(phandle->TargetId, &pRenderTargetDataA[i]);
            phandles->TargetHandleL.Clear();
            break;
        }
        }
    }
    RenderTargetHandleA.Clear(true);

    for (int i = 1; i < 12; i++) {
        switch (DepthStencilTargetPersistencyA[i].m_Persistency) {
        case TARGET_PERSISTENCY_ALWAYS:
        case TARGET_PERSISTENCY_NEVER:
            if (DepthStencilTargetIdA[i] != 0xFFFFFFFF)
                DestroyTarget(DepthStencilTargetIdA[i], &pDepthStencilTargetDataA[i]);
            break;
        case TARGET_PERSISTENCY_SHARED: {
            TTargetHandles<DepthStencilTargetProperties> *phandles = DepthStencilTargetA[i];
            for (TargetHandle *phandle : phandles->TargetHandleL)
                DestroyTarget(phandle->TargetId, &pDepthStencilTargetDataA[i]);
            phandles->TargetHandleL.Clear();
            break;
        }
        }
    }
    DepthStencilTargetHandleA.Clear(true);

    for (int i = 0; i < 1; i++) {
        switch (CubeMapRenderTargetPersistencyA[i].m_Persistency) {
        case TARGET_PERSISTENCY_ALWAYS:
        case TARGET_PERSISTENCY_NEVER:
            if (CubeMapRenderTargetIdA[i] != 0xFFFFFFFF)
                DestroyTarget(CubeMapRenderTargetIdA[i], &pCubeMapRenderTargetDataA[i]);
            break;
        case TARGET_PERSISTENCY_SHARED: {
            TTargetHandles<CubeMapRenderTargetProperties> *phandles = CubeMapRenderTargetA[i];
            for (TargetHandle *phandle : phandles->TargetHandleL)
                DestroyTarget(phandle->TargetId, &pCubeMapRenderTargetDataA[i]);
            phandles->TargetHandleL.Clear();
            break;
        }
        }
    }
    CubeMapRenderTargetHandleA.Clear(true);

    InitializeTargets();
}

void RenderTargetManager::InitializeTargets() {
    for (unsigned int i = 1; i < 100; i++) {
        RenderTargetIdA[i] = 0xFFFFFFFF;
        RenderTargetReservationA[i] = nullptr;
        RenderTargetA[i] = nullptr;
        RenderTargetPersistencyA[i].m_Persistency = TARGET_PERSISTENCY_NEVER;
        RenderTargetPersistencyA[i].m_KeepTarget = false;
    }

    for (unsigned int i = 1; i < 12; i++) {
        DepthStencilTargetIdA[i] = 0xFFFFFFFF;
        DepthStencilTargetReservationA[i] = nullptr;
        DepthStencilTargetA[i] = nullptr;
        DepthStencilTargetPersistencyA[i].m_Persistency = TARGET_PERSISTENCY_NEVER;
        DepthStencilTargetPersistencyA[i].m_KeepTarget = false;
    }

    for (unsigned int i = 0; i < 1; i++) {
        CubeMapRenderTargetIdA[i] = 0xFFFFFFFF;
        CubeMapRenderTargetReservationA[i] = nullptr;
        CubeMapRenderTargetA[i] = nullptr;
        CubeMapRenderTargetPersistencyA[i].m_Persistency = TARGET_PERSISTENCY_NEVER;
        CubeMapRenderTargetPersistencyA[i].m_KeepTarget = false;
    }

    // The first ones are those of the frame buffer.
    RenderTargetIdA[0] = 0;
    RenderTargetReservationA[0] = reinterpret_cast<TargetHandle *>(-1);
    RenderTargetPersistencyA[0].m_Persistency = TARGET_PERSISTENCY_ALWAYS;
    DepthStencilTargetIdA[0] = 0;
    DepthStencilTargetReservationA[0] = reinterpret_cast<TargetHandle *>(-1);
    DepthStencilTargetPersistencyA[0].m_Persistency = TARGET_PERSISTENCY_ALWAYS;
}

}  // namespace BSGraphics
