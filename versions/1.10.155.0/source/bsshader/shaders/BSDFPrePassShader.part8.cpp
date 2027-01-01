#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x142861d50
// BSDFPrePassShader::KillSDM   bsdfprepassshader.cpp:2418
namespace f4m_142861d60 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel142861d60 {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

extern Rel142861d60* DAT_146723b90;
extern Rel142861d60* DAT_146723b98;

void BSDFPrePassShader_KillSDM()
{
    Rel142861d60* o = DAT_146723b90;
    if (o) {
        DAT_146723b90 = 0;
        if (_InterlockedDecrement(&o->refc) == 0) {
            o->Slot1();
        }
    }
    Rel142861d60* o2 = DAT_146723b98;
    if (o2) {
        DAT_146723b98 = 0;
        if (_InterlockedDecrement(&o2->refc) == 0) {
            o2->Slot1();
        }
    }
}
}   // namespace f4m_142861d60

// @f4 0x142861db0
// BSDFPrePassShader::InitChargenBoneTintTextures   bsdfprepassshader.cpp:2423
namespace f4m_142861dc0 {
extern void* DAT_1438c95d0;
extern void* DAT_1438c95e8;
extern unsigned char DAT_146723b90[];
extern unsigned char DAT_146723b98[];

void BSShaderManager_GetTexture(void*, bool, void*, int, uint8_t, uint8_t);

void BSDFPrePassShader_InitChargenBoneTintTextures()
{
    BSShaderManager_GetTexture(DAT_1438c95d0, true, DAT_146723b90, 0, 0, 0);
    BSShaderManager_GetTexture(DAT_1438c95e8, true, DAT_146723b98, 0, 0, 0);
}
}   // namespace f4m_142861dc0

// @f4 0x142861e10
// BSDFPrePassShader::FreeChargenBoneTintTextures   bsdfprepassshader.cpp:2429
namespace f4m_142861e20 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

extern RefCounted* DAT_146723b90;
extern RefCounted* DAT_146723b98;

void BSDFPrePassShader_FreeChargenBoneTintTextures()
{
    RefCounted* first = DAT_146723b90;
    if (first != NULL)
    {
        DAT_146723b90 = NULL;
        if (_InterlockedDecrement(&first->refCount) == 0)
            first->unknown008();
    }
    RefCounted* second = DAT_146723b98;
    if (second != NULL)
    {
        DAT_146723b98 = NULL;
        if (_InterlockedDecrement(&second->refCount) == 0)
            second->unknown008();
    }
}
}   // namespace f4m_142861e20

// @f4 0x142861e70
// BSDFPrePassShader::BSDFPrePassShader   bsdfprepassshader.cpp:112
namespace f4m_142861e80 {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* DAT_143098328;
extern "C" void* DAT_143098398;
extern "C" void* BSDFPrePassShader_pInstance;

struct BSDFPrePassShader_142861e80 {
    void* vtable;
    uint64_t unk08;
    void* vtableReload;
    uint32_t unk18;
};

extern "C" BSDFPrePassShader_142861e80* BSDFPrePassShader_ctor(BSDFPrePassShader_142861e80* self)
{
    BSShader_ctor(self, "DFPrepass");
    self->unk18 = 4;
    self->vtable = &DAT_143098328;
    self->vtableReload = &DAT_143098398;
    BSDFPrePassShader_pInstance = self;
    return self;
}
}   // namespace f4m_142861e80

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

// @f4 0x142863900
// BSDFPrePassShader::RestoreMaterial   bsdfprepassshader.cpp:665
namespace f4m_142863910 {
class BSShaderMaterial;

class BSDFPrePassShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFPrePassShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142863910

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

// @f4 0x142867cb0
// BSDFPrePassShader::SetDefaultZMode   bsdfprepassshader.cpp:225
namespace f4m_142867cc0 {
// BSDFPrePassShader_SetDefaultZMode: stores the given 32-bit value in the global DAT_1438c9560.
// src: reasoned (name unknown)
extern uint32_t DAT_1438c9560;

void BSDFPrePassShader_SetDefaultZMode(uint32_t a_value)
{
    DAT_1438c9560 = a_value;
}
}   // namespace f4m_142867cc0

// @f4 0x142867cc0
// BSDFPrePassShader::GetBonesVertexConstant   bsdfprepassshader.cpp:2334
namespace f4m_142867cd0 {
class BSDFPrePassShader;

unsigned int BSDFPrePassShader_GetBonesVertexConstant(const BSDFPrePassShader*)
{
    return 26u;
}
}   // namespace f4m_142867cd0

// @f4 0x142867cd0
// <lambda_b1b998a01ff1ec76d135413c88908b7a>::<lambda_b1b998a01ff1ec76d135413c88908b7a>   bsqueuedresourcecollection.h:216
namespace f4m_142867ce0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_b1b998a0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142867ce0

// @f4 0x142867ce0
// <lambda_b1b998a01ff1ec76d135413c88908b7a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142867cf0 {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    unsigned int pEntry; // src: PDB 1.10.155
};

extern void *DAT_1458d0800;
extern void BSResource_Streamer_RescheduleEntry(void *streamer, BSResource_Entry *entry, unsigned int pEntry);

bool __fastcall lambda_b1b998a0_op_call(  // src: PDB 1.10.155
    const BSResource_RHandleType *handle,
    BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr)
    {
        BSResource_Streamer_RescheduleEntry((void *)((uintptr_t)DAT_1458d0800 + 0x200), v2, handle->pEntry);
    }
    return false;
}
}   // namespace f4m_142867cf0

// @f4 0x142867d70
// <lambda_f86af92058dd0f136f7962dde98144bc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142867d80 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f86af920_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142867d80

// @f4 0x142867d90
// <lambda_f86af92058dd0f136f7962dde98144bc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142867da0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f86af920(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142867da0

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
