#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d1d5e0
// BSGraphics::RendererData::RendererData   bsgraphicsrenderer_win32.h:1093
namespace f4m_141d1d5f0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct HWND__;
struct HINSTANCE__;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
class BSD3DResourceCreator;

struct DXGI_RATIONAL
{
    unsigned int Numerator;
    unsigned int Denominator;
};

enum DXGI_MODE_SCALING
{
    DXGI_MODE_SCALING_UNSPECIFIED = 0
};

enum DXGI_MODE_SCANLINE_ORDER
{
    DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED = 0
};

class BSCriticalSection
{
public:
    BSCriticalSection() { InitializeCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(CriticalSection)); }

    uint64_t CriticalSection[5];
};

namespace BSGraphics
{
    class RendererShadowState;

    struct RenderTarget
    {
        uint8_t unk00[0x30];
    };

    struct DepthStencilTarget
    {
        uint8_t unk00[0x98];
    };

    struct CubeMapRenderTarget
    {
        uint8_t unk00[0x80];
    };

    struct RendererWindow
    {
        RendererWindow()
            : hWnd(0), iWindowX(0), iWindowY(0), uiWindowWidth(0), uiWindowHeight(0), pSwapChain(0),
              unk20(0), unk28(0), unk30(0), unk38(0), unk40(0)
        {
        }

        HWND__* hWnd;
        int iWindowX;
        int iWindowY;
        unsigned int uiWindowWidth;
        unsigned int uiWindowHeight;
        IDXGISwapChain* pSwapChain;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        uint32_t unk48;
    };

    struct RendererData
    {
        RendererData();

        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
        unsigned int uiAdapter;
        DXGI_RATIONAL DesiredRefreshRate;
        DXGI_RATIONAL ActualRefreshRate;
        DXGI_MODE_SCALING ScaleMode;
        DXGI_MODE_SCANLINE_ORDER ScanlineMode;
        int bFullScreen;
        bool bAppFullScreen;
        bool bBorderlessWindow;
        bool bVSync;
        bool bInitialized;
        bool bRequestWindowSizeChange;
        unsigned int uiNewWidth;
        unsigned int uiNewHeight;
        unsigned int uiPresentInterval;
        ID3D11Device* pDevice;
        ID3D11DeviceContext* pContext;
        RendererWindow RenderWindowA[32];
        RenderTarget pRenderTargetsA[101];
        DepthStencilTarget pDepthStencilTargetsA[13];
        CubeMapRenderTarget pCubeMapRenderTargetsA[1];
        BSCriticalSection RendererLock;
        const char* pClassName;
        HINSTANCE__* hInstance;
        bool bNVAPIEnabled;
    };

    // src: PC_PDB_2019 0x141d1d5f0
    RendererData::RendererData()
        : D3DResourceCreator(0), uiAdapter(0), ScaleMode(DXGI_MODE_SCALING_UNSPECIFIED),
          ScanlineMode(DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED), bFullScreen(0), bAppFullScreen(false),
          bBorderlessWindow(false), bVSync(false), bInitialized(false), bRequestWindowSizeChange(false),
          pDevice(0), pContext(0), bNVAPIEnabled(false)
    {
        memset(pRenderTargetsA, 0, sizeof(pRenderTargetsA));
        memset(pDepthStencilTargetsA, 0, sizeof(pDepthStencilTargetsA));
    }
}
}   // namespace f4m_141d1d5f0

// @f4 0x141d1d690
// BSGraphics::RendererShadowState::RendererShadowState   bsgraphicsrenderer_win32.h:746
namespace f4m_141d1d6a0 {
// src: PC_PDB_2019 0x141d1d6a0

struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Buffer;

struct NiPoint2 {
    float x;   // +0x00
    float y;   // +0x04
};

__declspec(align(16)) struct NiPoint3A {
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
    float w;   // +0x0c
};

template <class T>
struct NiRect {
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    T m_left;     // +0x00
    T m_right;    // +0x04
    T m_top;      // +0x08
    T m_bottom;   // +0x0c
};

struct D3D11_VIEWPORT {
    float TopLeftX;   // +0x00
    float TopLeftY;   // +0x04
    float Width;      // +0x08
    float Height;     // +0x0c
    float MinDepth;   // +0x10
    float MaxDepth;   // +0x14
};

struct XMMATRIX {
    __m128 r[4];   // +0x00
};

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;

namespace BSGraphics {

class VertexShader;
class DomainShader;
class HullShader;
class PixelShader;

struct ViewData {
    ViewData() : kViewPort(0.0f, 1.0f, 1.0f, 0.0f), kViewDepthRange(NiPoint2_ZERO) {}

    NiRect<float> kViewPort;                           // +0x00
    NiPoint2 kViewDepthRange;                          // +0x10
    __m128 kViewUp;                                    // +0x20
    __m128 kViewRight;                                 // +0x30
    __m128 kViewDir;                                   // +0x40
    XMMATRIX kViewMat;                                 // +0x50
    XMMATRIX kProjMat;                                 // +0x90
    XMMATRIX kViewProjMat;                             // +0xd0
    XMMATRIX kUnknownMat1;                             // +0x110
    XMMATRIX kViewProjMatrixUnjittered;                // +0x150
    XMMATRIX kPreviousViewProjMatrixUnjittered;        // +0x190
    XMMATRIX kProjMatrixUnjittered;                    // +0x1d0
};

class RendererShadowState {
public:
    RendererShadowState();
    void Invalidate();

    int uiDirty;                                       // +0x00
    int uiVSTextureDirty;                              // +0x04
    int uiVSTextureStateDirty;                         // +0x08
    int uiDSTextureDirty;                              // +0x0c
    int uiDSTextureStateDirty;                         // +0x10
    int uiPSTextureDirty;                              // +0x14
    int uiPSTextureStateDirty;                         // +0x18
    int uiCSTextureDirty;                              // +0x1c
    int uiCSTextureStateDirty;                         // +0x20
    int uiCSUAVDirty;                                  // +0x24
    bool bReadOnlyDepth;                               // +0x28
    bool bReadOnlyStencil;                             // +0x29
    bool UsesVertexIndexBuffer;                        // +0x2a
    int iRenderTargets[8];                             // +0x2c
    int iDepthStencil;                                 // +0x4c
    int iDepthStencilSlice;                            // +0x50
    int iCubeMapRenderTarget;                          // +0x54
    int iCubeMapRenderTargetView;                      // +0x58
    int eSetRenderTargetMode[8];                       // +0x5c
    int eSetDepthStencilMode;                          // +0x7c
    int eSetCubeMapRenderTargetMode;                   // +0x80
    int CurrentRenderTargetIndex;                      // +0x84
    int CurrentDepthStencilTargetIndex;                // +0x88
    int CurrentCubeMapRenderTargetIndex;               // +0x8c
    D3D11_VIEWPORT ViewPort;                           // +0x90
    int eDepthStencilDepthMode;                        // +0xa8
    int eDepthStencilStencilMode;                      // +0xac
    int eDepthStencilExMode;                           // +0xb0
    unsigned int uiStencilRef;                         // +0xb4
    int eRasterStateFillMode;                          // +0xb8
    int eRasterStateCullMode;                          // +0xbc
    int eRasterStateDepthBiasMode;                     // +0xc0
    int eRasterStateScissorMode;                       // +0xc4
    int eAlphaBlendMode;                               // +0xc8
    int eAlphaBlendAlphaToCoverage;                    // +0xcc
    int eAlphaBlendWriteMode;                          // +0xd0
    bool bAlphaTestEnabled;                            // +0xd4
    float fAlphaTestRef;                               // +0xd8
    int eVSTextureAddressMode[16];                     // +0xdc
    int eVSTextureFilterMode[16];                      // +0x11c
    ID3D11ShaderResourceView* pVSTexture[16];          // +0x160
    unsigned int uiVSTextureMinLodMode[16];            // +0x1e0
    int eDSTextureAddressMode[16];                     // +0x220
    int eDSTextureFilterMode[16];                      // +0x260
    ID3D11ShaderResourceView* pDSTexture[16];          // +0x2a0
    unsigned int uiDSTextureMinLodMode[16];            // +0x320
    int ePSTextureAddressMode[16];                     // +0x360
    int ePSTextureFilterMode[16];                      // +0x3a0
    ID3D11ShaderResourceView* pPSTexture[16];          // +0x3e0
    unsigned int uiPSTextureMinLodMode[16];            // +0x460
    int eCSTextureAddressMode[16];                     // +0x4a0
    int eCSTextureFilterMode[16];                      // +0x4e0
    ID3D11ShaderResourceView* pCSTexture[16];          // +0x520
    unsigned int uiCSTextureMinLodMode[16];            // +0x5a0
    ID3D11UnorderedAccessView* pCSUAV[8];              // +0x5e0
    ID3D11Buffer* pVertexConstantBuffer[3];            // +0x620
    ID3D11Buffer* pPixelConstantBuffer[3];             // +0x638
    ID3D11Buffer* pDomainConstantBuffer[3];            // +0x650
    ID3D11Buffer* pHullConstantBuffer[3];              // +0x668
    unsigned __int64 uiVertexDesc;                     // +0x680
    VertexShader* pCurrentVertexShader;                // +0x688
    DomainShader* pCurrentDomainShader;                // +0x690
    HullShader* pCurrentHullShader;                    // +0x698
    PixelShader* pCurrentPixelShader;                  // +0x6a0
    int eTopology;                                     // +0x6a8
    NiPoint3A PosAdjust;                               // +0x6b0
    NiPoint3A PreviousPosAdjust;                       // +0x6c0
    ViewData CameraData;                               // +0x6d0
    float ClearColor[4];                               // +0x8e0
    float PreviousClearColor[4];                       // +0x8f0
    unsigned char ClearStencil;                        // +0x900
};

RendererShadowState::RendererShadowState()
    : bReadOnlyDepth(false),
      bReadOnlyStencil(false),
      UsesVertexIndexBuffer(true),
      iCubeMapRenderTarget(-1),
      iCubeMapRenderTargetView(-1),
      eSetDepthStencilMode(0),
      eSetCubeMapRenderTargetMode(0),
      CurrentRenderTargetIndex(-1),
      CurrentDepthStencilTargetIndex(-1),
      CurrentCubeMapRenderTargetIndex(-1),
      eDepthStencilDepthMode(0),
      eDepthStencilStencilMode(0),
      eDepthStencilExMode(0),
      bAlphaTestEnabled(false),
      fAlphaTestRef(0.0f),
      eTopology(4),
      PosAdjust(NiPoint3_ZERO),
      PreviousPosAdjust(NiPoint3_ZERO),
      ClearStencil(0)
{
    for (int i = 0; i < 8; ++i) {
        iRenderTargets[i] = -1;
        eSetRenderTargetMode[i] = 0;
    }
    for (int i = 0; i < 16; ++i) {
        eDSTextureAddressMode[i] = 0;
        ePSTextureAddressMode[i] = 0;
        eCSTextureAddressMode[i] = 0;
        eDSTextureFilterMode[i] = 3;
        ePSTextureFilterMode[i] = 3;
        eCSTextureFilterMode[i] = 3;
        uiDSTextureMinLodMode[i] = 0;
        uiPSTextureMinLodMode[i] = 0;
        uiCSTextureMinLodMode[i] = 0;
        eVSTextureAddressMode[i] = 0;
        eVSTextureFilterMode[i] = 3;
        uiVSTextureMinLodMode[i] = 0;
    }
    ClearColor[0] = PreviousClearColor[0] = 0.3f;
    ClearColor[1] = PreviousClearColor[1] = 0.3f;
    ClearColor[2] = PreviousClearColor[2] = 0.3f;
    ClearColor[3] = PreviousClearColor[3] = 1.0f;
    Invalidate();
}

}  // namespace BSGraphics
}   // namespace f4m_141d1d6a0

// @f4 0x141d1d970
// _com_error::_com_error   comdef.h:273
namespace f4m_141d1d980 {
extern "C" void* DAT_142e35c30;

struct com_error_141d1d980 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

extern "C" com_error_141d1d980* com_error_ctor(com_error_141d1d980* self, uint32_t hr, void* msg, bool copy)
{
    self->unk08 = hr;
    self->unk10 = msg;
    self->unk18 = nullptr;
    self->vtable = &DAT_142e35c30;
    if (msg != nullptr && copy) {
        void** vt = *reinterpret_cast<void***>(msg);
        reinterpret_cast<void(*)(void*)>(vt[1])(msg);
    }
    return self;
}
}   // namespace f4m_141d1d980

// @f4 0x141d1dc40
// DirectX::ScratchImage::~ScratchImage   directxtex.h:179
namespace f4m_141d1dc50 {
void DirectX_ScratchImage_Release();

void DirectX_ScratchImage_dtor(void)
{
    DirectX_ScratchImage_Release();
    return;
}
}   // namespace f4m_141d1dc50

// @f4 0x141d1dc50
// _com_error::~_com_error   comdef.h:288
namespace f4m_141d1dc60 {
extern "C" void* DAT_142e35c30;
extern "C" void* imp_LocalFree;

struct com_error_141d1dc60 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void com_error_dtor(com_error_141d1dc60* self)
{
    self->vtable = &DAT_142e35c30;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    void* q = self->unk18;
    if (q != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*)>(imp_LocalFree)(q);
    }
}
}   // namespace f4m_141d1dc60

// @f4 0x141d1dd50
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_141d1dd60 {
struct Object_141d1dd60
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTObjectArena_Iterator_op_times(const Object_141d1dd60* object)
{
    return object->value;
}
}   // namespace f4m_141d1dd60

// @f4 0x141d1dd60
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_141d1dd70 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_141d1dd70

// @f4 0x141d1dd90
// BSContainer::HashMapDeleter<unsigned __int64,ID3D11InputLayout *>::operator()   bsgraphicsrenderer.cpp:118
namespace f4m_141d1dda0 {
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};



unsigned int BSContainer_HashMapDeleter_op_call(void*, void*, Arg2* apArg2)
{
	apArg2->V2();
	return 1;
}
}   // namespace f4m_141d1dda0

// @f4 0x141d1ddb0
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::`scalar deleting destructor'
namespace f4m_141d1ddc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_dtor(void*, int);

void* BSTObjectArena_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1ddc0

// @f4 0x141d1dfe0
// _com_error::`scalar deleting destructor'
namespace f4m_141d1dff0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e35c30[];
extern "C" __declspec(dllimport) void* LocalFree(void* memory);

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ErrorInfo
{
    virtual long QueryInterface(const void* interfaceId, void** result);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ComError
{
    const void* dispatch;
    long result;
    ErrorInfo* errorInfo;
    wchar_t* message;

    ComError* com_error_scalar_deleting_destructor(uint32_t deletionFlags);
};

ComError* ComError::com_error_scalar_deleting_destructor(uint32_t deletionFlags)
{
    dispatch = DAT_142e35c30;
    if (errorInfo)
        errorInfo->Release();
    if (message)
        LocalFree(message);

    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141d1dff0
