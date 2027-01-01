#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include <d3dcommon.h>
#include <dxgiformat.h>
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_resizeimage.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { template <int T, int U, int V> struct ArrayConstPolicy; }
namespace Scaleform { namespace Render { class DepthStencilSurface; class Image; class ImageBase; class MappedTextureBase; class MemoryManager; class Palette; class Texture; class TextureCache; class TextureManagerLocks; class ThreadCommandQueue; struct ImageFillMode; template <class T> class Matrix2x4; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace D3D1x { class TextureManager; struct TextureFormat; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

struct TextureFormat : public Scaleform::Render::TextureFormat {
    struct Mapping {
        Scaleform::Render::ImageFormat Format;  // 0x0
        DXGI_FORMAT D3DFormat;  // 0x4
        unsigned char BytesPerPixel;  // 0x8
        D3D_FEATURE_LEVEL MinFeatureLevel;  // 0xc
        void (*CopyFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);  // 0x10
        void (*UncopyFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);  // 0x18
    };
    TextureFormat(const Scaleform::Render::D3D1x::TextureFormat::Mapping *apMapping, unsigned long aiValue) :
        pMapping(apMapping),
        D3DUsage(aiValue) {
    }
    virtual Scaleform::Render::ImageFormat GetImageFormat() const { return pMapping->Format; }
    virtual Scaleform::Render::ImageBase::CopyScanlineFunc GetScanlineCopyFn() const;
    virtual Scaleform::Render::ImageBase::CopyScanlineFunc GetScanlineUncopyFn() const;
    DXGI_FORMAT GetD3DFormat() const { return pMapping->D3DFormat; }
    const Scaleform::Render::D3D1x::TextureFormat::Mapping * pMapping;  // 0x8
    unsigned long D3DUsage;  // 0x10
};

class Texture : public Scaleform::Render::Texture {
public:
    struct HWTextureDesc {
        Scaleform::Render::Size<unsigned long> Size;  // 0x0
        ID3D11Texture2D * pTexture;  // 0x8
        ID3D11ShaderResourceView * pView;  // 0x10
        ID3D11Texture2D * pStagingTexture;  // 0x18
    };
    Texture(Scaleform::Render::TextureManagerLocks *, ID3D11Texture2D *, Scaleform::Render::Size<unsigned long>, Scaleform::Render::ImageBase *);
    Texture(Scaleform::Render::TextureManagerLocks *, const Scaleform::Render::D3D1x::TextureFormat *, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageBase *);
    virtual ~Texture();
    virtual Scaleform::Render::Size<unsigned long> GetTextureSize(unsigned int auiValue) const { return pTextures[auiValue].Size; }
    Scaleform::Render::D3D1x::TextureManager * GetManager() const;
    virtual bool IsValid() const { return pTextures != 0; }
    bool Initialize(ID3D11Texture2D *);
    virtual bool Initialize();
    virtual void ReleaseHWTextures(bool);
    virtual void ApplyTexture(unsigned int, const Scaleform::Render::ImageFillMode &);
    virtual Scaleform::Render::Image * GetImage() const { return static_cast<Scaleform::Render::Image *>(pImage); }
    virtual Scaleform::Render::ImageFormat GetFormat() const { return GetImageFormat(); }
    const Scaleform::Render::D3D1x::TextureFormat * GetTextureFormat() const {
        return static_cast<const Scaleform::Render::D3D1x::TextureFormat *>(pFormat);
    }
    const Scaleform::Render::D3D1x::TextureFormat::Mapping * GetTextureFormatMapping() const;
    virtual void GetUVGenMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool Update(const Scaleform::Render::Texture::UpdateDesc *, unsigned int, unsigned int);
protected:
    virtual void computeUpdateConvertRescaleFlags(bool, bool, Scaleform::Render::ImageFormat, Scaleform::Render::ResizeImageType &, Scaleform::Render::ImageFormat &, bool &);
public:
    static const unsigned char MaxTextureCount;
    Scaleform::Render::D3D1x::Texture::HWTextureDesc * pTextures;  // 0x58
    Scaleform::Render::D3D1x::Texture::HWTextureDesc Texture0;  // 0x60
};

class DepthStencilSurface : public Scaleform::Render::DepthStencilSurface {
public:
    DepthStencilSurface(Scaleform::Render::TextureManagerLocks *, const Scaleform::Render::Size<unsigned long> &);
    virtual ~DepthStencilSurface();
    virtual bool Initialize();
    ID3D11Texture2D * pDepthStencilSurface;  // 0x38
    ID3D11DepthStencilView * pDepthStencilSurfaceView;  // 0x40
};

class MappedTexture : public Scaleform::Render::MappedTextureBase {
public:
    MappedTexture();
    virtual bool Map(Scaleform::Render::Texture *, unsigned int, unsigned int);
    virtual void Unmap(bool);
};

class TextureManager : public Scaleform::Render::TextureManager {
public:
    typedef Scaleform::ArrayConstPolicy<8, 8, 0> KillListArrayPolicy;
    typedef Scaleform::ArrayLH<ID3D11Resource *, 72, Scaleform::ArrayConstPolicy<8, 8, 0> > D3DResourceArray;
    typedef Scaleform::ArrayLH<ID3D11View *, 72, Scaleform::ArrayConstPolicy<8, 8, 0> > D3DViewArray;
    virtual Scaleform::Render::Texture * CreateTexture(ID3D11Texture2D *, Scaleform::Render::Size<unsigned long>, Scaleform::Render::ImageBase *);
    virtual Scaleform::Render::DepthStencilSurface * CreateDepthStencilSurface(ID3D11Texture2D *);
private:
    void initTextureFormats();
    virtual Scaleform::Render::MappedTextureBase & getDefaultMappedTexture() { return MappedTexture0; }
    virtual Scaleform::Render::MappedTextureBase * createMappedTexture();
    virtual void processTextureKillList();
    virtual void processInitTextures();
public:
    TextureManager(ID3D11Device *, ID3D11DeviceContext *, void *, Scaleform::Render::ThreadCommandQueue *, Scaleform::Render::TextureCache *);
    virtual ~TextureManager();
    void Reset();
    void SetSamplerState(unsigned int, unsigned int, ID3D11ShaderResourceView **, ID3D11SamplerState *);
    virtual void BeginScene();
    virtual Scaleform::Render::Texture * CreateTexture(Scaleform::Render::ImageFormat, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageBase *, Scaleform::Render::MemoryManager *);
    virtual unsigned int GetTextureUseCaps(Scaleform::Render::ImageFormat);
    bool IsMultiThreaded() const;
    virtual Scaleform::Render::DepthStencilSurface * CreateDepthStencilSurface(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::MemoryManager *);
    virtual bool IsDrawableImageFormat(Scaleform::Render::ImageFormat format) const { return static_cast<unsigned int>(format - 1) <= 1; }
    ID3D11Device * GetDevice() const { return pDevice; }
    ID3D11DeviceContext * GetDeviceContext() const { return pDeviceContext; }
    void SetDeviceContext(ID3D11DeviceContext *);
private:
    static const unsigned int SamplerTypeCount;
    static const int MaximumStages;
    ID3D11Device * pDevice;  // 0xb0
    ID3D11DeviceContext * pDeviceContext;  // 0xb8
    Scaleform::Render::D3D1x::MappedTexture MappedTexture0;  // 0xc0
    Scaleform::ArrayLH<ID3D11Resource *, 72, Scaleform::ArrayConstPolicy<8, 8, 0> > D3DTextureKillList;  // 0x198
    Scaleform::ArrayLH<ID3D11View *, 72, Scaleform::ArrayConstPolicy<8, 8, 0> > D3DTexViewKillList;  // 0x1b0
    ID3D11SamplerState * SamplerStates[4];  // 0x1c8
    ID3D11SamplerState * CurrentSamplers[4];  // 0x1e8
    ID3D11View * CurrentTextures[4];  // 0x208
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
