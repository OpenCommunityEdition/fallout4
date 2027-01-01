#include "f4_common.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x14246d440
// Scaleform::Render::TextMeshProvider::UpdateMaskClearBounds   render_textmeshprovider.cpp:1110
namespace f4m_14246d450 {
namespace Scaleform {

namespace Render {

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4() {}
    Matrix2x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }

    void SetInverse(const Matrix2x4<T>& m);
    Matrix2x4<T>& Append(const Matrix2x4<T>& m);

    Matrix2x4<T>& Invert() {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst) {
        M[0][0] = src[2] - src[0];
        M[0][1] = src[4] - src[0];
        M[0][2] = 0;
        M[0][3] = src[0];
        M[1][0] = src[3] - src[1];
        M[1][1] = src[5] - src[1];
        M[1][2] = 0;
        M[1][3] = src[1];
        Matrix2x4<T> m;
        m.M[0][0] = dst[2] - dst[0];
        m.M[0][1] = dst[4] - dst[0];
        m.M[0][2] = 0;
        m.M[0][3] = dst[0];
        m.M[1][0] = dst[3] - dst[1];
        m.M[1][1] = dst[5] - dst[1];
        m.M[1][2] = 0;
        m.M[1][3] = dst[1];
        Invert();
        Append(m);
        return *this;
    }

    Matrix2x4<T>& SetRectToRect(T sx1, T sy1, T sx2, T sy2, T dx1, T dy1, T dx2, T dy2) {
        T src[6] = { sx1, sy1, sx2, sy1, sx2, sy2 };
        T dst[6] = { dx1, dy1, dx2, dy1, dx2, dy2 };
        return SetParlToParl(src, dst);
    }
};

template <class T>
class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];

    Matrix3x4() {}
    Matrix3x4(const Matrix3x4<T>& m) {
        const uint32_t* s = reinterpret_cast<const uint32_t*>(m.M);
        uint32_t* d = reinterpret_cast<uint32_t*>(M);
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
        d[8] = s[8]; d[9] = s[9]; d[10] = s[10]; d[11] = s[11];
    }

    void MultiplyMatrix(const Matrix3x4<T>& m1, const Matrix2x4<T>& m2);

    void Prepend(const Matrix2x4<T>& m) {
        MultiplyMatrix(Matrix3x4<T>(*this), m);
    }
};

namespace MatrixPoolImpl {

struct DataHeader {
    uint64_t pad0;
    uint32_t RefCount;
    uint8_t padC[3];
    uint8_t Format;

    void AddRef() {
        ++RefCount;
    }

    void Release();
};

struct EntryHandle {
    DataHeader* pHeader;
};

extern uint8_t MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];
extern EntryHandle MatrixPoolImpl_HMatrix_NullHandle_2;

class HMatrixConstants {
public:
    enum {
        Has_3D = 0x10
    };
};

class HMatrix : public HMatrixConstants {
public:
    EntryHandle* pHandle;

    HMatrix(const HMatrix& src) : pHandle(src.pHandle) {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle_2) {
            pHandle->pHeader->AddRef();
        }
    }

    ~HMatrix() {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle_2) {
            pHandle->pHeader->Release();
        }
    }

    void operator=(const HMatrix& src);

    bool IsNull() const {
        return pHandle == &MatrixPoolImpl_HMatrix_NullHandle_2;
    }

    bool Is3D() const {
        return (pHandle->pHeader->Format & Has_3D) != 0;
    }

    const Matrix2x4<float>& GetMatrix2D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix2x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    const Matrix3x4<float>& GetMatrix3D() const {
        DataHeader* h = pHandle->pHeader;
        int offset = static_cast<int>(MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[h->Format & 0xF][4]) << 4;
        return *reinterpret_cast<const Matrix3x4<float>*>(reinterpret_cast<const uint8_t*>(h + 1) + offset);
    }

    void SetMatrix2D(const Matrix2x4<float>& m);
    void SetMatrix3D(const Matrix3x4<float>& m);
};

class MatrixPool {
public:
    HMatrix CreateMatrix(const Matrix2x4<float>& m, unsigned int formatBits);
    HMatrix CreateMatrix(const Matrix3x4<float>& m, unsigned int formatBits);
};

} // namespace MatrixPoolImpl

class Renderer2DImpl {
public:
    uint8_t pad[0xd48];
    MatrixPoolImpl::MatrixPool MPool;
};

class TextMeshProvider {
public:
    uint8_t pad0[0xc0];
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;

    MatrixPoolImpl::HMatrix UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat);
};

// src: PC_PDB_2019 0x14246d450
MatrixPoolImpl::HMatrix TextMeshProvider::UpdateMaskClearBounds(MatrixPoolImpl::HMatrix viewMat) {
    Matrix2x4<float> m2d;
    m2d.SetRectToRect(0.0f, 0.0f, 1.0f, 1.0f, ClearBox.x1, ClearBox.y1, ClearBox.x2, ClearBox.y2);

    if (viewMat.Is3D()) {
        Matrix3x4<float> m3d = viewMat.GetMatrix3D();
        m3d.Prepend(m2d);
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m3d, MatrixPoolImpl::HMatrix::Has_3D);
        } else {
            ClearBounds.SetMatrix3D(m3d);
        }
    } else {
        m2d.Append(viewMat.GetMatrix2D());
        if (ClearBounds.IsNull()) {
            ClearBounds = pRenderer->MPool.CreateMatrix(m2d, 0);
        } else {
            ClearBounds.SetMatrix2D(m2d);
        }
    }

    return ClearBounds;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14246d450

// @f4 0x14246eb50
// Scaleform::Render::TextMeshProvider::addTextureGlyph   render_textmeshprovider.cpp:1716
namespace f4m_14246eb60 {
extern void Scaleform_RefCountImpl_AddRef(void *);
extern void Scaleform_RefCountImpl_Release(void *);
extern void Render_ArrayPaged_allocPage(void *, unsigned __int64);
extern char Render_RasterGlyphVertex_Format[], Render_ImageGlyphVertex_Format[];

namespace Scaleform { class MemoryHeap; namespace Render {
struct Texture;
class TextureManager;
template<class T> struct Size { T Width, Height; };
template<class T> struct Rect { T x1,y1,x2,y2; };
template<class T> class Matrix2x4;
class ImageData;
class Palette;
class ImageUpdate;
class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    virtual unsigned GetImageType() const;
    virtual unsigned GetFormat() const;
    virtual Size<unsigned long> GetSize() const;
    virtual Rect<unsigned long> GetRect() const;
    virtual unsigned GetMipmapCount() const;
    virtual bool Decode(ImageData *,void (*)(unsigned char *, const unsigned char *, unsigned __int64, Palette *,void *),void *) const;
    virtual Image *GetAsImage();
    virtual bool IsDelegate() const;
    virtual Image *CreateSubImage(const Rect<unsigned long> &, Scaleform::MemoryHeap *);
    virtual unsigned GetUse() const;
    virtual void SetMatrix(const Matrix2x4<float>&,Scaleform::MemoryHeap *);
    virtual void GetMatrix(Matrix2x4<float> *) const;
    virtual void SetMatrixInverse(const Matrix2x4<float>&,Scaleform::MemoryHeap *);
    virtual bool GetMatrixInverse(Matrix2x4<float> *) const;
    virtual bool Map(ImageData *,unsigned,unsigned);
    virtual bool Unmap();
    virtual bool Update(ImageUpdate *);
    virtual bool Update();
    virtual Texture *GetTexture(TextureManager *);
};
struct TexturePtr {
    Texture *pObject;
    TexturePtr() : pObject(0) {}
    ~TexturePtr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    TexturePtr &operator=(Texture *ptr) {
        if (ptr) Scaleform_RefCountImpl_AddRef(ptr);
        if (pObject) Scaleform_RefCountImpl_Release(pObject);
        pObject = ptr;
        return *this;
    }
};
struct ImageFillMode { unsigned char Fill; ImageFillMode() : Fill(0) {} };
struct PrimitiveFillData {
    unsigned Type, SolidColor;
    ImageFillMode FillModes[2];
    TexturePtr Textures[2];
    const void *pFormat;
    PrimitiveFillData(unsigned type, Texture *texture, const void *format)
        : Type(type), SolidColor(0), pFormat(format) {
        FillModes[0].Fill = 3;
        FillModes[1].Fill = 0;
        Textures[0] = texture;
        Textures[1] = 0;
    }
};
class PrimitiveFill;
class PrimitiveFillManager {
public:
    PrimitiveFill *CreateFill(const PrimitiveFillData &);
};
struct GlyphCache {
    char cacheConfig[104];
    PrimitiveFillManager *pFillMan;
    TextureManager *pTexMan;
    TextureManager *GetTextureManager() const { return pTexMan; }
    PrimitiveFillManager *GetFillManager() const { return pFillMan; }
};
struct RectF { float x1, y1, x2, y2; };
struct PointF { float x, y; };
struct TextureGlyph {
    char referenceInfo[16];
    Image *pImage;
    __declspec(align(16)) RectF UvBounds;
    PointF UvOrigin;
    unsigned BindIndex;
};
struct Font { char metrics[28]; unsigned Flags; };
struct GlyphRunData {
    char Param[64];
    RectF Bounds;
    Font *pFont;
    void *pFontHandle;
    float FontSize;
    unsigned VectorSize, RasterSize;
    float NomWidth, NomHeight, TexHeight;
    unsigned long mColor;
    float NewLineX, NewLineY;
};
struct TmpTextMeshEntry {
    unsigned short LayerType, TextureId;
    unsigned EntryIdx;
    unsigned long mColor;
    PrimitiveFill *pFill;
    struct GlyphTextureEnt { RectF Coords; const TextureGlyph *pGlyph; } PackedData;
};
struct EntryArray {
    void *pHeap;
    unsigned __int64 Size, NumPages, MaxPages;
    TmpTextMeshEntry **Pages;
    void PushBack(const TmpTextMeshEntry &entry) {
        unsigned __int64 page = Size >> 6;
        if (page >= NumPages) Render_ArrayPaged_allocPage(this,page);
        Pages[page][Size & 63] = entry;
        ++Size;
    }
};
struct TmpTextStorage {
    char LHeap[40];
    EntryArray Entries;
};
class TextMeshProvider {
    char referenceInfo[24];
    GlyphCache *pCache;
    unsigned Flags;
    void addTextureGlyph(TmpTextStorage &, const TextureGlyph *, GlyphRunData &, unsigned long);
};

// src: PC_PDB_2019 0x14246eb60
void TextMeshProvider::addTextureGlyph(TmpTextStorage &storage, const TextureGlyph *tgl, GlyphRunData &data, unsigned long color) {
    TmpTextMeshEntry e;
    float x = data.NewLineX;
    Size<unsigned long> s = tgl->pImage->GetSize();
    float scale = data.FontSize / data.TexHeight;
    float width = s.Width * scale, height = s.Height * scale;
    float x1 = x + (tgl->UvBounds.x1 - tgl->UvOrigin.x) * width;
    float y1 = data.NewLineY + (tgl->UvBounds.y1 - tgl->UvOrigin.y) * height;
    float x2 = x + (tgl->UvBounds.x2 - tgl->UvOrigin.x) * width;
    float y2 = data.NewLineY + (tgl->UvBounds.y2 - tgl->UvOrigin.y) * height;
    e.LayerType = 5;
    e.TextureId = 0;
    e.EntryIdx = static_cast<unsigned>(storage.Entries.Size);
    e.mColor = color;
    if (data.pFont->Flags & 0x10000) {
        PrimitiveFillData fillData(13,tgl->pImage->GetTexture(pCache->GetTextureManager()),Render_RasterGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
        Flags |= 0x200;
        e.LayerType = 6;
    } else if (tgl->pImage->GetFormat() == 9) {
        PrimitiveFillData fillData(12,tgl->pImage->GetTexture(pCache->GetTextureManager()),Render_RasterGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
    } else {
        PrimitiveFillData fillData(11,tgl->pImage->GetTexture(pCache->GetTextureManager()),Render_ImageGlyphVertex_Format);
        e.pFill = pCache->GetFillManager()->CreateFill(fillData);
    }
    e.PackedData.Coords.x1 = x1;
    e.PackedData.Coords.y1 = y1;
    e.PackedData.Coords.x2 = x2;
    e.PackedData.Coords.y2 = y2;
    e.PackedData.pGlyph = tgl;
    storage.Entries.PushBack(e);
}
} }
}   // namespace f4m_14246eb60

