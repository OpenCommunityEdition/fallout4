#include "f4_common.h"
#include <math.h>

// @f4 0x14246b660
// Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::DestructArray   sf_allocator.h:365
namespace f4m_14246b670 {
namespace Scaleform {
class RefCountVImpl {
public:
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
class Mesh : public RefCountVImpl {
};
class MeshKey {
public:
    void Release();
};
class VertexBase {
public:
    uint64_t pad[2];
};
class VertexRef {
public:
    virtual ~VertexRef();
    virtual void AddRef();
    virtual void Release();
};
struct TextVertexData {
    VertexBase kBase;     // 00
    VertexRef kRef;       // 10
};
struct VertexDataPtr {
    ~VertexDataPtr() { if (pObject) pObject->kRef.Release(); }
    TextVertexData* pObject;
};
class TextFill : public RefCountNTSImpl {
};
class MatrixPoolImpl {
public:
    struct DataHeader {
        void Release();
    };
    struct EntryHandle {
        DataHeader* pHeader;
    };
};
extern MatrixPoolImpl::EntryHandle MatrixPoolImpl_HMatrix_NullHandle;   // MatrixPoolImpl::HMatrix::NullHandle

struct HMatrix {
    ~HMatrix() {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    MatrixPoolImpl::EntryHandle* pHandle;
};

struct MeshPtr {
    ~MeshPtr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    Mesh* pObject;
};
template <class T>
struct Ptr {
    ~Ptr() { if (pObject) pObject->Release(); }
    T* pObject;
};

enum TextLayerType {};

struct TextMeshLayer {
    TextLayerType Type;            // 00
    unsigned Start;                // 04
    unsigned Count;                // 08
    MeshPtr pMesh;                 // 10
    Ptr<MeshKey> pMeshKey;         // 18
    VertexDataPtr pData;           // 20
    HMatrix M;                     // 28
    Ptr<TextFill> pFill;           // 30
    uint64_t pad38;
};
}

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, size_t count);
};
}

// src: PC_PDB_2019 0x14246b670
template <>
void Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::DestructArray(Scaleform::Render::TextMeshLayer* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~TextMeshLayer();
}
}   // namespace f4m_14246b670

// @f4 0x14246c590
// Scaleform::Render::TextMeshProvider::GetLatestFence   render_textmeshprovider.cpp:389
namespace f4m_14246c5a0 {
// src: PC_PDB_2019 0x14246c5a0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class FenceImpl
        {
        public:
            bool operator>(const FenceImpl& other) const;
        };

        // src: PDB 1.10.155 (members, AddRef, Release, operator>)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            // a fence without data counts as already passed
            bool operator>(const Fence& other)
            {
                if (!Data)
                {
                    return false;
                }
                if (!other.Data)
                {
                    return true;
                }
                return *Data > *other.Data;
            }

            union
            {
                FenceImpl* Data;
                uint8_t unknown000[0x8];
            };
            unsigned short RefCount;
            unsigned char HasData;
        };

        class Mesh;
    }

    template <class Elem> class Ptr;

    // src: PDB 1.10.155 (member, operator=, conversion, dereference, destructor)
    template <>
    class Ptr<Render::Fence>
    {
    public:
        Ptr(Render::Fence* p) : pObject(p) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = src.pObject;
            return *this;
        }

        operator Render::Fence*() const { return pObject; }
        Render::Fence& operator*() const { return *pObject; }
        Render::Fence* operator->() const { return pObject; }

        Render::Fence* pObject;
    };

    // src: PDB 1.10.155 (member, conversion)
    template <>
    class Ptr<Render::Mesh>
    {
    public:
        operator Render::Mesh*() const { return pObject; }

        Render::Mesh* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Elem& operator[](unsigned __int64 index) const { return Data[index]; }

        Elem* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, AllocData, GetSize, operator[])
        template <class Elem, int Count>
        class ArrayReserveLH_Mov
        {
        public:
            struct AllocData
            {
                Elem* pData;
                unsigned __int64 Reserve;
            };

            unsigned __int64 GetSize() const { return Size; }
            const Elem& operator[](unsigned __int64 index) const
            {
                // up to Count elements live in the object itself
                return ((Size > Count) ? AD.pData : reinterpret_cast<const Elem*>(Raw))[index];
            }

            unsigned __int64 Size;
            union
            {
                AllocData AD;
                unsigned char Raw[Count * sizeof(Elem)];
                uint8_t unknown008[0x10];
            };
        };

        // src: PDB 1.10.155 (member)
        class MeshCacheItem
        {
        public:
            uint8_t unknown000[0x50];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (member)
        class Mesh
        {
        public:
            uint8_t unknown000[0xa0];
            ArrayReserveLH_Mov<MeshCacheItem*, 2> CacheItems;
        };

        // src: PDB 1.10.155 (members)
        struct TextMeshLayer
        {
            uint8_t unknown000[0x10];
            Ptr<Mesh> pMesh;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (members, GetLatestFence)
        class TextMeshProvider
        {
        public:
            Fence* GetLatestFence() const;

            uint8_t unknown000[0x68];
            ArrayDH<TextMeshLayer> Layers;
        };

        Fence* TextMeshProvider::GetLatestFence() const
        {
            Ptr<Fence> latest = 0;
            for (unsigned __int64 i = 0; i < Layers.GetSize(); ++i)
            {
                Mesh* mesh = Layers[i].pMesh;
                if (!mesh)
                {
                    continue;
                }
                for (unsigned __int64 j = 0; j < mesh->CacheItems.GetSize(); ++j)
                {
                    if (!mesh->CacheItems[j]->GPUFence)
                    {
                        continue;
                    }
                    if (!latest || *mesh->CacheItems[j]->GPUFence > *latest)
                    {
                        latest = mesh->CacheItems[j]->GPUFence;
                    }
                }
            }
            return latest;
        }
    }
}
}   // namespace f4m_14246c5a0

// @f4 0x14246d950
// Scaleform::Render::TextMeshProvider::addGlyph   render_textmeshprovider.cpp:1780
namespace f4m_14246d960 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::addGlyph (GlyphParam from Render_GlyphParam.h)
// src: PC_PDB_2019 0x14246d960

namespace Scaleform { namespace Render {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct RectF { float x1, y1, x2, y2; };

struct GlyphParam
{
    void*   pFont;
    UInt16  GlyphIndex;
    UInt16  FontSize;
    UInt16  Flags;
    UInt16  BlurX;
    UInt16  BlurY;
    UInt16  BlurStrength;

    enum FlagsType
    {
        OptRead = 0x0001, AutoFit = 0x0002, Stretch = 0x0004, FauxBold = 0x0008, FauxItalic = 0x0010,
        KnockOut = 0x0020, BitmapFont = 0x0100, UseRaster = 0x0200, OutlineMask = 0xF000
    };

    float    GetStretch()      const { return (Flags & Stretch) ? 2.5f : 1.0f; }
    bool     IsOptRead()       const { return (Flags & OptRead) != 0; }
    bool     IsAutoFit()       const { return (Flags & AutoFit) != 0; }
    bool     IsBitmapFont()    const { return (Flags & BitmapFont) != 0; }
    bool     IsFauxBold()      const { return (Flags & FauxBold) != 0; }
    bool     IsFauxItalic()    const { return (Flags & FauxItalic) != 0; }
    bool     IsKnockOut()      const { return (Flags & KnockOut) != 0; }
    float    GetBlurX()        const { return float(BlurX) / 16.0f; }
    float    GetBlurY()        const { return float(BlurY) / 16.0f; }
    unsigned GetOutline()      const { return Flags >> 12; }

    void SetFontSize(float s)     { FontSize = UInt16(floor(s * 16.0)); }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
    void SetStretch(bool f)       { if(f) Flags |= Stretch;    else Flags &= ~Stretch; }
    void SetUseRaster(bool f)     { if(f) Flags |= UseRaster;  else Flags &= ~UseRaster; }
    void SetFauxBold(bool f)      { if(f) Flags |= FauxBold;   else Flags &= ~FauxBold; }
    void SetFauxItalic(bool f)    { if(f) Flags |= FauxItalic; else Flags &= ~FauxItalic; }
};

struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};

struct TextureGlyph
{
    void*    vt;
    unsigned refCount;
    void*    pImage;
};

class Font
{
public:
    virtual ~Font();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetGlyphWidth(unsigned glyphIndex) const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const;
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual float GetNominalGlyphHeight() const;

    bool GlyphShapesStripped() const { return (Flags & 0x1000) != 0; }
    bool IsRasterOnly() const { return (Flags & 0x80) != 0; }
    bool IsDeviceFont() const { return (Flags & 0x10) != 0; }
    bool HasLayout() const { return (Flags & 0x2000) != 0; }
    char     pad[0x14];
    unsigned Flags;
};

struct FontCacheHandle
{
    char  pad[0x18];
    Font* pFont;
};

class ShapeCheck
{
public:
    virtual void v0();
    virtual bool IsEmpty() const;
};

struct GlyphRunData
{
    TextFieldParam      Param;
    char                pad0[0x50 - sizeof(TextFieldParam)];
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    char                pad1[8];
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    char                pad2[0xe0 - 0x84];
    float               HeightRatio;
    char                pad3[4];
    ShapeCheck*         pShape;
    void*               pRaster;
};

struct GlyphNode;
struct TmpTextStorage;

class ReleaseIface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release();
};

struct VectorGlyphShape
{
    void*        vt;
    void*        pad;
    ReleaseIface Rel;
};

struct VGPtr
{
    VectorGlyphShape* p;
    explicit VGPtr(VectorGlyphShape* q) : p(q) {}
    ~VGPtr() { if (p) p->Rel.Release(); }
};

struct GlyphCacheParams
{
    char pad[0x34];
    bool UseAutoFit;
    bool UseVectorOnFullCache;
};

class ParamIface
{
public:
    virtual void v0();
    virtual void v1();
    virtual const GlyphCacheParams& GetParams() const;
};

class TextMeshProvider;

class GlyphCache
{
public:
    enum RasResult { Res_ShapeIsEmpty = 1, Res_ShapeNotFound = 2, Res_ShapeIsTooBig = 3, Res_NoRasterCache = 4, Res_CacheFull = 5 };
    VectorGlyphShape* Render_GlyphCache_CreateGlyphShape(GlyphRunData& data, unsigned glyphIndex, float screenSize,
                                    bool fauxBold, bool fauxItalic, unsigned outline, bool extra);
    GlyphNode* Render_GlyphCache_FindGlyph(TextMeshProvider* prov, const GlyphParam& gp);
    float Render_GlyphCache_GetCachedFontSize(const GlyphParam& gp, float screenSize, bool raster) const;
    float Render_GlyphCache_GetCachedShadowSize(float screenSize, const void* raster) const;
    GlyphNode* Render_GlyphCache_RasterizeGlyph(GlyphRunData& data, TextMeshProvider* prov, const GlyphParam& gp);
    GlyphNode* Render_GlyphCache_RasterizeShadow(GlyphRunData& data, TextMeshProvider* prov, const GlyphParam& gp,
                             float screenSize, const void* raster);

    const GlyphCacheParams& GetParams() const { return Iface.GetParams(); }
    float GetMaxRasterScale() const { return MaxRasterScale; }
    unsigned GetMaxGlyphHeight() const { return MaxSlotHeight; }
    RasResult GetRasResult() const { return Result; }

    char       pad0[0x18];
    ParamIface Iface;
    char       pad1[0x3c - 0x18 - sizeof(ParamIface)];
    float      MaxRasterScale;
    char       pad2[0x10ac - 0x40];
    unsigned   MaxSlotHeight;
    char       pad3[0x13b0 - 0x10b0];
    RasResult  Result;
};

enum TextLayerType { TextLayer_Shadow = 2, TextLayer_RasterText = 4 };
enum { BF_HasVectorGlyphs = 0x40, Mesh_Mask = 2 };

class TextMeshProvider
{
public:
    bool addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                  bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags);
private:
    void Render_TextMeshProvider_addRasterGlyph(TmpTextStorage& storage, TextLayerType layer, GlyphRunData& data, UInt32 color,
                       GlyphNode* node, float screenSize, bool snap, float stretch);
    void Render_TextMeshProvider_addSelection(TmpTextStorage& storage, UInt32 color, const RectF& bounds);
    void Render_TextMeshProvider_addTextureGlyph(TmpTextStorage& storage, const TextureGlyph* tgl, GlyphRunData& data, UInt32 color);
    void Render_TextMeshProvider_addVectorGlyph(TmpTextStorage& storage, UInt32 color, FontCacheHandle* font, UInt16 glyphIndex,
                       UInt16 flags, float fontSize, float x, float y);

    char        pad0[0x18];
    GlyphCache* pCache;
    UInt32      Flags;
};

bool TextMeshProvider::addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                                bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags)
{
    bool needVector = false;
    bool drawShadow = true;
    float screenSize = data.FontSize * data.HeightRatio;
    GlyphParam gp;
    GlyphNode* node;

    const TextureGlyph* tgl = data.pFont->GetTextureGlyph(glyphIndex);
    if (tgl)
    {
        if (data.pFont->GlyphShapesStripped() || screenSize <= data.TexHeight * pCache->GetMaxRasterScale())
        {
            if (tgl->pImage)
                Render_TextMeshProvider_addTextureGlyph(storage, tgl, data, data.mColor);
            return true;
        }
        if (!data.pFont->GlyphShapesStripped())
        {
            needVector = true;
            drawShadow = false;
        }
    }

    if (meshGenFlags & Mesh_Mask)
        needVector = true;

    VGPtr sh(pCache->Render_GlyphCache_CreateGlyphShape(data, glyphIndex, screenSize,
                                   data.Param.TextParam.IsFauxBold() | fauxBold,
                                   data.Param.TextParam.IsFauxItalic() | fauxItalic,
                                   data.Param.TextParam.GetOutline(), false));

    gp = data.Param.TextParam;
    gp.pFont = data.pFontHandle;
    gp.GlyphIndex = (UInt16)glyphIndex;
    gp.SetFauxBold(data.Param.TextParam.IsFauxBold() | fauxBold);
    gp.SetFauxItalic(data.Param.TextParam.IsFauxItalic() | fauxItalic);
    gp.SetFontSize(pCache->Render_GlyphCache_GetCachedFontSize(gp, screenSize, data.pRaster != 0));
    gp.SetUseRaster(data.RasterSize > 0);
    gp.SetStretch(false);

    if ( gp.IsOptRead() &&
        !gp.IsBitmapFont() &&
         data.VectorSize == 0 &&
         data.RasterSize == 0 &&
        !((FontCacheHandle*)gp.pFont)->pFont->IsRasterOnly() &&
         gp.GetBlurX() == 0 && gp.GetBlurY() == 0)
    {
        float w = ((FontCacheHandle*)gp.pFont)->pFont->GetGlyphWidth(gp.GlyphIndex) * screenSize / ((FontCacheHandle*)gp.pFont)->pFont->GetNominalGlyphHeight();
        if (3*w < pCache->GetMaxGlyphHeight())
            gp.SetStretch(true);
    }

    bool autoFit =
       pCache->GetParams().UseAutoFit && snap && gp.GetOutline() == 0 &&
       gp.IsOptRead() && gp.IsAutoFit() && screenSize > 6 &&
       (((FontCacheHandle*)gp.pFont)->pFont->HasLayout() || ((FontCacheHandle*)gp.pFont)->pFont->IsDeviceFont());

    gp.SetAutoFit(autoFit);

    if (!data.Param.ShadowParam.IsKnockOut() && !needVector)
    {
        float stretch = gp.GetStretch();
        node = pCache->Render_GlyphCache_FindGlyph(this, gp);
        if (node)
        {
            Render_TextMeshProvider_addRasterGlyph(storage, TextLayer_RasterText, data, data.mColor, node, screenSize, snap, stretch);
        }
        else
        {
            if (gp.BlurX || gp.BlurY)
                node = pCache->Render_GlyphCache_RasterizeShadow(data, this, gp, screenSize, data.pRaster);
            else
                node = pCache->Render_GlyphCache_RasterizeGlyph(data, this, gp);

            if (node)
            {
                Render_TextMeshProvider_addRasterGlyph(storage, TextLayer_RasterText, data, data.mColor, node, screenSize, snap, stretch);
            }
            else
            {
                GlyphCache::RasResult res = pCache->GetRasResult();

                if (res == GlyphCache::Res_ShapeNotFound)
                {
                    float w = data.FontSize / 4;
                    float h = data.FontSize / 2;
                    RectF bounds;
                    bounds.x1 = data.NewLineX+w/2; bounds.y1 = data.NewLineY-h-h/4;
                    bounds.x2 = data.NewLineX+w+w/2; bounds.y2 = data.NewLineY-h/4;
                    Render_TextMeshProvider_addSelection(storage, data.mColor, bounds);
                    return true;
                }

                if (res == GlyphCache::Res_ShapeIsEmpty)
                    return true;

                if (res == GlyphCache::Res_CacheFull)
                {
                    if (pCache->GetParams().UseVectorOnFullCache)
                        needVector = true;
                    else
                        return false;
                }

                if (res == GlyphCache::Res_ShapeIsTooBig || res == GlyphCache::Res_NoRasterCache)
                    needVector = true;
            }
        }
    }

    if (needVector && data.pShape && !data.pShape->IsEmpty())
    {
        Render_TextMeshProvider_addVectorGlyph(storage, data.mColor, data.pFontHandle, (UInt16)glyphIndex, gp.Flags,
                      data.FontSize, data.NewLineX, data.NewLineY);
        Flags |= BF_HasVectorGlyphs;
    }

    if (data.Param.ShadowColor && drawShadow)
    {
        UInt32 color = data.Param.ShadowColor;
        gp = data.Param.ShadowParam;

        gp.SetOptRead(false);
        gp.SetAutoFit(false);

        gp.pFont = data.pFontHandle;
        gp.SetFauxBold(data.Param.TextParam.IsFauxBold() | fauxBold);
        gp.SetFauxItalic(data.Param.TextParam.IsFauxItalic() | fauxItalic);
        gp.SetFontSize(pCache->Render_GlyphCache_GetCachedShadowSize(screenSize, data.pRaster));
        gp.GlyphIndex = (UInt16)glyphIndex;

        node = pCache->Render_GlyphCache_FindGlyph(this, gp);
        if (node)
        {
            Render_TextMeshProvider_addRasterGlyph(storage, TextLayer_Shadow, data, color, node, screenSize, snap, 1);
        }
        else
        {
            node = pCache->Render_GlyphCache_RasterizeShadow(data, this, gp, screenSize, data.pRaster);
            if (node)
            {
                Render_TextMeshProvider_addRasterGlyph(storage, TextLayer_Shadow, data, color, node, screenSize, snap, 1);
            }
            else
            {
                if (pCache->GetRasResult() == GlyphCache::Res_CacheFull)
                    return false;
            }
        }
    }

    return true;
}

}}
}   // namespace f4m_14246d960

// @f4 0x14246e390
// Scaleform::Render::TextMeshProvider::addLayer   render_textmeshprovider.cpp:1477
namespace f4m_14246e3a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246e3a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& At(UPInt index)
    {
        return Data.Data[index];
    }
          ValueType&    Back()          { return At(Data.Size - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class VertexOutput;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshKey : public ListNode<MeshKey>
{
public:
    void Release();
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct TextNotifier;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
};
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
    float   Coord[4];
    Image*  pImage;
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextMeshLayer
{
    TextLayerType       Type;
    unsigned            Start;
    unsigned            Count;
    PrimitiveFill*      pFill;
};
struct TextMeshEntry
{
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    Render::ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
    Ptr<Mesh>               pMesh;
    Ptr<MeshKey>            pMeshKey;
    Ptr<VectorGlyphShape>   pShape;
    HMatrix                 M;
    Ptr<PrimitiveFill>      pFill;
    float                   SizeScale;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count);
    void addLayer(TmpTextStorage& storage, UPInt start, UPInt end);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    ArrayDH    <TextMeshLayer>  Layers;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14246e2c0
void TextMeshProvider::addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count)
{
    enum { MaxCapacity = 16382 };
    TmpTextMeshLayer layer;
    do
    {
        unsigned c2 = (count < MaxCapacity) ? count : MaxCapacity;
        layer.Type = type;
        layer.Start = start;
        layer.Count = c2;
        layer.pFill = storage.Entries[start].pFill;
        storage.Layers.PushBack(layer);
        count -= c2;
        start += c2;
    } while(count);
}
void TextMeshProvider::addLayer(TmpTextStorage& storage, UPInt start, UPInt end)
{
    if (storage.Entries[start].LayerType == TextLayer_RasterText && Layers.GetSize())
    {
        TextMeshLayer& prevLayer = Layers.Back();
        if ((prevLayer.Type == TextLayer_Shadow || prevLayer.Type == TextLayer_ShadowText) &&
            storage.Entries[start].pFill == storage.Entries[prevLayer.Start].pFill)
        {
            prevLayer.Type  = TextLayer_ShadowText;
            prevLayer.Count += unsigned(end - start);
            return;
        }
    }
    TextMeshLayer layer;
    if (storage.Entries[start].LayerType == TextLayer_Shapes ||
        storage.Entries[start].LayerType == TextLayer_Shapes_Masked)
    {
        for(UPInt i = start; i < end; ++i)
            addLayer(storage, (TextLayerType)storage.Entries[start].LayerType, (unsigned)i, 1);
        return;
    }
    if (storage.Entries[start].LayerType == TextLayer_Images)
    {
        for(UPInt i = start; i < end; ++i)
            addLayer(storage, TextLayer_Images, (unsigned)i, 1);
        return;
    }
    addLayer(storage, (TextLayerType)storage.Entries[start].LayerType, (unsigned)start, unsigned(end - start));
}
}}
}   // namespace f4m_14246e3a0

// @f4 0x142472340
// Scaleform::Render::TextMeshProvider::sortEntries   render_textmeshprovider.cpp:1528
namespace f4m_142472350 {
extern void Render_TextMeshProvider_addLayer(void *self, void *storage, unsigned __int64 start, unsigned __int64 end);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void Scaleform_RefCountNTSImpl_Release(void *self);
extern void Scaleform_RefCountImpl_Release(void *self);
extern void MatrixPoolImpl_HMatrix_op_assign(void *self, void *other);
extern void MatrixPoolImpl_DataHeader_Release(void *self);

namespace Scaleform {
namespace Render {

struct NTSObj {
    void *vtbl;
    unsigned RefCount;
};

extern char MatrixPoolImpl_HMatrix_NullHandle[];

struct HMatrix {
    void **pHeader;
    HMatrix() : pHeader((void **)MatrixPoolImpl_HMatrix_NullHandle) {}
    ~HMatrix() { if (pHeader != (void **)MatrixPoolImpl_HMatrix_NullHandle) MatrixPoolImpl_DataHeader_Release(*pHeader); }
    void assign(const HMatrix &o) { MatrixPoolImpl_HMatrix_op_assign(this, (void *)&o); }
};

struct TmpTextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned pad4;
    unsigned Data;
    unsigned pad12;
    void *pFill;
    unsigned __int64 a;
    unsigned __int64 b;
    unsigned __int64 c;
};

struct TmpTextLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    NTSObj *pObj;
};

struct TextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned Data;
    NTSObj *pFill;
    unsigned __int64 x;
    unsigned __int64 y;
    unsigned __int64 z;
    TextMeshEntry() : pFill(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

struct TextMeshLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    void *pTex;
    unsigned __int64 d;
    unsigned __int64 e;
    HMatrix M;
    NTSObj *pObj;
    float Alpha;
    TextMeshLayer() : pTex(0), d(0), e(0), pObj(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

template<class T, int Sh> struct ArrayPaged {
    void *pHeap;
    unsigned __int64 Size;
    unsigned __int64 n1;
    unsigned __int64 n2;
    T **Pages;
    T &operator[](unsigned __int64 i) const { return Pages[i >> Sh][i & ((1 << Sh) - 1)]; }
};

__forceinline void SetP(NTSObj *&slot, NTSObj *np) { if (slot) Scaleform_RefCountNTSImpl_Release(slot); slot = np; }
__forceinline void SetV(void *&slot, void *np) { if (slot) Scaleform_RefCountImpl_Release(slot); slot = np; }
struct TmpTextStorage {
    char pad[0x28];
    ArrayPaged<TmpTextMeshEntry, 6> Entries;
    ArrayPaged<TmpTextLayer, 4> Layers;
};

struct TextMeshProvider;
struct CmpEntries { void *pCache; };
extern void Scaleform_Alg_QuickSortSliced(void *arr, unsigned __int64 start, unsigned __int64 end, CmpEntries less);

struct TextMeshProvider {
    void *vtbl;
    void *prev;
    void *next;
    void *pCache;
    unsigned Flags;
    char pad0[0x2c - 0x24 + 0x0];
    char pad1[0x48 - 0x30];
    struct EntryArray {
        TextMeshEntry *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            Scaleform_ArrayDataBase_ResizeNoConstruct(this, pHeap, n);
            if (n > old) {
                TextMeshEntry *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshEntry;
            }
        }
    } Entries;
    struct LayerArray {
        TextMeshLayer *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_2(this, pHeap, n);
            if (n > old) {
                TextMeshLayer *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshLayer;
            }
        }
    } Layers;

    void addLayer(TmpTextStorage &storage, unsigned __int64 start, unsigned __int64 end) {
        Render_TextMeshProvider_addLayer(this, &storage, start, end);
    }
    void sortEntries(TmpTextStorage &storage);
};

// src: PC_PDB_2019 0x142472350
void TextMeshProvider::sortEntries(TmpTextStorage &storage)
{
    ArrayPaged<TmpTextMeshEntry, 6> &ea = storage.Entries;
    storage.Layers.Size = 0;
    CmpEntries cmp = { pCache };
    Scaleform_Alg_QuickSortSliced(&ea, 0, ea.Size, cmp);

    unsigned __int64 start = 0;
    unsigned __int64 i;
    for (i = 0; i < storage.Entries.Size; ++i) {
        if (storage.Entries[start].Type != storage.Entries[i].Type || storage.Entries[start].pFill != storage.Entries[i].pFill) {
            if (i > start) {
                addLayer(storage, start, i);
                start = i;
            }
        }
    }
    if (i > start)
        addLayer(storage, start, i);

    Entries.Resize(storage.Entries.Size);
    Layers.Resize(storage.Layers.Size);

    for (unsigned __int64 j = 0; j < storage.Entries.Size; ++j) {
        const TmpTextMeshEntry &s = storage.Entries[j];
        TextMeshEntry &d = Entries.Data[j];
        d.Type = s.Type;
        d.Flags = s.Flags;
        d.Data = s.Data;
        SetP(d.pFill, (NTSObj *)s.pFill);
        d.x = s.a;
        d.y = s.b;
        d.z = s.c;
    }
    for (unsigned __int64 j = 0; j < storage.Layers.Size; ++j) {
        const TmpTextLayer &s = storage.Layers[j];
        TextMeshLayer &d = Layers.Data[j];
        d.a = s.a;
        d.b = s.b;
        d.c = s.c;
        SetV(d.pTex, 0);
        d.M.assign(HMatrix());
        NTSObj *p = s.pObj;
        if (p) ++p->RefCount;
        if (d.pObj) Scaleform_RefCountNTSImpl_Release(d.pObj);
        d.pObj = p;
        d.Alpha = 1.0f;
    }
}

}
}
}   // namespace f4m_142472350
