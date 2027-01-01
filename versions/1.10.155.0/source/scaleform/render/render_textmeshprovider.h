#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_meshkey.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class BundleEntry; class Fence; class FillData; class Font; class FontCacheHandle; class GlyphCache; class GlyphRaster; class GlyphShape; class Image; class Mesh; class MeshBase; class MeshKey; class PrimitiveFill; class Renderer2DImpl; class ShapeDataInterface; class TessBase; class TextLayout; class TextMeshProvider; class TextPrimitiveBundle; class VertexOutput; class Viewport; struct GlyphNode; struct GlyphRunData; struct StrokeGenerator; struct TextFieldParam; struct TextMeshEntry; struct TextMeshLayer; struct TextNotifier; struct TextureGlyph; struct TmpTextMeshEntry; struct TmpTextMeshLayer; struct TmpTextStorage; struct ToleranceParams; struct VectorGlyphKey; struct VectorGlyphShape; template <class T> class Matrix2x4; template <class T> class Matrix4x4; }}

namespace Scaleform {

namespace Render {

struct VectorGlyphKey {
    VectorGlyphKey(Scaleform::Render::FontCacheHandle *apFontCacheHandle, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4, unsigned int auiValue5) :
        pFont(apFontCacheHandle),
        GlyphIndex(static_cast<unsigned short>(auiValue)),
        HintedVector(static_cast<unsigned char>(auiValue2)),
        HintedRaster(static_cast<unsigned char>(auiValue3)),
        Flags(static_cast<unsigned short>(auiValue4) & 3),
        Outline(static_cast<unsigned short>(auiValue5)) {
    }
    VectorGlyphKey() : pFont(0), GlyphIndex(0), HintedVector(0), HintedRaster(0), Flags(0), Outline(0) {}
    unsigned __int64 GetHashValue() const {
        return (UPInt)pFont ^ ((UPInt)pFont >> 6) ^ (UPInt)GlyphIndex ^ (UPInt)HintedVector ^ (UPInt)HintedRaster ^ (UPInt)Flags ^ (UPInt)Outline;
    }
    bool operator==(const VectorGlyphKey &key) const {
        return pFont == key.pFont && GlyphIndex == key.GlyphIndex && HintedVector == key.HintedVector &&
               HintedRaster == key.HintedRaster && Flags == key.Flags && Outline == key.Outline;
    }
    Scaleform::Render::FontCacheHandle * pFont;  // 0x0
    unsigned short GlyphIndex;  // 0x8
    unsigned char HintedVector;  // 0xa
    unsigned char HintedRaster;  // 0xb
    unsigned short Flags;  // 0xc
    unsigned short Outline;  // 0xe
};

struct VectorGlyphShape : public Scaleform::Render::MeshProvider_KeySupport, public Scaleform::ListNode<Scaleform::Render::VectorGlyphShape> {
    struct PtrHashFunctor {
        unsigned __int64 operator()(const VectorGlyphKey &data) const { return data.GetHashValue(); }
        unsigned __int64 operator()(const VectorGlyphShape *data) const { return data->GetHashValue(); }
    };
    VectorGlyphShape(Scaleform::Render::GlyphCache *);
    VectorGlyphShape();
    virtual ~VectorGlyphShape();
    virtual void OnEvict(Scaleform::Render::MeshBase *);
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    virtual Scaleform::Render::Rect<float> GetIdentityBounds() const;
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetCorrectBounds(const Scaleform::Render::Matrix2x4<float> &, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual bool HitTestShape(const Scaleform::Render::Matrix2x4<float> &, float, float, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual unsigned int GetLayerCount() const;
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const;
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *, Scaleform::Render::Matrix2x4<float> *, unsigned int, unsigned int, unsigned int);
    unsigned __int64 GetHashValue() const { return Key.GetHashValue(); }
    bool operator==(const Scaleform::Render::VectorGlyphShape &) const;
    bool generateNullVectorMesh(Scaleform::Render::VertexOutput *);
    Scaleform::Render::VectorGlyphKey Key;  // 0x38
    Scaleform::Ptr<Scaleform::Render::GlyphShape> pShape;  // 0x48
    Scaleform::Ptr<Scaleform::Render::GlyphRaster> pRaster;  // 0x50
    Scaleform::Render::Rect<float> Bounds;  // 0x60
    Scaleform::Render::GlyphCache * pCache;  // 0x70
};

inline bool operator==(const VectorGlyphShape *a, const VectorGlyphKey &b) { return a->Key == b; }

struct GlyphRasterEnt {
    float Coord[4];  // 0x0
    const Scaleform::Render::GlyphNode * pGlyph;  // 0x10
};

struct GlyphTextureEnt {
    float Coord[4];  // 0x0
    const Scaleform::Render::TextureGlyph * pGlyph;  // 0x10
};

struct GlyphVectorEnt {
    Scaleform::Render::Font * pFont;  // 0x0
    unsigned short GlyphIndex;  // 0x8
    unsigned short Flags;  // 0xa
    float FontSize;  // 0xc
    float x;  // 0x10
    float y;  // 0x14
};

struct BackgroundEnt {
    float Coord[4];  // 0x0
    unsigned long BorderColor;  // 0x10
};

struct SelectionEnt {
    float Coord[4];  // 0x0
};

struct UnderlineEnt {
    unsigned int Style;  // 0x0
    float x;  // 0x4
    float y;  // 0x8
    float Len;  // 0xc
};

struct TextImageEnt {
    float Coord[4];  // 0x0
    Scaleform::Render::Image * pImage;  // 0x10
};

struct MaskEnt {
    float Coord[4];  // 0x0
};

union TextEntryUnion {
    union {
        Scaleform::Render::GlyphRasterEnt RasterData;  // 0x0
        Scaleform::Render::GlyphTextureEnt PackedData;  // 0x0
        Scaleform::Render::GlyphVectorEnt VectorData;  // 0x0
        Scaleform::Render::BackgroundEnt BackgroundData;  // 0x0
        Scaleform::Render::SelectionEnt SelectionData;  // 0x0
        Scaleform::Render::UnderlineEnt UnderlineData;  // 0x0
        Scaleform::Render::TextImageEnt ImageData;  // 0x0
        Scaleform::Render::MaskEnt MaskData;  // 0x0
    };
};

struct TmpTextMeshEntry {
    unsigned short LayerType;  // 0x0
    unsigned short TextureId;  // 0x2
    unsigned int EntryIdx;  // 0x4
    unsigned long mColor;  // 0x8
    Scaleform::Render::PrimitiveFill * pFill;  // 0x10
    Scaleform::Render::TextEntryUnion EntryData;  // 0x18
};

struct TmpTextMeshLayer {
    Scaleform::Render::TextLayerType Type;  // 0x0
    unsigned int Start;  // 0x4
    unsigned int Count;  // 0x8
    Scaleform::Render::PrimitiveFill * pFill;  // 0x10
};

struct TextMeshEntry {
    unsigned short LayerType;  // 0x0
    unsigned short TextureId;  // 0x2
    unsigned long mColor;  // 0x4
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;  // 0x8
    Scaleform::Render::TextEntryUnion EntryData;  // 0x10
};

struct TmpTextStorage {
    TmpTextStorage(Scaleform::MemoryHeap *);
    Scaleform::Render::LinearHeap LHeap;  // 0x0
    Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshEntry, 6, 4> Entries;  // 0x28
    Scaleform::Render::ArrayPaged<Scaleform::Render::TmpTextMeshLayer, 4, 4> Layers;  // 0x50
};

struct TextMeshLayer {
    Scaleform::Render::TextLayerType Type;  // 0x0
    unsigned int Start;  // 0x4
    unsigned int Count;  // 0x8
    Scaleform::Ptr<Scaleform::Render::Mesh> pMesh;  // 0x10
    Scaleform::Ptr<Scaleform::Render::MeshKey> pMeshKey;  // 0x18
    Scaleform::Ptr<Scaleform::Render::VectorGlyphShape> pShape;  // 0x20
    Scaleform::Render::MatrixPoolImpl::HMatrix M;  // 0x28
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;  // 0x30
    float SizeScale;  // 0x38
};

struct GlyphRunData {
    Scaleform::Render::TextFieldParam Param;  // 0x0
    Scaleform::Render::Rect<float> Bounds;  // 0x40
    Scaleform::Render::Font * pFont;  // 0x50
    Scaleform::Render::FontCacheHandle * pFontHandle;  // 0x58
    float FontSize;  // 0x60
    unsigned int VectorSize;  // 0x64
    unsigned int RasterSize;  // 0x68
    float NomWidth;  // 0x6c
    float NomHeight;  // 0x70
    float TexHeight;  // 0x74
    unsigned long mColor;  // 0x78
    float NewLineX;  // 0x7c
    float NewLineY;  // 0x80
    Scaleform::Render::Rect<float> GlyphBounds;  // 0x90
    Scaleform::Render::Matrix2x4<float> DirMtx;  // 0xa0
    Scaleform::Render::Matrix2x4<float> InvMtx;  // 0xc0
    float HeightRatio;  // 0xe0
    unsigned int HintedNomHeight;  // 0xe4
    const Scaleform::Render::ShapeDataInterface * pShape;  // 0xe8
    const Scaleform::Render::GlyphRaster * pRaster;  // 0xf0
};

class TextMeshProvider : public Scaleform::ListNode<Scaleform::Render::TextMeshProvider>, public Scaleform::Render::MeshProvider {
public:
    enum BatchFlags {
        BF_Valid = 1,
        BF_InUseList,
        BF_InPinList = 4,
        BF_Clip = 8,
        BF_Creating = 16,
        BF_Created = 32,
        BF_HasVectorGlyphs = 64,
        BF_HasUnderlines = 128,
        BF_HasMask = 256,
        BF_DistField = 512,
    };
    struct CmpEntries {
        CmpEntries(Scaleform::Render::GlyphCache *apGlyphCache) : pCache(apGlyphCache) {}
        bool operator()(const Scaleform::Render::TmpTextMeshEntry &, const Scaleform::Render::TmpTextMeshEntry &) const;
        const Scaleform::Render::GlyphCache * pCache;  // 0x0
    };
    struct VertexCountType {
        VertexCountType() : VStart(0), IStart(0) {}
        unsigned int VStart;  // 0x0
        unsigned int IStart;  // 0x4
    };
    TextMeshProvider(Scaleform::Render::GlyphCache *);
    virtual ~TextMeshProvider();
    void Clear();
    void ClearEntries();
    Scaleform::Render::TextMeshLayer &GetLayer(unsigned int auiValue) { return Layers[auiValue]; }
    const Scaleform::Render::TextMeshLayer &GetLayer(unsigned int auiValue) const { return Layers[auiValue]; }
    const Scaleform::Render::TextMeshEntry &GetEntry(const Scaleform::Render::TextMeshLayer &arTextMeshLayer, unsigned int auiValue) const {
        return Entries[arTextMeshLayer.Start + auiValue];
    }
    void AddNotifier(Scaleform::Render::TextNotifier *);
    void SetInUseList(bool abValue) {
        if (abValue)
            Flags |= BF_InUseList;
        else
            Flags &= ~BF_InUseList;
    }
    void SetInPinList(bool abValue) {
        if (abValue)
            Flags |= BF_InPinList;
        else
            Flags &= ~BF_InPinList;
    }
    void ClearInList() { Flags &= ~0x6; }
    bool IsInUseList() const;
    bool IsInPinList() const;
    bool IsInList() const { return (Flags & 6) != 0; }
    bool HasVectorGlyphs() const { return (Flags >> 6) & 1; }
    bool HasDistanceField() const { return (Flags >> 9) & 1; }
    void PinSlots();
    void UnpinSlots();
    void OnEvictSlots();
    bool IsInUse() const { return GetMeshUseStatus() >= Scaleform::Render::MUS_InUse; }
    void AddToInUseList();
    Scaleform::Render::Fence * GetLatestFence() const;
    bool NeedsUpdate(const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::Matrix4x4<float> &, const Scaleform::Render::Viewport &, const Scaleform::Render::TextFieldParam &) const;
    bool CreateMeshData(const Scaleform::Render::TextLayout *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::Matrix4x4<float> &, const Scaleform::Render::Viewport &, unsigned int);
    bool IsCreated() const { return (Flags >> 5) & 1; }
    float GetHeightRatio() const { return HeightRatio; }
    virtual unsigned int GetLayerCount() const;
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int);
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const { return 1; }
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *apMeshBase, Scaleform::Render::Matrix2x4<float> *apMatrix2x4, unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3) {
        apMatrix2x4->M[0][0] = 1.0f;
        apMatrix2x4->M[0][1] = 0.0f;
        apMatrix2x4->M[1][1] = 1.0f;
        apMatrix2x4->M[1][2] = 0.0f;
        apMatrix2x4->M[0][2] = 0.0f;
        apMatrix2x4->M[0][3] = 0.0f;
        apMatrix2x4->M[1][0] = 0.0f;
        apMatrix2x4->M[1][3] = 0.0f;
    }
    void Pin() { ++PinCount; }
    void Unpin() { --PinCount; }
    Scaleform::Render::TextPrimitiveBundle * GetBundle() const { return pBundle; }
    void ClearBundle() {
        pBundle = 0;
        pBundleEntry = 0;
    }
    void SetBundle(Scaleform::Render::TextPrimitiveBundle *apTextPrimitiveBundle, Scaleform::Render::BundleEntry *apBundleEntry) {
        pBundle = apTextPrimitiveBundle;
        pBundleEntry = apBundleEntry;
    }
    Scaleform::Render::MeshUseStatus GetMeshUseStatus() const;
    bool HasMask() const { return (Flags >> 8) & 1; }
    Scaleform::Render::MatrixPoolImpl::HMatrix UpdateMaskClearBounds(Scaleform::Render::MatrixPoolImpl::HMatrix);
    Scaleform::Render::MatrixPoolImpl::HMatrix GetMaskClearBounds() const;
    static unsigned int CalcVectorParams(Scaleform::Render::TextMeshLayer &, const Scaleform::Render::TextMeshEntry &, const Scaleform::Render::Matrix2x4<float> &, float, const Scaleform::Render::MatrixPoolImpl::HMatrix &, Scaleform::Render::Renderer2DImpl *, unsigned int, float *);
private:
    void addLayer(Scaleform::Render::TmpTextStorage &, unsigned __int64, unsigned __int64);
    void addLayer(Scaleform::Render::TmpTextStorage &, Scaleform::Render::TextLayerType, unsigned int, unsigned int);
    void addVectorGlyph(Scaleform::Render::TmpTextStorage &, unsigned long, Scaleform::Render::FontCacheHandle *, unsigned short, unsigned short, float, float, float);
    void addRasterGlyph(Scaleform::Render::TmpTextStorage &, Scaleform::Render::TextLayerType, Scaleform::Render::GlyphRunData &, unsigned long, Scaleform::Render::GlyphNode *, float, bool, float);
    void addTextureGlyph(Scaleform::Render::TmpTextStorage &, const Scaleform::Render::TextureGlyph *, Scaleform::Render::GlyphRunData &, unsigned long);
    void addBackground(Scaleform::Render::TmpTextStorage &, unsigned long, unsigned long, const Scaleform::Render::Rect<float> &);
    void addSelection(Scaleform::Render::TmpTextStorage &, unsigned long, const Scaleform::Render::Rect<float> &);
    void addCursor(Scaleform::Render::TmpTextStorage &, unsigned long, const Scaleform::Render::Rect<float> &);
    void addUnderline(Scaleform::Render::TmpTextStorage &, unsigned long, Scaleform::Render::TextUnderlineStyle, float, float, float);
    void addImage(Scaleform::Render::TmpTextStorage &, const Scaleform::Render::GlyphRunData &, Scaleform::Render::Image *, float, float, float, bool);
    void addMask(Scaleform::Render::TmpTextStorage &);
    void sortEntries(Scaleform::Render::TmpTextStorage &);
    static float calcHeightRatio(const Scaleform::Render::MatrixPoolImpl::HMatrix &, const Scaleform::Render::Matrix4x4<float> &, const Scaleform::Render::Viewport &);
    bool addGlyph(Scaleform::Render::TmpTextStorage &, Scaleform::Render::GlyphRunData &, unsigned int, bool, bool, bool, unsigned int);
    void createVectorGlyph(unsigned int, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::MatrixPoolImpl::HMatrix &, unsigned int);
    void setMeshData(Scaleform::Render::TessBase *, Scaleform::Render::VertexOutput *, const unsigned long *, Scaleform::Render::TextMeshProvider::VertexCountType &);
    bool generateNullVectorMesh(Scaleform::Render::VertexOutput *);
    bool generateRectangle(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::VertexOutput *, const Scaleform::Render::Matrix2x4<float> &, const float *, unsigned long, unsigned long, unsigned int);
    bool generateSelection(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &, const Scaleform::Render::Matrix2x4<float> &, unsigned int);
    bool clipGlyphRect(Scaleform::Render::Rect<float> &, Scaleform::Render::Rect<float> &) const;
    bool generateRasterMesh(Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &);
    bool generatePackedMesh(Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &);
    bool generateImageMesh(Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &);
    bool generateUnderlines(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &, const Scaleform::Render::Matrix2x4<float> &, unsigned int);
    bool generateMask(Scaleform::Render::VertexOutput *, const Scaleform::Render::TextMeshLayer &);
    float snapX(const Scaleform::Render::GlyphRunData &) const;
    float snapY(const Scaleform::Render::GlyphRunData &) const;
    Scaleform::Render::GlyphCache * pCache;  // 0x18
    unsigned int Flags;  // 0x20
    Scaleform::ArrayDH_POD<Scaleform::Render::TextNotifier *, 2, Scaleform::ArrayDefaultPolicy> Notifiers;  // 0x28
    Scaleform::ArrayDH<Scaleform::Render::TextMeshEntry, 2, Scaleform::ArrayDefaultPolicy> Entries;  // 0x48
    Scaleform::ArrayDH<Scaleform::Render::TextMeshLayer, 2, Scaleform::ArrayDefaultPolicy> Layers;  // 0x68
    unsigned __int64 PinCount;  // 0x88
    Scaleform::Render::TextPrimitiveBundle * pBundle;  // 0x90
    Scaleform::Render::BundleEntry * pBundleEntry;  // 0x98
    float HeightRatio;  // 0xa0
    Scaleform::Render::Rect<float> ClipBox;  // 0xb0
    Scaleform::Render::Rect<float> ClearBox;  // 0xc0
    Scaleform::Render::Rect<float> Bounds;  // 0xd0
    Scaleform::Render::Renderer2DImpl * pRenderer;  // 0xe0
    Scaleform::Render::MatrixPoolImpl::HMatrix ClearBounds;  // 0xe8
};

}  // namespace Render

}  // namespace Scaleform
