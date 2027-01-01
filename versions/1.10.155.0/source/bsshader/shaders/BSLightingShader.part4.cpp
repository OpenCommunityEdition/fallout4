#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include <DirectXMath.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x14289cce0
// BSLightingShader::BSLightingShader   bslightingshader.cpp:135
namespace f4m_14289ccf0 {
extern unsigned char DAT_1430844f8[];
extern unsigned char DAT_14309aab8[];
extern unsigned char DAT_14309ab28[];
extern unsigned char DAT_1436cdad4[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 BSLightingShader_pInstance;
__int64 MemoryManager_Allocate(__int64, __int64, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSShader_ctor(__int64, __int64);

__int64 BSLightingShader_ctor(__int64 obj)
{
    unsigned int value;
    unsigned int count;
    unsigned int value2;
    __int64 ptr;
    unsigned int count2;
    __int64 cursor;
    BSShader_ctor(obj, (__int64)DAT_1430844f8);
    value = 1;
    *(__int64*)obj = (__int64)DAT_14309aab8;
    count = 31;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14309ab28;
    again:
    value2 = count;
    --count;
    if (value2 != 0) {
        value += value;
        if (value < 256) goto again;
    }
    *(int*)((char*)obj + 0x12c) = value;
    *(int*)((char*)obj + 0x130) = value;
    *(__int64*)((char*)obj + 0x138) = (__int64)DAT_1436cdad4;
    *(int*)((char*)obj + 0x134) = value;
    if (*(int*)DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    ptr = MemoryManager_Allocate((__int64)DAT_1438cc980, (__int64)value << 4, 0, 0);
    *(__int64*)((char*)obj + 0x148) = ptr;
    if (ptr != 0) {
        count2 = *(int*)((char*)obj + 0x12c);
        if (count2 != 0) {
            cursor = ptr + 8;
            do {
                *(__int64*)cursor = 0;
                cursor += 16;
                --count2;
            } while (count2 != 0);
        }
    }
    *(int*)((char*)obj + 0x18) = 8;
    *(int*)((char*)obj + 0x150) = 0;
    BSLightingShader_pInstance = obj;
    return obj;
}
}   // namespace f4m_14289ccf0

// @f4 0x14289cde0
// BSLightingShader::~BSLightingShader   bslightingshader.cpp:145
namespace f4m_14289cdf0 {
struct Object;

struct Member128_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x110];
	Member128_Object k128;
};

extern unsigned __int64 BSLightingShader_pInstance;
extern void* DAT_14309aab8[];
extern void* DAT_14309ab28[];
void BSTScatterTableBase_dtor(void*);
void BSShader_dtor(Object*);

void BSLightingShader_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309aab8;
	apThis->pVtable10 = DAT_14309ab28;
	BSLightingShader_pInstance = 0;
	BSTScatterTableBase_dtor(&apThis->k128);
	BSShader_dtor(apThis);
}
}   // namespace f4m_14289cdf0

// @f4 0x14289ce30
// BSLightingShader::RestoreTechnique   bslightingshader.cpp:423
namespace f4m_14289ce40 {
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

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSLightingShader {
    void BSLightingShader_RestoreTechnique(uint32_t technique);
};

extern char BSGraphics_gRenderTargetManager[];
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* target, int mode, int first, int second);
void BSShader_EndTechnique(BSLightingShader* shader);

void BSLightingShader::BSLightingShader_RestoreTechnique(uint32_t technique)
{
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(BSGraphics_gRenderTargetManager, 0xe, 0, 0);
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_14289ce40

// @f4 0x14289ceb0
// BSLightingShader::SetupTechnique   bslightingshader.cpp:302
#pragma push_macro("WITH_STATE")
namespace f4m_14289cec0 {
// Sets up one image-space pass from a technique value: picks the two shaders, binds the
// vertex and pixel constant groups, sets per-technique texture and sampler state and
// uploads the constant buffers.

struct ImageSpacePass {
    uint8_t unk00[0x11c];
    uint32_t technique;
};

struct ShaderLayout {
    uint8_t header[0x74];
    uint8_t extraSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Texture {
    void* view;
    uint8_t unk08[0x34];
    uint8_t samplerMode;
};

struct TextureHolder {
    uint8_t unk00[0x38];
    Texture* texture;
};

struct Device;
struct DeviceOps {
    void* methods0[7];
    void (*vertexBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
    void* methods1[7];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x10];
    uint32_t texturesDirty;
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint8_t unkAC[0x24];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint32_t samplerModes[16];
    uint8_t unk4A0[0x180];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetAddressModeB(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            addressMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetFilterModeB(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            filterMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetTexture(uint32_t slot, Texture* texture, void* view)
    {
        if (textures[slot] != view) {
            textures[slot] = view;
            texturesDirty |= 1u << slot;
            if (texture && samplerModes[slot] != texture->samplerMode) {
                samplerModes[slot] = texture->samplerMode;
                samplersDirty |= 1u << slot;
            }
        }
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

extern __declspec(thread) Renderer* BSGraphics_pCurContext;
extern __declspec(thread) Device* BSGraphics_pContext;
extern Renderer* BSGraphics_pDefaultContext;
extern ShaderLayout* BSShader_pCurrentVertexShader;
extern ShaderLayout* BSShader_pCurrentPixelShader;
extern TextureHolder* DAT_146541fc0;
extern TextureHolder* DAT_146541fd8;
extern char BSShaderManager_bLODLandscapeNoise;
extern uint32_t DAT_146721bd4;
extern float DAT_146721cdc[4];
extern float DAT_146722240[4];
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;

bool BSShader_BeginTechnique(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
uint32_t BSLightingShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSLightingShaderMacros_GetPixelShaderID(uint32_t technique);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup(void* owner, ShaderLayout* layout, uint32_t index);
ConstantGroup* BSGraphics_Renderer_GetShaderConstantGroup_2(void* owner, ShaderLayout* layout, uint32_t index);
void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t mode);
void BSGraphics_Renderer_SetTexture(void* owner, uint32_t slot, Texture* texture, uint32_t mode);
void BSGraphics_Renderer_SetTextureMode(void* owner, uint32_t slot, uint32_t address, uint32_t filter);
void BSLightingShader_TechniqueSetupConstantHighDetailRange(ConstantGroup* group);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void BSGraphics_CheckCurrentThread();

#define WITH_STATE(call) { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; st->call; }

uint32_t BSLightingShader_SetupTechnique(ImageSpacePass* pass, uint32_t requested)
{
    uint32_t technique = requested;
    if ((technique & 0x3f00) == 0x1200 && !BSShaderManager_bLODLandscapeNoise)
        technique = (technique & 0xffffc9ff) | 0x900;
    uint32_t kind = (technique >> 8) & 0x3f;
    uint32_t vertexShader = BSLightingShaderMacros_GetVertexShaderID(technique);
    uint32_t pixelShader = BSLightingShaderMacros_GetPixelShaderID(technique);
    bool ready = BSShader_BeginTechnique(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->technique = technique;
        ConstantGroup* vertexGroup = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
        ConstantGroup* pixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_2(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
        WITH_STATE(SetFilterMode(0, 3))
        WITH_STATE(SetFilterMode(1, 3))
        WITH_STATE(SetFilterMode(2, 3))
        switch (kind) {
        case 2:
            BSLightingShader_MaterialSetupTextureFilterAniso(6);
            break;
        case 1:
        case 16:
            BSLightingShader_MaterialSetupTextureFilterAniso(4);
            BSLightingShader_MaterialSetupTextureFilterAniso(5);
            break;
        case 3:
        case 7:
            BSLightingShader_MaterialSetupTextureFilterAniso(3);
            break;
        case 4:
            BSLightingShader_MaterialSetupTextureFilterAniso(12);
            break;
        case 14:
            BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, 10, DAT_146541fd8 ? DAT_146541fd8->texture : 0, 3);
            { RenderState* st; if (BSGraphics_pCurContext) st = &BSGraphics_pCurContext->state; else st = &BSGraphics_pDefaultContext->state; uint32_t* f = &st->filterMode[10]; if (*f != 0) { *f = 0; st->samplersDirty |= 0x400; } }
            break;
        case 8:
        case 19: {
            for (uint32_t slot = 0; slot < 16; ++slot) {
                Texture* t = DAT_146541fc0 ? DAT_146541fc0->texture : 0;
                void* view = t ? t->view : 0;
                WITH_STATE(SetTexture(slot, t, view))
                WITH_STATE(SetAddressModeB(slot, 3))
                WITH_STATE(SetFilterModeB(slot, 3))
            }
            RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
            state.SetAddressMode(15, 3);
            state.SetFilterMode(15, 1);
            break;
        }
        case 9:
        case 18:
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, 3, 1);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, 3, 1);
            BSLightingShader_TechniqueSetupConstantHighDetailRange(vertexGroup);
            break;
        }
        if ((technique & 0xa0) && kind != 12) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget(&BSGraphics_gRenderTargetManager, 12, DAT_146721bd4, 0);
            uint8_t slot = BSShader_pCurrentPixelShader->extraSlot;
            float* target = slot != 0xff ? pixelGroup->data + slot : DAT_146722240;
            memcpy_s(target, 16, DAT_146721cdc, 16);
        }
        BSGraphics_CheckCurrentThread();
        if (vertexGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            BSGraphics_pContext->ops->unmap(BSGraphics_pContext, pixelGroup->buffer, 0);
        BSGraphics_CheckCurrentThread();
        RenderState& state = *(BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state);
        if (vertexGroup->buffer != state.vertexBuffers[0]) {
            BSGraphics_pContext->ops->vertexBuffer(BSGraphics_pContext, 0, 1, vertexGroup);
            state.vertexBuffers[0] = vertexGroup->buffer;
        }
        if (pixelGroup->buffer != state.pixelBuffers[0]) {
            BSGraphics_pContext->ops->pixelBuffer(BSGraphics_pContext, 0, 1, pixelGroup);
            state.pixelBuffers[0] = pixelGroup->buffer;
        }
    }
    WITH_STATE(SetRasterMode(2))
    return ready;
}
}   // namespace f4m_14289cec0
#pragma pop_macro("WITH_STATE")

// @f4 0x14289d400
// BSLightingShader::SetupMaterial   bslightingshader.cpp:439
namespace f4m_14289d410 {
// BSLightingShader, virtual function slot 4: maps the shader constant buffers, sets the
// textures and constants each lighting technique needs for one material, then binds the buffers.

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

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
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
    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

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

// The lighting material (BSLightingShaderMaterialBase and its technique subclasses).
struct LightingMaterial {
    const void* methods;              // 00
    uint32_t refCount;                // 08
    Float2 texCoordOffset[2];         // 0c
    Float2 texCoordScale[2];          // 1c

    LightingMaterial* GetLinkedMaterial()
    {
        typedef LightingMaterial* (*Method)(LightingMaterial*);
        return static_cast<const Method*>(methods)[9](this);
    }
    MaterialTexture*& GetTexture(size_t offset) { return RenderField<MaterialTexture*>(this, offset); }
    float& GetFloat(size_t offset) { return RenderField<float>(this, offset); }
};

struct BSLightingShader {
    uint32_t GetFlags() { return RenderField<uint32_t>(this, 0x11c); }
    void BSLightingShader_SetupMaterial(LightingMaterial* material);
};

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern ShaderBufferLayout* BSShader_pCurrentVertexShader;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern float DAT_146722200[4];
extern float DAT_146722240[4];
extern uint32_t DAT_146721cc4;
extern MaterialTexture* DAT_146541ff8;
extern float DAT_142c48d60;
extern float DAT_142c5fdb4;
extern bool BSShaderManager_bDoLODTexBlend;
extern uint8_t* BSShaderManager_St;

void BSGraphics_CheckCurrentThread();
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer_2(RenderContext* context, ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_Renderer_SetTextureMode(Renderer* renderer, uint32_t slot, uint32_t addressMode, uint32_t filterMode);
void BSLightingShader_MaterialSetupTexture(uint32_t slot, MaterialTexture* texture, LightingMaterial* material, bool srgb);
void BSLightingShader_MaterialSetupVertexConstant(ShaderBufferSlot* slot, uint32_t parameter, const float* values);
void BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(LightingMaterial* material);
void BSLightingShader_MaterialSetupConstantSpecular(ShaderBufferSlot* slot, LightingMaterial* material);

static inline void MapSlot(ShaderBufferSlot* slot)
{
    if (slot->buffer) {
        MappedBuffer mapped;
        BSGraphics_pContext->Map(slot->buffer, 0, 4, 0, &mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }
}

static inline MaterialTexture* TextureOrDefault(MaterialTexture* texture)
{
    if (texture)
        return texture;
    return DAT_146541ff8;
}

static inline void BindTextureOrDefault(uint32_t slot, MaterialTexture* const& texture, LightingMaterial* material)
{
    if (texture)
        BSLightingShader_MaterialSetupTexture(slot, texture, material, false);
    else
        BSLightingShader_MaterialSetupTexture(slot, DAT_146541ff8, material, false);
}

static inline void SetPixelFloat2(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), DAT_146722240);
    values[0] = x;
    values[1] = y;
}

static inline void SetPixelFloat4(ShaderBufferSlot* pixel, uint32_t parameter, float x, float y, float z, float w)
{
    float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(parameter), DAT_146722240);
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
}

void BSLightingShader::BSLightingShader_SetupMaterial(LightingMaterial* material)
{
    ShaderBufferLayout* vertexLayout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* vertex = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, vertexLayout, 1);
    MapSlot(vertex);
    ShaderBufferLayout* pixelLayout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* pixel = BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, pixelLayout, 1);
    MapSlot(pixel);

    bool bindBaseTextures = true;
    switch ((GetFlags() >> 8) & 0x3f) {
    case 2:
        BSLightingShader_MaterialSetupTexture(6, material->GetTexture(0xc0), material, false);
        break;
    case 16:
        BSLightingShader_MaterialSetupTexture(4, material->GetTexture(0xc0), material, true);
        BindTextureOrDefault(5, material->GetTexture(0xc8), material);
        BSLightingShader_MaterialSetupVertexConstant(vertex, 10, &material->GetFloat(0xd0));
        BSLightingShader_MaterialSetupVertexConstant(vertex, 11, &material->GetFloat(0xdc));
        SetPixelFloat2(pixel, 0x13, material->GetFloat(0xe8), material->GetTexture(0xc8) ? DAT_142c48d60 : 0.0f);
        break;
    case 1:
        if (LightingMaterial* linked = material->GetLinkedMaterial()) {
            BSLightingShader_MaterialSetupTexture(4, linked->GetTexture(0xc0), material, true);
            BindTextureOrDefault(5, linked->GetTexture(0xc8), material);
            SetPixelFloat2(pixel, 0x13, linked->GetFloat(0xd0), linked->GetTexture(0xc8) ? DAT_142c48d60 : 0.0f);
        }
        break;
    case 3:
        BSLightingShader_MaterialSetupTexture(3, material->GetTexture(0xc0), material, false);
        break;
    case 7:
        BSLightingShader_MaterialSetupTexture(3, material->GetTexture(0xc0), material, false);
        SetPixelFloat2(pixel, 0x14, material->GetFloat(0xcc), material->GetFloat(0xc8));
        break;
    case 5: {
        float r = powf(material->GetFloat(0xc0), DAT_142c5fdb4);
        float g = powf(material->GetFloat(0xc4), DAT_142c5fdb4);
        float b = powf(material->GetFloat(0xc8), DAT_142c5fdb4);
        SetPixelFloat4(pixel, 0x15, r, g, b, material->GetFloat(0xcc));
        break;
    }
    case 6: {
        float r = powf(material->GetFloat(0xc0), DAT_142c5fdb4);
        float g = powf(material->GetFloat(0xc4), DAT_142c5fdb4);
        float b = powf(material->GetFloat(0xc8), DAT_142c5fdb4);
        float* values = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), DAT_146722240);
        values[0] = r;
        values[1] = g;
        values[2] = b;
        break;
    }
    case 8:
    case 19:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0x180), material->GetFloat(0x184),
                       BSShaderManager_bDoLODTexBlend ? DAT_142c48d60 : 0.0f, material->GetFloat(0x188));
        BSLightingShader_MaterialSetupMultiTextureLandscapeTextures(material);
        if (MaterialTexture* texture = material->GetTexture(0x160))
            BSLightingShader_MaterialSetupTexture(15, texture, material, false);
        bindBaseTextures = false;
        break;
    case 9:
    case 18:
        SetPixelFloat4(pixel, 0x18, material->GetFloat(0xe0), material->GetFloat(0xe4),
                       BSShaderManager_bDoLODTexBlend ? DAT_142c48d60 : 0.0f, material->GetFloat(0xe8));
        if ((GetFlags() & 0x3f00) == 0x1200) {
            if (MaterialTexture* texture = material->GetTexture(0xd0))
                BSLightingShader_MaterialSetupTexture(15, texture, material, false);
            BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 15, 3, 1);
        }
        break;
    }

    if (GetFlags() & 0x40) {
        *pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x15), DAT_146722240) = material->GetFloat(0xb8);
        MaterialTexture* texture = material->GetTexture(0x68);
        TextureBinding* binding;
        TextureView* view;
        if (texture) {
            binding = texture->GetBinding();
            view = binding ? binding->view : 0;
        } else {
            binding = 0;
            view = 0;
        }
        GetTextureStage().BindTexture(15, binding, view);
        GetTextureStage().SetAddressMode(15, 0);
        TextureStage& stage = GetTextureStage();
        stage.SetAddressMode(15, 0);
        stage.SetFilterMode(15, 1);
    }

    if (BSShader_pCurrentPixelShader->GetParameterIndex(0x16) != UINT8_MAX) {
        uint8_t* lighting = BSShaderManager_St;
        const float ambient = RenderField<float>(lighting, 0x2f8);
        float* first = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x16), DAT_146722240);
        first[0] = ambient;
        first[1] = 0.0f;
        first[2] = 0.0f;
        first[3] = 0.0f;
        const float ambientScale = RenderField<float>(lighting, 0x2fc);
        float* second = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x17), DAT_146722240);
        second[0] = ambientScale;
        second[1] = 0.0f;
        second[2] = 0.0f;
        second[3] = 0.0f;
    }

    float* texCoords = vertex->GetParameter(BSShader_pCurrentVertexShader->GetParameterIndex(0x15), DAT_146722200);
    texCoords[0] = material->texCoordOffset[DAT_146721cc4].x;
    texCoords[1] = material->texCoordOffset[DAT_146721cc4].y;
    texCoords[2] = material->texCoordScale[DAT_146721cc4].x;
    texCoords[3] = material->texCoordScale[DAT_146721cc4].y;
    BSLightingShader_MaterialSetupConstantSpecular(pixel, material);

    float* specular = pixel->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0x1b), DAT_146722240);
    specular[0] = material->GetFloat(0xac);
    specular[1] = material->GetFloat(0xb4);
    if (bindBaseTextures) {
        BSLightingShader_MaterialSetupTexture(0, material->GetTexture(0x48), material, false);
        BSLightingShader_MaterialSetupTexture(1, material->GetTexture(0x50), material, false);
        BSLightingShader_MaterialSetupTexture(2, material->GetTexture(0x60), material, false);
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
}   // namespace f4m_14289d410

// @f4 0x14289dcf0
// BSLightingShader::RestoreMaterial   bslightingshader.cpp:586
namespace f4m_14289dd00 {
class BSShaderMaterial;

class BSLightingShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSLightingShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_14289dd00

// @f4 0x14289e4f0
// BSLightingShader::RestoreGeometry   bslightingshader.cpp:771
namespace f4m_14289e500 {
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
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
        }
    }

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

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct LightingMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
};

struct LightingPass {
    LightingMaterial*& Material() { return RenderField<LightingMaterial*>(this, 0x10); }
    uint8_t& Mode() { return RenderField<uint8_t>(this, 0x4c); }
};

struct BSLightingShader {
    void BSLightingShader_RestoreGeometry(LightingPass* pass);
};

void BSLightingShader::BSLightingShader_RestoreGeometry(LightingPass* pass)
{
    LightingMaterial* material = pass->Material();
    if (!((material->Flags() & 0x100000000ull) > 0) && pass->Mode() != 3)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((material->Flags() & 0x1000000000ull) > 0) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeBc() != 1) {
            state.Dirty() |= 8;
            state.ModeBc() = 1;
        }
    }
    if (pass->Mode() == 10) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(14);
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace f4m_14289e500

// @f4 0x14289e6c0
// BSLightingShader::FindLoadedTechniqueID   bslightingshader.cpp:226
namespace f4m_14289e6d0 {
int BSLightingShader_FindLoadedTechniqueID(int callerValue, int value)
{
    (void)callerValue;
    return value;
}
}   // namespace f4m_14289e6d0

// @f4 0x14289e6d0
// BSLightingShader::IncrementFrameID   bslightingshader.cpp:161
namespace f4m_14289e6e0 {
// inc dword ptr [rcx + 0x150]. // src: reasoned name

void BSLightingShader_IncrementFrameID(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x150));
}
}   // namespace f4m_14289e6e0

// @f4 0x14289e6e0
// BSLightingShader::GetTechniqueName   bslightingshader.cpp:1307
namespace f4m_14289e6f0 {
extern int BSsprintf(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);

class BSLightingShader
{
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x14289e6f0
void BSLightingShader::GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize)
{
    BSsprintf(apBuffer, auiBufferSize, "BSLighting");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 0x4)
        strcat_s(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Pipboy");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Menu");
    switch ((auiTechniqueID >> 8) & 0x3F)
    {
    case 0:
        break;
    case 1:
        strcat_s(apBuffer, auiBufferSize, "Envmap");
        break;
    case 2:
        strcat_s(apBuffer, auiBufferSize, "Glowmap");
        break;
    case 3:
        strcat_s(apBuffer, auiBufferSize, "Parallax");
        break;
    case 4:
        strcat_s(apBuffer, auiBufferSize, "Face");
        break;
    case 5:
        strcat_s(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        strcat_s(apBuffer, auiBufferSize, "Hair");
        break;
    case 7:
        strcat_s(apBuffer, auiBufferSize, "ParallaxOcc");
        break;
    case 8:
        strcat_s(apBuffer, auiBufferSize, "MTLand");
        break;
    case 19:
        strcat_s(apBuffer, auiBufferSize, "MTLandLODBlend");
        break;
    case 9:
        strcat_s(apBuffer, auiBufferSize, "LODLand");
        break;
    case 18:
        strcat_s(apBuffer, auiBufferSize, "LODLandNoise");
        break;
    case 11:
        strcat_s(apBuffer, auiBufferSize, "MultiLayerParallax");
        break;
    case 12:
        strcat_s(apBuffer, auiBufferSize, "Tree");
        break;
    case 13:
        strcat_s(apBuffer, auiBufferSize, "LODObj");
        break;
    case 15:
        strcat_s(apBuffer, auiBufferSize, "LODObjHD");
        break;
    case 14:
        strcat_s(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow");
        break;
    case 16:
        strcat_s(apBuffer, auiBufferSize, "Eye");
        break;
    default:
        strcat_s(apBuffer, auiBufferSize, "?");
        break;
    }
}
}   // namespace f4m_14289e6f0

// @f4 0x14289e8f0
// BSLightingShader::GeometrySetupConstantWorldViewProj   bslightingshader.cpp:813
namespace f4m_14289e900 {
struct ID3D11Buffer;

namespace DirectX
{
    typedef __m128 XMVECTOR;

    struct XMMATRIX
    {
        XMVECTOR r[4];

        XMMATRIX() {}
        XMMATRIX(XMVECTOR R0, XMVECTOR R1, XMVECTOR R2, XMVECTOR R3)
        {
            r[0] = R0;
            r[1] = R1;
            r[2] = R2;
            r[3] = R3;
        }
        XMMATRIX& operator=(const XMMATRIX& M)
        {
            r[0] = M.r[0];
            r[1] = M.r[1];
            r[2] = M.r[2];
            r[3] = M.r[3];
            return *this;
        }
    };

    XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2);
}

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

// Renderer shadow state; only the fields used here are named.
struct RendererShadowState
{
    uint8_t unk000[0x6b0];
    DirectX::XMVECTOR PosAdjust;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX CameraViewProj;
};

struct RendererContext
{
    uint8_t unk0000[0x1b70];
    RendererShadowState state;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

inline RendererShadowState* GetShadowState()
{
    RendererContext* context = BSGraphics_pCurContext;
    return context ? &context->state : &BSGraphics_pDefaultContext->state;
}

struct ShaderProgram
{
    uint8_t unk00[0x68];
    uint8_t WorldViewProjOffset;
};

extern ShaderProgram* BSShader_pCurrentVertexShader;
extern float DAT_146722200[16];
extern const DirectX::XMVECTOR DirectX_g_XMOne;

inline DirectX::XMVECTOR VectorSetWOne(DirectX::XMVECTOR v)
{
    DirectX::XMVECTOR result = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, DirectX_g_XMOne);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

class BSLightingShader
{
public:
    static void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14289e900
void BSLightingShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld)
{
    DirectX::XMVECTOR translate = _mm_load_ps(&aWorld.m_Translate.x);
    DirectX::XMVECTOR position = _mm_sub_ps(translate, GetShadowState()->PosAdjust);
    DirectX::XMVECTOR scale = _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3));

    DirectX::XMMATRIX world(_mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[0]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[1]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[2]), scale),
                            VectorSetWOne(position));

    ShaderProgram* __restrict p = BSShader_pCurrentVertexShader;
    uint8_t offset = p->WorldViewProjOffset;
    float* dest = offset != 0xff ? apPerGeometryVS->pData + offset : DAT_146722200;
    *(DirectX::XMMATRIX*)dest = DirectX::XMMatrixMultiplyTranspose(world, GetShadowState()->CameraViewProj);
}
}   // namespace f4m_14289e900

// @f4 0x14289ea00
// BSLightingShader::GeometrySetupConstantWorld   bslightingshader.cpp:826
namespace f4m_14289ea10 {
struct ID3D11Buffer;

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiMatrix3 {
public:
    __m128 row[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    __m128 m_TranslateScale;
};

struct CameraData {
    char pad0[0x6b0];
    __m128 cameraPos;
};

struct RendererState {
    char pad0[0x1b70];
    CameraData data;
};

struct ShaderSlot {
    char pad[0x69];
    unsigned char index;
};

class BSLightingShader {
public:
    static void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

extern ShaderSlot* BSShader_pCurrentVertexShader;
extern float DAT_146722200[];
extern RendererState* BSGraphics_pDefaultContext;
extern __declspec(thread) RendererState* BSGraphics_pCurContext;
namespace DirectX {
__declspec(align(16)) struct XMVECTORF32 { union { float f[4]; __m128 v; }; };
extern const XMVECTORF32 g_XMOne;
}

inline CameraData* GetCameraData()
{
    if (BSGraphics_pCurContext)
        return &BSGraphics_pCurContext->data;
    return &BSGraphics_pDefaultContext->data;
}

// src: PC_PDB_2019 0x14289ea10
void BSLightingShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    float* dest;
    if (BSShader_pCurrentVertexShader->index != 0xff)
        dest = apPerGeometryVS->pData + BSShader_pCurrentVertexShader->index;
    else
        dest = DAT_146722200;
    __m128 world = aWorld.m_TranslateScale;
    CameraData* state = GetCameraData();
    __m128 s = _mm_shuffle_ps(world, world, 0xff);
    __m128 t = _mm_sub_ps(world, state->cameraPos);
    __m128 r0 = _mm_mul_ps(aWorld.m_Rotate.row[0], s);
    __m128 r2 = _mm_mul_ps(aWorld.m_Rotate.row[2], s);
    t = _mm_shuffle_ps(t, t, 0x27);
    t = _mm_move_ss(t, DirectX::g_XMOne.v);
    t = _mm_shuffle_ps(t, t, 0x27);
    __m128 r1 = _mm_mul_ps(aWorld.m_Rotate.row[1], s);
    __m128 rows[4];
    rows[0] = r0;
    rows[1] = r1;
    rows[2] = r2;
    rows[3] = t;
    _MM_TRANSPOSE4_PS(rows[0], rows[1], rows[2], rows[3]);
    _mm_store_ps(dest, rows[0]);
    _mm_store_ps(dest + 4, rows[1]);
    _mm_store_ps(dest + 8, rows[2]);
    _mm_store_ps(dest + 12, rows[3]);
}
}   // namespace f4m_14289ea10

// @f4 0x14289eae0
// BSLightingShader::GeometrySetupConstantDirectionalLight   bslightingshader.cpp:886
namespace f4m_14289eaf0 {
#define NDEBUG

extern float DAT_146722240[4];
extern float BSShadowLight_fDepthBiasScale;
extern float BSShadowLight_fSecondSplitBiasScale;
extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN;

namespace BSGraphics {

class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
class RendererShadowState;
class Context;

// Sizes of the depth-stencil targets the render target manager keeps.
struct DepthStencilTargetData {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiArraySize;
    bool bStencil;
    bool bCPURead;
    bool bUse16BitsDepth;
    bool bSupportUnorderedAccess;
    int iAliasIndex;
    unsigned int uiMipLevels;
};

// Sizes and formats of the colour render targets.
struct RenderTargetData {
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int eFormat;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    unsigned int uiArraySize;
    unsigned int uiFlags;
};

class RenderTargetManager {
public:
    void SetTextureDepth(unsigned int uiIndex, int iDepth);

    RenderTargetData RenderTargets[100];
    DepthStencilTargetData DepthStencilTargets[13];
};

} // namespace BSGraphics

struct NiColor {
    float r;
    float g;
    float b;
};

class NiDirectionalLight;
class ShadowDepthTarget;
class PixelShaderConstantTable;
class ImageSpaceManager;

class BSLight {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual bool GetIsShadowLight();
    virtual void GetProjection(unsigned int uiSplit, DirectX::XMMATRIX& aOut);
    virtual void VFunc28();
    virtual bool HasSplitDistances();
};

class BSGeometry;

class BSRenderPass {
public:
    char* pCommandBuffer;
    void* pShader;
    void* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
};

// The classes above are not in the shared headers yet: the fields this function uses are read at their offsets.
template <class T, class O>
static __forceinline T& FieldAt(O* apObject, size_t auiOffset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(apObject) + auiOffset);
}

static __forceinline NiDirectionalLight* GetNiLight(BSLight* apLight) { return FieldAt<NiDirectionalLight*>(apLight, 0xB8); }
static __forceinline unsigned int GetSplitCount(BSLight* apLight) { return FieldAt<unsigned int>(apLight, 0x190); }
static __forceinline ShadowDepthTarget* GetDepthTarget(BSLight* apLight) { return FieldAt<ShadowDepthTarget*>(apLight, 0x198); }
static __forceinline float GetDepthBias(BSLight* apLight) { return FieldAt<float>(apLight, 0x1D0); }
static __forceinline float* GetSplitDistances(BSLight* apLight) { return &FieldAt<float>(apLight, 0x250); }
static __forceinline int GetTargetIndex(ShadowDepthTarget* apTarget) { return FieldAt<int>(apTarget, 0x50); }
static __forceinline NiColor& GetDiffuse(NiDirectionalLight* apLight) { return FieldAt<NiColor>(apLight, 0x12C); }
static __forceinline float GetDimmer(NiDirectionalLight* apLight) { return FieldAt<float>(apLight, 0x144); }
static __forceinline NiPoint3& GetWorldDirection(NiDirectionalLight* apLight) { return FieldAt<NiPoint3>(apLight, 0x170); }
static __forceinline NiTransform& GetWorldTransform(BSGeometry* apGeometry) { return FieldAt<NiTransform>(apGeometry, 0x70); }
static __forceinline unsigned char* GetConstantTable(PixelShaderConstantTable* apTable) { return &FieldAt<unsigned char>(apTable, 0x58); }
static __forceinline float GetHDRScale(ImageSpaceManager* apManager) { return FieldAt<float>(apManager, 0x98); }
static __forceinline BSGraphics::RendererShadowState* GetShadowState(BSGraphics::Context* apContext) {
    return &FieldAt<BSGraphics::RendererShadowState>(apContext, 0x1B70);
}
static __forceinline unsigned int& StateUpdateFlags(BSGraphics::RendererShadowState* apState) { return FieldAt<unsigned int>(apState, 0x0); }
static __forceinline unsigned int& PSSamplerUpdateFlags(BSGraphics::RendererShadowState* apState) { return FieldAt<unsigned int>(apState, 0x18); }
static __forceinline bool& ReadOnlyDepth(BSGraphics::RendererShadowState* apState) { return FieldAt<bool>(apState, 0x28); }

// Filter and address mode of each pixel shader sampler.
struct PSSamplerModes {
    unsigned int eFilterMode[16];
    unsigned int eAddressMode[16];
};
static __forceinline PSSamplerModes& PSSamplers(BSGraphics::RendererShadowState* apState) { return FieldAt<PSSamplerModes>(apState, 0x360); }

extern PixelShaderConstantTable* BSShader_pCurrentPixelShader;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;

static __forceinline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiSlot) {
    unsigned char ucOffset = GetConstantTable(BSShader_pCurrentPixelShader)[auiSlot];
    return ucOffset != 0xFF ? apGroup->pData + ucOffset : DAT_146722240;
}

static __forceinline BSGraphics::RendererShadowState* GetCurrentShadowState() {
    BSGraphics::Context* pContext = BSGraphics_pCurContext;
    if (pContext)
        return GetShadowState(pContext);
    return GetShadowState(BSGraphics_pDefaultContext);
}

static __forceinline DirectX::XMVECTOR Normalize3(DirectX::FXMVECTOR aV) {
    DirectX::XMVECTOR vLengthSq = _mm_mul_ps(aV, aV);
    DirectX::XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    DirectX::XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq, DirectX_g_XMInfinity);
    vResult = _mm_div_ps(aV, vResult);
    vResult = _mm_and_ps(vResult, vZeroMask);
    DirectX::XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
    DirectX::XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
    return _mm_or_ps(vTemp1, vTemp2);
}

class BSLightingShader {
protected:
    enum Space {
        WORLD_SPACE = 0,
        MODEL_SPACE = 1,
        VIEW_SPACE = 2
    };

    static void GeometrySetupConstantDirectionalLight(
        BSGraphics::ConstantGroup* apPerGeometryPS,
        BSRenderPass* apPass,
        DirectX::XMMATRIX& aInvworld,
        Space aeSpace);
};

// src: PC_PDB_2019 0x14289eaf0
void BSLightingShader::GeometrySetupConstantDirectionalLight(
    BSGraphics::ConstantGroup* apPerGeometryPS,
    BSRenderPass* apPass,
    DirectX::XMMATRIX& aInvworld,
    Space aeSpace)
{
    using namespace DirectX;

    XMMATRIX kxfer;
    float fsplitdistances[4];
    BSLight* pLight = *apPass->ppSceneLights;
    NiDirectionalLight* pNiLight = GetNiLight(pLight);

    float* pShadowFlag = GetPSConstant(apPerGeometryPS, 13);
    *pShadowFlag = pLight->GetIsShadowLight() ? 1.0f : 0.0f;

    float* pColor = GetPSConstant(apPerGeometryPS, 3);
    NiColor kColor;
    kColor.r = powf(GetDiffuse(pNiLight).r, 2.2f);
    kColor.g = powf(GetDiffuse(pNiLight).g, 2.2f);
    kColor.b = powf(GetDiffuse(pNiLight).b, 2.2f);
    float fScale = GetHDRScale(ImageSpaceManager_pInstance) * GetDimmer(pNiLight);
    kColor.r *= fScale;
    kColor.g *= fScale;
    kColor.b *= fScale;
    pColor[0] = kColor.r;
    pColor[1] = kColor.g;
    pColor[2] = kColor.b;

    float* pDirection = GetPSConstant(apPerGeometryPS, 2);
    XMVECTOR vDir = XMVectorNegate(XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&GetWorldDirection(pNiLight))));
    if (aeSpace == MODEL_SPACE) {
        XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(pDirection), Normalize3(XMVector3TransformNormal(vDir, aInvworld)));
    } else {
        XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(pDirection), Normalize3(vDir));
    }

    if ((*apPass->ppSceneLights)->GetIsShadowLight()) {
        BSLight* pShadowLight = *apPass->ppSceneLights;
        int iDepthIndex = GetTargetIndex(GetDepthTarget(pShadowLight));
        float* pShadowParams = GetPSConstant(apPerGeometryPS, 15);
        pShadowParams[0] = GetDepthBias(pShadowLight) * 0.00025f * BSShadowLight_fDepthBiasScale;
        pShadowParams[1] = GetDepthBias(pShadowLight) * 0.00025f * 0.6333333f * BSShadowLight_fSecondSplitBiasScale;
        const BSGraphics::DepthStencilTargetData& rTarget = BSGraphics_gRenderTargetManager.DepthStencilTargets[iDepthIndex];
        unsigned int uiWidth = rTarget.uiWidth;
        unsigned int uiHeight = rTarget.uiHeight;
        pShadowParams[2] = 1.0f / static_cast<float>(uiWidth);
        pShadowParams[3] = 1.0f / static_cast<float>(uiHeight);

        float* pTransforms = GetPSConstant(apPerGeometryPS, 16);
        for (unsigned int i = 0; i < GetSplitCount(pShadowLight); ++i) {
            float* pDst = pTransforms + i * 12;
            pShadowLight->GetProjection(i, kxfer);
            const NiTransform& rWorld = GetWorldTransform(apPass->pGeometry);
            XMMATRIX mLightProj = XMLoadFloat4x4A(reinterpret_cast<const XMFLOAT4X4A*>(&kxfer));
            __m128 vTransScale = _mm_load_ps(&rWorld.m_Translate.x);
            __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, _MM_SHUFFLE(3, 3, 3, 3));
            vTransScale = XMVectorOrInt(XMVectorAndInt(vTransScale, g_XMMask3), g_XMIdentityR3);
            XMMATRIX mWorld;
            mWorld.r[0] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[0].m_pt), vScale);
            mWorld.r[1] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[1].m_pt), vScale);
            mWorld.r[2] = _mm_mul_ps(_mm_load_ps(rWorld.m_Rotate.m_pEntry[2].m_pt), vScale);
            mWorld.r[3] = vTransScale;
            XMMATRIX mProj = XMMatrixMultiplyTranspose(mWorld, mLightProj);
            _mm_storeu_ps(pDst, mProj.r[0]);
            _mm_storeu_ps(pDst + 4, mProj.r[1]);
            _mm_storeu_ps(pDst + 8, mProj.r[2]);
        }

        if (pShadowLight->HasSplitDistances()) {
            fsplitdistances[0] = 0.0f;
            fsplitdistances[1] = 0.0f;
            fsplitdistances[2] = 0.0f;
            fsplitdistances[3] = 0.0f;
            unsigned int uiSplitCount = GetSplitCount(pShadowLight);
            unsigned int i = 0;
            for (; i < uiSplitCount; ++i)
                fsplitdistances[i] = GetSplitDistances(pShadowLight)[i];
            for (; i < 4; ++i)
                fsplitdistances[i] = fsplitdistances[i - 1];

            unsigned char ucSplitOffset = GetConstantTable(BSShader_pCurrentPixelShader)[17];
            if (ucSplitOffset != 0xFF) {
                float* pDest = apPerGeometryPS->pData + ucSplitOffset;
                pDest[0] = fsplitdistances[0];
                pDest[1] = fsplitdistances[1];
                pDest[2] = fsplitdistances[2];
                pDest[3] = fsplitdistances[3];
            }
        }

        BSGraphics_gRenderTargetManager.SetTextureDepth(14, iDepthIndex);
        {
            BSGraphics::RendererShadowState* pState = GetCurrentShadowState();
            unsigned int* __restrict pFlags = &PSSamplerUpdateFlags(pState);
            unsigned int* __restrict pFilter = &PSSamplers(pState).eFilterMode[14];
            if (*pFilter != 0) {
                *pFilter = 0;
                *pFlags |= 0x4000;
            }
            if (PSSamplers(pState).eAddressMode[14] != 0) {
                *pFlags |= 0x4000;
                PSSamplers(pState).eAddressMode[14] = 0;
            }
        }

        BSGraphics_gRenderTargetManager.SetTextureDepth(8, iDepthIndex);
        {
            BSGraphics::RendererShadowState* pState = GetCurrentShadowState();
            if (PSSamplers(pState).eFilterMode[8] != 0) {
                PSSamplerUpdateFlags(pState) |= 0x100;
                PSSamplers(pState).eFilterMode[8] = 0;
            }
            if (PSSamplers(pState).eAddressMode[8] != 4) {
                PSSamplerUpdateFlags(pState) |= 0x100;
                PSSamplers(pState).eAddressMode[8] = 4;
            }
        }
    }

    BSGraphics::Context* pContext = BSGraphics_pCurContext;
    if (pContext) {
        ReadOnlyDepth(GetShadowState(pContext)) = false;
        StateUpdateFlags(GetShadowState(pContext)) |= 1;
    } else {
        BSGraphics::Context* pMain = BSGraphics_pDefaultContext;
        StateUpdateFlags(GetShadowState(pMain)) |= 1;
        ReadOnlyDepth(GetShadowState(pMain)) = false;
    }
}
}   // namespace f4m_14289eaf0

// @f4 0x14289f350
// BSLightingShader::GeometrySetupConstantDirectionalAmbientLight   bslightingshader.cpp:1007
namespace f4m_14289f360 {
namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: __declspec(align(16)) NiPoint4 m_pEntry[3]; };

struct AmbientMatrix
{
    __declspec(align(16)) float m[4][4];
};

struct PixelShaderLayout
{
    unsigned char pad5c[0x5c];
    unsigned char ambientOffset;
};

extern "C"
{
    extern PixelShaderLayout* BSShader_pCurrentPixelShader;
    extern AmbientMatrix DAT_146721c30;
    extern float DAT_142c48d60;
}

class BSLightingShader
{
public:
    enum Space
    {
        SPACE_WORLD = 0,
        SPACE_MODEL = 1
    };

private:
    static void GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace);
};

// src: PC_PDB_2019 0x14289f360
void BSLightingShader::GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace)
{
    unsigned char slotByte = BSShader_pCurrentPixelShader->ambientOffset;
    if (slotByte == 0xff)
        return;
    size_t slot = slotByte;

    float* output = apPerGeometryPS->pData;
    AmbientMatrix const* source = &DAT_146721c30;
    AmbientMatrix modelToColor;

    modelToColor.m[3][3] = DAT_142c48d60;

    if (aeSpace == SPACE_MODEL)
    {
        __m128 v0 = _mm_load_ps(&aModelToWorld.m_pEntry[0].x);
        __m128 v1 = _mm_load_ps(&aModelToWorld.m_pEntry[1].x);

        __m128 col0 = _mm_load_ps(source->m[0]);
        __m128 col1 = _mm_load_ps(source->m[1]);
        __m128 col2 = _mm_load_ps(source->m[2]);

        // r0: a0 = shuffle(v0,0)*col0
        __m128 a0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x00), col0);
        // r0: b0 = shuffle(v0,0x55)*col1
        __m128 b0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x55), col1);
        // r0: c0 = shuffle(v0,0xaa)*col2
        __m128 c0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0xaa), col2);
        // r0 result
        __m128 r0 = _mm_add_ps(_mm_add_ps(b0, a0), c0);

        // r1: a1 = shuffle(v1,0)*col0
        __m128 a1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x00), col0);
        // r1: b1 = shuffle(v1,0x55)*col1
        __m128 b1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x55), col1);
        // r1: c1 = shuffle(v1,0xaa)*col2
        __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0xaa), col2);
        __m128 r1 = _mm_add_ps(_mm_add_ps(b1, a1), c1);

        // r2
        __m128 v2 = _mm_load_ps(&aModelToWorld.m_pEntry[2].x);
        __m128 a2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x00), col0);
        __m128 b2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x55), col1);
        __m128 c2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0xaa), col2);
        __m128 r2 = _mm_add_ps(_mm_add_ps(b2, a2), c2);

        _mm_store_ss(&modelToColor.m[0][0], r0);
        _mm_store_ss(&modelToColor.m[0][1], _mm_shuffle_ps(r0, r0, 0x55));
        _mm_store_ss(&modelToColor.m[0][2], _mm_shuffle_ps(r0, r0, 0xaa));
        _mm_store_ss(&modelToColor.m[0][3], _mm_shuffle_ps(r0, r0, 0xff));

        _mm_store_ss(&modelToColor.m[1][0], r1);
        _mm_store_ss(&modelToColor.m[1][1], _mm_shuffle_ps(r1, r1, 0x55));
        _mm_store_ss(&modelToColor.m[1][2], _mm_shuffle_ps(r1, r1, 0xaa));
        _mm_store_ss(&modelToColor.m[1][3], _mm_shuffle_ps(r1, r1, 0xff));

        _mm_store_ss(&modelToColor.m[2][0], r2);
        _mm_store_ss(&modelToColor.m[2][1], _mm_shuffle_ps(r2, r2, 0x55));
        float t0 = source->m[3][0];
        _mm_store_ss(&modelToColor.m[2][2], _mm_shuffle_ps(r2, r2, 0xaa));
        float t1 = source->m[3][1];
        modelToColor.m[3][0] = t0;
        float t2 = source->m[3][2];
        modelToColor.m[3][1] = t1;
        float r2w = _mm_cvtss_f32(_mm_shuffle_ps(r2, r2, 0xff));
        modelToColor.m[2][3] = r2w;
        modelToColor.m[3][2] = t2;
        source = &modelToColor;
    }

    float* dest = output + slot;
    dest[0] = source->m[0][0];
    dest[1] = source->m[1][0];
    dest[2] = source->m[2][0];
    dest[3] = source->m[3][0];
    dest[4] = source->m[0][1];
    dest[5] = source->m[1][1];
    dest[6] = source->m[2][1];
    dest[7] = source->m[3][1];
    dest[8] = source->m[0][2];
    dest[9] = source->m[1][2];
    dest[10] = source->m[2][2];
    dest[11] = source->m[3][2];
}
}   // namespace f4m_14289f360

// @f4 0x14289f540
// BSLightingShader::GeometrySetupConstantPointLights   bslightingshader.cpp:1049
namespace f4m_14289f550 {
extern "C" float powf(float, float);

struct LightVector {
    float x, y, z;
    LightVector operator-(const LightVector &v) const {
        LightVector result = {x - v.x, y - v.y, z - v.z};
        return result;
    }
};
struct LightConstant {
    LightVector xyz;
    float w;
};
struct LightMatrix {
    __m128 rows[4];
    __m128 project(const LightVector &p) const {
        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y)), _mm_load_ss(&p.z));
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 h = _mm_add_ps(_mm_add_ps(_mm_add_ps(z, rows[3]), y), x);
        return _mm_div_ps(h, _mm_shuffle_ps(h, h, 0xff));
    }
    static void store(LightVector &out, __m128 h) {
        _mm_store_ss(&out.x, h);
        _mm_store_ss(&out.y, _mm_shuffle_ps(h, h, 0x55));
        _mm_store_ss(&out.z, _mm_shuffle_ps(h, h, 0xaa));
    }
};
struct PointLightShape {
    char sceneData[0xa0];
    LightVector position;
    char lightState[0x12c - 0xac];
    LightVector color;
    float radius, properties[2], intensity;
};
struct ShaderPointLight {
    char sceneState[0x10];
    float fade;
    char lightState[0xb8 - 0x14];
    PointLightShape *shape;
};
struct LightPass {
    char passData[0x30];
    ShaderPointLight **lights;
};
struct LightSlotLayout {
    char shaderData[0x58];
    unsigned char position, color;
};
extern LightSlotLayout *BSShader_pCurrentPixelShader;
extern LightConstant DAT_146722240[];
struct LightConstantGroup {
    void *buffer;
    float *data;
    LightConstant *slot(unsigned char offset) const {
        return offset != 255 ? reinterpret_cast<LightConstant *>(data + offset) : DAT_146722240;
    }
};
struct LightShaderManager;
extern LightShaderManager BSGraphics_gRenderer;
extern const LightVector &BSGraphics_Renderer_QPosAdjust(LightShaderManager *);
extern LightVector DAT_146721d00;

void BSLightingShader_GeometrySetupConstantPointLights(LightConstantGroup *group, const LightPass *pass, const LightMatrix &matrix,
                   int count, int, float scale, int space) {
    LightConstant *colors = group->slot(BSShader_pCurrentPixelShader->color);
    LightConstant *positions = group->slot(BSShader_pCurrentPixelShader->position);
    const int limit = count < 6 ? count : 6;
    colors[0].w = float(count);
    for (int i = 0; i < limit; ++i) {
        const ShaderPointLight *light = pass->lights[i + 1];
        const PointLightShape *shape = light->shape;
        LightVector linear = {powf(shape->color.x, 2.2f), powf(shape->color.y, 2.2f),
                              powf(shape->color.z, 2.2f)};
        const float intensity = shape->intensity * light->fade;
        linear.x *= intensity;
        linear.y *= intensity;
        linear.z *= intensity;
        colors[i].xyz.x = linear.x;
        colors[i].xyz.y = linear.y;
        colors[i].xyz.z = linear.z;
        LightVector p = shape->position - DAT_146721d00;
        if (space == 1) {
            __m128 projected = matrix.project(p);
            LightMatrix::store(positions[i].xyz, projected);
            positions[i].w = shape->radius / scale;
        } else {
            const LightVector &eye = BSGraphics_Renderer_QPosAdjust(&BSGraphics_gRenderer);
            p.x -= eye.x;
            p.y -= eye.y;
            p.z -= eye.z;
            positions[i].xyz.x = p.x;
            positions[i].xyz.y = p.y;
            positions[i].xyz.z = p.z;
            positions[i].w = shape->radius;
        }
    }
}
}   // namespace f4m_14289f550

// @f4 0x14289f850
// BSLightingShader::GeometrySetupConstantEyePosition   bslightingshader.cpp:1102
namespace f4m_14289f860 {
// src: PC_PDB_2019 0x14289f860 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts; the renderer's constant lookup and
//      the shadow state's context as brief 021's verified texts have them)

// The game is a release build: its units were compiled with NDEBUG, so the SDK's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, the conversion to __m128, the constructor from __m128, operator-): the point as an SSE
// vector (the fourth lane is not used)
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& v) { _mm_store_ps(&x, v); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (members)
    class ConstantGroup
    {
    public:
        void* pBuffer;  // 00
        float* pData;   // 08
    };

    // src: PDB 1.10.155 (member)
    class VertexShader
    {
    public:
        uint8_t unknown000[0x68];
        unsigned char ConstantTable[32];  // 68
    };

    // src: PDB 1.10.155 (member)
    struct RendererShadowState
    {
        uint8_t unknown000[0x6B0];
        NiPoint3A PosAdjust;  // 6B0
    };

    // src: PDB 1.10.155 (member)
    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

// the static array `tmp` inside Renderer::GetShaderConstantPointer for vertex shaders (src: PDB 1.10.155)
extern float DAT_146722200[];

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    // src: PDB 1.10.155 (GetShaderConstantPointer and its parameters)
    class Renderer
    {
    public:
        // Where a constant of the shader lives in the group's data; a constant the shader does not use lands in a
        // scratch array. The last parameter has no name and is not used, so the call below passes 1 for it, as brief
        // 021's verified text does.
        float* GetShaderConstantPointer(VertexShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return DAT_146722200;
        }
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;       // BSGraphics::gRenderer (src: PDB 1.10.155)
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;  // BSShader::pCurrentVertexShader (src: PDB 1.10.155)

// src: PDB 1.10.155 (member)
class BSShaderAccumulator
{
public:
    uint8_t unknown000[0x570];
    NiPoint3A kEyePosition;  // 570
};

// BSShaderManager::GetCurrentAccumulator (src: PDB 1.10.155), which the shared map does not name
BSShaderAccumulator* BSShaderManager_GetCurrentAccumulator();

// src: PDB 1.10.155 (Space, GeometrySetupConstantEyePosition and its parameters)
class BSLightingShader
{
public:
    enum Space
    {
        WORLDSPACE = 0,
        MODELSPACE = 1
    };

    static void GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup* apPerGeometryVS,
                                                 DirectX::XMMATRIX& aInvworld, Space aeSpace);
};

// The eye position constant of a geometry: the current accumulator's eye, taken into the model's space through its
// inverse world matrix, or, in world space, relative to the renderer's position adjustment.
void BSLightingShader::GeometrySetupConstantEyePosition(BSGraphics::ConstantGroup* apPerGeometryVS,
                                                        DirectX::XMMATRIX& aInvworld, Space aeSpace)
{
    if (aeSpace == MODELSPACE)
    {
        float* pconstant = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, apPerGeometryVS, 3, 1);
        DirectX::XMVECTOR eye = DirectX::XMVector3TransformCoord(BSShaderManager_GetCurrentAccumulator()->kEyePosition, aInvworld);
        DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(pconstant), eye);
    }
    else
    {
        float* pconstant = BSGraphics_gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, apPerGeometryVS, 3, 1);
        NiPoint3A eye = BSShaderManager_GetCurrentAccumulator()->kEyePosition - BSGraphics::GetRendererShadowState().PosAdjust;
        pconstant[0] = eye.x;
        pconstant[1] = eye.y;
        pconstant[2] = eye.z;
    }
}
}   // namespace f4m_14289f860

// @f4 0x14289fa00
// BSLightingShader::MaterialSetupConstantSpecular   bslightingshader.cpp:855
namespace f4m_14289fa10 {
namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiColor
{
public:
    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    NiColor operator*(float fScalar) const
    {
        NiColor kResult(*this);
        kResult.r *= fScalar;
        kResult.g *= fScalar;
        kResult.b *= fScalar;
        return kResult;
    }

    float r;
    float g;
    float b;
};

static inline NiColor SRGBToLinear(const NiColor& akColor)
{
    NiColor kResult;
    kResult.r = powf(akColor.r, 2.2f);
    kResult.g = powf(akColor.g, 2.2f);
    kResult.b = powf(akColor.b, 2.2f);
    return kResult;
}

class BSLightingShaderMaterialBase
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NiColor kSpecularColor;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float fSmoothness;
    float fSpecularColorScale;
};

struct ConstantIndices
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint8_t unk70;
    unsigned char ucSpecularColor;
};

extern ConstantIndices* BSShader_pCurrentPixelShader;

class BSLightingShader
{
protected:
    static void MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat);
};

// src: PC_PDB_2019 0x14289fa10
void BSLightingShader::MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat)
{
    unsigned char ucIndex = BSShader_pCurrentPixelShader->ucSpecularColor;
    if (ucIndex != 0xff)
    {
        float* pData = apPerMaterialGroupPS->pData + ucIndex;
        NiColor kColor;
        kColor = SRGBToLinear(apShaderMat->kSpecularColor);
        *reinterpret_cast<NiColor*>(pData) = kColor * apShaderMat->fSpecularColorScale;
        pData[3] = apShaderMat->fSmoothness;
    }
}
}   // namespace f4m_14289fa10

// @f4 0x14289fb30
// BSLightingShader::GeometrySetupConstantEmit   bslightingshader.cpp:1157
namespace f4m_14289fb40 {
struct ID3D11Buffer;
struct ID3D11PixelShader;

namespace BSGraphics
{
    // src: PC_PDB_2019, constant group layout
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    // src: modding community, shader metadata and constant offset table
    class PixelShader
    {
    public:
        unsigned int id;
        ID3D11PixelShader* shader;
        ConstantGroup constantGroups[3];
        uint8_t constantOffsets[64];
    };
}

// src: modding community, scene object and shader property layouts
class NiTimeController;
class NiExtraData;
class BSRenderPass;
class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;

class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* head;
    };

    float alpha;
    int lastRenderPassState;
    uint64_t flags;
    RenderPassArray renderPasses;
    RenderPassArray debugRenderPasses;
    BSFadeNode* fadeNode;
    BSEffectShaderData* effectData;
    BSShaderMaterial* material;
    unsigned int lastAccumTime;
    float lodFade;
};

// src: modding community, Gamebryo color components
class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019, lighting shader property layout
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    NiColorA kProjectedUVParams;
    NiColorA kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short usStencilRef;
};

extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader; // src: reasoned, current pixel shader
extern NiColor DAT_146722240; // src: PC_PDB_2019, tmp
extern const float DAT_142c5fdb4; // src: reasoned, emissive color exponent

class BSLightingShader
{
protected:
    static void GeometrySetupConstantEmit(
        BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty);
};

// src: PC_PDB_2019 0x14289fb40
void BSLightingShader::GeometrySetupConstantEmit(
    BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty)
{
    const unsigned int emitColorConstant = 7; // src: reasoned, emissive color constant index
    const uint8_t offset = BSShader_pCurrentPixelShader->constantOffsets[emitColorConstant];
    NiColor* destination = offset != UINT8_MAX
        ? reinterpret_cast<NiColor*>(apPerGeometryPS->pData + offset)
        : &DAT_146722240;

    const NiColor& source = *apProperty->pEmitColor;
    // Q14: Preserve the channel as the first operand of the scalar products.
    NiColor color;
    color.g = source.g;
    const float scale = apProperty->fEmitColorScale;
    color.r = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&source.r), _mm_set_ss(scale)));
    color.g = color.g * scale;
    color.r = powf(color.r, DAT_142c5fdb4);
    color.g = powf(color.g, DAT_142c5fdb4);
    color.b = powf(source.b * scale, DAT_142c5fdb4);
    *destination = color;
}
}   // namespace f4m_14289fb40

// @f4 0x14289fd40
// BSLightingShader::TechniqueSetupConstantHighDetailRange   bslightingshader.cpp:1136
namespace f4m_14289fd50 {
struct ID3D11Buffer;
struct ID3D11VertexShader;

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    struct RendererShadowState
    {
        unsigned char pad00[0x6b0];
        float fPosAdjustX;
        float fPosAdjustY;
    };

    struct RenderContext
    {
        unsigned char pad00[0x1b70];
        RendererShadowState kShadowState;
    };

    namespace Utility
    {
        void CopyNiColorAToFloat(float* apDst, const NiColorA& arSrc);
    }
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;
extern "C" BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern "C" float DAT_146722200[4];
extern "C" float DAT_146721bb4;
extern "C" float DAT_146721bb8;
extern "C" float DAT_146721bbc;
extern "C" float DAT_146721bc0;
extern "C" float DAT_142c494e8;

static inline BSGraphics::RendererShadowState* GetShadowState()
{
    BSGraphics::RenderContext* ctx = BSGraphics_pCurContext;
    if (ctx) {
        return &ctx->kShadowState;
    }
    return &BSGraphics_pDefaultContext->kShadowState;
}

class BSLightingShader
{
protected:
    static void TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS);
};

// src: PC_PDB_2019 0x14289fd50
void BSLightingShader::TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS)
{
    NiColorA range;
    BSGraphics::RendererShadowState* pState = GetShadowState();
    range.r = DAT_146721bb4 - pState->fPosAdjustX;
    range.g = DAT_146721bb8 - pState->fPosAdjustY;
    range.b = DAT_146721bbc - DAT_142c494e8;
    range.a = DAT_146721bc0 - DAT_142c494e8;

    const unsigned char offset = BSShader_pCurrentVertexShader->ConstantTable[8];
    BSGraphics::Utility::CopyNiColorAToFloat(
        offset != 0xff ? apPerTechniqueVS->pData + offset : DAT_146722200,
        range);
}
}   // namespace f4m_14289fd50

// @f4 0x1428a0030
// BSLightingShader::GeometrySetupConstantProjectedUVData   bslightingshader.cpp:1410
namespace f4m_1428a0040 {
struct ID3D11Buffer;

class NiPoint4 {
public:
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;

    void Set(float red, float green, float blue, float alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    void SetLinear(const NiColorA& gamma)
    {
        const float red = powf(gamma.r, 2.2f);
        const float green = powf(gamma.g, 2.2f);
        const float blue = powf(gamma.b, 2.2f);
        Set(red, green, blue, gamma.a);
    }
};

extern "C" float DAT_146722240[16];

namespace BSGraphics {
struct PixelShader {
    unsigned char stateBeforeProjectedUV[0x62];
    enum Constant { ProjectedUVParams, ProjectedUVColor };
    unsigned char projectedUVOffsets[2];
};
}

extern "C" BSGraphics::PixelShader* BSShader_pCurrentPixelShader;

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetPixelConstant(PixelShader::Constant index) const
    {
        const unsigned char offset = BSShader_pCurrentPixelShader->projectedUVOffsets[index];
        return offset != 0xff ? data + offset : DAT_146722240;
    }

private:
    ID3D11Buffer* buffer;
    float* data;
};
}

class BSMultiIndexTriShape {
    friend class BSLightingShader;

    unsigned char geometryState[0x1cc];
    NiPoint4 projectedUVParams;
    float projectedUVColorParameters[2];
};

class BSLightingShaderProperty {
    friend class BSLightingShader;

    unsigned char propertyState[0x70];
    NiPoint4 projectedUVParams;
    NiColorA projectedUVColor;
};

class BSLightingShader {
protected:
    static void GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants, BSMultiIndexTriShape* geometry,
                                                     BSLightingShaderProperty* property);
};

// src: PC_PDB_2019 0x1428a0040
void BSLightingShader::GeometrySetupConstantProjectedUVData(BSGraphics::ConstantGroup* constants,
                                                           BSMultiIndexTriShape* geometry,
                                                           BSLightingShaderProperty* property)
{
    using BSGraphics::PixelShader;
    float* params = constants->GetPixelConstant(PixelShader::ProjectedUVParams);
    const NiPoint4& point = geometry ? geometry->projectedUVParams : property->projectedUVParams;
    const float scale = 1.0f - point.w;
    params[0] = scale * point.x;
    params[2] = point.z;
    params[3] = scale * point.y + point.w;

    float* color = constants->GetPixelConstant(PixelShader::ProjectedUVColor);
    if (geometry) {
        color[0] = geometry->projectedUVColorParameters[1];
        color[1] = geometry->projectedUVColorParameters[0];
    } else {
        NiColorA converted;
        converted.SetLinear(property->projectedUVColor);
        color[0] = converted.r;
        color[1] = converted.g;
        color[2] = converted.b;
        color[3] = converted.a;
    }
}
}   // namespace f4m_1428a0040

// @f4 0x1428a0420
// BSLightingShader::MaterialSetupVertexConstant   bslightingshader.cpp:1514
namespace f4m_1428a0430 {
// src: PC_PDB_2019 0x1428a0430

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

// Owner of the per-constant slot table; the byte array sits at offset 0x68.
struct ConstantSlotMap {
    unsigned char pad_00[0x68];
    unsigned char slots[256];
};

extern ConstantSlotMap* BSShader_pCurrentVertexShader;
// Fallback write target used when a constant has no slot.
extern NiPoint3 DAT_146722200;

class BSLightingShader {
public:
    static void MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz);
};

void BSLightingShader::MaterialSetupVertexConstant(BSGraphics::ConstantGroup* apGroup, unsigned int uiConstant, NiPoint3 const& xyz)
{
    float z = xyz.z;
    float y = xyz.y;
    float x = xyz.x;
    unsigned char slot = BSShader_pCurrentVertexShader->slots[uiConstant];
    float* dst;
    if (slot != 0xff) {
        dst = apGroup->pData + slot;
    } else {
        dst = &DAT_146722200.x;
    }
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}
}   // namespace f4m_1428a0430

// @f4 0x1428a0480
// BSLightingShader::MaterialSetupVertexConstant   bslightingshader.cpp:1522
namespace f4m_1428a0490 {
struct NiColorA {
    __forceinline NiColorA& operator=(const NiColorA& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};

struct SlotMap {
    uint8_t unk00[0x68];
    uint8_t slots[0x100];
};

extern SlotMap* BSShader_pCurrentVertexShader;
extern NiColorA DAT_146722200;

struct ColorTable {
    void BSLightingShader_MaterialSetupVertexConstant_2(uint32_t slot, const NiColorA& color);

    uint64_t unk00;
    float* colors;
};

// Stores color in the table entry mapped to slot.
void ColorTable::BSLightingShader_MaterialSetupVertexConstant_2(uint32_t slot, const NiColorA& color) {
    float a = color.a;
    float b = color.b;
    float g = color.g;
    float r = color.r;
    uint8_t index = BSShader_pCurrentVertexShader->slots[slot];
    NiColorA* target = index != 0xff ? reinterpret_cast<NiColorA*>(&colors[index]) : &DAT_146722200;
    target->r = r;
    target->g = g;
    target->b = b;
    target->a = a;
}
}   // namespace f4m_1428a0490

// @f4 0x1428a04f0
// BSLightingShader::MaterialSetupTexture   bslightingshader.cpp:1234
namespace f4m_1428a0500 {
struct Source_1428a0500 {
    char pad00[0x3c];
    uint8_t slot;               // 0x3c
};

struct Holder_1428a0500 {
    char pad00[0x38];
    Source_1428a0500* source;   // 0x38
};

struct Params_1428a0500 {
    char pad00[0x70];
    uint32_t value;             // 0x70
};

struct RenderState_1428a0500 {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x360 - 0x1c];
    uint32_t values[32];        // 0x360
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context_1428a0500 {
    char pad[0x1b70];
    RenderState_1428a0500 state;
};

extern __declspec(thread) Context_1428a0500* BSGraphics_pCurContext;
extern Context_1428a0500* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTexture(uint32_t index, Holder_1428a0500* holder, Params_1428a0500* params, bool flag)
{
    uint32_t value = flag ? 0 : params->value;
    Source_1428a0500* source = holder ? holder->source : 0;
    void* pointer = source ? *(void**)source : 0;
    {
        RenderState_1428a0500& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.pointers[index] != pointer)
        {
            s.pointers[index] = pointer;
            s.dirtyA |= 1 << index;
            if (source && s.slots[index] != source->slot)
            {
                s.slots[index] = source->slot;
                s.dirtyB |= 1 << index;
            }
        }
    }
    {
        RenderState_1428a0500& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
        if (s.values[index] != value)
        {
            s.values[index] = value;
            s.dirtyB |= 1 << index;
        }
    }
}
}   // namespace f4m_1428a0500

// @f4 0x1428a05e0
// BSLightingShader::MaterialSetupTextureFilterAniso   bslightingshader.cpp:1241
namespace f4m_1428a05f0 {
struct RenderState_1428a05f0 {
    char pad00[0x18];
    uint32_t dirty;             // 0x18
    char pad1c[0x3a0 - 0x1c];
    uint32_t values[32];        // 0x3a0
};

struct Context_1428a05f0 {
    char pad[0x1b70];
    RenderState_1428a05f0 state;
};

extern __declspec(thread) Context_1428a05f0* BSGraphics_pCurContext;
extern Context_1428a05f0* BSGraphics_pDefaultContext;

void BSLightingShader_MaterialSetupTextureFilterAniso(uint32_t index)
{
    RenderState_1428a05f0& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[index] != 3) {
        s.values[index] = 3;
        s.dirty |= 1 << index;
    }
}
}   // namespace f4m_1428a05f0

// @f4 0x1428a0640
// BSLightingShader::MaterialSetupMultiTextureLandscapeTextures   bslightingshader.cpp:1252
namespace f4m_1428a0650 {
// src: PC_PDB_2019 0x1428a0650 (function name)
// src: PDB 1.10.155 (class, member, parameter, enumerator and helper names, layouts; the bodies of the renderer's
//      inline helpers as brief 021's verified BSDFPrePassShader::SetupMaterial has them)

// Private stand-ins until include/ has the types.

struct ID3D11ShaderResourceView;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSGraphics
{
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;  // 00
        uint8_t unknown008[0x34];
        unsigned char uiMinLOD;             // 3C
    };

    struct RendererShadowState
    {
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

        uint8_t unknown000[0x14];
        int uiPSTextureDirty;                          // 014
        int uiPSTextureStateDirty;                     // 018
        uint8_t unknown01C[0x344];
        TextureAddressMode ePSTextureAddressMode[16];  // 360
        TextureFilterMode ePSTextureFilterMode[16];    // 3A0
        ID3D11ShaderResourceView* pPSTexture[16];      // 3E0
        unsigned int uiPSTextureMinLodMode[16];        // 460
    };

    class Context
    {
    public:
        uint8_t unknown0000[0x1B70];
        RendererShadowState ShadowState;  // 1B70
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    class Renderer
    {
    public:
        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        void SetTextureAddressMode(unsigned int auiStage, TextureAddressMode aeAddrMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture, TextureAddressMode aeMode)
        {
            SetTexture(auiStage, apTexture);
            SetTextureAddressMode(auiStage, aeMode);
        }
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)

class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x38];
    BSGraphics::Texture* pRendererTexture;  // 38
};

class BSLightingShaderMaterialBase
{
public:
    NiTexture* QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture* QNormalTexture() const { return spNormalTexture; }

    uint8_t unknown000[0x48];
    NiPointer<NiTexture> spDiffuseTexture;  // 48
    NiPointer<NiTexture> spNormalTexture;   // 50
    uint8_t unknown058[0x68];
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    NiTexture* QLandscapeDiffuseTexture(unsigned int auiIndex) const { return spLandscapeDiffuseTexture[auiIndex]; }
    NiTexture* QLandscapeNormalTexture(unsigned int auiIndex) const { return spLandscapeNormalTexture[auiIndex]; }
    NiTexture* QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }

    uint8_t unknown0C0[0x4C];
    unsigned int uiNumLandscapeTextures;                // 10C
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];  // 110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];   // 128
    uint8_t unknown140[0x18];
    NiPointer<NiTexture> spLandscapeLODBlendTexture;    // 158
};

class BSShader
{
public:
    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }
};

class BSLightingShader : public BSShader
{
protected:
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat);
};

// Binds a landscape material's textures: the base diffuse and normal textures, the diffuse and normal texture of
// each blended layer (wrapping), and the LOD blend texture when there is one (clamped).
void BSLightingShader::MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape* apShaderMat)
{
    BSGraphics_gRenderer.SetTexture(0, QBSGraphicsTexture(apShaderMat->QDiffuseTexture()));
    BSGraphics_gRenderer.SetTexture(7, QBSGraphicsTexture(apShaderMat->QNormalTexture()));
    for (unsigned int layer = 0; layer < apShaderMat->uiNumLandscapeTextures; ++layer) {
        BSGraphics_gRenderer.SetTexture(layer + 1, QBSGraphicsTexture(apShaderMat->QLandscapeDiffuseTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
        BSGraphics_gRenderer.SetTexture(layer + 8, QBSGraphicsTexture(apShaderMat->QLandscapeNormalTexture(layer)),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    }
    if (apShaderMat->QLandscapeLODBlendTexture())
        BSGraphics_gRenderer.SetTexture(13, QBSGraphicsTexture(apShaderMat->QLandscapeLODBlendTexture()),
                                 BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
}
}   // namespace f4m_1428a0650

// @f4 0x1428a09d0
// BSLightingShader::GetBonesVertexConstant   bslightingshader.cpp:803
namespace f4m_1428a09e0 {
class BSLightingShader;

unsigned int BSLightingShader_GetBonesVertexConstant(const BSLightingShader*)
{
    return 2u;
}
}   // namespace f4m_1428a09e0

// @f4 0x1428a0b90
// <lambda_0b08dc2661326a012b25db657bfa2ce3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428a0ba0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_0b08dc26_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428a0ba0

// @f4 0x1428a0c20
// <lambda_1c0507ebea0fff5fb9abff89538aed7f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428a0c30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1c0507eb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428a0c30

// @f4 0x1428a0c40
// <lambda_1c0507ebea0fff5fb9abff89538aed7f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428a0c50 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_1c0507eb(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428a0c50

// @f4 0x1428a0c70
// BSLightingShader::`scalar deleting destructor'
namespace f4m_1428a0c80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSLightingShader (src: RTTI)
struct BSLightingShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x110];
    char member128[8];
};

// src: RTTI vtable ??_7BSLightingShader@@6B@
extern const void* const DAT_14309aab8[];
// src: RTTI vtable ??_7BSLightingShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309ab28[];
extern void* BSLightingShader_pInstance;
void BSTScatterTableBase_dtor(void* object);
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSLightingShader vtable)
BSLightingShader* BSLightingShader_ScalarDeletingDestructor(BSLightingShader* object, uint32_t flags)
{
    object->vtable = DAT_14309aab8;
    object->vtableBSReloadShaderI = DAT_14309ab28;
    BSLightingShader_pInstance = 0;
    BSTScatterTableBase_dtor(object->member128);
    BSShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428a0c80
