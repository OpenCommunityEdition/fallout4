#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14288bc40
// BSWaterShader::BSWaterShader   bswatershader.cpp:68
namespace f4m_14288bc50 {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* DAT_143099dd8;
extern "C" void* DAT_143099e48;
extern "C" void* BSWaterShader_pInstance;

struct BSWaterShader_14288bc50 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint32_t unk18;
};

extern "C" BSWaterShader_14288bc50* BSWaterShader_ctor(BSWaterShader_14288bc50* self)
{
    BSShader_ctor(self, "Water");
    self->vtable = &DAT_143099dd8;
    self->unk18 = 0xA;
    self->vtable10 = &DAT_143099e48;
    BSWaterShader_pInstance = self;
    return self;
}
}   // namespace f4m_14288bc50

// @f4 0x14288bcc0
// BSWaterShader::RestoreTechnique   bswatershader.cpp:292
namespace f4m_14288bcd0 {
struct WaterRenderState {
    unsigned dirty, stageMasks[4], vertexViewsDirty;
    char pipelineData[0xa8 - 0x18];
    unsigned depthMode, stencilMode, stencilState, stencilReference;
    unsigned rasterState, cullMode, depthBias, rasterOptions;
    unsigned blendMode, blendOptions, writeMode;
    char textureState[0x3e0 - 0xd4];
    void *vertexViews[16];
};
struct WaterRenderContext {
    char rendererData[0x1b70];
    WaterRenderState state;
};
extern __declspec(thread) WaterRenderContext *BSGraphics_pCurContext;
extern WaterRenderContext *BSGraphics_pDefaultContext;

static inline WaterRenderState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void clearTexture(unsigned slot) {
    WaterRenderState &state = currentState();
    if (state.vertexViews[slot]) {
        state.vertexViewsDirty |= 1u << slot;
        state.vertexViews[slot] = 0;
    }
}
static inline void resetBlend() {
    WaterRenderState &state = currentState();
    if (state.blendMode != 0) {
        state.dirty |= 16;
        state.blendMode = 0;
    }
}
static inline void resetWriteMode() {
    WaterRenderState &state = currentState();
    if (state.writeMode != 1) {
        state.dirty |= 16;
        state.writeMode = 1;
    }
}
static inline unsigned specularLights(unsigned pass) {
    unsigned mode = (pass >> 13) & 15;
    return mode < 8 ? mode : 0;
}
enum WaterPassFlags {
    Reflection = 4, Depth = 16, Va = 128, ScreenSpaceReflection = 512
};

struct BSWaterShader {
    char shaderState[0x114];
    unsigned technique;
    virtual void RestoreTechnique(unsigned pass);
};
extern void BSShader_EndTechnique(BSWaterShader *);

// src: RTTI BSWaterShader, slot 3 of BSShader
void BSWaterShader::RestoreTechnique(unsigned pass) {
    unsigned techniqueMode = (pass >> 13) & 15;
    WaterRenderState &raster = currentState();
    if (raster.cullMode != 1) {
        raster.dirty |= 8;
        raster.cullMode = 1;
    }
    WaterRenderState &stencil = currentState();
    if (stencil.stencilMode != 0 || stencil.stencilReference != 255) {
        stencil.dirty |= 4;
        stencil.stencilMode = 0;
        stencil.stencilReference = 255;
    }
    unsigned specular = specularLights(pass);
    if (specular != 0)
        resetBlend();
    if (techniqueMode == 12) {
        resetWriteMode();
        resetBlend();
    } else if (techniqueMode == 9 || techniqueMode == 10) {
        WaterRenderState &depth = currentState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
    }
    if (technique & Reflection) {
        clearTexture(0);
        clearTexture(3);
        clearTexture(9);
        clearTexture(10);
    } else if (technique & ScreenSpaceReflection) {
        resetBlend();
        resetWriteMode();
    }
    bool clearDepthTexture = !(pass & Reflection) && (pass & ScreenSpaceReflection);
    if (((technique & Depth) && (technique & ~static_cast<unsigned>(Va))) || clearDepthTexture)
        clearTexture(7);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_14288bcd0

// @f4 0x14288c840
// BSWaterShader::SetupMaterial   bswatershader.cpp:353
namespace f4m_14288c850 {
struct WaterColor {
    float r, g, b, a;

    WaterColor operator*(const WaterColor &other) const {
        WaterColor result = *this;
        result.r *= other.r;
        result.g *= other.g;
        result.b *= other.b;
        result.a *= other.a;
        return result;
    }
};

struct BSShaderMaterial {
    char materialState[0x58];
};
struct BSWaterShaderMaterial : BSShaderMaterial {
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters;
};
struct BSWaterShader {
    char shaderState[0x11c];
    unsigned technique;
    void SetupMaterial(const BSShaderMaterial *material);
};
struct WaterLayout {
    unsigned char shaderData[0x58];
    unsigned char offsets[0x18];
};
struct ConstantGroup {
    void *buffer;
    float *data;
    WaterColor &at(unsigned char offset) {
        return *reinterpret_cast<WaterColor *>(data + offset);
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
    long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(DeviceContext *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
    DeviceMethods *methods;
};
struct WaterBindings {
    char pipelineState[0x628];
    void *vertex;
    void *otherVertexBuffers[2];
    void *pixel;
};
struct WaterRenderer {
    char rendererData[0x1b70];
    WaterBindings bindings;
};
struct ShaderManager;
extern ShaderManager BSGraphics_gRenderer;
extern WaterRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) WaterRenderer *BSGraphics_pCurContext;
extern WaterLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern WaterColor DAT_146722240, BSWaterShaderProperty_WaterColorMult;
extern WaterColor BSWaterShader_HorizonSkyColor, BSWaterShader_LowerSkyColor, BSWaterShader_UpperSkyColor, BSWaterShader_WorldSpaceDeepWaterColor;
extern bool BSWaterShader_bUnderWater;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer(WaterRenderer *, WaterLayout *, unsigned);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup(ShaderManager *, WaterLayout *, unsigned);
extern void BSGraphics_Renderer_FlushConstantGroup(ShaderManager *, ConstantGroup *, ConstantGroup *);

static inline WaterBindings &currentBindings() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}
static inline void copyConstant(ConstantGroup &group, unsigned char slot, const WaterColor &value) {
    if (slot != 255)
        group.at(slot) = value;
}

// src: RTTI BSWaterShader, slot 4 of BSShader
void BSWaterShader::SetupMaterial(const BSShaderMaterial *material) {
    const BSWaterShaderMaterial &water = *static_cast<const BSWaterShaderMaterial *>(material);
    unsigned mode = (technique >> 13) & 15;
    bool vertexOnly = false;
    bool usePixel = true;
    if ((technique & (1u << 11)) && !(technique & (1u << 12)))
        usePixel = false;
    if (mode == 9 || mode == 10)
        vertexOnly = true;
    WaterLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 1);
    if (vertex.buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, vertex.buffer, 0, 4, 0, &mapped);
        vertex.data = static_cast<float *>(mapped.data);
    }
    ConstantGroup *pixel = 0;
    if (usePixel)
        pixel = BSGraphics_Renderer_GetShaderConstantGroup(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 1);
    if (!vertexOnly) {
        if (mode != 12) {
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[20], water.textureParameters[0]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[21], water.textureParameters[1]);
            copyConstant(vertex, BSShader_pCurrentVertexShader->offsets[22], water.textureParameters[2]);
            if (BSShader_pCurrentPixelShader->offsets[5] != 255 && BSShader_pCurrentPixelShader->offsets[6] != 255 && usePixel) {
                unsigned char second = BSShader_pCurrentPixelShader->offsets[5];
                unsigned char third = BSShader_pCurrentPixelShader->offsets[6];
                unsigned char first = BSShader_pCurrentPixelShader->offsets[4];
                WaterColor &lo = first != 255 ? pixel->at(first) : DAT_146722240;
                WaterColor &mid = pixel->at(second);
                WaterColor &hi = pixel->at(third);
                if (technique & 32) {
                    lo = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    mid = water.reflection * BSWaterShaderProperty_WaterColorMult;
                    hi = water.reflection * BSWaterShaderProperty_WaterColorMult;
                } else {
                    lo = BSWaterShader_HorizonSkyColor;
                    mid = BSWaterShader_LowerSkyColor;
                    hi = BSWaterShader_UpperSkyColor;
                }
            }
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[12];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.surface;
            slot = BSShader_pCurrentPixelShader->offsets[22];
            if (slot != 255 && usePixel)
                pixel->at(slot) = water.depthParameters;
        }
        if (usePixel) {
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[18], water.waveParameters[0]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[19], water.waveParameters[1]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[20], water.waveParameters[2]);
            copyConstant(*pixel, BSShader_pCurrentPixelShader->offsets[21], water.waveParameters[3]);
            unsigned char slot = BSShader_pCurrentPixelShader->offsets[1];
            if (slot != 255) {
                WaterColor &color = pixel->at(slot);
                if (BSWaterShader_bUnderWater)
                    color = water.alternateShallow * BSWaterShaderProperty_WaterColorMult;
                else
                    color = water.shallow * BSWaterShaderProperty_WaterColorMult;
            }
            slot = BSShader_pCurrentPixelShader->offsets[2];
            if (slot != 255)
                pixel->at(slot) = water.deep * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[3];
            if (slot != 255)
                pixel->at(slot) = BSWaterShader_WorldSpaceDeepWaterColor * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[7];
            if (slot != 255)
                pixel->at(slot) = water.refraction * BSWaterShaderProperty_WaterColorMult;
            slot = BSShader_pCurrentPixelShader->offsets[8];
            if (slot != 255)
                pixel->at(slot) = water.specular * BSWaterShaderProperty_WaterColorMult;
        }
    }
    if (usePixel && !vertexOnly) {
        BSGraphics_Renderer_FlushConstantGroup(&BSGraphics_gRenderer, &vertex, pixel);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
        if (pixel->buffer != state.pixel) {
            BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 1, 1, &pixel->buffer);
            state.pixel = pixel->buffer;
        }
    } else {
        BSGraphics_CheckCurrentThread();
        if (vertex.buffer)
            BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex.buffer, 0);
        BSGraphics_CheckCurrentThread();
        WaterBindings &state = currentBindings();
        if (vertex.buffer != state.vertex) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 1, 1, &vertex.buffer);
            state.vertex = vertex.buffer;
        }
    }
}
}   // namespace f4m_14288c850

// @f4 0x14288d0e0
// BSWaterShader::RestoreMaterial   bswatershader.cpp:503
namespace f4m_14288d0f0 {
class BSShaderMaterial;

class BSWaterShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSWaterShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_14288d0f0

// @f4 0x14288e5d0
// BSWaterShader::RestoreGeometry   bswatershader.cpp:822
namespace f4m_14288e5e0 {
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

struct WaterPassData {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x48); }
};

struct BSWaterShader {
    uint32_t& Options() { return RenderField<uint32_t>(this, 0x11c); }
    void BSWaterShader_RestoreGeometry(WaterPassData* pass);
};

void BSWaterShader::BSWaterShader_RestoreGeometry(WaterPassData* pass)
{
    uint32_t flags = pass->Flags();
    uint32_t options = Options();
    uint32_t mode = (flags >> 13) & 0xf;
    if ((flags & 0x40) && mode == 9)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((options & 0x90) || (mode - 9) <= 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(7);
    if ((options >> 9) & 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace f4m_14288e5e0

// @f4 0x14288e6e0
// BSWaterShader::GetTechniqueName   bswatershader.cpp:853
namespace f4m_14288e6f0 {
// src: PC_PDB_2019 0x14288e6f0

class BSWaterShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

void BSWaterShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSWater");

    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "NTex");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Va");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Int");
    if (auiTechniqueID & 0x40)
        strcat_s(apBuffer, auiBufferSize, "Disp");
    if (auiTechniqueID & 0x4) {
        if (auiTechniqueID & 0x100)
            strcat_s(apBuffer, auiBufferSize, "Cube");
        else
            strcat_s(apBuffer, auiBufferSize, "Refl");
        if (auiTechniqueID & 0x200)
            strcat_s(apBuffer, auiBufferSize, "SSLR");
    }
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Refr");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Dpth");
    if (auiTechniqueID & 0x1000)
        strcat_s(apBuffer, auiBufferSize, "Underwater");

    unsigned int uiSpecular = (auiTechniqueID >> 13) & 0xF;
    unsigned int uiSpec = uiSpecular < 8 ? uiSpecular : 0;
    if (uiSpec) {
        strcat_s(apBuffer, auiBufferSize, "Specular");
    } else {
        switch (uiSpecular) {
        case 8: strcat_s(apBuffer, auiBufferSize, "LOD"); break;
        case 9: strcat_s(apBuffer, auiBufferSize, "Stencil"); break;
        case 10: strcat_s(apBuffer, auiBufferSize, "StencilDisp"); break;
        case 11: strcat_s(apBuffer, auiBufferSize, "Simple"); break;
        }
    }
}
}   // namespace f4m_14288e6f0

// @f4 0x14288e890
// BSWaterShader::GeometrySetupConstantWorldViewProj   bswatershader.cpp:940
namespace f4m_14288e8a0 {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiplyTranspose(XMMATRIX const& M1, XMMATRIX const& M2);
}

class NiTransform {
public:
    __m128 m_Rotate[3];
    __m128 m_TranslateAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

struct ShaderConstantOffsets {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t worldViewProjOffset;
};

struct RenderState {
    uint8_t unk00[0x6b0];
    __m128 cameraPos;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX viewProj;
};

struct GraphicsContext {
    uint8_t unk00[0x1b70];
    RenderState state;
};

extern ShaderConstantOffsets* BSShader_pCurrentVertexShader;
extern DirectX::XMMATRIX DAT_146722200;
extern GraphicsContext* BSGraphics_pDefaultContext;
extern __declspec(thread) GraphicsContext* BSGraphics_pCurContext;

inline RenderState& GetRenderState() {
    GraphicsContext* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->state : BSGraphics_pDefaultContext->state;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14288e8a0
void BSWaterShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld) {
    uint8_t offset = BSShader_pCurrentVertexShader->worldViewProjOffset;
    DirectX::XMMATRIX* pDest;
    if (offset != 0xFF) {
        pDest = reinterpret_cast<DirectX::XMMATRIX*>(apPerGeometryVS->pData + offset);
    } else {
        pDest = &DAT_146722200;
    }

    __m128 transAndScale = aWorld.m_TranslateAndScale;
    const __m128& camPos = GetRenderState().cameraPos;
    __m128 scale = _mm_shuffle_ps(transAndScale, transAndScale, 0xFF);
    __m128 relPos = _mm_sub_ps(transAndScale, camPos);
    __m128 one = _mm_set1_ps(1.0f);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);
    relPos = _mm_move_ss(relPos, one);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);

    DirectX::XMMATRIX world;
    world.r[1] = _mm_mul_ps(aWorld.m_Rotate[1], scale);
    world.r[0] = _mm_mul_ps(aWorld.m_Rotate[0], scale);
    world.r[3] = relPos;
    world.r[2] = _mm_mul_ps(aWorld.m_Rotate[2], scale);

    *pDest = DirectX::XMMatrixMultiplyTranspose(world, GetRenderState().viewProj);
}
}   // namespace f4m_14288e8a0

// @f4 0x14288e9a0
// BSWaterShader::GeometrySetupConstantTextureProj   bswatershader.cpp:953
namespace f4m_14288e9b0 {
struct ID3D11Buffer;

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

    XMMATRIX() {}

    XMMATRIX(__m128 row0, __m128 row1, __m128 row2, const __m128& row3) {
        r[0] = row0;
        r[1] = row1;
        r[2] = row2;
        r[3] = row3;
    }

    XMMATRIX& operator=(const XMMATRIX& matrix) {
        r[0] = matrix.r[0];
        r[1] = matrix.r[1];
        r[2] = matrix.r[2];
        r[3] = matrix.r[3];
        return *this;
    }
};

XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& left, const XMMATRIX& right);
}

class NiTransform {
public:
    __m128 rotation[3];
    __m128 translationAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetConstant(unsigned char offset) const { return data + offset; }

private:
    ID3D11Buffer* buffer;
    float* data;
};

struct PixelShader {
    unsigned char stateBeforeConstantOffsets[0x58];
    unsigned char textureProjectionOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeTextureProjection[0xe0];
    DirectX::XMMATRIX textureProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern DirectX::XMMATRIX DAT_146722240;
extern const __m128 DirectX_g_XMOne;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants, const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

// src: PC_PDB_2019 0x14288e9b0
void BSWaterShader::GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants,
                                                      const NiTransform& world)
{
    const unsigned char offset = BSShader_pCurrentPixelShader->textureProjectionOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(constants->GetConstant(offset)) : &DAT_146722240;

    const __m128 translation = world.translationAndScale;
    const __m128& positionAdjust = GetShadowState().positionAdjust;
    const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    relativeTranslation = _mm_move_ss(relativeTranslation, DirectX_g_XMOne);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    DirectX::XMMATRIX worldMatrix;
    worldMatrix.r[1] = _mm_mul_ps(world.rotation[1], scale);
    worldMatrix.r[0] = _mm_mul_ps(world.rotation[0], scale);
    worldMatrix.r[3] = relativeTranslation;
    worldMatrix.r[2] = _mm_mul_ps(world.rotation[2], scale);
    *destination = DirectX::XMMatrixMultiplyTranspose(worldMatrix, GetShadowState().textureProjection);
}
}   // namespace f4m_14288e9b0

// @f4 0x14288eab0
// BSWaterShader::GeometrySetupConstantWorld   bswatershader.cpp:966
namespace f4m_14288eac0 {
namespace DirectX
{
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };

    struct XMMATRIX
    {
        __m128 r[4];
    };

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        __m128 vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));

        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }

    extern const XMVECTORF32 g_XMOne;
}

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct CameraStateData
    {
        uint8_t m_kData[0x6b0];
        __m128 m_vWorldOffset;
    };

    struct RenderTargetState
    {
        uint8_t m_kData[0x1b70];
        CameraStateData m_kCameraState;
    };
}

struct ShaderTechniqueDesc
{
    uint8_t m_kPad[0x69];
    uint8_t m_ucWorldOffset;
};

extern "C" ShaderTechniqueDesc* BSShader_pCurrentVertexShader;
extern "C" __m128 DAT_146722200[3];
extern "C" __declspec(thread) BSGraphics::RenderTargetState* BSGraphics_pCurContext;
extern "C" BSGraphics::RenderTargetState* BSGraphics_pDefaultContext;

class NiTransform
{
public:
    __m128 m_RotateRow0;
    __m128 m_RotateRow1;
    __m128 m_RotateRow2;
    __m128 m_TranslateAndScale;
};

class BSWaterShader
{
protected:
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

static inline BSGraphics::CameraStateData* GetCameraState()
{
    BSGraphics::RenderTargetState* pState = BSGraphics_pCurContext;
    if (pState)
        return &pState->m_kCameraState;
    return &BSGraphics_pDefaultContext->m_kCameraState;
}

// src: PC_PDB_2019 0x14288eac0
void BSWaterShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    uint8_t ucOffset = BSShader_pCurrentVertexShader->m_ucWorldOffset;
    __m128* pDest;
    if (ucOffset != 0xff)
        pDest = reinterpret_cast<__m128*>(apPerGeometryVS->pData + ucOffset);
    else
        pDest = DAT_146722200;

    __m128 vTransScale = aWorld.m_TranslateAndScale;
    BSGraphics::CameraStateData* pCam = GetCameraState();

    __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, 0xff);
    __m128 vTrans = _mm_sub_ps(vTransScale, pCam->m_vWorldOffset);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);
    vTrans = _mm_move_ss(vTrans, DirectX::g_XMOne.v);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);

    DirectX::XMMATRIX mWorld;
    mWorld.r[0] = _mm_mul_ps(aWorld.m_RotateRow0, vScale);
    mWorld.r[1] = _mm_mul_ps(aWorld.m_RotateRow1, vScale);
    mWorld.r[2] = _mm_mul_ps(aWorld.m_RotateRow2, vScale);
    mWorld.r[3] = vTrans;

    DirectX::XMMATRIX mT = DirectX::XMMatrixTranspose(mWorld);
    pDest[0] = mT.r[0];
    pDest[1] = mT.r[1];
    pDest[2] = mT.r[2];
}
}   // namespace f4m_14288eac0

// @f4 0x14288eb80
// BSWaterShader::GetTechniqueCount   bswatershader.cpp:928
namespace f4m_14288eb90 {
int BSWaterShader_GetTechniqueCount(void* self) { return 106496; }
}   // namespace f4m_14288eb90

// @f4 0x14288eb90
// <lambda_a69708c8f190bb813ff08d8084fb8c62>::<lambda_a69708c8f190bb813ff08d8084fb8c62>   bsqueuedresourcecollection.h:216
namespace f4m_14288eba0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_a69708c8_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14288eba0

// @f4 0x14288eba0
// <lambda_a69708c8f190bb813ff08d8084fb8c62>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14288ebb0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a69708c8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14288ebb0

// @f4 0x14288ec30
// <lambda_e6b9693b61b9c8efae8cb106c49be25d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14288ec40 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e6b9693b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14288ec40

// @f4 0x14288ec50
// <lambda_e6b9693b61b9c8efae8cb106c49be25d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14288ec60 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e6b9693b(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14288ec60

// @f4 0x14288ec80
// BSWaterShader::`scalar deleting destructor'
namespace f4m_14288ec90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSWaterShader (src: RTTI)
struct BSWaterShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSWaterShader@@6B@
extern const void* const DAT_143099dd8[];
// src: RTTI vtable ??_7BSWaterShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143099e48[];
extern void* BSWaterShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSWaterShader vtable)
BSWaterShader* BSWaterShader_ScalarDeletingDestructor(BSWaterShader* object, uint32_t flags)
{
    object->vtable = DAT_143099dd8;
    object->vtableBSReloadShaderI = DAT_143099e48;
    BSWaterShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14288ec90

// @f4 0x142b4e370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4e380 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_f(void (*callback)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4e380

// @f4 0x142c0aea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0aeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c0aeb0
