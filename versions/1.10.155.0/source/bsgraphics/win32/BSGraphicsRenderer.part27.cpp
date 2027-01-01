#include "f4_common.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x141d1b0d0
// BSGraphics::CreatePixelShader   bsgraphicsrenderer.cpp:7777
namespace f4m_141d1b0e0 {
struct PixelShader
{
    char data[0x78];
};

extern PixelShader Cache_f[];
extern unsigned int uiCurrent;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* mgr, unsigned __int64 size, unsigned int align, bool zero);

// src: PC_PDB_2019 0x141d1b0e0
extern "C" PixelShader* BSGraphics_CreatePixelShader()
{
    if (uiCurrent < 0x800)
        return &Cache_f[uiCurrent++];
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* p = MemoryManager_Allocate(&DAT_1438cc980, 0x78, 0, false);
    uiCurrent++;
    return (PixelShader*)p;
}
}   // namespace f4m_141d1b0e0

// @f4 0x141d1b720
// BSGraphics::RenderZPrePass   bsgraphicsrenderer.cpp:10136
namespace f4m_141d1b730 {
typedef unsigned long long VertexDescriptor;
struct DeviceContext;
struct InputLayout;
struct RasterState;
struct GpuBuffer;
struct MappedResource {
  __m128 *data;
  unsigned rowPitch, depthPitch;
};
struct ContextMethods {
  void *beforeDraw[12];
  void (*drawIndexed)(DeviceContext *, unsigned, unsigned, int);
  void *draw;
  long (*map)(DeviceContext *, GpuBuffer *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*unmap)(DeviceContext *, GpuBuffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(DeviceContext *, InputLayout *);
  void (*setVertexBuffers)(DeviceContext *, unsigned, unsigned,
                           GpuBuffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(DeviceContext *, GpuBuffer *, unsigned, unsigned);
  void *beforeRaster[23];
  void (*setRasterState)(DeviceContext *, RasterState *);
};
struct DeviceContext {
  ContextMethods *methods;
};
struct LayoutCache {
  struct Entry {
    VertexDescriptor descriptor;
    InputLayout *layout;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(VertexDescriptor key) const;
  bool BSTScatterTableKernel_SetAt(Entry *, unsigned, const VertexDescriptor *,
                     InputLayout *const *, unsigned *);
  void BSTScatterTableBase_Rehash();
  void insert(const VertexDescriptor &key, unsigned bucket,
              InputLayout *const &value);
};
void BSCRC32_GenerateCRC(unsigned *, VertexDescriptor, unsigned);
// __forceinline: the game inlines this lookup (its loop is in the listing at
// +0x137); MSVC 2012 keeps a plain inline out of line here.
__forceinline LayoutCache::Entry *
LayoutCache::find(VertexDescriptor key) const {
  unsigned hash;
  BSCRC32_GenerateCRC(&hash, key, 0);
  Entry *found = 0;
  if (entries) {
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      do {
        if (entry->descriptor == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
  }
  return found;
}
inline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket,
                                InputLayout *const &value) {
  unsigned position;
  while (!BSTScatterTableKernel_SetAt(entries, bucket, &key, &value, &position))
    BSTScatterTableBase_Rehash();
}
struct RenderThread {
  char renderingState[0x2fb8];
  LayoutCache layouts;
};
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern GpuBuffer *BSGraphics_pZPrePassConstantBuffer;
extern RasterState *BSGraphics_RasterStateObject[2][3][9][2];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
// DirectXMath g_XMMask3 and g_XMIdentityR3, bound by address (no DirectXMath
// header in the kit).
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);
struct Buffer {
  GpuBuffer *resource;
  char state[0x40];
  unsigned offset;
  void BSGraphics_WaitBufferUntilReady(DeviceContext *);
};
struct Geometry {
  VertexDescriptor descriptor;
  Buffer *vertices, *indices;
};
struct DrawSegment {
  unsigned firstIndex, triangles;
};
struct Segments {
  char geometryState[0x20];
  DrawSegment *segments;
  unsigned count;
  char segmentation[8];
  unsigned triangles;
  char visibility[5];
  bool single;
  void BSGeometrySegmentData_UpdateDrawData();
};
struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    MatrixRows result;
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }
};
struct ObjectTransform {
  __m128 rotation[3], translateScale;
  MatrixRows matrix() const {
    __m128 translation = translateScale;
    MatrixRows m;
    __m128 scale =
        _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                     _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(rotation[0], scale);
    m.row[1] = _mm_mul_ps(rotation[1], scale);
    m.row[2] = _mm_mul_ps(rotation[2], scale);
    return m;
  }
};
struct DrawRecord {
  Geometry *geometry;
  const ObjectTransform *transform;
  Segments *segments;
  unsigned indexCount;
  unsigned short cull, bias;
};
struct RasterOptions {
  char pipelineState[0xb8];
  int fillMode;
  unsigned rasterSettings[2];
  int scissor;
};
// src: PC_PDB_2019 0x141d1b730
// BSGraphics::RenderZPrePass(const RendererShadowState &, const
// ZPrePassDrawData &, unsigned __int64 &, unsigned short &, unsigned short &).
// Rule 1 (bound by address): written as BSGraphics_RenderZPrePass so DoZPrePass can carry
// it as a second body. The PDB's references are written as pointers (same
// code); RasterOptions and DrawRecord are stand-ins for RendererShadowState and
// ZPrePassDrawData with only the fields used here.
void BSGraphics_RenderZPrePass(RasterOptions *options, DrawRecord *draw,
                   VertexDescriptor *currentLayout, unsigned short *currentCull,
                   unsigned short *currentBias) {
  Geometry *geometry = draw->geometry;
  const ObjectTransform *transform = draw->transform;
  MappedResource mapped;
  BSGraphics_pContext->methods->map(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mapped);
  MatrixRows *out = reinterpret_cast<MatrixRows *>(mapped.data);
  *out = transform->matrix().transpose();
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext, BSGraphics_pZPrePassConstantBuffer, 0);
  VertexDescriptor masked = geometry->descriptor & 0x401000000000ffULL;
  const VertexDescriptor key = masked;
  if (masked != *currentLayout) {
    *currentLayout = key;
    RenderThread *thread = BSGraphics_pCurContext;
    InputLayout *layout;
    unsigned bucket;
    LayoutCache::Entry *found = thread->layouts.find(key);
    bool present = found != 0;
    if (present)
      layout = found->layout;
    if (!present) {
      layout = BSGraphics_CreateInputLayout(masked);
      InputLayout *created = layout;
      BSCRC32_GenerateCRC(&bucket, masked, 0);
      thread->layouts.insert(key, bucket, created);
    }
    BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, layout);
  }
  if (*currentCull != draw->cull || *currentBias != draw->bias) {
    *currentCull = draw->cull;
    *currentBias = draw->bias;
    BSGraphics_pContext->methods->setRasterState(
        BSGraphics_pContext, BSGraphics_RasterStateObject[options->fillMode][*currentCull]
                                    [*currentBias][options->scissor]);
  }
  geometry->indices->BSGraphics_WaitBufferUntilReady(BSGraphics_pContext);
  BSGraphics_pContext->methods->setIndexBuffer(BSGraphics_pContext,
                                         geometry->indices->resource, 57,
                                         geometry->indices->offset);
  unsigned offset;
  unsigned stride = unsigned((geometry->descriptor << 2) & 60);
  offset = geometry->vertices->offset;
  geometry->vertices->BSGraphics_WaitBufferUntilReady(BSGraphics_pContext);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &geometry->vertices->resource, &stride, &offset);
  Segments *segments = draw->segments;
  if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
    segments->BSGeometrySegmentData_UpdateDrawData();
    unsigned count =
        segments->single && segments->triangles > 0 ? 1 : segments->count;
    for (unsigned i = 0; i < count; ++i) {
      unsigned first, triangles;
      if (segments->single) {
        first = 0;
        triangles = segments->triangles;
      } else {
        const DrawSegment &segment = segments->segments[i];
        first = segment.firstIndex;
        triangles = segment.triangles;
      }
      BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, triangles * 3, first,
                                          0);
    }
  } else {
    BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, draw->indexCount, 0, 0);
  }
}
}   // namespace f4m_141d1b730

// @f4 0x141d1baf0
// BSGraphics::RenderAlphaTestZPrePass   bsgraphicsrenderer.cpp:10194
namespace f4m_141d1bb00 {
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11InputLayout;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;

struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};

struct ID3D11DeviceContext {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void PSSetShaderResources(unsigned StartSlot, unsigned NumViews,
                                      ID3D11ShaderResourceView *const *ppShaderResourceViews);
    virtual void v9();
    virtual void PSSetSamplers(unsigned StartSlot, unsigned NumSamplers, ID3D11SamplerState *const *ppSamplers);
    virtual void v11();
    virtual void DrawIndexed(unsigned IndexCount, unsigned StartIndexLocation, int BaseVertexLocation);
    virtual void v13();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, int MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
    virtual void v16();
    virtual void IASetInputLayout(ID3D11InputLayout *pInputLayout);
    virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers,
                                    ID3D11Buffer *const *ppVertexBuffers, const unsigned *pStrides,
                                    const unsigned *pOffsets);
    virtual void IASetIndexBuffer(ID3D11Buffer *pIndexBuffer, int Format, unsigned Offset);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(ID3D11RasterizerState *pRasterizerState);
};

typedef unsigned long long VertexDescriptor;
struct NoOpPreviousValueFunctor {};

struct LayoutCache {
    struct Entry {
        VertexDescriptor descriptor;
        ID3D11InputLayout *layout;
        Entry *next;
        Entry(Entry *link, const VertexDescriptor &key, ID3D11InputLayout *const &value)
            : descriptor(key), layout(value), next(link) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *BSTScatterTableKernel_GetNewEntry(Entry *);
    Entry *find(VertexDescriptor key) const;
    void BSTScatterTableBase_Rehash();
    void insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value);
};

void BSCRC32_GenerateCRC(unsigned &, VertexDescriptor, unsigned);
ID3D11InputLayout *BSGraphics_CreateInputLayout(VertexDescriptor);

typedef LayoutCache::Entry LayoutEntry;

// SetAt passes the table object in the first argument and the five insert arguments after it.
// @f4-second-body 0x141d1c580
bool BSTScatterTableKernel_SetAt(LayoutCache *self, LayoutEntry *apTable, unsigned auiHashValue,
                   const VertexDescriptor &aKey, ID3D11InputLayout *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        LayoutEntry *slot = &apTable[auiHashValue & (self->capacity - 1)];
        if (!slot->next) {
            new (slot) LayoutEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            LayoutEntry *item = slot;
            do {
                if (item->descriptor == aKey) {
                    item->layout = aValue;
                    inserted = true;
                    break;
                }
                item = item->next;
            } while (item != self->sentinel);
            if (!inserted) {
                LayoutEntry *fresh = self->BSTScatterTableKernel_GetNewEntry(apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32_GenerateCRC(hash, slot->descriptor, 0);
                    LayoutEntry *head = &apTable[hash & (self->capacity - 1)];
                    if (slot == head) {
                        new (fresh) LayoutEntry(slot->next, aKey, aValue);
                        slot->next = fresh;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(fresh, sizeof(LayoutEntry), slot, sizeof(LayoutEntry));
                        head->next = fresh;
                        new (slot) LayoutEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline LayoutCache::Entry *LayoutCache::find(VertexDescriptor key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (entries) {
        Entry *entry = entries + (hash & (capacity - 1));
        if (entry && entry->next) {
            do {
                if (entry->descriptor == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}

__forceinline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value) {
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(this, entries, bucket, key, value, functor))
        BSTScatterTableBase_Rehash();
}

struct RenderThread {
    char renderingState[0x2fb8];
    LayoutCache layouts;
};

namespace BSGraphics {
struct Buffer {
    ID3D11Buffer *pBuffer;
    char bufferState[0x40];
    unsigned DataOffset;
};
extern void BSGraphics_WaitBufferUntilReady(const Buffer *apBuffer, ID3D11DeviceContext *apContext);
struct VertexBuffer : Buffer {};
struct IndexBuffer : Buffer {};
struct TriShape {
    VertexDescriptor uiVertexDesc;
    VertexBuffer *pVB;
    IndexBuffer *pIB;
    unsigned uiRefCount;
};
struct Texture {
    ID3D11ShaderResourceView *pSRView;
    char streamingState[0x34];
    unsigned char uiMinLOD;
};
} // namespace BSGraphics
struct BSGeometrySegmentData {
    struct DrawData {
        unsigned uiStartIndex, uiNumPrimitives;
    };
    char geometryState[0x20];
    DrawData *pSegmentDrawData;
    unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives;
    unsigned uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
    void BSGeometrySegmentData_UpdateDrawData();
};
struct NiAlphaProperty {
    char propertyState[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};
struct NiColorA {
    float r, g, b, a;
};

struct MatrixRows {
    __m128 row[4];
    MatrixRows transpose() const {
        MatrixRows result;
        __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
        result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
        result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
        __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return result;
    }
};
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
static inline MatrixRows matrix(const NiTransform &transform) {
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    MatrixRows m;
    __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(DirectX_g_XMMask3, translation)),
                                             _mm_castps_si128(DirectX_g_XMIdentityR3)));
    m.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), scale);
    m.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), scale);
    m.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), scale);
    return m;
}

namespace BSGraphics {
struct RendererShadowState {
    char renderTargets[0xb8];
    int eRasterStateFillMode;
    char rasterModes[0xc4 - 0xbc];
    int eRasterStateScissorMode;
};
struct ZPrePassDrawData {
    TriShape *pTriShape;
    const NiTransform *pTransform;
    BSGeometrySegmentData *pSegmentData;
    unsigned uiNumIndices;
    unsigned short CullMode;
    unsigned short DepthBiasMode;
};
struct AlphaTestZPrePassDrawData : ZPrePassDrawData {
    const Texture *pTexture;
    const NiAlphaProperty *pAlpha;
    NiColorA TexCoordTransform;
    unsigned ClampMode;
};
} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern ID3D11Buffer *BSGraphics_pZPrePassConstantBuffer;
extern ID3D11Buffer *BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern ID3D11RasterizerState *BSGraphics_RasterStateObject[2][3][9][2];
extern ID3D11SamplerState *DAT_14609d350[][80];
extern bool BSSubIndexTriShape_bDisableSegmentedTriShapes;
extern float DAT_142c5b73c, DAT_142e36090, DAT_142c57a78;

__forceinline void DrawSegments(BSGeometrySegmentData *segments, unsigned indexCount) {
    if (segments && !BSSubIndexTriShape_bDisableSegmentedTriShapes) {
        segments->BSGeometrySegmentData_UpdateDrawData();
        unsigned count =
            segments->bIgnoreSegments && segments->uiTotalNumPrimitives > 0 ? 1 : segments->uiNumDraws;
        for (unsigned i = 0; i < count; ++i) {
            unsigned first, triangles;
            if (segments->bIgnoreSegments) {
                first = 0;
                triangles = segments->uiTotalNumPrimitives;
            } else {
                const BSGeometrySegmentData::DrawData &segment = segments->pSegmentDrawData[i];
                first = segment.uiStartIndex;
                triangles = segment.uiNumPrimitives;
            }
            BSGraphics_pContext->DrawIndexed(triangles * 3, first, 0);
        }
    } else {
        BSGraphics_pContext->DrawIndexed(indexCount, 0, 0);
    }
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1bb00
void RenderAlphaTestZPrePass(const BSGraphics::RendererShadowState &rshadowState,
                             const BSGraphics::AlphaTestZPrePassDrawData &aZPreData,
                             unsigned long long &aVertexDesc, unsigned short &aCullmode,
                             unsigned short &aDepthBiasMode, ID3D11SamplerState **aCurSamplerState) {
    const NiTransform *transform = aZPreData.pTransform;
    const Texture *texture = aZPreData.pTexture;
    TriShape *geometry = aZPreData.pTriShape;
    const NiAlphaProperty *material = aZPreData.pAlpha;
    bool sso = (geometry->uiVertexDesc & 0x802000000000000ULL) != 0;
    VertexDescriptor uivertexdesc = (geometry->uiVertexDesc & 0xc030000f000fffULL) | 0x2000000000000ULL;
    const VertexDescriptor key = uivertexdesc;
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(BSGraphics_pZPrePassConstantBuffer, 0, 4, 0, &mappedData);
    *static_cast<MatrixRows *>(mappedData.pData) = matrix(*transform).transpose();
    float *pf = reinterpret_cast<float *>(mappedData.pData);
    pf[16] = aZPreData.TexCoordTransform.r;
    pf[17] = aZPreData.TexCoordTransform.g;
    pf[18] = aZPreData.TexCoordTransform.b;
    pf[19] = aZPreData.TexCoordTransform.a;
    BSGraphics_pContext->Unmap(BSGraphics_pZPrePassConstantBuffer, 0);
    BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mappedData);
    static_cast<float *>(mappedData.pData)[0] = material->m_ucAlphaTestRef * DAT_142c5b73c + DAT_142e36090;
    static_cast<float *>(mappedData.pData)[1] = sso ? 0.0f : DAT_142c57a78;
    BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
    BSGraphics_pContext->PSSetShaderResources(0, 1, &texture->pSRView);
    ID3D11SamplerState *sampler = DAT_14609d350[aZPreData.ClampMode][texture->uiMinLOD];
    if (*aCurSamplerState != sampler) {
        *aCurSamplerState = sampler;
        BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
    }
    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        RenderThread *thread = BSGraphics_pCurContext;
        ID3D11InputLayout *layout;
        unsigned bucket;
        LayoutCache::Entry *found = thread->layouts.find(uivertexdesc);
        bool present = found != 0;
        if (present)
            layout = found->layout;
        if (!present) {
            layout = BSGraphics_CreateInputLayout(uivertexdesc);
            ID3D11InputLayout *const &pinputlayout = static_cast<ID3D11InputLayout *>(layout);
            BSCRC32_GenerateCRC(bucket, uivertexdesc, 0);
            thread->layouts.insert(key, bucket, pinputlayout);
        }
        BSGraphics_pContext->IASetInputLayout(layout);
    }
    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode]
                                               [rshadowState.eRasterStateScissorMode]);
    }
    BSGraphics_WaitBufferUntilReady(geometry->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(geometry->pIB->pBuffer, 57, geometry->pIB->DataOffset);
    unsigned uioffset;
    unsigned uistride = unsigned((geometry->uiVertexDesc << 2) & 60);
    uioffset = geometry->pVB->DataOffset;
    BSGraphics_WaitBufferUntilReady(geometry->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &geometry->pVB->pBuffer, &uistride, &uioffset);
    DrawSegments(aZPreData.pSegmentData, aZPreData.uiNumIndices);
}
} // namespace BSGraphics
}   // namespace f4m_141d1bb00

// @f4 0x141d1bfe0
// BSGraphics::EnableBypassHeap   bsgraphicsrenderer.cpp:10850
namespace f4m_141d1bff0 {
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

uint8_t BSGraphics_EnableBypassHeap(uint8_t argument1)

{
  uint8_t value1;
  value1 = BSD3DResourceCreator_bCreateBypassHeap;
  BSD3DResourceCreator_bCreateBypassHeap = argument1;
  return value1;
}
}   // namespace f4m_141d1bff0
