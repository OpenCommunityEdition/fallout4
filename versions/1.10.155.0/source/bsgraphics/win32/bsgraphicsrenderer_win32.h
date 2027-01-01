#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include <d3dcommon.h>
#include <dxgi.h>
#include <dxgiformat.h>
#include <dxgitype.h>
#include <windows.h>
#undef small // rpcndr.h defines it, Havok has variables of this name
#include "bscore/bscoremath.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bsthashmap.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSD3DResourceCreator;
class BSEventFlag;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSGraphics { class Buffer; class ComputeShader; class ConstantGroup; class DomainShader; class HullShader; class IndexBuffer; class PixelShader; class StructuredBuffer; class Texture; class VertexBuffer; class VertexShader; struct ImmutableConstantBuffer; struct RendererShadowState; struct TextureHeader; struct TextureStreamData; }

namespace BSGraphics {

struct TextureHeader {
    TextureHeader(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int auiMipCount, unsigned int auiFlags) {
        uiWidth = static_cast<unsigned short>(auiWidth);
        uiHeight = static_cast<unsigned short>(auiHeight);
        uiMipCount = static_cast<unsigned char>(auiMipCount);
        uiFormat = static_cast<unsigned char>(aeFormat);
        uiFlags = static_cast<unsigned char>(auiFlags);
        uiTilemode = 0;
    }
    TextureHeader() : ui64(0) {}
    void Set(unsigned int auiWidth, unsigned int auiHeight, DXGI_FORMAT aeFormat, unsigned int auiMipCount, unsigned int auiFlags) {
        uiWidth = auiWidth;
        uiHeight = auiHeight;
        uiMipCount = auiMipCount;
        uiFormat = aeFormat;
        uiFlags = auiFlags;
        uiTilemode = 0;
    }
    const BSGraphics::TextureHeader & operator=(const BSGraphics::TextureHeader & arRhs) {
        ui64 = arRhs.ui64;
        uiTilemode = 0;
        return *this;
    }
    union {
        unsigned __int64 ui64;  // 0x0
        struct {
            unsigned short uiHeight;  // 0x0
            unsigned short uiWidth;  // 0x2
            unsigned char uiMipCount;  // 0x4
            unsigned char uiFormat;  // 0x5
            unsigned char uiFlags;  // 0x6
            unsigned char uiTilemode;  // 0x7
        };
    };
};

struct CommandBufferPlatform {
    ID3D11InputLayout * pIl;  // 0x0
    BSGraphics::VertexBuffer * pVb;  // 0x8
    BSGraphics::IndexBuffer * pIb;  // 0x10
    BSGraphics::ImmutableConstantBuffer * pPSPerGeometryConstants;  // 0x18
    ID3D11BlendState * pBlend;  // 0x20
    unsigned int uiStride;  // 0x28
};

struct CommandBufferTexture {
    unsigned int uislot;  // 0x0
    BSGraphics::Texture ** ppTexture;  // 0x8
    ID3D11SamplerState ** pSs;  // 0x10
};

struct RendererInitOSData {
    HWND__ * hWnd;  // 0x0
    HINSTANCE__ * hInstance;  // 0x8
    __int64 (*pWndProc)(HWND__ *, unsigned int, unsigned __int64, __int64);  // 0x10
    HICON__ * hIcon;  // 0x18
    const char * pClassName;  // 0x20
    unsigned int uiAdapter;  // 0x28
    int bCreateSwapChainRenderTarget;  // 0x2c
};

struct RendererInitWindowData {
    HWND__ * hWnd;  // 0x0
};

struct RendererSwapChainData {
    HWND__ * hWnd;  // 0x0
};

struct RendererInitReturn {
    HWND__ * hwnd;  // 0x0
};

struct RenderTarget {
    ID3D11Texture2D * pTexture;  // 0x0
    ID3D11Texture2D * pCopyTexture;  // 0x8
    ID3D11RenderTargetView * pRTView;  // 0x10
    ID3D11ShaderResourceView * pSRView;  // 0x18
    ID3D11ShaderResourceView * pCopySRView;  // 0x20
    ID3D11UnorderedAccessView * pUAView;  // 0x28
};

struct CubeMapRenderTarget {
    ID3D11Texture2D * pTexture;  // 0x0
    ID3D11RenderTargetView * pRTView[6];  // 0x8
    ID3D11ShaderResourceView * pSRView;  // 0x38
};

struct DepthStencilTarget {
    ID3D11Texture2D * pTexture;  // 0x0
    ID3D11DepthStencilView * pDSView[4];  // 0x8
    ID3D11DepthStencilView * pDSViewReadOnlyDepth[4];  // 0x28
    ID3D11DepthStencilView * pDSViewReadOnlyStencil[4];  // 0x48
    ID3D11DepthStencilView * pDSViewReadOnlyDepthStencil[4];  // 0x68
    ID3D11ShaderResourceView * pSRViewDepth;  // 0x88
    ID3D11ShaderResourceView * pSRViewStencil;  // 0x90
};

class Texture {
public:
    Texture() :
        pSRView(0),
        pTexture2D(0),
        pUAView(0),
        pStreamData(0),
        pRequestEventToWait(0),
        PendingRequests(0),
        uiRefCount(0),
        uiCreationFrame(gState.uiFrameCount),
        uiMinLOD(0),
        uiDegradeLevel(0),
        usDesiredDegradeLevel(0),
        usFlags(0) {
    }
    static const unsigned char usCanUpgradeC;
    static const unsigned char BusyUpgradingOrDegradingC;
    ID3D11ShaderResourceView * pSRView;  // 0x0
    ID3D11Texture2D * pTexture2D;  // 0x8
    ID3D11UnorderedAccessView * pUAView;  // 0x10
    BSGraphics::TextureStreamData * pStreamData;  // 0x18
    BSEventFlag * pRequestEventToWait;  // 0x20
    BSGraphics::TextureHeader Header;  // 0x28
    BSTAtomicValue<unsigned int> PendingRequests;  // 0x30
    unsigned int uiRefCount;  // 0x34
    unsigned int uiCreationFrame;  // 0x38
    unsigned char uiMinLOD;  // 0x3c
    unsigned char uiDegradeLevel;  // 0x3d
    unsigned char usDesiredDegradeLevel;  // 0x3e
    unsigned char usFlags;  // 0x3f
};

class Buffer {
public:
    Buffer() :
        pBuffer(0),
        pData(0),
        pNext(0),
        pShaderResource(0),
        pUnorderedAccess(0),
        pRequestEventToWait(0),
        uiMaxDataSize(0xffffffff),
        uiDataSize(0),
        uiRefCount(0),
        SRAcquire(0),
        UAVAcquire(0),
        PendingRequests(0),
        DataOffset(0),
        InvalidCpuData(false),
        HeapAllocated(false),
        PendingCopy(false) {
    }
    ID3D11Buffer * pBuffer;  // 0x0
    void * pData;  // 0x8
    BSGraphics::Buffer * pNext;  // 0x10
    ID3D11ShaderResourceView * pShaderResource;  // 0x18
    ID3D11UnorderedAccessView * pUnorderedAccess;  // 0x20
    BSEventFlag * pRequestEventToWait;  // 0x28
    unsigned int uiMaxDataSize;  // 0x30
    unsigned int uiDataSize;  // 0x34
    unsigned int uiRefCount;  // 0x38
    BSTAtomicValue<unsigned int> SRAcquire;  // 0x3c
    BSTAtomicValue<unsigned int> UAVAcquire;  // 0x40
    BSTAtomicValue<unsigned int> PendingRequests;  // 0x44
    unsigned int DataOffset;  // 0x48
    bool InvalidCpuData;  // 0x4c
    bool HeapAllocated;  // 0x4d
    volatile bool PendingCopy;  // 0x4e
};

struct DeferredTextureCopyInfo {
    BSGraphics::Texture * pOriginalTexture;  // 0x0
    ID3D11Texture2D * pNewTexture2D;  // 0x8
    ID3D11ShaderResourceView * pNewSRView;  // 0x10
    D3D11_SUBRESOURCE_DATA * pSubResourceData;  // 0x18
    unsigned int DegradeLevel;  // 0x20
};

class VertexBuffer : public BSGraphics::Buffer {
public:
    VertexBuffer() {}
};

class IndexBuffer : public BSGraphics::Buffer {
public:
    IndexBuffer() {}
};

class ByteBuffer : public BSGraphics::Buffer {
public:
    ByteBuffer() {}
};

struct ImmutableConstantBuffer {
    ImmutableConstantBuffer() : pBuffer(0), pSrcData(0), pRequestEventToWait(0), PendingRequests(0), RefCount(0) {}
    ID3D11Buffer * pBuffer;  // 0x0
    void * pSrcData;  // 0x8
    BSEventFlag * pRequestEventToWait;  // 0x10
    BSTAtomicValue<unsigned int> PendingRequests;  // 0x18
    unsigned int RefCount;  // 0x1c
};

class TriShape {
public:
    TriShape(unsigned __int64 aVertexDesc, BSGraphics::VertexBuffer * apVB, BSGraphics::IndexBuffer * apIB, unsigned int aInitialRefcount) :
        uiVertexDesc(aVertexDesc),
        pVB(apVB),
        pIB(apIB),
        uiRefCount(aInitialRefcount) {
    }
    TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
    BSGraphics::VertexBuffer * QVertexBuffer() const { return pVB; }
    unsigned __int64 uiVertexDesc;  // 0x0
    BSGraphics::VertexBuffer * pVB;  // 0x8
    BSGraphics::IndexBuffer * pIB;  // 0x10
    unsigned int uiRefCount;  // 0x18
};

class DynamicTriShape : public BSGraphics::TriShape {
public:
    DynamicTriShape(unsigned __int64 aVertexDesc, BSGraphics::VertexBuffer * apVB, BSGraphics::IndexBuffer * apIB, unsigned int aInitialRefcount, unsigned int aDynamicBufferSize) {
        uiVertexDesc = aVertexDesc;
        pVB = apVB;
        uiRefCount = aInitialRefcount;
        pIB = apIB;
        uiDynamicBufferSize = aDynamicBufferSize;
    }
    DynamicTriShape() {
        uiVertexDesc = 0;
        pVB = 0;
        pIB = 0;
        uiRefCount = 0;
        uiDynamicBufferSize = 0;
    }
    unsigned int uiDynamicBufferSize;  // 0x20
};

class DynamicTriShapeDrawData {
public:
    DynamicTriShapeDrawData() : pBuffer(0), Offset(0) {}
    ID3D11Buffer * pBuffer;  // 0x0
    unsigned int Offset;  // 0x8
};

class TriShapeDataAccess {
public:
    ID3D11Query * pQuery;  // 0x0
    ID3D11Buffer * pBuffer;  // 0x8
    BSGraphics::Buffer * pVB;  // 0x10
    BSGraphics::Buffer * pIB;  // 0x18
    unsigned int uiVBSize;  // 0x20
    void * pData;  // 0x28
    unsigned short * pIndices;  // 0x30
};

class TextureAccess {
public:
    D3D11_MAPPED_SUBRESOURCE MappedResource;  // 0x0
};

class LineShape : public BSGraphics::TriShape {
public:
    LineShape() {
        uiVertexDesc = 0;
        pVB = 0;
        pIB = 0;
        uiRefCount = 0;
    }
};

class DynamicLineShape : public BSGraphics::LineShape {
public:
    DynamicLineShape() {
        uiVertexDesc = 0;
        pVB = 0;
        pIB = 0;
        uiRefCount = 0;
        uiDynamicBufferOffset = 0;
        uiDynamicBufferSize = 0;
        DynamicBufferIndex = 0xffffffff;
    }
    unsigned int uiDynamicBufferOffset;  // 0x20
    unsigned int uiDynamicBufferSize;  // 0x24
    unsigned int DynamicBufferIndex;  // 0x28
};

class StructuredBuffer {
public:
    StructuredBuffer() :
        pBuffer(0),
        pShaderResource(0),
        pUnorderedAccess(0),
        pReadBackBuffer(0),
        pQuery(0),
        pRequestEventToWait(0),
        PendingRequests(0),
        uiElements(0),
        uiRefCount(0) {
    }
    ID3D11Buffer * pBuffer;  // 0x0
    ID3D11ShaderResourceView * pShaderResource;  // 0x8
    ID3D11UnorderedAccessView * pUnorderedAccess;  // 0x10
    ID3D11Buffer * pReadBackBuffer;  // 0x18
    ID3D11Query * pQuery;  // 0x20
    BSEventFlag * pRequestEventToWait;  // 0x28
    BSTAtomicValue<unsigned int> PendingRequests;  // 0x30
    unsigned int uiElements;  // 0x34
    unsigned int uiRefCount;  // 0x38
};

struct CommandBufferShaderResource {
    enum SRStage : unsigned char {
        VertexShader,
        PixelShader,
    };
    enum SRBufferType : unsigned char {
        StructuredBuffer,
        Buffer,
    };
    union {
        BSGraphics::StructuredBuffer * pStructuredBuffer;  // 0x0
        BSGraphics::Buffer * pBuffer;  // 0x0
    };
    unsigned char Slot;  // 0x8
    BSGraphics::CommandBufferShaderResource::SRStage Stage;  // 0x9
    BSGraphics::CommandBufferShaderResource::SRBufferType BufferType;  // 0xa
};

class OcclusionQuery {
public:
    OcclusionQuery() : pOcclusionQuery(0), uiInUse(1) {}
    ID3D11Query * pOcclusionQuery;  // 0x0
    unsigned int uiInUse;  // 0x8
};

class ConstantGroup {
public:
    ID3D11Buffer * pBuffer;  // 0x0
    float * pData;  // 0x8
    bool DataIsCpuWorkBuffer;  // 0x10
};

class VertexShader {
public:
    void * GetByteCodeBuffer() const { return const_cast<VertexShader *>(this + 1); }
    unsigned int uiID;  // 0x0
    ID3D11VertexShader * pShader;  // 0x8
    unsigned int uiByteCodeSize;  // 0x10
    BSGraphics::ConstantGroup ConstantBuffers[3];  // 0x18
    unsigned __int64 uiShaderDesc;  // 0x60
    unsigned char ConstantTable[32];  // 0x68
};

class HullShader {
public:
    void * GetByteCodeBuffer() const { return const_cast<HullShader *>(this + 1); }
    unsigned int uiID;  // 0x0
    ID3D11HullShader * pShader;  // 0x8
    unsigned int uiByteCodeSize;  // 0x10
    BSGraphics::ConstantGroup ConstantBuffers[3];  // 0x18
    unsigned __int64 uiShaderDesc;  // 0x60
    unsigned char ConstantTable[32];  // 0x68
};

class DomainShader {
public:
    void * GetByteCodeBuffer() const { return const_cast<DomainShader *>(this + 1); }
    unsigned int uiID;  // 0x0
    ID3D11DomainShader * pShader;  // 0x8
    unsigned int uiByteCodeSize;  // 0x10
    BSGraphics::ConstantGroup ConstantBuffers[3];  // 0x18
    unsigned __int64 uiShaderDesc;  // 0x60
    unsigned char ConstantTable[32];  // 0x68
};

class PixelShader {
public:
    unsigned int uiID;  // 0x0
    ID3D11PixelShader * pShader;  // 0x8
    BSGraphics::ConstantGroup ConstantBuffers[3];  // 0x10
    unsigned char ConstantTable[32];  // 0x58
};

class ComputeShader {
public:
    void * GetByteCodeBuffer() const { return const_cast<ComputeShader *>(this + 1); }
    unsigned int uiID;  // 0x0
    ID3D11ComputeShader * pShader;  // 0x8
    unsigned int uiByteCodeSize;  // 0x10
    BSGraphics::ConstantGroup ConstantBuffers[3];  // 0x18
    unsigned __int64 uiShaderDesc;  // 0x60
    unsigned char ConstantTable[32];  // 0x68
};

struct RendererShadowState {
    RendererShadowState() :
        bReadOnlyDepth(false),
        bReadOnlyStencil(false),
        UsesVertexIndexBuffer(true),
        iCubeMapRenderTarget(-1),
        iCubeMapRenderTargetView(-1),
        eSetDepthStencilMode(SRTM_CLEAR),
        eSetCubeMapRenderTargetMode(SRTM_CLEAR),
        CurrentRenderTargetIndex(-1),
        CurrentDepthStencilTargetIndex(-1),
        CurrentCubeMapRenderTargetIndex(-1),
        eDepthStencilDepthMode(DEPTH_STENCIL_DEPTH_MODE_DISABLED),
        eDepthStencilStencilMode(DEPTH_STENCIL_STENCIL_MODE_DISABLED),
        eDepthStencilExMode(DEPTH_STENCIL_EX_DISABLED),
        bAlphaTestEnabled(false),
        fAlphaTestRef(0.0f),
        eTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST),
        PosAdjust(NiPoint3::ZERO),
        PreviousPosAdjust(NiPoint3::ZERO),
        ClearStencil(0) {
        for (unsigned int i = 0; i < 8; i++) {
            iRenderTargets[i] = -1;
            eSetRenderTargetMode[i] = SRTM_CLEAR;
        }
        for (unsigned int i = 0; i < 16; i++) {
            eDSTextureAddressMode[i] = TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
            ePSTextureAddressMode[i] = TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
            eCSTextureAddressMode[i] = TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
            eDSTextureFilterMode[i] = TEXTURE_FILTER_MODE_ANISO;
            ePSTextureFilterMode[i] = TEXTURE_FILTER_MODE_ANISO;
            eCSTextureFilterMode[i] = TEXTURE_FILTER_MODE_ANISO;
            uiDSTextureMinLodMode[i] = 0;
            uiPSTextureMinLodMode[i] = 0;
            uiCSTextureMinLodMode[i] = 0;
            eVSTextureAddressMode[i] = TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
            eVSTextureFilterMode[i] = TEXTURE_FILTER_MODE_ANISO;
            uiVSTextureMinLodMode[i] = 0;
        }
        ClearColor[0] = PreviousClearColor[0] = 0.3f;
        ClearColor[1] = PreviousClearColor[1] = 0.3f;
        ClearColor[2] = PreviousClearColor[2] = 0.3f;
        ClearColor[3] = PreviousClearColor[3] = 1.0f;
        Invalidate();
    }

    // Forgets what is set, so that the next flush sets everything again.
    void Invalidate() {
        uiDirty = 0xFFFFFFFF;
        uiVSTextureDirty = 0xFFFF;
        uiVSTextureStateDirty = 0xFFFF;
        uiDSTextureDirty = 0xFFFF;
        uiDSTextureStateDirty = 0xFFFF;
        uiPSTextureDirty = 0xFFFF;
        uiPSTextureStateDirty = 0xFFFF;
        uiCSTextureDirty = 0xFFFF;
        uiCSTextureStateDirty = 0xFFFF;
        uiCSUAVDirty = 0xFF;
        for (unsigned int i = 0; i < 16; i++) {
            pVSTexture[i] = nullptr;
            pDSTexture[i] = nullptr;
            pPSTexture[i] = nullptr;
            pCSTexture[i] = nullptr;
        }
        for (unsigned int i = 0; i < 8; i++)
            pCSUAV[i] = nullptr;
        for (unsigned int i = 0; i < 3; i++) {
            pVertexConstantBuffer[i] = nullptr;
            pPixelConstantBuffer[i] = nullptr;
            pDomainConstantBuffer[i] = nullptr;
            pHullConstantBuffer[i] = nullptr;
        }
        pCurrentVertexShader = nullptr;
        pCurrentDomainShader = nullptr;
        pCurrentHullShader = nullptr;
        pCurrentPixelShader = nullptr;
    }

    void SetDirty(int aiFlag) { uiDirty |= 1 << aiFlag; }
    void SetClean(int aiFlag) { uiDirty &= ~(1 << aiFlag); }
    void SetTextureDirty(int aiFlag) { uiPSTextureDirty |= 1 << aiFlag; }
    void SetTextureStateDirty(int aiFlag) { uiPSTextureStateDirty |= 1 << aiFlag; }
    void SetVSTextureDirty(int aiFlag) { uiVSTextureDirty |= 1 << aiFlag; }
    void SetVSTextureStateDirty(int aiFlag) { uiVSTextureStateDirty |= 1 << aiFlag; }
    void SetDSTextureDirty(int aiFlag) { uiDSTextureDirty |= 1 << aiFlag; }
    void SetCSTextureDirty(int aiFlag) { uiCSTextureDirty |= 1 << aiFlag; }
    void SetDSTextureStateDirty(int aiFlag) { uiDSTextureStateDirty |= 1 << aiFlag; }
    void SetCSTextureStateDirty(int aiFlag) { uiCSTextureStateDirty |= 1 << aiFlag; }
    void SetCSUAVDirty(int aiFlag) { uiCSUAVDirty |= 1 << aiFlag; }
    int IsDirty(int aiFlag) { return uiDirty & (1 << aiFlag); }
    void Clean(bool abIsComputeShader) {
        if (abIsComputeShader)
            uiDirty &= ~0xFFFFFFDF;
        else
            uiDirty = 0;
    }
    void CleanCSUAV();
    bool QSameStates(const BSGraphics::RendererShadowState & otherState);
    int uiDirty;  // 0x0
    int uiVSTextureDirty;  // 0x4
    int uiVSTextureStateDirty;  // 0x8
    int uiDSTextureDirty;  // 0xc
    int uiDSTextureStateDirty;  // 0x10
    int uiPSTextureDirty;  // 0x14
    int uiPSTextureStateDirty;  // 0x18
    int uiCSTextureDirty;  // 0x1c
    int uiCSTextureStateDirty;  // 0x20
    int uiCSUAVDirty;  // 0x24
    bool bReadOnlyDepth;  // 0x28
    bool bReadOnlyStencil;  // 0x29
    bool UsesVertexIndexBuffer;  // 0x2a
    int iRenderTargets[8];  // 0x2c
    int iDepthStencil;  // 0x4c
    int iDepthStencilSlice;  // 0x50
    int iCubeMapRenderTarget;  // 0x54
    int iCubeMapRenderTargetView;  // 0x58
    BSGraphics::SetRenderTargetMode eSetRenderTargetMode[8];  // 0x5c
    BSGraphics::SetRenderTargetMode eSetDepthStencilMode;  // 0x7c
    BSGraphics::SetRenderTargetMode eSetCubeMapRenderTargetMode;  // 0x80
    int CurrentRenderTargetIndex;  // 0x84
    int CurrentDepthStencilTargetIndex;  // 0x88
    int CurrentCubeMapRenderTargetIndex;  // 0x8c
    D3D11_VIEWPORT ViewPort;  // 0x90
    BSGraphics::DepthStencilDepthMode eDepthStencilDepthMode;  // 0xa8
    BSGraphics::DepthStencilStencilMode eDepthStencilStencilMode;  // 0xac
    BSGraphics::DepthStencilExtraMode eDepthStencilExMode;  // 0xb0
    unsigned int uiStencilRef;  // 0xb4
    BSGraphics::RasterStateFillMode eRasterStateFillMode;  // 0xb8
    BSGraphics::RasterStateCullMode eRasterStateCullMode;  // 0xbc
    BSGraphics::RasterStateDepthBiasMode eRasterStateDepthBiasMode;  // 0xc0
    BSGraphics::RasterStateScissorMode eRasterStateScissorMode;  // 0xc4
    BSGraphics::AlphaBlendMode eAlphaBlendMode;  // 0xc8
    BSGraphics::AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;  // 0xcc
    BSGraphics::AlphaBlendWriteMode eAlphaBlendWriteMode;  // 0xd0
    bool bAlphaTestEnabled;  // 0xd4
    float fAlphaTestRef;  // 0xd8
    BSGraphics::TextureAddressMode eVSTextureAddressMode[16];  // 0xdc
    BSGraphics::TextureFilterMode eVSTextureFilterMode[16];  // 0x11c
    ID3D11ShaderResourceView * pVSTexture[16];  // 0x160
    unsigned int uiVSTextureMinLodMode[16];  // 0x1e0
    BSGraphics::TextureAddressMode eDSTextureAddressMode[16];  // 0x220
    BSGraphics::TextureFilterMode eDSTextureFilterMode[16];  // 0x260
    ID3D11ShaderResourceView * pDSTexture[16];  // 0x2a0
    unsigned int uiDSTextureMinLodMode[16];  // 0x320
    BSGraphics::TextureAddressMode ePSTextureAddressMode[16];  // 0x360
    BSGraphics::TextureFilterMode ePSTextureFilterMode[16];  // 0x3a0
    ID3D11ShaderResourceView * pPSTexture[16];  // 0x3e0
    unsigned int uiPSTextureMinLodMode[16];  // 0x460
    BSGraphics::TextureAddressMode eCSTextureAddressMode[16];  // 0x4a0
    BSGraphics::TextureFilterMode eCSTextureFilterMode[16];  // 0x4e0
    ID3D11ShaderResourceView * pCSTexture[16];  // 0x520
    unsigned int uiCSTextureMinLodMode[16];  // 0x5a0
    ID3D11UnorderedAccessView * pCSUAV[8];  // 0x5e0
    ID3D11Buffer * pVertexConstantBuffer[3];  // 0x620
    ID3D11Buffer * pPixelConstantBuffer[3];  // 0x638
    ID3D11Buffer * pDomainConstantBuffer[3];  // 0x650
    ID3D11Buffer * pHullConstantBuffer[3];  // 0x668
    unsigned __int64 uiVertexDesc;  // 0x680
    BSGraphics::VertexShader * pCurrentVertexShader;  // 0x688
    BSGraphics::DomainShader * pCurrentDomainShader;  // 0x690
    BSGraphics::HullShader * pCurrentHullShader;  // 0x698
    BSGraphics::PixelShader * pCurrentPixelShader;  // 0x6a0
    D3D_PRIMITIVE_TOPOLOGY eTopology;  // 0x6a8
    NiPoint3A PosAdjust;  // 0x6b0
    NiPoint3A PreviousPosAdjust;  // 0x6c0
    BSGraphics::ViewData CameraData;  // 0x6d0
    float ClearColor[4];  // 0x8e0
    float PreviousClearColor[4];  // 0x8f0
    unsigned char ClearStencil;  // 0x900
};

#ifdef BETAVERSION
struct RenderStatsEntry {
    unsigned int uiDrawCount;
    unsigned int uiTriangleCount;
    unsigned __int64 uiTextureMemory;
};
#endif

class Context {
public:
    Context();
    void BeginDrawContext();
    void EndDrawContext();
    BSGraphics::ConstantGroup & GetConstantBuffer(BSGraphics::ComputeShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup & GetConstantBuffer(BSGraphics::HullShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup & GetConstantBuffer(BSGraphics::DomainShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup & GetConstantBuffer(BSGraphics::PixelShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    BSGraphics::ConstantGroup & GetConstantBuffer(BSGraphics::VertexShader * apShader, BSGraphics::ConstantGroupLevel aeLevel);
    void Reset();
    ID3D11DeviceContext * pDeferredContext;  // 0x0
    ID3D11Buffer * ShaderConstantBuffer[541];  // 0x8
    ID3D11Buffer * VertexShaderConstantBufferTechnique[20];  // 0x10f0
    ID3D11Buffer * VertexShaderConstantBufferMaterial[10];  // 0x1190
    ID3D11Buffer * VertexShaderConstantBufferGeometry[28];  // 0x11e0
    ID3D11Buffer * HullShaderConstantBufferTechnique[20];  // 0x12c0
    ID3D11Buffer * HullShaderConstantBufferMaterial[10];  // 0x1360
    ID3D11Buffer * HullShaderConstantBufferGeometry[20];  // 0x13b0
    ID3D11Buffer * DomainShaderConstantBufferTechnique[20];  // 0x1450
    ID3D11Buffer * DomainShaderConstantBufferMaterial[10];  // 0x14f0
    ID3D11Buffer * DomainShaderConstantBufferGeometry[20];  // 0x1540
    ID3D11Buffer * PixelShaderConstantBufferTechnique[36];  // 0x15e0
    ID3D11Buffer * PixelShaderConstantBufferMaterial[20];  // 0x1700
    ID3D11Buffer * PixelShaderConstantBufferGeometry[40];  // 0x17a0
    ID3D11Buffer * ComputeShaderConstantBufferTechnique[20];  // 0x18e0
    ID3D11Buffer * ComputeShaderConstantBufferMaterial[20];  // 0x1980
    ID3D11Buffer * ComputeShaderConstantBufferGeometry[34];  // 0x1a20
    ID3D11Buffer * AlphaTestConstantBuffer;  // 0x1b30
    ID3D11Buffer * PerFrameConstantBuffer;  // 0x1b38
    ID3D11Buffer * ComputeConstantBuffer;  // 0x1b40
    ID3D11Buffer * InstanceTransformConstantBuffer;  // 0x1b48
    BSGraphics::ConstantGroup MiscConstantGroup;  // 0x1b50
    BSGraphics::RendererShadowState ShadowState;  // 0x1b70
    BSGraphics::RendererShadowState LastDrawCallShadowState;  // 0x2480
    ID3D11Buffer * pDynamicVertexBuffer[8];  // 0x2d90
    ID3D11Query * pDynamicVertexBufferAvailQuery[8];  // 0x2dd0
    int bDynamicVertexBufferAvail[8];  // 0x2e10
    unsigned int uiCurrentDynamicVertexBuffer;  // 0x2e30
    unsigned int uiCurrentDynamicVertexBufferOffset;  // 0x2e34
    ID3D11Buffer * pSharedParticleIndexBuffer;  // 0x2e38
    ID3D11Buffer * pSharedParticleStaticBuffer;  // 0x2e40
    BSGraphics::ConstantGroup VertexConstantBuffersA[3];  // 0x2e48
    BSGraphics::ConstantGroup PixelConstantBuffersA[3];  // 0x2e90
    BSGraphics::ConstantGroup DomainConstantBuffersA[3];  // 0x2ed8
    BSGraphics::ConstantGroup HullConstantBuffersA[3];  // 0x2f20
    BSGraphics::ConstantGroup ComputeConstantBuffersA[3];  // 0x2f68
    BSTHashMap<unsigned __int64, ID3D11InputLayout *, BSTDefaultScatterTable> InputLayoutMap;  // 0x2fb0
    ID3D11InputLayout * pParticleShaderInputLayout;  // 0x2fe0
#ifdef BETAVERSION
    unsigned int uiCurrentRenderStatsGroup;
    RenderStatsEntry RenderStatsA[10];
#endif
};

class CmdBuffer {
public:
    CmdBuffer();
    ID3D11CommandList * pCmdList;  // 0x0
};

struct RendererWindow {
    RendererWindow() :
        hWnd(0),
        iWindowX(0),
        iWindowY(0),
        uiWindowWidth(0),
        uiWindowHeight(0),
        pSwapChain(0) {
        SwapChainRenderTarget.pTexture = 0;
        SwapChainRenderTarget.pCopyTexture = 0;
        SwapChainRenderTarget.pRTView = 0;
        SwapChainRenderTarget.pSRView = 0;
        SwapChainRenderTarget.pCopySRView = 0;
    }
    HWND__ * hWnd;  // 0x0
    int iWindowX;  // 0x8
    int iWindowY;  // 0xc
    long uiWindowWidth;  // 0x10
    long uiWindowHeight;  // 0x14
    IDXGISwapChain * pSwapChain;  // 0x18
    BSGraphics::RenderTarget SwapChainRenderTarget;  // 0x20
};

struct RendererData {
    RendererData() :
        D3DResourceCreator(nullptr),
        uiAdapter(0),
        ScaleMode(DXGI_MODE_SCALING_UNSPECIFIED),
        ScanlineMode(DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED),
        bFullScreen(FALSE),
        bAppFullScreen(false),
        bBorderlessWindow(false),
        bVSync(false),
        bInitialized(false),
        bRequestWindowSizeChange(false),
        pDevice(nullptr),
        pContext(nullptr),
        bNVAPIEnabled(false) {
        BSmemset(pRenderTargetsA, 0, sizeof(pRenderTargetsA));
        BSmemset(pDepthStencilTargetsA, 0, sizeof(pDepthStencilTargetsA));
    }
    BSGraphics::RendererShadowState * pShadowState;  // 0x0
    BSD3DResourceCreator * D3DResourceCreator;  // 0x8
    unsigned int uiAdapter;  // 0x10
    DXGI_RATIONAL DesiredRefreshRate;  // 0x14
    DXGI_RATIONAL ActualRefreshRate;  // 0x1c
    DXGI_MODE_SCALING ScaleMode;  // 0x24
    DXGI_MODE_SCANLINE_ORDER ScanlineMode;  // 0x28
    int bFullScreen;  // 0x2c
    bool bAppFullScreen;  // 0x30
    bool bBorderlessWindow;  // 0x31
    bool bVSync;  // 0x32
    bool bInitialized;  // 0x33
    bool bRequestWindowSizeChange;  // 0x34
    unsigned int uiNewWidth;  // 0x38
    unsigned int uiNewHeight;  // 0x3c
    unsigned int uiPresentInterval;  // 0x40
    ID3D11Device * pDevice;  // 0x48
    ID3D11DeviceContext * pContext;  // 0x50
    BSGraphics::RendererWindow RenderWindowA[32];  // 0x58
    BSGraphics::RenderTarget pRenderTargetsA[101];  // 0xa58
    BSGraphics::DepthStencilTarget pDepthStencilTargetsA[13];  // 0x1d48
    BSGraphics::CubeMapRenderTarget pCubeMapRenderTargetsA[2];  // 0x2500
    BSCriticalSection RendererLock;  // 0x2580
    const char * pClassName;  // 0x25a8
    HINSTANCE__ * hInstance;  // 0x25b0
    bool bNVAPIEnabled;  // 0x25b8
};

struct ScaleformRendererParameters {
    ID3D11Device * pD3DDevice;  // 0x0
    ID3D11DeviceContext * pDeviceContext;  // 0x8
};

class DynamicTriShapeData {
public:
    DynamicTriShapeData() : pVB(0), DataStride(0) {}
    BSGraphics::VertexBuffer * pVB;  // 0x0
    unsigned int DataStride;  // 0x8
};

}  // namespace BSGraphics
