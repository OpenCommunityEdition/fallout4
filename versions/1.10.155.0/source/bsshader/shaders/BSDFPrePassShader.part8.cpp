#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x142861ef0
// BSDFPrePassShader::RestoreTechnique   bsdfprepassshader.cpp:419
namespace f4m_142861f00 {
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

struct BSDFPrePassShader {
    void BSDFPrePassShader_RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSDFPrePassShader* shader);

void BSDFPrePassShader::BSDFPrePassShader_RestoreTechnique(uint32_t technique)
{
    if (technique & 0x1000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateB0() != 0) {
            state.Dirty() |= 4;
            state.StateB0() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        uint32_t mode = DAT_1438c9560;
        if (state.BlendMode() != mode) {
            state.Dirty() |= 4;
            state.BlendMode() = mode;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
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
}   // namespace f4m_142861f00

// @f4 0x142863910
// BSDFPrePassShader::SetupMaterialSecondary   bsdfprepassshader.cpp:669
namespace f4m_142863920 {
struct TextureResource {
    void *view;
    unsigned char resourceData[0x34];
    unsigned char minimumLod;
};

struct SourceTexture {
    unsigned char textureData[0x38];
    TextureResource *resource;
};

struct MaterialTextures {
    unsigned char materialData[0x48];
    SourceTexture *slot9;
    SourceTexture *slot10;
    SourceTexture *otherTexture;
    SourceTexture *slot11;
    unsigned char textureData[0x58];
    SourceTexture *slot7;
};

struct TextureStageState {
    unsigned addressMode[16];
    unsigned filterMode[16];
    void *views[16];
    unsigned minimumLod[16];

    void setResource(unsigned slot, const TextureResource *resource, void *view, unsigned &viewsDirty,
                     unsigned &samplersDirty) {
        if (views[slot] != view) {
            viewsDirty |= 1u << slot;
            views[slot] = view;
            if (resource && minimumLod[slot] != resource->minimumLod) {
                minimumLod[slot] = resource->minimumLod;
                samplersDirty |= 1u << slot;
            }
        }
    }

    void setSampler(unsigned slot, unsigned address, unsigned filter, unsigned &dirty) {
        if (addressMode[slot] != address) {
            dirty |= 1u << slot;
            addressMode[slot] = address;
        }
        if (filterMode[slot] != filter) {
            dirty |= 1u << slot;
            filterMode[slot] = filter;
        }
    }
};

struct TexturePipelineState {
    unsigned renderFlags[3];
    unsigned pixelViewsDirty, pixelSamplersDirty;
    unsigned vertexViewsDirty, vertexSamplersDirty;
    unsigned char pipelineData[0x220 - 0x1c];
    TextureStageState pixel;
    TextureStageState vertex;
};

struct ShaderContext {
    unsigned char contextData[0x1b70];
    TexturePipelineState state;
};

extern __declspec(thread) ShaderContext *BSGraphics_pCurContext;
extern ShaderContext *BSGraphics_pDefaultContext;

inline TexturePipelineState &CurrentTextureState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct BSDFPrePassShader {
    unsigned char shaderData[0x118];
    unsigned flags;
    void SetupMaterial(const MaterialTextures *material);
};

// src: RTTI BSDFPrePassShader, material texture bindings in virtual slot 6
void BSDFPrePassShader::SetupMaterial(const MaterialTextures *material) {
    if ((flags & (1u << 21)) || (flags & (1u << 22))) {
        {
            const TextureResource *resource = material->slot9 ? material->slot9->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(9, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(9, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot10 ? material->slot10->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(10, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(10, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot11 ? material->slot11->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(11, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(11, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot7 ? material->slot7->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.pixel.setResource(7, resource, view, bindings.pixelViewsDirty, bindings.pixelSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.pixel.setSampler(7, 3, 1, samplers.pixelSamplersDirty);
        }
    }
}
}   // namespace f4m_142863920

// @f4 0x142867740
// BSDFPrePassShader::RestoreGeometry   bsdfprepassshader.cpp:2294
namespace f4m_142867750 {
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

namespace BSGraphics {
class StructuredBuffer;
class IndexBuffer;
class ByteBuffer;
class Renderer {
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void VSSetBufferSR(unsigned int aSlot, ByteBuffer* apBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_VSSetBufferSR(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);
extern void BSGraphics_Renderer_VSSetBufferSR_2(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);

class BSShaderProperty {
public:
    unsigned char propertyData[0x30];
    unsigned __int64 Flags;
};

class BSRenderPass {
public:
    void* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    void* pGeometry;
    void* pInstanceData;
    unsigned char passState[0x24];
    unsigned char ucPassType;
};

class BSShader {
public:
    virtual ~BSShader();
    unsigned char shaderData[0x110];
};

class BSDFPrePassShader : public BSShader {
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    virtual void RestoreGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x142867750
void BSDFPrePassShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    if ((apCurrentPass->pShaderProperty->Flags & 0x2000000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    if (apCurrentPass->ucPassType == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if ((apCurrentPass->pShaderProperty->Flags & 0x1000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (apCurrentPass->pInstanceData && (uiCurrentTechniqueID & 0x20)) {
        BSGraphics_gRenderer.VSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(5, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(5, 0);
    }
    if ((uiCurrentTechniqueID & (1u << 28)) && (uiCurrentTechniqueID & (1u << 27))) {
        BSGraphics_Renderer_VSSetBufferSR(&BSGraphics_gRenderer, 4, 0);
        BSGraphics_Renderer_VSSetBufferSR_2(&BSGraphics_gRenderer, 6, 0);
        BSGraphics_gRenderer.VSSetBufferSR(7, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(8, 0);
    }
}
}   // namespace f4m_142867750

// @f4 0x142867940
// BSDFPrePassShader::GetTechniqueName   bsdfprepassshader.cpp:2347
namespace f4m_142867950 {
void BSDFPrePassShader_GetTechniqueName(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "PP");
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
    if (flags & (1u << 6))
        strcat_s(name, capacity, "E");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "G");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Lodl");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Tree");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Lodi");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Clm");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Msn");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Glow");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Blnd");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Ms");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "H");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "St");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Th");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Tn");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dm");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "Ps");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Aam");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Llodb");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Gr");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "C");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Cv");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Bt");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Face");
}
}   // namespace f4m_142867950

// @f4 0x142b4cf60
// `anonymous namespace'::`dynamic initializer for 'spBoneTintingMaskTexture''   bsdfprepassshader.cpp:97
namespace f4m_142b4cf70 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_f(void (*callback)());
void destroy_spBoneTintingMaskTexture();

void init_spBoneTintingMaskTexture()
{
    atexit_f(destroy_spBoneTintingMaskTexture);
}
}   // namespace f4m_142b4cf70

// @f4 0x142b4cf70
// `anonymous namespace'::`dynamic initializer for 'spBoneTintingScanTexture''   bsdfprepassshader.cpp:98
namespace f4m_142b4cf80 {
void atexit_f(void (*)());
void destroy_spBoneTintingScanTexture();

void init_spBoneTintingScanTexture()
{
    atexit_f(destroy_spBoneTintingScanTexture);
}
}   // namespace f4m_142b4cf80

// @f4 0x142c0a200
// `anonymous namespace'::`dynamic atexit destructor for 'spBoneTintingMaskTexture''
namespace f4m_142c0a210 {
struct RefObject_142c0a210
{
    virtual ~RefObject_142c0a210();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c0a210* DAT_146723b90;

void destroy_spBoneTintingMaskTexture()
{
    RefObject_142c0a210* object = DAT_146723b90;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c0a210

// @f4 0x142c0a220
// `anonymous namespace'::`dynamic atexit destructor for 'spBoneTintingScanTexture''
namespace f4m_142c0a230 {
struct RefObject_142c0a230
{
    virtual ~RefObject_142c0a230();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c0a230* DAT_146723b98;

void destroy_spBoneTintingScanTexture()
{
    RefObject_142c0a230* object = DAT_146723b98;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c0a230

// @f4 0x142c0a240
// `BSDFPrePassShader::SetupGeometry'::`85'::`dynamic atexit destructor for 'strBoneTintingED''
namespace f4m_142c0a250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strBoneTintingED_f;
void BSFixedString_dtor(void *object);

void SetupGeometry_85_destroy_strBoneTintingED() { BSFixedString_dtor(&strBoneTintingED_f); }
}   // namespace f4m_142c0a250
