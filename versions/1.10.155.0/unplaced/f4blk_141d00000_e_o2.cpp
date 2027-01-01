#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <windows.h>
#include <new>
#include <intrin.h>


// 1.10.163: 0x141d0eb00
namespace f4m_141d0eb00 {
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
        Texture* CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* DAT_14609bf88;

namespace BSGraphics { void RegisterD3DTexture(ID3D11Texture2D*); }

// src: PC_PDB_2019 0x141d0eb00
BSGraphics::Texture* BSGraphics::Renderer::CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA initial;
    initial.pSysMem = 0;
    initial.SysMemPitch = auiWidth * 4;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = auiWidth;
    desc.Height = auiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    ID3D11Texture2D* resource;
    if (SUCCEEDED(DAT_14609bf88->CreateTexture2D(&desc, initial.pSysMem ? &initial : 0, &resource)) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        const DXGI_FORMAT format = desc.Format;
        texture->Header.width = static_cast<unsigned short>(auiWidth);
        texture->Header.height = static_cast<unsigned short>(auiHeight);
        texture->Header.format = static_cast<unsigned char>(format);
        texture->Header.mipCount = 1;
        texture->Header.flags = 0;
        texture->Header.tileMode = 0;
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;
        D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
        view.Format = desc.Format;
        view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        view.Texture2D.MipLevels = desc.MipLevels;
        DAT_14609bf88->CreateShaderResourceView(resource, &view, &texture->pSRView);
        texture->pUAView = 0;
    }
    return texture;
}
}   // namespace f4m_141d0eb00
