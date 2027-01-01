#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14287abe0
// BSSkyShader::BSSkyShader   bsskyshader.cpp:52
namespace f4m_14287abf0 {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

class BSSkyShader;

extern const void* DAT_1430990c8[];
extern const void* DAT_143099138[];
extern NiColorA NiColorA_BLACK;
extern NiColorA BSSkyShader_pSkyColor;
extern NiColorA DAT_1467329e8;
extern NiColorA DAT_1467329f8;
extern BSSkyShader* BSSkyShader_pInstance;

class BSSkyShader
{
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* vtable10;
    uint32_t unk18;

    BSSkyShader* BSSkyShader_ctor();
    void BSShader_ctor(const char* name);
};

// Builds the sky shader on top of the base shader and resets the shared colours.
BSSkyShader* BSSkyShader::BSSkyShader_ctor()
{
    BSShader_ctor("Sky");
    unk18 = 7;
    vtable = DAT_1430990c8;
    vtable10 = DAT_143099138;
    BSSkyShader_pSkyColor = NiColorA_BLACK;
    DAT_1467329e8 = NiColorA_BLACK;
    DAT_1467329f8 = NiColorA_BLACK;
    BSSkyShader_pInstance = this;
    return this;
}
}   // namespace f4m_14287abf0

// @f4 0x14287acc0
// BSSkyShader::RestoreTechnique   bsskyshader.cpp:189
namespace f4m_14287acd0 {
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

struct BSSkyShader {
    void BSSkyShader_RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSSkyShader* shader);

void BSSkyShader::BSSkyShader_RestoreTechnique(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace f4m_14287acd0

// @f4 0x14287adc0
// BSSkyShader::SetupTechnique   bsskyshader.cpp:105
namespace f4m_14287add0 {
struct SlotMask {
    unsigned value;
    void set(unsigned slot) { value |= 1u << slot; }
};
struct SkyRenderState {
    unsigned dirty;
    unsigned otherDirtyFlags[4];
    SlotMask viewsDirty, samplersDirty;
    unsigned char fixedState[0xa8 - 0x1c];
    unsigned depthMode, stencilMode, stencilState, stencilReference, rasterState, cullMode;
    unsigned depthBias, rasterOptions, blendMode, blendOptions, writeMode;
    unsigned char pipelineState[0x360 - 0xd4];
    unsigned addressMode[16], filterMode[16];
    void* views[16];
    unsigned minimumLod[16];
};
struct SkyRenderer {
    unsigned char contextData[0x1b70];
    SkyRenderState state;
};
struct SkyResource {
    void* view;
    unsigned char descriptor[0x34];
    unsigned char minimumLod;
};
struct SkyTexture {
    unsigned char textureInfo[0x38];
    SkyResource* resource;
};
extern SkyTexture* DAT_146541ff0;
extern SkyRenderer* BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer* BSGraphics_pCurContext;

inline SkyRenderState& currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

inline void setDepthMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}

inline void setDepthBias(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthBias != mode) {
        state.dirty |= 8;
        state.depthBias = mode;
    }
}

inline void setBlendMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.blendMode != mode) {
        state.blendMode = mode;
        state.dirty |= 16;
    }
}

inline void setWriteMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.writeMode != mode) {
        state.writeMode = mode;
        state.dirty |= 16;
    }
}

struct BSSkyShader {
    unsigned char shaderData[0x118];
    unsigned technique;
    bool SetupTechnique(unsigned mode);
};
unsigned BSSkyShaderMacros_GetVertexShaderID(unsigned);
unsigned BSSkyShaderMacros_GetPixelShaderID(unsigned);
bool BSShader_BeginTechnique(BSSkyShader*, unsigned, unsigned, unsigned, unsigned);

// src: RTTI BSSkyShader, shader setup in virtual slot 2.
bool BSSkyShader::SetupTechnique(unsigned mode) {
    unsigned vertex = BSSkyShaderMacros_GetVertexShaderID(mode);
    unsigned pixel = BSSkyShaderMacros_GetPixelShaderID(mode);
    bool success = BSShader_BeginTechnique(this, vertex, 0, 0, pixel);
    if (success) {
        technique = mode;
        setDepthMode(1);
        switch (mode) {
        case 0:
            setWriteMode(0);
            break;
        case 8:
            setDepthMode(0);
            setBlendMode(2);
            break;
        case 2:
            setWriteMode(0);
            setDepthMode(3);
            setDepthBias(5);
            break;
        case 3:
            setBlendMode(2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            setBlendMode(1);
            setDepthBias(4);
            break;
        case 1:
            setBlendMode(0);
            break;
        }
        SkyResource* resource = DAT_146541ff0 ? DAT_146541ff0->resource : 0;
        void* view = resource ? resource->view : 0;
        SkyRenderState& textureState = currentState();
        if (textureState.views[2] != view) {
            textureState.viewsDirty.set(2);
            textureState.views[2] = view;
            if (resource && textureState.minimumLod[2] != resource->minimumLod) {
                textureState.minimumLod[2] = resource->minimumLod;
                textureState.samplersDirty.set(2);
            }
        }
        SkyRenderState& sampler = currentState();
        if (sampler.addressMode[2] != 3) {
            sampler.samplersDirty.set(2);
            sampler.addressMode[2] = 3;
        }
        if (sampler.filterMode[2] != 0) {
            sampler.samplersDirty.set(2);
            sampler.filterMode[2] = 0;
        }
    }
    return success;
}
}   // namespace f4m_14287add0

// @f4 0x14287b120
// BSSkyShader::SetupGeometry   bsskyshader.cpp:206
namespace f4m_14287b130 {
extern "C" float powf(float, float);

struct SkyColor {
    float r, g, b, a;
    SkyColor linear() const {
        SkyColor result = {powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f), a};
        return result;
    }
};
struct SkyMatrix {
    __m128 row[4];
    void storeTransposed3(__m128 *dst) const {
        __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
        SkyMatrix m;
        m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
        m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
        m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
        m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
        _mm_store_ps(dst[0].m128_f32, m.row[0]);
        _mm_store_ps(dst[1].m128_f32, m.row[1]);
        _mm_store_ps(dst[2].m128_f32, m.row[2]);
    }
};
extern const __m128 DirectX_g_XMOne;
struct SkyTransform {
    __m128 rotation[3], translationScale;
    SkyMatrix relativeTo(__m128 origin) const {
        __m128 scale = _mm_shuffle_ps(translationScale, translationScale, 0xff);
        __m128 pos = _mm_sub_ps(translationScale, origin);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        pos = _mm_move_ss(pos, DirectX_g_XMOne);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        __m128 basis0 = _mm_mul_ps(rotation[0], scale);
        __m128 basis1 = _mm_mul_ps(rotation[1], scale);
        __m128 basis2 = _mm_mul_ps(rotation[2], scale);
        SkyMatrix m = {{basis0, basis1, basis2, pos}};
        return m;
    }
};
struct __declspec(align(16)) SceneTransform {
    __m128 rotation[3];
    float x, y, z, scale;
    SceneTransform() : scale(1.0f) {}
    SceneTransform &operator=(const SceneTransform &rhs) {
        rotation[0] = rhs.rotation[0];
        rotation[1] = rhs.rotation[1];
        rotation[2] = rhs.rotation[2];
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
    SkyTransform packed() const {
        SkyTransform t = {{rotation[0], rotation[1], rotation[2]}, _mm_load_ps(&x)};
        return t;
    }
};
struct SkyGeometry {
    char sceneAndLocal[0x70];
    SceneTransform world;
    float worldBound[4];
    SceneTransform previousWorld;
    SceneTransform getWorld() const { return world; }
    SceneTransform getPrevious() const { return previousWorld; }
};
struct SkyTexture {
    char textureInfo[0x38];
    void *rendererTexture;
};
struct SkyProperty {
    char shaderProperty[0x70];
    SkyColor color;
    SkyTexture *base, *blend;
    char textureState[0x10];
    float blendFactor;
    unsigned short layer;
    bool useBlend;
    int type;
};
struct BSRenderPass {
    char linkAndShader[0x10];
    SkyProperty *property;
    SkyGeometry *geometry;
};
struct BSSkyShader {
    char shaderData[0x118];
    unsigned technique;
    void SetupGeometry(BSRenderPass *pass);
};
struct SkySamplerMask {
    unsigned bits;
    void set(unsigned slot) { bits |= 1u << slot; }
};
struct SkyState {
    unsigned dirty;
    char shaderState[0x14];
    SkySamplerMask samplerDirty;
    char renderState[0xc8 - 0x1c];
    unsigned blendMode;
    char textures[0x360 - 0xcc];
    unsigned addressMode[16], filterMode[16];
    char resourceState[0x630 - 0x3e0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    __m128 origin, previousOrigin;
    char cameraMatrices[0x7a0 - 0x6d0];
    SkyMatrix viewProjection;
};
struct SkyRenderer {
    char deviceData[0x1b70];
    SkyState state;
};
struct SkyCamera {
    char cameraData[0x570];
    __m128 position;
};
struct SkySettings {
    char materialData[0x9c];
    float scale;
};
struct SkyLayout {
    unsigned char slots[0x80];
};
struct SkyGroup {
    void *buffer;
    float *data;
};
struct SkyMappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct SkyDevice;
typedef void (*SkyBind)(SkyDevice *, unsigned, unsigned, void *const *);
struct SkyDeviceMethods {
    void *baseMethods[7];
    SkyBind VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(SkyDevice *, void *, unsigned, unsigned, unsigned, SkyMappedResource *);
    void (*Unmap)(SkyDevice *, void *, unsigned);
    SkyBind PSSetConstantBuffers;
};
struct SkyDevice {
    SkyDeviceMethods *methods;
};
struct SkyShaderManager;
struct SkyOffset { float x, y; };
extern SkyOffset BSSkyShader_pCloudTexCoordOffset[], DAT_146722200;
extern SkyShaderManager BSGraphics_gRenderer;
extern SkyRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer *BSGraphics_pCurContext;
extern __declspec(thread) SkyDevice *BSGraphics_pContext;
extern SkyLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern SkyTexture *DAT_146541fc0, *DAT_146542000;
extern SkySettings *ImageSpaceManager_pInstance;
extern SkyColor NiColorA_BLACK, BSSkyShader_pSkyColor, DAT_1467329e8, DAT_1467329f8;
extern void BSGraphics_CheckCurrentThread();
extern SkyGroup *BSGraphics_Context_GetConstantBuffer(SkyRenderer *, SkyLayout *, unsigned);
extern SkyGroup *BSGraphics_Context_GetConstantBuffer_2(SkyRenderer *, SkyLayout *, unsigned);
extern SkyMatrix &DirectX_XMMatrixMultiplyTranspose(SkyMatrix &, const SkyMatrix &, const SkyMatrix &);
extern SkyCamera *BSShaderManager_GetCurrentAccumulator();
extern void BSGraphics_Renderer_SetTexture(SkyShaderManager *, unsigned, void *);
extern void BSGraphics_Renderer_SetTextureMode(SkyShaderManager *, unsigned, unsigned, unsigned);

static inline SkyState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void mapGroup(SkyGroup *group) {
    if (group->buffer) {
        SkyMappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static inline void bindSkyTexture(unsigned slot, SkyTexture *texture) {
    BSGraphics_Renderer_SetTexture(&BSGraphics_gRenderer, slot, texture ? texture->rendererTexture : 0);
}

static inline void storeProjected(SkyMatrix *projected, SkyMatrix value, SkyState &viewState) {
    if (projected) {
        SkyMatrix productStorage;
        const SkyMatrix &product = DirectX_XMMatrixMultiplyTranspose(productStorage, value, viewState.viewProjection);
        *projected = product;
    }
}

static inline void finishSkyState(int type) {
    if (type == 0 || type == 6) {
        SkyState &state = currentState();
        if (state.blendMode != 2) {
            state.blendMode = 2;
            state.dirty |= 16;
        }
    }
}

// src: RTTI BSSkyShader and BSShader virtual slot 7
void BSSkyShader::SetupGeometry(BSRenderPass *pass) {
    SkyLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *vertex = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    mapGroup(vertex);
    layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *pixel = BSGraphics_Context_GetConstantBuffer_2(BSGraphics_pCurContext, layout, 2);
    mapGroup(pixel);
    unsigned mode = technique;
    SceneTransform worldSource, previousSource;
    worldSource = pass->geometry->getWorld();
    previousSource = pass->geometry->getPrevious();
    SkyTransform world = worldSource.packed();
    SkyTransform previous = previousSource.packed();
    SkyProperty *property = pass->property;
    SkyMatrix *projected = 0;
    __m128 *rows = 0;
    __m128 *oldRows = 0;
    if (BSShader_pCurrentVertexShader->slots[0x68] != 255)
        projected = reinterpret_cast<SkyMatrix *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x68]);
    if (BSShader_pCurrentVertexShader->slots[0x69] != 255)
        rows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x69]);
    if (BSShader_pCurrentVertexShader->slots[0x6d] != 255)
        oldRows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x6d]);
    SkyMatrix relative = world.relativeTo(currentState().origin);
    storeProjected(projected, relative, currentState());
    if (rows)
        relative.storeTransposed3(rows);
    if (oldRows)
        previous.relativeTo(currentState().previousOrigin).storeTransposed3(oldRows);
    unsigned char eyeSlot = BSShader_pCurrentVertexShader->slots[0x6b];
    if (eyeSlot != 255) {
        float *eye = vertex->data + eyeSlot;
        const __m128 &origin = currentState().origin;
        __m128 diff = _mm_sub_ps(BSShaderManager_GetCurrentAccumulator()->position, origin);
        eye[0] = diff.m128_f32[0];
        eye[1] = diff.m128_f32[1];
        eye[2] = diff.m128_f32[2];
    }
    int type = property->type;
    unsigned char paramsSlot = BSShader_pCurrentPixelShader->slots[0x58];
    if (paramsSlot != 255) {
        float *params = pixel->data + paramsSlot;
        if (property->type == 3) {
            params[0] = property->blendFactor;
            if (mode == 7 && !property->useBlend)
                params[0] = 1.0f - params[0];
            unsigned char slot = BSShader_pCurrentVertexShader->slots[0x6c];
            SkyOffset &offset = slot != 255 ? *reinterpret_cast<SkyOffset *>(vertex->data + slot) : DAT_146722200;
            offset = BSSkyShader_pCloudTexCoordOffset[property->layer];
        }
        if (type != 6 && type != 1)
            params[1] = ImageSpaceManager_pInstance->scale;
        else
            params[1] = 0.0f;
    }
    unsigned char colorsSlot = BSShader_pCurrentVertexShader->slots[0x6a];
    if (colorsSlot != 255) {
        SkyColor *colors = reinterpret_cast<SkyColor *>(vertex->data + colorsSlot);
        switch (type) {
        case 0: case 1: case 3: case 5: case 6: case 7:
            colors[0] = property->color.linear();
            colors[1] = NiColorA_BLACK;
            colors[2] = NiColorA_BLACK;
            break;
        case 2:
            colors[0] = BSSkyShader_pSkyColor.linear();
            colors[1] = DAT_1467329e8.linear();
            colors[2] = DAT_1467329f8.linear();
            break;
        default:
            colors[0].r = 0.0f;
            colors[0].g = 0.0f;
            colors[0].b = 0.0f;
            colors[0].a = 1.0f;
            colors[1].r = 0.0f;
            colors[1].g = 0.0f;
            colors[1].b = 0.0f;
            colors[2].r = 0.0f;
            colors[2].g = 0.0f;
            colors[2].b = 0.0f;
            break;
        }
    }
    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex->buffer, 0);
    if (pixel->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pixel->buffer, 0);
    BSGraphics_CheckCurrentThread();
    SkyState &bindings = currentState();
    if (vertex->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &vertex->buffer);
        bindings.vertexConstants = vertex->buffer;
    }
    if (pixel->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pixel->buffer);
        bindings.pixelConstants = pixel->buffer;
    }
    bool applyPrimarySampler = false;
    switch (mode) {
    case 0: case 3:
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, DAT_146541fc0);
        applyPrimarySampler = true;
        break;
    case 2: case 4: case 5: case 6: case 8: {
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, DAT_146542000);
        SkyState &state = currentState();
        if (state.addressMode[0] != 3) {
            state.addressMode[0] = 3;
            state.samplerDirty.set(0);
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty.set(0);
            state.filterMode[0] = 1;
        }
        if (mode == 6) {
            SkyTexture *texture = property->blend ? property->blend : property->base;
            if (texture) {
                bindSkyTexture(1, texture);
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, 3, 1);
            }
        }
        break;
    }
    case 7: {
        SkyTexture *texture = property->base;
        if (property->useBlend)
            texture = property->blend;
        if (texture)
            bindSkyTexture(0, texture);
        else
            bindSkyTexture(0, DAT_146542000);
        applyPrimarySampler = true;
        break;
    }
    default:
        finishSkyState(type);
        return;
    }
    if (applyPrimarySampler)
        BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, 3, 1);
    finishSkyState(type);
}
}   // namespace f4m_14287b130

// @f4 0x14287bac0
// BSSkyShader::RestoreGeometry   bsskyshader.cpp:433
namespace f4m_14287bad0 {
extern uint64_t volatile BSGraphics_pDefaultContext;
extern __declspec(thread) bool BSGraphics_pCurContext[];

static __forceinline void Help_1(__int64 v1001)
{
    if ((unsigned int)*(int*)(200 + (char*)(v1001)) != (int)0)
    {
        *(unsigned int*)((char*)(v1001)) |= (unsigned int)16;
        *(int*)((char*)(v1001) + 200u) = (unsigned int)((unsigned int)0);
    }
}

static __forceinline char Cond_1(int v1002)
{
    return v1002 != (unsigned int)0;
}

static inline void Help_2(__int64& v1001, __int64 v1007)
{
    v1001 = (__int64)(v1007 + (__int64)7024);
}

__int64 BSSkyShader_RestoreGeometry(__int64 a0, __int64 a1)
{
    __int64 v1007;
    __int64 v1001;
    v1001 = ((*(__int64*)((char*)((__int64)(a1)) + 0x10)));
    unsigned int v1002 = (unsigned int)((*(int*)((char*)(v1001) + 168)));
    if (Cond_1(v1002))
    {
        if (v1002 != (unsigned int)0x6u)
        {
            goto tail_p2;
        }
    }
    v1007 = (__int64)(((__int64)(*(__int64*)BSGraphics_pCurContext)));
    if (v1007 == (__int64)0)
    {
        v1007 = (__int64)BSGraphics_pDefaultContext;
    }
    Help_2(v1001, v1007);
    Help_1(v1001);
tail_p2:
    return (__int64)((v1001));
}
}   // namespace f4m_14287bad0

// @f4 0x14287bb20
// BSSkyShader::GetTechniqueName   bsskyshader.cpp:453
namespace f4m_14287bb30 {
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);

class BSSkyShader {
public:
    virtual void GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize);
};

// src: reasoned name from the technique name strings; stand-in class declaration
void BSSkyShader::GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize) {
    switch (techniqueID) {
        case 0:
            BSsprintf(buffer, bufferSize, "BSSkySunOcclude");
            break;
        case 8:
            BSsprintf(buffer, bufferSize, "BSSkySunGlare");
            break;
        case 2:
            BSsprintf(buffer, bufferSize, "BSSkyMoonAndStarsMask");
            break;
        case 3:
            BSsprintf(buffer, bufferSize, "BSSkyStars");
            break;
        case 5:
            BSsprintf(buffer, bufferSize, "BSSkyClouds");
            break;
        case 6:
            BSsprintf(buffer, bufferSize, "BSSkyCloudsLerp");
            break;
        case 7:
            BSsprintf(buffer, bufferSize, "BSSkyCloudsFade");
            break;
        case 4:
            BSsprintf(buffer, bufferSize, "BSSkyTexture");
            break;
        case 1:
            BSsprintf(buffer, bufferSize, "BSSky");
            break;
    }
}
}   // namespace f4m_14287bb30

// @f4 0x14287bc20
// BSSkyShader::ResetCloudTexcoordOffsets   bsskyshader.cpp:506
namespace f4m_14287bc30 {
// src: PC_PDB_2019 0x14287bc30

extern volatile __int64 BSSkyShader_pCloudTexCoordOffset[32];

class BSSkyShader
{
public:
	static void ResetCloudTexcoordOffsets();
};

void BSSkyShader::ResetCloudTexcoordOffsets()
{
	for (int i = 0; i < 32; ++i)
	{
		BSSkyShader_pCloudTexCoordOffset[i] = 0;
	}
}
}   // namespace f4m_14287bc30

// @f4 0x14287bc50
// BSSkyShader::GetTechniqueID   bsskyshader.cpp:499
namespace f4m_14287bc60 {
// Returns argument 1 unchanged.
int BSSkyShader_GetTechniqueID(int value) { return value; }
}   // namespace f4m_14287bc60

// @f4 0x14287bc60
// BSSkyShader::GetTechniqueCount   bsskyshader.cpp:493
namespace f4m_14287bc70 {
int BSSkyShader_GetTechniqueCount(void* self) { return 9; }
}   // namespace f4m_14287bc70

// @f4 0x14287bc70
// <lambda_d82c530f9826b5ba461bb15d4b9eb8f2>::<lambda_d82c530f9826b5ba461bb15d4b9eb8f2>   bsqueuedresourcecollection.h:216
namespace f4m_14287bc80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_d82c530f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14287bc80

// @f4 0x14287bc80
// <lambda_d82c530f9826b5ba461bb15d4b9eb8f2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14287bc90 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d82c530f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287bc90

// @f4 0x14287bd10
// <lambda_fdbdf0e6ecfa1b6eb764dc2077d593c0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14287bd20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fdbdf0e6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287bd20

// @f4 0x14287bd30
// <lambda_fdbdf0e6ecfa1b6eb764dc2077d593c0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14287bd40 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_fdbdf0e6(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287bd40

// @f4 0x14287bd60
// BSSkyShader::`scalar deleting destructor'
namespace f4m_14287bd70 {
extern const unsigned char DAT_1430990c8[];
extern const unsigned char DAT_143099138[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* BSSkyShader_pInstance;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);

// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

// BSShader::~BSShader  // src: PDB 1.10.155
extern void BSShader_dtor(void* self);

struct BSSkyShader {
    const void* vftableNiRefObject;     // 0x00 // src: PDB 1.10.155
    char pad08[0x08];                   // 0x08
    const void* vftableBSReloadShaderI; // 0x10 // src: PDB 1.10.155
};

// BSSkyShader::`scalar deleting destructor'  // src: PDB 1.10.155
BSSkyShader* BSSkyShader_scalar_deleting_destructor(BSSkyShader* self, unsigned int flags)
{
    self->vftableNiRefObject = DAT_1430990c8;
    self->vftableBSReloadShaderI = DAT_143099138;
    BSSkyShader_pInstance = nullptr;
    BSShader_dtor(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_14287bd70

// @f4 0x142b4dea0
// `dynamic initializer for 'BSSkyShader::pSkyColor''   bsskyshader.cpp:37
namespace f4m_142b4deb0 {
struct GlobalBlock {
  float f[12];
};

extern GlobalBlock BSSkyShader_pSkyColor;

void init_pSkyColor(void)
{
  BSSkyShader_pSkyColor.f[0] = 0.0f;
  BSSkyShader_pSkyColor.f[1] = 0.0f;
  BSSkyShader_pSkyColor.f[2] = 0.0f;
  BSSkyShader_pSkyColor.f[3] = 0.0f;
  BSSkyShader_pSkyColor.f[4] = 0.0f;
  BSSkyShader_pSkyColor.f[5] = 0.0f;
  BSSkyShader_pSkyColor.f[6] = 0.0f;
  BSSkyShader_pSkyColor.f[7] = 0.0f;
  BSSkyShader_pSkyColor.f[8] = 0.0f;
  BSSkyShader_pSkyColor.f[9] = 0.0f;
  BSSkyShader_pSkyColor.f[10] = 0.0f;
  BSSkyShader_pSkyColor.f[11] = 0.0f;
}
}   // namespace f4m_142b4deb0
