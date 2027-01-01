#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x142890bd0
// BSShader::SetupMaterial   bsshader.cpp:386
namespace f4m_142890be0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890be0

// @f4 0x142890be0
// BSShader::RestoreMaterial   bsshader.cpp:396
namespace f4m_142890bf0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890bf0

// @f4 0x142890bf0
// BSShader::SetupMaterialSecondary   bsshader.cpp:406
namespace f4m_142890c00 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterialSecondary(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterialSecondary(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890c00

// @f4 0x142890c00
// BSShader::BSShader   bsshader.cpp:184
namespace f4m_142890c10 {
// src: PC_PDB_2019 0x142890c10
// BSShader::BSShader(const char*) (BSShader/BSShader.cpp): empty technique -> shader maps, and the shader registers
// itself for reloading under its FXP file name.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

// Scatter-table sentinels (0xdeadbeef), one per map instantiation
extern const unsigned int DAT_1438ca410;
extern const unsigned int DAT_1438ca414;
extern const unsigned int DAT_1438ca418;
extern const unsigned int DAT_1438ca41c;
extern const unsigned int DAT_1438ca420;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 08
};

// src: RTTI (BSReloadShaderI)
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* apStream) = 0;
};

namespace BSGraphics
{
    struct VertexShader;
    struct HullShader;
    struct DomainShader;
    struct PixelShader;
    struct ComputeShader;
}

namespace BSShaderTechniqueIDMap
{
    // src: PC_PDB_2019 (BSShaderTechniqueIDMap::MapType<T>, a BSTHashMap<unsigned int, T>; reduced)
    template <class T>
    struct MapType
    {
        explicit MapType(const unsigned int* apSentinel) :
            uiCapacity(0),
            uiFree(0),
            uiGood(0),
            pSentinel(apSentinel),
            pEntries(0)
        {
        }

        unsigned __int64 uiPad00;       // 00
        unsigned int uiPad08;           // 08
        unsigned int uiCapacity;        // 0C
        unsigned int uiFree;            // 10
        unsigned int uiGood;            // 14
        const unsigned int* pSentinel;  // 18
        void* pAllocatorPad;            // 20
        void* pEntries;                 // 28
    };
}

// src: PC_PDB_2019 (BSShaderManager, reduced)
class BSShaderManager
{
public:
    static void RegisterShaderLoader(const char* apName, BSReloadShaderI* apLoader) throw();
};

// src: PC_PDB_2019 (BSShader, reduced)
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apFXPFilename);
    virtual ~BSShader();
    virtual void ReloadShaders(void* apStream);

    int iShaderType;                                                                  // 18
    BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*> VertexShaderMap;       // 20
    BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*> HullShaderMap;           // 50
    BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*> DomainShaderMap;       // 80
    BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*> PixelShaderMap;         // B0
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;     // E0
    const char* pFXPFilename;                                                         // 110
};

BSShader::BSShader(const char* apFXPFilename) :
    VertexShaderMap(&DAT_1438ca410),
    HullShaderMap(&DAT_1438ca414),
    DomainShaderMap(&DAT_1438ca418),
    PixelShaderMap(&DAT_1438ca41c),
    ComputeShaderMap(&DAT_1438ca420),
    pFXPFilename(apFXPFilename)
{
    if (apFXPFilename)
    {
        BSShaderManager::RegisterShaderLoader(apFXPFilename, this);
    }
}
}   // namespace f4m_142890c10

// @f4 0x142890d00
// BSShader::~BSShader   bsshader.cpp:196
namespace f4m_142890d10 {
uint64_t BSShader_DeleteShaders(uint64_t);
uint64_t BSTScatterTableBase_dtor(uint64_t);
uint64_t BSTScatterTableBase_dtor_2(uint64_t);
uint64_t BSTScatterTableBase_dtor_3(uint64_t);
uint64_t BSTScatterTableBase_dtor_4(uint64_t);
uint64_t BSTScatterTableBase_dtor_5(uint64_t);
uint64_t BSShaderManager_UnregisterShaderLoader(uint64_t);

extern unsigned char DAT_14309a1c8[];
extern unsigned char DAT_14309a238[];
extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSShader_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309a1c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_14309a238);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
    if (value3 == 0) {
        const uint64_t callResult1 = BSShader_DeleteShaders(arg1);
        const uint64_t callResult2 = BSTScatterTableBase_dtor(arg1 + 0xe8);
        const uint64_t callResult3 = BSTScatterTableBase_dtor_2(arg1 + 0xb8);
        const uint64_t callResult4 = BSTScatterTableBase_dtor_3(arg1 + 0x88);
        const uint64_t callResult5 = BSTScatterTableBase_dtor_4(arg1 + 0x58);
        const uint64_t callResult6 = BSTScatterTableBase_dtor_5(arg1 + 0x28);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    }
    const uint64_t callResult1 = BSShaderManager_UnregisterShaderLoader(value3);
    const uint64_t callResult2 = BSShader_DeleteShaders(arg1);
    const uint64_t callResult3 = BSTScatterTableBase_dtor(arg1 + 0xe8);
    const uint64_t callResult4 = BSTScatterTableBase_dtor_2(arg1 + 0xb8);
    const uint64_t callResult5 = BSTScatterTableBase_dtor_3(arg1 + 0x88);
    const uint64_t callResult6 = BSTScatterTableBase_dtor_4(arg1 + 0x58);
    BSTScatterTableBase_dtor_5(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_142890d10

// @f4 0x142890d90
// BSShader::RecreateRendererData   bsshader.cpp:209
namespace f4m_142890da0 {
class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RecreateRendererData();
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RecreateRendererData()
{
}
}   // namespace f4m_142890da0

// @f4 0x142890da0
// BSShader::GetAlphaBlendMode   bsshader.cpp:218
namespace f4m_142890db0 {
class NiAlphaProperty {
public:
    enum AlphaFunction { One, Zero, SrcColor, InvSrcColor, DestColor, InvDestColor,
        SrcAlpha, InvSrcAlpha, DestAlpha, InvDestAlpha };
    unsigned char unk000[0x28];
    unsigned short m_uFlags;
    bool Blends() const { return (m_uFlags & 1) != 0; }
    unsigned short Source() const { return (m_uFlags >> 1) & 15; }
    unsigned short Destination() const { return (m_uFlags >> 5) & 15; }
};
class BSShaderProperty {
public:
    unsigned char unk000[0x28];
    float fAlpha;
};
namespace BSGraphics {
    enum AlphaBlendMode { BlendDisabled, BlendStandard, BlendAdditive, BlendMultiply, BlendPremultiplied };
}
class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890db0
BSGraphics::AlphaBlendMode BSShader::GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    using namespace BSGraphics;
    typedef NiAlphaProperty A;
    AlphaBlendMode mode = BlendDisabled;
    bool blending = false;
    bool hasFactors = false;
    if (apAlpha && apAlpha->Blends()) {
        blending = true;
        hasFactors = true;
    }
    if (apShaderProperty->fAlpha < 1.0f || blending) {
        if (hasFactors) {
            if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendStandard;
            else if ((apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::One) || (apAlpha->Source() == A::One && apAlpha->Destination() == A::One))
                mode = BlendAdditive;
            else if ((apAlpha->Source() == A::Zero && apAlpha->Destination() == A::SrcColor) || (apAlpha->Source() == A::DestColor && apAlpha->Destination() == A::Zero))
                mode = BlendMultiply;
            else if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvDestAlpha)
                mode = BlendAdditive;
            else if (apAlpha->Source() == A::One && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendPremultiplied;
        } else {
            mode = BlendStandard;
        }
    }
    return mode;
}

}   // namespace f4m_142890db0

// @f4 0x142890ea0
// BSShader::SetupGeometryAlphaBlending   bsshader.cpp:293
namespace f4m_142890eb0 {
class NiAlphaProperty;
class BSShaderProperty;

namespace BSGraphics {
    enum AlphaBlendMode : int;
    struct RendererShadowState {
        unsigned int uiDirty;
        unsigned char unk004[0xc4];
        AlphaBlendMode eAlphaBlendMode;
    };
    class Context {
    public:
        unsigned char unk000[0x1b70];
        RendererShadowState shadowState;
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty*, BSShaderProperty*);
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890eb0
void BSShader::SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    const BSGraphics::AlphaBlendMode mode = GetAlphaBlendMode(apAlpha, apShaderProperty);
    BSGraphics::RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (state.eAlphaBlendMode != mode) {
        state.uiDirty |= 0x10;
        state.eAlphaBlendMode = mode;
    }
}
}   // namespace f4m_142890eb0

// @f4 0x142890f00
// BSShader::SetupBoneMatrices   bsshader.cpp:316
namespace f4m_142890f10 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_142890f10
{
    explicit ScopedMemoryContext_142890f10(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_142890f10() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Buffers_142890f10
{
    char pad00[0x38];
    uint32_t count;             // 0x38
    char pad3c[0xa0 - 0x3c];
    void* first;                // 0xa0
    void* second;               // 0xa8
};

struct Owner_142890f10
{
    char pad00[0x140];
    Buffers_142890f10* buffers; // 0x140
};

void BSGraphics_Utility_CalculateBoneMatrices(Owner_142890f10* owner) throw();

void BSShader_SetupBoneMatrices(void* unused, Owner_142890f10* owner, void* dstFirst, void* dstSecond, uint32_t size)
{
    ScopedMemoryContext_142890f10 memoryContext(0x18);
    Buffers_142890f10* b = owner->buffers;
    if (b && b->count != 0)
    {
        BSGraphics_Utility_CalculateBoneMatrices(owner);
        void* second = b->second;
        if (dstFirst)
        {
            memcpy_s(dstFirst, size, b->first, size);
            memcpy_s(dstSecond, size, second, size);
        }
    }
}
}   // namespace f4m_142890f10

// @f4 0x1428911c0
// BSShader::InvalidateSkinInstance   bsshader.cpp:303
namespace f4m_1428911d0 {
extern void* DAT_146732e08;

void BSShader_InvalidateSkinInstance()
{
    DAT_146732e08 = 0;
}
}   // namespace f4m_1428911d0

// @f4 0x1428911e0
// BSShader::BuildCommandBuffer   bsshader.cpp:948
namespace f4m_1428911f0 {
namespace BSSkin {
class Instance {
public:
  char objectAndBones[0x28];
  struct BoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
  } BoneTransA;
};
} // namespace BSSkin
class BSMergeInstancedTriShape;
namespace BSGraphics {
class TriShape;
}
class BSGeometry {
public:
  // Virtual slot 63 receives the geometry as its first argument.
  struct Methods {
    void *baseMethods[63];
    BSMergeInstancedTriShape *(*IsBSMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char objectState[0x138];
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char shapeState[7];
};
class BSTriShape : public BSGeometry {
public:
  unsigned uiNumTriangles;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
class BSMergeInstancedTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
struct DrawBuffer {
  unsigned constantBytes;
  unsigned char valid, textureCount, shaderResourceCount, flags;
  unsigned boneBytes, rasterMode, instanceCount, startIndex;
  char graphicsState[0x24];
  unsigned indexCount;
  char commands[0x28];
  BSTriShape *dynamicShape;
  unsigned __int64 instances;
  unsigned stencilRef, worldOffset, previousWorldOffset;
};

struct ID3D11InputLayout;
struct ID3D11BlendState;
namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class VertexShader;
struct ImmutableConstantBuffer;
struct CommandBufferPlatform {
  ID3D11InputLayout *pIl;
  VertexBuffer *pVb;
  IndexBuffer *pIb;
  ImmutableConstantBuffer *pPSPerGeometryConstants;
  ID3D11BlendState *pBlend;
  unsigned uiStride;
};
struct CommandBufferTexture {
  void *pTexture;
  void *pSampler;
  unsigned uiSlot;
};
struct CommandBufferShaderResource {
  void *pResource;
  unsigned uiSlot;
};
enum AlphaBlendMode : int;
enum AlphaBlendWriteMode : int;
class Renderer {
public:
  void BuildDrawCommandBuffer(TriShape *, CommandBufferPlatform *, VertexShader *, AlphaBlendMode,
                              AlphaBlendWriteMode, const char *, unsigned, const char *, unsigned,
                              unsigned);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSShader {
public:
  struct BuildCommandBufferParam {
    BSTriShape *pGeometry;
    unsigned uiVertexConstantCount, uiPixelConstantCount, uiTextureCount, uiShaderResourceCount,
        uiLODMode;
    const char *pVertexConstants, *pPixelConstants;
    BSGraphics::CommandBufferTexture *pTextures;
    BSGraphics::CommandBufferShaderResource *pShaderResources;
    BSGraphics::VertexShader *pVertexShader;
    BSGraphics::AlphaBlendMode eAlphaBlendMode;
    BSGraphics::AlphaBlendWriteMode eWriteMode;
    unsigned eRasterMode, uiStencilRef, uiWorldOffset, uiPreviousWorldOffset, uiInstanceCount;
    unsigned uiFlags;
  };
  void *BuildCommandBuffer(BuildCommandBufferParam &);
};

// src: PC_PDB_2019 0x1428911f0
void *BSShader::BuildCommandBuffer(BuildCommandBufferParam &aParam) {
  unsigned boneTransformBytes =
      aParam.pGeometry->spSkinInstance ? aParam.pGeometry->spSkinInstance->BoneTransA.size * 48 : 0;
  unsigned vertexBytes = aParam.uiVertexConstantCount * 16;
  unsigned pixelBytes = aParam.uiPixelConstantCount * 16;
  unsigned headerBytes =
      unsigned(sizeof(DrawBuffer) + sizeof(BSGraphics::CommandBufferPlatform)) + vertexBytes;
  unsigned tableBytes =
      2u * boneTransformBytes +
      unsigned(sizeof(BSGraphics::CommandBufferTexture)) * aParam.uiTextureCount +
      unsigned(sizeof(BSGraphics::CommandBufferShaderResource)) * aParam.uiShaderResourceCount;
  size_t commandBytes = headerBytes + tableBytes;
  DrawBuffer *buffer = static_cast<DrawBuffer *>(
      MemoryManager::Instance().Allocate(static_cast<unsigned>(commandBytes), 0, false));
  char *constants = reinterpret_cast<char *>(buffer + 1) + 2 * boneTransformBytes;
  BSGraphics::CommandBufferTexture *textures =
      reinterpret_cast<BSGraphics::CommandBufferTexture *>(constants + vertexBytes);
  BSGraphics::CommandBufferShaderResource *shaderResources =
      reinterpret_cast<BSGraphics::CommandBufferShaderResource *>(textures + aParam.uiTextureCount);
  BSGraphics::CommandBufferPlatform *platform = reinterpret_cast<BSGraphics::CommandBufferPlatform *>(
      shaderResources + aParam.uiShaderResourceCount);
  BSTriShape *shape = aParam.pGeometry;
  BSMergeInstancedTriShape *merge = shape->methods->IsBSMergeInstancedTriShape(shape);
  buffer->dynamicShape = aParam.pGeometry->ucType == 4 ? aParam.pGeometry : 0;
  buffer->boneBytes = boneTransformBytes * 2;
  buffer->constantBytes = vertexBytes;
  buffer->textureCount = static_cast<unsigned char>(aParam.uiTextureCount);
  buffer->shaderResourceCount = static_cast<unsigned char>(aParam.uiShaderResourceCount);
  buffer->valid = 1;
  unsigned &rasterMode = buffer->rasterMode;
  rasterMode = aParam.eRasterMode;
  buffer->startIndex = 0;
  if (merge) {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5 ? merge->GetNumPrimitivesAtLodMode(aParam.uiLODMode) * 3
                                          : aParam.pGeometry->uiNumTriangles * 3;
  } else {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5
                ? static_cast<const BSMeshLODTriShape *>(shape)->GetNumPrimitivesAtLodMode(
                      aParam.uiLODMode) *
                      3
                : aParam.pGeometry->uiNumTriangles * 3;
  }
  buffer->instances = 0;
  buffer->stencilRef = aParam.uiStencilRef;
  buffer->worldOffset = aParam.uiWorldOffset;
  buffer->previousWorldOffset = aParam.uiPreviousWorldOffset;
  buffer->instanceCount = aParam.uiInstanceCount;
  buffer->flags = static_cast<unsigned char>(aParam.uiFlags);
  memcpy(constants, aParam.pVertexConstants, vertexBytes);
  memcpy(textures, aParam.pTextures, aParam.uiTextureCount * sizeof(BSGraphics::CommandBufferTexture));
  memcpy(shaderResources, aParam.pShaderResources,
         aParam.uiShaderResourceCount * sizeof(BSGraphics::CommandBufferShaderResource));
  BSGraphics_gRenderer.BuildDrawCommandBuffer(aParam.pGeometry->pRendererData, platform, aParam.pVertexShader,
                                       aParam.eAlphaBlendMode, aParam.eWriteMode,
                                       aParam.pVertexConstants, aParam.uiVertexConstantCount * 16,
                                       aParam.pPixelConstants, pixelBytes, buffer->boneBytes);
  return buffer;
}
}   // namespace f4m_1428911f0

// @f4 0x142891420
// BSShader::ReloadShaders   bsshader.cpp:799
namespace f4m_142891430 {
void BSShader_DeleteShaders();

void BSShader_ReloadShaders(void)
{
    BSShader_DeleteShaders();
    return;
}
}   // namespace f4m_142891430

// @f4 0x142891430
// BSShader::ReloadShaders   bsshader.cpp:805
namespace f4m_142891440 {
// src: PC_PDB_2019 0x142891440
class BSIStream;

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) override;
    void Load(BSIStream* apStream);
};

// src: PC_PDB_2019 0x142891440
void BSShader::ReloadShaders(BSIStream* apStream)
{
    Load(apStream);
}
}   // namespace f4m_142891440

// @f4 0x142891440
// BSShader::Load   bsshader.cpp:732
namespace f4m_142891450 {
struct KeyedObject
{
    uint32_t id;
};

// Entry that keys on the object's own id.
struct ObjectEntry
{
    KeyedObject* value;
    ObjectEntry* next;
};

// Entry that stores the id next to the object.
struct IdEntry
{
    uint32_t key;
    KeyedObject* value;
    IdEntry* next;
};

template <class E>
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    E* sentinel;
    uint64_t pad18;
    E* entries;
    uint64_t pad28;
};

struct LoadStream
{
    uint64_t pad00;
    uint64_t input;
    bool hasData;
};

struct ObjectMaps
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScatterTable<ObjectEntry> mapA;
    ScatterTable<IdEntry> mapB;
    ScatterTable<IdEntry> mapC;
    ScatterTable<ObjectEntry> mapD;
    ScatterTable<ObjectEntry> mapE;

    void BSShader_Load(LoadStream* stream);
};

extern uint8_t BSGraphics_gRenderer;
extern void BSIOStreamTraits_Read(uint64_t* input, uint32_t* out, uint32_t size);
extern KeyedObject* BSGraphics_Renderer_CreateVertexShaderFromStream(void* registry, LoadStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateHullShaderFromStream(void* registry, LoadStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateDomainShaderFromStream(void* registry, LoadStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreatePixelShaderFromStream(void* registry, LoadStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateComputeShaderFromStream(void* registry, LoadStream* stream);
extern void BSTScatterTableBase_Rehash(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_2(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_3(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_4(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_5(ScatterTable<ObjectEntry>* table);

template <class E>
static inline E* FindFree(ScatterTable<E>* t, E* entries)
{
    E* freeEntry = 0;
    uint32_t freeCount = t->freeCount;
    if (freeCount) {
        do {
            t->freeCursor = (t->freeCursor - 1) & (t->capacity - 1);
            E* c = &entries[t->freeCursor];
            if (!c->next)
                freeEntry = c;
        } while (!freeEntry);
        t->freeCount = freeCount - 1;
    }
    return freeEntry;
}

// Reads five id-keyed object lists from a save stream into the five lookup maps.
void ObjectMaps::BSShader_Load(LoadStream* stream)
{
    uint32_t countA = 0;
    uint32_t countB = 0;
    uint32_t countC = 0;
    uint32_t countD = 0;
    uint32_t countE = 0;
    uint32_t key;
    if (stream->hasData) {
        BSIOStreamTraits_Read(&stream->input, &countA, 4);
        BSIOStreamTraits_Read(&stream->input, &countB, 4);
        BSIOStreamTraits_Read(&stream->input, &countC, 4);
        BSIOStreamTraits_Read(&stream->input, &countD, 4);
        BSIOStreamTraits_Read(&stream->input, &countE, 4);
        for (uint32_t i = 0; i < countA; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapA;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextA;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash(t);
                }
            }
        nextA:;
        }
        for (uint32_t i = 0; i < countB; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateHullShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapB;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextB;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_2(t);
                }
            }
        nextB:;
        }
        for (uint32_t i = 0; i < countC; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateDomainShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapC;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextC;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_3(t);
                }
            }
        nextC:;
        }
        for (uint32_t i = 0; i < countD; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapD;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextD;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_4(t);
                }
            }
        nextD:;
        }
        for (uint32_t i = 0; i < countE; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateComputeShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapE;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextE;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_5(t);
                }
            }
        nextE:;
        }
    }
}
}   // namespace f4m_142891450

// @f4 0x142891be0
// BSShader::DeleteShaders   bsshader.cpp:789
namespace f4m_142891bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c;
    int m30;
    int m34;
    uint8_t pad38[0x10];
    Object2* m48;
    uint8_t pad50[0xc];
    int m5c;
    int m60;
    int m64;
    uint8_t pad68[0x10];
    Object3* m78;
    uint8_t pad80[0xc];
    int m8c;
    int m90;
    int m94;
    uint8_t pad98[0x10];
    Object4* ma8;
    uint8_t padb0[0xc];
    int mbc;
    int mc0;
    int mc4;
    uint8_t padc8[0x10];
    Object5* md8;
    uint8_t pade0[0xc];
    int mec;
    int mf0;
    int mf4;
    uint8_t padf8[0x10];
    Object6* m108;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
    void* m8;
};

extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_2(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_3(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_4(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_5(void*, void*);

void BSShader_DeleteShaders(Object* apArg1)
{
    Object2* value2 = apArg1->m48;
    int value3 = 0;
    if (value2 != 0)
    {
        int value4 = apArg1->m2c;
        if (value4 != 0)
        {
            do
            {
                value4--;
                if (value2->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader(&BSGraphics_gRenderer, value2->m0);
                    (&value2->m8)[0] = 0;
                }
                value2 = (Object2*)((uint8_t*)value2 + 0x10);
            } while (value4 != 0);
        }
    }
    else
    {
        (&apArg1->m2c)[0] = value3;
    }
    int value5 = apArg1->m2c;
    (&apArg1->m30)[0] = value5;
    (&apArg1->m34)[0] = value5;
    if (apArg1->m78 != 0)
    {
        int value7 = apArg1->m5c;
        if (value7 != 0)
        {
            Object3* value6 = (Object3*)((uint8_t*)apArg1->m78 + 0x10);
            do
            {
                value7--;
                if (((void**)value6)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_2(&BSGraphics_gRenderer, ((void**)value6)[-1]);
                    ((void**)value6)[0] = 0;
                }
                value6 = (Object3*)((uint8_t*)value6 + 0x18);
            } while (value7 != 0);
        }
    }
    else
    {
        (&apArg1->m5c)[0] = value3;
    }
    int value8 = apArg1->m5c;
    (&apArg1->m60)[0] = value8;
    (&apArg1->m64)[0] = value8;
    if (apArg1->ma8 != 0)
    {
        int value10 = apArg1->m8c;
        if (value10 != 0)
        {
            Object4* value9 = (Object4*)((uint8_t*)apArg1->ma8 + 0x10);
            do
            {
                value10--;
                if (((void**)value9)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_3(&BSGraphics_gRenderer, ((void**)value9)[-1]);
                    ((void**)value9)[0] = 0;
                }
                value9 = (Object4*)((uint8_t*)value9 + 0x18);
            } while (value10 != 0);
        }
    }
    else
    {
        (&apArg1->m8c)[0] = value3;
    }
    int value11 = apArg1->m8c;
    (&apArg1->m90)[0] = value11;
    (&apArg1->m94)[0] = value11;
    if (apArg1->md8 != 0)
    {
        int value13 = apArg1->mbc;
        if (value13 != 0)
        {
            Object5* value12 = apArg1->md8;
            do
            {
                value13--;
                if (value12->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader_4(&BSGraphics_gRenderer, value12->m0);
                    (&value12->m8)[0] = 0;
                }
                value12 = (Object5*)((uint8_t*)value12 + 0x10);
            } while (value13 != 0);
        }
    }
    else
    {
        (&apArg1->mbc)[0] = value3;
    }
    int value14 = apArg1->mbc;
    (&apArg1->mc0)[0] = value14;
    (&apArg1->mc4)[0] = value14;
    if (apArg1->m108 != 0)
    {
        int value16 = apArg1->mec;
        if (value16 != 0)
        {
            Object6* value15 = apArg1->m108;
            do
            {
                value16--;
                if (value15->m8 != 0)
                {
                    BSGraphics_Renderer_DestroyShader_5(&BSGraphics_gRenderer, value15->m0);
                    (&value15->m8)[0] = 0;
                }
                value15 = (Object6*)((uint8_t*)value15 + 0x10);
            } while (value16 != 0);
        }
    }
    else
    {
        (&apArg1->mec)[0] = value3;
    }
    int value17 = apArg1->mec;
    (&apArg1->mf0)[0] = value17;
    (&apArg1->mf4)[0] = value17;
}
}   // namespace f4m_142891bf0

// @f4 0x142891da0
// BSShader::BeginTechnique   bsshader.cpp:811
namespace f4m_142891db0 {
extern unsigned char BSGraphics_gRenderer[];
extern unsigned char BSShader_pCurrentVertexShader[];
extern unsigned char BSShader_pCurrentHullShader[];
extern unsigned char BSShader_pCurrentDomainShader[];
extern unsigned char BSShader_pCurrentPixelShader[];
unsigned char BSGraphics_Renderer_SetShaders(__int64, __int64, __int64, __int64, __int64);

unsigned char BSShader_BeginTechnique(__int64 a0, int a1, int a2, int a3, int a4)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    unsigned char v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    unsigned char v1040;
    __int64 v1041;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    unsigned char v1051;
    unsigned char v1060;
    unsigned char v1062;
    __int64 t11;
    __int64 t12;
    __int64 t20;
    __int64 t21;
    uint64_t hsFound;
    uint64_t dsFound;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (unsigned int)((unsigned int)(a3));
    v1009 = (unsigned int)((unsigned int)(v1006));
    hsFound = v1006;
    dsFound = v1006;
    if (v1005 != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1007) + 44));
        v1011 = (unsigned int)((unsigned int)(a1));
        v1012 = (unsigned int)(v1010 - (unsigned int)1);
        v1013 = (__int64)(v1012 & v1011);
        v1014 = (__int64)(v1013 << (unsigned char)4);
        v1015 = (__int64)(v1014 + v1005);
        if (v1015 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1015) + 8) != v1009) {
                L142891df3:;
                v1016 = (__int64)(*(__int64*)((char*)(v1015)));
                if ((int)*(int*)((char*)(v1016)) != (int)((unsigned int)(a1))) {
                    v1015 = (__int64)(*(__int64*)((char*)(v1015) + 8));
                    if (v1015 == (__int64)0) goto L142891e0e;
                    if (v1015 != (__int64)*(__int64*)((char*)(v1007) + 56)) goto L142891df3;
                    goto L142891e0e;
                }
                v1009 = (__int64)(v1015);
            }
        }
    }
    L142891e0e:;
    v1017 = (unsigned char)(v1009 != (__int64)0);
    if (v1017 != (unsigned char)0) {
        v1018 = (__int64)(*(__int64*)((char*)(v1009)));
        *(__int64*)BSShader_pCurrentVertexShader = (__int64)(v1018);
    } else {
        v1018 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentVertexShader));
    }
    if ((unsigned int)(a2) != (unsigned int)0) {
        v1019 = (__int64)(*(__int64*)((char*)(v1007) + 120));
        if (v1019 != (__int64)0) {
            v1020 = (unsigned int)(*(int*)((char*)(v1007) + 92));
            v1021 = (unsigned int)((unsigned int)(a2));
            v1022 = (unsigned int)(v1020 - (unsigned int)1);
            v1023 = (__int64)(v1022 & v1021);
            t11 = (__int64)(v1023 << (int)1);
            v1024 = (__int64)(v1023 + t11);
            t12 = (__int64)(v1024 << (int)3);
            v1009 = (__int64)(v1019 + t12);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891e60:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(a2))) {
                        hsFound = v1009;
                        goto L142891f1c;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 104)) goto L142891e60;
                    }
                }
            }
        }
    }
    L142891e78:;
    v1025 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentHullShader));
    L142891e7f:;
    if ((unsigned int)(v1008) != (unsigned int)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007) + 168));
        if (v1026 != (__int64)0) {
            v1027 = (unsigned int)(*(int*)((char*)(v1007) + 140));
            v1028 = (unsigned int)(v1027 - (unsigned int)1);
            v1029 = (__int64)(v1028 & v1008);
            t20 = (__int64)(v1029 << (int)1);
            v1030 = (__int64)(v1029 + t20);
            t21 = (__int64)(v1030 << (int)3);
            v1009 = (__int64)(v1026 + t21);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891eb0:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(v1008))) {
                        dsFound = v1009;
                        goto L142891f35;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 152)) goto L142891eb0;
                    }
                }
            }
        }
    }
    L142891eca:;
    v1031 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentDomainShader));
    L142891ed1:;
    v1032 = (__int64)(*(__int64*)((char*)(v1007) + 216));
    if (v1032 == (__int64)0) goto L142891f4a;
    v1034 = (unsigned int)(*(int*)((char*)(v1007) + 188));
    v1035 = (unsigned int)((int)(a4));
    v1036 = (unsigned int)(v1034 - (unsigned int)1);
    v1037 = (__int64)(v1036 & v1035);
    v1038 = (__int64)(v1037 << (unsigned char)4);
    v1009 = (__int64)(v1038 + v1032);
    if (v1009 == (__int64)0) goto L142891f4a;
    if ((__int64)*(__int64*)((char*)(v1009) + 8) == v1006) goto L142891f4a;
    do {
        v1039 = (__int64)(*(__int64*)((char*)(v1009)));
        if ((int)*(int*)((char*)(v1039)) == (int)((unsigned int)(v1035))) goto L142891f47;
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        if (v1009 == (__int64)0) goto L142891f4a;
    } while (v1009 != (__int64)*(__int64*)((char*)(v1007) + 200));
    goto L142891f4a;
    L142891f1c:;
    if ((uint64_t)hsFound > (uint64_t)0) {
        goto L142891f1b;
    }
    goto L142891e78;
    L142891f1b:;
    v1025 = (__int64)(*(__int64*)((char*)(hsFound) + 8));
    *(__int64*)BSShader_pCurrentHullShader = (__int64)(v1025);
    goto L142891e7f;
    L142891f35:;
    if ((uint64_t)dsFound > (uint64_t)0) {
        goto L142891f34;
    }
    goto L142891eca;
    L142891f34:;
    v1031 = (__int64)(*(__int64*)((char*)(dsFound) + 8));
    *(__int64*)BSShader_pCurrentDomainShader = (__int64)(v1031);
    goto L142891ed1;
    L142891f47:;
    v1006 = (__int64)(v1009);
    L142891f4a:;
    v1040 = (unsigned char)(v1006 != (__int64)0);
    if (v1040 != (unsigned char)0) {
        v1041 = (__int64)(*(__int64*)((char*)(v1006)));
        *(__int64*)BSShader_pCurrentPixelShader = (__int64)(v1041);
    } else {
        v1041 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentPixelShader));
    }
    if (v1017 != (unsigned char)0) {
        if (v1040 != (unsigned char)0) {
            v1044 = (__int64)((__int64)BSGraphics_gRenderer);
            v1045 = (__int64)(v1025);
            v1046 = (__int64)(v1018);
            v1051 = (unsigned char)BSGraphics_Renderer_SetShaders((__int64)(v1044), (__int64)(v1046), (__int64)(v1045), (__int64)(v1031), (__int64)(v1041));
            v1060 = (unsigned char)((unsigned char)1);
            return (unsigned char)(v1060);
        }
    }
    v1062 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1062);
}
}   // namespace f4m_142891db0

// @f4 0x142891fa0
// BSShader::BeginTechniqueCS   bsshader.cpp:913
namespace f4m_142891fb0 {
struct HashEntry_142891fb0 {
    uint32_t* key;                  
    HashEntry_142891fb0* next;      
};

struct HashTable_142891fb0 {
    uint8_t unk000[0xec];
    uint32_t bucketCount;           
    uint8_t unk0f0[0x08];
    HashEntry_142891fb0* end;       
    uint8_t unk100[0x08];
    HashEntry_142891fb0* buckets;   
};

extern uint32_t* BSShader_pCurrentComputeShader;

bool BSShader_BeginTechniqueCS(HashTable_142891fb0* table, uint32_t key)
{
    HashEntry_142891fb0* found = 0;
    if (table->buckets != 0) {
        HashEntry_142891fb0* entry = &table->buckets[(table->bucketCount - 1) & key];
        if (entry != 0 && entry->next != 0) {
            do {
                if (*entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSShader_pCurrentComputeShader = found->key;
    return ok;
}
}   // namespace f4m_142891fb0

// @f4 0x142892010
// BSShader::EndTechnique   bsshader.cpp:938
namespace f4m_142892020 {
extern void* BSShader_pCurrentVertexShader;
extern void* BSShader_pCurrentHullShader;
extern void* BSShader_pCurrentDomainShader;
extern void* BSShader_pCurrentPixelShader;
extern void* BSShader_pCurrentComputeShader;

int BSShader_EndTechnique()
{
    BSShader_pCurrentVertexShader = 0;
    BSShader_pCurrentHullShader = 0;
    BSShader_pCurrentDomainShader = 0;
    BSShader_pCurrentPixelShader = 0;
    BSShader_pCurrentComputeShader = 0;
    return 0;
}
}   // namespace f4m_142892020

// @f4 0x142892040
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::ComputeShader *> > >::ClearEach<BSContainer::HashMapDeleter<unsigned   bsthashmap.h:304
namespace f4m_142892050 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable(void*);

void BSTHashMapBase_ClearEach(Object* apArg1)
{
    BSTScatterTableBase_KillTable(&apArg1->m8);
}
}   // namespace f4m_142892050

// @f4 0x142892050
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGraphics::DomainShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::DomainShader *> > >::ClearEach<BSContainer::HashMapDeleter<unsigned i   bsthashmap.h:304
namespace f4m_142892060 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_2(void*);

void BSTHashMapBase_ClearEach_2(Object* apArg1)
{
    BSTScatterTableBase_KillTable_2(&apArg1->m8);
}
}   // namespace f4m_142892060

// @f4 0x142892060
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGraphics::HullShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::HullShader *> > >::ClearEach<BSContainer::HashMapDeleter<unsigned int,B   bsthashmap.h:304
namespace f4m_142892070 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_3(void*);

void BSTHashMapBase_ClearEach_3(Object* apArg1)
{
    BSTScatterTableBase_KillTable_3(&apArg1->m8);
}
}   // namespace f4m_142892070

// @f4 0x142892070
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGraphics::PixelShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::PixelShader *> > >::ClearEach<BSContainer::HashMapDeleter<unsigned int   bsthashmap.h:304
namespace f4m_142892080 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_4(void*);

void BSTHashMapBase_ClearEach_4(Object* apArg1)
{
    BSTScatterTableBase_KillTable_4(&apArg1->m8);
}
}   // namespace f4m_142892080

// @f4 0x142892080
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGraphics::VertexShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::VertexShader *> > >::ClearEach<BSContainer::HashMapDeleter<unsigned i   bsthashmap.h:304
namespace f4m_142892090 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_5(void*);

void BSTHashMapBase_ClearEach_5(Object* apArg1)
{
    BSTScatterTableBase_KillTable_5(&apArg1->m8);
}
}   // namespace f4m_142892090

// @f4 0x142892090
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int,BSGraphics::ComputeShader *> >   bstscattertable.h:1234
namespace f4m_1428920a0 {
void BSTScatterTableBase_KillTable();

void BSTScatterTableBase_ClearEachImpl(void)
{
    BSTScatterTableBase_KillTable();
    return;
}
}   // namespace f4m_1428920a0

// @f4 0x1428920a0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int,BSGraphics::DomainShader *> >   bstscattertable.h:1234
namespace f4m_1428920b0 {
// src: PC_PDB_2019 0x1428920b0
namespace BSGraphics {
    class DomainShader;
}

namespace BSContainer {
    template <class Key, class Value>
    class HashMapDeleter;
}

namespace BSShaderTechniqueIDMap {
    template <class Key, class Value>
    struct Traits;
}

template <class Traits>
class BSTScatterTableBase
{
protected:
    template <class Functor>
    void ClearEachImpl(Functor& aFunctor, bool abFreeMemory);

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x1428920b0
template <>
template <>
void BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::DomainShader*> >::
    ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*> >(
        BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*>& aFunctor, bool abFreeMemory)
{
    KillTable(aFunctor, abFreeMemory);
}
}   // namespace f4m_1428920b0

// @f4 0x1428920b0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int,BSGraphics::HullShader *> >   bstscattertable.h:1234
namespace f4m_1428920c0 {
void BSTScatterTableBase_KillTable_3();

void BSTScatterTableBase_ClearEachImpl_2(void)
{
    BSTScatterTableBase_KillTable_3();
    return;
}
}   // namespace f4m_1428920c0

// @f4 0x1428920c0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int,BSGraphics::PixelShader *> >   bstscattertable.h:1234
namespace f4m_1428920d0 {
void BSTScatterTableBase_KillTable_4();

void BSTScatterTableBase_ClearEachImpl_3(void)
{
    BSTScatterTableBase_KillTable_4();
    return;
}
}   // namespace f4m_1428920d0

// @f4 0x1428920d0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::ClearEachImpl<BSContainer::HashMapDeleter<unsigned int,BSGraphics::VertexShader *> >   bstscattertable.h:1234
namespace f4m_1428920e0 {
void BSTScatterTableBase_KillTable_5();

void BSTScatterTableBase_ClearEachImpl_4(void)
{
    BSTScatterTableBase_KillTable_5();
    return;
}
}   // namespace f4m_1428920e0

// @f4 0x1428920e0
// BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::ComputeShader *> > >   bsthashmaputils.h:49
namespace f4m_1428920f0 {
void BSTScatterTableBase_KillTable(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      BSTScatterTableBase_KillTable((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_1428920f0

// @f4 0x142892100
// BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int,BSGraphics::DomainShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::DomainShader *> > >   bsthashmaputils.h:49
namespace f4m_142892110 {
void BSTScatterTableBase_KillTable_2(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_2(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      BSTScatterTableBase_KillTable_2((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892110

// @f4 0x142892120
// BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int,BSGraphics::HullShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::HullShader *> > >   bsthashmaputils.h:49
namespace f4m_142892130 {
void BSTScatterTableBase_KillTable_3(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_3(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      BSTScatterTableBase_KillTable_3((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892130

// @f4 0x142892140
// BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int,BSGraphics::PixelShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::PixelShader *> > >   bsthashmaputils.h:49
namespace f4m_142892150 {
void BSTScatterTableBase_KillTable_4(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_4(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      BSTScatterTableBase_KillTable_4((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892150

// @f4 0x142892160
// BSContainer::ClearHashMap<BSTHashMapTraits<unsigned int,BSGraphics::VertexShader *,BSShaderTechniqueIDMap::MapPolicy<unsigned int,BSGraphics::VertexShader *> > >   bsthashmaputils.h:49
namespace f4m_142892170 {
void BSTScatterTableBase_KillTable_5(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_5(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      BSTScatterTableBase_KillTable_5((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892170

// @f4 0x142892180
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::GetAt<BSGraphics::ComputeShader *>   bstscattertable.h:342
namespace f4m_142892190 {
struct HashEntry_142892190 {
    uint32_t* key;                      
    HashEntry_142892190* next;          
};

struct HashTable_142892190 {
    uint32_t unk00;                     
    uint32_t bucketCount;               
    uint32_t unk08;                     
    uint32_t unk0c;                     
    HashEntry_142892190* end;           
};

bool BSTScatterTableKernel_GetAt(HashTable_142892190* table, HashEntry_142892190* buckets, uint32_t hash, uint32_t* key, uint32_t** out)
{
    HashEntry_142892190* found = 0;
    if (buckets != 0) {
        HashEntry_142892190* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (*entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->key;
    return ok;
}
}   // namespace f4m_142892190

// @f4 0x1428921e0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::GetAt<BSGraphics::DomainShader *>   bstscattertable.h:342
namespace f4m_1428921f0 {
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = nullptr;
        if (buckets) {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_2(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_2(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    const bool found = entry != nullptr;
    if (found) {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_1428921f0

// @f4 0x142892250
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::GetAt<BSGraphics::HullShader *>   bstscattertable.h:342
namespace f4m_142892260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_142892260

// @f4 0x1428922c0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::KillTable<void __cdecl(unsigned int const &,BSGraphics::ComputeShader * const &)>   bstscattertable.h:962
namespace f4m_1428922d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428922d0 {
	uint32_t* key;              // 00
	HashEntry_1428922d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428922d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428922d0* buckets; // 20
};

typedef void (*EntryCallback_1428922d0)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_6(HashTable_1428922d0* table, EntryCallback_1428922d0 callback, bool freeBuckets)
{
	HashEntry_1428922d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428922d0

// @f4 0x142892380
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::KillTable<void __cdecl(unsigned int const &,BSGraphics::DomainShader * const &)>   bstscattertable.h:962
namespace f4m_142892390 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_7(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_142892390

// @f4 0x142892440
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::KillTable<void __cdecl(unsigned int const &,BSGraphics::HullShader * const &)>   bstscattertable.h:962
namespace f4m_142892450 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_8(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_142892450

// @f4 0x142892500
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::KillTable<void __cdecl(unsigned int const &,BSGraphics::PixelShader * const &)>   bstscattertable.h:962
namespace f4m_142892510 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_142892510 {
	uint32_t* key;              // 00
	HashEntry_142892510* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_142892510 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892510* buckets; // 20
};

typedef void (*EntryCallback_142892510)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_9(HashTable_142892510* table, EntryCallback_142892510 callback, bool freeBuckets)
{
	HashEntry_142892510* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892510

// @f4 0x1428925c0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::KillTable<void __cdecl(unsigned int const &,BSGraphics::VertexShader * const &)>   bstscattertable.h:962
namespace f4m_1428925d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428925d0 {
	uint32_t* key;              // 00
	HashEntry_1428925d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428925d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428925d0* buckets; // 20
};

typedef void (*EntryCallback_1428925d0)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_10(HashTable_1428925d0* table, EntryCallback_1428925d0 callback, bool freeBuckets)
{
	HashEntry_1428925d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428925d0

// @f4 0x142892680
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::KillTable<BSContainer::HashMapDeleter<unsigned int,BSGraphics::ComputeShader *> >   bstscattertable.h:962
namespace f4m_142892690 {
struct ResourceKey;
struct KeyPool;
extern KeyPool BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyShader_5(KeyPool* pool, ResourceKey* key);

struct ResourceEntry
{
    ResourceKey* key;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            BSGraphics_Renderer_DestroyShader_5(&BSGraphics_gRenderer, key);
            occupancy = 0;
        }
    }
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_KillTable(ResourceTable* table, void* allocatorContext, bool releaseStorage)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        if (releaseStorage)
        {
            ResourceEntry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->available = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_142892690

// @f4 0x142892740
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::KillTable<BSContainer::HashMapDeleter<unsigned int,BSGraphics::DomainShader *> >   bstscattertable.h:962
namespace f4m_142892750 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_142892750 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_142892750* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_142892750 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892750* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_3(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_2(HashTable_142892750* table, void* unused, bool freeBuckets)
{
	HashEntry_142892750* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_3(&BSGraphics_gRenderer, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892750

// @f4 0x142892800
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::KillTable<BSContainer::HashMapDeleter<unsigned int,BSGraphics::HullShader *> >   bstscattertable.h:962
namespace f4m_142892810 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_142892810 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_142892810* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_142892810 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892810* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_2(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_3(HashTable_142892810* table, void* unused, bool freeBuckets)
{
	HashEntry_142892810* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_2(&BSGraphics_gRenderer, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892810

// @f4 0x1428928c0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::KillTable<BSContainer::HashMapDeleter<unsigned int,BSGraphics::PixelShader *> >   bstscattertable.h:962
namespace f4m_1428928d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428928d0 {
	void* key;                  // 00
	HashEntry_1428928d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428928d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428928d0* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_4(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_4(HashTable_1428928d0* table, void* unused, bool freeBuckets)
{
	HashEntry_1428928d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader_4(&BSGraphics_gRenderer, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428928d0

// @f4 0x142892980
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::KillTable<BSContainer::HashMapDeleter<unsigned int,BSGraphics::VertexShader *> >   bstscattertable.h:962
namespace f4m_142892990 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_142892990 {
	void* key;                  // 00
	HashEntry_142892990* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_142892990 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892990* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_5(HashTable_142892990* table, void* unused, bool freeBuckets)
{
	HashEntry_142892990* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				BSGraphics_Renderer_DestroyShader(&BSGraphics_gRenderer, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892990

// @f4 0x142892a40
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::SetAt<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >   bstscattertable.h:438
namespace f4m_142892a50 {
struct KeyObj_142892a50 {
    uint32_t key;
};

struct ScatterEntry_142892a50 {
    KeyObj_142892a50* value;
    ScatterEntry_142892a50* next;

    void Set(KeyObj_142892a50* const& newValue, ScatterEntry_142892a50* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142892a50;
extern ScatterEntry_142892a50* BSTScatterTableKernel_GetNewEntry(ScatterTable_142892a50* table, ScatterEntry_142892a50* entries);

struct ScatterTable_142892a50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892a50* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142892a50* entries, uint32_t hash, const uint32_t* key, KeyObj_142892a50* const* value);
};

bool ScatterTable_142892a50::InsertEntry(ScatterEntry_142892a50* entries, uint32_t hash, const uint32_t* key, KeyObj_142892a50* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892a50* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892a50* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142892a50* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892a50* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892a50), entry, sizeof(ScatterEntry_142892a50));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892a50

// @f4 0x142892bb0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::SetAt<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::   bstscattertable.h:438
namespace f4m_142892bc0 {
struct ScatterEntry_142892bc0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_142892bc0* next;
};

struct ScatterTable_142892bc0;
extern ScatterEntry_142892bc0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_142892bc0* table, ScatterEntry_142892bc0* entries);

struct ScatterTable_142892bc0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892bc0* sentinel;

    static void SetEntry(ScatterEntry_142892bc0* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_142892bc0* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_142892bc0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_142892bc0::InsertEntry(ScatterEntry_142892bc0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892bc0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892bc0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142892bc0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892bc0* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_142892bc0* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892bc0), entry, sizeof(ScatterEntry_142892bc0));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892bc0

// @f4 0x142892d20
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::SetAt<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::NoOp   bstscattertable.h:438
namespace f4m_142892d30 {
struct ScatterEntry_142892d30 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_142892d30* next;
};

struct ScatterTable_142892d30;
extern ScatterEntry_142892d30* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_142892d30* table, ScatterEntry_142892d30* entries);

struct ScatterTable_142892d30 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892d30* sentinel;

    static void SetEntry(ScatterEntry_142892d30* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_142892d30* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_142892d30* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_142892d30::InsertEntry(ScatterEntry_142892d30* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892d30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892d30* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142892d30* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892d30* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_142892d30* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892d30), entry, sizeof(ScatterEntry_142892d30));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892d30

// @f4 0x142892e90
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::SetAt<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::No   bstscattertable.h:438
namespace f4m_142892ea0 {
struct KeyObj_142892ea0 {
    uint32_t key;
};

struct ScatterEntry_142892ea0 {
    KeyObj_142892ea0* value;
    ScatterEntry_142892ea0* next;

    void Set(KeyObj_142892ea0* const& newValue, ScatterEntry_142892ea0* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142892ea0;
extern ScatterEntry_142892ea0* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_142892ea0* table, ScatterEntry_142892ea0* entries);

struct ScatterTable_142892ea0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892ea0* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142892ea0* entries, uint32_t hash, const uint32_t* key, KeyObj_142892ea0* const* value);
};

bool ScatterTable_142892ea0::InsertEntry(ScatterEntry_142892ea0* entries, uint32_t hash, const uint32_t* key, KeyObj_142892ea0* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892ea0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892ea0* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142892ea0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892ea0* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892ea0), entry, sizeof(ScatterEntry_142892ea0));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892ea0

// @f4 0x142893000
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::SetAt<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::   bstscattertable.h:438
namespace f4m_142893010 {
struct KeyObj_142893010 {
    uint32_t key;
};

struct ScatterEntry_142893010 {
    KeyObj_142893010* value;
    ScatterEntry_142893010* next;

    void Set(KeyObj_142893010* const& newValue, ScatterEntry_142893010* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142893010;
extern ScatterEntry_142893010* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_142893010* table, ScatterEntry_142893010* entries);

struct ScatterTable_142893010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142893010* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142893010* entries, uint32_t hash, const uint32_t* key, KeyObj_142893010* const* value);
};

bool ScatterTable_142893010::InsertEntry(ScatterEntry_142893010* entries, uint32_t hash, const uint32_t* key, KeyObj_142893010* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142893010* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142893010* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142893010* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    ScatterEntry_142893010* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142893010), entry, sizeof(ScatterEntry_142893010));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142893010

// @f4 0x142893170
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::SetAtImpl<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *>   bstscattertable.h:1058
namespace f4m_142893180 {
// Reasoned: a hash table that grows until an insert succeeds.
struct FUN_142893180_Table
{
    bool BSTScatterTableKernel_SetAt(void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_5();                                                                         // grows
    void BSTScatterTableBase_SetAtImpl(const uint32_t* key, void* value, void* extra);

    uint8_t unk00[0x20];
    void*   entries; // 0x20
};

void FUN_142893180_Table::BSTScatterTableBase_SetAtImpl(const uint32_t* key, void* value, void* extra)
{
    uint32_t hash = *key;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_5();
}
}   // namespace f4m_142893180

// @f4 0x142893200
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::SetAtImpl<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >   bstscattertable.h:1058
namespace f4m_142893210 {
struct Table_142893210
{
    uint8_t pad[0x20];
    void* data;
};

bool BSTScatterTableKernel_SetAt_2(Table_142893210* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_3(Table_142893210* table);

bool BSTScatterTableBase_SetAtImpl_2(Table_142893210* table, uint32_t* key, void* a, void* b)
{
    uint32_t hash = *key;
    bool inserted = BSTScatterTableKernel_SetAt_2(table, table->data, hash, key, a, b);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_3(table);
        inserted = BSTScatterTableKernel_SetAt_2(table, table->data, hash, key, a, b);
    }
    return inserted;
}
}   // namespace f4m_142893210

// @f4 0x142893290
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::SetAtImpl<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::No   bstscattertable.h:1058
namespace f4m_1428932a0 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_3(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_2(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_3: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_3(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = BSTScatterTableKernel_SetAt_3(table, table->entries, key, keyRef, first, second);
    while (!found) {
        BSTScatterTableBase_Rehash_2(table);
        found = BSTScatterTableKernel_SetAt_3(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_1428932a0

// @f4 0x142893320
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::SetAtImpl<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::   bstscattertable.h:1058
namespace f4m_142893330 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_4(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_4(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_4: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_4(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = BSTScatterTableKernel_SetAt_4(table, table->entries, key, keyRef, first, second);
    while (!found) {
        BSTScatterTableBase_Rehash_4(table);
        found = BSTScatterTableKernel_SetAt_4(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_142893330

// @f4 0x1428933b0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::SetAtImpl<BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >   bstscattertable.h:1058
namespace f4m_1428933c0 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_5(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash(SearchTable* table);

// BSTScatterTableBase_SetAtImpl_5: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_5(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = BSTScatterTableKernel_SetAt_5(table, table->entries, key, keyRef, first, second);
    while (!found) {
        BSTScatterTableBase_Rehash(table);
        found = BSTScatterTableKernel_SetAt_5(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_1428933c0

// @f4 0x1428939c0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::~BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >   bstscattertable.h:1024
namespace f4m_1428939d0 {
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428939d0 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node_1428939d0 {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor(Cls_1428939d0* self)
{
    Node_1428939d0* node = static_cast<Node_1428939d0*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1428939d0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_1428939d0

// @f4 0x142893a70
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::~BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >   bstscattertable.h:1024
namespace f4m_142893a80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142893a80

// @f4 0x142893b30
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::~BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >   bstscattertable.h:1024
namespace f4m_142893b40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142893b40

// @f4 0x142893bf0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::~BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >   bstscattertable.h:1024
namespace f4m_142893c00 {
extern "C" void BSTScatterTableKernel_NoOpFunctor_4(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428939d0 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node_1428939d0 {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_2(Cls_1428939d0* self)
{
    Node_1428939d0* node = static_cast<Node_1428939d0*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor_4(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1428939d0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_142893c00

// @f4 0x142893ca0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::~BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >   bstscattertable.h:1024
namespace f4m_142893cb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free_142893cb0(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Key_142893cb0
{
    uint32_t id;
};

struct Entry_142893cb0
{
    Key_142893cb0* key;     // 0x00
    void* value;            // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_5(Key_142893cb0* copy, Key_142893cb0** source);

struct Table_142893cb0
{
    char pad00[4];
    uint32_t count;         // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry_142893cb0* entries;   // 0x20

    void BSTScatterTableBase_dtor_5();
};

void Table_142893cb0::BSTScatterTableBase_dtor_5()
{
    Entry_142893cb0* it = entries;
    if (it)
    {
        uint32_t n = count;
        while (n)
        {
            --n;
            if (it->value)
            {
                Key_142893cb0* source = it->key;
                Key_142893cb0 copy;
                copy.id = source->id;
                BSTScatterTableKernel_NoOpFunctor_5(&copy, &source);
                it->value = 0;
            }
            ++it;
        }
        Entry_142893cb0* block = entries;
        Free_142893cb0(block);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace f4m_142893cb0

// @f4 0x142893f30
// BSContainer::HashMapDeleter<unsigned int,BSGraphics::ComputeShader *>::operator()   bsshader.cpp:724
namespace f4m_142893f40 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_5(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSGraphics_Renderer_DestroyShader_5(BSGraphics_gRenderer, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f40

// @f4 0x142893f50
// BSContainer::HashMapDeleter<unsigned int,BSGraphics::DomainShader *>::operator()   bsshader.cpp:702
namespace f4m_142893f60 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_3(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSGraphics_Renderer_DestroyShader_3(BSGraphics_gRenderer, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f60

// @f4 0x142893f70
// BSContainer::HashMapDeleter<unsigned int,BSGraphics::HullShader *>::operator()   bsshader.cpp:691
namespace f4m_142893f80 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_2(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSGraphics_Renderer_DestroyShader_2(BSGraphics_gRenderer, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f80

// @f4 0x142893f90
// BSContainer::HashMapDeleter<unsigned int,BSGraphics::PixelShader *>::operator()   bsshader.cpp:713
namespace f4m_142893fa0 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_4(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_4(void* apArg1, void* apArg2, void* apArg3)
{
    BSGraphics_Renderer_DestroyShader_4(BSGraphics_gRenderer, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893fa0

// @f4 0x142893fb0
// BSContainer::HashMapDeleter<unsigned int,BSGraphics::VertexShader *>::operator()   bsshader.cpp:680
namespace f4m_142893fc0 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader(void*, void*, void*);

int BSContainer_HashMapDeleter_op_call_5(void* apArg1, void* apArg2, void* apArg3)
{
    BSGraphics_Renderer_DestroyShader(BSGraphics_gRenderer, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893fc0

// @f4 0x142893fd0
// BSTScatterTableEntry<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::StoragePolicy>::`scalar deleting destructor'
namespace f4m_142893fe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142893fe0

// @f4 0x142894020
// BSTScatterTableEntry<unsigned int,BSGraphics::DomainShader *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142894030 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object142894030 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object142894030* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object142894030* Object142894030::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142894030

// @f4 0x142894070
// BSTScatterTableEntry<unsigned int,BSGraphics::HullShader *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_142894080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142894080

// @f4 0x1428940c0
// BSTScatterTableEntry<unsigned int,BSGraphics::PixelShader *,BSShaderTechniqueIDMap::StoragePolicy>::`scalar deleting destructor'
namespace f4m_1428940d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428940d0

// @f4 0x142894110
// BSTScatterTableEntry<unsigned int,BSGraphics::VertexShader *,BSShaderTechniqueIDMap::StoragePolicy>::`scalar deleting destructor'
namespace f4m_142894120 {
struct MemoryManager;
struct ResourceLink {
    void* owner;
    void* resource;
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

ResourceLink* BSTScatterTableEntry_scalar_deleting_destructor_5(ResourceLink* link, unsigned flags)
{
    link->resource = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, link, false);
    }
    return link;
}
}   // namespace f4m_142894120

// @f4 0x142894160
// BSShader::`scalar deleting destructor'
namespace f4m_142894170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShader_dtor(void*, int);

void* BSShader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142894170

// @f4 0x1428941c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1428941d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428941d0

// @f4 0x142894210
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::DomainShader *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_142894220 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894220

// @f4 0x142894260
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::HullShader *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_142894270 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894270

// @f4 0x1428942b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::PixelShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1428942c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1428942c0

// @f4 0x142894300
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::VertexShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_142894310 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142894310

// @f4 0x1428943f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_142894400 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894400

// @f4 0x142894430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::DomainShader *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142894440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894440

// @f4 0x142894470
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::HullShader *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142894480 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894480

// @f4 0x1428944b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::PixelShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1428944c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1428944c0

// @f4 0x1428944f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGraphics::VertexShader *,BSShaderTechniqueIDMap::StoragePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_142894500 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142894500

// @f4 0x1428946f0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::GetAt   bstscattertable.h:301
namespace f4m_142894700 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142894700

// @f4 0x142894750
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::GetAt   bstscattertable.h:301
namespace f4m_142894760 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142894760

// @f4 0x1428948d0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::GetNewEntry   bstscattertable.h:236
namespace f4m_1428948e0 {
struct HashEntry_1428948e0
{
    uint64_t value;     // 00
    HashEntry_1428948e0* next;    // 08
};

struct HashTable_1428948e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1428948e0* BSTScatterTableKernel_GetNewEntry(HashTable_1428948e0* table, HashEntry_1428948e0* entries)
{
    HashEntry_1428948e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1428948e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1428948e0

// @f4 0x142894920
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::GetNewEntry   bstscattertable.h:236
namespace f4m_142894930 {
// BSTScatterTableEntry<uint, BSGraphics::DomainShader*>: one slot of the hash table.
struct UintBSGraphics_DomainShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_DomainShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::DomainShader*: the counts of a hash table.
struct UintBSGraphics_DomainShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_DomainShaderEntry* GetNewEntry(UintBSGraphics_DomainShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_DomainShaderEntry* UintBSGraphics_DomainShaderEntryKernel::GetNewEntry(UintBSGraphics_DomainShaderEntry* entries)
{
    UintBSGraphics_DomainShaderEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142894930

// @f4 0x142894980
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::GetNewEntry   bstscattertable.h:236
namespace f4m_142894990 {
// BSTScatterTableEntry<uint, BSGraphics::HullShader*>: one slot of the hash table.
struct UintBSGraphics_HullShaderEntry {
    uint32_t key;
    void* value;
    UintBSGraphics_HullShaderEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::HullShader*: the counts of a hash table.
struct UintBSGraphics_HullShaderEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGraphics_HullShaderEntry* GetNewEntry(UintBSGraphics_HullShaderEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGraphics_HullShaderEntry* UintBSGraphics_HullShaderEntryKernel::GetNewEntry(UintBSGraphics_HullShaderEntry* entries)
{
    UintBSGraphics_HullShaderEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142894990

// @f4 0x1428949e0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::GetNewEntry   bstscattertable.h:236
namespace f4m_1428949f0 {
struct HashEntry
{
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = 0;
    uint32_t freeCount = table->freeCount;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == 0 ? entry : freeEntry;
        }
        while (!freeEntry);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_1428949f0

// @f4 0x142894a30
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::GetNewEntry   bstscattertable.h:236
namespace f4m_142894a40 {
struct HashEntry_142894a40
{
    uint64_t value;     // 00
    HashEntry_142894a40* next;    // 08
};

struct HashTable_142894a40
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_142894a40* BSTScatterTableKernel_GetNewEntry_5(HashTable_142894a40* table, HashEntry_142894a40* entries)
{
    HashEntry_142894a40* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_142894a40* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_142894a40

// @f4 0x142894a80
// BSGraphics::Renderer::GetShaderID   bsgraphicsrenderer.inl:1491
namespace f4m_142894a90 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_142894a90 {
    int value;
};

// Reads the value through the second argument.
int BSGraphics_Renderer_GetShaderID(void*, Owner_142894a90* p)
{
    return p->value;
}
}   // namespace f4m_142894a90

// @f4 0x142894a90
// BSGraphics::Renderer::GetShaderID   bsgraphicsrenderer.inl:1473
namespace f4m_142894aa0 {
int BSGraphics_Renderer_GetShaderID_2(void* self, int* value)
{
    return *value;
}
}   // namespace f4m_142894aa0

// @f4 0x142894aa0
// BSGraphics::Renderer::GetShaderID   bsgraphicsrenderer.inl:1464
namespace f4m_142894ab0 {
int BSGraphics_Renderer_GetShaderID_3(void* self, int* value)
{
    return *value;
}
}   // namespace f4m_142894ab0

// @f4 0x142894ab0
// BSShader::GetTechniqueName   bsshader.h:97
namespace f4m_142894ac0 {
void BSsprintf(void* buffer, uint32_t size, const char* format, uint32_t value);

// Writes "BSShader - Unspecified: <value>" into the buffer.
void BSShader_GetTechniqueName(void* unused, uint32_t value, void* buffer, uint32_t size)
{
    BSsprintf(buffer, size, "BSShader - Unspecified: %u", value);
}
}   // namespace f4m_142894ac0

// @f4 0x142894ad0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::HashToEntry   bstscattertable.h:217
namespace f4m_142894ae0 {
void *BSTScatterTableKernel_HashToEntry(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}
}   // namespace f4m_142894ae0

// @f4 0x142894af0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::HashToEntry   bstscattertable.h:215
namespace f4m_142894b00 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894b00

// @f4 0x142894b10
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::HashToEntry   bstscattertable.h:217
namespace f4m_142894b20 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142894b20

// @f4 0x142894b30
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::HashToEntry   bstscattertable.h:215
namespace f4m_142894b40 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142894b40

// @f4 0x142894b50
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::HashToEntry   bstscattertable.h:217
namespace f4m_142894b60 {
// One 24-byte slot of a scatter table.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;      // 0x08
    ScatterEntry* next;  // 0x10
};

// Scatter table bookkeeping (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;  // 0x04

    ScatterEntry* BSTScatterTableKernel_HashToEntry_5(ScatterEntry* entries, uint32_t hash) const;
};

// The home slot of a hash.
ScatterEntry* ScatterTable::BSTScatterTableKernel_HashToEntry_5(ScatterEntry* entries, uint32_t hash) const
{
    return &entries[hash & (capacity - 1)];
}
}   // namespace f4m_142894b60

// @f4 0x142894b70
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::HashToEntry   bstscattertable.h:215
namespace f4m_142894b80 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;

    HashEntry* BSTScatterTableKernel_HashToEntry_6(HashEntry* entries, uint32_t hash) const;
};

HashEntry* HashTable::BSTScatterTableKernel_HashToEntry_6(HashEntry* entries, uint32_t hash) const
{
    const size_t mask = capacity - 1;
    const size_t bucket = mask & static_cast<size_t>(hash);
    return &entries[bucket];
}
}   // namespace f4m_142894b80

// @f4 0x142894b90
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::HashToEntry   bstscattertable.h:217
namespace f4m_142894ba0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_7(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894ba0

// @f4 0x142894bb0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::HashToEntry   bstscattertable.h:217
namespace f4m_142894bc0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_8(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142894bc0

// @f4 0x142894bd0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::HashToIndex   bstscattertable.h:213
namespace f4m_142894be0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894be0

// @f4 0x142894be0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::HashToIndex   bstscattertable.h:213
namespace f4m_142894bf0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894bf0

// @f4 0x142894bf0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::HashToIndex   bstscattertable.h:213
namespace f4m_142894c00 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142894c00

// @f4 0x142894c00
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::InitializeTable   bstscattertable.h:701
namespace f4m_142894c10 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_142894c10(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c10

// @f4 0x142894c20
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::InitializeTable   bstscattertable.h:701
namespace f4m_142894c30 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_142894c30

// @f4 0x142894c40
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::InitializeTable   bstscattertable.h:701
namespace f4m_142894c50 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_142894c50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_142894c50 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_142894c50* a_entries);
};

void Table_142894c50::BSTScatterTableKernel_InitializeTable_2(Entry_142894c50* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_142894c50

// @f4 0x142894c60
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::InitializeTable   bstscattertable.h:701
namespace f4m_142894c70 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_142894c70(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c70

// @f4 0x142894c80
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::InitializeTable   bstscattertable.h:701
namespace f4m_142894c90 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_142894c90(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142894c90

// @f4 0x142894ca0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::NoOpFunctor   bstscattertable.h:148
namespace f4m_142894cb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142894cb0

// @f4 0x142894cb0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::NoOpFunctor   bstscattertable.h:148
namespace f4m_142894cc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_142894cc0

// @f4 0x142894cc0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::NoOpFunctor   bstscattertable.h:148
namespace f4m_142894cd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_142894cd0

// @f4 0x142894cd0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::NoOpFunctor   bstscattertable.h:148
namespace f4m_142894ce0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_142894ce0

// @f4 0x142894ce0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::NoOpFunctor   bstscattertable.h:148
namespace f4m_142894cf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_142894cf0

// @f4 0x142894cf0
// BSTScatterTableDefaultKVStorage<unsigned int,BSGraphics::DomainShader *>::QKey   bstscattertable.h:1615
namespace f4m_142894d00 {
// BSTScatterTableDefaultKVStorage_QKey: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* self)
{
    return self;
}
}   // namespace f4m_142894d00

// @f4 0x142894d00
// BSTScatterTableDefaultKVStorage<unsigned int,BSGraphics::HullShader *>::QKey   bstscattertable.h:1615
namespace f4m_142894d10 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) {
    return self;
}
}   // namespace f4m_142894d10

// @f4 0x142894d10
// BSTScatterTableEntry<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::StoragePolicy>::QKey   bstscattertable.h:77
namespace f4m_142894d20 {
struct Self142894d20 {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int BSTScatterTableEntry_QKey(Self142894d20* self)
{
    return *self->ptr;
}
}   // namespace f4m_142894d20

// @f4 0x142894d20
// BSTScatterTableEntry<unsigned int,BSGraphics::DomainShader *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142894d30 {
void* BSTScatterTableEntry_QKey_2(void* self) {
    return self;
}
}   // namespace f4m_142894d30

// @f4 0x142894d30
// BSTScatterTableEntry<unsigned int,BSGraphics::HullShader *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_142894d40 {
void* BSTScatterTableEntry_QKey_3(void* self) {
    return self;
}
}   // namespace f4m_142894d40

// @f4 0x142894d40
// BSShaderTechniqueIDMap::StoragePolicy<unsigned int,BSGraphics::ComputeShader *>::QKey   bsshadertechniqueidmap.h:64
namespace f4m_142894d50 {
struct Self142894d50 {
    int* ptr;
};

// src: reasoned - reads the dword behind the pointer field
int BSShaderTechniqueIDMap_StoragePolicy_QKey(Self142894d50* self)
{
    return *self->ptr;
}
}   // namespace f4m_142894d50

// @f4 0x142894d50
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::QTerminatorAddr   bstscattertable.h:163
namespace f4m_142894d60 {
extern char DAT_1438ca420;

char *BSTScatterTableKernel_QTerminatorAddr() { return &DAT_1438ca420; }
}   // namespace f4m_142894d60

// @f4 0x142894d60
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::QTerminatorAddr   bstscattertable.h:163
namespace f4m_142894d70 {
extern char DAT_1438ca418;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1438ca418;
}
}   // namespace f4m_142894d70

// @f4 0x142894d70
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::QTerminatorAddr   bstscattertable.h:163
namespace f4m_142894d80 {
extern char DAT_1438ca414;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_1438ca414;
}
}   // namespace f4m_142894d80

// @f4 0x142894d80
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::QTerminatorAddr   bstscattertable.h:163
namespace f4m_142894d90 {
extern char DAT_1438ca41c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_4() const
{
    return &DAT_1438ca41c;
}
}   // namespace f4m_142894d90

// @f4 0x142894d90
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::QTerminatorAddr   bstscattertable.h:163
namespace f4m_142894da0 {
extern char DAT_1438ca410;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_5() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_5() const
{
    return &DAT_1438ca410;
}
}   // namespace f4m_142894da0

// @f4 0x142894da0
// BSTScatterTableDefaultKVStorage<unsigned int,BSGraphics::DomainShader *>::QValue   bstscattertable.h:1616
namespace f4m_142894db0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894db0

// @f4 0x142894db0
// BSTScatterTableDefaultKVStorage<unsigned int,BSGraphics::HullShader *>::QValue   bstscattertable.h:1616
namespace f4m_142894dc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894dc0

// @f4 0x142894dc0
// BSTScatterTableEntry<unsigned int,BSGraphics::ComputeShader *,BSShaderTechniqueIDMap::StoragePolicy>::QValue   bstscattertable.h:78
namespace f4m_142894dd0 {
struct UnkObject {
    void* unk00;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142894dd0

// @f4 0x142894dd0
// BSTScatterTableEntry<unsigned int,BSGraphics::DomainShader *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142894de0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894de0

// @f4 0x142894de0
// BSTScatterTableEntry<unsigned int,BSGraphics::HullShader *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_142894df0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142894df0

// @f4 0x142894df0
// BSShaderTechniqueIDMap::StoragePolicy<unsigned int,BSGraphics::ComputeShader *>::QValue   bsshadertechniqueidmap.h:66
namespace f4m_142894e00 {
struct UnkObject {
    void* unk00;
};

void* BSShaderTechniqueIDMap_StoragePolicy_QValue(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142894e00

// @f4 0x142894e00
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::Rehash   bstscattertable.h:916
namespace f4m_142894e10 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_6(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_5(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_6(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142894e10

// @f4 0x142894f00
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::Rehash   bstscattertable.h:916
namespace f4m_142894f10 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct Entry_FUN_142894f10
{
    unsigned int key;
    unsigned int pad04;
    void* value[1];
    Entry_FUN_142894f10* next;
};

struct Table_FUN_142894f10
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_142894f10* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_142894f10* table, Entry_FUN_142894f10* entries, unsigned int hash, Entry_FUN_142894f10* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_142894f10* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_142894f10* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_142894f10* entries = (Entry_FUN_142894f10*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_142894f10), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_142894f10* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                BSTScatterTableKernel_SetAt_7(table, table->entries, e->key, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_142894f10

// @f4 0x142895000
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::Rehash   bstscattertable.h:916
namespace f4m_142895010 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// One slot of the map; an unused slot has a null next.
struct MapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t pad00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeOffset;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* entries;    // 0x20

    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTableKernel_SetAt_8(HashMap* map, MapEntry* entries, uint32_t key, MapEntry* source);

// Doubles the table (eight slots to start) and re-inserts every used slot.
void HashMap::BSTScatterTableBase_Rehash_2()
{
    uint32_t oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    MapEntry* newEntries = (MapEntry*)GameHeapAllocate(sizeof(MapEntry) * newCapacity);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        for (uint32_t i = newCapacity; i != 0; --i)
        {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries)
    {
        MapEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
                BSTScatterTableKernel_SetAt_8(this, entries, entry->key, entry);
            ++entry;
        }
        GameHeapFree(oldEntries);
    }
}
}   // namespace f4m_142895010

// @f4 0x142895100
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::Rehash   bstscattertable.h:916
namespace f4m_142895110 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_9(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_4(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_9(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142895110

// @f4 0x142895200
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::Rehash   bstscattertable.h:916
namespace f4m_142895210 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_10(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)MemoryManager_Allocate(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_10(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142895210

// @f4 0x142895350
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::SetAt   bstscattertable.h:370
namespace f4m_142895360 {
namespace BSGraphics
{
    class ComputeShader
    {
    public:
        uint32_t uiTechniqueID;     // 0x00: the map key
    };
}

namespace BSShaderTechniqueIDMap
{
    template <class K, class V>
    struct Traits
    {
    };

    struct StoragePolicy
    {
    };
}

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K GetKey() const { return value->uiTechniqueID; }

    V value;                        // 0x00
    BSTScatterTableEntry* pNext;    // 0x08: null when the slot is free
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<unsigned int, BSGraphics::ComputeShader*, BSShaderTechniqueIDMap::StoragePolicy> Entry;

    bool SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry);

    Entry* GetFreeEntry(Entry* apTable)
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                Entry* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    Entry* pEntryEnd;           // 0x10: chain terminator
};

// src: PC_PDB_2019 0x142895360
template <>
bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::ComputeShader*> >::SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry)
{
    if (apTable)
    {
        Entry* pBucket = &apTable[auiHashValue & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
            --uiFree;
            return true;
        }

        Entry* pFree = GetFreeEntry(apTable);
        Entry* pHome = &apTable[pBucket->GetKey() & (uiSize - 1)];
        if (pBucket == pHome)
        {
            memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;
            memcpy_s(pFree, sizeof(Entry), pBucket, sizeof(Entry));
            pHome->pNext = pFree;
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_142895360

// @f4 0x1428954e0
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::SetAt   bstscattertable.h:370
namespace f4m_1428954f0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_7(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1428954f0

// @f4 0x142895630
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::SetAt   bstscattertable.h:370
namespace f4m_142895640 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_8(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142895640

// @f4 0x142895780
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::SetAt   bstscattertable.h:370
namespace f4m_142895790 {
struct Key_142895790
{
    uint32_t hash;
};

struct Entry_142895790
{
    Key_142895790* key;
    Entry_142895790* next;
};

struct Table_142895790
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry_142895790* sentinel;

    bool BSTScatterTableKernel_SetAt_9(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table_142895790::BSTScatterTableKernel_SetAt_9(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value)
{
    if (entries)
    {
        uint32_t mask = capacity - 1;
        Entry_142895790* entry = &entries[hash & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, value, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry_142895790* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry_142895790* candidate = &entries[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry_142895790* home = &entries[entry->key->hash & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, value, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry_142895790* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, value, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace f4m_142895790

// @f4 0x142895910
// BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::SetAt   bstscattertable.h:370
namespace f4m_142895920 {
struct Key_142895790
{
    uint32_t hash;
};

struct Entry_142895790
{
    Key_142895790* key;
    Entry_142895790* next;
};

struct Table_142895790
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry_142895790* sentinel;

    bool BSTScatterTableKernel_SetAt_10(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table_142895790::BSTScatterTableKernel_SetAt_10(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value)
{
    if (entries)
    {
        uint32_t mask = capacity - 1;
        Entry_142895790* entry = &entries[hash & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, value, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry_142895790* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry_142895790* candidate = &entries[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry_142895790* home = &entries[entry->key->hash & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, value, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry_142895790* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, value, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace f4m_142895920

// @f4 0x142895aa0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::ComputeShader *> >::SetAtImpl   bstscattertable.h:1077
namespace f4m_142895ab0 {
struct Map_142895ab0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt(Map_142895ab0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_5(Map_142895ab0* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_5) until BSTScatterTableKernel_SetAt succeeds.
bool BSTScatterTableBase_SetAtImpl_6(Map_142895ab0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &result))) {
        BSTScatterTableBase_Rehash_5(map);
    }
    return inserted;
}
}   // namespace f4m_142895ab0

// @f4 0x142895b30
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::DomainShader *> >::SetAtImpl   bstscattertable.h:1077
namespace f4m_142895b40 {
struct Map_142895b40 {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_2(Map_142895b40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_3(Map_142895b40* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_3) until BSTScatterTableKernel_SetAt_2 succeeds.
bool BSTScatterTableBase_SetAtImpl_7(Map_142895b40* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &result))) {
        BSTScatterTableBase_Rehash_3(map);
    }
    return inserted;
}
}   // namespace f4m_142895b40

// @f4 0x142895bc0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::HullShader *> >::SetAtImpl   bstscattertable.h:1077
namespace f4m_142895bd0 {
struct Map_142895bd0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_3(Map_142895bd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_2(Map_142895bd0* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_2) until BSTScatterTableKernel_SetAt_3 succeeds.
bool BSTScatterTableBase_SetAtImpl_8(Map_142895bd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &result))) {
        BSTScatterTableBase_Rehash_2(map);
    }
    return inserted;
}
}   // namespace f4m_142895bd0

// @f4 0x142895c50
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::PixelShader *> >::SetAtImpl   bstscattertable.h:1077
namespace f4m_142895c60 {
struct Map_142895c60 {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_4(Map_142895c60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_4(Map_142895c60* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_4) until BSTScatterTableKernel_SetAt_4 succeeds.
bool BSTScatterTableBase_SetAtImpl_9(Map_142895c60* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &result))) {
        BSTScatterTableBase_Rehash_4(map);
    }
    return inserted;
}
}   // namespace f4m_142895c60

// @f4 0x142895ce0
// BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int,BSGraphics::VertexShader *> >::SetAtImpl   bstscattertable.h:1077
namespace f4m_142895cf0 {
struct Map_142895cf0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool BSTScatterTableKernel_SetAt_5(Map_142895cf0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash(Map_142895cf0* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash) until BSTScatterTableKernel_SetAt_5 succeeds.
bool BSTScatterTableBase_SetAtImpl_10(Map_142895cf0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_5(map, map->entries, hash, key, value, &result))) {
        BSTScatterTableBase_Rehash(map);
    }
    return inserted;
}
}   // namespace f4m_142895cf0
