#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0ed50
// BSGraphics::Renderer::CreateTextureFromRenderTarget   bsgraphicsrenderer.cpp:5062
namespace f4m_141d0ed60 {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

class BSEventFlag;
extern unsigned int DAT_146541f88;
namespace BSGraphics { struct ResourceCacheAllocator; }
class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};
namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(DAT_146541f88),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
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
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromRenderTarget(unsigned int aiRenderTarget);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* BSGraphics_pDevice;

// src: PC_PDB_2019 0x141d0ed60
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromRenderTarget(unsigned int aiRenderTarget)
{
    Texture* texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
    RenderTarget& target = Data.renderTargets[aiRenderTarget];
    BSGraphics_pDevice->CreateShaderResourceView(target.texture, 0, &texture->pSRView);
    if (target.uaView)
        BSGraphics_pDevice->CreateUnorderedAccessView(target.texture, 0, &texture->pUAView);
    texture->uiRefCount = 1;
    return texture;
}
}   // namespace f4m_141d0ed60
