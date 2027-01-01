#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d4aa00
// BSD3DResourceCreator::CreateTextureRequested   bsd3dresourcecreator.cpp:1661
namespace f4m_141d4aa10 {
extern "C" void* imp_Sleep;
extern "C" volatile int BSGraphics_PresentBarrier;
extern "C" void* DAT_146542b90;
extern "C" char BSGraphics_gRenderer;
extern "C" void BSGraphics_RegisterD3DTexture(void* ptr);
extern "C" void BSGraphics_Renderer_DecRef(void* a, void* b);

struct Cls_141d4aa10 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    volatile long refCount30;
    uint32_t unk34;
};

struct Cls_141d4aa10_b {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSD3DResourceCreator_CreateTextureRequested(Cls_141d4aa10_b* self, Cls_141d4aa10_b* arg)
{
    Cls_141d4aa10* rdi = static_cast<Cls_141d4aa10*>(arg->unk00);
    if (rdi->unk34 > 1) {
        int eax = BSGraphics_PresentBarrier;
        if (eax != 0) {
            do {
                reinterpret_cast<void(__stdcall*)(unsigned long)>(imp_Sleep)(1);
                eax = BSGraphics_PresentBarrier;
            } while (eax != 0);
        }
        void** vtbl = *reinterpret_cast<void***>(DAT_146542b90);
        reinterpret_cast<void(*)(void*, void*, void*, void*)>(vtbl[5])(DAT_146542b90, arg->unk10, arg->unk08, &rdi->unk08);
        BSGraphics_RegisterD3DTexture(rdi->unk08);
    }
    _InterlockedDecrement(&rdi->refCount30);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, rdi);
}
}   // namespace f4m_141d4aa10

// @f4 0x141d4aa90
// BSD3DResourceCreator::CreateDeferredTextureCopyRequested   bsd3dresourcecreator.cpp:1675
namespace f4m_141d4aaa0 {
// src: PC_PDB_2019 0x141d4aaa0 BSD3DResourceCreator::CreateDeferredTextureCopyRequested
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
struct DXGI_SAMPLE_DESC { unsigned int Count; unsigned int Quality; };
struct D3D11_TEXTURE2D_DESC {
  unsigned int Width, Height, MipLevels, ArraySize, Format;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned int Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV { unsigned int MostDetailedMip; unsigned int MipLevels; };
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  unsigned int Format;
  unsigned int ViewDimension;
  union { D3D11_TEX2D_SRV Texture2D; unsigned int pad[4]; };
};
struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Texture2D;
struct ID3D11ShaderResourceView;
struct ID3D11Device {
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3(); virtual void VSlot4();
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pData, ID3D11Texture2D** ppTex);
  virtual void VSlot6();
  virtual long CreateShaderResourceView(ID3D11Texture2D* pRes, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppView);
};
extern ID3D11Device* DAT_146542b90;  // src: reasoned (D3D device)
extern volatile int BSGraphics_PresentBarrier;   // src: reasoned (device lock flag)
namespace BSGraphics {
struct Texture {
  char pad0[0x28];
  unsigned short uiHeight;
  unsigned short uiWidth;
  unsigned char ucMipCount;
  unsigned char ucFormat;
  char pad2e[2];
  volatile long iRefCount;
  unsigned int uiState;
};
struct DeferredTextureCopyInfo {
  Texture* pOriginalTexture;
  ID3D11Texture2D* pNewTexture2D;
  ID3D11ShaderResourceView* pNewSRView;
  D3D11_SUBRESOURCE_DATA* pSubResourceData;
  unsigned int DegradeLevel;
};
}
void BSGraphics_RegisterD3DTexture(ID3D11Texture2D* t);
void BSTLocklessQueue_PtrSingleProdCons_Add(void* queue, BSGraphics::DeferredTextureCopyInfo* p);
class BSD3DResourceCreator {
public:
  void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo);
  void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* p);
  char pad0[0x58f00];
  char DeferredTextureCopyQueue[0x100];
};
void BSD3DResourceCreator_ReleaseDeferredTextureCopy(BSD3DResourceCreator* self, BSGraphics::DeferredTextureCopyInfo* p);

static inline void WaitForDevice() { while (BSGraphics_PresentBarrier) Sleep(1); }

void BSD3DResourceCreator::CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo)
{
  if (apDeferredTextureCopyInfo->pOriginalTexture->uiState > 1) {
    BSGraphics::Texture* pTex = apDeferredTextureCopyInfo->pOriginalTexture;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = pTex->uiWidth >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.Height = pTex->uiHeight >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.MipLevels = pTex->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    desc.ArraySize = 1;
    desc.Format = pTex->ucFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    WaitForDevice();
    DAT_146542b90->CreateTexture2D(&desc, apDeferredTextureCopyInfo->pSubResourceData, &apDeferredTextureCopyInfo->pNewTexture2D);
    apDeferredTextureCopyInfo->pSubResourceData = 0;
    BSGraphics_RegisterD3DTexture(apDeferredTextureCopyInfo->pNewTexture2D);
    D3D11_SHADER_RESOURCE_VIEW_DESC srv;
    memset(&srv, 0, sizeof(srv));
    srv.Format = apDeferredTextureCopyInfo->pOriginalTexture->ucFormat;
    srv.ViewDimension = 4;
    srv.Texture2D.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    WaitForDevice();
    DAT_146542b90->CreateShaderResourceView(apDeferredTextureCopyInfo->pNewTexture2D, &srv, &apDeferredTextureCopyInfo->pNewSRView);
    BSTLocklessQueue_PtrSingleProdCons_Add(DeferredTextureCopyQueue, apDeferredTextureCopyInfo);
    _InterlockedDecrement(&apDeferredTextureCopyInfo->pOriginalTexture->iRefCount);
  } else {
    BSD3DResourceCreator_ReleaseDeferredTextureCopy(this, apDeferredTextureCopyInfo);
  }
}
}   // namespace f4m_141d4aaa0

// @f4 0x141d4ac10
// BSD3DResourceCreator::CreateSRVRequested   bsd3dresourcecreator.cpp:1721
namespace f4m_141d4ac20 {
// The argument object is a reference-counted task descriptor.
struct ArgDesc {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    void* completion;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count30;
    uint32_t unk34;
    uint32_t unk38;
    volatile long refs3c;
    uint32_t unk40;
    volatile long refs44;
    uint32_t count48;
};

// The 24-byte submission record handed to the sink.
struct SubmitRecord {
    uint32_t type;
    uint32_t subType;
    uint32_t countA;
    uint32_t countB;
    uint32_t flags;
    uint32_t reserved;
};

// A sink with a virtual submission entry point at vtable slot 7.  src: RTTI
struct TaskSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void submit(void* source, SubmitRecord* record, void* completion) = 0;
};

extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" TaskSink* DAT_146542b90;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

void BSD3DResourceCreator_CreateSRVRequested(void* unused, ArgDesc* arg)
{
    (void)unused;
    _InterlockedIncrement(&arg->refs3c);
    if (!arg->completion) {
        SubmitRecord record = {};
        record.subType = 0xb;
        record.type = 0x27;
        record.countA = arg->count48 >> 2;
        record.countB = arg->count30 >> 2;
        record.flags = 1;

        while (BSGraphics_PresentBarrier)
            Sleep(1);

        DAT_146542b90->submit(arg->ptr00, &record, &arg->completion);
    }
    _InterlockedDecrement(&arg->refs44);
}
}   // namespace f4m_141d4ac20
