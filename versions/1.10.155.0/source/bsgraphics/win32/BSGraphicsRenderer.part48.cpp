#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0ee20
// BSGraphics::Renderer::CreateTextureFromBuffer   bsgraphicsrenderer.cpp:5081
namespace f4m_141d0ee30 {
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

namespace DirectX
{
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT format);
}

namespace BSGraphics
{
    enum Usage
    {
        USAGE_DEFAULT = 0,
        USAGE_IMMUTABLE = 1,
        USAGE_DYNAMIC = 2,
        USAGE_STAGING = 3
    };

    enum Format {};

    unsigned int GetFormatBPP(Format aeFormat);
    void RegisterD3DTexture(ID3D11Texture2D*);
    struct ResourceCacheAllocator;
}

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
        Texture* CreateTextureFromBuffer(
            unsigned int auiWidth,
            unsigned int auiHeight,
            char* apBuffer,
            bool abSRGB,
            bool abUAV,
            Usage aeUsage,
            Format aeFormat,
            bool abMipMaps);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* BSGraphics_pDevice;

static inline void InitTexHeader(BSGraphics::TextureHeader& h, unsigned int w, unsigned int ht, DXGI_FORMAT f)
{
    h.width = static_cast<unsigned short>(w);
    h.height = static_cast<unsigned short>(ht);
    h.mipCount = 1;
    h.flags = 0;
    h.tileMode = 0;
    h.format = static_cast<unsigned char>(f);
}

// src: PC_PDB_2019 0x141d0ee30
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromBuffer(
    unsigned int auiWidth,
    unsigned int auiHeight,
    char* apBuffer,
    bool abSRGB,
    bool abUAV,
    Usage aeUsage,
    Format aeFormat,
    bool abMipMaps)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA initial;
    initial.pSysMem = apBuffer;
    initial.SysMemPitch = (GetFormatBPP(aeFormat) >> 3) * auiWidth;

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = auiWidth;
    desc.Height = auiHeight;
    desc.MipLevels = abMipMaps ? 0 : 1;
    desc.ArraySize = 1;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = static_cast<D3D11_USAGE>(aeUsage);
    desc.Format = static_cast<DXGI_FORMAT>(aeFormat);
    desc.BindFlags = (aeUsage == USAGE_STAGING) ? 0 : D3D11_BIND_SHADER_RESOURCE;

    if (abSRGB) {
        desc.Format = DirectX::MakeSRGB(static_cast<DXGI_FORMAT>(aeFormat));
    }
    if (abUAV) {
        desc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    }

    switch (aeUsage) {
    case USAGE_DEFAULT:
        desc.CPUAccessFlags = 0;
        break;
    case USAGE_DYNAMIC:
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        break;
    case USAGE_STAGING:
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
        break;
    }
    desc.MiscFlags = 0;

    ID3D11Texture2D* resource;
    HRESULT hr;
    if (apBuffer) {
        hr = BSGraphics_pDevice->CreateTexture2D(&desc, &initial, &resource);
    } else {
        hr = BSGraphics_pDevice->CreateTexture2D(&desc, 0, &resource);
    }
    if (SUCCEEDED(hr) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        InitTexHeader(texture->Header, auiWidth, auiHeight, desc.Format);
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;

        if (aeUsage == USAGE_STAGING) {
            texture->pSRView = 0;
        } else {
            D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
            view.Format = desc.Format;
            view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            view.Texture2D.MipLevels = abMipMaps ? -1 : desc.MipLevels;
            BSGraphics_pDevice->CreateShaderResourceView(resource, &view, &texture->pSRView);

            if (abUAV) {
                BSGraphics_pDevice->CreateUnorderedAccessView(resource, 0, &texture->pUAView);
            } else {
                texture->pUAView = 0;
            }
        }
    }
    return texture;
}
}   // namespace f4m_141d0ee30
