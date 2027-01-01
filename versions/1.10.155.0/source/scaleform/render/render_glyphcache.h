#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_arrayunsafe.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_glyphcacheconfig.h"
#include "scaleform/render/render_glyphfitter.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_glyphqueue.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_rasterizer.h"
#include "scaleform/render/render_stroker.h"
#include "scaleform/render/render_tessdefs.h"
#include "scaleform/render/render_textmeshprovider.h"

namespace Scaleform { class Log; class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace Render { class Fence; class Font; class FontCacheHandle; class FontCacheHandleManager; class GlyphCache; class GlyphQueueVisitor; class GlyphRaster; class GlyphTextureImage; class HAL; class Image; class PrimitiveFill; class PrimitiveFillManager; class RQCacheInterface; class RawImage; class ShapeDataInterface; class TextMeshProvider; class TextureManager; struct GlyphNode; struct GlyphParam; struct GlyphRunData; struct GlyphSlot; struct ImagePlane; struct TextNotifier; struct VertexElement; struct VertexFormat; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

struct RasterGlyphVertex {
    RasterGlyphVertex(float, float, float, float, unsigned long);
    RasterGlyphVertex() {}
    void Set(float afValue, float afValue2, float afValue3, float afValue4, unsigned long aiValue) {
        x = afValue;
        Clr = aiValue;
        y = afValue2;
        u = afValue3;
        v = afValue4;
    }
    static Scaleform::Render::VertexElement Elements[4];
    static Scaleform::Render::VertexFormat Format;
    float x;  // 0x0
    float y;  // 0x4
    unsigned long Clr;  // 0x8
    float u;  // 0xc
    float v;  // 0x10
};

class GlyphTextureImage : public Scaleform::Render::TextureImage {
public:
    GlyphTextureImage(Scaleform::Render::GlyphCache *, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int);
    static Scaleform::Render::GlyphTextureImage * Create(Scaleform::MemoryHeap *, Scaleform::Render::TextureManager *, Scaleform::Render::GlyphCache *, unsigned int, const Scaleform::Render::Size<unsigned long> &, unsigned int);
    virtual void TextureLost(Scaleform::Render::Image::TextureLossReason);
private:
    Scaleform::Render::GlyphCache * pCache;  // 0x38
    unsigned int TextureId;  // 0x40
};

class GlyphTextureMapper {
public:
    GlyphTextureMapper();
    bool Create(unsigned int, Scaleform::MemoryHeap *, Scaleform::Render::TextureManager *, Scaleform::Render::PrimitiveFillManager *, Scaleform::Render::GlyphCache *, unsigned int, const Scaleform::Render::Size<unsigned long> &);
    Scaleform::Render::ImagePlane * Map();
    bool Unmap();
    bool Update(const Scaleform::Render::Texture::UpdateDesc *, unsigned int);
    void Invalidate() {
        Valid = false;
        NumGlyphsToUpdate = 0;
    }
    bool IsValid() const { return Valid; }
    Scaleform::Render::PrimitiveFill * GetFill() { return pFill; }
    const Scaleform::Render::PrimitiveFill * GetFill() const;
    Scaleform::Render::Image * GetImage();
private:
    bool Valid;  // 0x0
    unsigned int Method;  // 0x4
    Scaleform::Render::TextureManager * pTexMan;  // 0x8
    Scaleform::Render::GlyphCache * pCache;  // 0x10
    unsigned int TextureId;  // 0x18
    Scaleform::Render::ImageData Data;  // 0x20
    Scaleform::Ptr<Scaleform::Render::RawImage> pRawImg;  // 0x60
    Scaleform::Ptr<Scaleform::Render::GlyphTextureImage> pTexImg;  // 0x68
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;  // 0x70
    bool Mapped;  // 0x78
public:
    unsigned int NumGlyphsToUpdate;  // 0x7c
};

class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float, float, float);
    void Filter(const unsigned char *apValue, unsigned char *apValue2) const {
        const unsigned char ucValue = apValue[2];
        *apValue2 += Tertiary[ucValue];
        apValue2[1] += Secondary[ucValue];
        apValue2[2] += Primary[ucValue];
        apValue2[3] += Secondary[ucValue];
        apValue2[4] += Tertiary[ucValue];
    }
private:
    unsigned char Primary[256];  // 0x0
    unsigned char Secondary[256];  // 0x100
    unsigned char Tertiary[256];  // 0x200
};

class TextureUpdatePacker {
public:
    TextureUpdatePacker(unsigned int auiValue, unsigned int auiValue2) :
        Width(auiValue),
        Height(auiValue2),
        LastX(0),
        LastY(0),
        LastMaxHeight(0) {
    }
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    void Clear() {
        LastX = 0;
        LastY = 0;
        LastMaxHeight = 0;
    }
    bool Allocate(unsigned int auiValue, unsigned int auiValue2, unsigned int *apValue, unsigned int *apValue2) {
        if (LastX + auiValue <= Width && LastY + auiValue2 <= Height) {
            *apValue = LastX;
            *apValue2 = LastY;
            LastX += auiValue;
            if (auiValue2 > LastMaxHeight)
                LastMaxHeight = auiValue2;
            return true;
        }
        LastY += LastMaxHeight;
        if (LastY + auiValue2 <= Height) {
            *apValue = 0;
            *apValue2 = LastY;
            LastX = auiValue;
            LastMaxHeight = auiValue2;
            return true;
        }
        return false;
    }
private:
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int LastX;  // 0x8
    unsigned int LastY;  // 0xc
    unsigned int LastMaxHeight;  // 0x10
};

class GlyphCache : public Scaleform::RefCountBase<Scaleform::Render::GlyphCache, 2>, public Scaleform::Render::CacheBase, public Scaleform::Render::GlyphCacheConfig {
public:
    enum TextureUpdateMethod {
        TU_DirectMap,
        TU_MultipleUpdate,
        TU_WholeImage,
    };
    enum RasResult {
        Res_Success,
        Res_ShapeIsEmpty,
        Res_ShapeNotFound,
        Res_ShapeIsTooBig,
        Res_NoRasterCache,
        Res_CacheFull,
    };
    class EvictNotifier : public Scaleform::Render::GlyphEvictNotifier {
    public:
        virtual void Evict(Scaleform::Render::TextMeshProvider *apTextMeshProvider) { apTextMeshProvider->OnEvictSlots(); }
        virtual void ApplyInUseList() { pCache->ApplyInUseList(); }
        virtual bool UpdatePinList() { return pCache->UpdatePinList(); }
        Scaleform::Render::GlyphCache * pCache;  // 0x8
    };
    struct UpdateRect {
        unsigned int SrcX;  // 0x0
        unsigned int SrcY;  // 0x4
        unsigned int DstX;  // 0x8
        unsigned int DstY;  // 0xc
        unsigned int w;  // 0x10
        unsigned int h;  // 0x14
        unsigned int TextureId;  // 0x18
    };
    typedef Scaleform::HashSetLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor> > VectorGlyphHashSet;
    GlyphCache(Scaleform::MemoryHeap *);
    virtual ~GlyphCache();
    void Initialize(Scaleform::Render::HAL *, Scaleform::Render::PrimitiveFillManager *);
    void Destroy();
    void OnBeginFrame();
    void OnEndFrame();
    bool CanReset() const;
    virtual void ClearCache();
    virtual bool SetParams(const Scaleform::Render::GlyphCacheParams &);
    virtual const Scaleform::Render::GlyphCacheParams & GetParams() const { return Param; }
    Scaleform::MemoryHeap * GetHeap() { return pHeap; }
    Scaleform::Render::TextureManager * GetTextureManager() { return pTexMan; }
    Scaleform::Render::PrimitiveFillManager * GetPrimitiveFillManager() { return pFillMan; }
    float GetMaxRasterScale() const { return Param.MaxRasterScale; }
    float GetScaleU() const { return ScaleU; }
    float GetScaleV() const { return ScaleV; }
    virtual void UnlockBuffers();
    void TextureLost(unsigned int, unsigned int);
    void CleanUpFont(Scaleform::Render::FontCacheHandle *);
    void MergeCacheSlots();
    void UnpinAllSlots();
    void EvictText(Scaleform::Render::TextMeshProvider *);
    void ApplyInUseList();
    bool UpdatePinList();
    void AddToInUseList(Scaleform::Render::TextMeshProvider *);
    void PinSlot(Scaleform::Render::GlyphSlot *apGlyphSlot) { Scaleform::Render::GlyphQueue::PinSlot(apGlyphSlot); }
    void UnpinSlot(Scaleform::Render::GlyphSlot *apGlyphSlot, Scaleform::Render::Fence *apFence) {
        Scaleform::Render::GlyphQueue::UnpinSlot(apGlyphSlot, apFence);
    }
    void RemoveNotifier(Scaleform::Render::TextNotifier *apTextNotifier) { Queue.RemoveNotifier(apTextNotifier); }
    int CmpFills(unsigned int, unsigned int) const;
    Scaleform::Render::PrimitiveFill * GetFill(Scaleform::Render::TextLayerType, unsigned int);
    Scaleform::Render::Image * GetImage(unsigned int);
    Scaleform::Render::FontCacheHandle * RegisterFont(Scaleform::Render::Font *);
    float GetCachedFontSize(const Scaleform::Render::GlyphParam &, float, bool) const;
    float GetCachedShadowSize(float, const Scaleform::Render::GlyphRaster *) const;
    Scaleform::Render::GlyphNode * FindGlyph(Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &);
    Scaleform::Render::GlyphNode * RasterizeGlyph(Scaleform::Render::GlyphRunData &, Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &);
    Scaleform::Render::GlyphNode * RasterizeShadow(Scaleform::Render::GlyphRunData &, Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &, float, const Scaleform::Render::GlyphRaster *);
    Scaleform::Render::GlyphCache::RasResult GetRasResult() const { return Result; }
    unsigned short GetTextureId(const Scaleform::Render::GlyphNode *) const;
    unsigned int GetMaxGlyphHeight() const;
    void LogWarning(const char *, ...);
    void LogError(const char *, ...);
    unsigned int GetRasterizationCount() const;
    void ResetRasterizationCount();
    Scaleform::Render::VectorGlyphShape * CreateGlyphShape(Scaleform::Render::GlyphRunData &, unsigned int, float, bool, bool, unsigned int, bool);
    float SnapFontSizeToRamp(float) const;
    float SnapShadowSizeToRamp(float) const;
    bool GlyphFits(unsigned int) const;
    void PrintMemStats();
    void VisitGlyphs(Scaleform::Render::GlyphQueueVisitor *) const;
    unsigned int GetNumRasterizedGlyphs() const;
    unsigned int GetNumTextures() const;
    unsigned int ComputeUsedArea() const;
    unsigned int ComputeTotalArea() const;
    unsigned __int64 GetBytes() const;
private:
    void initialize();
    void getGlyphBounds(Scaleform::Render::VectorGlyphShape *, const Scaleform::Render::ShapeDataInterface *) const;
    bool isOuterContourCW(const Scaleform::Render::ShapeDataInterface *) const;
    void copyAndTransformShape(Scaleform::Render::VectorGlyphShape *, const Scaleform::Render::ShapeDataInterface *, bool, bool, unsigned int, float, float);
    Scaleform::Render::GlyphNode * allocateGlyph(Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &, unsigned int, unsigned int);
    Scaleform::Render::GlyphNode * getPrerasterizedGlyph(Scaleform::Render::GlyphRunData &, Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &);
    void partialUpdateTextures();
    void copyImageData(Scaleform::Render::ImagePlane *, const unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void releaseAllTextures();
    void addShapeToRasterizer(const Scaleform::Render::ShapeDataInterface *, float, float);
    void addShapeAutoFit(const Scaleform::Render::ShapeDataInterface *, unsigned int, int, int, float, float);
    void recursiveBlur(unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, float, float);
    void strengthenImage(unsigned char *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, float, int);
    void filterScanline(unsigned char *, unsigned int) const;
    void knockOut(unsigned char *);
    void cacheFullWarning();
    void rasterTooBigWarning();
    bool checkInitialization();
    bool updateTextureGlyph(const Scaleform::Render::GlyphNode *);
    Scaleform::Render::GlyphNode * createShadowFromRaster(Scaleform::Render::GlyphRunData &, Scaleform::Render::TextMeshProvider *, const Scaleform::Render::GlyphParam &, float, const Scaleform::Render::GlyphRaster *);
    Scaleform::Render::GlyphCacheParams Param;  // 0x20
    Scaleform::MemoryHeap * pHeap;  // 0x58
    Scaleform::Render::HAL * pRenderer;  // 0x60
    Scaleform::Render::PrimitiveFillManager * pFillMan;  // 0x68
    Scaleform::Render::TextureManager * pTexMan;  // 0x70
    unsigned int TextureWidth;  // 0x78
    unsigned int TextureHeight;  // 0x7c
    unsigned int MaxNumTextures;  // 0x80
    unsigned int MaxSlotHeight;  // 0x84
    unsigned int SlotPadding;  // 0x88
    float ScaleU;  // 0x8c
    float ScaleV;  // 0x90
    float ShadowQuality;  // 0x94
    Scaleform::Render::GlyphTextureMapper Textures[32];  // 0x98
    Scaleform::Render::GlyphQueue Queue;  // 0x1098
    Scaleform::Render::GlyphCache::TextureUpdateMethod Method;  // 0x11e0
    Scaleform::Render::TextureUpdatePacker UpdatePacker;  // 0x11e4
    Scaleform::Ptr<Scaleform::Render::RawImage> UpdateBuffer;  // 0x11f8
    Scaleform::ArrayPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, 2> GlyphsToUpdate;  // 0x1200
    Scaleform::ArrayUnsafeLH_POD<Scaleform::Render::Texture::UpdateDesc, 2> RectsToUpdate;  // 0x1228
    Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider> TextInUse;  // 0x1240
    Scaleform::List<Scaleform::Render::TextMeshProvider, Scaleform::Render::TextMeshProvider> TextInPin;  // 0x1250
    Scaleform::Render::GlyphCache::EvictNotifier Notifier;  // 0x1260
    Scaleform::Ptr<Scaleform::Render::FontCacheHandleManager> pFontHandleManager;  // 0x1270
    Scaleform::Render::RQCacheInterface * pRQCaches;  // 0x1278
    Scaleform::Log * pLog;  // 0x1280
    Scaleform::List<Scaleform::Render::VectorGlyphShape, Scaleform::Render::VectorGlyphShape> VectorGlyphShapeList;  // 0x1288
    Scaleform::HashSetLH<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, Scaleform::Render::VectorGlyphShape::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Ptr<Scaleform::Render::VectorGlyphShape>, Scaleform::Render::VectorGlyphShape::PtrHashFunctor> > VectorGlyphCache;  // 0x1298
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pSolidFill;  // 0x12a0
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pMaskFill;  // 0x12a8
    unsigned char FontSizeMap[256];  // 0x12b0
    Scaleform::Render::GlyphCache::RasResult Result;  // 0x13b0
    Scaleform::Render::GlyphFitter Fitter;  // 0x13b8
    Scaleform::Render::Rasterizer Ras;  // 0x14d8
    Scaleform::Render::GlyphScanlineFilter ScanlineFilter;  // 0x17a8
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> RasterData;  // 0x1aa8
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> RasterDataSrc;  // 0x1ac0
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> KnockOutCopy;  // 0x1ad8
    unsigned int RasterPitch;  // 0x1af0
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> BlurStack;  // 0x1af8
    Scaleform::ArrayLH_POD<float, 2, Scaleform::ArrayDefaultPolicy> BlurSum;  // 0x1b10
    Scaleform::Render::LinearHeap LHeap1;  // 0x1b28
    Scaleform::Render::LinearHeap LHeap2;  // 0x1b50
    Scaleform::Render::Stroker mStroker;  // 0x1b78
    Scaleform::Render::VertexPath TmpPath1;  // 0x1bd0
    Scaleform::Render::VertexPath TmpPath2;  // 0x1c30
    unsigned int RasterizationCount;  // 0x1c90
    bool RasterCacheWarning;  // 0x1c94
    bool RasterTooBigWarning;  // 0x1c95
};

}  // namespace Render

}  // namespace Scaleform
