#include "f4_common.h"
#include <d3d11.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0b1a0
// BSGraphics::Renderer::CreateSwapChain   bsgraphicsrenderer.cpp:2226
namespace f4m_141d0b1b0 {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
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


    struct RendererSwapChainData { HWND hWnd; };
    void CreateSwapChainRenderTarget(unsigned int);
    class Renderer
    {
    public:
        unsigned int CreateSwapChain(RendererSwapChainData& aSCData, bool bCreateSwapChainRenderTarget);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}




extern const IID GUID_54ec77fa_1377_44e6_8c32_88fd5f44c84c;  // IID_IDXGIDevice
extern const IID GUID_2411e7e1_12ac_4ccf_bd14_9798e8534dc0;  // IID_IDXGIAdapter
extern const IID GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369;  // IID_IDXGIFactory
extern ID3D11Device* BSGraphics_pDevice;
extern BSGraphics::RendererWindow* BSGraphics_pCurrentRenderWindow;

// src: PC_PDB_2019 0x141d0b1b0
unsigned int BSGraphics::Renderer::CreateSwapChain(RendererSwapChainData& aSCData, bool bCreateSwapChainRenderTarget)
{
    IDXGIDevice* pDXGIDevice;
    IDXGIAdapter* pDXGIAdapter;
    IDXGIFactory* pIDXGIFactory;
    BSGraphics_pDevice->QueryInterface(GUID_54ec77fa_1377_44e6_8c32_88fd5f44c84c, reinterpret_cast<void**>(&pDXGIDevice));
    pDXGIDevice->GetParent(GUID_2411e7e1_12ac_4ccf_bd14_9798e8534dc0, reinterpret_cast<void**>(&pDXGIAdapter));
    pDXGIAdapter->GetParent(GUID_7b7166ec_21c7_44ae_b21a_c9ae321ae369, reinterpret_cast<void**>(&pIDXGIFactory));

    DXGI_SWAP_CHAIN_DESC swapChainDesc;
    memset(&swapChainDesc, 0, sizeof(swapChainDesc));
    swapChainDesc.OutputWindow = aSCData.hWnd ? aSCData.hWnd : Data.renderWindow[0].window;
    RECT rect;
    GetClientRect(swapChainDesc.OutputWindow, &rect);
    swapChainDesc.BufferDesc.Width = rect.right;
    swapChainDesc.BufferDesc.Height = rect.bottom;
    swapChainDesc.BufferCount = 2;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate = Data.actualRefreshRate;
    swapChainDesc.BufferUsage = DXGI_USAGE_SHADER_INPUT | DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_SEQUENTIAL;
    swapChainDesc.Windowed = !Data.appFullScreen;
    swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

    unsigned int index;
    for (index = 0; index < 32; ++index) {
        if (!Data.renderWindow[index].swapChain) {
            if (SUCCEEDED(pIDXGIFactory->CreateSwapChain(BSGraphics_pDevice, &swapChainDesc, &Data.renderWindow[index].swapChain))) {
                Data.renderWindow[index].window = aSCData.hWnd;
                GetWindowRect(aSCData.hWnd, &rect);
                Data.renderWindow[index].width = rect.right - rect.left;
                Data.renderWindow[index].height = rect.bottom - rect.top;
                break;
            }
            Data.renderWindow[index].swapChain = 0;
        }
    }
    if (bCreateSwapChainRenderTarget) {
        BSGraphics_pCurrentRenderWindow = &Data.renderWindow[index];
        CreateSwapChainRenderTarget(index);
    }
    pIDXGIFactory->MakeWindowAssociation(Data.renderWindow[index].window, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    pDXGIAdapter->Release();
    pIDXGIFactory->Release();
    return index;
}
}   // namespace f4m_141d0b1b0
