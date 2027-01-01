#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_threads.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_resizeimage.h"
#include "scaleform/render/render_threadcommandqueue.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class File; class MemoryHeap; struct ArrayDefaultPolicy; template <int T, int U, int V> struct ArrayConstPolicy; }
namespace Scaleform { namespace Render { class Color; class DepthStencilBuffer; class DepthStencilSurface; class HAL; class Image; class ImageBase; class ImageData; class ImageSwizzler; class ImageUpdate; class ImageUpdateSync; class MappedTextureBase; class MemoryBufferImage; class MemoryManager; class Palette; class RawImage; class RenderTargetData; class Texture; class TextureCache; class TextureManager; class TextureManagerLocks; class ThreadCommandQueue; struct ImageCreateArgs; struct ImageFillMode; struct ImagePlane; struct ImageSwizzlerContext; struct TextureFormat; template <class T> class Matrix2x4; template <class T> class Rect; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

enum ImageTarget {
    ImageTarget_Any,
    ImageTarget_X360 = 0x2000,
    ImageTarget_PS3 = 0x3000,
    ImageTarget_Wii = 0x4000,
    ImageTarget_3DS = 0x5000,
    ImageTarget_PSVita = 0x6000,
    ImageTarget_WiiU = 0x7000,
    ImageTarget_Adreno = 0x8000,
    ImageTarget_DX11 = 0x9000,
    ImageTarget_Orbis = 0xa000,
    ImageTarget_Mask = 0xf000,
};

enum ImageStorage {
    ImageStorage_Linear,
    ImageStorage_Swizzle = 0x10000,
    ImageStorage_Tile = 0x20000,
    ImageStorage_Mask = 0x30000,
};

enum ImageFormat {
    Image_None,
    Image_R8G8B8A8,
    Image_B8G8R8A8,
    Image_R8G8B8,
    Image_B8G8R8,
    Image_A8 = 9,
    Image_R4G4B4A4 = 20,
    Image_DXT1 = 50,
    Image_DXT3,
    Image_DXT5,
    Image_BC1 = 50,
    Image_BC2,
    Image_BC3,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = 50,
    Image_Compressed_End = 65,
    Image_P8 = 100,
    Image_Y8_U2_V2 = 200,
    Image_Y8_U2_V2_A8,
    ImageFormat_Mask = 0xfff,
    Image_Begin_HWSpecific,
    Image_X360_R8G8B8A8 = 0x22001,
    Image_X360_A8 = 0x22009,
    Image_X360_DXT1 = 0x22032,
    Image_X360_DXT3,
    Image_X360_DXT5,
    Image_PS3_R8G8B8A8_SZ = 0x13001,
    Image_PS3_A8_SZ = 0x13009,
    Image_PS3_A8R8G8B8 = 0x3001,
    Image_PS3_R8G8B8 = 0x3003,
    Image_PS3_A8 = 0x3009,
    Image_PS3_DXT1 = 0x3032,
    Image_PS3_DXT3,
    Image_PS3_DXT5,
    Image_Wii_R8G8B8A8 = 0x24001,
    Image_Wii_A8 = 0x24009,
    Image_Wii_DXT1 = 0x4032,
    Image_3DS_R8G8B8A8 = 0x15001,
    Image_3DS_R8G8B8 = 0x15004,
    Image_3DS_A8 = 0x15009,
    Image_3DS_ETC1 = 0x2503a,
    Image_3DS_ETC1_RGBA,
    Image_PSVita_DXT1 = 0x16032,
    Image_PSVita_DXT3,
    Image_PSVita_DXT5,
    Image_WiiU_DXT1 = 0x17032,
    Image_WiiU_DXT3,
    Image_WiiU_DXT5,
    Image_Orbis_BC1 = 0x2a032,
    Image_Orbis_BC2,
    Image_Orbis_BC3,
    Image_Orbis_BC7,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8,
    Image_Conv_B8G8R8A8,
    Image_Conv_A8 = 0x100009,
};

enum ImageFormatSupport {
    ImageFormats_Standard,
    ImageFormats_DXT,
    ImageFormats_PVR = 8,
    ImageFormats_ATITC = 16,
    ImageFormats_ETC = 32,
    ImageFormats_YUV = 256,
    ImageFormats_GXT = 0x1000,
    ImageFormats_GTX = 0x2000,
};

struct ImagePlane {
    ImagePlane(const Scaleform::Render::ImagePlane &arImagePlane) :
        Width(arImagePlane.Width),
        Height(arImagePlane.Height),
        Pitch(arImagePlane.Pitch),
        DataSize(arImagePlane.DataSize),
        pData(arImagePlane.pData) {
    }
    ImagePlane(const Scaleform::Render::Size<unsigned long> &arSize, unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned char *apValue) :
        Width(arSize.Width),
        Height(arSize.Height),
        Pitch(aiValue),
        DataSize(aiValue2),
        pData(apValue) {
    }
    ImagePlane(unsigned long, unsigned long, unsigned __int64, unsigned __int64, unsigned char *);
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    void SetData(const Scaleform::Render::Size<unsigned long> &, unsigned __int64, unsigned __int64, unsigned char *);
    void SetData(unsigned long aiValue, unsigned long aiValue2, unsigned __int64 aiValue3, unsigned __int64 aiValue4, unsigned char *apValue) {
        Width = aiValue;
        Height = aiValue2;
        DataSize = aiValue4;
        Pitch = aiValue3;
        pData = apValue;
    }
    Scaleform::Render::Size<unsigned long> GetSize() const;
    void SetSize(unsigned long, unsigned long);
    void SetSize(const Scaleform::Render::Size<unsigned long> &arSize) {
        Width = arSize.Width;
        Height = arSize.Height;
    }
    void SetNextMipSize() {
        Width = Width >> 1 < 1 ? 1 : Width >> 1;
        Height = Height >> 1 < 1 ? 1 : Height >> 1;
    }
    void operator=(const Scaleform::Render::ImagePlane &arImagePlane) {
        Width = arImagePlane.Width;
        Height = arImagePlane.Height;
        Pitch = arImagePlane.Pitch;
        DataSize = arImagePlane.DataSize;
        pData = arImagePlane.pData;
    }
    bool MatchSizes(const Scaleform::Render::ImagePlane &);
    void GetMipLevel(Scaleform::Render::ImageFormat, unsigned int, Scaleform::Render::ImagePlane *, unsigned int) const;
    const unsigned char * GetScanline(unsigned int) const;
    unsigned char * GetScanline(unsigned int);
    unsigned long Width;  // 0x0
    unsigned long Height;  // 0x4
    unsigned __int64 Pitch;  // 0x8
    unsigned __int64 DataSize;  // 0x10
    unsigned char * pData;  // 0x18
};

enum ImageUse {
    ImageUse_Wrap = 1,
    ImageUse_GenMipmaps,
    ImageUse_Update = 16,
    ImageUse_PartialUpdate = 32,
    ImageUse_MapSimThread = 64,
    ImageUse_MapRenderThread = 128,
    ImageUse_Map_Mask = 192,
    ImageUse_ReadOnly_Mask = 240,
    ImageUse_InitOnly = 256,
    ImageUse_NoDataLoss = 256,
    ImageUse_RenderTarget = 0x400,
};

class Palette {
public:
    bool HasAlpha() const { return HasAlphaFlag; }
    unsigned int GetColorCount() const { return ColorCount; }
    const Scaleform::Render::Color * GetColors() const;
    const Scaleform::Render::Color & operator[](unsigned int) const;
    Scaleform::Render::Color &operator[](unsigned int auiValue) { return Colors[auiValue]; }
    void AddRef() { RefCount++; }
    void Release() {
        if (RefCount.ExchangeAdd_NoSync(-1) == 1)
            Memory::Free(this);
    }
    bool operator==(const Palette &other) const {
        return ColorCount == other.ColorCount && HasAlphaFlag == other.HasAlphaFlag &&
               memcmp(Colors, other.Colors, sizeof(Color) * ColorCount) == 0;
    }
    bool operator!=(const Scaleform::Render::Palette &) const;
    static Scaleform::Render::Palette * Create(unsigned int, bool, Scaleform::MemoryHeap *);
private:
    Scaleform::AtomicInt<int> RefCount;  // 0x0
protected:
    unsigned short ColorCount;  // 0x4
    bool HasAlphaFlag;  // 0x6
    Scaleform::Render::Color Colors[1];  // 0x8
};

class ImageData {
    bool allocPlanes(Scaleform::Render::ImageFormat, unsigned int, bool);
    void freePlanes();
public:
    ImageData(Scaleform::Render::ImageFormat, unsigned long, unsigned long, unsigned __int64, unsigned char *);
    ImageData(Scaleform::Render::ImageFormat, unsigned int, bool);
    ImageData();
    ~ImageData();
    Scaleform::Render::ImageData & operator=(const Scaleform::Render::ImageData &);
    void Clear();
    bool Initialize(const Scaleform::Render::ImageData &, unsigned int, unsigned int);
    void Initialize(Scaleform::Render::ImageFormat, unsigned long, unsigned long, unsigned __int64, unsigned char *);
    void Initialize(Scaleform::Render::ImageFormat, unsigned long, unsigned long, unsigned __int64, unsigned __int64, unsigned char *);
    void Initialize(Scaleform::Render::ImageFormat, unsigned int, Scaleform::Render::ImagePlane *, unsigned int, bool);
    bool Initialize(Scaleform::Render::ImageFormat, unsigned int, bool);
    Scaleform::Render::Palette * GetColorMap() const { return pPalette; }
    void SetPlane(unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned __int64, unsigned __int64, unsigned char *);
    void SetPlane(unsigned int auiValue, const Scaleform::Render::ImagePlane &arImagePlane) { pPlanes[auiValue] = arImagePlane; }
    unsigned int GetPlaneCount() const;
    void GetPlane(unsigned int, Scaleform::Render::ImagePlane *) const;
    const Scaleform::Render::ImagePlane & GetPlaneRef(unsigned int) const;
    Scaleform::Render::ImagePlane & GetPlaneRef(unsigned int);
    unsigned int GetMipLevelCount() const { return LevelCount; }
    void GetMipLevelPlane(unsigned int, unsigned int, Scaleform::Render::ImagePlane *) const;
    Scaleform::Render::ImageFormat GetFormat() const { return Format; }
    Scaleform::Render::ImageFormat GetFormatNoConv() const;
    bool IsCompressed() const;
    bool IsHWSpecific() const;
    bool HasSeparateMipmaps() const { return Flags & 1; }
    unsigned int GetBitsPerPixel() const { return GetFormatBitsPerPixel(Format, 0); }
    unsigned __int64 GetPitch() const { return pPlanes->Pitch; }
    unsigned long GetWidth() const { return pPlanes->Width; }
    unsigned long GetHeight() const { return pPlanes->Height; }
    Scaleform::Render::Size<unsigned long> GetSize() const;
    unsigned char * GetDataPtr() const;
    const unsigned char * GetScanline(unsigned int) const;
    unsigned char * GetScanline(unsigned int);
    unsigned __int64 ComputeHash() const;
    bool operator==(const Scaleform::Render::ImageData &) const;
    void SetPixelAlpha(unsigned int, unsigned int, unsigned char);
    void SetPixelARGB(unsigned int, unsigned int, unsigned long);
    void SetPixelInScanline(unsigned char *, unsigned int, unsigned long);
    void SetPixelRGBA(unsigned int, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
    Scaleform::Render::Color GetPixel(unsigned int, unsigned int) const;
    Scaleform::Render::Color GetPixelInScanline(const unsigned char *, unsigned int) const;
    void Read(Scaleform::File &, unsigned long);
    void Write(Scaleform::File &, unsigned long) const;
    static bool IsFormatCompressed(Scaleform::Render::ImageFormat);
    static unsigned int GetFormatPlaneCount(Scaleform::Render::ImageFormat);
    static unsigned int GetFormatBitsPerPixel(Scaleform::Render::ImageFormat, unsigned int);
    static unsigned __int64 GetFormatPitch(Scaleform::Render::ImageFormat, unsigned long, unsigned int);
    static unsigned __int64 GetFormatScanlineCount(Scaleform::Render::ImageFormat, unsigned long, unsigned int);
    static Scaleform::Render::Size<unsigned long> GetFormatPlaneSize(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int);
    static unsigned __int64 GetMipLevelSize(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int);
    static unsigned __int64 GetMipLevelsSize(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, unsigned int);
    Scaleform::Render::ImageFormat Format;  // 0x0
    unsigned int Use;  // 0x4
    unsigned char Flags;  // 0x8
    unsigned char LevelCount;  // 0x9
    unsigned short RawPlaneCount;  // 0xa
    Scaleform::Render::ImagePlane * pPlanes;  // 0x10
    Scaleform::Ptr<Scaleform::Render::Palette> pPalette;  // 0x18
private:
    Scaleform::Render::ImagePlane Plane0;  // 0x20
};

class ImageSwizzler {
public:
    virtual ~ImageSwizzler() {}
    virtual void Initialize(Scaleform::Render::ImageSwizzlerContext &) {}
    virtual void CacheScanline(Scaleform::Render::ImageSwizzlerContext &, unsigned int);
    virtual void SetPixelInScanline(Scaleform::Render::ImageSwizzlerContext &, unsigned int, Scaleform::Render::Color);
    virtual void SetPixelInScanline(Scaleform::Render::ImageSwizzlerContext &, unsigned int, unsigned long);
    virtual Scaleform::Render::Color GetPixelInScanline(Scaleform::Render::ImageSwizzlerContext &, unsigned int);
};

struct ImageSwizzlerContext {
    ImageSwizzlerContext(Scaleform::Render::ImageSwizzler &, Scaleform::Render::ImageData *);
    void CacheScanline(unsigned int auiValue) { Swizzler.CacheScanline(*this, auiValue); }
    void SetPixelInScanline(unsigned int auiValue, unsigned long aiValue) { Swizzler.SetPixelInScanline(*this, auiValue, aiValue); }
    void SetPixelInScanline(unsigned int, Scaleform::Render::Color);
    Scaleform::Render::Color GetPixelInScanline(unsigned int);
    Scaleform::Render::ImageSwizzlerContext & operator=(const Scaleform::Render::ImageSwizzlerContext &);
    Scaleform::Render::ImageSwizzler & Swizzler;  // 0x0
    unsigned char * pCurrentScanline;  // 0x8
    Scaleform::Render::ImageData * pImage;  // 0x10
    unsigned int CachedBlockY;  // 0x18
    const int * CachedBlockLine;  // 0x20
    Scaleform::Render::ImagePlane * pPlane;  // 0x28
};

class TextureManagerLocks : public Scaleform::RefCountBase<Scaleform::Render::TextureManagerLocks, 72> {
public:
    TextureManagerLocks(Scaleform::Render::TextureManager *);
    virtual ~TextureManagerLocks();
    Scaleform::Render::TextureManager * pManager;  // 0x10
    Scaleform::Lock ImageLock;  // 0x18
    Scaleform::Mutex TextureMutex;  // 0x40
    Scaleform::WaitCondition TextureInitWC;  // 0x68
};

class MappedTextureBase : public Scaleform::NewOverrideBase<72> {
public:
    virtual ~MappedTextureBase();
    virtual bool Map(Scaleform::Render::Texture *, unsigned int, unsigned int) = 0;
    virtual void Unmap(bool);
    MappedTextureBase();
    bool Reserve();
    bool IsMapped();
    Scaleform::Render::Texture * pTexture;  // 0x8
    unsigned int StartMipLevel;  // 0x10
    int LevelCount;  // 0x14
    Scaleform::Render::ImageData Data;  // 0x18
    Scaleform::Render::ImagePlane Planes[4];  // 0x58
};

class Texture : public Scaleform::RefCountBase<Scaleform::Render::Texture, 72>, public Scaleform::ListNode<Scaleform::Render::Texture> {
public:
    enum TextureFlagBits {
        TF_Rescale = 1,
        TF_SWMipGen,
        TF_UserAlloc = 4,
        TF_NoRefCount = 8,
        TF_DoNotDelete = 16,
    };
    enum CreateState {
        State_InitPending,
        State_InitFailed,
        State_Valid,
        State_Lost,
        State_Dead,
    };
    struct UpdateDesc {
        Scaleform::Render::ImagePlane SourcePlane;  // 0x0
        Scaleform::Render::Rect<unsigned long> DestRect;  // 0x20
        unsigned int PlaneIndex;  // 0x30
    };
    virtual bool Initialize() = 0;
    virtual bool IsValid() const = 0;
    virtual Scaleform::Render::Image * GetImage() const = 0;
    virtual Scaleform::Render::ImageFormat GetFormat() const = 0;
    virtual Scaleform::Render::ImageFormat GetImageFormat() const;
    virtual Scaleform::Render::Size<unsigned long> GetTextureSize(unsigned int) const = 0;
    virtual void GetUVGenMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
    virtual void ReleaseHWTextures(bool) = 0;
    virtual void ApplyTexture(unsigned int, const Scaleform::Render::ImageFillMode &) = 0;
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual bool UpdateRenderTargetData(Scaleform::Render::RenderTargetData *, Scaleform::Render::HAL *) { return false; }
    virtual bool UpdateStagingData(Scaleform::Render::RenderTargetData *) { return false; }
    virtual bool Update(const Scaleform::Render::Texture::UpdateDesc *, unsigned int, unsigned int) = 0;
    virtual bool Update();
    virtual unsigned __int64 GetBytes(int *) const;
protected:
    virtual void computeUpdateConvertRescaleFlags(bool, bool, Scaleform::Render::ImageFormat, Scaleform::Render::ResizeImageType &, Scaleform::Render::ImageFormat &, bool &) = 0;
    virtual void uploadImage(Scaleform::Render::ImageData *) {}
public:
    Texture(Scaleform::Render::TextureManagerLocks *, const Scaleform::Render::Size<unsigned long> &, unsigned char, unsigned short, Scaleform::Render::ImageBase *, const Scaleform::Render::TextureFormat *);
    virtual ~Texture();
    Scaleform::Render::TextureManager * GetTextureManager() const;
    Scaleform::Render::Size<unsigned long> GetSize() const;
    unsigned int GetMipmapCount() const;
    unsigned int GetPlaneCount() const;
    unsigned int GetTextureStageCount() const { return TextureCount; }
protected:
    Scaleform::Ptr<Scaleform::Render::TextureManagerLocks> pManagerLocks;  // 0x20
public:
    Scaleform::Render::ImageBase * pImage;  // 0x28
    Scaleform::Render::Size<unsigned long> ImgSize;  // 0x30
    Scaleform::Render::Texture::CreateState State;  // 0x38
    unsigned char MipLevels;  // 0x3c
    unsigned char TextureCount;  // 0x3d
    unsigned short Use;  // 0x3e
    unsigned char TextureFlags;  // 0x40
    Scaleform::Render::MappedTextureBase * pMap;  // 0x48
    const Scaleform::Render::TextureFormat * pFormat;  // 0x50
};

class DepthStencilSurface : public Scaleform::RefCountBase<Scaleform::Render::DepthStencilSurface, 72>, public Scaleform::ListNode<Scaleform::Render::DepthStencilSurface> {
public:
    virtual Scaleform::Render::TextureManager * GetTextureManager() const;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual bool Initialize() = 0;
    DepthStencilSurface(Scaleform::Render::TextureManagerLocks *, const Scaleform::Render::Size<unsigned long> &);
    Scaleform::Ptr<Scaleform::Render::TextureManagerLocks> pManagerLocks;  // 0x20
    Scaleform::Render::Texture::CreateState State;  // 0x28
    Scaleform::Render::Size<unsigned long> Size;  // 0x2c
};

class ImageUpdateSync {
public:
    virtual ~ImageUpdateSync() {}
    virtual void UpdateImage(Scaleform::Render::Image *) = 0;
    virtual void UpdateImage(Scaleform::Render::ImageUpdate *) = 0;
};

class ImageUpdate : public Scaleform::RefCountBase<Scaleform::Render::ImageUpdate, 2> {
public:
    virtual void HandleUpdate(Scaleform::Render::TextureManager *) {}
    ImageUpdate(Scaleform::Render::Image *);
    Scaleform::Render::Image * GetImage();
protected:
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x10
};

struct ImageUpdateQueue {
    typedef Scaleform::ArrayConstPolicy<4, 4, 0> UpdateShrinkPolicy;
    typedef unsigned __int64 UpdateRef;
    void Add(Scaleform::Render::ImageUpdate *);
    void Add(Scaleform::Render::Image *);
    ~ImageUpdateQueue();
    void ProcessUpdates(Scaleform::Render::TextureManager *);
    Scaleform::ArrayLH<unsigned __int64, 72, Scaleform::ArrayConstPolicy<4, 4, 0> > Queue;  // 0x0
};

class TextureManager : public Scaleform::RefCountBase<Scaleform::Render::TextureManager, 72>, public Scaleform::Render::ImageUpdateSync {
public:
    class ServiceCommand : public Scaleform::Render::ThreadCommand {
    public:
        ServiceCommand(Scaleform::Render::TextureManager *);
        virtual void Execute();
    private:
        Scaleform::Render::TextureManager * pManager;  // 0x10
    };
    typedef Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture> TextureList;
    typedef Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface> DepthStencilList;
    virtual Scaleform::Render::Texture * CreateTexture(Scaleform::Render::ImageFormat, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageBase *, Scaleform::Render::MemoryManager *) = 0;
    virtual unsigned int GetTextureFormatSupport() const { return 0; }
    virtual unsigned int GetTextureUseCaps(Scaleform::Render::ImageFormat) = 0;
    virtual bool IsNonPow2Supported(Scaleform::Render::ImageFormat, unsigned short) { return true; }
    virtual Scaleform::Render::DepthStencilSurface * CreateDepthStencilSurface(const Scaleform::Render::Size<unsigned long> &, Scaleform::Render::MemoryManager *) = 0;
    virtual Scaleform::Render::DepthStencilBuffer * CreateDSBuffer(const Scaleform::Render::Size<unsigned long> & size, Scaleform::Render::MemoryManager * manager) {
        return 0;
    }
    virtual bool CanCreateTextureCurrentThread() const;
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual Scaleform::Render::ImageFormat GetDrawableImageFormat() const;
    virtual bool IsDrawableImageFormat(Scaleform::Render::ImageFormat) const;
    virtual Scaleform::Render::ImageSwizzler & GetImageSwizzler() const;
protected:
    virtual void processTextureKillList() {}
    virtual void processInitTextures() {}
    virtual const Scaleform::Render::TextureFormat * getTextureFormat(Scaleform::Render::ImageFormat) const;
    virtual bool isScanlineCompatible(const Scaleform::Render::TextureFormat *) { return true; }
    virtual Scaleform::Render::MappedTextureBase * mapTexture(Scaleform::Render::Texture *, unsigned int, unsigned int);
    virtual Scaleform::Render::MappedTextureBase * mapTexture(Scaleform::Render::Texture * p);
    virtual void unmapTexture(Scaleform::Render::Texture *, bool);
    virtual Scaleform::Render::MappedTextureBase & getDefaultMappedTexture() = 0;
    virtual Scaleform::Render::MappedTextureBase * createMappedTexture() = 0;
public:
    TextureManager(void *, Scaleform::Render::ThreadCommandQueue *, Scaleform::Render::TextureCache *);
    virtual ~TextureManager();
    virtual void UpdateImage(Scaleform::Render::ImageUpdate *);
    virtual void UpdateImage(Scaleform::Render::Image *);
    Scaleform::Render::TextureCache * GetTextureCache() const;
protected:
    Scaleform::Render::TextureManager * getThis() { return this; }
    void processImageUpdates() { ImageUpdates.ProcessUpdates(this); }
    const Scaleform::Render::TextureFormat * precreateTexture(Scaleform::Render::ImageFormat, unsigned int, Scaleform::Render::ImageBase *);
    Scaleform::Render::Texture * postCreateTexture(Scaleform::Render::Texture *, unsigned int);
    Scaleform::Render::DepthStencilSurface * postCreateDepthStencilSurface(Scaleform::Render::DepthStencilSurface *);
    Scaleform::Render::TextureManager::ServiceCommand ServiceCommandInstance;  // 0x18
    void * RenderThreadId;  // 0x30
    Scaleform::Render::ThreadCommandQueue * pRTCommandQueue;  // 0x38
    Scaleform::Ptr<Scaleform::Render::TextureCache> pTextureCache;  // 0x40
    Scaleform::Ptr<Scaleform::Render::TextureManagerLocks> pLocks;  // 0x48
    Scaleform::Render::ImageUpdateQueue ImageUpdates;  // 0x50
    Scaleform::ArrayLH<Scaleform::Render::TextureFormat *, 2, Scaleform::ArrayDefaultPolicy> TextureFormats;  // 0x68
    Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture> Textures;  // 0x80
    Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture> TextureInitQueue;  // 0x90
    Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface> DepthStencilInitQueue;  // 0xa0
};

class ImageBase : public Scaleform::RefCountBaseV<Scaleform::Render::Image, 3> {
public:
    // Converts a line of pixels while it is copied.
    typedef void (*CopyScanlineFunc)(unsigned char *pdest, const unsigned char *psrc, unsigned __int64 size, Palette *ppal, void *arg);

    enum ImageType {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other,
    };
    typedef void (*CopyScanlineFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Type_ImageBase; }
    virtual Scaleform::Render::ImageFormat GetFormat() const = 0;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const = 0;
    virtual Scaleform::Render::Rect<unsigned long> GetRect() const;
    virtual unsigned int GetMipmapCount() const = 0;
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const {
        return false;
    }
    virtual Scaleform::Render::Image * GetAsImage() = 0;
    virtual bool IsDelegate() const { return false; }
    Scaleform::Render::ImageFormat GetFormatNoConv() const;
    static void CopyScanlineDefault(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);
};

class Image : public Scaleform::Render::ImageBase {
public:
    enum TextureLossReason {
        TLR_ManagerDestroyed,
        TLR_DeviceLost,
        TLR_SwappedOut,
    };
    virtual Scaleform::Render::Image * CreateSubImage(const Scaleform::Render::Rect<unsigned long> &, Scaleform::MemoryHeap *);
    virtual unsigned int GetUse() const = 0;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &, Scaleform::MemoryHeap *);
    virtual void GetMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    virtual void SetMatrixInverse(const Scaleform::Render::Matrix2x4<float> &, Scaleform::MemoryHeap *);
    virtual bool GetMatrixInverse(Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int) { return false; }
    virtual bool Unmap() { return false; }
    virtual bool Update();
    virtual bool Update(Scaleform::Render::ImageUpdate *);
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *) { return pTexture.Value; }
    virtual void GetUVGenMatrix(Scaleform::Render::Matrix2x4<float> *, Scaleform::Render::TextureManager *);
    virtual void GetUVNormMatrix(Scaleform::Render::Matrix2x4<float> *, Scaleform::Render::TextureManager *);
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
    virtual Scaleform::Render::MemoryBufferImage * GetAsMemoryImage() { return 0; }
protected:
    void releaseTexture();
    void initTexture_NoAddRef(Scaleform::Render::Texture *);
public:
    Image(Scaleform::Render::Texture *, Scaleform::Render::ImageUpdateSync *);
    virtual ~Image();
    static Scaleform::Render::Image * Create(Scaleform::Render::ImageFormat, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::MemoryHeap *, Scaleform::Render::TextureManager *, Scaleform::Render::ImageUpdateSync *);
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Scaleform::Render::ImageBase::Type_Image; }
    virtual Scaleform::Render::ImageFormat GetFormat() const = 0;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const = 0;
    virtual Scaleform::Render::Rect<unsigned long> GetRect() const;
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const {
        return false;
    }
protected:
    Scaleform::AtomicPtr<Scaleform::Render::Texture> pTexture;  // 0x10
    Scaleform::Render::ImageUpdateSync * pUpdateSync;  // 0x18
    Scaleform::Render::Matrix2x4<float> * pInverseMatrix;  // 0x20
};

class ImageDelegate : public Scaleform::Render::Image {
public:
    ImageDelegate(Scaleform::Render::Image *);
    ImageDelegate();
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const;
    virtual Scaleform::Render::ImageFormat GetFormat() const;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual Scaleform::Render::Rect<unsigned long> GetRect() const;
    virtual unsigned int GetMipmapCount() const;
    virtual void SetMatrix(const Scaleform::Render::Matrix2x4<float> &, Scaleform::MemoryHeap *);
    virtual void GetMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    virtual void SetMatrixInverse(const Scaleform::Render::Matrix2x4<float> &, Scaleform::MemoryHeap *);
    virtual bool GetMatrixInverse(Scaleform::Render::Matrix2x4<float> *) const;
    virtual void GetUVGenMatrix(Scaleform::Render::Matrix2x4<float> *, Scaleform::Render::TextureManager *);
    virtual void GetUVNormMatrix(Scaleform::Render::Matrix2x4<float> *, Scaleform::Render::TextureManager *);
    Scaleform::Render::ImageFormat GetFormatNoConv() const;
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual unsigned int GetUse() const;
    virtual Scaleform::Render::Image * CreateSubImage(const Scaleform::Render::Rect<unsigned long> &, Scaleform::MemoryHeap *);
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
    virtual bool Update(Scaleform::Render::ImageUpdate *);
    virtual bool Update();
    virtual Scaleform::Render::Image * GetAsImage();
    virtual Scaleform::Render::MemoryBufferImage * GetAsMemoryImage();
    virtual bool IsDelegate() const { return true; }
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x28
};

struct ImageCreateArgs {
    ImageCreateArgs(Scaleform::Render::TextureManager *);
    ImageCreateArgs(Scaleform::Render::ImageFormat aeImageFormat, unsigned int auiValue, Scaleform::MemoryHeap *apMemoryHeap, Scaleform::Render::TextureManager *apTextureManager, Scaleform::Render::ImageUpdateSync *apImageUpdateSync) :
        Use(auiValue),
        pHeap(apMemoryHeap),
        pManager(apTextureManager),
        pUpdateSync(apImageUpdateSync),
        Format(aeImageFormat) {
    }
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::Render::ImageUpdateSync * GetUpdateSync() const {
        if (!pUpdateSync) {
            if (pManager)
                return pManager;
            return 0;
        }
        return pUpdateSync;
    }
    unsigned int Use;  // 0x0
    Scaleform::MemoryHeap * pHeap;  // 0x8
    Scaleform::Render::TextureManager * pManager;  // 0x10
    Scaleform::Render::ImageUpdateSync * pUpdateSync;  // 0x18
    Scaleform::Render::ImageFormat Format;  // 0x20
};

class ImageSource : public Scaleform::Render::ImageBase {
public:
    virtual bool IsDecodeOnlyImageCompatible(const Scaleform::Render::ImageCreateArgs &);
    virtual Scaleform::Render::Image * CreateCompatibleImage(const Scaleform::Render::ImageCreateArgs &);
};

class WrapperImageSource : public Scaleform::Render::ImageSource {
public:
    WrapperImageSource(Scaleform::Render::Image *);
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const;
    virtual Scaleform::Render::ImageFormat GetFormat() const;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual unsigned int GetMipmapCount() const;
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Image * CreateCompatibleImage(const Scaleform::Render::ImageCreateArgs &);
    virtual Scaleform::Render::Image * GetAsImage();
protected:
    Scaleform::Ptr<Scaleform::Render::Image> pDelegate;  // 0x10
};

class RawImage : public Scaleform::Render::Image {
protected:
    RawImage();
public:
    virtual ~RawImage();
    void freeData();
    bool hasData() const;
    static Scaleform::Render::RawImage * Create(Scaleform::Render::ImageFormat, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::MemoryHeap *, Scaleform::Render::ImageUpdateSync *);
    bool GetImageData(Scaleform::Render::ImageData *);
    void SetImageData(Scaleform::Render::ImageData *);
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Scaleform::Render::ImageBase::Type_RawImage; }
    virtual Scaleform::Render::ImageFormat GetFormat() const { return Data.Format; }
    virtual unsigned int GetUse() const { return Data.Use; }
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual unsigned int GetMipmapCount() const { return Data.LevelCount; }
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    virtual Scaleform::Render::Image * GetAsImage();
private:
    Scaleform::Render::ImageData Data;  // 0x28
};

class TextureImage : public Scaleform::Render::Image {
public:
    TextureImage(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::Texture *, Scaleform::Render::ImageUpdateSync *);
    void RefreshCachedFormat();
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Scaleform::Render::ImageBase::Type_TextureImage; }
    virtual Scaleform::Render::ImageFormat GetFormat() const { return Format; }
    virtual unsigned int GetUse() const { return Use; }
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual unsigned int GetMipmapCount() const;
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
    virtual Scaleform::Render::Image * GetAsImage();
private:
    Scaleform::Render::ImageFormat Format;  // 0x28
    Scaleform::Render::Size<unsigned long> Size;  // 0x2c
    unsigned int Use;  // 0x34
};

class SubImage : public Scaleform::Render::Image {
public:
    SubImage(Scaleform::Render::Image *, const Scaleform::Render::Rect<unsigned long> &);
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Scaleform::Render::ImageBase::Type_SubImage; }
    virtual Scaleform::Render::ImageFormat GetFormat() const;
    virtual unsigned int GetUse() const;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual unsigned int GetMipmapCount() const;
    virtual Scaleform::Render::Rect<unsigned long> GetRect() const;
    virtual bool GetMatrixInverse(Scaleform::Render::Matrix2x4<float> *) const;
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int) { return false; }
    virtual bool Unmap() { return false; }
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
    Scaleform::Render::Image * GetBaseImage();
    virtual Scaleform::Render::Image * GetAsImage();
private:
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x28
    Scaleform::Render::Rect<unsigned long> SubRect;  // 0x30
};

enum WrapMode {
    Wrap_Repeat,
    Wrap_Clamp,
    Wrap_Mask = 1,
    Wrap_Count,
};

enum SampleMode {
    Sample_Point,
    Sample_Linear = 2,
    Sample_Mask = 2,
    Sample_Count = 2,
    Sample_Shift = 1,
};

enum MipmapMode {
    Mipmap_None,
    Mipmap_2D = 4,
    Mipmap_Count = 2,
    Mipmap_Shift = 2,
};

struct ImageFillMode {
    ImageFillMode(const Scaleform::Render::ImageFillMode &);
    ImageFillMode(Scaleform::Render::WrapMode, Scaleform::Render::SampleMode);
    ImageFillMode() : Fill(0) {}
    void operator=(const Scaleform::Render::ImageFillMode &arImageFillMode) { Fill = arImageFillMode.Fill; }
    bool operator==(const ImageFillMode &other) const { return Fill == other.Fill; }
    bool operator!=(const Scaleform::Render::ImageFillMode &) const;
    void Set(Scaleform::Render::WrapMode, Scaleform::Render::SampleMode);
    Scaleform::Render::WrapMode GetWrapMode() const;
    void SetWrapMode(Scaleform::Render::WrapMode);
    Scaleform::Render::SampleMode GetSampleMode() const;
    void SetSampleMode(Scaleform::Render::SampleMode);
    unsigned char Fill;  // 0x0
};

struct TextureFormat : public Scaleform::NewOverrideBase<72> {
    virtual ~TextureFormat() {}
    virtual Scaleform::Render::ImageFormat GetImageFormat() const = 0;
    virtual ImageBase::CopyScanlineFunc GetScanlineCopyFn() const = 0;
    virtual ImageBase::CopyScanlineFunc GetScanlineUncopyFn() const { return 0; }
    unsigned int GetPlaneCount() const;
};

}  // namespace Render

}  // namespace Scaleform
