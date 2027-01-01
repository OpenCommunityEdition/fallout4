#pragma once
#include "scaleform/render/render_vertex.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_containers.h"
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
    virtual void OnStagingNodeEvict();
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
    Scale9GridData();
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
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(Scaleform::Render::MeshBase *, Scaleform::Render::VertexOutput *, unsigned int) = 0;
    virtual void OnEvict(Scaleform::Render::MeshBase *);
    virtual Scaleform::Render::Rect<float> GetIdentityBounds() const;
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::Render::Rect<float> GetCorrectBounds(const Scaleform::Render::Matrix2x4<float> &, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual bool HitTestShape(const Scaleform::Render::Matrix2x4<float> &, float, float, float, Scaleform::Render::StrokeGenerator *, const Scaleform::Render::ToleranceParams *) const;
    virtual unsigned int GetLayerCount() const;
    virtual unsigned int GetFillCount(unsigned int, unsigned int) const;
    virtual void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int);
    virtual void GetFillMatrix(Scaleform::Render::MeshBase *, Scaleform::Render::Matrix2x4<float> *, unsigned int, unsigned int, unsigned int);
    virtual bool IsValid() const;
};

class MeshProvider_RCImpl : public Scaleform::RefCountBase<Scaleform::Render::MeshProvider_RCImpl, 2>, public Scaleform::Render::MeshProvider {
public:
    virtual void AddRef();
    virtual void Release();
};

class MeshBase : public Scaleform::RefCountBase<Scaleform::Render::MeshBase, 68>, public Scaleform::Render::MeshStagingNode {
public:
    virtual bool IsEvicted() const { return StagingBufferSize == 0; }
    MeshBase(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::MeshProvider *, const Scaleform::Render::Matrix2x4<float> &, float, unsigned int, unsigned int);
    Scaleform::Render::MeshProvider * GetProvider() const;
    void ClearProvider();
    void OnEvictProviderNotify() {
        Scaleform::Render::MeshProvider *pProvider2 = pProvider;
        if (pProvider2)
            pProvider2->OnEvict(this);
    }
    Scaleform::Render::Renderer2DImpl * GetRenderer() const;
    const Scaleform::Render::Matrix2x4<float> & GetViewMatrix() const;
    float GetMorphRatio() const;
    unsigned int GetLayer() const;
    unsigned int GetMeshGenFlags() const;
    Scaleform::Render::Scale9GridData * GetScale9Grid() const;
    void SetScale9Grid(Scaleform::Render::Scale9GridData *);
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
    virtual ~VertexOutput();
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
    void RemoveMeshCacheItem(Scaleform::Render::MeshCacheItem *);
    virtual void OnStagingNodeEvict();
    virtual bool IsEvicted() const;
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
    PrimitiveFillData(const Scaleform::Render::PrimitiveFillData &);
    PrimitiveFillData(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, Scaleform::Render::Texture *, Scaleform::Render::ImageFillMode, Scaleform::Render::Texture *, Scaleform::Render::ImageFillMode);
    PrimitiveFillData(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *, Scaleform::Render::Color);
    PrimitiveFillData(Scaleform::Render::PrimitiveFillType, const Scaleform::Render::VertexFormat *);
    PrimitiveFillData();
    bool operator==(const PrimitiveFillData &other) const {
        return Type == other.Type && SolidColor == other.SolidColor && FillModes[0] == other.FillModes[0] &&
               FillModes[1] == other.FillModes[1] && Textures[0] == other.Textures[0] && Textures[1] == other.Textures[1] &&
               (pFormat == other.pFormat || *pFormat == *other.pFormat);
    }
    bool operator!=(const PrimitiveFillData &other) const { return !(*this == other); }
    Scaleform::Render::PrimitiveFillData & operator=(const Scaleform::Render::PrimitiveFillData &);
    unsigned char GetTextureCount() const;
    unsigned char GetTextureMatrixCount() const;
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
    PrimitiveFill(const Scaleform::Render::PrimitiveFillData &, Scaleform::Render::PrimitiveFillManager *);
    virtual ~PrimitiveFill();
    bool operator==(const Scaleform::Render::PrimitiveFill &) const;
    bool operator!=(const Scaleform::Render::PrimitiveFill &) const;
    Scaleform::Render::PrimitiveFillType GetType() const;
    Scaleform::Render::Color GetSolidColor() const;
    Scaleform::Render::Texture * GetTexture(unsigned int) const;
    Scaleform::Render::ImageFillMode GetFillMode(unsigned int) const;
    const Scaleform::Render::VertexFormat * GetVertexFormat() const { return Data.pFormat; }
    unsigned char GetTextureCount() const;
    unsigned char GetTextureMatrixCount() const;
    unsigned __int64 GetHashValue() const;
    bool RequiresBlend() const {
        bool bRequiresBlend = Data.RequiresBlend();
        return bRequiresBlend;
    }
    static bool IsSolid(Scaleform::Render::PrimitiveFillType);
    static bool HasTexture(Scaleform::Render::PrimitiveFillType);
    const Scaleform::Render::PrimitiveFillData & GetData() const;
    void SetManager(Scaleform::Render::PrimitiveFillManager *apPrimitiveFillManager) { pManager = apPrimitiveFillManager; }
    Scaleform::Render::PrimitiveFillManager * GetManager() const;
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
    virtual ~PrimitiveFillManager();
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
    Scaleform::Render::CacheBase * GetCache(Scaleform::Render::CacheType) const;
    void SetCache(Scaleform::Render::CacheType aeCacheType, Scaleform::Render::CacheBase *apCacheBase) {
        pCaches[aeCacheType] = apCacheBase;
    }
    bool AreCachesLocked() const { return LockFlags != 0; }
    void UnlockCaches();
    void SetCacheLocked(Scaleform::Render::CacheType);
    void ClearCacheLocked(Scaleform::Render::CacheType);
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
        virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
        virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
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
    Scaleform::Render::RenderQueueItem::Interface * GetInterface() const;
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
    Scaleform::Render::PrimitiveFill * GetFill() const;
    const Scaleform::Render::VertexFormat * GetVertexFormat() const;
    bool Insert(unsigned int, Scaleform::Render::Mesh *, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    void Remove(unsigned int, unsigned int);
    unsigned int GetMeshCount() const;
    Scaleform::Render::Mesh * GetMesh(unsigned int) const;
    void SetMesh(unsigned int, Scaleform::Render::Mesh *);
    void SetMatrix(unsigned int, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    const Scaleform::Render::MatrixPoolImpl::HMatrix & GetMatrix(unsigned int) const;
    Scaleform::Render::MatrixPoolImpl::HMatrix & GetMatrix(unsigned int);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    void VerifyMeshIndices() {}
    void UpdateMeshIndicies();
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
    void ClearMeshItem();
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
    void Init(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch::BatchType, unsigned int, unsigned int);
    Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *> GetMeshes_InstanceAdjusted() const;
    unsigned int GetMeshIndex() const;
    unsigned int GetMeshCount() const;
    Scaleform::Render::Primitive * GetPrimitive() const;
    void ClearCacheItem();
    Scaleform::Render::MeshCacheItem * GetCacheItem() const;
    void SetCacheItem(Scaleform::Render::MeshCacheItem *apMeshCacheItem) { MeshNode.SetMeshItem(apMeshCacheItem); }
    bool IsVirtual() const { return (Type == DP_Virtual) ? true : false; }
    bool IsInstanced() const { return (Type == DP_Instanced) ? true : false; }
    static Scaleform::Render::PrimitiveBatch * Create(Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveBatch::BatchType, unsigned int, unsigned int);
    void RemoveAndFree();
    void CalcMeshSizes(unsigned int *, unsigned int *);
    Scaleform::Render::PrimitiveBatch * GetNext();
    Scaleform::Render::PrimitiveBatch * GetPrev();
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
        Scaleform::Render::ComplexMesh * GetMesh();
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
    Scaleform::Render::PrimitiveFillManager * GetFillManager();
    void RemoveMeshCacheItem(Scaleform::Render::MeshCacheItem *);
    virtual bool IsEvicted() const { return (!pCacheMeshItem && StagingBufferSize == 0) ? true : false; }
    bool IsAllocTooBig() const;
    void SetAllocTooBig();
    Scaleform::Render::HAL * GetHAL() const;
    unsigned int GetLayerCount() const;
    unsigned int GetFillCount(unsigned int, unsigned int) const;
    void GetFillData(Scaleform::Render::FillData *, unsigned int, unsigned int, unsigned int) const;
    const Scaleform::Render::ComplexMesh::FillRecord * GetFillRecords() const;
    unsigned int GetFillRecordCount() const;
    const Scaleform::Render::Matrix2x4<float> * GetFillMatrixCache() const;
    Scaleform::Render::MeshCacheItem * GetCacheItem() const;
    const Scaleform::Render::Matrix2x4<float> & GetVertexMatrix() const;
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
    unsigned __int64 GetMaskCount() const;
    const Scaleform::Render::MatrixPoolImpl::HMatrix * GetMaskAreaMatrices() const;
    const Scaleform::Render::MatrixPoolImpl::HMatrix & GetMaskAreaMatrix(unsigned __int64) const;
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
    virtual void uncachePrimitive(unsigned __int64);
    virtual bool isExemptFromCaching() const;
public:
    CacheablePrimitive(bool);
    virtual ~CacheablePrimitive();
    Scaleform::Render::CacheablePrimitive::CacheState GetCacheState() const;
    void GetCacheResults(Scaleform::Render::RenderTarget **, unsigned int);
    void SetCacheResults(Scaleform::Render::CacheablePrimitive::CacheState, Scaleform::Render::RenderTarget **, unsigned int);
    void Insert(unsigned __int64, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    void Remove(unsigned __int64, unsigned __int64);
    const unsigned __int64 GetAreaMatrixCount() const;
    const Scaleform::Render::MatrixPoolImpl::HMatrix & GetAreaMatrix(unsigned int) const;
    bool GetMaskPresent() const;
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
    FilterPrimitive(Scaleform::Render::FilterSet *, bool);
    const Scaleform::Render::FilterSet * GetFilters() const;
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
protected:
    virtual void uncachePrimitive(unsigned __int64);
private:
    Scaleform::Ptr<Scaleform::Render::FilterSet> pFilters;  // 0x50
};

class BlendPrimitive : public Scaleform::Render::CacheablePrimitive {
public:
    BlendPrimitive(Scaleform::Render::BlendMode, bool);
    Scaleform::Render::BlendMode GetBlendMode() const;
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
private:
    Scaleform::Render::BlendMode BlendModeValue;  // 0x50
};

class ViewMatrix3DPrimitive : public Scaleform::RefCountBase<Scaleform::Render::ViewMatrix3DPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    ViewMatrix3DPrimitive();
    virtual ~ViewMatrix3DPrimitive();
    void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    const Scaleform::Render::Matrix3x4<float> & GetViewMatrix3D();
    void ClearViewMatrix3D();
    bool HasViewMatrix3D() const;
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Render::Matrix3x4<float> ViewMatrix;  // 0x20
    bool bHasViewMatrix;  // 0x50
};

class ProjectionMatrix3DPrimitive : public Scaleform::RefCountBase<Scaleform::Render::ProjectionMatrix3DPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    ProjectionMatrix3DPrimitive();
    virtual ~ProjectionMatrix3DPrimitive() {}
    void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &);
    const Scaleform::Render::Matrix4x4<float> & GetProjectionMatrix3D();
    void ClearProjectionMatrix3D();
    bool HasProjectionMatrix3D() const;
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Render::Matrix4x4<float> ProjectionMatrix;  // 0x20
    bool bHasProjectionMatrix;  // 0x60
};

class UserDataPrimitive : public Scaleform::RefCountBase<Scaleform::Render::UserDataPrimitive, 67>, public Scaleform::Render::RenderQueueItem::Interface {
public:
    UserDataPrimitive(Scaleform::Render::UserDataState::Data *);
    UserDataPrimitive();
    virtual ~UserDataPrimitive();
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    Scaleform::Ptr<Scaleform::Render::UserDataState::Data> pUserData;  // 0x18
};

}  // namespace Render

}  // namespace Scaleform
