#pragma once
#include <stddef.h>
#include "scaleform/render/render_vertex.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_gradients.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_states.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; template <class T> class Ptr; }
namespace Scaleform { namespace Render { class CacheBase; class CacheablePrimitive; class Color; class ComplexMesh; class FillData; class FilterSet; class GradientData; class HAL; class Image; class MaskPrimitive; class Mesh; class MeshBase; class MeshCache; class MeshCacheItem; class MeshProvider; class MeshProvider_RCImpl; class Primitive; class PrimitiveBatch; class PrimitiveEmitBuffer; class PrimitiveFill; class PrimitiveFillManager; class PrimitivePrepareBuffer; class ProjectionMatrix3DPrimitive; class RenderQueueItem; class RenderQueueProcessor; class RenderTarget; class Renderer2DImpl; class Texture; class TextureManager; class UserDataPrimitive; class VertexOutput; class ViewMatrix3DPrimitive; struct ImageFillMode; struct MeshCacheItemUseNode; struct MeshStagingNode; struct PrimitiveFillData; struct Scale9GridData; struct StrokeGenerator; struct ToleranceParams; struct VertexFormat; template <class T> class Matrix2x4; template <class T> class Rect; template <class T> class StrideArray; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class HMatrix; }}}

namespace Scaleform {

namespace Render {

enum MeshUseStatus {
    MUS_Uncached,
    MUS_LRUTail,
    MUS_PrevFrame,
    MUS_ThisFrame,
    MUS_InUse,
    MUS_Pinned,
};

struct MeshStagingNode : public Scaleform::ListNode<Scaleform::Render::MeshStagingNode> {
    virtual ~MeshStagingNode() {}
    virtual void OnStagingNodeEvict() { StagingBufferSize = 0; }
    MeshStagingNode() :
        StagingBufferSize(0),
        StagingBufferOffset(0),
        StagingBufferIndexOffset(0),
        PinCount(0),
        VertexCount(0),
        IndexCount(0) {
    }
    unsigned __int64 StagingBufferSize;  // 0x18
    unsigned __int64 StagingBufferOffset;  // 0x20
    unsigned __int64 StagingBufferIndexOffset;  // 0x28
    unsigned int PinCount;  // 0x30
    unsigned int VertexCount;  // 0x34
    unsigned int IndexCount;  // 0x38
};

struct Scale9GridData : public Scaleform::RefCountBase<Scaleform::Render::Scale9GridData, 2> {
    Scale9GridData() { }
    void MakeMeshKey(float *) const;
    Scaleform::Render::Rect<float> S9Rect;  // 0x10
    Scaleform::Render::Rect<float> Bounds;  // 0x20
    Scaleform::Render::Matrix2x4<float> ShapeMtx;  // 0x30
    Scaleform::Render::Matrix2x4<float> Scale9Mtx;  // 0x50
    Scaleform::Render::Matrix2x4<float> ViewMtx;  // 0x70
};

class MeshProvider {
public:
    virtual ~MeshProvider() {}
    virtual void AddRef() { }
    virtual void Release() { }
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int) = 0;
    virtual void OnEvict(MeshBase *) { }
    virtual Rect<float> GetIdentityBounds() const { return GetBounds(Matrix2x4<float>::Identity); }
    virtual Rect<float> GetBounds(const Matrix2x4<float> &) const { return Rect<float>(); }
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float> &, float, StrokeGenerator *, const ToleranceParams *) const { return Rect<float>(); }
    virtual bool HitTestShape(const Matrix2x4<float> &, float, float, float, StrokeGenerator *, const ToleranceParams *) const { return false; }
    virtual unsigned GetLayerCount() const { return 1; }
    virtual unsigned GetFillCount(unsigned, unsigned) const { return 0; }
    virtual void GetFillData(FillData *, unsigned, unsigned, unsigned) { }
    virtual void GetFillMatrix(MeshBase *, Matrix2x4<float> *, unsigned, unsigned, unsigned) { }
    virtual bool IsValid() const { return true; }
};

class MeshProvider_RCImpl : public Scaleform::RefCountBase<Scaleform::Render::MeshProvider_RCImpl, 2>, public Scaleform::Render::MeshProvider {
public:
    virtual void AddRef() { RefCountBase<MeshProvider_RCImpl, 2>::AddRef(); }
    virtual void Release() { RefCountBase<MeshProvider_RCImpl, 2>::Release(); }
};

class MeshBase : public Scaleform::RefCountBase<Scaleform::Render::MeshBase, 68>, public Scaleform::Render::MeshStagingNode {
public:
    virtual bool IsEvicted() const { return StagingBufferSize == 0; }
    MeshBase(Renderer2DImpl *prenderer2D, MeshProvider *pprovider, const Matrix2x4<float> &viewMatrix, float morphRatio, unsigned layer, unsigned mgFlags) :
        pRenderer2D(prenderer2D),
        pProvider(pprovider),
        ViewMatrix(viewMatrix),
        MorphRatio(morphRatio),
        Layer(layer),
        MGFlags(mgFlags) {
    }
    MeshProvider *GetProvider() const { return pProvider; }
    void ClearProvider() { pProvider = 0; }
    void OnEvictProviderNotify() {
        Scaleform::Render::MeshProvider *pProvider2 = pProvider;
        if (pProvider2)
            pProvider2->OnEvict(this);
    }
    Renderer2DImpl *GetRenderer() const { return pRenderer2D; }
    const Matrix2x4<float> &GetViewMatrix() const { return ViewMatrix; }
    float GetMorphRatio() const { return MorphRatio; }
    unsigned GetLayer() const { return Layer; }
    unsigned GetMeshGenFlags() const { return MGFlags; }
    Scale9GridData *GetScale9Grid() const { return pScale9Grid; }
    void SetScale9Grid(Scale9GridData *pgrid) { pScale9Grid = pgrid; }
private:
    Scaleform::Render::Renderer2DImpl * pRenderer2D;  // 0x50
    Scaleform::Ptr<Scaleform::Render::MeshProvider> pProvider;  // 0x58
    Scaleform::Ptr<Scaleform::Render::Scale9GridData> pScale9Grid;  // 0x60
    Scaleform::Render::Matrix2x4<float> ViewMatrix;  // 0x70
    float MorphRatio;  // 0x90
    unsigned int Layer;  // 0x94
    unsigned int MGFlags;  // 0x98
};

enum FillMergeFlags {
    FillMerge_None,
    FillMerge_EAlpha,
    FillMerge_Weight,
    FillMerge_EAlpha_Weight,
};

class VertexOutput {
public:
    struct Fill {
        unsigned int VertexCount;  // 0x0
        unsigned int IndexCount;  // 0x4
        const Scaleform::Render::VertexFormat * pFormat;  // 0x8
        unsigned int FillIndex0;  // 0x10
        unsigned int FillIndex1;  // 0x14
        unsigned int MergeFlags;  // 0x18
        unsigned int MeshIndex;  // 0x1c
    };
    virtual ~VertexOutput() { }
    virtual bool BeginOutput(const Scaleform::Render::VertexOutput::Fill *, unsigned int, const Scaleform::Render::Matrix2x4<float> &) = 0;
    virtual void EndOutput() = 0;
    virtual void SetVertices(unsigned int, unsigned int, void *, unsigned int) = 0;
    virtual void SetIndices(unsigned int, unsigned int, unsigned short *, unsigned int) = 0;
};

enum MeshGenFlags {
    Mesh_EdgeAA = 1,
    Mesh_Mask,
    Mesh_Scale9 = 8,
};

class Mesh : public Scaleform::Render::MeshBase {
public:
    Mesh(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::MeshProvider *, const Scaleform::Render::Matrix2x4<float> &, float, unsigned int, unsigned int);
    virtual ~Mesh();
    void RemoveMeshCacheItem(MeshCacheItem *pitem) {
        CacheItems.Remove(pitem);
        if (CacheItems.GetSize() == 0 && StagingBufferSize == 0)
            OnEvictProviderNotify();
    }
    virtual void OnStagingNodeEvict() {
        StagingBufferSize = 0;
        if (CacheItems.GetSize() == 0)
            OnEvictProviderNotify();
    }
    virtual bool IsEvicted() const { return CacheItems.GetSize() == 0 && StagingBufferSize == 0; }
    Scaleform::Render::MeshUseStatus GetUseStatus() const;
    void AddRef_NTimes(unsigned int);
    void Release_NTimes(unsigned int);
    static void AddRef_Array(Scaleform::Render::Mesh **, unsigned int);
    static void Release_Array(Scaleform::Render::Mesh **, unsigned int);
    Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *, 2> CacheItems;  // 0xa0
    Scaleform::Render::Matrix2x4<float> VertexMatrix;  // 0xc0
    bool LargeMesh;  // 0xe0
};

enum PrimitiveFillType {
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count,
};

enum PrimitiveFillFlags {
    FF_Multiply = 1,
    FF_Invert,
    FF_AlphaWrite = 4,
    FF_Cxform = 8,
    FF_3DProjection = 16,
    FF_Blending = 32,
    FF_BlendMask = 3,
};

struct PrimitiveFillData {
    PrimitiveFillData(const PrimitiveFillData &src) : Type(src.Type), SolidColor(src.SolidColor), pFormat(src.pFormat) {
        FillModes[0] = src.FillModes[0];
        FillModes[1] = src.FillModes[1];
        Textures[0] = src.Textures[0];
        Textures[1] = src.Textures[1];
    }
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat *pformat, Texture *ptexture0, ImageFillMode fm0, Texture *ptexture1 = 0,
                      ImageFillMode fm1 = ImageFillMode()) :
        Type(type),
        SolidColor(0),
        pFormat(pformat) {
        FillModes[0] = fm0;
        FillModes[1] = fm1;
        Textures[0] = ptexture0;
        Textures[1] = ptexture1;
    }
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat *pformat, Color color) : Type(type), SolidColor(color), pFormat(pformat) { }
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat *pformat) : Type(type), SolidColor(0), pFormat(pformat) { }
    PrimitiveFillData() : Type(PrimFill_None), SolidColor(0), pFormat(0) { }
    bool operator==(const PrimitiveFillData &other) const {
        return Type == other.Type && SolidColor == other.SolidColor && FillModes[0] == other.FillModes[0] &&
               FillModes[1] == other.FillModes[1] && Textures[0] == other.Textures[0] && Textures[1] == other.Textures[1] &&
               (pFormat == other.pFormat || *pFormat == *other.pFormat);
    }
    bool operator!=(const PrimitiveFillData &other) const { return !(*this == other); }
    Scaleform::Render::PrimitiveFillData & operator=(const Scaleform::Render::PrimitiveFillData &);
    UByte GetTextureCount() const {
        if (Type >= PrimFill_Texture)
            return (Type == PrimFill_2Texture || Type == PrimFill_2Texture_EAlpha) ? 2 : 1;
        return 0;
    }
    UByte GetTextureMatrixCount() const {
        if (Type >= PrimFill_Texture && Type <= PrimFill_2Texture_EAlpha)
            return (Type == PrimFill_2Texture || Type == PrimFill_2Texture_EAlpha) ? 2 : 1;
        return 0;
    }
    unsigned __int64 GetHashValue() const {
        return (UPInt)Type ^ ((UPInt)Textures[0].GetPtr() >> 2) ^ (UPInt)Textures[1].GetPtr() ^ (UPInt)SolidColor.Raw ^
               (UPInt)((FillModes[0].Fill ^ (FillModes[1].Fill << 2)) << 2) ^ (UPInt)pFormat->Size;
    }
    bool RequiresBlend() const;
    static bool CheckVertexFormat(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *);
    Scaleform::Render::PrimitiveFillType Type;  // 0x0
    Scaleform::Render::Color SolidColor;  // 0x4
    Scaleform::Render::ImageFillMode FillModes[2];  // 0x8
    Scaleform::Ptr<Scaleform::Render::Texture> Textures[2];  // 0x10
    const Scaleform::Render::VertexFormat * pFormat;  // 0x20
};

inline bool PrimitiveFillData::RequiresBlend() const {
    switch (Type) {
    case PrimFill_None:
    case PrimFill_Mask:
        return false;
    case PrimFill_SolidColor:
        return SolidColor.GetAlpha() != 0xFF;
    case PrimFill_Texture:
    case PrimFill_2Texture:
    case PrimFill_UVTexture:
        for (int i = 0; i < 2; i++) {
            if (!Textures[i])
                continue;
            switch (Textures[i]->GetFormat()) {
            case Image_R8G8B8:
            case Image_B8G8R8:
            case Image_PVRTC_RGB_4BPP:
            case Image_PVRTC_RGB_2BPP:
            case Image_ATCIC:
            case Image_Y8_U2_V2:
                break;
            default:
                return true;
            }
        }
        return false;
    default:
        return true;
    }
}

enum FillType {
    Fill_None,
    Fill_Mask,
    Fill_SolidColor,
    Fill_VColor,
    Fill_Image,
    Fill_Gradient,
    Fill_VColor_TestKey,
};

class FillData {
public:
    FillData(Scaleform::Render::GradientData *);
    FillData(Scaleform::Render::Image *, Scaleform::Render::ImageFillMode);
    FillData(unsigned long);
    FillData(Scaleform::Render::FillType);
    Scaleform::Render::FillType Type;  // 0x0
    union {
        unsigned long Color;  // 0x8
        Scaleform::Render::GradientData * pGradient;  // 0x8
        Scaleform::Render::Image * pImage;  // 0x8
    };
    Scaleform::Render::PrimitiveFillType PrimFill;  // 0x10
    Scaleform::Render::ImageFillMode FillMode;  // 0x14
    const Scaleform::Render::VertexFormat * pVFormat;  // 0x18
};

class PrimitiveFill : public Scaleform::RefCountBaseNTS<Scaleform::Render::PrimitiveFill, 71> {
public:
    struct PtrHashFunctor {
        unsigned __int64 operator()(const PrimitiveFillData &data) const { return data.GetHashValue(); }
        unsigned __int64 operator()(const PrimitiveFill *fill) const { return fill->Data.GetHashValue(); }
    };
private:
    void operator=(const Scaleform::Render::PrimitiveFill &);
public:
    PrimitiveFill(const PrimitiveFillData &data, PrimitiveFillManager *pmanager = 0) : Data(data), pManager(pmanager) { }
    virtual ~PrimitiveFill();
    bool operator==(const PrimitiveFill &other) const { return Data == other.Data; }
    bool operator!=(const PrimitiveFill &other) const { return !(Data == other.Data); }
    PrimitiveFillType GetType() const { return Data.Type; }
    Color GetSolidColor() const { return Data.SolidColor; }
    Texture *GetTexture(unsigned index) const { return Data.Textures[index]; }
    ImageFillMode GetFillMode(unsigned index) const { return Data.FillModes[index]; }
    const Scaleform::Render::VertexFormat * GetVertexFormat() const { return Data.pFormat; }
    UByte GetTextureCount() const { return Data.GetTextureCount(); }
    UByte GetTextureMatrixCount() const { return Data.GetTextureMatrixCount(); }
    UPInt GetHashValue() const { return Data.GetHashValue(); }
    bool RequiresBlend() const {
        bool bRequiresBlend = Data.RequiresBlend();
        return bRequiresBlend;
    }
    static bool IsSolid(Scaleform::Render::PrimitiveFillType);
    static bool HasTexture(Scaleform::Render::PrimitiveFillType);
    const PrimitiveFillData &GetData() const { return Data; }
    void SetManager(Scaleform::Render::PrimitiveFillManager *apPrimitiveFillManager) { pManager = apPrimitiveFillManager; }
    PrimitiveFillManager *GetManager() const { return pManager; }
    friend bool operator==(const PrimitiveFill *a, const PrimitiveFillData &b);

protected:
    const Scaleform::Render::PrimitiveFillData Data;  // 0x10
    Scaleform::Render::PrimitiveFillManager * pManager;  // 0x38
};

inline bool operator==(const PrimitiveFill *a, const PrimitiveFillData &b) { return a->Data == b; }

class PrimitiveFillManager : public Scaleform::RefCountBase<Scaleform::Render::PrimitiveFillManager, 71> {
public:
    typedef Scaleform::HashSetLH<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor> > FillHashSet;
    typedef Scaleform::HashSetLH<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor> > GradientHashSet;
    PrimitiveFillManager(Scaleform::Render::HAL *apHAL) : pHAL(apHAL) {}
    virtual ~PrimitiveFillManager() { }
    Scaleform::Render::PrimitiveFill * CreateFill(const Scaleform::Render::FillData &, Scaleform::Ptr<Scaleform::Render::Image> *, Scaleform::Render::TextureManager *, float);
    Scaleform::Render::PrimitiveFill * CreateFill(const Scaleform::Render::PrimitiveFillData &);
    Scaleform::Render::PrimitiveFill * CreateMergedFill(unsigned int, const Scaleform::Render::VertexFormat *, const Scaleform::Render::FillData *, const Scaleform::Render::FillData *, Scaleform::Ptr<Scaleform::Render::Image> *, Scaleform::Ptr<Scaleform::Render::Image> *, Scaleform::Render::TextureManager *, float);
    Scaleform::Render::HAL * GetHAL() const { return pHAL; }
    unsigned __int64 GetNumGradients() const;
private:
    void removeFill(Scaleform::Render::PrimitiveFill *);
    void removeGradient(Scaleform::Render::GradientImage *);
    Scaleform::Render::Image * createGradientImage(Scaleform::Render::GradientData *, float);
    Scaleform::Render::HAL * pHAL;  // 0x10
    Scaleform::HashSetLH<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor, Scaleform::Render::PrimitiveFill::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *, Scaleform::Render::PrimitiveFill::PtrHashFunctor> > FillSet;  // 0x18
    Scaleform::HashSetLH<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor, Scaleform::Render::GradientImage::PtrHashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *, Scaleform::Render::GradientImage::PtrHashFunctor> > Gradients;  // 0x20
};

struct DistFieldUniforms {
    DistFieldUniforms() :
        Width(9.0f) {
        ShadowOffset[3] = 0.0f;
        ShadowWidth = 0.0f;
        ShadowOffset[1] = 0.0f;
        ShadowOffset[2] = 0.0f;
        ShadowOffset[0] = 0.0f;
        ShadowEnable = 0.0f;
    }
    float ShadowColor[4];  // 0x0
    float ShadowEnable;  // 0x10
    float padding[3];  // 0x14
    float ShadowOffset[4];  // 0x20
    float ShadowWidth;  // 0x30
    float padding2[2];  // 0x34
    float Width;  // 0x3c
};

class CacheBase {
public:
    virtual ~CacheBase() {}
    virtual void UnlockBuffers() = 0;
};

enum CacheType {
    Cache_Mesh,
    Cache_Glyph,
    Cache_Count,
};

class RQCacheInterface {
public:
    RQCacheInterface() {
        LockFlags = 0;
        pCaches[0] = 0;
        pCaches[1] = 0;
    }
    CacheBase *GetCache(CacheType type) const { return pCaches[type]; }
    void SetCache(Scaleform::Render::CacheType aeCacheType, Scaleform::Render::CacheBase *apCacheBase) {
        pCaches[aeCacheType] = apCacheBase;
    }
    bool AreCachesLocked() const { return LockFlags != 0; }
    void UnlockCaches() {
        for (unsigned i = 0; i < Cache_Count; i++) {
            if ((LockFlags & (1 << i)) && pCaches[i])
                pCaches[i]->UnlockBuffers();
        }
    }
    void SetCacheLocked(CacheType type) { LockFlags |= 1 << type; }
    void ClearCacheLocked(CacheType type) { LockFlags &= ~(1 << type); }
private:
    Scaleform::Render::CacheBase * pCaches[2];  // 0x0
    unsigned int LockFlags;  // 0x10
};

class RenderQueueItem {
public:
    enum QIPrepareResult {
        QIP_Done,
        QIP_NeedCache,
    };
    class Interface {
    public:
        virtual ~Interface() {}
        virtual QIPrepareResult Prepare(RenderQueueItem &, RenderQueueProcessor &, bool) { return QIP_Done; }
        virtual void EmitToHAL(RenderQueueItem &, RenderQueueProcessor &) { }
    };
    RenderQueueItem(const Scaleform::Render::RenderQueueItem &);
    RenderQueueItem(Scaleform::Render::RenderQueueItem::Interface *apInterface, void *apBuffer) : pImpl(apInterface), Data(apBuffer) {}
    RenderQueueItem();
    void Clear() {
        pImpl = 0;
        Data = 0;
    }
    void Init(Scaleform::Render::RenderQueueItem::Interface *, void *);
    Scaleform::Render::RenderQueueItem &operator=(const Scaleform::Render::RenderQueueItem &arRenderQueueItem) {
        pImpl = arRenderQueueItem.pImpl;
        Data = arRenderQueueItem.Data;
        return *this;
    }
    void * GetData() const { return Data; }
    Interface *GetInterface() const { return pImpl; }
    Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueProcessor &arRenderQueueProcessor, bool abValue) {
        return pImpl->Prepare(*this, arRenderQueueProcessor, abValue);
    }
    void EmitToHAL(Scaleform::Render::RenderQueueProcessor &arRenderQueueProcessor) { pImpl->EmitToHAL(*this, arRenderQueueProcessor); }
protected:
    Scaleform::Render::RenderQueueItem::Interface * pImpl;  // 0x0
    void * Data;  // 0x8
};

class Primitive : public Scaleform::RefCountBase<Scaleform::Render::Primitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    struct MeshEntry {
        Scaleform::Render::MatrixPoolImpl::HMatrix M;  // 0x0
        Scaleform::Ptr<Scaleform::Render::Mesh> pMesh;  // 0x8
    };
    Primitive(Scaleform::Render::HAL *, Scaleform::Render::PrimitiveFill *);
    virtual ~Primitive();
    PrimitiveFill *GetFill() const { return pFill; }
    const VertexFormat *GetVertexFormat() const { return pFill->GetVertexFormat(); }
    bool Insert(unsigned int, Scaleform::Render::Mesh *, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    void Remove(unsigned int, unsigned int);
    unsigned GetMeshCount() const { return (unsigned)Meshes.GetSize(); }
    Mesh *GetMesh(unsigned index) const { return Meshes[index].pMesh; }
    void SetMesh(unsigned int, Scaleform::Render::Mesh *);
    void SetMatrix(unsigned index, const MatrixPoolImpl::HMatrix &m) { Meshes[index].M = m; }
    const MatrixPoolImpl::HMatrix &GetMatrix(unsigned index) const { return Meshes[index].M; }
    MatrixPoolImpl::HMatrix &GetMatrix(unsigned index) { return Meshes[index].M; }
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    void VerifyMeshIndices() {}
    void UpdateMeshIndicies() {
        if (ModifyIndex < (unsigned)Meshes.GetSize())
            updateMeshIndicies_Impl();
    }
protected:
    Scaleform::Render::RenderQueueItem::QIPrepareResult prepare(void *, Scaleform::Render::PrimitivePrepareBuffer *, Scaleform::Render::PrimitiveEmitBuffer *, Scaleform::Render::HAL *, Scaleform::Render::MeshCache *, bool);
    void emitToHAL(void *, Scaleform::Render::PrimitivePrepareBuffer *, Scaleform::Render::PrimitiveEmitBuffer *, Scaleform::Render::HAL *);
    void updateMeshIndicies_Impl();
public:
    Scaleform::Render::HAL * pHAL;  // 0x18
    Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;  // 0x20
    Scaleform::List<Scaleform::Render::PrimitiveBatch, Scaleform::Render::PrimitiveBatch> Batches;  // 0x28
    const unsigned char MatricesPerMesh;  // 0x38
    Scaleform::ArrayLH<Scaleform::Render::Primitive::MeshEntry, 2, Scaleform::ArrayDefaultPolicy> Meshes;  // 0x40
    unsigned int ModifyIndex;  // 0x58
};

struct MeshCacheItemUseNode : public Scaleform::ListNode<Scaleform::Render::MeshCacheItemUseNode> {
    void ClearMeshItem() {
        if (pMeshItem) {
            RemoveNode();
            pMeshItem = 0;
        }
    }
    void SetMeshItem(Scaleform::Render::MeshCacheItem *);
    Scaleform::Render::MeshCacheItem * pMeshItem;  // 0x10
};

class PrimitiveBatch : public Scaleform::ListNode<Scaleform::Render::PrimitiveBatch> {
public:
    enum BatchType {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = 3,
    };
    void Init(Primitive *pprimitive, BatchType type, unsigned meshIndex, unsigned meshCount) {
        Type = type;
        pPrimitive = pprimitive;
        MeshNode.pMeshItem = 0;
        pFormat = 0;
        LargeMesh = false;
        MeshIndex = meshIndex;
        MeshCount = meshCount;
    }
    // An instanced batch has only one mesh.
    StrideArray<MeshBase *> GetMeshes_InstanceAdjusted() const {
        pPrimitive->UpdateMeshIndicies();
        unsigned meshCount = (Type == DP_Instanced) ? 1 : MeshCount;
        return StrideArray<MeshBase *>((MeshBase **)&pPrimitive->Meshes[MeshIndex].pMesh, meshCount, sizeof(Primitive::MeshEntry));
    }
    unsigned GetMeshIndex() const { return MeshIndex; }
    unsigned GetMeshCount() const { return MeshCount; }
    Primitive *GetPrimitive() const { return pPrimitive; }
    void ClearCacheItem() { MeshNode.ClearMeshItem(); }
    MeshCacheItem *GetCacheItem() const { return MeshNode.pMeshItem; }
    void SetCacheItem(Scaleform::Render::MeshCacheItem *apMeshCacheItem) { MeshNode.SetMeshItem(apMeshCacheItem); }
    bool IsVirtual() const { return (Type == DP_Virtual) ? true : false; }
    bool IsInstanced() const { return (Type == DP_Instanced) ? true : false; }
    static Scaleform::Render::PrimitiveBatch * Create(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch::BatchType, unsigned int, unsigned int);
    void RemoveAndFree();
    void CalcMeshSizes(unsigned int *, unsigned int *);
    PrimitiveBatch *GetNext() { return pNext; }
    PrimitiveBatch *GetPrev() { return pPrev; }
    Scaleform::Render::MeshCacheItemUseNode MeshNode;  // 0x10
    Scaleform::Render::PrimitiveBatch::BatchType Type;  // 0x28
    const Scaleform::Render::VertexFormat * pFormat;  // 0x30
    bool LargeMesh;  // 0x38
protected:
    Scaleform::Render::Primitive * pPrimitive;  // 0x40
    unsigned int MeshCount;  // 0x48
    unsigned int MeshIndex;  // 0x4c
};

class ComplexMesh : public Scaleform::Render::MeshBase {
public:
    struct UpdateNode : public Scaleform::ListNode<Scaleform::Render::ComplexMesh::UpdateNode> {
        UpdateNode() {
            pPrev = 0;
            pNext = 0;
        }
        ComplexMesh *GetMesh() { return (ComplexMesh *)((UByte *)this - offsetof(ComplexMesh, UpdateListNode)); }
    };
    struct FillRecord {
        Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;  // 0x0
        const Scaleform::Render::VertexFormat * pFormats[2];  // 0x8
        unsigned int IndexOffset;  // 0x18
        unsigned int IndexCount;  // 0x1c
        unsigned __int64 VertexByteOffset;  // 0x20
        unsigned int VertexCount;  // 0x28
        unsigned int FillMatrixIndex[2];  // 0x2c
        unsigned int MergeFlags;  // 0x34
    };
    ComplexMesh(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::MeshProvider *, Scaleform::Render::PrimitiveFillManager *, const Scaleform::Render::Matrix2x4<float> &, float, unsigned int, unsigned int);
    virtual ~ComplexMesh();
    PrimitiveFillManager *GetFillManager() { return pFillManager; }
    void RemoveMeshCacheItem(MeshCacheItem *) {
        pCacheMeshItem = 0;
        OnEvictProviderNotify();
    }
    virtual bool IsEvicted() const { return (!pCacheMeshItem && StagingBufferSize == 0) ? true : false; }
    bool IsAllocTooBig() const { return AllocTooBig; }
    void SetAllocTooBig() { AllocTooBig = true; }
    HAL *GetHAL() const { return pFillManager->GetHAL(); }
    unsigned GetLayerCount() const { return GetProvider()->GetLayerCount(); }
    unsigned GetFillCount(unsigned layer, unsigned meshGenFlags) const { return GetProvider()->GetFillCount(layer, meshGenFlags); }
    void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int) const;
    const FillRecord *GetFillRecords() const { return &FillRecords[0]; }
    unsigned GetFillRecordCount() const { return (unsigned)FillRecords.GetSize(); }
    const Matrix2x4<float> *GetFillMatrixCache() const { return &FillMatrixCache[0]; }
    MeshCacheItem *GetCacheItem() const { return pCacheMeshItem; }
    const Matrix2x4<float> &GetVertexMatrix() const { return VertexMatrix; }
    bool InitFillRecords(const Scaleform::Render::VertexOutput::Fill *, unsigned int, const Scaleform::Render::Matrix2x4<float> &, Scaleform::Render::HAL *, unsigned __int64 *, unsigned int *, unsigned int *);
private:
    void updateFillMatrixCache(const Scaleform::Render::Matrix2x4<float> &);
    bool updateFills();
    Scaleform::Render::ComplexMesh::UpdateNode UpdateListNode;  // 0xa0
    Scaleform::Render::PrimitiveFillManager * pFillManager;  // 0xb0
    Scaleform::Render::MeshCacheItem * pCacheMeshItem;  // 0xb8
    bool AllocTooBig;  // 0xc0
    Scaleform::Render::Matrix2x4<float> VertexMatrix;  // 0xd0
    Scaleform::ArrayLH<Scaleform::Render::ComplexMesh::FillRecord, 2, Scaleform::ArrayDefaultPolicy> FillRecords;  // 0xf0
    Scaleform::ArrayLH<Scaleform::Render::Matrix2x4<float>, 2, Scaleform::ArrayDefaultPolicy> FillMatrixCache;  // 0x108
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Image>, 2, Scaleform::ArrayDefaultPolicy> GradientImages;  // 0x120
};

class MaskPrimitive : public Scaleform::RefCountBase<Scaleform::Render::MaskPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    MaskPrimitive() {}
    UPInt GetMaskCount() const { return MaskAreas.GetSize(); }
    const MatrixPoolImpl::HMatrix *GetMaskAreaMatrices() const { return &MaskAreas[0]; }
    const MatrixPoolImpl::HMatrix &GetMaskAreaMatrix(UPInt index) const { return MaskAreas[index]; }
    void Insert(unsigned __int64, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    void Remove(unsigned __int64, unsigned __int64);
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::ArrayLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2, Scaleform::ArrayDefaultPolicy> MaskAreas;  // 0x18
};

class CacheablePrimitive : public Scaleform::RefCountBase<Scaleform::Render::CacheablePrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    enum CacheState {
        Cache_Uncached,
        Cache_PreTarget,
        Cache_Target,
        Cache_Count,
    };
protected:
    virtual void uncachePrimitive(UPInt) { }
    virtual bool isExemptFromCaching() const { return false; }
public:
    CacheablePrimitive(bool);
    virtual ~CacheablePrimitive();
    CacheState GetCacheState() const { return Caching; }
    void GetCacheResults(Scaleform::Render::RenderTarget **, unsigned int);
    void SetCacheResults(Scaleform::Render::CacheablePrimitive::CacheState, Scaleform::Render::RenderTarget **, unsigned int);
    void Insert(unsigned __int64, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    void Remove(unsigned __int64, unsigned __int64);
    const UPInt GetAreaMatrixCount() const { return PrimitiveArea.GetSize(); }
    const MatrixPoolImpl::HMatrix &GetAreaMatrix(unsigned index) const { return PrimitiveArea[index]; }
    bool GetMaskPresent() const { return MaskPresent; }
    static const unsigned int MaximumCachedResults;
protected:
    Scaleform::Render::CacheablePrimitive::CacheState Caching;  // 0x18
    Scaleform::Ptr<Scaleform::Render::RenderTarget> CacheResults[2];  // 0x20
    Scaleform::ArrayLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2, Scaleform::ArrayDefaultPolicy> PrimitiveArea;  // 0x30
    bool MaskPresent;  // 0x48
};

enum FilterTargets {
    Target_Source,
    Target_Destination,
    Target_Original,
    Target_Alpha = 2,
    Target_Count,
};

class FilterPrimitive : public Scaleform::Render::CacheablePrimitive {
public:
    FilterPrimitive(FilterSet *pfilters, bool maskPresent) : CacheablePrimitive(maskPresent), pFilters(pfilters) { }
    const FilterSet *GetFilters() const { return pFilters; }
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
protected:
    virtual void uncachePrimitive(unsigned __int64);
private:
    Scaleform::Ptr<Scaleform::Render::FilterSet> pFilters;  // 0x50
};

class BlendPrimitive : public Scaleform::Render::CacheablePrimitive {
public:
    BlendPrimitive(BlendMode mode, bool maskPresent) : CacheablePrimitive(maskPresent), BlendModeValue(mode) { }
    BlendMode GetBlendMode() const { return BlendModeValue; }
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
private:
    Scaleform::Render::BlendMode BlendModeValue;  // 0x50
};

class ViewMatrix3DPrimitive : public Scaleform::RefCountBase<Scaleform::Render::ViewMatrix3DPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    ViewMatrix3DPrimitive() : bHasViewMatrix(false) { }
    virtual ~ViewMatrix3DPrimitive() { }
    void SetViewMatrix3D(const Matrix3x4<float> &m) {
        ViewMatrix = m;
        bHasViewMatrix = true;
    }
    const Matrix3x4<float> &GetViewMatrix3D() { return ViewMatrix; }
    void ClearViewMatrix3D() { bHasViewMatrix = false; }
    bool HasViewMatrix3D() const { return bHasViewMatrix; }
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Render::Matrix3x4<float> ViewMatrix;  // 0x20
    bool bHasViewMatrix;  // 0x50
};

class ProjectionMatrix3DPrimitive : public Scaleform::RefCountBase<Scaleform::Render::ProjectionMatrix3DPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    ProjectionMatrix3DPrimitive() : bHasProjectionMatrix(false) { }
    virtual ~ProjectionMatrix3DPrimitive() {}
    void SetProjectionMatrix3D(const Matrix4x4<float> &m) {
        ProjectionMatrix = m;
        bHasProjectionMatrix = true;
    }
    const Matrix4x4<float> &GetProjectionMatrix3D() { return ProjectionMatrix; }
    void ClearProjectionMatrix3D() { bHasProjectionMatrix = false; }
    bool HasProjectionMatrix3D() const { return bHasProjectionMatrix; }
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Render::Matrix4x4<float> ProjectionMatrix;  // 0x20
    bool bHasProjectionMatrix;  // 0x60
};

class UserDataPrimitive : public Scaleform::RefCountBase<Scaleform::Render::UserDataPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    UserDataPrimitive(UserDataState::Data *pdata) : pUserData(pdata) { }
    UserDataPrimitive();
    virtual ~UserDataPrimitive() { }
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Ptr<Scaleform::Render::UserDataState::Data> pUserData;  // 0x18
};

}  // namespace Render

}  // namespace Scaleform
