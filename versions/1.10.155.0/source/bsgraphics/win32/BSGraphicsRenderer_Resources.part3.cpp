#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d370a0
// BSGraphics::UnregisterD3DTexture   bsgraphicsrenderer_resources.cpp:733
namespace f4m_141d370b0 {
struct ID3D11Texture2D;
struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};
struct ID3D11Texture2D {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3();
    virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8();
    virtual void* v12();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* desc);
};

namespace BSGraphics {
void UnregisterD3DTexture(ID3D11Texture2D* apTexture);
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flagsLo;
    uint8_t flagsHi;
};
void GetMipSizes(uint32_t* sizes, const TextureHeader& header);
}

extern volatile long BSGraphics_uiTotalTextureCount;
extern uint64_t BSGraphics_uiTotalTextureMemory;

// src: PC_PDB_2019 0x141d370b0
void BSGraphics::UnregisterD3DTexture(ID3D11Texture2D* apTexture)
{
    _InterlockedDecrement(&BSGraphics_uiTotalTextureCount);
    D3D11_TEXTURE2D_DESC desc;
    apTexture->GetDesc(&desc);
    TextureHeader header;
    header.width = (uint16_t)desc.Width;
    header.height = (uint16_t)desc.Height;
    uint8_t mipCount = (uint8_t)desc.MipLevels;
    header.mipCount = mipCount;
    header.flagsLo = 0;
    header.flagsHi = 0;
    header.format = (uint8_t)desc.Format;
    uint32_t uimipSizes[20];
    GetMipSizes(uimipSizes, header);
    uint32_t total = 0;
    for (uint32_t i = 0; i < (uint32_t)mipCount; i++)
        total += uimipSizes[i];
    BSGraphics_uiTotalTextureMemory -= total * desc.ArraySize;
}
}   // namespace f4m_141d370b0

// @f4 0x141d37180
// BSGraphics::LoadTextureData   bsgraphicsrenderer_resources.cpp:753
namespace f4m_141d37190 {
struct IUnknown {
  virtual long QueryInterface(const void *iid, void **object) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Texture2D : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };
enum D3D11_USAGE { D3D11_USAGE_DEFAULT };
enum {
  D3D11_BIND_SHADER_RESOURCE = 8,
  D3D11_RESOURCE_MISC_TEXTURECUBE = 4,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4,
  D3D11_SRV_DIMENSION_TEXTURECUBE = 9
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  unsigned ViewDimension;
  unsigned MostDetailedMip, MipLevels;
  unsigned FirstArraySlice, ArraySize;
};
struct ID3D11Device {
  struct Methods {
    void *earlierMethods[5];
    long (*CreateTexture2D)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *,
                            const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *CreateTexture3D;
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                     ID3D11ShaderResourceView **);
  } *methods;
};
struct DeviceContext {
  struct Methods {
    void *earlierMethods[46];
    void (*CopySubresourceRegion)(DeviceContext *, ID3D11Texture2D *, unsigned,
                                  unsigned, unsigned, unsigned,
                                  ID3D11Texture2D *, unsigned, const void *);
  } *methods;
};

struct BSD3DResourceCreator;
namespace BSGraphics {
class Texture {
public:
  struct TextureHeader {
    unsigned short height, width;
    unsigned char levels, format, flags, tilemode;
  };
  ID3D11ShaderResourceView *view;
  ID3D11Texture2D *texture;
  ID3D11Texture2D *unorderedView;
  void *data;
  void *stream;
  TextureHeader header;
  unsigned flags, refCount;
  unsigned frame;
  unsigned char state, firstMip, extraState1, extraState2;
};
struct Renderer {
  void BSGraphics_Renderer_Lock();
  void BSGraphics_Renderer_Unlock();
};
} // namespace BSGraphics
struct BSD3DResourceCreator {};
struct RendererData {
  void *pShadowState;
  BSD3DResourceCreator *D3DResourceCreator;
};
struct TextureCreationRequest {
  BSGraphics::Texture *apTexture;
  const D3D11_SUBRESOURCE_DATA *apInitData;
  const D3D11_TEXTURE2D_DESC *apDesc;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern ID3D11Device *BSGraphics_pDevice;
extern RendererData *BSGraphics_pData;
extern unsigned char DAT_1465422a1;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;

extern void BSGraphics_GetMipSizes(unsigned int *apOutSizes,
                          const BSGraphics::Texture::TextureHeader &aHeader);
extern void BSGraphics_FillInitData(const BSGraphics::Texture::TextureHeader &aHeader,
                          unsigned int auiSkippedMips, char const *apBuffer,
                          unsigned int auiBufferSize,
                          D3D11_SUBRESOURCE_DATA *apInitData);
extern void BSGraphics_RegisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSGraphics_UnregisterD3DTexture(ID3D11Texture2D *apTexture);
extern void BSD3DResourceCreator_AddDeferredTextureCopy(BSD3DResourceCreator *self,
                          BSGraphics::Texture *apTexture,
                          unsigned int aDegradeLevel,
                          D3D11_SUBRESOURCE_DATA *apSubResourceData);
extern void BSD3DResourceCreator_AddTextureToCreate(BSD3DResourceCreator *self,
                          const TextureCreationRequest &arRequest);
extern void BSD3DResourceCreator_AddSRVToCreate(BSD3DResourceCreator *self,
                          BSGraphics::Texture *__restrict apTexture);
extern void BSGraphics_WaitTextureUntilReady(const BSGraphics::Texture *apTexture);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d37190
void LoadTextureData(Texture *apTexture, const char *apData,
                     unsigned int auiDataSize, unsigned int auiFirstMip) {
  unsigned int uimipsize[100];
  D3D11_SUBRESOURCE_DATA srd[100];
  D3D11_TEXTURE2D_DESC desc;
  BSGraphics_GetMipSizes(uimipsize, apTexture->header);
  unsigned int offset = 0;
  for (unsigned int i = 0; i < auiFirstMip; ++i)
    offset += uimipsize[i];
  BSGraphics_FillInitData(apTexture->header, auiFirstMip, apData + offset,
                auiDataSize - offset, srd);
  if (DAT_1465422a1) {
    ID3D11Texture2D *pnewtex;
    ID3D11ShaderResourceView *pnewsrv;
    desc.Width = apTexture->header.width >> auiFirstMip;
    desc.Height = apTexture->header.height >> auiFirstMip;
    desc.MipLevels = apTexture->header.levels - auiFirstMip;
    desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
    desc.Format = (DXGI_FORMAT)apTexture->header.format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    pnewtex = 0;
    BSGraphics_pDevice->methods->CreateTexture2D(BSGraphics_pDevice, &desc, srd, &pnewtex);
    if (pnewtex) {
      BSGraphics_RegisterD3DTexture(pnewtex);
      D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
      SRVDesc.Format = desc.Format;
      SRVDesc.ViewDimension = desc.MiscFlags ? D3D11_SRV_DIMENSION_TEXTURECUBE
                                             : D3D11_SRV_DIMENSION_TEXTURE2D;
      SRVDesc.MipLevels = desc.MipLevels;
      BSGraphics_pDevice->methods->CreateShaderResourceView(BSGraphics_pDevice, pnewtex,
                                                       &SRVDesc, &pnewsrv);
      if (apTexture->firstMip < apTexture->header.levels) {
        BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
        unsigned int oldMip = apTexture->firstMip;
        for (unsigned int i = oldMip; i < apTexture->header.levels; ++i)
          BSGraphics_pContext->methods->CopySubresourceRegion(
              BSGraphics_pContext, pnewtex, i - auiFirstMip, 0, 0, 0,
              apTexture->texture, i - oldMip, 0);
        BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
      }
      if (apTexture->texture) {
        BSGraphics_UnregisterD3DTexture(apTexture->texture);
        apTexture->texture->Release();
      }
      if (apTexture->view) {
        apTexture->view->Release();
        apTexture->view = 0;
      }
      apTexture->texture = pnewtex;
      apTexture->firstMip = auiFirstMip;
      apTexture->view = pnewsrv;
    }
  } else {
    if (apTexture->texture) {
      BSD3DResourceCreator_AddDeferredTextureCopy(BSGraphics_pData->D3DResourceCreator, apTexture, auiFirstMip,
                    srd);
      apTexture->extraState2 &= 2;
    } else {
      apTexture->firstMip = auiFirstMip;
      desc.Width = apTexture->header.width >> auiFirstMip;
      desc.Height = apTexture->header.height >> auiFirstMip;
      desc.MipLevels = apTexture->header.levels - auiFirstMip;
      desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
      desc.Format = (DXGI_FORMAT)apTexture->header.format;
      desc.SampleDesc.Count = 1;
      desc.SampleDesc.Quality = 0;
      desc.Usage = D3D11_USAGE_DEFAULT;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      desc.CPUAccessFlags = 0;
      desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
      TextureCreationRequest request = {apTexture, srd, &desc};
      BSD3DResourceCreator_AddTextureToCreate(BSGraphics_pData->D3DResourceCreator, request);
      BSD3DResourceCreator_AddSRVToCreate(BSGraphics_pData->D3DResourceCreator, apTexture);
    }
    BSGraphics_WaitTextureUntilReady(apTexture);
  }
}
} // namespace BSGraphics
}   // namespace f4m_141d37190

// @f4 0x141d37510
// BSGraphics::LoadTextureDataToArraySlice   bsgraphicsrenderer_resources.cpp:864
namespace f4m_141d37520 {
enum TextureFormat {
  format_R8G8_B8G8_UNORM = 68,
  format_G8R8_G8B8_UNORM,
  format_BC1_TYPELESS,
  format_BC1_UNORM,
  format_BC1_UNORM_SRGB,
  format_BC2_TYPELESS,
  format_BC2_UNORM,
  format_BC2_UNORM_SRGB,
  format_BC3_TYPELESS,
  format_BC3_UNORM,
  format_BC3_UNORM_SRGB,
  format_BC4_TYPELESS,
  format_BC4_UNORM,
  format_BC4_SNORM,
  format_BC5_TYPELESS,
  format_BC5_UNORM,
  format_BC5_SNORM,
  format_BC6H_TYPELESS = 94,
  format_BC6H_UF16,
  format_BC6H_SF16,
  format_BC7_TYPELESS,
  format_BC7_UNORM,
  format_BC7_UNORM_SRGB
};

struct TextureDesc {
  unsigned width, height, mips, layers;
  TextureFormat format;
  unsigned samples, quality;
  unsigned usage, bindings, cpuAccess, misc;
};
struct Texture;
struct TextureMethods {
  void *resourceMethods[10];
  void (*getDesc)(Texture *, TextureDesc *);
};
struct Texture {
  TextureMethods *methods;
};
struct RenderTexture {
  void *owner;
  Texture *resource;
};
struct DeviceContext;
struct ContextMethods {
  void *beforeUpdate[48];
  void (*update)(DeviceContext *, Texture *, unsigned, const void *,
                 const void *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
struct Renderer {
  void BSGraphics_Renderer_Lock();
  void BSGraphics_Renderer_Unlock();
};
extern Renderer BSGraphics_gRenderer;
extern unsigned BSGraphics_BitsPerPixel(unsigned);
static inline unsigned blockCount(unsigned extent) {
  unsigned n = (extent + 3) / 4;
  return n < 1 ? 1 : n;
}
static inline void surfaceSize(unsigned width, unsigned height,
                               TextureFormat format, unsigned &pitch,
                               unsigned &bytes) {
  bool bc = false, packed = false;
  unsigned block = 0;
  switch (format) {
  case format_BC1_TYPELESS:
  case format_BC1_UNORM:
  case format_BC1_UNORM_SRGB:
  case format_BC4_TYPELESS:
  case format_BC4_UNORM:
  case format_BC4_SNORM:
    bc = true;
    block = 8;
    break;
  case format_BC2_TYPELESS:
  case format_BC2_UNORM:
  case format_BC2_UNORM_SRGB:
  case format_BC3_TYPELESS:
  case format_BC3_UNORM:
  case format_BC3_UNORM_SRGB:
  case format_BC5_TYPELESS:
  case format_BC5_UNORM:
  case format_BC5_SNORM:
  case format_BC6H_TYPELESS:
  case format_BC6H_UF16:
  case format_BC6H_SF16:
  case format_BC7_TYPELESS:
  case format_BC7_UNORM:
  case format_BC7_UNORM_SRGB:
    bc = true;
    block = 16;
    break;
  case format_R8G8_B8G8_UNORM:
  case format_G8R8_G8B8_UNORM:
    packed = true;
    break;
  }
  unsigned rowBytes = 0, rows = 0;
  if (bc) {
    unsigned blocksWide = 0;
    if (width > 0)
      blocksWide = blockCount(width);
    unsigned blocksHigh = 0;
    if (height > 0)
      blocksHigh = blockCount(height);
    rowBytes = blocksWide * block;
    rows = blocksHigh;
  } else if (packed) {
    rowBytes = ((width + 1) >> 1) * 4;
    rows = height;
  } else {
    rowBytes = (width * BSGraphics_BitsPerPixel(format) + 7) / 8;
    rows = height;
  }
  bytes = rowBytes * rows;
  pitch = rowBytes;
}
bool BSGraphics_LoadTextureDataToArraySlice(RenderTexture *source, const unsigned char *data,
                   unsigned length, unsigned arrayIndex) {
  Texture *texture = source->resource;
  TextureDesc desc;
  texture->methods->getDesc(texture, &desc);
  unsigned subresource = desc.mips * arrayIndex;
  unsigned faces = (desc.misc & 4) ? 6 : 1;
  unsigned consumed = 0;
  const unsigned char *cursor = data;
  BSGraphics_gRenderer.BSGraphics_Renderer_Lock();
  for (unsigned face = 0; face < faces; ++face) {
    unsigned width = desc.width, height = desc.height;
    for (unsigned mip = 0; mip < desc.mips; ++mip, ++subresource) {
      unsigned pitch, bytes;
      surfaceSize(width == 0 ? 1u : width, height == 0 ? 1u : height,
                  desc.format, pitch, bytes);
      BSGraphics_pContext->methods->update(BSGraphics_pContext, texture, subresource, 0,
                                     cursor, pitch, 0);
      consumed += bytes;
      if (consumed >= length) {
        cursor = data;
        consumed = 0;
      }
      cursor += bytes;

      width >>= 1;
      height >>= 1;
    }
  }
  BSGraphics_gRenderer.BSGraphics_Renderer_Unlock();
  return true;
}
}   // namespace f4m_141d37520
