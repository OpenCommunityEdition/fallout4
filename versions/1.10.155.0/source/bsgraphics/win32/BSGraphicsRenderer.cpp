#include <DirectXPackedVector.h>
#include <comdef.h>
#include <d3d11.h>
#include <d3d11shader.h>
#include <stdlib.h>
#include "bscore/bsassert.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsgraphicsrenderer.local.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsgraphics/win32/directxtex/directxtex.h"
#include "bsmain/bsiostream.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bssubindextrishape.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/nvgodrays.h"
#include "bsshader/shadowscenenode.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"
#include "sdk/nvidia/include/nvapi.h"

#undef BS_FILE
#define BS_FILE "Win32\\BSGraphicsRenderer.cpp"
namespace { extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryPool; }
namespace BSGraphics { extern __declspec(thread) Context *pCurContext; }
namespace BSCoreMessage { void DebugString(const char *apFormat, ...); }
extern SettingT<INISettingCollection> fHairPrimSpecScale;
extern SettingT<INISettingCollection> fHairPrimSpecPow;
extern SettingT<INISettingCollection> fHairPrimSpecShift;
extern SettingT<INISettingCollection> fHairSecSpecScale;
extern SettingT<INISettingCollection> fHairSecSpecPow;
extern SettingT<INISettingCollection> fHairSecSpecShift;
namespace BSGraphics {
Renderer gRenderer;
extern RendererData *pData;
extern ID3D11DeviceContext *pImmediateContext;
extern ID3D11Device *pDevice;
extern unsigned int uiCurrentThread;
extern RendererWindow *pCurrentRenderWindow;
extern RenderTargetManager gRenderTargetManager;
extern SettingT<INIPrefSettingCollection> bMaximizeWindow;
extern SettingT<INIPrefSettingCollection> bTopMostWindow;
extern volatile unsigned int PresentBarrier;
extern unsigned int FrameIndex;
extern unsigned int ZPrePassDrawDataCount;
extern unsigned int FPZPrePassDrawDataCount;
extern unsigned int AlphaTestZPrePassDrawDataCount;
extern unsigned int FPAlphaTestZPrePassDrawDataCount;
extern unsigned int MergeInstancedZPrePassDrawDataCount;
extern unsigned int AlphaTestMergeInstancedZPrePassDrawDataCount;
extern VertexShader *pZPrePassShader;
extern VertexShader *pAlphaTestZPrePassShader;
extern PixelShader *pAlphaTestZPrePassShaderPS;
extern VertexShader *pZMergeInstancedZPrePassShader;
extern VertexShader *pAlphaTestMergeInstancedZPrePassShader;
extern PixelShader *pAlphaTestMergeInstancedZPrePassShaderPS;
extern VertexShader *pInstancedZPrePassShader;
extern VertexShader *pInstancedAlphaTestZPrePassShader;
extern PixelShader *pInstancedAlphaTestZPrePassShaderPS;
extern ID3D11Buffer *pZPrePassConstantBuffer;
extern ID3D11Buffer *pAlphaTestZPrePassConstantBufferPS;
extern ID3D11Buffer *pMergeInstancedZPrePassConstantBuffer;
extern ZPrePassDrawData pZPrePassDrawDataA[0x4000];
extern ZPrePassDrawData pFPZPrePassDrawDataA[0x4000];
extern MergeInstanceZPrePassDrawData pMergeInstancedZPrePassDrawDataA[0x4000];
extern AlphaTestZPrePassDrawData pAlphaTestZPrePassDrawDataA[0x4000];
extern AlphaTestZPrePassDrawData pFPAlphaTestZPrePassDrawDataA[0x4000];
extern AlphaTestMergeInstanceZPrePassDrawData pAlphaTestMergeInstancedZPrePassDrawDataA[0x4000];
extern BSTObjectArena<StructuredBuffer *, BSTObjectArenaHeapAlloc, 128> *pPendingStructuredBuffer;
extern BSTObjectArena<StructuredBuffer *, BSTObjectArenaHeapAlloc, 128> *pPendingStructuredBufferSwap;
extern __declspec(thread) unsigned int uiStreamingDynamicFlags;
ResourceCache<TriShape> TriShapeCache;
ResourceCache<DynamicTriShape> DynamicTriShapeCache;
ResourceCache<LineShape> LineShapeCache;
ResourceCache<DynamicLineShape> DynamicLineShapeCache;
ResourceCache<TriShapeDataAccess> TriShapeDataAccessCache;
extern OcclusionQuery OcclusionQueryA[256];
extern BSTLocklessQueue::PtrMultiProdCons<OcclusionQuery, 512, 0> OcclusionQueryPool;
extern ID3D11DeviceContext *pMainContext;
static float VS_CB_SCRATCH[128];
static float PS_CB_SCRATCH[128];
static float HS_CB_SCRATCH[128];
static float DS_CB_SCRATCH[128];
static float CS_CB_SCRATCH[128];
extern __declspec(thread) float VertexScratchBufferA[128];
extern __declspec(thread) float PixelScratchBufferA[128];
extern __declspec(thread) float DomainScratchBufferA[128];
extern __declspec(thread) float HullScratchBufferA[128];
extern __declspec(thread) float ComputeScratchBufferA[128];
}
namespace BSGraphics {
extern char *pUCodeBuffer;
extern ID3D11DepthStencilState *DepthStencilStateObject[][39];
extern ID3D11DepthStencilState *DepthStencilExStateObject[];
extern ID3D11RasterizerState *RasterStateObject[][3][9][2];
extern ID3D11BlendState *AlphaBlendStateObject[][2][13];
extern ID3D11SamplerState *SamplerStateObject[][5][16];

BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> &GetInputLayoutMap();
ID3D11Buffer *&GetDynamicVertexBuffer(unsigned int auiIndex);
unsigned int &GetCurrentDynamicVertexBuffer();
unsigned int &GetCurrentDynamicVertexBufferOffset();
ID3D11InputLayout *CreateInputLayout(unsigned __int64 auiVertexDesc);
void *AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext *apContext, unsigned int auiSize, unsigned int &aruiOffset, unsigned int &aruiIndex);
void SetDirtyStates(bool abFlush, bool abIsComputeShader);
void WaitBufferUntilReady(const Buffer *apBuffer, ID3D11DeviceContext *apContext);
void WaitBufferUntilReady(const Buffer *apBuffer, bool aShouldEscalateRequest);
void WaitStructuredBufferUntilReady(const StructuredBuffer *apBuffer, bool aShouldEscalateRequest);
ID3D11Query *AllocateEventQuery();
void ReleaseEventQuery(ID3D11Query *apQuery);
unsigned int GetFormatBPP(Format aeFormat);
TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB, bool abWait);
void *AllocateUCodeBuffer(unsigned int auiSize);
void *IsCacheFileValid(const char *apCacheFilename, const char *apShaderFilename);
PixelShader *CreatePixelShader();
DXGI_FORMAT MakeSRGB(DXGI_FORMAT aeFormat);
void CreateSwapChainRenderTarget(unsigned int auiIndex);
void InitD3D(const RendererInitOSData &aOSData);
void CreateD3DAndSwapChain();
void CreateConstantBuffers(Context *apContext);
void CreateDynamicGeometryBuffer(Context *apContext);
void DestroyConstantBuffers(Context *apContext);
void CreateAlphaBlendStateObjects();
void CreateDepthStencilStateObjects();
void CreateRasterStateObjects();
void CreateSamplerStateObjects();
void ReleaseStateObjects();
void InitImagespaceLUT();
void InitOcclusionQueries();
void ShutdownOcclusionQueries();
void InitEventQueries();
void ShutdownEventQueries();
ID3D11Buffer *&GetPerFrameConstantBuffer();
ID3D11Buffer *&GetComputeConstantBuffer();
ID3D11Buffer *&GetInstanceTransformConstantBuffer();
void GetMipSizes(unsigned int *apuiMipSizesA, const TextureHeader &arHeader);
void RegisterD3DTexture(ID3D11Texture2D *apTexture);
void GetChunkSizes(unsigned int *apuiChunkSizesA, const BSTextureStreamer::ChunkDesc *apChunkA, unsigned int auiChunkCount);
Texture *CreateTexture(const TextureHeader &arHeader, bool abStreamed);
Texture *CreateLooseDDSTexture(BSResourceNiBinaryStream *apStream, bool abSRGB, bool aAllowDegrade);
bool CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, Texture **appTexture, bool abSRGB,
                               BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade);
}
extern "C" _NvAPI_Status NvAPI_Initialize();
extern "C" _NvAPI_Status NvAPI_Unload();
namespace NVGodrays { void Shutdown(); }
namespace NVHBAO { extern GFSDK_SSAO_Context_D3D11 *pAOContext; }
namespace {
BSTLocklessQueue::ObjMultiProdCons<unsigned int, 128, 0> FreeRenderTargets;
BSTLocklessQueue::ObjMultiProdCons<unsigned int, 16, 0> FreeDepthStencilTargets;
BSTLocklessQueue::ObjMultiProdCons<unsigned int, 2, 0> FreeCubeMapRenderTargets;
BSTAtomicValue<unsigned int> RenderTargetCount(1);
BSTAtomicValue<unsigned int> DepthStencilTargetCount(1);
BSTAtomicValue<unsigned int> CubeMapRenderTargetCount(0);
BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryPool;
}
namespace BSGraphics {
BSCriticalSection InputLayoutLock;
}

#ifdef BETAVERSION
namespace BSGraphics { void ReadBackBuffer(ID3D11Buffer *, void *, unsigned int); }
#endif

namespace NVHBAO {

SettingT<INIPrefSettingCollection> bEnable("bEnable:NVHBAO", false);
SettingT<INIPrefSettingCollection> fRadius("fRadius:NVHBAO", 0.65f);
SettingT<INIPrefSettingCollection> fBias("fBias:NVHBAO", 0.1f);
SettingT<INIPrefSettingCollection> fPowerExponent("fPowerExponent:NVHBAO", 2.5f);
SettingT<INIPrefSettingCollection> bBlurEnable("bBlurEnable:NVHBAO", true);
SettingT<INIPrefSettingCollection> eBlurRadius("iBlurRadiusEnum:NVHBAO", 1);
SettingT<INIPrefSettingCollection> fBlurSharpness("fBlurSharpness:NVHBAO", 16.0f);
SettingT<INIPrefSettingCollection> bBlurSharpnessProfileEnable("bBlurSharpnessProfileEnable:NVHBAO", false);

SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundSharpnessScale("fBlurSharpnessProfileForegroundSharpnessScale:NVHBAO",
    4.0f);

SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundViewDepth("fBlurSharpnessProfileForegroundViewDepth:NVHBAO", 0.0f);
SettingT<INIPrefSettingCollection> fBlurSharpnessProfileBackgroundViewDepth("fBlurSharpnessProfileBackgroundViewDepth:NVHBAO", 1.0f);
SettingT<INIPrefSettingCollection> fDetailAO("fDetailAO:NVHBAO", 0.65f);
SettingT<INIPrefSettingCollection> fCoarseAO("fCoarseAO:NVHBAO", 1.0f);
SettingT<INIPrefSettingCollection> eDepthClampMode("iDepthClampModeEnum:NVHBAO", 0);
SettingT<INIPrefSettingCollection> bDepthThresholdEnable("bDepthThresholdEnable:NVHBAO", false);
SettingT<INIPrefSettingCollection> fDepthThresholdMaxViewDepth("fDepthThresholdMaxViewDepth:NVHBAO", 500.0f);
SettingT<INIPrefSettingCollection> fDepthThresholdSharpness("fDepthThresholdSharpness:NVHBAO", 100.0f);
SettingT<INIPrefSettingCollection> bBackgroundAOEnable("bBackgroundAOEnable:NVHBAO", true);
SettingT<INIPrefSettingCollection> fBackgroundAOViewDepth("fBackgroundAOViewDepth:NVHBAO", 750.0f);

}  // namespace NVHBAO

namespace BSContainer {

template <>
ForEachResult HashMapDeleter<unsigned __int64, ID3D11InputLayout *>::operator()(const unsigned __int64 &, ID3D11InputLayout *apItem) {
    apItem->Release();
    return Continue;
}

}  // namespace BSContainer

namespace {





template <int Size>
unsigned int AcquireTarget(BSTAtomicValue<unsigned int> &arCount, BSTLocklessQueue::ObjMultiProdCons<unsigned int, Size, 0> &arFreeTarget) {
    unsigned int target;
    unsigned int *freeTarget = arFreeTarget.Consume();
    if (freeTarget) {
        target = *freeTarget;
        arFreeTarget.FreeObject(freeTarget);
    } else {
        target = arCount++;
    }
    return target;
}

template <int Size>
void ReleaseTarget(unsigned int aTarget, BSTLocklessQueue::ObjMultiProdCons<unsigned int, Size, 0> &arFreeTarget) {
    arFreeTarget.AllocAndProduce(aTarget);
}



}  // namespace

namespace BSGraphics {

SettingT<INISettingCollection> bShaderCache("bShaderCache:Display", false);
SettingT<INISettingCollection> strShaderIDPath("strShaderIDNetworkPath:Display", "\\\\bgs\\F4\\xfer");


BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> &GetInputLayoutMap() {
    return pCurContext->InputLayoutMap;
}

ID3D11InputLayout *&GetParticleInputLayout() {
    return pCurContext->pParticleShaderInputLayout;
}

void CheckCurrentThread() {}

ID3D11Buffer *&GetPerFrameConstantBuffer() {
    return pCurContext->PerFrameConstantBuffer;
}

ID3D11Buffer *&GetComputeConstantBuffer() {
    return pCurContext->ComputeConstantBuffer;
}

ID3D11Buffer *&GetInstanceTransformConstantBuffer() {
    return pCurContext->InstanceTransformConstantBuffer;
}

ID3D11Buffer *&GetDynamicVertexBuffer(unsigned int auiIndex) {
    return pCurContext->pDynamicVertexBuffer[auiIndex];
}

unsigned int &GetCurrentDynamicVertexBuffer() {
    return pCurContext->uiCurrentDynamicVertexBuffer;
}

unsigned int &GetCurrentDynamicVertexBufferOffset() {
    return pCurContext->uiCurrentDynamicVertexBufferOffset;
}

ID3D11Buffer *&GetSharedParticleStaticBuffer() {
    return pCurContext->pSharedParticleStaticBuffer;
}

ID3D11Buffer *&GetSharedParticleIndexBuffer() {
    return pCurContext->pSharedParticleIndexBuffer;
}

ID3D11Query *AllocateEventQuery() {
    ID3D11Query *presult = EventQueryPool.Next();
    if (!presult) {
        D3D11_QUERY_DESC queryDesc;
        queryDesc.Query = D3D11_QUERY_EVENT;
        queryDesc.MiscFlags = 0;
        pDevice->CreateQuery(&queryDesc, &presult);
    }
    return presult;
}

void ReleaseEventQuery(ID3D11Query *apQuery) {
    if (!EventQueryPool.TryAdd(apQuery))
        apQuery->Release();
}

void InitEventQueries() {
    for (unsigned int i = 0; i < 128; i++) {
        D3D11_QUERY_DESC queryDesc;
        queryDesc.Query = D3D11_QUERY_EVENT;
        queryDesc.MiscFlags = 0;
        ID3D11Query *pquery = nullptr;
        pDevice->CreateQuery(&queryDesc, &pquery);
        EventQueryPool.Add(pquery);
    }
}

void ShutdownEventQueries() {
    for (ID3D11Query *pquery = EventQueryPool.Next(); pquery; pquery = EventQueryPool.Next())
        pquery->Release();
}

unsigned int GetFormatBPP(Format aeFormat) {
    unsigned int uiresult = 0;
    switch (aeFormat) {
    case FORMAT_R32G32B32A32_TYPELESS:
    case FORMAT_R32G32B32A32_FLOAT:
    case FORMAT_R32G32B32A32_UINT:
    case FORMAT_R32G32B32A32_SINT:
        uiresult = 128;
        break;
    case FORMAT_R32G32B32_TYPELESS:
    case FORMAT_R32G32B32_FLOAT:
    case FORMAT_R32G32B32_UINT:
    case FORMAT_R32G32B32_SINT:
        uiresult = 96;
        break;
    case FORMAT_R16G16B16A16_TYPELESS:
    case FORMAT_R16G16B16A16_FLOAT:
    case FORMAT_R16G16B16A16_UNORM:
    case FORMAT_R16G16B16A16_UINT:
    case FORMAT_R16G16B16A16_SNORM:
    case FORMAT_R16G16B16A16_SINT:
    case FORMAT_R32G32_TYPELESS:
    case FORMAT_R32G32_FLOAT:
    case FORMAT_R32G32_UINT:
    case FORMAT_R32G32_SINT:
    case FORMAT_R32G8X24_TYPELESS:
    case FORMAT_D32_FLOAT_S8X24_UINT:
    case FORMAT_R32_FLOAT_X8X24_TYPELESS:
    case FORMAT_X32_TYPELESS_G8X24_UINT:
        uiresult = 64;
        break;
    case FORMAT_R10G10B10A2_TYPELESS:
    case FORMAT_R10G10B10A2_UNORM:
    case FORMAT_R10G10B10A2_UINT:
    case FORMAT_R11G11B10_FLOAT:
    case FORMAT_R8G8B8A8_TYPELESS:
    case FORMAT_R8G8B8A8_UNORM:
    case FORMAT_R8G8B8A8_UNORM_SRGB:
    case FORMAT_R8G8B8A8_UINT:
    case FORMAT_R8G8B8A8_SNORM:
    case FORMAT_R8G8B8A8_SINT:
    case FORMAT_R16G16_TYPELESS:
    case FORMAT_R16G16_FLOAT:
    case FORMAT_R16G16_UNORM:
    case FORMAT_R16G16_UINT:
    case FORMAT_R16G16_SNORM:
    case FORMAT_R16G16_SINT:
    case FORMAT_R32_TYPELESS:
    case FORMAT_D32_FLOAT:
    case FORMAT_R32_FLOAT:
    case FORMAT_R32_UINT:
    case FORMAT_R32_SINT:
    case FORMAT_R24G8_TYPELESS:
    case FORMAT_D24_UNORM_S8_UINT:
        uiresult = 32;
        break;
    case FORMAT_R8G8_TYPELESS:
    case FORMAT_R8G8_UNORM:
    case FORMAT_R8G8_UINT:
    case FORMAT_R8G8_SNORM:
    case FORMAT_R8G8_SINT:
    case FORMAT_R16_TYPELESS:
    case FORMAT_R16_FLOAT:
    case FORMAT_D16_UNORM:
    case FORMAT_R16_UNORM:
    case FORMAT_R16_UINT:
    case FORMAT_R16_SNORM:
    case FORMAT_R16_SINT:
        uiresult = 16;
        break;
    case FORMAT_R8_TYPELESS:
    case FORMAT_R8_UNORM:
    case FORMAT_R8_UINT:
    case FORMAT_R8_SNORM:
    case FORMAT_R8_SINT:
    case FORMAT_A8_UNORM:
        uiresult = 8;
        break;
    }
    return uiresult;
}

void *AllocateUCodeBuffer(unsigned int auiSize) {
    static unsigned int uiOffset = 0;
    void *pret;
    if (uiOffset + auiSize < 0x408800) {
        pret = pUCodeBuffer + uiOffset;
    } else {
#ifdef BETAVERSION
        const unsigned int runningTotalC = uiOffset + auiSize - 0x408800;
        BSCoreMessage::DebugString("Out of UCode space (running total: %lu, # of 1024 blocks = %.2f)", runningTotalC,
                                   static_cast<float>(runningTotalC) / 1024.0f);
#endif
        pret = ourMalloc(auiSize);
    }
    uiOffset += auiSize;
    return pret;
}

void SetDirtyRenderTargets() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.IsDirty(DIRTY_RENDER_TARGET)) {
        unsigned int inumViews;
        ID3D11RenderTargetView *prt[8];
        if (rshadowState.iCubeMapRenderTarget != -1) {
            inumViews = 1;
            prt[0] = pData->pCubeMapRenderTargetsA[rshadowState.iCubeMapRenderTarget].pRTView[rshadowState.iCubeMapRenderTargetView];
            if (rshadowState.eSetCubeMapRenderTargetMode == SRTM_CLEAR) {
                pContext->ClearRenderTargetView(prt[0], rshadowState.ClearColor);
                rshadowState.eSetCubeMapRenderTargetMode = SRTM_NO_CLEAR;
            }
        } else {
            for (inumViews = 0; inumViews < 8 && rshadowState.iRenderTargets[inumViews] != -1; ++inumViews) {
                prt[inumViews] = pData->pRenderTargetsA[rshadowState.iRenderTargets[inumViews]].pRTView;
                if (rshadowState.eSetRenderTargetMode[inumViews] == SRTM_CLEAR) {
                    pContext->ClearRenderTargetView(prt[inumViews], rshadowState.ClearColor);
                    rshadowState.eSetRenderTargetMode[inumViews] = SRTM_NO_CLEAR;
                }
            }
        }

        if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR || rshadowState.eSetDepthStencilMode == SRTM_INIT) {
            rshadowState.bReadOnlyDepth = false;
            rshadowState.bReadOnlyStencil = false;
        } else if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH) {
            rshadowState.bReadOnlyDepth = false;
        } else if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL) {
            rshadowState.bReadOnlyStencil = false;
        }

        ID3D11DepthStencilView **pds;
        if (rshadowState.bReadOnlyDepth && rshadowState.bReadOnlyStencil)
            pds = pData->pDepthStencilTargetsA[rshadowState.iDepthStencil].pDSViewReadOnlyDepthStencil;
        else if (rshadowState.bReadOnlyDepth)
            pds = pData->pDepthStencilTargetsA[rshadowState.iDepthStencil].pDSViewReadOnlyDepth;
        else if (rshadowState.bReadOnlyStencil)
            pds = pData->pDepthStencilTargetsA[rshadowState.iDepthStencil].pDSViewReadOnlyStencil;
        else
            pds = pData->pDepthStencilTargetsA[rshadowState.iDepthStencil].pDSView;

        const int islice = rshadowState.iDepthStencilSlice;
        if (pds[islice]) {
            if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR || rshadowState.eSetDepthStencilMode == SRTM_INIT) {
                pContext->ClearDepthStencilView(pds[islice], D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
                rshadowState.eSetDepthStencilMode = SRTM_NO_CLEAR;
            } else if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL) {
                pContext->ClearDepthStencilView(pds[islice], D3D11_CLEAR_STENCIL, 1.0f, 0);
                rshadowState.eSetDepthStencilMode = SRTM_NO_CLEAR;
            } else if (rshadowState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH) {
                pContext->ClearDepthStencilView(pds[islice], D3D11_CLEAR_DEPTH, 1.0f, 0);
                rshadowState.eSetDepthStencilMode = SRTM_NO_CLEAR;
            }
        }

        if (inumViews) {
            pContext->OMSetRenderTargets(inumViews, prt, pds[islice]);
        } else {
            ID3D11RenderTargetView *pnullView = nullptr;
            pContext->OMSetRenderTargets(1, &pnullView, pds[islice]);
        }

        if (Renderer::QContextRollOptimEnabled()) {
            RendererShadowState &rlastDrawCallShadowState = GetLastDrawCallRendererShadowState();
            rlastDrawCallShadowState.bReadOnlyDepth = rshadowState.bReadOnlyDepth;
            BSmemcpy(rlastDrawCallShadowState.iRenderTargets, sizeof(rlastDrawCallShadowState.iRenderTargets), rshadowState.iRenderTargets,
                     sizeof(rshadowState.iRenderTargets));
            rlastDrawCallShadowState.iDepthStencil = rshadowState.iDepthStencil;
            rlastDrawCallShadowState.iDepthStencilSlice = rshadowState.iDepthStencilSlice;
            rlastDrawCallShadowState.iCubeMapRenderTarget = rshadowState.iCubeMapRenderTarget;
            rlastDrawCallShadowState.iCubeMapRenderTargetView = rshadowState.iCubeMapRenderTargetView;
            BSmemcpy(rlastDrawCallShadowState.eSetRenderTargetMode, sizeof(rlastDrawCallShadowState.eSetRenderTargetMode),
                     rshadowState.eSetRenderTargetMode, sizeof(rshadowState.eSetRenderTargetMode));
            rlastDrawCallShadowState.eSetDepthStencilMode = rshadowState.eSetDepthStencilMode;
            rlastDrawCallShadowState.eSetCubeMapRenderTargetMode = rshadowState.eSetCubeMapRenderTargetMode;
        }
    }
}

Renderer::Renderer() : bSkipNextPresent(false) {
    pData = &Data;
    Data.pShadowState = &GetRendererShadowState();
    for (unsigned int ui = 0; ui < 4; ui++) {
        Data.pDepthStencilTargetsA[0].pDSView[ui] = nullptr;
        Data.pDepthStencilTargetsA[0].pDSViewReadOnlyDepth[ui] = nullptr;
        Data.pDepthStencilTargetsA[0].pDSViewReadOnlyStencil[ui] = nullptr;
        Data.pDepthStencilTargetsA[0].pDSViewReadOnlyDepthStencil[ui] = nullptr;
    }
    Data.pDepthStencilTargetsA[0].pSRViewDepth = nullptr;
    Data.pDepthStencilTargetsA[0].pSRViewStencil = nullptr;
    Data.pDepthStencilTargetsA[0].pTexture = nullptr;
}

void CreateSwapChainRenderTarget(unsigned int auiIndex) {
    ID3D11Texture2D *pbackBuffer;
    pData->RenderWindowA[auiIndex].pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void **>(&pbackBuffer));
    pDevice->CreateRenderTargetView(pbackBuffer, nullptr, &pData->RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView);
    pDevice->CreateShaderResourceView(pbackBuffer, nullptr, &pData->RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView);
    pDevice->CreateUnorderedAccessView(pbackBuffer, nullptr, &pData->RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView);

    D3D11_TEXTURE2D_DESC desc;
    pbackBuffer->GetDesc(&desc);

    if (auiIndex < 2) {
        gState.uiBackBufferWidth = desc.Width;
        gState.uiBackBufferHeight = desc.Height;
        gState.uiScreenWidth = desc.Width;
        gState.uiScreenHeight = desc.Height;
    } else {
        gState.uiBackBufferWidth = BSMAX(desc.Width, gState.uiBackBufferWidth);
        gState.uiBackBufferHeight = BSMAX(desc.Height, gState.uiBackBufferHeight);
    }

    RenderTargetProperties props;
    props.uiHeight = desc.Height;
    props.uiWidth = desc.Width;
    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = FORMAT_R8G8B8A8_UNORM;
    props.uiMultiSample = 0;
    gRenderTargetManager.SetFrameBufferProperties(props);

    pData->RenderWindowA[auiIndex].SwapChainRenderTarget.pCopyTexture = nullptr;
    pbackBuffer->Release();
}

void InitData(const RendererInitOSData &aOSData, const ApplicationWindowProperties &aFBData) {
    gState.uiBackBufferWidth = aFBData.uiWidth;
    gState.uiBackBufferHeight = aFBData.uiHeight;
    gState.uiScreenWidth = aFBData.uiWidth;
    gState.uiScreenHeight = aFBData.uiHeight;
    pData->bAppFullScreen = aFBData.bFullScreen;
    pData->bBorderlessWindow = aFBData.bBorderlessWindow;
    pData->bVSync = aFBData.bVSync;
    pData->RenderWindowA[0].iWindowX = aFBData.iX;
    pData->RenderWindowA[0].iWindowY = aFBData.iY;
    pData->uiAdapter = aOSData.uiAdapter;
    pData->DesiredRefreshRate.Numerator = aFBData.uiRefreshRate;
    pData->DesiredRefreshRate.Denominator = 1;
}

void InitWindows(const RendererInitOSData &aOSData) {
    pData->hInstance = aOSData.hInstance;
    pData->pClassName = aOSData.pClassName;

    WNDCLASSA wndClass;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;
    wndClass.lpfnWndProc = aOSData.pWndProc;
    wndClass.cbClsExtra = 0;
    wndClass.cbWndExtra = 0;
    wndClass.hInstance = aOSData.hInstance;
    wndClass.hIcon = aOSData.hIcon;
    wndClass.hCursor = nullptr;
    wndClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wndClass.lpszMenuName = nullptr;
    wndClass.lpszClassName = aOSData.pClassName;
    BSRegisterClass(&wndClass);

    int iWindowWidth = gState.uiScreenWidth;
    int iWindowHeight = gState.uiScreenHeight;
    if (bMaximizeWindow.Bool()) {
        iWindowWidth = GetSystemMetrics(SM_CXSCREEN);
        iWindowHeight = GetSystemMetrics(SM_CYSCREEN);
    }

    DWORD dwstyle;
    if (pData->bFullScreen)
        dwstyle = WS_POPUP;
    else if (pData->bBorderlessWindow)
        dwstyle = WS_POPUP;
    else
        dwstyle = WS_CAPTION;

    RECT rc;
    SetRect(&rc, 0, 0, iWindowWidth, iWindowHeight);
    AdjustWindowRect(&rc, dwstyle, FALSE);
    pData->RenderWindowA[0].uiWindowWidth = rc.right - rc.left;
    pData->RenderWindowA[0].uiWindowHeight = rc.bottom - rc.top;

    if (aOSData.hWnd) {
        pData->RenderWindowA[0].hWnd = aOSData.hWnd;
    } else {
        pData->RenderWindowA[0].hWnd =
            BSCreateWindow(aOSData.pClassName, aOSData.pClassName, dwstyle, pData->RenderWindowA[0].iWindowX, pData->RenderWindowA[0].iWindowY,
                           pData->RenderWindowA[0].uiWindowWidth, pData->RenderWindowA[0].uiWindowHeight, nullptr, nullptr, aOSData.hInstance, nullptr);
    }

    ShowWindow(pData->RenderWindowA[0].hWnd, SW_SHOW);
    SetForegroundWindow(pData->RenderWindowA[0].hWnd);
    SetFocus(pData->RenderWindowA[0].hWnd);
    if (bTopMostWindow.Bool())
        SetWindowPos(pData->RenderWindowA[0].hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE);
}

void CreateConstantBuffers(Context *apContext) {
    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    // A buffer for each number of registers that a shader may use.
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ShaderConstantBuffer); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->ShaderConstantBuffer[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferTechnique); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->VertexShaderConstantBufferTechnique[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferMaterial); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->VertexShaderConstantBufferMaterial[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferGeometry); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->VertexShaderConstantBufferGeometry[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferTechnique); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->HullShaderConstantBufferTechnique[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferMaterial); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->HullShaderConstantBufferMaterial[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferGeometry); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->HullShaderConstantBufferGeometry[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferTechnique); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->DomainShaderConstantBufferTechnique[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferMaterial); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->DomainShaderConstantBufferMaterial[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferGeometry); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->DomainShaderConstantBufferGeometry[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferTechnique); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->PixelShaderConstantBufferTechnique[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferMaterial); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->PixelShaderConstantBufferMaterial[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferGeometry); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->PixelShaderConstantBufferGeometry[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferTechnique); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->ComputeShaderConstantBufferTechnique[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferMaterial); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->ComputeShaderConstantBufferMaterial[i]);
    }
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferGeometry); i++) {
        desc.ByteWidth = i * 16;
        pDevice->CreateBuffer(&desc, nullptr, &apContext->ComputeShaderConstantBufferGeometry[i]);
    }

    desc.ByteWidth = 752;
    pDevice->CreateBuffer(&desc, nullptr, &apContext->PerFrameConstantBuffer);
    desc.ByteWidth = 576;
    pDevice->CreateBuffer(&desc, nullptr, &apContext->ComputeConstantBuffer);
    desc.ByteWidth = 65520;
    pDevice->CreateBuffer(&desc, nullptr, &apContext->InstanceTransformConstantBuffer);
}

void CreateDynamicGeometryBuffer(Context *apContext) {
    D3D11_BUFFER_DESC vbdesc;
    vbdesc.ByteWidth = 1024 * 1024;
    vbdesc.Usage = D3D11_USAGE_DYNAMIC;
    vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    vbdesc.MiscFlags = 0;
    vbdesc.StructureByteStride = 0;
    for (unsigned int i = 0; i < ARRAYSIZE(apContext->pDynamicVertexBuffer); i++) {
        pDevice->CreateBuffer(&vbdesc, nullptr, &apContext->pDynamicVertexBuffer[i]);
        D3D11_QUERY_DESC queryDesc;
        queryDesc.Query = D3D11_QUERY_EVENT;
        queryDesc.MiscFlags = 0;
        pDevice->CreateQuery(&queryDesc, &apContext->pDynamicVertexBufferAvailQuery[i]);
        apContext->bDynamicVertexBufferAvail[i] = TRUE;
    }

    // Two triangles for each particle.
    const unsigned int uimaxParticles = 1024;
    MemoryManager::AutoScrapBuffer indexBuffer(uimaxParticles * 6 * sizeof(unsigned short), 8);
    unsigned short *pindices = static_cast<unsigned short *>(indexBuffer.QPtr());
    unsigned short usindex = 0;
    for (unsigned int i = 0; i < uimaxParticles; i++) {
        *pindices++ = usindex++;
        *pindices++ = usindex++;
        *pindices++ = usindex;
        usindex -= 2;
        *pindices++ = usindex;
        usindex += 2;
        *pindices++ = usindex++;
        *pindices++ = usindex++;
    }

    D3D11_BUFFER_DESC ibdesc;
    ibdesc.ByteWidth = uimaxParticles * 6 * sizeof(unsigned short);
    ibdesc.Usage = D3D11_USAGE_DEFAULT;
    ibdesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    ibdesc.CPUAccessFlags = 0;
    ibdesc.MiscFlags = 0;
    ibdesc.StructureByteStride = 0;
    D3D11_SUBRESOURCE_DATA ibdata;
    ibdata.pSysMem = indexBuffer.QPtr();
    pDevice->CreateBuffer(&ibdesc, &ibdata, &apContext->pSharedParticleIndexBuffer);

    MemoryManager::AutoScrapBuffer texcoordBuffer(uimaxParticles * 8 * sizeof(unsigned short), 8);
    unsigned short *ptexcoords = static_cast<unsigned short *>(texcoordBuffer.QPtr());
    unsigned short uszero = DirectX::PackedVector::XMConvertFloatToHalf(0.0f);
    unsigned short usone = DirectX::PackedVector::XMConvertFloatToHalf(1.0f);
    for (unsigned int i = 0; i < uimaxParticles; i++) {
        *ptexcoords++ = uszero;
        *ptexcoords++ = usone;
        *ptexcoords++ = usone;
        *ptexcoords++ = usone;
        *ptexcoords++ = usone;
        *ptexcoords++ = uszero;
        *ptexcoords++ = uszero;
        *ptexcoords++ = uszero;
    }

    vbdesc.ByteWidth = uimaxParticles * 8 * sizeof(unsigned short);
    vbdesc.Usage = D3D11_USAGE_DEFAULT;
    vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbdesc.CPUAccessFlags = 0;
    vbdesc.MiscFlags = 0;
    vbdesc.StructureByteStride = 0;
    D3D11_SUBRESOURCE_DATA vbdata;
    vbdata.pSysMem = texcoordBuffer.QPtr();
    pDevice->CreateBuffer(&vbdesc, &vbdata, &apContext->pSharedParticleStaticBuffer);
}

void DestroyConstantBuffers(Context *apContext) {
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ShaderConstantBuffer); i++)
        apContext->ShaderConstantBuffer[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferTechnique); i++)
        apContext->VertexShaderConstantBufferTechnique[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferMaterial); i++)
        apContext->VertexShaderConstantBufferMaterial[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->VertexShaderConstantBufferGeometry); i++)
        apContext->VertexShaderConstantBufferGeometry[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferTechnique); i++)
        apContext->HullShaderConstantBufferTechnique[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferMaterial); i++)
        apContext->HullShaderConstantBufferMaterial[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->HullShaderConstantBufferGeometry); i++)
        apContext->HullShaderConstantBufferGeometry[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferTechnique); i++)
        apContext->DomainShaderConstantBufferTechnique[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferMaterial); i++)
        apContext->DomainShaderConstantBufferMaterial[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->DomainShaderConstantBufferGeometry); i++)
        apContext->DomainShaderConstantBufferGeometry[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferTechnique); i++)
        apContext->PixelShaderConstantBufferTechnique[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferMaterial); i++)
        apContext->PixelShaderConstantBufferMaterial[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->PixelShaderConstantBufferGeometry); i++)
        apContext->PixelShaderConstantBufferGeometry[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferTechnique); i++)
        apContext->ComputeShaderConstantBufferTechnique[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferMaterial); i++)
        apContext->ComputeShaderConstantBufferMaterial[i]->Release();
    for (unsigned int i = 1; i < ARRAYSIZE(apContext->ComputeShaderConstantBufferGeometry); i++)
        apContext->ComputeShaderConstantBufferGeometry[i]->Release();
    apContext->PerFrameConstantBuffer->Release();
    apContext->ComputeConstantBuffer->Release();
    apContext->InstanceTransformConstantBuffer->Release();
}

void InitD3D(const RendererInitOSData &aOSData) {
    memset(pData->pDepthStencilTargetsA, 0, sizeof(pData->pDepthStencilTargetsA));
    CreateD3DAndSwapChain();
    if (aOSData.bCreateSwapChainRenderTarget) {
        CreateSwapChainRenderTarget(0);
        pData->pRenderTargetsA[0].pRTView = pData->RenderWindowA[0].SwapChainRenderTarget.pRTView;
        pData->pRenderTargetsA[0].pSRView = pData->RenderWindowA[0].SwapChainRenderTarget.pSRView;
        pData->pRenderTargetsA[0].pUAView = pData->RenderWindowA[0].SwapChainRenderTarget.pUAView;
    }
    gRenderTargetManager.RecreateRenderTargets();
    CreateAlphaBlendStateObjects();
    CreateDepthStencilStateObjects();
    CreateRasterStateObjects();
    CreateSamplerStateObjects();
    pDefaultContext = gRenderer.CreateContext(false, false, false, 0, false);
    pCurContext = pDefaultContext;
}

void Renderer::Init(const RendererInitOSData &aOSData, const ApplicationWindowProperties &aFBData, RendererInitReturn &aOut) {
    AutoMemContext tempMemContext25(MC_RENDER_SYSTEM, true, "Win32\\BSGraphicsRenderer.cpp", 2173);
    pUCodeBuffer = new char[0x408800];
    InitData(aOSData, aFBData);
    InitWindows(aOSData);
    InitD3D(aOSData);
    InitOcclusionQueries();
    InitEventQueries();
    TriShapeCache.Init(0x3000);
    DynamicTriShapeCache.Init(0x400);
    LineShapeCache.Init(0);
    DynamicLineShapeCache.Init(0);
    TriShapeDataAccessCache.Init(0x400);

    AlphaBlendStateSetMode(ALPHA_BLEND_MODE_DISABLED);
    AlphaBlendStateSetAlphaToCoverage(ALPHA_BLEND_ALPHA_TO_COVERAGE_DISABLED);
    AlphaBlendStateSetWriteMode(ALPHA_BLEND_WRITE_MODE_RGB);
    DepthStencilStateSetDepthMode(DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE);
    DepthStencilStateSetStencilMode(DEPTH_STENCIL_STENCIL_MODE_DISABLED, 0xFF);
    RasterStateSetFillMode(RASTER_STATE_FILL_MODE_SOLID);
    RasterStateSetCullMode(RASTER_STATE_CULL_MODE_BACK);
    RasterStateSetDepthBias(RASTER_STATE_DEPTHBIAS_MODE_NONE);
    RasterStateSetScissorMode(RASTER_STATE_SCISSOR_MODE_DISABLED);
    for (unsigned int ui = 0; ui < 16; ui++) {
        SetTextureMode(ui, TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T, TEXTURE_FILTER_MODE_ANISO);
        SetTexture(ui, nullptr);
    }

    Data.D3DResourceCreator = new BSD3DResourceCreator;
    Data.bInitialized = true;
    aOut.hwnd = Data.RenderWindowA[0].hWnd;
    if (bShaderCache.Bool())
        BSCreateDirectory("Data/ShaderCache", nullptr);
    InitImagespaceLUT();
}

unsigned int Renderer::CreateSwapChain(RendererSwapChainData &aSCData, bool bCreateSwapChainRenderTarget) {
    IDXGIDevice *pdxgiDevice;
    pDevice->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void **>(&pdxgiDevice));
    IDXGIAdapter *pdxgiAdapter;
    pdxgiDevice->GetParent(__uuidof(IDXGIAdapter), reinterpret_cast<void **>(&pdxgiAdapter));
    IDXGIFactory *pdxgiFactory;
    pdxgiAdapter->GetParent(__uuidof(IDXGIFactory), reinterpret_cast<void **>(&pdxgiFactory));

    DXGI_SWAP_CHAIN_DESC swapChainDesc;
    ourMemset(&swapChainDesc, 0, sizeof(swapChainDesc));
    swapChainDesc.OutputWindow = aSCData.hWnd ? aSCData.hWnd : Data.RenderWindowA[0].hWnd;
    RECT rect;
    GetClientRect(swapChainDesc.OutputWindow, &rect);
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Width = rect.right;
    swapChainDesc.BufferDesc.Height = rect.bottom;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate = Data.ActualRefreshRate;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_SHADER_INPUT | DXGI_USAGE_UNORDERED_ACCESS;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.Windowed = !Data.bAppFullScreen;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_SEQUENTIAL;
    swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    unsigned int i;
    for (i = 0; i < ARRAYSIZE(Data.RenderWindowA); i++) {
        if (!Data.RenderWindowA[i].pSwapChain) {
            HRESULT hr = pdxgiFactory->CreateSwapChain(pDevice, &swapChainDesc, &Data.RenderWindowA[i].pSwapChain);
            if (SUCCEEDED(hr)) {
                Data.RenderWindowA[i].hWnd = aSCData.hWnd;
                GetWindowRect(aSCData.hWnd, &rect);
                Data.RenderWindowA[i].uiWindowWidth = rect.right - rect.left;
                Data.RenderWindowA[i].uiWindowHeight = rect.bottom - rect.top;
                break;
            }
            Data.RenderWindowA[i].pSwapChain = nullptr;
        }
    }

    if (bCreateSwapChainRenderTarget) {
        pCurrentRenderWindow = &Data.RenderWindowA[i];
        CreateSwapChainRenderTarget(i);
    }

    pdxgiFactory->MakeWindowAssociation(Data.RenderWindowA[i].hWnd, DXGI_MWA_NO_WINDOW_CHANGES | DXGI_MWA_NO_ALT_ENTER);
    pdxgiAdapter->Release();
    pdxgiFactory->Release();
    return i;
}

void Renderer::ClearResources() {}

void Renderer::Shutdown() {
    TriShapeCache.Shutdown();
    DynamicTriShapeCache.Shutdown();
    LineShapeCache.Shutdown();
    DynamicLineShapeCache.Shutdown();
    TriShapeDataAccessCache.Shutdown();

    pContext->ClearState();
    pContext->Flush();

    ShutdownOcclusionQueries();
    ShutdownEventQueries();
    ReleaseStateObjects();

    if (Data.pRenderTargetsA[0].pRTView) {
        Data.pRenderTargetsA[0].pRTView->Release();
        if (Data.pRenderTargetsA[0].pSRView)
            Data.pRenderTargetsA[0].pSRView->Release();
        if (Data.pRenderTargetsA[0].pUAView)
            Data.pRenderTargetsA[0].pUAView->Release();
        if (Data.pRenderTargetsA[0].pTexture)
            Data.pRenderTargetsA[0].pTexture->Release();
        Data.pRenderTargetsA[0].pRTView = nullptr;
        Data.pRenderTargetsA[0].pSRView = nullptr;
        Data.pRenderTargetsA[0].pTexture = nullptr;
        if (Data.pRenderTargetsA[0].pCopyTexture) {
            Data.pRenderTargetsA[0].pCopyTexture->Release();
            if (Data.pRenderTargetsA[0].pCopySRView)
                Data.pRenderTargetsA[0].pCopySRView->Release();
            Data.pRenderTargetsA[0].pCopyTexture = nullptr;
            Data.pRenderTargetsA[0].pCopySRView = nullptr;
        }
    }
    gRenderTargetManager.DestroyRenderTargets();

    pContext->ClearState();
    pContext->Flush();
    DestroyContext(pDefaultContext);

    if (pData->bNVAPIEnabled)
        NvAPI_Unload();
    NVGodrays::Shutdown();
    if (NVHBAO::pAOContext)
        NVHBAO::pAOContext->Release();

    delete Data.D3DResourceCreator;
    Data.D3DResourceCreator = nullptr;
    Data.pContext->Release();

    for (unsigned int i = 0; i < ARRAYSIZE(Data.RenderWindowA); i++) {
        if (Data.RenderWindowA[i].pSwapChain) {
            Data.RenderWindowA[i].pSwapChain->SetFullscreenState(FALSE, nullptr);
            Data.RenderWindowA[i].pSwapChain->Release();
            Data.RenderWindowA[i].pSwapChain = nullptr;
            DestroyWindow(Data.RenderWindowA[i].hWnd);
        }
    }

    Data.pDevice->Release();
    BSUnregisterClass(Data.pClassName, Data.hInstance);
    MemoryManager::Instance().Deallocate(pUCodeBuffer);

    if (pPendingStructuredBuffer) {
        pPendingStructuredBuffer->Clear(true);
        delete pPendingStructuredBuffer;
        pPendingStructuredBuffer = nullptr;
    }
    if (pPendingStructuredBufferSwap) {
        pPendingStructuredBufferSwap->Clear(true);
        delete pPendingStructuredBufferSwap;
        pPendingStructuredBufferSwap = nullptr;
    }
}

int Renderer::QWindow(RendererInitWindowData &aWindowData) {
    for (unsigned int i = 0; i < ARRAYSIZE(Data.RenderWindowA); i++) {
        if (Data.RenderWindowA[i].pSwapChain && Data.RenderWindowA[i].hWnd == aWindowData.hWnd)
            return i;
    }
    return -1;
}

void Renderer::SetWindowPosition(unsigned int auiIndex, int aiX, int aiY) {
    Data.RenderWindowA[auiIndex].iWindowX = aiX;
    Data.RenderWindowA[auiIndex].iWindowY = aiY;
}

void Renderer::ResizeWindow(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless) {
    WindowSizeChanged(auiIndex);
    Data.RenderWindowA[auiIndex].uiWindowHeight = auiHeight;
    Data.RenderWindowA[auiIndex].uiWindowWidth = auiWidth;
    Data.bAppFullScreen = abFullscreen;
    Data.bBorderlessWindow = abBorderless;
    ResetWindow(auiIndex);
}

void Renderer::ResizeWindow0(unsigned int auiWidth, unsigned int auiHeight) {
    if (!Data.bAppFullScreen && (auiWidth != Data.RenderWindowA[0].uiWindowWidth || auiHeight != Data.RenderWindowA[0].uiWindowHeight)) {
        Data.bRequestWindowSizeChange = true;
        Data.uiNewWidth = auiWidth;
        Data.uiNewHeight = auiHeight;
    }
}

void Renderer::SetWindowActiveState(bool abActive) {
    if (Data.bAppFullScreen && Data.RenderWindowA[0].pSwapChain && !abActive) {
        Data.RenderWindowA[0].pSwapChain->SetFullscreenState(FALSE, nullptr);
        ShowWindow(Data.RenderWindowA[0].hWnd, SW_FORCEMINIMIZE);
    }
}

void Renderer::KillWindow(unsigned int auiIndex) {
    if (!Data.RenderWindowA[auiIndex].pSwapChain)
        return;

    pContext->OMSetRenderTargets(0, nullptr, nullptr);

    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView->Release();
    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView->Release();
    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView->Release();
    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView = nullptr;
    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView = nullptr;
    Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView = nullptr;

    Data.pRenderTargetsA[0].pRTView = nullptr;
    Data.pRenderTargetsA[0].pSRView = nullptr;
    Data.pRenderTargetsA[0].pUAView = nullptr;

    for (unsigned int it = 0; it < 16; it++) {
        SetTextureMode(it, TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T, TEXTURE_FILTER_MODE_ANISO);
        SetTexture(it, nullptr);
    }
    Flush();

    if (auiIndex == 0) {
        if (Data.pRenderTargetsA[0].pRTView) {
            Data.pRenderTargetsA[0].pRTView->Release();
            if (Data.pRenderTargetsA[0].pSRView)
                Data.pRenderTargetsA[0].pSRView->Release();
            if (Data.pRenderTargetsA[0].pTexture)
                Data.pRenderTargetsA[0].pTexture->Release();
            Data.pRenderTargetsA[0].pRTView = nullptr;
            Data.pRenderTargetsA[0].pSRView = nullptr;
            Data.pRenderTargetsA[0].pTexture = nullptr;
            if (Data.pRenderTargetsA[0].pCopyTexture) {
                Data.pRenderTargetsA[0].pCopyTexture->Release();
                if (Data.pRenderTargetsA[0].pCopySRView)
                    Data.pRenderTargetsA[0].pCopySRView->Release();
                Data.pRenderTargetsA[0].pCopyTexture = nullptr;
                Data.pRenderTargetsA[0].pCopySRView = nullptr;
            }
        }
        gRenderTargetManager.DestroyRenderTargets();
    }

    Data.RenderWindowA[auiIndex].pSwapChain->Release();
    Data.RenderWindowA[auiIndex].pSwapChain = nullptr;
    DestroyWindow(Data.RenderWindowA[auiIndex].hWnd);
}

void Renderer::WindowSizeChanged(unsigned int auiIndex) {
    if (!Data.RenderWindowA[auiIndex].pSwapChain)
        return;

    RECT rect;
    GetWindowRect(Data.RenderWindowA[auiIndex].hWnd, &rect);
    long uiwindowWidth = rect.right - rect.left;
    long uiwindowHeight = rect.bottom - rect.top;
    BOOL bfullscreen;
    Data.RenderWindowA[auiIndex].pSwapChain->GetFullscreenState(&bfullscreen, nullptr);

    if (uiwindowHeight > 0 && (bfullscreen != Data.bFullScreen || uiwindowWidth != Data.RenderWindowA[auiIndex].uiWindowWidth ||
                               uiwindowHeight != Data.RenderWindowA[auiIndex].uiWindowHeight)) {
        pContext->ClearState();
        pContext->Flush();
        RendererShadowState &rshadowState = GetRendererShadowState();
        rshadowState.Invalidate();
        GetLastDrawCallRendererShadowState().Invalidate();

        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView->Release();
        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView->Release();
        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView->Release();
        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView = nullptr;
        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView = nullptr;
        Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView = nullptr;
        Data.pRenderTargetsA[0].pRTView = nullptr;
        Data.pRenderTargetsA[0].pSRView = nullptr;
        Data.pRenderTargetsA[0].pUAView = nullptr;
        gRenderTargetManager.DestroyRenderTargets();
        pContext->Flush();

        Data.RenderWindowA[auiIndex].pSwapChain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH);
        CreateSwapChainRenderTarget(auiIndex);
        gRenderTargetManager.RecreateRenderTargets();

        Data.pRenderTargetsA[0].pRTView = Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pRTView;
        Data.pRenderTargetsA[0].pSRView = Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pSRView;
        Data.pRenderTargetsA[0].pUAView = Data.RenderWindowA[auiIndex].SwapChainRenderTarget.pUAView;
        UpdateViewPort(rshadowState, 0, 0, false);
        rshadowState.Invalidate();
        GetLastDrawCallRendererShadowState().Invalidate();

        Data.bFullScreen = bfullscreen;
        Data.RenderWindowA[auiIndex].uiWindowWidth = uiwindowWidth;
        Data.RenderWindowA[auiIndex].uiWindowHeight = uiwindowHeight;
    }
}

void Renderer::ResetWindow(unsigned int auiIndex) {
    if (!Data.RenderWindowA[auiIndex].pSwapChain)
        return;

    RECT rect;
    GetClientRect(Data.RenderWindowA[auiIndex].hWnd, &rect);

    DXGI_MODE_DESC desc;
    BSmemset(&desc, 0, sizeof(desc));
    desc.Width = rect.right - rect.left;
    desc.Height = rect.bottom - rect.top;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Scaling = pData->ScaleMode;
    desc.ScanlineOrdering = pData->ScanlineMode;

    bool doResize = false;
    DXGI_SWAP_CHAIN_DESC curdesc;
    Data.RenderWindowA[auiIndex].pSwapChain->GetDesc(&curdesc);
    if (desc.Width != curdesc.BufferDesc.Width || desc.Height != curdesc.BufferDesc.Height)
        doResize = true;

    BOOL isFullScreen = FALSE;
    Data.RenderWindowA[0].pSwapChain->GetFullscreenState(&isFullScreen, nullptr);
    HWND curActive = GetForegroundWindow();
    if (Data.bAppFullScreen && !isFullScreen && curActive == Data.RenderWindowA[0].hWnd) {
        Data.RenderWindowA[auiIndex].pSwapChain->SetFullscreenState(TRUE, nullptr);
        doResize = true;
    }
    if (doResize)
        Data.RenderWindowA[auiIndex].pSwapChain->ResizeTarget(&desc);

    if (!IsIconic(Data.RenderWindowA[auiIndex].hWnd))
        ShowWindow(Data.RenderWindowA[auiIndex].hWnd, SW_SHOWNORMAL);
    if (!Data.bAppFullScreen)
        SetWindowPos(Data.RenderWindowA[auiIndex].hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
}

void Renderer::UpdateViewPort(RendererShadowState &arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget) {
    float fwidth;
    float fheight;
    float fwidthratio = 1.0f;
    float fheightratio = 1.0f;

    if (aiWidth != 0) {
        fwidth = static_cast<float>(aiWidth);
        fheight = static_cast<float>(aiHeight);
    } else {
        if (!abForceMatchRenderTarget) {
            fwidthratio = gRenderTargetManager.QGetDynamicWidthRatio();
            fheightratio = gRenderTargetManager.QGetDynamicHeightRatio();
        }
        if (arShadowState.iCubeMapRenderTarget != -1) {
            fwidth = static_cast<float>(gRenderTargetManager.QCurrentCubeMapRenderTargetWidth());
            fheight = static_cast<float>(gRenderTargetManager.QCurrentCubeMapRenderTargetHeight());
        } else {
            fwidth = static_cast<float>(gRenderTargetManager.QCurrentRenderTargetWidth());
            fheight = static_cast<float>(gRenderTargetManager.QCurrentRenderTargetHeight());
        }
    }

    const ViewData &rviewData = QViewData();
    arShadowState.ViewPort.TopLeftX = fwidth * rviewData.kViewPort.m_left;
    arShadowState.ViewPort.TopLeftY = (1.0f - rviewData.kViewPort.m_top) * fheight;
    arShadowState.ViewPort.Width = (rviewData.kViewPort.m_right - rviewData.kViewPort.m_left) * fwidth * fwidthratio;
    arShadowState.ViewPort.Height = (rviewData.kViewPort.m_top - rviewData.kViewPort.m_bottom) * fheight * fheightratio;
    arShadowState.ViewPort.MinDepth = rviewData.kViewDepthRange.x;
    arShadowState.ViewPort.MaxDepth = rviewData.kViewDepthRange.y;
    arShadowState.SetDirty(DIRTY_VIEWPORT);
}

void Renderer::Lock() {
    Data.RendererLock.Lock();
#ifdef BETAVERSION
    uiCurrentThread = BSGetCurrentThreadID();
#endif
}

#ifndef BETAVERSION
void Renderer::Unlock() {
#ifdef BETAVERSION
    if (Data.RendererLock.QLockCount() == 1)
        uiCurrentThread = 0;
#endif
    Data.RendererLock.Unlock();
}
#endif

bool Renderer::TryLock() {
    return Data.RendererLock.TryLock();
}

bool Renderer::TryUnlockForDebugGeometry() {
    return false;
}

void Renderer::LockForDebugGeometry() {
}

void Renderer::Begin(unsigned int auiSwapChain) {
    UpdatePendingBufferStatus();
    Data.D3DResourceCreator->FrameUpdate(pImmediateContext);

    BOOL isFullScreen = FALSE;
    if (Data.RenderWindowA[0].pSwapChain)
        Data.RenderWindowA[0].pSwapChain->GetFullscreenState(&isFullScreen, nullptr);
    HWND curActive = GetForegroundWindow();
    if (Data.bRequestWindowSizeChange) {
        Data.bRequestWindowSizeChange = false;
        ResizeWindow(0, Data.uiNewWidth, Data.uiNewHeight, Data.bAppFullScreen, Data.bBorderlessWindow);
    } else if (Data.bAppFullScreen && !isFullScreen && curActive == Data.RenderWindowA[0].hWnd) {
        ResetWindow(0);
    }

    gState.uiFrameCount++;
    gState.bInsideFrame = true;

    pContext->ClearState();
    GetRendererShadowState().Invalidate();
    GetLastDrawCallRendererShadowState().Invalidate();

    pCurrentRenderWindow = Data.RenderWindowA[auiSwapChain].pSwapChain ? &Data.RenderWindowA[auiSwapChain] : &Data.RenderWindowA[0];

    Data.pRenderTargetsA[0].pRTView = pCurrentRenderWindow->SwapChainRenderTarget.pRTView;
    Data.pRenderTargetsA[0].pSRView = pCurrentRenderWindow->SwapChainRenderTarget.pSRView;
    Data.pRenderTargetsA[0].pUAView = pCurrentRenderWindow->SwapChainRenderTarget.pUAView;

    RECT rect;
    GetClientRect(pCurrentRenderWindow->hWnd, &rect);
    RenderTargetProperties props;
    props.bCopyable = false;
    props.eFormat = FORMAT_R8G8B8A8_UNORM;
    props.uiHeight = rect.bottom;
    props.uiWidth = rect.right;
    props.uiMultiSample = 0;
    props.bSupportUnorderedAccess = true;
    gRenderTargetManager.SetFrameBufferProperties(props);

    SetPerFrameConstants();
    ResetZPrePass();

    FrameIndex++;
    if (FrameIndex == 5)
        FrameIndex = 0;
}

void Renderer::End() {
    BSSystemMonitor::StopTimer(BSSystemMonitor::TIMER_FRAME_DURATION_CPU);
    BSSystemMonitor::StartTimer(BSSystemMonitor::TIMER_FRAME_DURATION_GPU);

    if (!bSkipNextPresent) {
        PresentBarrier = 1;
        HRESULT hr = pCurrentRenderWindow->pSwapChain->Present(pData->uiPresentInterval, gState.PresentFlag);
        if (gState.PresentFlag == DXGI_PRESENT_DO_NOT_WAIT) {
            while (hr == DXGI_ERROR_WAS_STILL_DRAWING) {
                BSYield();
                hr = pCurrentRenderWindow->pSwapChain->Present(pData->uiPresentInterval, gState.PresentFlag);
            }
        }
        PresentBarrier = 0;
    } else {
        bSkipNextPresent = false;
    }

    BSSystemMonitor::StopTimer(BSSystemMonitor::TIMER_FRAME_DURATION_GPU);
    BSSystemMonitor::StartTimer(BSSystemMonitor::TIMER_FRAME_DURATION_CPU);
    gState.bInsideFrame = false;
}

void Renderer::Flush() {
    SetDirtyStates(true, false);
}

void Renderer::Suspend() {
}

void Renderer::Resume() {
}

void Renderer::SetClearColor(float r, float g, float b, float a) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.PreviousClearColor[0] = rshadowState.ClearColor[0];
    rshadowState.PreviousClearColor[1] = rshadowState.ClearColor[1];
    rshadowState.PreviousClearColor[2] = rshadowState.ClearColor[2];
    rshadowState.PreviousClearColor[3] = rshadowState.ClearColor[3];
    rshadowState.ClearColor[0] = r;
    rshadowState.ClearColor[1] = g;
    rshadowState.ClearColor[2] = b;
    rshadowState.ClearColor[3] = a;
}

void Renderer::RestorePreviousClearColor() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.ClearColor[0] = rshadowState.PreviousClearColor[0];
    rshadowState.ClearColor[1] = rshadowState.PreviousClearColor[1];
    rshadowState.ClearColor[2] = rshadowState.PreviousClearColor[2];
    rshadowState.ClearColor[3] = rshadowState.PreviousClearColor[3];
}

void Renderer::SetClearStencil(unsigned int auiStencil) {
    GetRendererShadowState().ClearStencil = auiStencil;
}

void Renderer::ClearColor() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    pContext->ClearRenderTargetView(Data.pRenderTargetsA[gRenderTargetManager.QCurrentPlatformRenderTarget()].pRTView,
                                               rshadowState.ClearColor);
}

void Renderer::ClearDepthStencil(ClearDepthStencilTarget aeClearFlags) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.bReadOnlyDepth = false;
    pContext->ClearDepthStencilView(
        Data.pDepthStencilTargetsA[gRenderTargetManager.QCurrentPlatformDepthStencilTarget()].pDSView[rshadowState.iDepthStencilSlice], aeClearFlags,
        1.0f, rshadowState.ClearStencil);
}

unsigned int Renderer::CreateRenderTarget(int aId, const wchar_t *apName, const RenderTargetProperties &aProperties) {
    AutoMemContext tempMemContext26(MC_RENDER_TARGET, false, "Win32\\BSGraphicsRenderer.cpp", 3053);
    unsigned int uitarget = AcquireTarget(RenderTargetCount, FreeRenderTargets);

    if (aProperties.iMipLevel == -1) {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = aProperties.uiWidth;
        desc.Height = aProperties.uiHeight;
        desc.MipLevels = aProperties.bAllowMipGeneration ? 0 : 1;
        desc.ArraySize = 1;
        desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (aProperties.bSupportUnorderedAccess)
            desc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        if (aProperties.bAllowMipGeneration)
            desc.MiscFlags |= D3D11_RESOURCE_MISC_GENERATE_MIPS;
        pDevice->CreateTexture2D(&desc, nullptr, &Data.pRenderTargetsA[uitarget].pTexture);
        pDevice->CreateRenderTargetView(Data.pRenderTargetsA[uitarget].pTexture, nullptr, &Data.pRenderTargetsA[uitarget].pRTView);
        pDevice->CreateShaderResourceView(Data.pRenderTargetsA[uitarget].pTexture, nullptr, &Data.pRenderTargetsA[uitarget].pSRView);
        if (aProperties.bSupportUnorderedAccess)
            pDevice->CreateUnorderedAccessView(Data.pRenderTargetsA[uitarget].pTexture, nullptr, &Data.pRenderTargetsA[uitarget].pUAView);

        if (aProperties.bCopyable) {
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            pDevice->CreateTexture2D(&desc, nullptr, &Data.pRenderTargetsA[uitarget].pCopyTexture);
            pDevice->CreateShaderResourceView(Data.pRenderTargetsA[uitarget].pCopyTexture, nullptr, &Data.pRenderTargetsA[uitarget].pCopySRView);
        }
    } else {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc;
        BSmemset(&rtvDesc, 0, sizeof(rtvDesc));
        rtvDesc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
        rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        rtvDesc.Texture2D.MipSlice = aProperties.iMipLevel;
        pDevice->CreateRenderTargetView(Data.pRenderTargetsA[aProperties.uiTextureTarget].pTexture, &rtvDesc,
                                        &Data.pRenderTargetsA[uitarget].pRTView);

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        srvDesc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;
        srvDesc.Texture2D.MostDetailedMip = aProperties.iMipLevel;
        pDevice->CreateShaderResourceView(Data.pRenderTargetsA[aProperties.uiTextureTarget].pTexture, &srvDesc,
                                          &Data.pRenderTargetsA[uitarget].pSRView);

        if (aProperties.bSupportUnorderedAccess) {
            D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc;
            BSmemset(&uavDesc, 0, sizeof(uavDesc));
            uavDesc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
            uavDesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
            uavDesc.Texture2D.MipSlice = aProperties.iMipLevel;
            pDevice->CreateUnorderedAccessView(Data.pRenderTargetsA[aProperties.uiTextureTarget].pTexture, &uavDesc,
                                               &Data.pRenderTargetsA[uitarget].pUAView);
        }
    }
    return uitarget;
}

void Renderer::DestroyRenderTarget(unsigned int aTarget) {
    if (Data.pRenderTargetsA[aTarget].pRTView) {
        Data.pRenderTargetsA[aTarget].pRTView->Release();
        Data.pRenderTargetsA[aTarget].pRTView = nullptr;
    }
    if (Data.pRenderTargetsA[aTarget].pSRView) {
        Data.pRenderTargetsA[aTarget].pSRView->Release();
        Data.pRenderTargetsA[aTarget].pSRView = nullptr;
    }
    if (Data.pRenderTargetsA[aTarget].pUAView) {
        Data.pRenderTargetsA[aTarget].pUAView->Release();
        Data.pRenderTargetsA[aTarget].pUAView = nullptr;
    }
    if (Data.pRenderTargetsA[aTarget].pCopySRView) {
        Data.pRenderTargetsA[aTarget].pCopySRView->Release();
        Data.pRenderTargetsA[aTarget].pCopySRView = nullptr;
    }
    if (Data.pRenderTargetsA[aTarget].pCopyTexture) {
        Data.pRenderTargetsA[aTarget].pCopyTexture->Release();
        Data.pRenderTargetsA[aTarget].pCopyTexture = nullptr;
    }
    if (Data.pRenderTargetsA[aTarget].pTexture) {
        Data.pRenderTargetsA[aTarget].pTexture->Release();
        Data.pRenderTargetsA[aTarget].pTexture = nullptr;
    }
    ReleaseTarget(aTarget, FreeRenderTargets);
}

unsigned int Renderer::CreateDepthStencilTarget(int aId, const wchar_t *apName, const DepthStencilTargetProperties &aProperties) {
    AutoMemContext tempMemContext27(MC_RENDER_TARGET, false, "Win32\\BSGraphicsRenderer.cpp", 3185);
    unsigned int uitarget = AcquireTarget(DepthStencilTargetCount, FreeDepthStencilTargets);

    DXGI_FORMAT descFormat;
    DXGI_FORMAT depthStencilViewFormat;
    DXGI_FORMAT depthViewFormat;
    if (aProperties.Use16BitsDepth) {
        descFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R16_TYPELESS;
        depthStencilViewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D16_UNORM;
        depthViewFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R16_UNORM;
    } else {
        descFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS;
        depthStencilViewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT;
        depthViewFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT;
    }

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = aProperties.uiArraySize;
    desc.Format = descFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    Data.pDevice->CreateTexture2D(&desc, nullptr, &Data.pDepthStencilTargetsA[uitarget].pTexture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvd;
    dsvd.Format = depthStencilViewFormat;
    dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvd.Flags = 0;
    BSmemset(&dsvd.Texture2DArray, 0, sizeof(dsvd.Texture2DArray));

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrod;
    dsvrod.Format = depthStencilViewFormat;
    dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvrod.Flags = D3D11_DSV_READ_ONLY_DEPTH;
    BSmemset(&dsvrod.Texture2DArray, 0, sizeof(dsvrod.Texture2DArray));

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvros;
    dsvros.Format = depthStencilViewFormat;
    dsvros.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvros.Flags = D3D11_DSV_READ_ONLY_STENCIL;
    BSmemset(&dsvros.Texture2DArray, 0, sizeof(dsvros.Texture2DArray));

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrods;
    dsvrods.Format = depthStencilViewFormat;
    dsvrods.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvrods.Flags = D3D11_DSV_READ_ONLY_DEPTH;
    BSmemset(&dsvrods.Texture2DArray, 0, sizeof(dsvrods.Texture2DArray));
    if (aProperties.Stencil)
        dsvrods.Flags |= D3D11_DSV_READ_ONLY_STENCIL;

    for (unsigned int i = 0; i < aProperties.uiArraySize; i++) {
        if (aProperties.uiArraySize > 1) {
            dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvd.Texture2DArray.MipSlice = 0;
            dsvd.Texture2DArray.ArraySize = 1;
            dsvd.Texture2DArray.FirstArraySlice = i;
            dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvrod.Texture2DArray.MipSlice = 0;
            dsvrod.Texture2DArray.ArraySize = 1;
            dsvrod.Texture2DArray.FirstArraySlice = i;
        }
        pDevice->CreateDepthStencilView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsvd, &Data.pDepthStencilTargetsA[uitarget].pDSView[i]);
        pDevice->CreateDepthStencilView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsvrod,
                                        &Data.pDepthStencilTargetsA[uitarget].pDSViewReadOnlyDepth[i]);
        if (aProperties.Stencil)
            pDevice->CreateDepthStencilView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsvros,
                                            &Data.pDepthStencilTargetsA[uitarget].pDSViewReadOnlyStencil[i]);
        pDevice->CreateDepthStencilView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsvrods,
                                        &Data.pDepthStencilTargetsA[uitarget].pDSViewReadOnlyDepthStencil[i]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd;
    dsrvd.Format = depthViewFormat;
    dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    dsrvd.Texture2DArray.MostDetailedMip = 0;
    BSmemset(&dsrvd.Texture2DArray.FirstArraySlice, 0, 2 * sizeof(UINT));
    if (aProperties.uiArraySize > 1) {
        dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        dsrvd.Texture2DArray.MostDetailedMip = 0;
        dsrvd.Texture2DArray.MipLevels = 1;
        dsrvd.Texture2DArray.FirstArraySlice = 0;
        dsrvd.Texture2DArray.ArraySize = aProperties.uiArraySize;
    } else {
        dsrvd.Texture2D.MipLevels = 1;
    }
    pDevice->CreateShaderResourceView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsrvd, &Data.pDepthStencilTargetsA[uitarget].pSRViewDepth);

    if (aProperties.Stencil) {
        dsrvd.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
        pDevice->CreateShaderResourceView(Data.pDepthStencilTargetsA[uitarget].pTexture, &dsrvd,
                                          &Data.pDepthStencilTargetsA[uitarget].pSRViewStencil);
    }
    return uitarget;
}

void Renderer::DestroyDepthStencilTarget(unsigned int aTarget) {
    for (unsigned int i = 0; i < 4; i++) {
        if (Data.pDepthStencilTargetsA[aTarget].pDSView[i]) {
            Data.pDepthStencilTargetsA[aTarget].pDSView[i]->Release();
            Data.pDepthStencilTargetsA[aTarget].pDSView[i] = nullptr;
        }
        if (Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepth[i]) {
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepth[i]->Release();
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepth[i] = nullptr;
        }
        if (Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyStencil[i]) {
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyStencil[i]->Release();
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyStencil[i] = nullptr;
        }
        if (Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepthStencil[i]) {
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepthStencil[i]->Release();
            Data.pDepthStencilTargetsA[aTarget].pDSViewReadOnlyDepthStencil[i] = nullptr;
        }
    }
    if (Data.pDepthStencilTargetsA[aTarget].pSRViewDepth) {
        Data.pDepthStencilTargetsA[aTarget].pSRViewDepth->Release();
        Data.pDepthStencilTargetsA[aTarget].pSRViewDepth = nullptr;
    }
    if (Data.pDepthStencilTargetsA[aTarget].pSRViewStencil) {
        Data.pDepthStencilTargetsA[aTarget].pSRViewStencil->Release();
        Data.pDepthStencilTargetsA[aTarget].pSRViewStencil = nullptr;
    }
    if (Data.pDepthStencilTargetsA[aTarget].pTexture) {
        Data.pDepthStencilTargetsA[aTarget].pTexture->Release();
        Data.pDepthStencilTargetsA[aTarget].pTexture = nullptr;
    }
    ReleaseTarget(aTarget, FreeDepthStencilTargets);
}

unsigned int Renderer::CreateCubeMapRenderTarget(int aId, const wchar_t *apName, const CubeMapRenderTargetProperties &aProperties) {
    AutoMemContext tempMemContext28(MC_RENDER_TARGET, false, "Win32\\BSGraphicsRenderer.cpp", 3368);
    unsigned int uitarget = AcquireTarget(CubeMapRenderTargetCount, FreeCubeMapRenderTargets);

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 6;
    desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    Data.pDevice->CreateTexture2D(&desc, nullptr, &Data.pCubeMapRenderTargetsA[uitarget].pTexture);

    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc;
    rtvDesc.Format = desc.Format;
    rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
    rtvDesc.Texture2DArray.MipSlice = 0;
    rtvDesc.Texture2DArray.ArraySize = 1;
    for (int i = 0; i < 6; i++) {
        rtvDesc.Texture2DArray.FirstArraySlice = i;
        pDevice->CreateRenderTargetView(Data.pCubeMapRenderTargetsA[uitarget].pTexture, &rtvDesc, &Data.pCubeMapRenderTargetsA[uitarget].pRTView[i]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    ourMemset(&srvDesc, 0, sizeof(srvDesc));
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
    srvDesc.TextureCube.MostDetailedMip = 0;
    srvDesc.TextureCube.MipLevels = 1;
    pDevice->CreateShaderResourceView(Data.pCubeMapRenderTargetsA[uitarget].pTexture, &srvDesc, &Data.pCubeMapRenderTargetsA[uitarget].pSRView);
    return uitarget;
}

void Renderer::DestroyCubeMapRenderTarget(unsigned int aTarget) {
    Data.pCubeMapRenderTargetsA[aTarget].pSRView->Release();
    for (unsigned int i = 0; i < 6; i++) {
        Data.pCubeMapRenderTargetsA[aTarget].pRTView[i]->Release();
        Data.pCubeMapRenderTargetsA[aTarget].pRTView[i] = nullptr;
    }
    if (Data.pCubeMapRenderTargetsA[aTarget].pTexture) {
        Data.pCubeMapRenderTargetsA[aTarget].pTexture->Release();
        Data.pCubeMapRenderTargetsA[aTarget].pTexture = nullptr;
    }
    ReleaseTarget(aTarget, FreeCubeMapRenderTargets);
}

unsigned int Renderer::GetTriShapeStreamDynamicFlags() const {
    return uiStreamingDynamicFlags;
}

void Renderer::SetTriShapeStreamDynamicFlags(unsigned int auiFlags) {
    uiStreamingDynamicFlags = auiFlags;
}

TriShape *Renderer::CreateTriShape(unsigned int &arDataSize, void *apVertexData, unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                   unsigned int auiIndexCount) {
    unsigned int uivertexSize = BSGeometry::CalculateVertexSize(auiVertexDesc);
    TriShape *ptrishape = TriShapeCache.Get();
    ptrishape->pVB = CreateVertexBuffer(arDataSize, apVertexData, uivertexSize, auiVertexDesc);
    ptrishape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    return ptrishape;
}

TriShape *Renderer::CreateTriShape(unsigned int &arDataSize, void *apData, unsigned __int64 auiVertexDesc, IndexBuffer *apIndexBuffer) {
    unsigned int uivertexSize = BSGeometry::CalculateVertexSize(auiVertexDesc);
    TriShape *ptrishape = TriShapeCache.Get();
    ptrishape->pVB = CreateVertexBuffer(arDataSize, apData, uivertexSize, auiVertexDesc);
    IncRef(apIndexBuffer);
    ptrishape->pIB = apIndexBuffer;
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    return ptrishape;
}

TriShape *Renderer::CreateTriShape(VertexBuffer *apVertexBuffer, unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                   unsigned int auiIndexCount) {
    TriShape *ptrishape = TriShapeCache.Get();
    IncRef(apVertexBuffer);
    ptrishape->pVB = apVertexBuffer;
    ptrishape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    return ptrishape;
}

TriShape *Renderer::CreateTriShape(VertexBuffer *apVertexBuffer, unsigned __int64 auiVertexDesc, IndexBuffer *apIndices) {
    TriShape *ptrishape = TriShapeCache.Get();
    IncRef(apVertexBuffer);
    IncRef(apIndices);
    ptrishape->pVB = apVertexBuffer;
    ptrishape->pIB = apIndices;
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    return ptrishape;
}

void Renderer::DrawTriShape(TriShape *apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.UsesVertexIndexBuffer) {
        if (rshadowState.uiVertexDesc != apTriShape->uiVertexDesc) {
            rshadowState.uiVertexDesc = apTriShape->uiVertexDesc;
            rshadowState.SetDirty(DIRTY_VERTEX_DESC);
        }
    } else {
        rshadowState.uiVertexDesc = 0xFFFFFFFFFFFFFFFF;
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST && rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    if (rshadowState.UsesVertexIndexBuffer) {
        WaitBufferUntilReady(apTriShape->pIB, pContext);
        BSASSERT(3597, apTriShape->pIB->pBuffer, "The shape has no indices.");
        pContext->IASetIndexBuffer(apTriShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->DataOffset);
        unsigned int uistride = BSGeometry::CalculateVertexSize(apTriShape->uiVertexDesc);
        unsigned int uioffset = apTriShape->pVB->DataOffset;
        WaitBufferUntilReady(apTriShape->pVB, pContext);
        BSASSERT(3602, apTriShape->pVB->pBuffer, "The shape has no vertices.");
        pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->pBuffer, &uistride, &uioffset);
        pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
    } else {
        pContext->IASetIndexBuffer(nullptr, DXGI_FORMAT_UNKNOWN, 0);
        pContext->IASetVertexBuffers(0, 0, nullptr, nullptr, nullptr);
        pContext->Draw(auiNumTriangles * 3, 0);
    }
}

void Renderer::DrawTriShapeLargeIndices(TriShape *apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != apTriShape->uiVertexDesc) {
        rshadowState.uiVertexDesc = apTriShape->uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST && rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    WaitBufferUntilReady(apTriShape->pIB, pContext);
    BSASSERT(3638, apTriShape->pIB->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(apTriShape->pIB->pBuffer, DXGI_FORMAT_R32_UINT, apTriShape->pIB->DataOffset);
    unsigned int uistride = BSGeometry::CalculateVertexSize(apTriShape->uiVertexDesc);
    unsigned int uioffset = apTriShape->pVB->DataOffset;
    WaitBufferUntilReady(apTriShape->pVB, pContext);
    BSASSERT(3643, apTriShape->pVB->pBuffer, "The shape has no vertices.");
    pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->pBuffer, &uistride, &uioffset);
    pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}

void Renderer::DrawInstancedTriShape(TriShape *apTriShape, unsigned int auiStartIndex, unsigned int auiNumTrianglesPerInstance,
                                     unsigned int auiNumInstances, unsigned __int64 uiVertexDesc, VertexBuffer *apInstanceVB) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != uiVertexDesc) {
        rshadowState.uiVertexDesc = uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    WaitBufferUntilReady(apTriShape->pIB, pContext);
    BSASSERT(3679, apTriShape->pIB->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(apTriShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->DataOffset);
    if (apInstanceVB) {
        unsigned int uistride[2] = { BSGeometry::CalculateVertexSize(uiVertexDesc), BSGeometry::CalculateVertexSize1(uiVertexDesc) };
        unsigned int uioffset[2] = { apTriShape->pVB->DataOffset, apInstanceVB->DataOffset };
        WaitBufferUntilReady(apTriShape->pVB, pContext);
        BSASSERT(3686, apTriShape->pVB->pBuffer, "The shape has no vertices.");
        WaitBufferUntilReady(apInstanceVB, pContext);
        BSASSERT(3688, apInstanceVB->pBuffer, "The instances have no data.");
        ID3D11Buffer *pbuffers[2] = { apTriShape->pVB->pBuffer, apInstanceVB->pBuffer };
        pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    } else {
        unsigned int uistride = BSGeometry::CalculateVertexSize(apTriShape->uiVertexDesc);
        unsigned int uioffset = apTriShape->pVB->DataOffset;
        WaitBufferUntilReady(apTriShape->pVB, pContext);
        BSASSERT(3697, apTriShape->pVB->pBuffer, "The shape has no vertices.");
        pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->pBuffer, &uistride, &uioffset);
    }
    pContext->DrawIndexedInstanced(auiNumTrianglesPerInstance * 3, auiNumInstances, auiStartIndex, 0, 0);
}

void Renderer::DrawTriShape(TriShape *apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles, IndexBuffer *apAlternateIndexBuffer) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != apTriShape->uiVertexDesc) {
        rshadowState.uiVertexDesc = apTriShape->uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST && rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    IndexBuffer *pindexBuffer = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    WaitBufferUntilReady(pindexBuffer, pContext);
    BSASSERT(3734, pindexBuffer->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(pindexBuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexBuffer->DataOffset);
    unsigned int uistride = BSGeometry::CalculateVertexSize(apTriShape->uiVertexDesc);
    unsigned int uioffset = apTriShape->pVB->DataOffset;
    WaitBufferUntilReady(apTriShape->pVB, pContext);
    BSASSERT(3739, apTriShape->pVB->pBuffer, "The shape has no vertices.");
    pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->pBuffer, &uistride, &uioffset);
    pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}

DynamicTriShape *Renderer::CreateDynamicTriShape(void *apStaticData, unsigned int auiStaticDataSize, unsigned __int64 auiVertexDesc,
                                                 unsigned int auiVertexCount, unsigned short *apIndices, unsigned int auiIndexCount) {
    unsigned int uistride = BSGeometry::CalculateVertexSize(auiVertexDesc);
    DynamicTriShape *ptrishape = DynamicTriShapeCache.Get();
    ptrishape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, uistride, auiVertexDesc);
    ptrishape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    ptrishape->uiDynamicBufferSize = BSGeometry::CalculateVertexSize1(auiVertexDesc) * auiVertexCount;
    return ptrishape;
}

DynamicTriShape *Renderer::CreateDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiMaxVerts) {
    DynamicTriShape *ppg = GetParticlesDynamicTriShape();
    DynamicTriShape *ptrishape = DynamicTriShapeCache.Get();
    unsigned int uisize = 0;
    ptrishape->pVB = CreateVertexBuffer(uisize, nullptr, 0, auiVertexDesc);
    ptrishape->pIB = ppg->pIB;
    ptrishape->uiVertexDesc = auiVertexDesc;
    ptrishape->uiRefCount = 1;
    ptrishape->uiDynamicBufferSize = BSGeometry::CalculateVertexSize1(auiVertexDesc) * auiMaxVerts;
    return ptrishape;
}

DynamicTriShape *Renderer::ConvertTriShapeToDynamicTriShape(TriShape *apTriShape, unsigned int auiVertexCount) {
    DynamicTriShape *ptrishape = DynamicTriShapeCache.Get();
    ptrishape->pIB = apTriShape->pIB;
    ptrishape->pVB = apTriShape->pVB;
    ptrishape->uiRefCount = 1;
    ptrishape->uiVertexDesc = apTriShape->uiVertexDesc;
    ptrishape->uiDynamicBufferSize = BSGeometry::CalculateVertexSize1(apTriShape->uiVertexDesc) * auiVertexCount;

    IncRef(apTriShape->pIB);
    IncRef(apTriShape->pVB);
    return ptrishape;
}

DynamicTriShape *Renderer::GetParticlesDynamicTriShape() {
    static Buffer ParticleVertexBuffer;
    static Buffer ParticleIndexBuffer;
    ParticleVertexBuffer.pBuffer = pCurContext->pSharedParticleStaticBuffer;
    ParticleVertexBuffer.uiRefCount = 0xFFFFFFFF;
    ParticleIndexBuffer.pBuffer = pCurContext->pSharedParticleIndexBuffer;
    ParticleIndexBuffer.uiRefCount = 0xFFFFFFFF;
    static DynamicTriShape ParticleTriShape(0x4840203002000041, static_cast<VertexBuffer *>(&ParticleVertexBuffer),
                                            static_cast<IndexBuffer *>(&ParticleIndexBuffer), 0xFFFFFFFF, 1);
    return &ParticleTriShape;
}

void *Renderer::MapDynamicTriShapeDynamicData(BSDynamicTriShape *apDynTriShape, DynamicTriShape *apTriShape, DynamicTriShapeDrawData &arDrawData,
                                              unsigned int auiSize) {
    if (apDynTriShape) {
        // Every frame writes its own part of the buffer.
        DynamicTriShapeData &rdynamicData = apDynTriShape->QDynamicData();
        WaitBufferUntilReady(rdynamicData.pVB, false);
        arDrawData.pBuffer = rdynamicData.pVB->pBuffer;
        arDrawData.Offset = rdynamicData.DataStride * FrameIndex;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        pContext->Map(arDrawData.pBuffer, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedData);
        return static_cast<char *>(mappedData.pData) + arDrawData.Offset;
    }

    if (auiSize == 0 && apTriShape)
        auiSize = apTriShape->uiDynamicBufferSize;
    unsigned int bufferIndex = 0;
    void *pbuffer = AllocateAndMapDynamicVertexBuffer(pContext, auiSize, arDrawData.Offset, bufferIndex);
    arDrawData.pBuffer = GetDynamicVertexBuffer(bufferIndex);
    return pbuffer;
}

void Renderer::UnmapDynamicTriShapeDynamicData(DynamicTriShape *apTriShape, DynamicTriShapeDrawData &arDrawData) {
    pContext->Unmap(arDrawData.pBuffer, 0);
}

void Renderer::DrawDynamicTriShape(DynamicTriShape *apTriShape, DynamicTriShapeDrawData &arDrawData, unsigned int auiStartIndex,
                                   unsigned int auiNumTriangles, IndexBuffer *apAlternateIndexBuffer) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != apTriShape->uiVertexDesc) {
        rshadowState.uiVertexDesc = apTriShape->uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);
    IndexBuffer *pindexBuffer = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    pContext->IASetIndexBuffer(pindexBuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexBuffer->DataOffset);
    unsigned int uistride[2] = { BSGeometry::CalculateVertexSize(apTriShape->uiVertexDesc), BSGeometry::CalculateVertexSize1(apTriShape->uiVertexDesc) };
    unsigned int uioffset[2] = { apTriShape->pVB->DataOffset, arDrawData.Offset };
    ID3D11Buffer *pbuffers[2] = { apTriShape->pVB->pBuffer, arDrawData.pBuffer };
    pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}

void Renderer::IncRef(TriShape *apTriShape) {
    BSAtomicIncrement(apTriShape->uiRefCount);
}

void Renderer::IncRef(DynamicTriShape *apTriShape) {
    BSAtomicIncrement(apTriShape->uiRefCount);
}

void Renderer::IncRef(LineShape *apLineShape) {
    BSAtomicIncrement(apLineShape->uiRefCount);
}

void Renderer::IncRef(DynamicLineShape *apLineShape) {
    BSAtomicIncrement(apLineShape->uiRefCount);
}

void Renderer::IncRef(VertexBuffer *apVB) {
    BSAtomicIncrement(apVB->uiRefCount);
}

void Renderer::IncRef(IndexBuffer *apIB) {
    BSAtomicIncrement(apIB->uiRefCount);
}

void Renderer::IncRef(ByteBuffer *apBuffer) {
    BSAtomicIncrement(apBuffer->uiRefCount);
}

void Renderer::IncRef(Texture *apTexture) {
    BSAtomicIncrement(apTexture->uiRefCount);
}

void Renderer::IncRef(StructuredBuffer *apBuffer) {
    BSAtomicIncrement(apBuffer->uiRefCount);
}

void Renderer::DecRef(TriShape *apTriShape) {
    if (BSAtomicDecrement(apTriShape->uiRefCount) == 0) {
        DecRef(apTriShape->pIB);
        DecRef(apTriShape->pVB);
        TriShapeCache.Free(apTriShape);
    }
}

void Renderer::DecRef(DynamicTriShape *apTriShape) {
    if (BSAtomicDecrement(apTriShape->uiRefCount) == 0) {
        DecRef(apTriShape->pIB);
        DecRef(apTriShape->pVB);
        DynamicTriShapeCache.Free(apTriShape);
    }
}

void Renderer::DecRef(LineShape *apLineShape) {
    if (BSAtomicDecrement(apLineShape->uiRefCount) == 0) {
        DecRef(apLineShape->pIB);
        DecRef(apLineShape->pVB);
        LineShapeCache.Free(apLineShape);
    }
}

void Renderer::DecRef(DynamicLineShape *apLineShape) {
    if (BSAtomicDecrement(apLineShape->uiRefCount) == 0) {
        DecRef(apLineShape->pIB);
        DecRef(apLineShape->pVB);
        DynamicLineShapeCache.Free(apLineShape);
    }
}

void Renderer::DecRef(VertexBuffer *apVB) {
    if (BSAtomicDecrement(apVB->uiRefCount) == 0) {
        BSASSERT(4114, apVB->PendingRequests == 0, "Releasing a buffer that is still to be created.");
        Data.D3DResourceCreator->AddBufferToRelease(apVB);
    }
}

void Renderer::DecRef(IndexBuffer *apIB) {
    if (BSAtomicDecrement(apIB->uiRefCount) == 0) {
        BSASSERT(4126, apIB->PendingRequests == 0, "Releasing a buffer that is still to be created.");
        Data.D3DResourceCreator->AddBufferToRelease(apIB);
    }
}

void Renderer::DecRef(ByteBuffer *apBuffer) {
    if (BSAtomicDecrement(apBuffer->uiRefCount) == 0) {
        BSASSERT(4138, apBuffer->PendingRequests == 0, "Releasing a buffer that is still to be created.");
        Data.D3DResourceCreator->AddBufferToRelease(apBuffer);
    }
}

void Renderer::DecRef(StructuredBuffer *apBuffer) {
    if (BSAtomicDecrement(apBuffer->uiRefCount) == 0) {
        BSASSERT(4147, apBuffer->PendingRequests == 0, "Releasing a buffer that is still to be created.");
        Data.D3DResourceCreator->AddStructuredBufferToRelease(apBuffer);
    }
}

void Renderer::DecRef(Texture *apTexture) {
    if (BSAtomicDecrement(apTexture->uiRefCount) == 0)
        Data.D3DResourceCreator->AddTextureToRelease(apTexture);
}

LineShape *Renderer::CreateLineShape(void *apData, unsigned int auiDataSize, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                     unsigned short *apIndices, unsigned int auiIndexCount) {
    unsigned int uistride = BSGeometry::CalculateVertexSize(auiVertexDesc);
    LineShape *pshape = LineShapeCache.Get();
    pshape->pVB = CreateVertexBuffer(auiDataSize, apData, uistride, auiVertexDesc);
    pshape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    pshape->uiVertexDesc = auiVertexDesc;
    pshape->uiRefCount = 1;
    return pshape;
}

DynamicLineShape *Renderer::CreateDynamicLineShape(NiStream &kStream, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                   unsigned int auiIndexCount) {
    return nullptr;
}

DynamicLineShape *Renderer::CreateDynamicLineShape(void *apStaticData, unsigned int auiStaticDataSize, unsigned __int64 auiVertexDesc,
                                                   unsigned int auiVertexCount, unsigned short *apIndices, unsigned int auiIndexCount) {
    unsigned int uistride = BSGeometry::CalculateVertexSize(auiVertexDesc);
    DynamicLineShape *pshape = DynamicLineShapeCache.Get();
    pshape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, uistride, auiVertexDesc);
    pshape->pIB = CreateIndexBuffer(auiIndexCount, apIndices);
    pshape->uiVertexDesc = auiVertexDesc;
    pshape->uiRefCount = 1;
    pshape->uiDynamicBufferOffset = 0xFFFFFFFF;
    unsigned int uidynamicStride = BSGeometry::CalculateVertexSize1(auiVertexDesc);
    pshape->uiDynamicBufferSize = uidynamicStride * auiVertexCount;
    return pshape;
}

void *Renderer::MapDynamicLineShapeDynamicData(DynamicLineShape *apLineShape, unsigned int auiSize) {
    unsigned int uisize = auiSize;
    if (uisize == 0)
        uisize = apLineShape->uiDynamicBufferSize;
    BSASSERT(4216, uisize != 0, "The dynamic data has no size.");
    return AllocateAndMapDynamicVertexBuffer(pContext, uisize, apLineShape->uiDynamicBufferOffset, apLineShape->DynamicBufferIndex);
}

void Renderer::UnmapDynamicLineShapeDynamicData(DynamicLineShape *apLineShape) {
    pContext->Unmap(GetDynamicVertexBuffer(apLineShape->DynamicBufferIndex), 0);
}

void Renderer::DrawLineShape(LineShape *apLineShape, unsigned int auiNumLines) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != apLineShape->uiVertexDesc) {
        rshadowState.uiVertexDesc = apLineShape->uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    WaitBufferUntilReady(apLineShape->pIB, pContext);
    BSASSERT(4247, apLineShape->pIB->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);
    unsigned int uistride = BSGeometry::CalculateVertexSize(apLineShape->uiVertexDesc);
    unsigned int uioffset = apLineShape->pVB->DataOffset;
    WaitBufferUntilReady(apLineShape->pVB, pContext);
    BSASSERT(4252, apLineShape->pVB->pBuffer, "The shape has no vertices.");
    pContext->IASetVertexBuffers(0, 1, &apLineShape->pVB->pBuffer, &uistride, &uioffset);
    pContext->DrawIndexed(auiNumLines * 2, 0, 0);
}

#ifndef BETAVERSION
void Renderer::DrawDynamicLineShape(DynamicLineShape *apLineShape, unsigned int auiStartIndex, unsigned int auiNumLines) {
    BSASSERT(4266, apLineShape->uiDynamicBufferOffset != 0xFFFFFFFF,
             "Trying to render a dynamic LineShape with invalid dynamic data. (Dynamic data must be updated each frame before rendering.)");
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (rshadowState.uiVertexDesc != apLineShape->uiVertexDesc) {
        rshadowState.uiVertexDesc = apLineShape->uiVertexDesc;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
        rshadowState.SetDirty(DIRTY_TOPOLOGY);
    }

    SetDirtyStates(false, false);

    WaitBufferUntilReady(apLineShape->pIB, pContext);
    pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);
    unsigned int uistride[2] = {BSGeometry::CalculateVertexSize(apLineShape->uiVertexDesc),
                                BSGeometry::CalculateVertexSize1(apLineShape->uiVertexDesc)};
    unsigned int uioffset[2] = {apLineShape->pVB->DataOffset, apLineShape->uiDynamicBufferOffset};

    WaitBufferUntilReady(apLineShape->pVB, pContext);
    ID3D11Buffer *pbuffers[2] = {apLineShape->pVB->pBuffer, GetDynamicVertexBuffer(apLineShape->DynamicBufferIndex)};
    pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    pContext->DrawIndexed(auiNumLines * 2, auiStartIndex, 0);
    apLineShape->uiDynamicBufferOffset = 0xFFFFFFFF;
#ifdef BETAVERSION
    AddRenderStats(pCurContext->RenderStatsA, auiNumLines);
#endif
}
#endif

void Renderer::DrawDynamicLineShape(LineShape *apLineShape, unsigned int auiOffset, unsigned int auiStartIndex, unsigned int auiNumLines) {
    BSASSERT(0x10D5, false, "Unimplemented because unused.");
}

template <class T>
void WaitD3DResourceUntilReady(const T *apResource) {
    if (apResource) {
        if (apResource->PendingRequests > 0) {
            BSASSERT(4401, apResource->pRequestEventToWait, "Nothing to wait for.");
            apResource->pRequestEventToWait->Wait();
        }
    }
}

void WaitBufferUntilReady(const Buffer *apBuffer, bool aShouldEscalateRequest) {
    if (aShouldEscalateRequest && apBuffer->PendingRequests > 0)
        pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::Buffer);
    WaitD3DResourceUntilReady(apBuffer);
}

void WaitBufferUntilReady(const Buffer *apBuffer, ID3D11DeviceContext *apContext) {
    if (apBuffer) {
        if (apBuffer->PendingRequests > 0)
            pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::Buffer);
        while (apBuffer->PendingCopy)
            pData->D3DResourceCreator->Flush(apContext);
        WaitD3DResourceUntilReady(apBuffer);
    }
}

void WaitStructuredBufferUntilReady(const StructuredBuffer *apBuffer, bool aShouldEscalateRequest) {
    if (aShouldEscalateRequest && apBuffer->PendingRequests > 0)
        pData->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::StructuredBuffer);
    WaitD3DResourceUntilReady(apBuffer);
}

void WaitTextureUntilReady(const Texture *apTexture) {
    WaitD3DResourceUntilReady(apTexture);
}

void WaitImmutableConstantBufferUntilReady(const ImmutableConstantBuffer *apBuffer) {
    WaitD3DResourceUntilReady(apBuffer);
}

void CSSetBufferUAV(unsigned int auiSlot, Buffer *apBuffer) {
    static ID3D11UnorderedAccessView *pnullUAV = nullptr;
    pContext->CSSetUnorderedAccessViews(auiSlot, 1, apBuffer ? &apBuffer->pUnorderedAccess : &pnullUAV, nullptr);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiCSUAVDirty &= ~(1 << auiSlot);
}

void CSSetBufferSR(unsigned int aSlot, Buffer *apBuffer) {
    static ID3D11ShaderResourceView *pnullSRV = nullptr;
    pContext->CSSetShaderResources(aSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullSRV);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiCSTextureDirty &= ~(1 << aSlot);
}

void VSSetBufferSR(unsigned int aSlot, Buffer *apBuffer) {
    static ID3D11ShaderResourceView *pnullSRV = nullptr;
    pContext->VSSetShaderResources(aSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullSRV);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiVSTextureDirty &= ~(1 << aSlot);
}

void CreateBufferSR(Buffer *apBuffer) {
    pData->D3DResourceCreator->AddSRVToCreate(apBuffer);
}

void CreateBufferUAV(Buffer *apBuffer) {
    pData->D3DResourceCreator->AddUAVToCreate(apBuffer);
}

void ClearBufferUAVSRV(Buffer *apBuffer) {
    if (apBuffer->SRAcquire > 0)
        pData->D3DResourceCreator->AddSRVToRelease(apBuffer);
    if (apBuffer->UAVAcquire > 0)
        pData->D3DResourceCreator->AddUAVToRelease(apBuffer);
}

void Renderer::CSSetBufferUAV(unsigned int aSlot, VertexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4570, !apBuffer || apBuffer->pUnorderedAccess, "The buffer has no view.");
    BSGraphics::CSSetBufferUAV(aSlot, apBuffer);
}

void Renderer::CSSetBufferSR(unsigned int aSlot, VertexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4582, !apBuffer || apBuffer->pShaderResource, "The buffer has no view.");
    BSGraphics::CSSetBufferSR(aSlot, apBuffer);
}

void Renderer::CreateBufferSR(VertexBuffer *apBuffer) {
    BSGraphics::CreateBufferSR(apBuffer);
}

void Renderer::CreateBufferUAV(VertexBuffer *apBuffer) {
    BSGraphics::CreateBufferUAV(apBuffer);
}

void Renderer::ClearBufferUAVSRV(VertexBuffer *apBuffer) {
    BSGraphics::ClearBufferUAVSRV(apBuffer);
}

void Renderer::CSSetBufferUAV(unsigned int aSlot, IndexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4622, !apBuffer || apBuffer->pUnorderedAccess, "The buffer has no view.");
    BSGraphics::CSSetBufferUAV(aSlot, apBuffer);
}

void Renderer::CSSetBufferSR(unsigned int aSlot, IndexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4634, !apBuffer || apBuffer->pShaderResource, "The buffer has no view.");
    BSGraphics::CSSetBufferSR(aSlot, apBuffer);
}

void Renderer::VSSetBufferSR(unsigned int aSlot, VertexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4646, !apBuffer || apBuffer->pShaderResource, "The buffer has no view.");
    BSGraphics::VSSetBufferSR(aSlot, apBuffer);
}

void Renderer::VSSetBufferSR(unsigned int aSlot, IndexBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4658, !apBuffer || apBuffer->pShaderResource, "The buffer has no view.");
    BSGraphics::VSSetBufferSR(aSlot, apBuffer);
}

void Renderer::VSSetBufferSR(unsigned int aSlot, ByteBuffer *apBuffer) {
    WaitBufferUntilReady(apBuffer, pImmediateContext);
    BSASSERT(4670, !apBuffer || apBuffer->pShaderResource, "The buffer has no view.");
    BSGraphics::VSSetBufferSR(aSlot, apBuffer);
}

void Renderer::CreateBufferSR(IndexBuffer *apBuffer) {
    BSGraphics::CreateBufferSR(apBuffer);
}

void Renderer::CreateBufferSR(ByteBuffer *apBuffer) {
    BSGraphics::CreateBufferSR(apBuffer);
}

ByteBuffer *Renderer::CreateByteBuffer(unsigned int aDataSize, const void *apData) {
    BSASSERT(4699, aDataSize != 0, "The buffer has no size.");
    BSD3DResourceCreator::BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.Setup(BSD3DResourceCreator::ByteBuffer, aDataSize);
    ByteBuffer *pbuf = static_cast<ByteBuffer *>(Data.D3DResourceCreator->AddBufferToCreate(bufferCreationRequest, apData));
    CreateBufferSR(pbuf);
    return pbuf;
}

void Renderer::CreateBufferUAV(IndexBuffer *apBuffer) {
    BSGraphics::CreateBufferUAV(apBuffer);
}

void Renderer::ClearBufferUAVSRV(IndexBuffer *apBuffer) {
    BSGraphics::ClearBufferUAVSRV(apBuffer);
}

void Renderer::ClearBufferUAVSRV(ByteBuffer *apBuffer) {
    BSGraphics::ClearBufferUAVSRV(apBuffer);
}

IndexBuffer *Renderer::CreateIndexBuffer(unsigned int auiIndexCount, const unsigned short *apIndices) {
    BSD3DResourceCreator::BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.Setup(BSD3DResourceCreator::IndexBuffer, auiIndexCount * sizeof(unsigned short));
    return static_cast<IndexBuffer *>(Data.D3DResourceCreator->AddBufferToCreate(bufferCreationRequest, apIndices));
}

unsigned int Renderer::UpdateIndexBufferForInstancing(BSMultiStreamInstanceTriShape *apTrishape, unsigned int auiMaxInstances) {
    return BSMIN(0xFFFF / apTrishape->QVertexCount(), 0xFFFF / (apTrishape->QTriangleCount() * 3));
}

StructuredBuffer *Renderer::CreateStructuredBuffer(unsigned int auiElementSize, unsigned int auiElementCount, bool abCreateUAV,
                                                   bool abCPUReadback, const void *apData, bool abRawPlacementBuffer, bool abDynamic) {
    BSASSERT(4759, auiElementSize * auiElementCount != 0, "The buffer has no size.");
    BSD3DResourceCreator::StructuredBufferCreationRequest request;
    request.Setup(auiElementSize, auiElementCount, abCreateUAV, abCPUReadback, abDynamic);
    return Data.D3DResourceCreator->AddStructuredBufferToCreate(request, apData);
}

void Renderer::CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer *apBuffer) {
    static ID3D11UnorderedAccessView *pnullUAV = nullptr;
    WaitStructuredBufferUntilReady(apBuffer, false);
    pContext->CSSetUnorderedAccessViews(auiSlot, 1, apBuffer ? &apBuffer->pUnorderedAccess : &pnullUAV, nullptr);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiCSUAVDirty &= ~(1 << auiSlot);
}

void Renderer::CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer *apBuffer) {
    static ID3D11ShaderResourceView *pnullSRV = nullptr;
    WaitStructuredBufferUntilReady(apBuffer, false);
    pContext->CSSetShaderResources(auiSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullSRV);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiCSTextureDirty &= ~(1 << auiSlot);
}

void Renderer::VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer *apBuffer) {
    static ID3D11ShaderResourceView *pnullSRV = nullptr;
    WaitStructuredBufferUntilReady(apBuffer, false);
    pContext->VSSetShaderResources(auiSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullSRV);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiVSTextureDirty &= ~(1 << auiSlot);
}

void Renderer::PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer *apBuffer) {
    static ID3D11ShaderResourceView *pnullSRV = nullptr;
    WaitStructuredBufferUntilReady(apBuffer, false);
    pContext->PSSetShaderResources(auiSlot, 1, apBuffer ? &apBuffer->pShaderResource : &pnullSRV);
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.uiPSTextureDirty &= ~(1 << auiSlot);
}

bool Renderer::IsBufferWritePending(StructuredBuffer &arStructuredBuffer) {
    return arStructuredBuffer.pQuery != nullptr;
}

void Renderer::MarkStructuredBufferForReadBack(StructuredBuffer *apBuffer) {
    if (apBuffer) {
        apBuffer->pQuery = AllocateEventQuery();
        WaitStructuredBufferUntilReady(apBuffer, false);

        ID3D11Resource *presource;
        apBuffer->pShaderResource->GetResource(&presource);
        pContext->CopyResource(apBuffer->pReadBackBuffer, presource);
        pImmediateContext->End(apBuffer->pQuery);
        presource->Release();

        if (pPendingStructuredBuffer)
            pPendingStructuredBuffer->Add(apBuffer);
    }
}

void Renderer::ReadBackStructuredBuffer(StructuredBuffer *apBuffer, void *apDestination, unsigned int auiElementSize,
                                        unsigned int auiElementCount) {
    BSASSERT(4862, apBuffer && apDestination && auiElementSize, "Nothing to read.");

    D3D11_MAPPED_SUBRESOURCE kmappedResource;
    unsigned int uielementCount = auiElementCount ? auiElementCount : apBuffer->uiElements;
    pImmediateContext->Map(apBuffer->pReadBackBuffer, 0, D3D11_MAP_READ, 0, &kmappedResource);
    BSmemcpy(apDestination, uielementCount * auiElementSize, kmappedResource.pData, uielementCount * auiElementSize);

    pImmediateContext->Unmap(apBuffer->pReadBackBuffer, 0);
}

void Renderer::UpdatePendingBufferStatus() {
    BSASSERT(4875, pPendingStructuredBuffer, "No list of buffers.");
    BSASSERT(4876, pPendingStructuredBufferSwap, "No second list of buffers.");

    if (pPendingStructuredBuffer && pPendingStructuredBufferSwap) {
        for (StructuredBuffer *currBuffer : *pPendingStructuredBuffer) {
            if (currBuffer->pQuery) {
                int bdata;
                HRESULT hr = pImmediateContext->GetData(currBuffer->pQuery, &bdata, sizeof(bdata), D3D11_ASYNC_GETDATA_DONOTFLUSH);
                if (SUCCEEDED(hr) && bdata) {
                    ReleaseEventQuery(currBuffer->pQuery);
                    currBuffer->pQuery = nullptr;
                } else {
                    pPendingStructuredBufferSwap->Add(currBuffer);
                }
            }
        }

        pPendingStructuredBuffer->Clear();
        BSTObjectArena<StructuredBuffer *, BSTObjectArenaHeapAlloc, 128> *tmp = pPendingStructuredBuffer;
        pPendingStructuredBuffer = pPendingStructuredBufferSwap;
        pPendingStructuredBufferSwap = tmp;
    }
}

void Renderer::UpdateStructuredBuffer(StructuredBuffer *apBuffer, const void *apSrc, unsigned int auiElementSize,
                                      unsigned int auiElementCount) {
    WaitStructuredBufferUntilReady(apBuffer, true);

    D3D11_MAPPED_SUBRESOURCE kmappedResource;
    const unsigned int uielementCount = auiElementCount ? auiElementCount : apBuffer->uiElements;

    pImmediateContext->Map(apBuffer->pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &kmappedResource);
    BSmemcpy(kmappedResource.pData, uielementCount * auiElementSize, apSrc, uielementCount * auiElementSize);
    pImmediateContext->Unmap(apBuffer->pBuffer, 0);
}

#ifdef BETAVERSION
void Renderer::SynchronizeCPUGPUData(TriShape *apShape) {
    ReadBackBuffer(apShape->pIB->pBuffer, apShape->pIB->pData, apShape->pIB->uiMaxDataSize);
    ReadBackBuffer(apShape->pVB->pBuffer, apShape->pVB->pData, apShape->pVB->uiMaxDataSize);
}
#endif

void Renderer::WriteToStructuredBuffer(StructuredBuffer *apBuffer, void *apSource, unsigned int auiElementSize,
                                       unsigned int auiElementCount) {
    BSASSERT(4962, apBuffer && apSource && auiElementSize, "Nothing to write.");
    WaitStructuredBufferUntilReady(apBuffer, false);

    D3D11_MAPPED_SUBRESOURCE kmappedResource;
    unsigned int uielementCount = auiElementCount ? auiElementCount : apBuffer->uiElements;
    pImmediateContext->Map(apBuffer->pReadBackBuffer, 0, D3D11_MAP_WRITE, 0, &kmappedResource);
    BSmemcpy(kmappedResource.pData, uielementCount * auiElementSize, apSource, uielementCount * auiElementSize);
    pImmediateContext->Unmap(apBuffer->pReadBackBuffer, 0);

    ID3D11Resource *presource;
    apBuffer->pShaderResource->GetResource(&presource);
    pContext->CopyResource(presource, apBuffer->pReadBackBuffer);
    presource->Release();
}

void CopyBuffer(ID3D11DeviceContext *apContext, Buffer *apDstBuffer, unsigned int aDstOffsetBytes, const Buffer *apSrcBuffer,
                unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes) {
    BSASSERT(4982, apDstBuffer && apSrcBuffer, "Nothing to copy.");
    BSASSERT(4983, apDstBuffer->uiMaxDataSize - aDstOffsetBytes >= aSizeInBytes, "The destination is too small.");
    BSASSERT(4984, apSrcBuffer->uiMaxDataSize - aSrcOffsetBytes >= aSizeInBytes, "The source is too small.");
    D3D11_BOX box;
    box.left = aSrcOffsetBytes;
    box.right = aSrcOffsetBytes + aSizeInBytes;
    box.top = 0;
    box.bottom = 1;
    box.front = 0;
    box.back = 1;
    apContext->CopySubresourceRegion(apDstBuffer->pBuffer, 0, aDstOffsetBytes, 0, 0, apSrcBuffer->pBuffer, 0, &box);
}

void Renderer::CopyBuffer(VertexBuffer *apDstBuffer, unsigned int aDstOffsetBytes, const VertexBuffer *apSrcBuffer,
                          unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes, bool, ComputeContextId) {
    WaitBufferUntilReady(apDstBuffer, pContext);
    BSASSERT(5001, apDstBuffer->pBuffer, "The destination does not exist.");
    WaitBufferUntilReady(apSrcBuffer, pContext);
    BSASSERT(5003, apSrcBuffer->pBuffer, "The source does not exist.");
    BSGraphics::CopyBuffer(pContext, apDstBuffer, aDstOffsetBytes, apSrcBuffer, aSrcOffsetBytes, aSizeInBytes);
}

void Renderer::CopyBuffer(IndexBuffer *apDstBuffer, unsigned int aDstOffsetBytes, const IndexBuffer *apSrcBuffer, unsigned int aSrcOffsetBytes,
                          unsigned int aSizeInBytes, bool, ComputeContextId) {
    WaitBufferUntilReady(apDstBuffer, pContext);
    BSASSERT(5013, apDstBuffer->pBuffer, "The destination does not exist.");
    WaitBufferUntilReady(apSrcBuffer, pContext);
    BSASSERT(5015, apSrcBuffer->pBuffer, "The source does not exist.");
    BSGraphics::CopyBuffer(pContext, apDstBuffer, aDstOffsetBytes, apSrcBuffer, aSrcOffsetBytes, aSizeInBytes);
}

Texture *Renderer::CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight) {
    BSASSERT(5024, auiWidth >= 16 && auiHeight >= 16, "The texture is too small.");
    return CreateTextureFromBuffer(auiWidth, auiHeight, nullptr, false, false, USAGE_DEFAULT, FORMAT_R8G8B8A8_UNORM, false);
}

Texture *Renderer::CreateTextureFromStream(BSResourceNiBinaryStream *apStream, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade) {
    return CreateLooseDDSTexture(apStream, abIsSRGB, aAllowDegrade);
}

Texture *Renderer::CreateStreamingTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, bool abIsDDX, bool abIsSRGB,
                                          BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade) {
    Texture *ptex = nullptr;

    if (CreateStreamingDDSTexture(arInDesc, &ptex, abIsSRGB, arOutDesc, aAllowDegrade)) {
        if (ptex->usFlags & 1) {
            ptex->pStreamData =
                CreateTextureStreamData(arInDesc.QChunkA(), arOutDesc.puiUncompressedSizesA, arInDesc.ucChunkCount, arInDesc.ucDataFileIndex);
            ptex->pStreamData->usMinLOD = ptex->uiMinLOD;
        } else {
            ptex->pStreamData = nullptr;
        }
    }
    return ptex;
}

void Renderer::FinishStreamingTexture(Texture *apTexture) {}

Texture *Renderer::CreateTextureFromRenderTarget(unsigned int aiRenderTarget) {
    Texture *ptex = Data.D3DResourceCreator->TextureCache.Get();
    RenderTarget &rtarget = Data.pRenderTargetsA[aiRenderTarget];
    pDevice->CreateShaderResourceView(rtarget.pTexture, nullptr, &ptex->pSRView);
    if (rtarget.pUAView)
        pDevice->CreateUnorderedAccessView(rtarget.pTexture, nullptr, &ptex->pUAView);
    ptex->uiRefCount = 1;
    return ptex;
}

Texture *Renderer::CreateTextureFromBuffer(unsigned int auiWidth, unsigned int auiHeight, char *apData, bool abSRGB,
                                           bool abSupportUnorderedAccess, Usage aeUsage, Format aeFormat, bool abMipMaps) {
    Texture *pTex2D = nullptr;
    ID3D11Texture2D *pD3DTex2D;

    D3D11_SUBRESOURCE_DATA tbsd;
    tbsd.pSysMem = apData;
    tbsd.SysMemPitch = (GetFormatBPP(aeFormat) >> 3) * auiWidth;

    D3D11_TEXTURE2D_DESC tdesc;
    tdesc.Width = auiWidth;
    tdesc.Height = auiHeight;
    tdesc.MipLevels = abMipMaps ? 0 : 1;
    tdesc.ArraySize = 1;
    tdesc.SampleDesc.Count = 1;
    tdesc.SampleDesc.Quality = 0;
    tdesc.Usage = static_cast<D3D11_USAGE>(aeUsage);
    tdesc.Format = static_cast<DXGI_FORMAT>(aeFormat);
    tdesc.BindFlags = aeUsage == USAGE_STAGING ? 0 : D3D11_BIND_SHADER_RESOURCE;
    if (abSRGB)
        tdesc.Format = DirectX::MakeSRGB(tdesc.Format);
    if (abSupportUnorderedAccess)
        tdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    switch (aeUsage) {
    case USAGE_DEFAULT:
        tdesc.CPUAccessFlags = 0;
        break;
    case USAGE_DYNAMIC:
        tdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        break;
    case USAGE_STAGING:
        tdesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE;
        break;
    }
    tdesc.MiscFlags = 0;

    HRESULT hr;
    if (apData)
        hr = pDevice->CreateTexture2D(&tdesc, &tbsd, &pD3DTex2D);
    else
        hr = pDevice->CreateTexture2D(&tdesc, nullptr, &pD3DTex2D);
    if (SUCCEEDED(hr) && pD3DTex2D) {
        RegisterD3DTexture(pD3DTex2D);
        pTex2D = Data.D3DResourceCreator->TextureCache.Get();
        pTex2D->Header.Set(auiWidth, auiHeight, tdesc.Format, 1, 0);
        pTex2D->uiRefCount = 1;
        pTex2D->pTexture2D = pD3DTex2D;
        pTex2D->uiMinLOD = 0;
        if (aeUsage == USAGE_STAGING) {
            pTex2D->pSRView = nullptr;
        } else {
            D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
            BSmemset(&SRVDesc, 0, sizeof(SRVDesc));
            SRVDesc.Format = tdesc.Format;
            SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            SRVDesc.Texture2D.MipLevels = abMipMaps ? -1 : tdesc.MipLevels;
            pDevice->CreateShaderResourceView(pD3DTex2D, &SRVDesc, &pTex2D->pSRView);
            if (abSupportUnorderedAccess)
                pDevice->CreateUnorderedAccessView(pD3DTex2D, nullptr, &pTex2D->pUAView);
            else
                pTex2D->pUAView = nullptr;
        }
    }
    return pTex2D;
}

bool Renderer::MapTexture(Texture *apTexture, Map aeMap, TextureAccess &arTextureAccess) {
    bool bres = false;
    if (apTexture)
        bres = pContext->Map(apTexture->pTexture2D, 0, static_cast<D3D11_MAP>(aeMap), 0, &arTextureAccess.MappedResource) == S_OK;
    return bres;
}

void Renderer::UnmapTexture(Texture *apTexture) {
    if (apTexture)
        pContext->Unmap(apTexture->pTexture2D, 0);
}

void Renderer::CopyTexture(Texture *apSourceTexture, Texture *apDestTexture, unsigned int auiX, unsigned int auiY, unsigned int auiWidth,
                           unsigned int auiHeight) {
    D3D11_BOX box;
    box.left = auiX;
    box.top = auiY;
    box.right = auiWidth + auiX;
    box.bottom = auiHeight + auiY;
    box.front = 0;
    box.back = 1;
    pContext->CopySubresourceRegion(apDestTexture->pTexture2D, 0, auiX, auiY, 0, apSourceTexture->pTexture2D, 0, &box);
}

void Renderer::GetTextureDimensions(Texture *apTexture, unsigned int &arWidth, unsigned int &arHeight) {
    if (apTexture->pSRView) {
        ID3D11Resource *presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(presource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        presource->Release();
    }
}

void Renderer::GetTextureDimensions(Texture *apTexture, unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount) {
    if (apTexture->pSRView) {
        ID3D11Resource *presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(presource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        arMipCount = desc.MipLevels;
        presource->Release();
    }
}

void Renderer::GetTextureDimensions(Texture *apTexture, unsigned int &arWidth, unsigned int &arHeight, unsigned int &arMipCount,
                                    unsigned int &arArrayCount) {
    if (apTexture->pSRView) {
        ID3D11Resource *presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(presource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        arMipCount = desc.MipLevels;
        arArrayCount = desc.ArraySize;
        presource->Release();
    }
}

unsigned short Renderer::GetTextureMinLOD(Texture *apTexture) {
    return apTexture->uiMinLOD;
}

unsigned int Renderer::GetTextureDataSize(const Texture *apTexture) {
    unsigned int uitotalsize = 0;
    if (apTexture) {
        if (apTexture->pStreamData) {
            const unsigned int *pucA = apTexture->pStreamData->QUncompressedSizesA();
            const unsigned int uichunkCount = apTexture->pStreamData->ucChunkCount;
            for (unsigned int i = apTexture->uiDegradeLevel; i < uichunkCount; ++i)
                uitotalsize += pucA[i];
        } else {
            unsigned int uimipsizes[16];
            GetMipSizes(uimipsizes, apTexture->Header);
            for (unsigned int i = 0; i < apTexture->Header.uiMipCount; ++i)
                uitotalsize += uimipsizes[i];

            if (apTexture->pTexture2D) {
                D3D11_TEXTURE2D_DESC desc;
                apTexture->pTexture2D->GetDesc(&desc);
                uitotalsize *= desc.ArraySize;
            }
        }
    }
    return uitotalsize;
}

unsigned int Renderer::GetTextureTotalSize(const Texture *apTexture) {
    return GetTextureDataSize(apTexture);
}

Format Renderer::GetTextureFormat(Texture *apTexture) {
    Format fmt = FORMAT_NONE;
    if (apTexture->pSRView) {
        ID3D11Resource *presource;
        apTexture->pSRView->GetResource(&presource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(presource)->GetDesc(&desc);
        fmt = static_cast<Format>(desc.Format);
        presource->Release();
    }
    return fmt;
}

Texture *Renderer::CreateTextureFromFile(const char *apFilename, TextureFileFormat eFormat, bool abSupportUnorderedAccess) {
    wchar_t pfilenameW[260];
    mbstowcs(pfilenameW, apFilename, 260);

    DirectX::ScratchImage image;
    DirectX::TexMetadata data;
    BSmemset(&data, 0, sizeof(data));

    switch (eFormat) {
    case TEXTURE_FILE_FORMAT_TGA:
        DirectX::LoadFromTGAFile(pfilenameW, &data, image);
        break;
    case TEXTURE_FILE_FORMAT_DDS:
        DirectX::LoadFromDDSFile(pfilenameW, DirectX::DDS_FLAGS_NONE, &data, image);
        break;
    case TEXTURE_FILE_FORMAT_BMP:
    case TEXTURE_FILE_FORMAT_JPG:
    case TEXTURE_FILE_FORMAT_PNG:
        DirectX::LoadFromWICFile(pfilenameW, DirectX::WIC_FLAGS_NONE, &data, image);
        break;
    }

    Texture *pbsgtex = nullptr;
    ID3D11ShaderResourceView *pview = nullptr;
    HRESULT hr = DirectX::CreateShaderResourceView(Data.pDevice, image.GetImages(), image.GetImageCount(), data, &pview);

    if (SUCCEEDED(hr)) {
        pbsgtex = Data.D3DResourceCreator->TextureCache.Get();
        pbsgtex->uiRefCount = 1;
        pbsgtex->pSRView = pview;
        if (abSupportUnorderedAccess) {
            ID3D11Resource *presource;
            pview->GetResource(&presource);
            pDevice->CreateUnorderedAccessView(presource, nullptr, &pbsgtex->pUAView);
            presource->Release();
        }
    }
    return pbsgtex;
}

Texture *CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC &arDesc, const TextureHeader &arHeader) {
    Texture *pbsgtex = nullptr;
    ID3D11Texture2D *pD3DTex2D = nullptr;
    HRESULT hr = pDevice->CreateTexture2D(&arDesc, nullptr, &pD3DTex2D);
    if (SUCCEEDED(hr) && pD3DTex2D) {
        RegisterD3DTexture(pD3DTex2D);
        pbsgtex = CreateTexture(arHeader, false);
        pbsgtex->pTexture2D = pD3DTex2D;
        pbsgtex->uiMinLOD = 0;
        pbsgtex->pUAView = nullptr;
        D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
        BSmemset(&SRVDesc, 0, sizeof(SRVDesc));
        SRVDesc.Format = arDesc.Format;
        SRVDesc.ViewDimension =
            (arDesc.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE) > 0 ? D3D11_SRV_DIMENSION_TEXTURECUBEARRAY : D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        SRVDesc.Texture2DArray.MipLevels = arDesc.MipLevels;
        SRVDesc.Texture2DArray.ArraySize = (arDesc.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE) ? arDesc.ArraySize / 6 : arDesc.ArraySize;
        pDevice->CreateShaderResourceView(pD3DTex2D, &SRVDesc, &pbsgtex->pSRView);
    }
    return pbsgtex;
}

Texture *Renderer::CreateTextureArrayEmpty(const TextureHeader &arHeader, unsigned int auiSliceCount, unsigned int auiMipCount) {
    Texture *pbsgtex = nullptr;

    if (auiSliceCount) {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = arHeader.uiWidth;
        desc.Height = arHeader.uiHeight;
        desc.MipLevels = auiMipCount;
        desc.ArraySize = auiSliceCount * ((arHeader.uiFlags & 1) ? 6 : 1);
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = (arHeader.uiFlags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
        desc.Format = static_cast<DXGI_FORMAT>(arHeader.uiFormat);
        pbsgtex = CreateTextureArrayHelper(desc, arHeader);
    }
    return pbsgtex;
}

Texture *Renderer::CreateTextureArrayEmpty(const TextureHeader &arHeader, unsigned int auiSliceCount) {
    return CreateTextureArrayEmpty(arHeader, auiSliceCount, arHeader.uiMipCount);
}

Texture *Renderer::CreateTextureArrayEmpty(Texture *apTexture, unsigned int auiCount) {
    Texture *pTex2D = nullptr;
    if (auiCount) {
        D3D11_TEXTURE2D_DESC desc;
        apTexture->pTexture2D->GetDesc(&desc);
        desc.ArraySize *= auiCount;
        pTex2D = CreateTextureArrayHelper(desc, apTexture->Header);
    }
    return pTex2D;
}

Texture *Renderer::CreateTextureArrayEmpty(Texture *apTexture, unsigned int auiCount, unsigned int auiMipCount) {
    Texture *pTex2D = nullptr;
    if (auiCount) {
        D3D11_TEXTURE2D_DESC desc;
        apTexture->pTexture2D->GetDesc(&desc);
        desc.ArraySize *= auiCount;
        desc.MipLevels = auiMipCount;
        TextureHeader hdr = apTexture->Header;
        hdr.uiMipCount = auiMipCount;
        pTex2D = CreateTextureArrayHelper(desc, hdr);
    }
    return pTex2D;
}

void Renderer::AddTextureToArray(Texture *apSrcTexture, Texture *apDestTexture, unsigned int auiSlice) {
    ID3D11Texture2D *pD3DSrcTex2D = apSrcTexture->pTexture2D;
    ID3D11Texture2D *pD3DDestTex2D = apDestTexture->pTexture2D;
    D3D11_TEXTURE2D_DESC tdesc;
    pD3DDestTex2D->GetDesc(&tdesc);
    BSASSERT(5571, CheckCompatibleWithArray(apSrcTexture, apDestTexture), "The texture does not fit into the array.");
    unsigned int uisubcount = tdesc.MipLevels;
    unsigned int uidstIndex = auiSlice * uisubcount;
    if (tdesc.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE)
        uisubcount *= 6;
    Lock();
    for (unsigned int uiml = 0; uiml < uisubcount; ++uiml, ++uidstIndex)
        pContext->CopySubresourceRegion(pD3DDestTex2D, uidstIndex, 0, 0, 0, pD3DSrcTex2D, uiml, nullptr);
    Unlock();
}

bool Renderer::CreateStreamingTextureArraySlice(Texture *apTexture, const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc,
                                                BSTextureStreamer::ChunkReadDesc &arOutDesc, unsigned int auiSlice) {
    GetChunkSizes(arOutDesc.puiUncompressedSizesA, arInDesc.QChunkA(), arInDesc.ucChunkCount);
    arOutDesc.pDestinationBase = nullptr;
    arOutDesc.usChunkCount = arInDesc.ucChunkCount;
    arOutDesc.usDataFileIndex = arInDesc.ucDataFileIndex;

    unsigned int uilastChunk = arInDesc.ucChunkCount - 1;
    const unsigned int uilastMip = BSMIN(static_cast<unsigned int>(arInDesc.QChunkA()[uilastChunk].usMipLast), apTexture->Header.uiMipCount - 1u);
    while (uilastChunk > 0 && arInDesc.QChunkA()[uilastChunk - 1].usMipLast >= uilastMip)
        --uilastChunk;

    arOutDesc.usFirstDesiredChunk = 0;
    arOutDesc.usLastDesiredChunk = uilastChunk;
    return true;
}

void Renderer::RemoveTextureArraySlice(Texture *apTexture, unsigned int auiSlice) {}

void Renderer::RemoveTextureFromArray(unsigned int auiSlice) {}

bool CheckForAlphaInRow(const unsigned char *pixels, unsigned __int64 width) {
    bool bret = false;
    pixels += 3;
    const unsigned char *end = pixels + width * 4;
    for (; pixels < end && !bret; pixels += 4) {
        if (*pixels != 0xFF)
            bret = true;
    }
    return bret;
}

void SaveD3D11TextureToFile(ID3D11Texture2D *apTexture, const char *apFilename, TextureFileFormat eFormat, bool abSaveAlphaChannel,
                            bool abNoConversion) {
    DirectX::ScratchImage image;
    HRESULT hr = DirectX::CaptureTexture(pData->pDevice, pData->pContext, apTexture, image);
    wchar_t pfilenameW[260];
    mbstowcs(pfilenameW, apFilename, 260);

    const DirectX::Image *pimage = image.GetImage(0, 0, 0);

    // Alpha is only worth saving if it is not the same everywhere.
    if (abSaveAlphaChannel && pimage->format == DXGI_FORMAT_R8G8B8A8_UNORM) {
        abSaveAlphaChannel = false;
        const unsigned char *p = pimage->pixels;
        for (unsigned __int64 y = 0; y < pimage->height && !abSaveAlphaChannel; ++y) {
            abSaveAlphaChannel = CheckForAlphaInRow(p, pimage->width);
            p += pimage->rowPitch;
        }
    }

    DirectX::ScratchImage converted;
    if (!abNoConversion || eFormat != TEXTURE_FILE_FORMAT_DDS) {
        DirectX::Convert(*pimage, abSaveAlphaChannel ? DXGI_FORMAT_B8G8R8A8_UNORM : DXGI_FORMAT_B8G8R8X8_UNORM, DirectX::TEX_FILTER_DEFAULT, 0.0f,
                         converted);
        const DirectX::Image *pconvimage = converted.GetImage(0, 0, 0);
        pimage = pconvimage;
    }

    switch (eFormat) {
    case TEXTURE_FILE_FORMAT_TGA:
        hr = DirectX::SaveToTGAFile(*pimage, pfilenameW);
        break;
    case TEXTURE_FILE_FORMAT_DDS:
        hr = DirectX::SaveToDDSFile(*pimage, DirectX::DDS_FLAGS_NONE, pfilenameW);
        break;
    case TEXTURE_FILE_FORMAT_BMP:
        hr = DirectX::SaveToWICFile(*pimage, DirectX::WIC_FLAGS_NONE, DirectX::GetWICCodec(DirectX::WIC_CODEC_BMP), pfilenameW);
        break;
    case TEXTURE_FILE_FORMAT_JPG:
        hr = DirectX::SaveToWICFile(*pimage, DirectX::WIC_FLAGS_NONE, DirectX::GetWICCodec(DirectX::WIC_CODEC_JPEG), pfilenameW);
        break;
    case TEXTURE_FILE_FORMAT_PNG:
        hr = DirectX::SaveToWICFile(*pimage, DirectX::WIC_FLAGS_NONE, DirectX::GetWICCodec(DirectX::WIC_CODEC_PNG), pfilenameW);
        break;
    }
}

void Renderer::SaveRenderTargetToFile(unsigned int auiTarget, const char *apFilename, TextureFileFormat eFormat, bool abSaveAlphaChannel) {
    ID3D11Texture2D *ptex = Data.pRenderTargetsA[auiTarget].pTexture;
    Lock();
    SaveD3D11TextureToFile(ptex, apFilename, eFormat, abSaveAlphaChannel, false);
    Unlock();
}

void Renderer::SaveTextureToFile(Texture *apTexture, const char *apFilename, TextureFileFormat eFormat, bool abSaveAlphaChannel,
                                 bool abNoConversion) {
    ID3D11Resource *ptex;
    apTexture->pSRView->GetResource(&ptex);
    SaveD3D11TextureToFile(static_cast<ID3D11Texture2D *>(ptex), apFilename, eFormat, abSaveAlphaChannel, abNoConversion);
    ptex->Release();
}

}  // namespace BSGraphics

namespace BSGraphics { namespace {

void DebugPrintLastComError() {
    HRESULT err = HRESULT_FROM_WIN32(GetLastError());
    _com_error cerr(err);
    BSCoreMessage::DebugString("Last Win32 COM error: '%s'", cerr.ErrorMessage());
}

}}  // namespace BSGraphics

namespace BSGraphics {

Texture *Renderer::SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, Usage aeUsage) {
    if (!Data.pRenderTargetsA[auiTarget].pTexture)
        return nullptr;

    D3D11_TEXTURE2D_DESC desc;
    Data.pRenderTargetsA[auiTarget].pTexture->GetDesc(&desc);
    Texture *ptex = gRenderer.CreateTextureFromBuffer(desc.Width, desc.Height, nullptr, abForceSRGB, false, aeUsage, static_cast<Format>(desc.Format),
                                                      abMipMaps);
    if (aeUsage != USAGE_STAGING) {
        ID3D11Resource *presource;
        ptex->pSRView->GetResource(&presource);
        Lock();
        pContext->CopyResource(presource, Data.pRenderTargetsA[auiTarget].pTexture);
        Unlock();
        presource->Release();
    } else {
        Lock();
        pContext->CopyResource(ptex->pTexture2D, Data.pRenderTargetsA[auiTarget].pTexture);
        Unlock();
    }
    return ptex;
}

void Renderer::CopyRenderTargetToRenderTargetCopy(unsigned int auiTarget, unsigned int auiTargetCopy) {
    ID3D11Resource *presource;
    Data.pRenderTargetsA[auiTargetCopy].pSRView->GetResource(&presource);
    pContext->CopyResource(presource, Data.pRenderTargetsA[auiTarget].pTexture);
}

void Renderer::AliasRenderTarget(unsigned int auiTargetSrc, unsigned int auiTargetAlias) {}

void Renderer::CopyRenderTargetToTexture(unsigned int auiTarget, Texture *apTexture, bool abMipMaps, bool acceptSrgbConversion) {
    ID3D11Resource *presource;
    apTexture->pSRView->GetResource(&presource);
    if (abMipMaps)
        pContext->CopyResource(presource, Data.pRenderTargetsA[auiTarget].pTexture);
    else
        pContext->CopySubresourceRegion(presource, 0, 0, 0, 0, Data.pRenderTargetsA[auiTarget].pTexture, 0, nullptr);
}

void Renderer::CopyTexturesOffline(Texture *apDst, const unsigned int auiTextureCount, Texture **apSrc, const int *aiDstX, const int *aiDstY) {
    ID3D11Resource *pdst;
    apDst->pSRView->GetResource(&pdst);
    DirectX::ScratchImage dst;
    HRESULT hr = DirectX::CaptureTexture(Data.pDevice, Data.pContext, pdst, dst);
    const DirectX::Image *pdstmip0 = dst.GetImage(0, 0, 0);

    for (unsigned int ui = 0; ui < auiTextureCount; ++ui) {
        ID3D11Resource *psrc;
        apSrc[ui]->pSRView->GetResource(&psrc);
        DirectX::ScratchImage src;
        hr = DirectX::CaptureTexture(Data.pDevice, Data.pContext, psrc, src);
        const DirectX::Image *psrcmip0 = src.GetImage(0, 0, 0);

        unsigned int src_w, src_h;
        GetTextureDimensions(apSrc[ui], src_w, src_h);
        DirectX::Rect rect(0, 0, src_w, src_h);

        hr = DirectX::CopyRectangle(*psrcmip0, rect, *pdstmip0, DirectX::TEX_FILTER_POINT, aiDstX[ui], aiDstY[ui]);
        BSASSERT(5903, SUCCEEDED(hr), "Cannot copy the texture.");

        psrc->Release();
    }

    ID3D11Resource *pnewTex = nullptr;
    hr = DirectX::CreateTexture(Data.pDevice, pdstmip0, 1, dst.GetMetadata(), &pnewTex);
    BSASSERT(5911, SUCCEEDED(hr), "Cannot create the texture.");

    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
    BSmemset(&SRVDesc, 0, sizeof(SRVDesc));
    SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    SRVDesc.Texture2D.MipLevels = 1;
    hr = pDevice->CreateShaderResourceView(pnewTex, &SRVDesc, &apDst->pSRView);

    pnewTex->Release();
    pdst->Release();
}

void Renderer::GenerateMipsForRenderTarget(unsigned int auiTarget) {
    pContext->GenerateMips(Data.pRenderTargetsA[auiTarget].pSRView);
}

#ifdef BETAVERSION
long Include::Close(const void *apData) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(const_cast<void *>(apData));
    return 0;
}
#endif

unsigned __int64 GetShaderDesc(ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc) {
    bool bhasattrib[10];
    ourMemset(bhasattrib, 0, sizeof(bhasattrib));

    // What each input of a shader needs of the description of the vertices: the offset, and a bit for each of the two streams.
    struct Semantic {
        const char *pName;
        unsigned int uiIndex;
        unsigned __int64 uiMask;
    };
    const Semantic semantics[10] = {
        { "POSITION", 0, 0x0040100000000000 },
        { "TEXCOORD", 0, 0x0080200000000F00 },
        { "TEXCOORD", 1, 0x010040000000F000 },
        { "NORMAL", 0, 0x02008000000F0000 },
        { "BINORMAL", 0, 0x0401000000F00000 },
        { "COLOR", 0, 0x080200000F000000 },
        { "BLENDWEIGHT", 0, 0x10040000F0000000 },
        { "TEXCOORD", 3, 0x2008000F00000000 },
        { "TEXCOORD", 2, 0x401000F000000000 },
        { "TEXCOORD", 4, 0x80200F0000000000 },
    };

    for (unsigned int i = 0; i < aShaderDesc.InputParameters; i++) {
        D3D11_SIGNATURE_PARAMETER_DESC desc;
        apReflect->GetInputParameterDesc(i, &desc);
        for (unsigned int j = 0; j < 10; j++) {
            if (BSstrcmp(desc.SemanticName, semantics[j].pName) == 0 && desc.SemanticIndex == semantics[j].uiIndex) {
                bhasattrib[j] = true;
                break;
            }
        }
    }

    if (bhasattrib[7])
        bhasattrib[8] = false;

    unsigned __int64 uishaderDesc = 0xFF;
    for (unsigned int i = 0; i < 10; i++) {
        if (bhasattrib[i])
            uishaderDesc |= semantics[i].uiMask;
    }
    return uishaderDesc;
}

void PatchConstantTable(VertexShader *apShader) {
}

void CreateConstantTable(VertexShader *apShader, ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc, unsigned int auiConstantCount,
                         const char *(*apConstantNameFunc)(unsigned int)) {
    ID3D11ShaderReflectionConstantBuffer *pcb[3] = { nullptr, nullptr, nullptr };
    for (unsigned int i = 0; i < aShaderDesc.ConstantBuffers; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        prefl->GetDesc(&desc);
        if (BSstrncmp("PerTechnique", desc.Name, 10) == 0)
            pcb[0] = prefl;
        if (BSstrncmp("PerMaterial", desc.Name, 10) == 0)
            pcb[1] = prefl;
        if (BSstrncmp("PerGeometry", desc.Name, 10) == 0)
            pcb[2] = prefl;
    }

    BSmemset(apShader->ConstantTable, 0xFF, sizeof(apShader->ConstantTable));
    for (unsigned int i = 0; i < 3; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = pcb[i];
        if (prefl) {
            D3D11_SHADER_BUFFER_DESC desc;
            prefl->GetDesc(&desc);
            for (unsigned int ui = 0; ui < desc.Variables; ui++) {
                ID3D11ShaderReflectionVariable *pvar = prefl->GetVariableByIndex(ui);
                D3D11_SHADER_VARIABLE_DESC vardesc;
                pvar->GetDesc(&vardesc);
                unsigned int uiindex = 0;
                for (; uiindex < auiConstantCount; uiindex++) {
                    if (BSstrcmp(apConstantNameFunc(uiindex), vardesc.Name) == 0)
                        break;
                }
                if (uiindex < auiConstantCount && (vardesc.uFlags & D3D_SVF_USED))
                    apShader->ConstantTable[uiindex] = static_cast<unsigned char>(vardesc.StartOffset / 4);
            }
            apShader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>((desc.Size + 15) / 16));
        } else {
            apShader->ConstantBuffers[i].pBuffer = nullptr;
        }
    }
}

void CreateShaderCache(const char *apFilename, unsigned int auiID, VertexShader *apShader) {
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.vsc", apFilename, auiID);
        void *hFile = BSCreateFile(pcachefilename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(VertexShader);
            DWORD uibytesWritten;
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, nullptr);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, nullptr);
            CloseHandle(hFile);
        }
    }
}

void *IsCacheFileValid(const char *apCacheFilename, const char *apShaderFilename) {
    void *hfileCache = BSCreateFile(apCacheFilename, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hfileCache != INVALID_HANDLE_VALUE) {
        void *hfileShader = BSCreateFile(apShaderFilename, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hfileShader != INVALID_HANDLE_VALUE) {
            BY_HANDLE_FILE_INFORMATION cacheinfo;
            BY_HANDLE_FILE_INFORMATION shaderinfo;
            GetFileInformationByHandle(hfileCache, &cacheinfo);
            GetFileInformationByHandle(hfileShader, &shaderinfo);
            if (CompareFileTime(&shaderinfo.ftLastWriteTime, &cacheinfo.ftLastWriteTime) == 1) {
                CloseHandle(hfileCache);
                hfileCache = INVALID_HANDLE_VALUE;
            }
            CloseHandle(hfileShader);
        }
    }
    return hfileCache;
}

VertexShader *CreateVertexShaderFromCache(const char *apFilename, const char *apShadername, unsigned int auiID) {
    VertexShader *pshader = nullptr;
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        char pshaderfilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.vsc", apShadername, auiID);
        BSsprintf(pshaderfilename, sizeof(pshaderfilename), "Data/Shaders/%s", apFilename);
        void *hFile = IsCacheFileValid(pcachefilename, pshaderfilename);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = 0;
            DWORD uibytesRead;
            BOOL bsuccess = ReadFile(hFile, &uisize, sizeof(uisize), &uibytesRead, nullptr);
            if (bsuccess && uibytesRead == sizeof(uisize)) {
                pshader = static_cast<VertexShader *>(AllocateUCodeBuffer(uisize));
                bsuccess = ReadFile(hFile, pshader, uisize, &uibytesRead, nullptr);
                if (bsuccess && uibytesRead == uisize) {
                    pDevice->CreateVertexShader(pshader->GetByteCodeBuffer(), pshader->uiByteCodeSize, nullptr, &pshader->pShader);
                } else {
                    MemoryManager::Instance().Deallocate(pshader);
                    pshader = nullptr;
                }
            }
            CloseHandle(hFile);
        }
    }
    return pshader;
}

VertexShader *Renderer::CreateVertexShaderFromBuffer(const void *apBuffer, unsigned __int64 auiBufferSize, unsigned int auiID,
                                                     unsigned __int64 auiShaderDesc, unsigned char *apConstantBuffer, unsigned char *apConstantTable) {
    VertexShader *pshader = nullptr;
    if (apBuffer && auiBufferSize) {
        pshader = static_cast<VertexShader *>(AllocateUCodeBuffer(static_cast<unsigned int>(auiBufferSize + sizeof(VertexShader))));
        pshader->uiByteCodeSize = static_cast<unsigned int>(auiBufferSize);
        BSmemcpy(pshader->GetByteCodeBuffer(), auiBufferSize, apBuffer, auiBufferSize);
        pshader->uiID = auiID;
        pshader->uiShaderDesc = auiShaderDesc;
        if (apConstantTable)
            BSmemcpy(pshader->ConstantTable, sizeof(pshader->ConstantTable), apConstantTable, sizeof(pshader->ConstantTable));
        else
            BSmemset(pshader->ConstantTable, 0, sizeof(pshader->ConstantTable));

        if (apConstantBuffer) {
            if (apConstantBuffer[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffer[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = VS_CB_SCRATCH;
            }
            if (apConstantBuffer[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffer[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = VS_CB_SCRATCH;
            }
            if (apConstantBuffer[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffer[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = VS_CB_SCRATCH;
            }
        } else {
            pshader->ConstantBuffers[0].pBuffer = nullptr;
            pshader->ConstantBuffers[0].pData = VS_CB_SCRATCH;
            pshader->ConstantBuffers[1].pBuffer = nullptr;
            pshader->ConstantBuffers[1].pData = VS_CB_SCRATCH;
            pshader->ConstantBuffers[2].pBuffer = nullptr;
            pshader->ConstantBuffers[2].pData = VS_CB_SCRATCH;
        }

        pDevice->CreateVertexShader(apBuffer, auiBufferSize, nullptr, &pshader->pShader);
    }
    return pshader;
}

VertexShader *Renderer::CreateVertexShaderFromStream(BSIStream *apStream) {
    VertexShader *pshader = nullptr;
    if (apStream->QValid()) {
        unsigned int uicheck;
        *apStream >> uicheck;
        if (uicheck == 0x11223344) {
            unsigned int uibcSize;
            *apStream >> uibcSize;
            pshader = static_cast<VertexShader *>(AllocateUCodeBuffer(uibcSize + sizeof(VertexShader)));
            pshader->uiByteCodeSize = uibcSize;
            *apStream >> pshader->uiID;
            *apStream >> pshader->uiShaderDesc;
            apStream->Read(pshader->ConstantTable, sizeof(pshader->ConstantTable));
            unsigned char constantBuffers[4];
            apStream->Read(constantBuffers, sizeof(constantBuffers));
            apStream->Read(pshader->GetByteCodeBuffer(), uibcSize);

            if (constantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = VS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = VS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = VS_CB_SCRATCH;
            }

            pDevice->CreateVertexShader(pshader->GetByteCodeBuffer(), uibcSize, nullptr, &pshader->pShader);
        }
    }
    return pshader;
}

void PatchConstantTable(HullShader *apShader) {
}

void CreateConstantTable(HullShader *apShader, ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc, unsigned int auiConstantCount,
                         const char *(*apConstantNameFunc)(unsigned int)) {
    ID3D11ShaderReflectionConstantBuffer *pcb[3] = { nullptr, nullptr, nullptr };
    for (unsigned int i = 0; i < aShaderDesc.ConstantBuffers; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        prefl->GetDesc(&desc);
        if (BSstrncmp("PerTechnique", desc.Name, 10) == 0)
            pcb[0] = prefl;
        if (BSstrncmp("PerMaterial", desc.Name, 10) == 0)
            pcb[1] = prefl;
        if (BSstrncmp("PerGeometry", desc.Name, 10) == 0)
            pcb[2] = prefl;
    }

    BSmemset(apShader->ConstantTable, 0xFF, sizeof(apShader->ConstantTable));
    for (unsigned int i = 0; i < 3; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = pcb[i];
        if (prefl) {
            D3D11_SHADER_BUFFER_DESC desc;
            prefl->GetDesc(&desc);
            for (unsigned int ui = 0; ui < desc.Variables; ui++) {
                ID3D11ShaderReflectionVariable *pvar = prefl->GetVariableByIndex(ui);
                D3D11_SHADER_VARIABLE_DESC vardesc;
                pvar->GetDesc(&vardesc);
                unsigned int uiindex = 0;
                for (; uiindex < auiConstantCount; uiindex++) {
                    if (BSstrcmp(apConstantNameFunc(uiindex), vardesc.Name) == 0)
                        break;
                }
                if (uiindex < auiConstantCount && (vardesc.uFlags & D3D_SVF_USED))
                    apShader->ConstantTable[uiindex] = static_cast<unsigned char>(vardesc.StartOffset / 4);
            }
            apShader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>((desc.Size + 15) / 16));
        } else {
            apShader->ConstantBuffers[i].pBuffer = nullptr;
        }
    }
}

void CreateShaderCache(const char *apFilename, unsigned int auiID, HullShader *apShader) {
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.hsc", apFilename, auiID);
        void *hFile = BSCreateFile(pcachefilename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(HullShader);
            DWORD uibytesWritten;
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, nullptr);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, nullptr);
            CloseHandle(hFile);
        }
    }
}

HullShader *CreateHullShaderFromCache(const char *apFilename, const char *apShadername, unsigned int auiID) {
    HullShader *pshader = nullptr;
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        char pshaderfilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.hsc", apShadername, auiID);
        BSsprintf(pshaderfilename, sizeof(pshaderfilename), "Data/Shaders/%s", apFilename);
        void *hFile = IsCacheFileValid(pcachefilename, pshaderfilename);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = 0;
            DWORD uibytesRead;
            BOOL bsuccess = ReadFile(hFile, &uisize, sizeof(uisize), &uibytesRead, nullptr);
            if (bsuccess && uibytesRead == sizeof(uisize)) {
                pshader = static_cast<HullShader *>(AllocateUCodeBuffer(uisize));
                bsuccess = ReadFile(hFile, pshader, uisize, &uibytesRead, nullptr);
                if (bsuccess && uibytesRead == uisize) {
                    pDevice->CreateHullShader(pshader->GetByteCodeBuffer(), pshader->uiByteCodeSize, nullptr, &pshader->pShader);
                } else {
                    MemoryManager::Instance().Deallocate(pshader);
                    pshader = nullptr;
                }
            }
            CloseHandle(hFile);
        }
    }
    return pshader;
}

HullShader *Renderer::CreateHullShaderFromStream(BSIStream *apStream) {
    HullShader *pshader = nullptr;
    if (apStream->QValid()) {
        unsigned int uicheck;
        *apStream >> uicheck;
        if (uicheck == 0x11223344) {
            unsigned int uibcSize;
            *apStream >> uibcSize;
            pshader = static_cast<HullShader *>(AllocateUCodeBuffer(uibcSize + sizeof(HullShader)));
            pshader->uiByteCodeSize = uibcSize;
            *apStream >> pshader->uiID;
            *apStream >> pshader->uiShaderDesc;
            apStream->Read(pshader->ConstantTable, sizeof(pshader->ConstantTable));
            unsigned char constantBuffers[4];
            apStream->Read(constantBuffers, sizeof(constantBuffers));
            apStream->Read(pshader->GetByteCodeBuffer(), uibcSize);

            if (constantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = HS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = HS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = HS_CB_SCRATCH;
            }

            pDevice->CreateHullShader(pshader->GetByteCodeBuffer(), uibcSize, nullptr, &pshader->pShader);
        }
    }
    return pshader;
}

void PatchConstantTable(DomainShader *apShader) {
}

void CreateConstantTable(DomainShader *apShader, ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc, unsigned int auiConstantCount,
                         const char *(*apConstantNameFunc)(unsigned int)) {
    ID3D11ShaderReflectionConstantBuffer *pcb[3] = { nullptr, nullptr, nullptr };
    for (unsigned int i = 0; i < aShaderDesc.ConstantBuffers; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        prefl->GetDesc(&desc);
        if (BSstrncmp("PerTechnique", desc.Name, 10) == 0)
            pcb[0] = prefl;
        if (BSstrncmp("PerMaterial", desc.Name, 10) == 0)
            pcb[1] = prefl;
        if (BSstrncmp("PerGeometry", desc.Name, 10) == 0)
            pcb[2] = prefl;
    }

    BSmemset(apShader->ConstantTable, 0xFF, sizeof(apShader->ConstantTable));
    for (unsigned int i = 0; i < 3; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = pcb[i];
        if (prefl) {
            D3D11_SHADER_BUFFER_DESC desc;
            prefl->GetDesc(&desc);
            for (unsigned int ui = 0; ui < desc.Variables; ui++) {
                ID3D11ShaderReflectionVariable *pvar = prefl->GetVariableByIndex(ui);
                D3D11_SHADER_VARIABLE_DESC vardesc;
                pvar->GetDesc(&vardesc);
                unsigned int uiindex = 0;
                for (; uiindex < auiConstantCount; uiindex++) {
                    if (BSstrcmp(apConstantNameFunc(uiindex), vardesc.Name) == 0)
                        break;
                }
                if (uiindex < auiConstantCount && (vardesc.uFlags & D3D_SVF_USED))
                    apShader->ConstantTable[uiindex] = static_cast<unsigned char>(vardesc.StartOffset / 4);
            }
            apShader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>((desc.Size + 15) / 16));
        } else {
            apShader->ConstantBuffers[i].pBuffer = nullptr;
        }
    }
}

void CreateShaderCache(const char *apFilename, unsigned int auiID, DomainShader *apShader) {
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.dsc", apFilename, auiID);
        void *hFile = BSCreateFile(pcachefilename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(DomainShader);
            DWORD uibytesWritten;
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, nullptr);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, nullptr);
            CloseHandle(hFile);
        }
    }
}

DomainShader *CreateDomainShaderFromCache(const char *apFilename, const char *apShadername, unsigned int auiID) {
    DomainShader *pshader = nullptr;
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        char pshaderfilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.dsc", apShadername, auiID);
        BSsprintf(pshaderfilename, sizeof(pshaderfilename), "Data/Shaders/%s", apFilename);
        void *hFile = IsCacheFileValid(pcachefilename, pshaderfilename);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = 0;
            DWORD uibytesRead;
            BOOL bsuccess = ReadFile(hFile, &uisize, sizeof(uisize), &uibytesRead, nullptr);
            if (bsuccess && uibytesRead == sizeof(uisize)) {
                pshader = static_cast<DomainShader *>(AllocateUCodeBuffer(uisize));
                bsuccess = ReadFile(hFile, pshader, uisize, &uibytesRead, nullptr);
                if (bsuccess && uibytesRead == uisize) {
                    pDevice->CreateDomainShader(pshader->GetByteCodeBuffer(), pshader->uiByteCodeSize, nullptr, &pshader->pShader);
                } else {
                    MemoryManager::Instance().Deallocate(pshader);
                    pshader = nullptr;
                }
            }
            CloseHandle(hFile);
        }
    }
    return pshader;
}

DomainShader *Renderer::CreateDomainShaderFromStream(BSIStream *apStream) {
    DomainShader *pshader = nullptr;
    if (apStream->QValid()) {
        unsigned int uicheck;
        *apStream >> uicheck;
        if (uicheck == 0x11223344) {
            unsigned int uibcSize;
            *apStream >> uibcSize;
            pshader = static_cast<DomainShader *>(AllocateUCodeBuffer(uibcSize + sizeof(DomainShader)));
            pshader->uiByteCodeSize = uibcSize;
            *apStream >> pshader->uiID;
            *apStream >> pshader->uiShaderDesc;
            apStream->Read(pshader->ConstantTable, sizeof(pshader->ConstantTable));
            unsigned char constantBuffers[4];
            apStream->Read(constantBuffers, sizeof(constantBuffers));
            apStream->Read(pshader->GetByteCodeBuffer(), uibcSize);

            if (constantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = DS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = DS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = DS_CB_SCRATCH;
            }

            pDevice->CreateDomainShader(pshader->GetByteCodeBuffer(), uibcSize, nullptr, &pshader->pShader);
        }
    }
    return pshader;
}

void CreateConstantTable(ComputeShader *apShader, ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc, unsigned int auiConstantCount,
                         const char *(*apConstantNameFunc)(unsigned int)) {
    ID3D11ShaderReflectionConstantBuffer *pcb[3] = { nullptr, nullptr, nullptr };
    for (unsigned int i = 0; i < aShaderDesc.ConstantBuffers; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        prefl->GetDesc(&desc);
        if (BSstrncmp("PerTechnique", desc.Name, 10) == 0)
            pcb[0] = prefl;
        if (BSstrncmp("PerMaterial", desc.Name, 10) == 0)
            pcb[1] = prefl;
        if (BSstrncmp("PerGeometry", desc.Name, 10) == 0)
            pcb[2] = prefl;
    }

    BSmemset(apShader->ConstantTable, 0xFF, sizeof(apShader->ConstantTable));
    for (unsigned int i = 0; i < 3; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = pcb[i];
        if (prefl) {
            D3D11_SHADER_BUFFER_DESC desc;
            prefl->GetDesc(&desc);
            for (unsigned int ui = 0; ui < desc.Variables; ui++) {
                ID3D11ShaderReflectionVariable *pvar = prefl->GetVariableByIndex(ui);
                D3D11_SHADER_VARIABLE_DESC vardesc;
                pvar->GetDesc(&vardesc);
                unsigned int uiindex = 0;
                for (; uiindex < auiConstantCount; uiindex++) {
                    if (BSstrcmp(apConstantNameFunc(uiindex), vardesc.Name) == 0)
                        break;
                }
                if (uiindex < auiConstantCount && (vardesc.uFlags & D3D_SVF_USED))
                    apShader->ConstantTable[uiindex] = static_cast<unsigned char>(vardesc.StartOffset / 4);
            }
            apShader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>((desc.Size + 15) / 16));
        } else {
            apShader->ConstantBuffers[i].pBuffer = nullptr;
        }
    }
}

void CreateShaderCache(const char *apFilename, unsigned int auiID, ComputeShader *apShader) {
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.csc", apFilename, auiID);
        void *hFile = BSCreateFile(pcachefilename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = apShader->uiByteCodeSize + sizeof(ComputeShader);
            DWORD uibytesWritten;
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, nullptr);
            WriteFile(hFile, apShader, uisize, &uibytesWritten, nullptr);
            CloseHandle(hFile);
        }
    }
}

void PatchConstantTable(ComputeShader *apShader) {
}

ComputeShader *CreateComputeShaderFromCache(const char *apFilename, const char *apShadername, unsigned int auiID) {
    ComputeShader *pshader = nullptr;
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        char pshaderfilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.csc", apShadername, auiID);
        BSsprintf(pshaderfilename, sizeof(pshaderfilename), "Data/Shaders/%s", apFilename);
        void *hFile = IsCacheFileValid(pcachefilename, pshaderfilename);
        if (hFile != INVALID_HANDLE_VALUE) {
            unsigned int uisize = 0;
            DWORD uibytesRead;
            BOOL bsuccess = ReadFile(hFile, &uisize, sizeof(uisize), &uibytesRead, nullptr);
            if (bsuccess && uibytesRead == sizeof(uisize)) {
                pshader = static_cast<ComputeShader *>(AllocateUCodeBuffer(uisize));
                bsuccess = ReadFile(hFile, pshader, uisize, &uibytesRead, nullptr);
                if (bsuccess && uibytesRead == uisize) {
                    pDevice->CreateComputeShader(pshader->GetByteCodeBuffer(), pshader->uiByteCodeSize, nullptr, &pshader->pShader);
                } else {
                    MemoryManager::Instance().Deallocate(pshader);
                    pshader = nullptr;
                }
            }
            CloseHandle(hFile);
        }
    }
    return pshader;
}

ComputeShader *Renderer::CreateComputeShaderFromStream(BSIStream *apStream) {
    ComputeShader *pshader = nullptr;
    if (apStream->QValid()) {
        unsigned int uicheck;
        *apStream >> uicheck;
        if (uicheck == 0x11223344) {
            unsigned int uibcSize;
            *apStream >> uibcSize;
            pshader = static_cast<ComputeShader *>(AllocateUCodeBuffer(uibcSize + sizeof(ComputeShader)));
            pshader->uiByteCodeSize = uibcSize;
            *apStream >> pshader->uiID;
            *apStream >> pshader->uiShaderDesc;
            apStream->Read(pshader->ConstantTable, sizeof(pshader->ConstantTable));
            unsigned char constantBuffers[4];
            apStream->Read(constantBuffers, sizeof(constantBuffers));
            apStream->Read(pshader->GetByteCodeBuffer(), uibcSize);

            if (constantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = CS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = CS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = CS_CB_SCRATCH;
            }

            pDevice->CreateComputeShader(pshader->GetByteCodeBuffer(), uibcSize, nullptr, &pshader->pShader);
        }
    }
    return pshader;
}

void Renderer::DestroyShader(VertexShader *apShader) {
    if (apShader->pShader)
        apShader->pShader->Release();
}

void Renderer::DestroyShader(HullShader *apShader) {
    if (apShader->pShader)
        apShader->pShader->Release();
}

void Renderer::DestroyShader(DomainShader *apShader) {
    if (apShader->pShader)
        apShader->pShader->Release();
}

void Renderer::DestroyShader(PixelShader *apShader) {
    if (apShader->pShader)
        apShader->pShader->Release();
}

void Renderer::DestroyShader(ComputeShader *apShader) {
    if (apShader->pShader)
        apShader->pShader->Release();
}

void Renderer::SetShaders(VertexShader *apVShader, HullShader *apHShader, DomainShader *apDShader, PixelShader *apPShader) {
    RendererShadowState &rshadowState = GetRendererShadowState();
    if (apVShader != rshadowState.pCurrentVertexShader) {
        pContext->VSSetShader(apVShader ? apVShader->pShader : nullptr, nullptr, 0);
        rshadowState.pCurrentVertexShader = apVShader;
        rshadowState.SetDirty(DIRTY_VERTEX_DESC);
    }
    if (apHShader != rshadowState.pCurrentHullShader) {
        pContext->HSSetShader(apHShader ? apHShader->pShader : nullptr, nullptr, 0);
        rshadowState.pCurrentHullShader = apHShader;
    }
    if (apDShader != rshadowState.pCurrentDomainShader) {
        pContext->DSSetShader(apDShader ? apDShader->pShader : nullptr, nullptr, 0);
        rshadowState.pCurrentDomainShader = apDShader;
    }
    if (apPShader != rshadowState.pCurrentPixelShader) {
        pContext->PSSetShader(apPShader ? apPShader->pShader : nullptr, nullptr, 0);
        rshadowState.pCurrentPixelShader = apPShader;
    }

    // Tessellation takes patches.
    if (apHShader || apDShader) {
        if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
            rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST;
            rshadowState.SetDirty(DIRTY_TOPOLOGY);
        }
    } else {
        if (rshadowState.eTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
            rshadowState.eTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
            rshadowState.SetDirty(DIRTY_TOPOLOGY);
        }
    }
}

void Renderer::ClearPixelShader() {
    pContext->PSSetShader(nullptr, nullptr, 0);
}

void Renderer::ClearComputeShader() {
    pContext->CSSetShader(nullptr, nullptr, 0);
}

void Renderer::RunComputeShader(ComputeShader *apShader, unsigned int auiThreadGroupsX, unsigned int auiThreadGroupsY,
                                unsigned int auiThreadGroupsZ) {
    SetDirtyStates(false, true);
    pContext->CSSetShader(apShader->pShader, nullptr, 0);
    pContext->CSSetConstantBuffers(0, 1, &GetComputeConstantBuffer());
    pContext->Dispatch(auiThreadGroupsX, auiThreadGroupsY, auiThreadGroupsZ);
}

void PatchConstantTable(PixelShader *apShader) {
}

void CreateConstantTable(PixelShader *apShader, ID3D11ShaderReflection *apReflect, const D3D11_SHADER_DESC &aShaderDesc, unsigned int auiConstantCount,
                         const char *(*apConstantNameFunc)(unsigned int)) {
    ID3D11ShaderReflectionConstantBuffer *pcb[3] = { nullptr, nullptr, nullptr };
    for (unsigned int i = 0; i < aShaderDesc.ConstantBuffers; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = apReflect->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC desc;
        prefl->GetDesc(&desc);
        if (BSstrncmp("PerTechnique", desc.Name, 10) == 0)
            pcb[0] = prefl;
        if (BSstrncmp("PerMaterial", desc.Name, 10) == 0)
            pcb[1] = prefl;
        if (BSstrncmp("PerGeometry", desc.Name, 10) == 0)
            pcb[2] = prefl;
    }

    BSmemset(apShader->ConstantTable, 0xFF, sizeof(apShader->ConstantTable));
    for (unsigned int i = 0; i < 3; i++) {
        ID3D11ShaderReflectionConstantBuffer *prefl = pcb[i];
        if (prefl) {
            D3D11_SHADER_BUFFER_DESC desc;
            prefl->GetDesc(&desc);
            for (unsigned int ui = 0; ui < desc.Variables; ui++) {
                ID3D11ShaderReflectionVariable *pvar = prefl->GetVariableByIndex(ui);
                D3D11_SHADER_VARIABLE_DESC vardesc;
                pvar->GetDesc(&vardesc);
                unsigned int uiinstance = 0;
                for (unsigned int uiindex = 0; uiindex < auiConstantCount; uiindex++) {
                    if (BSstrncmp(apConstantNameFunc(uiindex), vardesc.Name, BSstrlen(vardesc.Name)) == 0 && (vardesc.uFlags & D3D_SVF_USED)) {
                        apShader->ConstantTable[uiindex] = static_cast<unsigned char>(vardesc.StartOffset / 4 + uiinstance * 4);
                        uiinstance++;
                    }
                }
            }
            apShader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>((desc.Size + 15) / 16));
        } else {
            apShader->ConstantBuffers[i].pBuffer = nullptr;
        }
    }
}

void CreateShaderCache(const char *apFilename, unsigned int auiID, PixelShader *apShader, ID3DBlob *apByteCode) {
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.psc", apFilename, auiID);
        void *hFile = BSCreateFile(pcachefilename, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile != INVALID_HANDLE_VALUE) {
            DWORD uibytesWritten;
            WriteFile(hFile, apShader, sizeof(PixelShader), &uibytesWritten, nullptr);
            unsigned int uisize = static_cast<unsigned int>(apByteCode->GetBufferSize());
            WriteFile(hFile, &uisize, sizeof(uisize), &uibytesWritten, nullptr);
            WriteFile(hFile, apByteCode->GetBufferPointer(), uisize, &uibytesWritten, nullptr);
            CloseHandle(hFile);
        }
    }
}

PixelShader *CreatePixelShader() {
    static PixelShader PixelShaderA[2048];
    static unsigned int uiCurrent;
    PixelShader *pret;
    if (uiCurrent < ARRAYSIZE(PixelShaderA))
        pret = &PixelShaderA[uiCurrent];
    else
        pret = new PixelShader;
    uiCurrent++;
    return pret;
}

PixelShader *CreatePixelShaderFromCache(const char *apFilename, const char *apShadername, unsigned int auiID) {
    PixelShader *pshader = nullptr;
    if (bShaderCache.Bool()) {
        char pcachefilename[260];
        char pshaderfilename[260];
        BSsprintf(pcachefilename, sizeof(pcachefilename), "Data/ShaderCache/%s%X.psc", apShadername, auiID);
        BSsprintf(pshaderfilename, sizeof(pshaderfilename), "Data/Shaders/%s", apFilename);
        void *hFile = IsCacheFileValid(pcachefilename, pshaderfilename);
        if (hFile != INVALID_HANDLE_VALUE) {
            pshader = CreatePixelShader();
            DWORD uibytesRead;
            BOOL bsuccess = ReadFile(hFile, pshader, sizeof(PixelShader), &uibytesRead, nullptr);
            if (bsuccess && uibytesRead == sizeof(PixelShader)) {
                unsigned int uisize;
                bsuccess = ReadFile(hFile, &uisize, sizeof(uisize), &uibytesRead, nullptr);
                if (bsuccess && uibytesRead == sizeof(uisize)) {
                    void *pbuffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uisize, 8);
                    bsuccess = ReadFile(hFile, pbuffer, uisize, &uibytesRead, nullptr);
                    if (bsuccess && uibytesRead == uisize)
                        pDevice->CreatePixelShader(pbuffer, uisize, nullptr, &pshader->pShader);
                    else
                        pshader = nullptr;
                    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuffer);
                } else {
                    pshader = nullptr;
                }
            } else {
                pshader = nullptr;
            }
            CloseHandle(hFile);
        }
    }
    return pshader;
}

void Renderer::SetSRGB(TextureHeader &arHeader, bool abSRGB) {
    DXGI_FORMAT fmt = static_cast<DXGI_FORMAT>(arHeader.uiFormat);
    if (abSRGB) {
        fmt = MakeSRGB(fmt);
    } else {
        switch (fmt) {
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            fmt = DXGI_FORMAT_R8G8B8A8_UNORM;
            break;
        case DXGI_FORMAT_BC1_UNORM_SRGB:
            fmt = DXGI_FORMAT_BC1_UNORM;
            break;
        case DXGI_FORMAT_BC2_UNORM_SRGB:
            fmt = DXGI_FORMAT_BC2_UNORM;
            break;
        case DXGI_FORMAT_BC3_UNORM_SRGB:
            fmt = DXGI_FORMAT_BC3_UNORM;
            break;
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            fmt = DXGI_FORMAT_B8G8R8A8_UNORM;
            break;
        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            fmt = DXGI_FORMAT_B8G8R8X8_UNORM;
            break;
        case DXGI_FORMAT_BC7_UNORM_SRGB:
            fmt = DXGI_FORMAT_BC7_UNORM;
            break;
        }
    }
    arHeader.uiFormat = static_cast<unsigned char>(fmt);
}

PixelShader *Renderer::CreatePixelShaderFromBuffer(const void *apBuffer, unsigned __int64 auiBufferSize, unsigned int auiID,
                                                   unsigned char *apConstantBuffers, unsigned char *apConstantTable) {
    PixelShader *pshader = nullptr;
    if (apBuffer && auiBufferSize) {
        pshader = new PixelShader;
        pshader->uiID = auiID;
        if (apConstantTable)
            BSmemcpy(pshader->ConstantTable, sizeof(pshader->ConstantTable), apConstantTable, sizeof(pshader->ConstantTable));
        else
            BSmemset(pshader->ConstantTable, 0, sizeof(pshader->ConstantTable));

        if (apConstantBuffers) {
            if (apConstantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = PS_CB_SCRATCH;
            }
            if (apConstantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = PS_CB_SCRATCH;
            }
            if (apConstantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(apConstantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = PS_CB_SCRATCH;
            }
        } else {
            pshader->ConstantBuffers[0].pBuffer = nullptr;
            pshader->ConstantBuffers[0].pData = PS_CB_SCRATCH;
            pshader->ConstantBuffers[1].pBuffer = nullptr;
            pshader->ConstantBuffers[1].pData = PS_CB_SCRATCH;
            pshader->ConstantBuffers[2].pBuffer = nullptr;
            pshader->ConstantBuffers[2].pData = PS_CB_SCRATCH;
        }

        pDevice->CreatePixelShader(apBuffer, auiBufferSize, nullptr, &pshader->pShader);
    }
    return pshader;
}

PixelShader *Renderer::CreatePixelShaderFromStream(BSIStream *apStream) {
    PixelShader *pshader = nullptr;
    if (apStream->QValid()) {
        unsigned int uicheck;
        *apStream >> uicheck;
        if (uicheck == 0x11223344) {
            pshader = CreatePixelShader();
            unsigned int uibcSize;
            *apStream >> uibcSize;
            *apStream >> pshader->uiID;
            apStream->Read(pshader->ConstantTable, sizeof(pshader->ConstantTable));
            unsigned char constantBuffers[4];
            apStream->Read(constantBuffers, sizeof(constantBuffers));
            void *pbuffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uibcSize, 8);
            apStream->Read(pbuffer, uibcSize);

            if (constantBuffers[0]) {
                pshader->ConstantBuffers[0].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[0]));
            } else {
                pshader->ConstantBuffers[0].pBuffer = nullptr;
                pshader->ConstantBuffers[0].pData = PS_CB_SCRATCH;
            }
            if (constantBuffers[1]) {
                pshader->ConstantBuffers[1].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[1]));
            } else {
                pshader->ConstantBuffers[1].pBuffer = nullptr;
                pshader->ConstantBuffers[1].pData = PS_CB_SCRATCH;
            }
            if (constantBuffers[2]) {
                pshader->ConstantBuffers[2].pBuffer = reinterpret_cast<ID3D11Buffer *>(static_cast<unsigned __int64>(constantBuffers[2]));
            } else {
                pshader->ConstantBuffers[2].pBuffer = nullptr;
                pshader->ConstantBuffers[2].pData = PS_CB_SCRATCH;
            }

            pDevice->CreatePixelShader(pbuffer, uibcSize, nullptr, &pshader->pShader);
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuffer);
        }
    }
    return pshader;
}

void Renderer::RasterStateSetScissorRect(unsigned int auiLeft, unsigned int auiTop, unsigned int auiWidth, unsigned int auiHeight) {
    RECT rect;
    rect.left = auiLeft;
    rect.top = auiTop;
    rect.right = auiLeft + auiWidth;
    rect.bottom = auiTop + auiHeight;
    pContext->RSSetScissorRects(1, &rect);
}

OcclusionQuery OcclusionQueryA[256];
BSTLocklessQueue::PtrMultiProdCons<OcclusionQuery, 512, 0> OcclusionQueryPool;

void InitOcclusionQueries() {
    for (unsigned int i = 0; i < ARRAYSIZE(OcclusionQueryA); i++) {
        if (!OcclusionQueryA[i].pOcclusionQuery) {
            D3D11_QUERY_DESC queryDesc;
            queryDesc.Query = D3D11_QUERY_OCCLUSION;
            queryDesc.MiscFlags = 0;
            pDevice->CreateQuery(&queryDesc, &OcclusionQueryA[i].pOcclusionQuery);
            BSAtomicAssign(OcclusionQueryA[i].uiInUse, 0);
            OcclusionQueryPool.Add(&OcclusionQueryA[i]);
        }
    }
}

void ShutdownOcclusionQueries() {
    for (unsigned int i = 0; i < ARRAYSIZE(OcclusionQueryA); i++) {
        if (OcclusionQueryA[i].pOcclusionQuery)
            OcclusionQueryA[i].pOcclusionQuery->Release();
    }
}

OcclusionQuery *Renderer::CreateOcclusionQuery() {
    return OcclusionQueryPool.Next();
}

void Renderer::DestroyOcclusionQuery(OcclusionQuery *apQuery) {
    if (apQuery)
        OcclusionQueryPool.Add(apQuery);
}

void Renderer::BeginOcclusionQuery(OcclusionQuery *apQuery) {
    pContext->Begin(apQuery->pOcclusionQuery);
}

void Renderer::EndOcclusionQuery(OcclusionQuery *apQuery) {
    pContext->End(apQuery->pOcclusionQuery);
}

unsigned int Renderer::GetOcclusionQueryResults(OcclusionQuery *apQuery, bool abWait, bool abFlush) {
    // Waiting without a flush might never end.
    abFlush = abWait ? true : abFlush;
    unsigned int uigetDataFlag = abFlush ? 0 : D3D11_ASYNC_GETDATA_DONOTFLUSH;
    unsigned __int64 uiqueryData;
    HRESULT hres = pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), uigetDataFlag);
    while (abWait && hres != S_OK) {
        BSSleep(0);
        hres = pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), uigetDataFlag);
    }
    if (hres == S_OK)
        return static_cast<unsigned int>(uiqueryData);
    return 0xFFFFFFFF;
}

void Renderer::ResetState() {
    RendererShadowState &rshadowState = GetRendererShadowState();
    rshadowState.Invalidate();
    GetLastDrawCallRendererShadowState().Invalidate();
    rshadowState.bReadOnlyDepth = false;
    rshadowState.UsesVertexIndexBuffer = true;

    pContext->VSSetConstantBuffers(12, 1, &GetPerFrameConstantBuffer());
    pContext->VSSetConstantBuffers(13, 1, &GetInstanceTransformConstantBuffer());
    pContext->PSSetConstantBuffers(12, 1, &GetPerFrameConstantBuffer());
    pContext->PSSetConstantBuffers(13, 1, &GetInstanceTransformConstantBuffer());
    pContext->DSSetConstantBuffers(12, 1, &GetPerFrameConstantBuffer());
    pContext->CSSetConstantBuffers(0, 1, &GetComputeConstantBuffer());
    pContext->CSSetConstantBuffers(12, 1, &GetPerFrameConstantBuffer());

    AlphaBlendStateSetMode(ALPHA_BLEND_MODE_DISABLED);
    AlphaBlendStateSetAlphaToCoverage(ALPHA_BLEND_ALPHA_TO_COVERAGE_DISABLED);
    AlphaBlendStateSetWriteMode(ALPHA_BLEND_WRITE_MODE_RGB);
    DepthStencilStateSetDepthMode(DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE);
    DepthStencilStateSetStencilMode(DEPTH_STENCIL_STENCIL_MODE_DISABLED, 0xFF);
    RasterStateSetFillMode(RASTER_STATE_FILL_MODE_SOLID);
    RasterStateSetCullMode(RASTER_STATE_CULL_MODE_BACK);
    RasterStateSetDepthBias(RASTER_STATE_DEPTHBIAS_MODE_NONE);
    RasterStateSetScissorMode(RASTER_STATE_SCISSOR_MODE_DISABLED);
}

ID3D11Texture2D *Renderer::GetScaleformTextureType(Texture *apTexture) {
    ID3D11Resource *ptex;
    apTexture->pSRView->GetResource(&ptex);
    return static_cast<ID3D11Texture2D *>(ptex);
}

ID3D11Texture2D *Renderer::GetScaleformTextureTypeFromRenderTarget(unsigned int auiTarget) {
    return Data.pRenderTargetsA[auiTarget].pTexture;
}

ID3D11View *Renderer::GetScaleformDepthSurfaceType(unsigned int auiTarget) {
    return Data.pDepthStencilTargetsA[auiTarget].pDSView[0];
}

ID3D11View *Renderer::GetScaleformSurfaceType(unsigned int auiTarget) {
    return Data.pRenderTargetsA[auiTarget].pRTView;
}

void Renderer::GetScaleformRendererParameters(ScaleformRendererParameters &aRendererParameters) {
    aRendererParameters.pD3DDevice = Data.pDevice;
    aRendererParameters.pDeviceContext = Data.pContext;
}

ID3D11InputLayout *CreateInputLayout(unsigned __int64 auiVertexDesc) {
    D3D11_INPUT_ELEMENT_DESC elements[16];

    // The position has full precision when it comes from a stream of its own.
    elements[0].SemanticName = "POSITION";
    elements[0].SemanticIndex = 0;
    elements[0].Format =
        BSGeometry::CalculateVertexAttributeStreamExt(auiVertexDesc, 0) ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R16G16B16A16_FLOAT;
    elements[0].InputSlot = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 0);
    elements[0].AlignedByteOffset = 0;
    elements[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    elements[0].InstanceDataStepRate = 0;
    unsigned int uicurElem = 1;

    unsigned int uistream;
    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 1);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 1);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 2);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 1;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 2);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 3);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "NORMAL";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 3);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 4);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "BINORMAL";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 4);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 5);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "COLOR";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 5);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 6);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "BLENDWEIGHT";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 6);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
        elements[uicurElem].SemanticName = "BLENDINDICES";
        elements[uicurElem].SemanticIndex = 0;
        elements[uicurElem].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 6) + 8;
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 7);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 3;
        elements[uicurElem].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 7);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 8);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 2;
        elements[uicurElem].Format = DXGI_FORMAT_R32_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 8);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[uicurElem].InstanceDataStepRate = 0;
        uicurElem++;
    }

    // The transform of an instance, and its color.
    uistream = BSGeometry::CalculateVertexAttributeStream(auiVertexDesc, 9);
    if (uistream != 0xFFFFFFFF) {
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 4;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 9);
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[uicurElem].InstanceDataStepRate = 1;
        uicurElem++;
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 5;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 9) + 8;
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[uicurElem].InstanceDataStepRate = 1;
        uicurElem++;
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 6;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 9) + 16;
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[uicurElem].InstanceDataStepRate = 1;
        uicurElem++;
        elements[uicurElem].SemanticName = "TEXCOORD";
        elements[uicurElem].SemanticIndex = 7;
        elements[uicurElem].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[uicurElem].InputSlot = uistream;
        elements[uicurElem].AlignedByteOffset = BSGeometry::CalculateVertexAttributeOffset(auiVertexDesc, 9) + 24;
        elements[uicurElem].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[uicurElem].InstanceDataStepRate = 1;
        uicurElem++;
    }

    RendererShadowState &rendererShadowState = GetRendererShadowState();
    ID3D11InputLayout *pinputLayout;
    pDevice->CreateInputLayout(elements, uicurElem, rendererShadowState.pCurrentVertexShader->GetByteCodeBuffer(),
                               rendererShadowState.pCurrentVertexShader->uiByteCodeSize, &pinputLayout);
    return pinputLayout;
}

void Renderer::SetComputeConstants(unsigned char *apData, unsigned int auiBytes) {
    if (apData) {
        D3D11_MAPPED_SUBRESOURCE mappedData;
        pContext->Map(GetComputeConstantBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        BSmemcpy(mappedData.pData, 0x240, apData, auiBytes);
        pContext->Unmap(GetComputeConstantBuffer(), 0);
    }
}

void Renderer::SetInstanceTransformConstants(unsigned char *apData, unsigned int auiBytes) {
    if (gState.bInsideFrame && apData) {
        D3D11_MAPPED_SUBRESOURCE mappedData;
        pContext->Map(GetInstanceTransformConstantBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        BSmemcpy(mappedData.pData, 0xFFF0, apData, auiBytes);
        pContext->Unmap(GetInstanceTransformConstantBuffer(), 0);
    }
}

bool Renderer::GetTriShapeDataIsReady(TriShapeDataAccess *apTSDA) {
    if (apTSDA->pQuery && !apTSDA->pData) {
        bool dataReady;
        Lock();
        BOOL bdata;
        HRESULT hr = pImmediateContext->GetData(apTSDA->pQuery, &bdata, sizeof(bdata), 0);
        dataReady = hr == S_OK && bdata == TRUE;
        if (dataReady) {
            D3D11_MAPPED_SUBRESOURCE msr;
            pImmediateContext->Map(apTSDA->pBuffer, 0, D3D11_MAP_READ, 0, &msr);
            apTSDA->pData = msr.pData;
            if (apTSDA->pVB && apTSDA->pVB->InvalidCpuData && apTSDA->pVB->pData) {
                BSmemcpy(apTSDA->pVB->pData, apTSDA->pVB->uiDataSize, msr.pData, apTSDA->pVB->uiDataSize);
                apTSDA->pVB->InvalidCpuData = false;
            }
            if (apTSDA->pIB && apTSDA->pIB->InvalidCpuData && apTSDA->pIB->pData) {
                BSmemcpy(apTSDA->pIB->pData, apTSDA->pIB->uiDataSize, static_cast<char *>(msr.pData) + apTSDA->uiVBSize, apTSDA->pIB->uiDataSize);
                apTSDA->pIB->InvalidCpuData = false;
            }
        }
        Unlock();
        return dataReady;
    }
    return true;
}

TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB, bool abWait) {
    TriShapeDataAccess *pda = TriShapeDataAccessCache.Get();
    pda->pVB = apVB;
    pda->pIB = apIB;
    bool validData = !apIB->InvalidCpuData && (apVB ? !apVB->InvalidCpuData : true);
    if (apIB->pData && validData) {
        pda->pBuffer = nullptr;
        pda->pData = apVB ? apVB->pData : nullptr;
        pda->pIndices = static_cast<unsigned short *>(apIB->pData);
        pda->pQuery = nullptr;
        pda->uiVBSize = 0;
    } else {
        gRenderer.Lock();
        pda->pData = nullptr;
        pda->pIndices = nullptr;
        pda->uiVBSize = apVB ? apVB->uiMaxDataSize : 0;
        pda->pQuery = AllocateEventQuery();
        WaitBufferUntilReady(apVB, pImmediateContext);
        WaitBufferUntilReady(apIB, pImmediateContext);

        D3D11_BUFFER_DESC bufferdesc;
        bufferdesc.ByteWidth = pda->uiVBSize + apIB->uiMaxDataSize;
        bufferdesc.Usage = D3D11_USAGE_STAGING;
        bufferdesc.BindFlags = 0;
        bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        bufferdesc.MiscFlags = 0;
        bufferdesc.StructureByteStride = 0;
        pDevice->CreateBuffer(&bufferdesc, nullptr, &pda->pBuffer);

        D3D11_BOX box;
        box.top = 0;
        box.bottom = 1;
        box.front = 0;
        box.back = 1;
        if (apVB) {
            box.left = apVB->DataOffset;
            box.right = apVB->DataOffset + apVB->uiMaxDataSize;
            pContext->CopySubresourceRegion(pda->pBuffer, 0, 0, 0, 0, apVB->pBuffer, 0, &box);
        }
        box.left = apIB->DataOffset;
        box.right = apIB->DataOffset + apIB->uiMaxDataSize;
        pImmediateContext->CopySubresourceRegion(pda->pBuffer, 0, pda->uiVBSize, 0, 0, apIB->pBuffer, 0, &box);
        pImmediateContext->End(pda->pQuery);

        while (abWait && !gRenderer.GetTriShapeDataIsReady(pda))
            BSSleep(1);
        gRenderer.Unlock();
    }
    return pda;
}

TriShapeDataAccess *Renderer::GetTriShapeDataAccess(TriShape *apTriShape, bool abWaitUntilReady) {
    return CreateTriShapeDataAccess(apTriShape->pVB, apTriShape->pIB, abWaitUntilReady);
}

TriShapeDataAccess *Renderer::GetDynamicTriShapeStaticDataAccess(DynamicTriShape *apTriShape, bool abWaitUntilReady) {
    return CreateTriShapeDataAccess(apTriShape->pVB, apTriShape->pIB, abWaitUntilReady);
}

TriShapeDataAccess *Renderer::GetTriShapeDataAccess(IndexBuffer *apIB, bool abWaitUntilReady) {
    return CreateTriShapeDataAccess(nullptr, apIB, abWaitUntilReady);
}

void Renderer::ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA) {
    if (apTSDA->pQuery) {
        Lock();
        ReleaseEventQuery(apTSDA->pQuery);
        pImmediateContext->Unmap(apTSDA->pBuffer, 0);
        apTSDA->pBuffer->Release();
        Unlock();
    }
    TriShapeDataAccessCache.Free(apTSDA);
}

void Renderer::InvalidateBuffer(Buffer &aBuffer) {
    aBuffer.InvalidCpuData = true;
}

bool Renderer::IsTextureCubeMap(NiTexture *apTexture) {
    Texture *ptex = apTexture ? apTexture->QRendererTexture() : nullptr;
    if (ptex && ptex->pSRView) {
        D3D11_SHADER_RESOURCE_VIEW_DESC kSRVDesc;
        ptex->pSRView->GetDesc(&kSRVDesc);
        return kSRVDesc.ViewDimension == D3D11_SRV_DIMENSION_TEXTURECUBE;
    }
    return false;
}

Context *Renderer::CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext,
                                 unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics) {
    AutoMemContext tempMemContext29(MC_RENDER_SYSTEM, true, "Win32\\BSGraphicsRenderer.cpp", 8823);
    Context *pcontext = new Context;
    if (aCreateDeferredContext)
        pDevice->CreateDeferredContext(0, &pcontext->pDeferredContext);
    CreateDynamicGeometryBuffer(pcontext);
    CreateConstantBuffers(pcontext);
    return pcontext;
}

void Renderer::DestroyContext(Context *apContext) {
    if (apContext->pDeferredContext) {
        apContext->pDeferredContext->Release();
        apContext->pDeferredContext = nullptr;
    }

    DestroyConstantBuffers(apContext);
    for (unsigned int i = 0; i < ARRAYSIZE(apContext->pDynamicVertexBuffer); i++)
        apContext->pDynamicVertexBuffer[i]->Release();
    apContext->pSharedParticleIndexBuffer->Release();
    apContext->pSharedParticleStaticBuffer->Release();

    BSContainer::ClearHashMap(apContext->InputLayoutMap, false);
    if (apContext->pParticleShaderInputLayout)
        apContext->pParticleShaderInputLayout->Release();
}

void Renderer::SetContext(Context *apContext) {
    pCurContext = apContext ? apContext : pDefaultContext;
    pContext = pCurContext->pDeferredContext ? pCurContext->pDeferredContext : pMainContext;
}

ConstantGroup &GetConstantBufferHelper(const ConstantGroup *apShaderConstantGroupAC, ConstantGroup *apConstantGroupA, ConstantGroupLevel aeLevel,
                                       const unsigned int auiMaxTechniqueRegistersC, ID3D11Buffer **apTechniqueBuffersA,
                                       const unsigned int auiMaxMaterialRegistersC, ID3D11Buffer **apMaterialBuffersA,
                                       const unsigned int auiMaxGeometryRegistersC, ID3D11Buffer **apGeometryBuffersA, float *apScratchBufferA) {
    // The registers of a group are all that the PC needs of the shader.
    const unsigned int uindexC = reinterpret_cast<const unsigned int &>(apShaderConstantGroupAC[aeLevel]);
    ConstantGroup &rconstantGroup = apConstantGroupA[aeLevel];
    if (uindexC != 0) {
        switch (aeLevel) {
        case CONSTANT_GROUP_LEVEL_TECHNIQUE:
            rconstantGroup.pBuffer = apTechniqueBuffersA[uindexC];
            break;
        case CONSTANT_GROUP_LEVEL_MATERIAL:
            rconstantGroup.pBuffer = apMaterialBuffersA[uindexC];
            break;
        case CONSTANT_GROUP_LEVEL_GEOMETRY:
            rconstantGroup.pBuffer = apGeometryBuffersA[uindexC];
            break;
        }
    } else {
        rconstantGroup.pBuffer = nullptr;
        rconstantGroup.pData = apScratchBufferA;
    }
    return rconstantGroup;
}

Context::Context() :
    pDeferredContext(nullptr), uiCurrentDynamicVertexBuffer(0), uiCurrentDynamicVertexBufferOffset(0), pParticleShaderInputLayout(nullptr) {
}

ConstantGroup &Context::GetConstantBuffer(VertexShader *apShader, ConstantGroupLevel aeLevel) {
    return GetConstantBufferHelper(apShader->ConstantBuffers, VertexConstantBuffersA, aeLevel, ARRAYSIZE(VertexShaderConstantBufferTechnique), VertexShaderConstantBufferTechnique,
                                   ARRAYSIZE(VertexShaderConstantBufferMaterial), VertexShaderConstantBufferMaterial,
                                   ARRAYSIZE(VertexShaderConstantBufferGeometry), VertexShaderConstantBufferGeometry, VertexScratchBufferA);
}

ConstantGroup &Context::GetConstantBuffer(PixelShader *apShader, ConstantGroupLevel aeLevel) {
    return GetConstantBufferHelper(apShader->ConstantBuffers, PixelConstantBuffersA, aeLevel, ARRAYSIZE(PixelShaderConstantBufferTechnique), PixelShaderConstantBufferTechnique,
                                   ARRAYSIZE(PixelShaderConstantBufferMaterial), PixelShaderConstantBufferMaterial,
                                   ARRAYSIZE(PixelShaderConstantBufferGeometry), PixelShaderConstantBufferGeometry, PixelScratchBufferA);
}

ConstantGroup &Context::GetConstantBuffer(DomainShader *apShader, ConstantGroupLevel aeLevel) {
    return GetConstantBufferHelper(apShader->ConstantBuffers, DomainConstantBuffersA, aeLevel, ARRAYSIZE(DomainShaderConstantBufferTechnique), DomainShaderConstantBufferTechnique,
                                   ARRAYSIZE(DomainShaderConstantBufferMaterial), DomainShaderConstantBufferMaterial,
                                   ARRAYSIZE(DomainShaderConstantBufferGeometry), DomainShaderConstantBufferGeometry, DomainScratchBufferA);
}

ConstantGroup &Context::GetConstantBuffer(HullShader *apShader, ConstantGroupLevel aeLevel) {
    return GetConstantBufferHelper(apShader->ConstantBuffers, HullConstantBuffersA, aeLevel, ARRAYSIZE(HullShaderConstantBufferTechnique), HullShaderConstantBufferTechnique,
                                   ARRAYSIZE(HullShaderConstantBufferMaterial), HullShaderConstantBufferMaterial,
                                   ARRAYSIZE(HullShaderConstantBufferGeometry), HullShaderConstantBufferGeometry, HullScratchBufferA);
}

ConstantGroup &Context::GetConstantBuffer(ComputeShader *apShader, ConstantGroupLevel aeLevel) {
    return GetConstantBufferHelper(apShader->ConstantBuffers, ComputeConstantBuffersA, aeLevel, ARRAYSIZE(ComputeShaderConstantBufferTechnique), ComputeShaderConstantBufferTechnique,
                                   ARRAYSIZE(ComputeShaderConstantBufferMaterial), ComputeShaderConstantBufferMaterial,
                                   ARRAYSIZE(ComputeShaderConstantBufferGeometry), ComputeShaderConstantBufferGeometry, ComputeScratchBufferA);
}

void Renderer::BuildTextureCommandBuffer(unsigned int auiSlot, Texture **apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode,
                                         CommandBufferTexture *apBuffer) {
    static Texture NullTexture;
    static Texture *pNullTexture = &NullTexture;
    NullTexture.pSRView = nullptr;
    apBuffer->uislot = auiSlot;
    apBuffer->ppTexture = apTexture && *apTexture ? apTexture : &pNullTexture;
    apBuffer->pSs = SamplerStateObject[aeAddressMode][aeFilterMode];
}

void BuildShaderResourceCommandBuffer(unsigned int aSlot, Buffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    apBufferSR->Slot = aSlot;
    apBufferSR->BufferType = CommandBufferShaderResource::Buffer;
    apBufferSR->pBuffer = apBuffer;
}

void BuildShaderResourceCommandBuffer(unsigned int aSlot, StructuredBuffer *apStructuredBuffer, CommandBufferShaderResource *apBufferSR) {
    apBufferSR->Slot = aSlot;
    apBufferSR->BufferType = CommandBufferShaderResource::StructuredBuffer;
    apBufferSR->pStructuredBuffer = apStructuredBuffer;
}

void Renderer::BuildVSStructuredBufferSRCommandBuffer(unsigned int aSlot, StructuredBuffer *apStructuredBuffer, CommandBufferShaderResource *apBufferSR) {
    BuildShaderResourceCommandBuffer(aSlot, apStructuredBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::VertexShader;
}

void Renderer::BuildVSBufferSRCommandBuffer(unsigned int aSlot, ByteBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::VertexShader;
}

void Renderer::BuildVSBufferSRCommandBuffer(unsigned int aSlot, VertexBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    WaitBufferUntilReady(apBuffer, false);
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::VertexShader;
}

void Renderer::BuildVSBufferSRCommandBuffer(unsigned int aSlot, IndexBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    WaitBufferUntilReady(apBuffer, false);
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::VertexShader;
}

void Renderer::BuildPSStructuredBufferSRCommandBuffer(unsigned int aSlot, StructuredBuffer *apStructuredBuffer, CommandBufferShaderResource *apBufferSR) {
    BuildShaderResourceCommandBuffer(aSlot, apStructuredBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::PixelShader;
}

void Renderer::BuildPSBufferSRCommandBuffer(unsigned int aSlot, ByteBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::PixelShader;
}

void Renderer::BuildPSBufferSRCommandBuffer(unsigned int aSlot, VertexBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    WaitBufferUntilReady(apBuffer, false);
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::PixelShader;
}

void Renderer::BuildPSBufferSRCommandBuffer(unsigned int aSlot, IndexBuffer *apBuffer, CommandBufferShaderResource *apBufferSR) {
    WaitBufferUntilReady(apBuffer, false);
    BuildShaderResourceCommandBuffer(aSlot, apBuffer, apBufferSR);
    apBufferSR->Stage = CommandBufferShaderResource::PixelShader;
}

void Renderer::BuildDrawCommandBuffer(TriShape *apTrishape, CommandBufferPlatform *apBuffer, VertexShader *apVShader, AlphaBlendMode aeAlphaBlendMode,
                                      AlphaBlendWriteMode aeWriteMode, const char *apVertexConstantBuffer, unsigned int aVertexConstantBufferSize,
                                      const char *apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize) {
    unsigned __int64 uivertexdesc = apVShader->uiShaderDesc & apTrishape->uiVertexDesc;
    ID3D11InputLayout *pinputlayout;
    BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> &rinputLayoutMap = GetInputLayoutMap();

    InputLayoutLock.Lock();
    if (!rinputLayoutMap.GetAt(uivertexdesc, pinputlayout)) {
        // The layout is made for the code of the current shader.
        RendererShadowState &rshadowState = GetRendererShadowState();
        VertexShader *pprevshader = rshadowState.pCurrentVertexShader;
        rshadowState.pCurrentVertexShader = apVShader;
        pinputlayout = CreateInputLayout(uivertexdesc);
        rinputLayoutMap.SetAt(uivertexdesc, pinputlayout);
        rshadowState.pCurrentVertexShader = pprevshader;
    }
    InputLayoutLock.Unlock();

    apBuffer->pBlend = AlphaBlendStateObject[aeAlphaBlendMode][0][aeWriteMode];
    apBuffer->pIl = pinputlayout;
    apBuffer->pVb = apTrishape->pVB;
    apBuffer->pIb = apTrishape->pIB;
    IncRef(apTrishape->pIB);
    IncRef(apTrishape->pVB);
    apBuffer->uiStride = BSGeometry::CalculateVertexSize(uivertexdesc);

    if (apPixelConstantBuffer && aPixelConstantBufferSize) {
        BSD3DResourceCreator::BufferCreationRequest request;
        request.DataSize = aPixelConstantBufferSize;
        request.TypeToCreate = BSD3DResourceCreator::ImmutableConstantBuffer;
        apBuffer->pPSPerGeometryConstants = Data.D3DResourceCreator->AddImmutableConstantBufferToCreate(request, apPixelConstantBuffer);
    } else {
        apBuffer->pPSPerGeometryConstants = nullptr;
    }
}

void Renderer::CleanupCommandBuffer(char *apBuffer) {
    const CommandBufferHeader *pheader = reinterpret_cast<const CommandBufferHeader *>(apBuffer);
    const CommandBufferTexture *ptexdata = reinterpret_cast<const CommandBufferTexture *>(apBuffer + sizeof(CommandBufferHeader) + pheader->uiBoneSize);
    const CommandBufferShaderResource *psrdata = reinterpret_cast<const CommandBufferShaderResource *>(ptexdata + pheader->uiTextureCount);
    const CommandBufferShaderResource *psrdataEnd = psrdata + pheader->ShaderResourceCount;
    const CommandBufferPlatform *pplatdata =
        reinterpret_cast<const CommandBufferPlatform *>(reinterpret_cast<const char *>(psrdataEnd) + pheader->uiVertexCBSize);

    if (pplatdata->pVb)
        DecRef(pplatdata->pVb);
    if (pplatdata->pIb)
        DecRef(pplatdata->pIb);
    if (pplatdata->pPSPerGeometryConstants) {
        if (BSAtomicDecrement(pplatdata->pPSPerGeometryConstants->RefCount) == 0)
            Data.D3DResourceCreator->AddImmutableConstantBufferToRelease(pplatdata->pPSPerGeometryConstants);
    }
}

AlphaTestZPrePassDrawData pAlphaTestZPrePassDrawDataA[0x4000];
AlphaTestZPrePassDrawData pFPAlphaTestZPrePassDrawDataA[0x4000];
AlphaTestMergeInstanceZPrePassDrawData pAlphaTestMergeInstancedZPrePassDrawDataA[0x4000];

void Renderer::ResetZPrePass() {
    ZPrePassDrawDataCount = 0;
    FPZPrePassDrawDataCount = 0;
    AlphaTestZPrePassDrawDataCount = 0;
    FPAlphaTestZPrePassDrawDataCount = 0;
    MergeInstancedZPrePassDrawDataCount = 0;
    AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
}

void Renderer::LoadZPrePassShader(BSIStream *apStream) {
    // Before the shaders is the number of each kind.
    unsigned int uinumvs = 0;
    unsigned int uinumhs = 0;
    unsigned int uinumds = 0;
    unsigned int uinumps = 0;
    unsigned int uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        pZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
    } else {
        pZPrePassShader = nullptr;
    }

    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    desc.ByteWidth = 80;
    pDevice->CreateBuffer(&desc, nullptr, &pZPrePassConstantBuffer);

    uinumvs = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        pAlphaTestZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
        pAlphaTestZPrePassShaderPS = gRenderer.CreatePixelShaderFromStream(apStream);
    } else {
        pAlphaTestZPrePassShader = nullptr;
    }

    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    desc.ByteWidth = 16;
    pDevice->CreateBuffer(&desc, nullptr, &pAlphaTestZPrePassConstantBufferPS);

    uinumvs = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        pInstancedZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
    } else {
        pInstancedZPrePassShader = nullptr;
    }

    uinumvs = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        pInstancedAlphaTestZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
        pInstancedAlphaTestZPrePassShaderPS = gRenderer.CreatePixelShaderFromStream(apStream);
    } else {
        pInstancedAlphaTestZPrePassShader = nullptr;
        pInstancedAlphaTestZPrePassShaderPS = nullptr;
    }

    uinumvs = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 0) {
        pZMergeInstancedZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
    }

    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    desc.ByteWidth = 112;
    pDevice->CreateBuffer(&desc, nullptr, &pMergeInstancedZPrePassConstantBuffer);

    uinumvs = 0;
    uinumhs = 0;
    uinumds = 0;
    uinumps = 0;
    uinumcs = 0;
    *apStream >> uinumvs;
    *apStream >> uinumhs;
    *apStream >> uinumds;
    *apStream >> uinumps;
    *apStream >> uinumcs;
    if (uinumvs == 1 && uinumhs == 0 && uinumds == 0 && uinumps == 1) {
        pAlphaTestMergeInstancedZPrePassShader = gRenderer.CreateVertexShaderFromStream(apStream);
        pAlphaTestMergeInstancedZPrePassShaderPS = gRenderer.CreatePixelShaderFromStream(apStream);
    } else {
        pAlphaTestMergeInstancedZPrePassShader = nullptr;
        pAlphaTestMergeInstancedZPrePassShaderPS = nullptr;
    }
}

void Renderer::RegisterForMergeInstancedZPrePass(const BSMergeInstancedTriShape *apMergeInstancedTriShape, unsigned int aNumIndices,
                                                 unsigned short aCullMode, unsigned short aDepthBiasMode) {
    const unsigned int index = BSAtomicIncrement(MergeInstancedZPrePassDrawDataCount) - 1;
    if (index < ARRAYSIZE(pMergeInstancedZPrePassDrawDataA)) {
        pMergeInstancedZPrePassDrawDataA[index].pTriShape = apMergeInstancedTriShape;
        pMergeInstancedZPrePassDrawDataA[index].CullMode = aCullMode;
        pMergeInstancedZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
        pMergeInstancedZPrePassDrawDataA[index].NumIndices = aNumIndices;
    }
}

void Renderer::RegisterForAlphaTestMergeInstancedZPrePass(const BSMergeInstancedTriShape *apMergeInstancedTriShape, unsigned int aNumIndices,
                                                          const Texture *apTexture, const NiAlphaProperty *apAlpha, unsigned short aCullMode,
                                                          unsigned int aClampMode, unsigned short aDepthBiasMode, const NiColorA &arTexCoordTransform) {
    const unsigned int index = BSAtomicIncrement(AlphaTestMergeInstancedZPrePassDrawDataCount) - 1;
    if (index < ARRAYSIZE(pAlphaTestMergeInstancedZPrePassDrawDataA)) {
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].pTriShape = apMergeInstancedTriShape;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].pTexture = apTexture;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].pAlpha = apAlpha;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].TexCoordTransform = arTexCoordTransform;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].NumIndices = aNumIndices;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].CullMode = aCullMode;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].ClampMode = aClampMode;
        pAlphaTestMergeInstancedZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
    }
}

void Renderer::RegisterForZPrePass(bool abFirstPerson, const TriShape *apTriShape, unsigned int auiNumIndices, const NiTransform *apTransform,
                                   unsigned short aCullMode, BSGeometrySegmentData *apSegmentData, unsigned short aDepthBiasMode) {
    if (abFirstPerson) {
        const unsigned int index = BSAtomicIncrement(FPZPrePassDrawDataCount) - 1;
        if (index < ARRAYSIZE(pFPZPrePassDrawDataA)) {
            pFPZPrePassDrawDataA[index].pTriShape = apTriShape;
            pFPZPrePassDrawDataA[index].pTransform = apTransform;
            pFPZPrePassDrawDataA[index].CullMode = aCullMode;
            pFPZPrePassDrawDataA[index].uiNumIndices = auiNumIndices;
            pFPZPrePassDrawDataA[index].pSegmentData = apSegmentData;
            pFPZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
        }
    } else {
        const unsigned int index = BSAtomicIncrement(ZPrePassDrawDataCount) - 1;
        if (index < ARRAYSIZE(pZPrePassDrawDataA)) {
            pZPrePassDrawDataA[index].pTriShape = apTriShape;
            pZPrePassDrawDataA[index].pTransform = apTransform;
            pZPrePassDrawDataA[index].CullMode = aCullMode;
            pZPrePassDrawDataA[index].uiNumIndices = auiNumIndices;
            pZPrePassDrawDataA[index].pSegmentData = apSegmentData;
            pZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
        }
    }
}

void Renderer::RegisterForAlphaTestZPrePass(bool abFirstPerson, const TriShape *apTriShape, unsigned int auiNumIndices, const NiTransform *apTransform,
                                            unsigned short aCullMode, BSGeometrySegmentData *apSegmentData, const Texture *apTexture,
                                            const NiAlphaProperty *apAlpha, unsigned int aClampMode, unsigned short aDepthBiasMode,
                                            const NiColorA &arTexCoordTransform) {
    if (abFirstPerson) {
        const unsigned int index = BSAtomicIncrement(FPAlphaTestZPrePassDrawDataCount) - 1;
        if (index < ARRAYSIZE(pFPAlphaTestZPrePassDrawDataA)) {
            pFPAlphaTestZPrePassDrawDataA[index].pTriShape = apTriShape;
            pFPAlphaTestZPrePassDrawDataA[index].pTransform = apTransform;
            pFPAlphaTestZPrePassDrawDataA[index].uiNumIndices = auiNumIndices;
            pFPAlphaTestZPrePassDrawDataA[index].CullMode = aCullMode;
            pFPAlphaTestZPrePassDrawDataA[index].pSegmentData = apSegmentData;
            pFPAlphaTestZPrePassDrawDataA[index].pTexture = apTexture;
            pFPAlphaTestZPrePassDrawDataA[index].TexCoordTransform = arTexCoordTransform;
            pFPAlphaTestZPrePassDrawDataA[index].pAlpha = apAlpha;
            pFPAlphaTestZPrePassDrawDataA[index].ClampMode = aClampMode;
            pFPAlphaTestZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
        }
    } else {
        const unsigned int index = BSAtomicIncrement(AlphaTestZPrePassDrawDataCount) - 1;
        if (index < ARRAYSIZE(pAlphaTestZPrePassDrawDataA)) {
            pAlphaTestZPrePassDrawDataA[index].pTriShape = apTriShape;
            pAlphaTestZPrePassDrawDataA[index].pTransform = apTransform;
            pAlphaTestZPrePassDrawDataA[index].uiNumIndices = auiNumIndices;
            pAlphaTestZPrePassDrawDataA[index].CullMode = aCullMode;
            pAlphaTestZPrePassDrawDataA[index].pSegmentData = apSegmentData;
            pAlphaTestZPrePassDrawDataA[index].pTexture = apTexture;
            pAlphaTestZPrePassDrawDataA[index].TexCoordTransform = arTexCoordTransform;
            pAlphaTestZPrePassDrawDataA[index].pAlpha = apAlpha;
            pAlphaTestZPrePassDrawDataA[index].ClampMode = aClampMode;
            pAlphaTestZPrePassDrawDataA[index].DepthBiasMode = aDepthBiasMode;
        }
    }
}

void RenderZPrePass(const RendererShadowState &rshadowState, const ZPrePassDrawData &aZPreData, unsigned __int64 &aVertexDesc,
                    unsigned short &aCullmode, unsigned short &aDepthBiasMode) {
    const TriShape *ptrishape = aZPreData.pTriShape;
    const NiTransform *ptransform = aZPreData.pTransform;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    pContext->Map(pZPrePassConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *static_cast<DirectX::XMMATRIX *>(mappedData.pData) = DirectX::XMMatrixTranspose(ptransform->XMLoad());
    pContext->Unmap(pZPrePassConstantBuffer, 0);

    // Only the position counts.
    const unsigned __int64 uivertexdesc = ptrishape->uiVertexDesc & 0x00401000000000FF;
    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> &rinputLayoutMap = GetInputLayoutMap();
        ID3D11InputLayout *pinputlayout;
        if (!rinputLayoutMap.GetAt(uivertexdesc, pinputlayout)) {
            pinputlayout = CreateInputLayout(uivertexdesc);
            rinputLayoutMap.SetAt(uivertexdesc, pinputlayout);
        }
        pContext->IASetInputLayout(pinputlayout);
    }

    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        pContext->RSSetState(RasterStateObject[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode][rshadowState.eRasterStateScissorMode]);
    }

    WaitBufferUntilReady(ptrishape->pIB, pContext);
    BSASSERT(10167, ptrishape->pIB->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(ptrishape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, ptrishape->pIB->DataOffset);
    unsigned int uistride = BSGeometry::CalculateVertexSize(ptrishape->uiVertexDesc);
    unsigned int uioffset = ptrishape->pVB->DataOffset;
    WaitBufferUntilReady(ptrishape->pVB, pContext);
    BSASSERT(10172, ptrishape->pVB->pBuffer, "The shape has no vertices.");
    pContext->IASetVertexBuffers(0, 1, &ptrishape->pVB->pBuffer, &uistride, &uioffset);

    BSGeometrySegmentData *psegmentData = aZPreData.pSegmentData;
    if (psegmentData && !BSSubIndexTriShape::QSystemDisabled()) {
        psegmentData->UpdateDrawData();
        unsigned int n = psegmentData->QNumDraws();
        for (unsigned int i = 0; i < n; i++) {
            unsigned int start;
            unsigned int count;
            psegmentData->GetDrawData(i, start, count);
            pContext->DrawIndexed(count * 3, start, 0);
        }
    } else {
        pContext->DrawIndexed(aZPreData.uiNumIndices, 0, 0);
    }
}

void RenderAlphaTestZPrePass(const RendererShadowState &rshadowState, const AlphaTestZPrePassDrawData &aZPreData, unsigned __int64 &aVertexDesc,
                             unsigned short &aCullmode, unsigned short &aDepthBiasMode, ID3D11SamplerState **aCurSamplerState) {
    const TriShape *ptrishape = aZPreData.pTriShape;
    const NiTransform *ptransform = aZPreData.pTransform;
    const NiAlphaProperty *palpha = aZPreData.pAlpha;
    const Texture *ptexture = aZPreData.pTexture;
    // The position, the texture coordinates and the color.
    unsigned __int64 uivertexdesc = ptrishape->uiVertexDesc & 0x00C030000F000FFF;
    bool bvertexcolors = BSGeometry::HasVertexAttribute(ptrishape->uiVertexDesc, 5);
    BSGeometry::SetVertexAttributeStream(uivertexdesc, 5, 0);

    D3D11_MAPPED_SUBRESOURCE mappedData;
    pContext->Map(pZPrePassConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *static_cast<DirectX::XMMATRIX *>(mappedData.pData) = DirectX::XMMatrixTranspose(ptransform->XMLoad());
    *reinterpret_cast<NiColorA *>(static_cast<DirectX::XMMATRIX *>(mappedData.pData) + 1) = aZPreData.TexCoordTransform;
    pContext->Unmap(pZPrePassConstantBuffer, 0);
    pContext->Map(pAlphaTestZPrePassConstantBufferPS, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    static_cast<float *>(mappedData.pData)[0] = palpha->GetTestRef() / 255.0f + 0.99999f / 255.0f;
    static_cast<float *>(mappedData.pData)[1] = bvertexcolors ? 0.0f : 10000.0f;
    pContext->Unmap(pAlphaTestZPrePassConstantBufferPS, 0);

    pContext->PSSetShaderResources(0, 1, &ptexture->pSRView);
    ID3D11SamplerState *sso = SamplerStateObject[aZPreData.ClampMode][TEXTURE_FILTER_MODE_ANISO][ptexture->uiMinLOD];
    if (*aCurSamplerState != sso) {
        *aCurSamplerState = sso;
        pContext->PSSetSamplers(0, 1, &sso);
    }

    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> &rinputLayoutMap = GetInputLayoutMap();
        ID3D11InputLayout *pinputlayout;
        if (!rinputLayoutMap.GetAt(uivertexdesc, pinputlayout)) {
            pinputlayout = CreateInputLayout(uivertexdesc);
            rinputLayoutMap.SetAt(uivertexdesc, pinputlayout);
        }
        pContext->IASetInputLayout(pinputlayout);
    }

    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        pContext->RSSetState(RasterStateObject[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode][rshadowState.eRasterStateScissorMode]);
    }

    WaitBufferUntilReady(ptrishape->pIB, pContext);
    BSASSERT(10244, ptrishape->pIB->pBuffer, "The shape has no indices.");
    pContext->IASetIndexBuffer(ptrishape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, ptrishape->pIB->DataOffset);
    unsigned int uistride = BSGeometry::CalculateVertexSize(ptrishape->uiVertexDesc);
    unsigned int uioffset = ptrishape->pVB->DataOffset;
    WaitBufferUntilReady(ptrishape->pVB, pContext);
    BSASSERT(10249, ptrishape->pVB->pBuffer, "The shape has no vertices.");
    pContext->IASetVertexBuffers(0, 1, &ptrishape->pVB->pBuffer, &uistride, &uioffset);

    BSGeometrySegmentData *psegmentData = aZPreData.pSegmentData;
    if (psegmentData && !BSSubIndexTriShape::QSystemDisabled()) {
        psegmentData->UpdateDrawData();
        unsigned int n = psegmentData->QNumDraws();
        for (unsigned int i = 0; i < n; i++) {
            unsigned int start;
            unsigned int count;
            psegmentData->GetDrawData(i, start, count);
            pContext->DrawIndexed(count * 3, start, 0);
        }
    } else {
        pContext->DrawIndexed(aZPreData.uiNumIndices, 0, 0);
    }
}

void Renderer::PushDebugMarker(const char *apName) {
}

void Renderer::PopDebugMarker() {
}

bool EnableBypassHeap(bool abEnable) {
    const bool bresult = BSD3DResourceCreator::bCreateBypassHeap;
    BSD3DResourceCreator::bCreateBypassHeap = abEnable;
    return bresult;
}

void Renderer::BuildDynamicTriShapeData(DynamicTriShapeData &arDynTriShapeData, unsigned int aDynamicDataSize) {
    AutoMemContext tempMemContext31(MC_RENDER_DYNAMICTRISHAPE_DATA, true, "Win32\\BSGraphicsRenderer.cpp", 10864);
    arDynTriShapeData.DataStride = (aDynamicDataSize + 15) & ~15;
    // Enough for the frames that the GPU may be behind.
    const unsigned int bufferSize = arDynTriShapeData.DataStride * 5;
    BSD3DResourceCreator::BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.Setup(BSD3DResourceCreator::DynamicVertexBuffer, bufferSize);
    arDynTriShapeData.pVB = static_cast<VertexBuffer *>(Data.D3DResourceCreator->AddBufferToCreate(bufferCreationRequest, nullptr));
}

void Renderer::CleanupDynamicTriShapeData(DynamicTriShapeData &arDynTriShapeData) {
    AutoMemContext tempMemContext32(MC_RENDER_DYNAMICTRISHAPE_DATA, true, "Win32\\BSGraphicsRenderer.cpp", 10885);
    if (arDynTriShapeData.pVB) {
        gRenderer.DecRef(arDynTriShapeData.pVB);
        arDynTriShapeData.pVB = nullptr;
    }
}

}  // namespace BSGraphics
