#include "f4_common.h"
#include <d3d11.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0b410
// BSGraphics::Renderer::Begin   bsgraphicsrenderer.cpp:2839
namespace f4m_141d0b420 {
struct __declspec(align(16)) NiPoint3A { float x, y, z; };

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        void Invalidate();
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
        RendererShadowState lastDrawCallShadowState;
    };
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
        void Begin(unsigned int auiSwapChain);
        void UpdatePendingBufferStatus();
        void WindowSizeChanged(unsigned int);
        void ResetWindow(unsigned int);
        void SetPerFrameConstants();
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}


class BSD3DResourceCreator
{
public:
    void FrameUpdate(ID3D11DeviceContext*);
};
namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern ID3D11DeviceContext* BSGraphics_pImmediateContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern unsigned int DAT_146541f88, BSGraphics_FrameIndex;
extern bool DAT_146541f90;
extern BSGraphics::RendererWindow* BSGraphics_pCurrentRenderWindow;
extern unsigned int BSGraphics_ZPrePassDrawDataCount, BSGraphics_FPZPrePassDrawDataCount, BSGraphics_AlphaTestZPrePassDrawDataCount, BSGraphics_FPAlphaTestZPrePassDrawDataCount, BSGraphics_MergeInstancedZPrePassDrawDataCount, BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

// src: PC_PDB_2019 0x141d0b420
void BSGraphics::Renderer::Begin(unsigned int auiSwapChain)
{
    UpdatePendingBufferStatus();
    Data.resourceCreator->FrameUpdate(BSGraphics_pImmediateContext);
    BOOL isFullScreen = FALSE;
    if (Data.renderWindow[0].swapChain)
        Data.renderWindow[0].swapChain->GetFullscreenState(&isFullScreen, 0);
    HWND foreground = GetForegroundWindow();
    if (Data.requestWindowSizeChange) {
        bool borderless = Data.borderlessWindow;
        bool fullScreen = Data.appFullScreen;
        unsigned int height = Data.newHeight;
        unsigned int width = Data.newWidth;
        Data.requestWindowSizeChange = false;
        WindowSizeChanged(0);
        Data.renderWindow[0].height = height;
        Data.renderWindow[0].width = width;
        Data.appFullScreen = fullScreen;
        Data.borderlessWindow = borderless;
        ResetWindow(0);
    } else if (Data.appFullScreen && !isFullScreen && foreground == Data.renderWindow[0].window) {
        ResetWindow(0);
    }
    ++DAT_146541f88;
    DAT_146541f90 = true;
    BSGraphics_pContext->ClearState();
    (BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState).Invalidate();
    (BSGraphics_pCurContext ? BSGraphics_pCurContext->lastDrawCallShadowState : BSGraphics_pDefaultContext->lastDrawCallShadowState).Invalidate();
    BSGraphics_pCurrentRenderWindow = Data.renderWindow[auiSwapChain].swapChain ? &Data.renderWindow[auiSwapChain] : &Data.renderWindow[0];
    Data.renderTargets[0].rtView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.rtView;
    Data.renderTargets[0].srView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.srView;
    Data.renderTargets[0].uaView = BSGraphics_pCurrentRenderWindow->swapChainRenderTarget.uaView;
    RECT rect;
    GetClientRect(BSGraphics_pCurrentRenderWindow->window, &rect);
    RenderTargetProperties props;
    props.uiHeight = rect.bottom;
    props.uiWidth = rect.right;


    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    BSGraphics_gRenderTargetManager.SetFrameBufferProperties(props);
    SetPerFrameConstants();
    BSGraphics_ZPrePassDrawDataCount = 0;
    BSGraphics_FPZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_FPAlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_MergeInstancedZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
    if (++BSGraphics_FrameIndex == 5)
        BSGraphics_FrameIndex = 0;
}
}   // namespace f4m_141d0b420
