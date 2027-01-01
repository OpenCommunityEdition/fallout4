#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x142883b10
// BSFaceCustomizationShader::~BSFaceCustomizationShader   bsfacecustomizationshader.cpp:72
namespace f4m_142883b20 {
class ShaderResource
{
public:
    virtual ~ShaderResource();
    virtual void DeleteThis();
    volatile long references;
};

struct FaceCustomizationShader
{
    const void* const* shaderDispatch;
    uint32_t references;
    const void* const* secondaryDispatch;
    unsigned char shaderState[0x108];
    ShaderResource* resource;
};

extern const void* const DAT_143099588[];
extern const void* const DAT_1430995f8[];
extern FaceCustomizationShader* BSFaceCustomizationShader_pInstance;

void BSShader_dtor(FaceCustomizationShader* shader);

void BSFaceCustomizationShader_dtor(FaceCustomizationShader* shader)
{
    shader->shaderDispatch = DAT_143099588;
    shader->secondaryDispatch = DAT_1430995f8;
    BSFaceCustomizationShader_pInstance = 0;

    ShaderResource* resource = shader->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->DeleteThis();

    BSShader_dtor(shader);
}
}   // namespace f4m_142883b20

// @f4 0x142883b70
// BSFaceCustomizationShader::SetupTechnique   bsfacecustomizationshader.cpp:125
namespace f4m_142883b80 {
struct TextureResource {
  void *view;
  unsigned char resourceData[0x34];
  unsigned char minimumLod;
};

struct TextureStageState {
  unsigned addressMode[16];
  unsigned filterMode[16];
  void *views[16];
  unsigned minimumLod[16];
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

extern TextureResource *BSFaceCustomizationShader_pmaskTexA[5];

inline TexturePipelineState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
inline void updateVertexView(TexturePipelineState &state, unsigned slot,
                             TextureResource *texture, void *view) {
  if (state.vertex.views[slot] != view) {
    state.vertexViewsDirty |= 1u << slot;
    state.vertex.views[slot] = view;
    if (texture && state.vertex.minimumLod[slot] != texture->minimumLod) {
      state.vertex.minimumLod[slot] = texture->minimumLod;
      state.vertexSamplersDirty |= 1u << slot;
    }
  }
}
inline void setVertexSampler(unsigned slot, unsigned addressMode,
                             unsigned filterMode) {
  TexturePipelineState &state = currentState();
  if (state.vertex.addressMode[slot] != addressMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.addressMode[slot] = addressMode;
  }
  if (state.vertex.filterMode[slot] != filterMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.filterMode[slot] = filterMode;
  }
}
extern unsigned BSFaceCustomizationShaderMacros_GetVertexShaderID(unsigned);
extern unsigned BSFaceCustomizationShaderMacros_GetPixelShaderID(unsigned);
struct BSFaceCustomizationShader {
  unsigned char shaderData[0x118];
  unsigned currentTechnique, currentDecl;
  bool SetupTechnique(unsigned technique);
  bool BSShader_BeginTechnique(unsigned vertex, unsigned pixel, unsigned geometry,
                     unsigned flags);
};
// src: RTTI and BSShader virtual slot 2
bool BSFaceCustomizationShader::SetupTechnique(unsigned technique) {
  unsigned vertex = BSFaceCustomizationShaderMacros_GetVertexShaderID(technique);
  unsigned flags = BSFaceCustomizationShaderMacros_GetPixelShaderID(technique);
  bool success = BSShader_BeginTechnique(vertex, 0, 0, flags);
  if (success) {
    currentTechnique = technique;
    currentDecl = 0;
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[0];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 0, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[1];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 1, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[2];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 2, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[3];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 3, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[4];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 4, texture, view);
    }
    setVertexSampler(0, 0, 1);
    setVertexSampler(1, 0, 1);
    setVertexSampler(2, 0, 1);
    setVertexSampler(3, 0, 1);
    setVertexSampler(4, 0, 1);
  }
  return success;
}
}   // namespace f4m_142883b80

// @f4 0x142883f10
// BSFaceCustomizationShader::RestoreTechnique   bsfacecustomizationshader.cpp:169
namespace f4m_142883f20 {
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
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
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

struct BSFaceCustomizationShader {
    void BSFaceCustomizationShader_RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSFaceCustomizationShader* shader);

void BSFaceCustomizationShader::BSFaceCustomizationShader_RestoreTechnique(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    StateOf(BSGraphics_pCurContext).ClearView(0);
    StateOf(BSGraphics_pCurContext).ClearView(1);
    StateOf(BSGraphics_pCurContext).ClearView(2);
    StateOf(BSGraphics_pCurContext).ClearView(3);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142883f20

// @f4 0x142884080
// BSFaceCustomizationShader::SetupMaterial   bsfacecustomizationshader.cpp:191
namespace f4m_142884090 {
class BSShaderMaterial;

class BSFaceCustomizationShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142884090

// @f4 0x142884090
// BSFaceCustomizationShader::RestoreMaterial   bsfacecustomizationshader.cpp:200
namespace f4m_1428840a0 {
class BSShaderMaterial;

class BSFaceCustomizationShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428840a0

// @f4 0x1428840a0
// BSFaceCustomizationShader::SetupGeometry   bsfacecustomizationshader.cpp:207
namespace f4m_1428840b0 {
struct FaceColor {
  float r, g, b, a;
};
struct FaceLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  FaceColor &at(unsigned char offset) {
    return *reinterpret_cast<FaceColor *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct FaceBindings {
  unsigned dirty;
  char blendState[0xcc];
  unsigned blendOption;
  char otherBindings[0x630 - 0xd4];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct FaceRenderer {
  char deviceData[0xa08];
  void *customizationBuffer;
  char otherResources[0x1b50 - 0xa10];
  void *activeCustomization;
  char contextState[0x18];
  FaceBindings bindings;
};

extern FaceRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) FaceRenderer *BSGraphics_pCurContext;
extern FaceLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern FaceColor DAT_146722240, DAT_146722200;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer(FaceRenderer *, FaceLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_2(FaceRenderer *, FaceLayout *, unsigned);

static inline FaceBindings &currentBindings() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}

extern float BSFaceCustomizationShader_uiTextureCount, DAT_14384ff30, DAT_14384ff34;
extern void *BSFaceCustomizationShader_uiTextureFlags, *BSFaceCustomizationShader_fTintColors, *BSFaceCustomizationShader_fBlendMult, *BSFaceCustomizationShader_uiMapIndices;

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.buffer, 0);
}

static inline char *mapBuffer(void *buffer) {
  MappedResource mapped;
  BSGraphics_pContext->methods->Map(BSGraphics_pContext, buffer, 0, 4, 0, &mapped);
  return static_cast<char *>(mapped.data);
}
struct BSFaceCustomizationShader {
  void BSFaceCustomizationShader_SetupGeometry();
};

// src: RTTI BSFaceCustomizationShader, shader geometry override.
void BSFaceCustomizationShader::BSFaceCustomizationShader_SetupGeometry() {
  FaceLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
  mapConstants(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &pixel = *BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, layout, 2);
  mapConstants(pixel);
  unsigned char slot = BSShader_pCurrentVertexShader->offsets[17];
  FaceColor &uv = slot != 255 ? vertex.at(slot) : DAT_146722200;
  uv.r = 1;
  uv.g = 1;
  uv.b = 0;
  uv.a = 0;
  slot = BSShader_pCurrentPixelShader->offsets[0];
  FaceColor &color = slot != 255 ? pixel.at(slot) : DAT_146722240;
  memcpy(&color.r, &BSFaceCustomizationShader_uiTextureCount, sizeof(float));
  memcpy(&color.g, &DAT_14384ff30, sizeof(float));
  memcpy(&color.b, &DAT_14384ff34, sizeof(float));
  BSGraphics_CheckCurrentThread();
  unmapConstants(vertex);
  unmapConstants(pixel);
  BSGraphics_CheckCurrentThread();
  FaceBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  BSGraphics_CheckCurrentThread();
  void *&buffer = BSGraphics_pCurContext->activeCustomization;
  buffer = BSGraphics_pCurContext->customizationBuffer;
  char *data = mapBuffer(buffer);
  memcpy_s(data, 512, BSFaceCustomizationShader_uiTextureFlags, 512);
  memcpy_s(data + 512, 2048, BSFaceCustomizationShader_fTintColors, 2048);
  memcpy_s(data + 2560, 512, BSFaceCustomizationShader_fBlendMult, 512);
  memcpy_s(data + 3072, 2048, BSFaceCustomizationShader_uiMapIndices, 2048);
  BSGraphics_CheckCurrentThread();
  if (buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, buffer, 0);
  BSGraphics_CheckCurrentThread();
  BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 12, 1, &buffer);
  FaceBindings &endState = currentBindings();
  if (endState.blendOption != 2) {
    endState.dirty |= 16;
    endState.blendOption = 2;
  }
}
}   // namespace f4m_1428840b0

// @f4 0x1428843e0
// BSFaceCustomizationShader::RestoreGeometry   bsfacecustomizationshader.cpp:263
namespace f4m_1428843f0 {
class BSRenderPass;

class BSFaceCustomizationShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_1428843f0

// @f4 0x1428843f0
// BSFaceCustomizationShader::GetShaderDeclFromID   bsfacecustomizationshader.cpp:80
namespace f4m_142884400 {
// Returns zero.
int BSFaceCustomizationShader_GetShaderDeclFromID() { return 0; }
}   // namespace f4m_142884400

// @f4 0x142884400
// BSFaceCustomizationShader::GetTechniqueName   bsfacecustomizationshader.cpp:276
namespace f4m_142884410 {
void BSsprintf(void* buffer, uint32_t size, const char* text);

// Writes "BSFaceCustomization" into the buffer.
void BSFaceCustomizationShader_GetTechniqueName(void* unused1, void* unused2, void* buffer, uint32_t size)
{
    BSsprintf(buffer, size, "BSFaceCustomization");
}
}   // namespace f4m_142884410

// @f4 0x142884420
// BSFaceCustomizationShader::GetTechniqueCount   bsfacecustomizationshader.cpp:285
namespace f4m_142884430 {
// mov eax, 1. // src: reasoned name

int BSFaceCustomizationShader_GetTechniqueCount(void)
{
    return 1;
}
}   // namespace f4m_142884430

// @f4 0x142884430
// BSFaceCustomizationShader::`scalar deleting destructor'
namespace f4m_142884440 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_143099588[];extern void* DAT_1430995f8[];extern void* BSFaceCustomizationShader_pInstance;struct Ref{virtual void v0();virtual void DeleteThis();long count;};
struct Object{void* vtable;void* field08;void* secondVtable;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;Ref* ref;void BSShader_dtor();Object* BSFaceCustomizationShader_scalar_deleting_destructor(unsigned);};Object* Object::BSFaceCustomizationShader_scalar_deleting_destructor(unsigned flags){vtable=DAT_143099588;secondVtable=DAT_1430995f8;BSFaceCustomizationShader_pInstance=0;Ref* p=ref;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis();BSShader_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_142884440
