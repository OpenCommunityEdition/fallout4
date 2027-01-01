#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>

// @f4 0x1428ba050
// BSUtilityShader::BSUtilityShader   bsutilityshader.cpp:71
namespace f4m_1428ba060 {
uint64_t BSShader_ctor(uint64_t, uint64_t);

extern unsigned char DAT_142db3410[];
extern unsigned char DAT_14309ba48[];
extern unsigned char DAT_14309bab8[];
extern uint64_t BSUtilityShader_pInstance;

uint64_t BSUtilityShader_ctor(uint64_t arg1)
{
    BSShader_ctor(arg1, reinterpret_cast<uintptr_t>(DAT_142db3410));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309ba48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_14309bab8);
    BSUtilityShader_pInstance = arg1;
    return arg1;
}
}   // namespace f4m_1428ba060

// @f4 0x1428ba0d0
// BSUtilityShader::RestoreTechnique   bsutilityshader.cpp:276
namespace f4m_1428ba0e0 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern uint32_t DAT_1438c9560;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSUtilityShader {
    void BSUtilityShader_RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSUtilityShader* shader);

void BSUtilityShader::BSUtilityShader_RestoreTechnique(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    if ((technique & 0x2000) || (technique & 0x4000)) {
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeC0() != 0) {
                state.Dirty() |= 8;
                state.ModeC0() = 0;
            }
        }
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace f4m_1428ba0e0

// @f4 0x1428ba7f0
// BSUtilityShader::SetupMaterial   bsutilityshader.cpp:300
namespace f4m_1428ba800 {
// BSUtilityShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and texture coordinate constants of one material, then binds the buffers.

struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;
};

// A texture of a material: the renderer's binding sits at +0x38.
struct MaterialTexture {
    TextureBinding* GetBinding()
    {
        const size_t bindingOffset = 0x38;
        return RenderField<TextureBinding*>(this, bindingOffset);
    }
};

struct TextureStage {
    GpuBuffer*& GetVertexConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x620;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

// What a buffer map hands back (D3D11_MAPPED_SUBRESOURCE).
struct MappedBuffer {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedBuffer* mapped)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedBuffer*);
        static_cast<const Method*>(methods)[14](this, buffer, subresource, mapType, mapFlags, mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindVertexConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[7](this, slot, 1, buffer);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;

struct Float2 {
    float x;
    float y;
};

// The material drawn by the utility shader.
struct UtilityMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    int32_t GetFeature()
    {
        typedef int32_t (*Method)(UtilityMaterial*);
        return static_cast<const Method*>(methods)[6](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    uint32_t GetAddressMode() { return RenderField<uint32_t>(this, 0x70); }
    float GetAlpha() { return RenderField<float>(this, 0x84); }
    float GetFeatureAlpha() { return RenderField<float>(this, 0xb0); }
    uint8_t GetFeatureAddressMode() { return RenderField<uint8_t>(this, 0xb4); }
};

struct BSUtilityShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x118); }
    void BSUtilityShader_SetupMaterial(UtilityMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float DAT_146722200[4];
extern float DAT_146722240[4];
extern uint32_t DAT_146721cc4;

void BSGraphics_CheckCurrentThread();
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_2(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTexture(Renderer* renderer, uint32_t slot, TextureBinding* binding);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);

static inline TextureBinding* BindingOf(MaterialTexture* texture)
{
    return texture ? texture->GetBinding() : 0;
}

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

void BSUtilityShader::BSUtilityShader_SetupMaterial(UtilityMaterial* material)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertex = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixel = BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, pixelLayout, 1);
    MapSlot(pixel);

    uint32_t flags = GetFlags();
    if ((flags & 2) && (flags & 0x2040280)) {
        float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x11), DAT_146722200);
        texCoords[0] = material->texCoordOffset[DAT_146721cc4].x;
        texCoords[1] = material->texCoordOffset[DAT_146721cc4].y;
        texCoords[2] = material->texCoordScale[DAT_146721cc4].x;
        texCoords[3] = material->texCoordScale[DAT_146721cc4].y;
        if (GetFlags() & 0x2040080) {
            BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, 0, BindingOf(material->GetTexture(0x48)));
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, material->GetAddressMode(), 3);
        }
        if (GetFlags() & 0x200) {
            float* alpha = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), DAT_146722240);
            if (material->GetFeature() == 1) {
                BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x58)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, material->GetFeatureAddressMode(), 3);
                *alpha = material->GetFeatureAlpha();
            } else {
                BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, 1, BindingOf(material->GetTexture(0x48)));
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, material->GetAddressMode(), 3);
                *alpha = material->GetAlpha();
            }
        }
    }

    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->Unmap(vertex->buffer);
    if (pixel->buffer)
        BSGraphics_pContext->Unmap(pixel->buffer);
    BSGraphics_CheckCurrentThread();
    TextureStage& stage = GetTextureStage();
    const uint32_t constantBufferSlot = 1;
    if (vertex->buffer != stage.GetVertexConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindVertexConstantBuffer(constantBufferSlot, &vertex->buffer);
        stage.GetVertexConstantBuffer(constantBufferSlot) = vertex->buffer;
    }
    if (pixel->buffer != stage.GetPixelConstantBuffer(constantBufferSlot)) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &pixel->buffer);
        stage.GetPixelConstantBuffer(constantBufferSlot) = pixel->buffer;
    }
}
}   // namespace f4m_1428ba800

// @f4 0x1428bab30
// BSUtilityShader::RestoreMaterial   bsutilityshader.cpp:434
namespace f4m_1428bab40 {
class BSShaderMaterial;

class BSUtilityShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSUtilityShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428bab40

// @f4 0x1428bc250
// BSUtilityShader::GeometrySetupShadowMapTexture   bsutilityshader.cpp:1131
namespace f4m_1428bc260 {
namespace BSGraphics
{
class RenderTargetManager
{
 public:
    void SetTextureRenderTarget(unsigned int a, int b, bool c);
};
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;


struct StateBlock
{
    char pad0[0x18];
    unsigned int dirty;
    char pad1[0x36c - 0x1c];
    int a;
    char pad2[0x3ac - 0x370];
    int b;
};

struct Context
{
    char pad[0x1b70];
    StateBlock state;
};

extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;

struct Inner
{
    char pad[0x54];
    int target;
};

struct Item
{
    char pad[0x198];
    Inner* inner;
};

struct Owner
{
    char pad[0x30];
    Item** items;
};

void BSUtilityShader_GeometrySetupShadowMapTexture(Owner* self, unsigned int index)
{
    BSGraphics_gRenderTargetManager.SetTextureRenderTarget(3, self->items[index]->inner->target, false);
    Context* ctx = BSGraphics_pCurContext;
    StateBlock* s = ctx ? &ctx->state : &BSGraphics_pDefaultContext->state;
    if (s->a != 0)
    {
        s->dirty |= 8;
        s->a = 0;
    }
    if (s->b != 0)
    {
        s->dirty |= 8;
        s->b = 0;
    }
}
}   // namespace f4m_1428bc260

// @f4 0x1428bc2e0
// BSUtilityShader::GeometrySetupConstantShadowMap   bsutilityshader.cpp:1148
namespace f4m_1428bc2f0 {
using namespace DirectX;

extern const float DAT_142cbb41c;
extern const float DAT_14309abd8;
extern float BSShadowLight_fSecondSplitBiasScale;
extern float BSShadowLight_fDepthBiasScale;
extern float DAT_146722240[];

class NiSkinInstance;

// src: reasoned
class BSGeometry
{
public:
    unsigned char unk000[0x140];
    NiSkinInstance* spSkinInstance;
};

// src: reasoned
class BSLight
{
public:
    virtual ~BSLight();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A& arMatrix);
    virtual bool IsFrustumLight() const;
    virtual void unk30();
    virtual bool IsParabolicLight() const;
};

// src: reasoned
class BSShadowLight : public BSLight
{
public:
    unsigned char unk008[0x188];
    unsigned int uiNumProjections;
    unsigned char unk194[0x3C];
    float fShadowBias;
};

// src: PDB 1.10.155
class BSRenderPass
{
public:
    char* pCommandBuffer;
    void* pShader;
    void* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader
{
public:
    unsigned char unk00[0x58];
    unsigned char ConstantTable[4];
};

class RendererShadowState
{
public:
    unsigned char unk000[0x6B0];
    XMVECTOR PosAdjust;
};

class Context
{
public:
    unsigned char unk0000[0x1B70];
    RendererShadowState kShadowState;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern PixelShader* BSShader_pCurrentPixelShader;

inline RendererShadowState* GetShadowState()
{
    Context* pContext = BSGraphics_pCurContext;
    return pContext ? &pContext->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
}
}

class BSShader
{
public:
    unsigned char unk000[280];
};

class BSUtilityShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;

    static void GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup);
};

inline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    unsigned char ucOffset = BSGraphics::BSShader_pCurrentPixelShader->ConstantTable[auiIndex];
    if (ucOffset != 0xFF)
        return apGroup->pData + ucOffset;
    return DAT_146722240;
}

__forceinline XMVECTOR TransformPos(FXMVECTOR P, const XMMATRIX& M)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(P), M.r[1]), _mm_mul_ps(XMVectorSplatX(P), M.r[0])), _mm_add_ps(_mm_mul_ps(XMVectorSplatZ(P), M.r[2]), M.r[3]));
}

__forceinline XMMATRIX LoadXfer(const XMFLOAT4X4A& m)
{
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&m._11);
    M.r[1] = _mm_load_ps(&m._21);
    M.r[2] = _mm_load_ps(&m._31);
    M.r[3] = _mm_load_ps(&m._41);
    return M;
}

__forceinline XMMATRIX ShadowXfer(FXMVECTOR P, CXMMATRIX M)
{
    return XMMatrixTranspose(XMMATRIX(M.r[0], M.r[1], M.r[2], TransformPos(P, M)));
}

// src: PC_PDB_2019 0x1428bc2f0
void BSUtilityShader::GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSShadowLight* pLight = (BSShadowLight*)apPass->ppSceneLights[auiLightIndex];
    XMVECTOR kPosAdjust = BSGraphics::GetShadowState()->PosAdjust;
    XMFLOAT4X4A kxfer;
    if (!pLight->IsFrustumLight() && !pLight->IsParabolicLight())
    {
        float* pOut = GetPSConstant(apPixelGroup, 3);
        for (unsigned int i = 0; i < pLight->uiNumProjections; ++i)
        {
            unsigned int uiOffset = i * 12;
            if (apPass->ucExtraParam & (1 << i))
            {
                XMVECTOR* pDst = (XMVECTOR*)(pOut + uiOffset);
                pLight->GetProjection(i, kxfer);
XMMATRIX kT;
if (apPass->pGeometry->spSkinInstance) kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
pDst[0] = kT.r[0]; pDst[1] = kT.r[1]; pDst[2] = kT.r[2];
            }
        }
    }
    else
    {
        XMMATRIX& kOut = *(XMMATRIX*)GetPSConstant(apPixelGroup, 3);
        pLight->GetProjection(0, kxfer);
if (apPass->pGeometry->spSkinInstance) kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
    }
    float* pParams = GetPSConstant(apPixelGroup, 0);
    pParams[1] = pLight->fShadowBias * 0.00025f * BSShadowLight_fDepthBiasScale;
    pParams[2] = pLight->fShadowBias * 0.00025f * 0.33333334f * BSShadowLight_fSecondSplitBiasScale;
}
}   // namespace f4m_1428bc2f0

// @f4 0x1428bc620
// BSUtilityShader::RestoreGeometry   bsutilityshader.cpp:1277
namespace f4m_1428bc630 {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderProperty {
    unsigned char propertyData[0x118];
    unsigned int flags;
};

struct PassMaterial {
    unsigned char materialData[0x30];
    unsigned __int64 flags;
};

struct RenderPassInfo {
    unsigned char passData[0x10];
    PassMaterial* material;
    unsigned char geometryData[0x34];
    unsigned char type;
};

void BSUtilityShader_RestoreGeometry(const RenderProperty* property, const RenderPassInfo* pass)
{
    bool special = (property->flags & (1u << 9)) && (property->flags & (1u << 12));
    if (pass->material && (pass->material->flags & (1ULL << 36)) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (property->flags & (1u << 9)) {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    if (property->flags & (1u << 24)) {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (property->flags & (1u << 20)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.writeMode != 1) {
            blend.dirty |= 16;
            blend.writeMode = 1;
        }
    }
    if (!special && pass->type == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if (property->flags & (1u << 22)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
}
}   // namespace f4m_1428bc630

// @f4 0x1428bc8c0
// BSUtilityShader::GetTechniqueName   bsutilityshader.cpp:1327
namespace f4m_1428bc8d0 {
extern int BSsprintf(char* name, size_t capacity, const char* format, ...);

void BSUtilityShader_GetTechniqueName(const void* shader, unsigned flags, char* name, unsigned capacity)
{
    BSsprintf(name, capacity, "BSUtility");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "T");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "BT");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "L");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "At");
    if ((flags & (1u << 9)) && !(flags & (1u << 12)))
        strcat_s(name, capacity, "Norm");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "NFall");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "NClamp");
    if ((flags & (1u << 12)) && !(flags & (1u << 9)))
        strcat_s(name, capacity, "NClear");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Depth");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Sm");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Smclamp");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Smpb");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "DbgCol");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Tint");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Pssm");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "SilCol");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "GryMsk");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "BaseTex");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "AdditionalAlphaMask");
    if ((flags & (1u << 9)) && (flags & (1u << 12)))
        strcat_s(name, capacity, "Stencil");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Tess");
}
}   // namespace f4m_1428bc8d0

// @f4 0x1428bcb90
// BSUtilityShader::GetBonesVertexConstant   bsutilityshader.cpp:1315
namespace f4m_1428bcba0 {
class BSUtilityShader;

unsigned int BSUtilityShader_GetBonesVertexConstant(const BSUtilityShader*)
{
    return 10u;
}
}   // namespace f4m_1428bcba0

// @f4 0x1428bcba0
// <lambda_5147d0bebf53b8f29d2a5e1a67f9d2d9>::<lambda_5147d0bebf53b8f29d2a5e1a67f9d2d9>   bsqueuedresourcecollection.h:216
namespace f4m_1428bcbb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_5147d0be_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428bcbb0

// @f4 0x1428bcbb0
// <lambda_5147d0bebf53b8f29d2a5e1a67f9d2d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428bcbc0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5147d0be_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428bcbc0

// @f4 0x1428bcc40
// <lambda_2579286306c3a78c91fbf5653810f7bc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428bcc50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_25792863_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428bcc50

// @f4 0x1428bcc60
// <lambda_2579286306c3a78c91fbf5653810f7bc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428bcc70 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_25792863(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428bcc70

// @f4 0x1428bcc90
// BSUtilityShader::`scalar deleting destructor'
namespace f4m_1428bcca0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSUtilityShader (src: RTTI)
struct BSUtilityShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSUtilityShader@@6B@
extern const void* const DAT_14309ba48[];
// src: RTTI vtable ??_7BSUtilityShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309bab8[];
extern void* BSUtilityShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSUtilityShader vtable)
BSUtilityShader* BSUtilityShader_ScalarDeletingDestructor(BSUtilityShader* object, uint32_t flags)
{
    object->vtable = DAT_14309ba48;
    object->vtableBSReloadShaderI = DAT_14309bab8;
    BSUtilityShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428bcca0

// @f4 0x142b4f930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4f940 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b4f940

// @f4 0x142c0b710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0b720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0b720
