#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142805090
// BSImagespaceShaderVLSSliceScatterInterp::Render   bsimagespaceshadervls.h:717
namespace f4m_1428050a0 {
// src: PC_PDB_2019 0x1428050a0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_RenderPassImmediately(uint8_t*, uint32_t, bool);
void BSGraphics_Renderer_SetClearColor(uint8_t*, float, float, float, float);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(uint8_t*, int32_t, int32_t, int32_t, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(uint8_t*);
void BSRenderPass_ctor(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint32_t, uint8_t, uint8_t*);
void BSRenderPass_dtor(uint8_t*);

void BSImagespaceShaderVLSSliceScatterInterp_Render(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t l68[12];
    uint64_t v0;
    uint64_t v1;
    uint32_t t0;
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 0, (int32_t)3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics_gRenderTargetManager);
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v0 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) = 0;
    }
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v1 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) == 0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) != 0xff)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) = 0xff;
        }
    } else {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
        t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v1);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
        ((uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4))[0] = 0xff;
    }
    BSRenderPass_ctor(((uint8_t*)l68), (self - 0x118), 0, a1, 0, (uint8_t)0x0, 0);
    BSBatchRenderer_RenderPassImmediately(((uint8_t*)l68), 0, false);
    BSRenderPass_dtor(((uint8_t*)l68));
}
}   // namespace f4m_1428050a0

// @f4 0x1428051d0
// BSImagespaceShaderVLSSliceScatterRay::Render   bsimagespaceshadervls.h:625
namespace f4m_1428051e0 {
// The per-thread render context type the unit already declares.
struct RenderContext_142808cd0;

// The renderer's cached pipeline state: which parts are dirty and which
// resources the last pass left bound.
struct ShadowState_1428051e0
{
    uint32_t dirtyFlags;        // 0x000
    uint32_t unk004[4];         // 0x004
    uint32_t unk014;            // 0x014
    uint32_t unk018[4];         // 0x018
    uint8_t unk028;             // 0x028
    uint8_t unk029[0x7f];       // 0x029
    uint32_t unk0a8;            // 0x0a8
    uint32_t unk0ac;            // 0x0ac
    uint32_t unk0b0;            // 0x0b0
    uint32_t unk0b4;            // 0x0b4
    uint32_t unk0b8[0xcc];      // 0x0b8
    void* unk3e8;               // 0x3e8
    void* unk3f0;               // 0x3f0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct Context_1428051e0
{
    uint8_t unk0000[0x1b70];
    ShadowState_1428051e0 shadowState;   // 0x1b70
};

// A scoped render pass set up on the stack.
struct RenderPass_1428051e0
{
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint32_t unk48;             // 0x48
    uint32_t unk4c;             // 0x4c
    uint8_t unk50;              // 0x50
    uint8_t unk51[0x0f];        // 0x51
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern RenderContext_142808cd0* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderContext_142808cd0* BSGraphics_pCurContext;

void BSGraphics_Renderer_SetClearColor(void* lock, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* bindings, int index, int slot, int flags, bool apply);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* bindings);
uint32_t BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void* bindings);
void BSGraphics_RenderTargetManager_SetTextureDepth(void* bindings, int index, uint32_t value);
void BSRenderPass_ctor(RenderPass_1428051e0* pass, void* shader, void* geometry, void* depth,
                   int flags, bool lights, void* alphaProperty);
void BSBatchRenderer_RenderPassImmediately(RenderPass_1428051e0* pass, uint32_t target, uint32_t flags);
void BSRenderPass_dtor(RenderPass_1428051e0* pass);

static inline ShadowState_1428051e0* GetShadowState()
{
    Context_1428051e0* context = reinterpret_cast<Context_1428051e0*>(BSGraphics_pCurContext);
    return context != NULL ? &context->shadowState
                           : &reinterpret_cast<Context_1428051e0*>(BSGraphics_pDefaultContext)->shadowState;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

// Sets the two rasterizer values the pass needs together.
static inline void SetShadowStateACB4()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0ac != 12 || state->unk0b4 != 255)
    {
        state->dirtyFlags |= 4;
        state->unk0ac = 12;
        state->unk0b4 = 255;
    }
}

// Releases the first resource the previous pass left bound.
static inline void ClearShadowState3E8()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3e8 != NULL)
    {
        state->unk014 |= 2;
        state->dirtyFlags |= 1;
        state->unk3e8 = NULL;
        state->unk028 = 0;
    }
}

// Releases the second resource the previous pass left bound.
static inline void ClearShadowState3F0()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3f0 != NULL)
    {
        state->unk014 |= 4;
        state->dirtyFlags |= 1;
        state->unk3f0 = NULL;
        state->unk028 = 0;
    }
}

// Sets up and runs the slice-scatter ray imagespace pass (RTTI: slot 1 of
// BSImagespaceShaderVLSSliceScatterRay): the shader state, the two bound
// resources and the pass's own targets.
void BSImagespaceShaderVLSSliceScatterRay_Render(uint8_t* owner, void* geometry)
{
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 9, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    SetShadowStateA8(0);
    SetShadowStateACB4();

    const uint32_t value = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 1, value);
    BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 2, 1);

    RenderPass_1428051e0 pass;
    BSRenderPass_ctor(&pass, owner - 0x118, 0, geometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);

    ClearShadowState3E8();
    ClearShadowState3F0();

    BSRenderPass_dtor(&pass);
}
}   // namespace f4m_1428051e0

// @f4 0x1428053e0
// BSImagespaceShaderVLSSliceStencil::Render   bsimagespaceshadervls.h:303
namespace f4m_1428053f0 {
class BSBatchRenderer;
class BSImagespaceShaderVLSSliceStencil;
class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics {
class RenderTargetManager;
class Renderer;
enum SetRenderTargetMode {};
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, BSGraphics::SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, BSGraphics::SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
};
class Renderer {
public:
    void SetClearColor(float, float, float, float);
    void SetClearStencil(unsigned int);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
};
class BSImagespaceShaderVLSSliceStencil {
public:
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal);
};

extern uint8_t BSGraphics_gRenderTargetManager;
extern int64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderer;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

uint8_t BSRenderPass_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void BSRenderPass_dtor(uint8_t *);

// src: PC_PDB_2019 0x1428053f0
void BSImagespaceShaderVLSSliceStencil::Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeometry;
    uint8_t * a2 = (uint8_t *)__formal;
    int64_t v2;
    uint8_t s68[96];

    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearStencil(0);
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentRenderTarget(0, -1, (BSGraphics::SetRenderTargetMode)(3));
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentDepthStencilTarget(9, (BSGraphics::SetRenderTargetMode)(2), 0, false);
        v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if (*(int *)(v2 + 0xa8) != 0) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xa8) = 0;
    }
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if ((*(int *)(v2 + 0xac) != 1) || (*(int *)(v2 + 0xb4) != 0xff)) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xac) = 1;
        *(uint32_t *)(v2 + 0xb4) = 0xff;
    }
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentViewportDefault();
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    *(uint32_t *)(v2) = *(uint32_t *)(v2) | 2;
    *(uint64_t *)(v2 + 0x90) = 0;
    *(uint32_t *)(v2 + 0x98) = 0x43000000;
    *(uint64_t *)(v2 + 0x9c) = 0x44000000;
    *(uint32_t *)(v2 + 0xa4) = 0x3f800000;
    BSRenderPass_ctor(s68,(uint8_t *)(self + -0x118),(uint8_t *)0x0,(uint8_t *)a1,0, '\0',(uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(s68), 0, false);
    BSRenderPass_dtor(s68);
    return;
}
}   // namespace f4m_1428053f0

// @f4 0x142805690
// BSImagespaceShaderCopyShadowMapToArray::RestoreTechnique   bsimagespaceshadercopy.h:450
namespace f4m_1428056a0 {
struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* BSGraphics_pCurContext;
extern ShadowMapShaderContext_1428056a0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

void BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique()
{
    ShadowMapShaderContext_1428056a0* context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_1428056a0

// @f4 0x142805730
// BSImagespaceShaderCopyStencil::RestoreTechnique   bsimagespaceshadercopy.h:292
namespace f4m_142805740 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* BSGraphics_pCurContext;
extern ShadowMapShaderContext_1428056a0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void BSImagespaceShaderCopyStencil_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

// BSImagespaceShaderCopyStencil::RestoreTechnique in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyStencil_RestoreTechnique()
{
    ShadowMapShaderContext_1428056a0* context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805740

// @f4 0x1428057d0
// BSImagespaceShaderCopyWaterMask::RestoreTechnique   bsimagespaceshadercopy.h:370
namespace f4m_1428057e0 {
extern "C" __declspec(thread) void* BSGraphics_pCurContext;   // the thread's render context (TLS + 0xb20)
extern "C" char* BSGraphics_pDefaultContext;                       // the main-thread fallback

// The render-context flags the technique touches.  src: reasoned
struct RenderFlags
{
    uint32_t m_u0000;   // 0x000
    char m_pad004[0xa4];
    uint32_t m_u00a8;   // 0x0a8
    uint32_t m_u00ac;   // 0x0ac
    uint32_t m_u00b0;   // 0x0b0
    uint32_t m_u00b4;   // 0x0b4
};

inline RenderFlags* GetRenderFlags()
{
    void* pContext = BSGraphics_pCurContext;
    if (pContext != NULL)
        return (RenderFlags*)((char*)pContext + 0x1b70);
    return (RenderFlags*)(BSGraphics_pDefaultContext + 0x1b70);
}

class BSShader
{
public:
    virtual ~BSShader() {}

protected:
    void EndTechnique() const;
};

class BSImagespaceShaderCopyWaterMask : public BSShader
{
public:
    virtual void RestoreTechnique(unsigned int auiFormal);
};

// src: PC_PDB_2019 0x1428057e0
void BSImagespaceShaderCopyWaterMask::RestoreTechnique(unsigned int)
{
    RenderFlags* pFlags = GetRenderFlags();
    if (pFlags->m_u00a8 != 3)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00a8 = 3;
    }

    pFlags = GetRenderFlags();
    if (pFlags->m_u00ac != 0 || pFlags->m_u00b4 != 0xff)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00ac = 0;
        pFlags->m_u00b4 = 0xff;
    }

    BSShader::EndTechnique();
}
}   // namespace f4m_1428057e0

// @f4 0x142805870
// BSImagespaceShaderDownsampleDepth::RestoreTechnique   bsimagespaceshadercopy.h:230
namespace f4m_142805880 {
struct ShaderState {
    unsigned int dirtyFlags;
    char reserved04[0xA4];
    unsigned int blendMode;
    char reservedAC[0x24];
    unsigned int samplerMode;
};

struct ShaderContext {
    char reserved[0x1B70];
    ShaderState state;
};

struct BSImagespaceShaderDownsampleDepth;
extern __declspec(thread) ShaderContext* BSGraphics_pCurContext;
extern ShaderContext* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(BSImagespaceShaderDownsampleDepth* shader);

inline ShaderState& GetShaderState() {
    ShaderContext* context = BSGraphics_pCurContext;
    if (context) {
        return context->state;
    }
    return BSGraphics_pDefaultContext->state;
}

void BSImagespaceShaderDownsampleDepth_RestoreTechnique(BSImagespaceShaderDownsampleDepth* shader) {
    ShaderState& samplerState = GetShaderState();
    if (samplerState.samplerMode != 1) {
        samplerState.dirtyFlags |= 0x10;
        samplerState.samplerMode = 1;
    }

    ShaderState& blendState = GetShaderState();
    if (blendState.blendMode != 3) {
        blendState.dirtyFlags |= 4;
        blendState.blendMode = 3;
    }
    BSShader_EndTechnique(shader);
}
}   // namespace f4m_142805880

// @f4 0x142805900
// BSImagespaceShaderSSLRBlurH::RestoreTechnique   bsimagespaceshadersslrblur.h:106
namespace f4m_142805910 {
struct ShaderRenderState_142805910 {
    uint32_t dirtyFlags;
    char pad04[0xa4];
    int blendMode;          // 0xa8
    char pad_ac[0x24];
    int depthMode;          // 0xd0
};

struct RendererData_142805910 {
    char pad[0x1b70];
    ShaderRenderState_142805910 state;
};

extern __declspec(thread) RendererData_142805910* BSGraphics_pCurContext;
extern RendererData_142805910* BSGraphics_pDefaultContext;

class BSShader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void RestoreTechnique(uint32_t);
protected:
    void EndTechnique() const throw();
};

class BSImagespaceShaderSSLRBlurH : public BSShader {
public:
    virtual void RestoreTechnique(uint32_t);
};

static inline ShaderRenderState_142805910& GetState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142805910
void BSImagespaceShaderSSLRBlurH::RestoreTechnique(uint32_t)
{
    EndTechnique();
    ShaderRenderState_142805910& a = GetState();
    if (a.depthMode != 1) {
        a.dirtyFlags |= 0x10;
        a.depthMode = 1;
    }
    ShaderRenderState_142805910& b = GetState();
    if (b.blendMode != 3) {
        b.dirtyFlags |= 4;
        b.blendMode = 3;
    }
}
}   // namespace f4m_142805910

// @f4 0x1428059a0
// BSImagespaceShaderSSLRBlurV::RestoreTechnique   bsimagespaceshadersslrblur.h:185
namespace f4m_1428059b0 {
struct RenderState_1428059b0 {
    uint32_t dirty;             // 0x00
    char pad04[0xa8 - 4];
    uint32_t value_a8;          // 0xa8
    char pada[0xd0 - 0xac];
    uint32_t value_d0;          // 0xd0
};

struct Context_1428059b0 {
    char pad[0x1b70];
    RenderState_1428059b0 state;
};

extern __declspec(thread) Context_1428059b0* BSGraphics_pCurContext;
extern Context_1428059b0* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

void BSImagespaceShaderSSLRBlurV_RestoreTechnique(void* self)
{
    BSShader_EndTechnique(self);
    RenderState_1428059b0& a = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (a.value_d0 != 1) {
        a.dirty |= 0x10;
        a.value_d0 = 1;
    }
    RenderState_1428059b0& b = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (b.value_a8 != 3) {
        b.dirty |= 4;
        b.value_a8 = 3;
    }
}
}   // namespace f4m_1428059b0

// @f4 0x142805a40
// BSImagespaceShaderSSLRPrepass::RestoreTechnique   bsimagespaceshadersslrprepass.h:160
namespace f4m_142805a50 {
struct ShaderState_142805a50 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;
    char unknown2[0x18];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            arrayMode = mode;
            arraySlice = slice;
            dirtyFlags |= 4;
        }
    }
};

struct ShaderContext_142805a50 {
    char unknown[0x1b70];
    ShaderState_142805a50 state;
};

extern __declspec(thread) ShaderContext_142805a50* BSGraphics_pCurContext;
extern ShaderContext_142805a50* BSGraphics_pDefaultContext;

struct BSImagespaceShaderSSLRPrepass {
    void BSImagespaceShaderSSLRPrepass_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderSSLRPrepass* shader);

void BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass_RestoreTechnique()
{
    ShaderContext_142805a50* context = BSGraphics_pCurContext;
    ShaderState_142805a50& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(1);

    context = BSGraphics_pCurContext;
    ShaderState_142805a50& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShaderState_142805a50& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805a50

// @f4 0x142805b10
// BSImagespaceShaderSSLRRaytracing::RestoreTechnique   bsimagespaceshadersslrraytracing.h:156
namespace f4m_142805b20 {
extern __declspec(thread) char* BSGraphics_pCurContext;

struct State_142805b20
{
    uint32_t dirty;         // 0x00
    char pad04[0x10];
    uint32_t dirty2;        // 0x14
    char pad18[0x10];
    uint8_t enabled;        // 0x28
    char pad29[0x7f];
    uint32_t mode;          // 0xa8
    char pad_ac[0x24];
    uint32_t sampler;       // 0xd0
    char pad_d4[0x30c];
    void* target;           // 0x3e0
};

extern char* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

struct Owner_142805b20
{
    void BSImagespaceShaderSSLRRaytracing_RestoreTechnique();
};

void Owner_142805b20::BSImagespaceShaderSSLRRaytracing_RestoreTechnique()
{
    char* ctx = BSGraphics_pCurContext;
    State_142805b20* s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->target) {
        s->dirty2 |= 1;
        s->dirty |= 1;
        s->target = 0;
        s->enabled = 0;
    }
    ctx = BSGraphics_pCurContext;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->sampler != 1) {
        s->dirty |= 0x10;
        s->sampler = 1;
    }
    ctx = BSGraphics_pCurContext;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->mode != 3) {
        s->dirty |= 4;
        s->mode = 3;
    }
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805b20

// @f4 0x142805ed0
// BSImagespaceShaderGammaCorrectLUT::SetupGeometry   bsimagespaceshadergammacorrect.h:151
namespace f4m_142805ee0 {
struct ImageResource;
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

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct LutInputs {
    TextureBinding* GetTexture(uint32_t index)
    {
        const size_t textureOffset = 0x50;
        return RenderField<TextureBinding*>(this, textureOffset + index * sizeof(TextureBinding*));
    }

    const Float4& GetBlendWeights()
    {
        const size_t weightOffset = 0x20;
        return RenderField<Float4>(this, weightOffset);
    }
};

struct LutManager {
    LutInputs& GetInputs()
    {
        const size_t activeInputsOffset = 0x1a0;
        const size_t defaultInputsOffset = 0x130;
        LutInputs* active = RenderField<LutInputs*>(this, activeInputsOffset);
        if (!active)
            active = &RenderField<LutInputs>(this, defaultInputsOffset);
        return *active;
    }

    LutInputs* GetTextureInputs()
    {
        LutInputs* active = RenderField<LutInputs*>(this, 0x1a0);
        return active ? active : &RenderField<LutInputs>(this, 0x130);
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

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct BSImagespaceShaderGammaCorrectLUT {
    void BSImagespaceShaderGammaCorrectLUT_SetupGeometry(uint32_t technique);
};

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

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern LutManager* ImageSpaceManager_pInstance;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();
void ImageSpaceTexture_GetDimensions(ImageResource* image, int32_t& width, int32_t& height);
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

void BSImagespaceShaderGammaCorrectLUT::BSImagespaceShaderGammaCorrectLUT_SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    TextureBinding* first = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(0);
    TextureView* firstView = first ? first->view : 0;
    GetTextureStage().BindTexture(3, first, firstView);
    GetTextureStage().SetAddressMode(3, 0);
    GetTextureStage().SetFilterMode(3, 1);

    TextureBinding* second = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(1);
    TextureView* secondView = second ? second->view : 0;
    GetTextureStage().BindTexture(4, second, secondView);
    GetTextureStage().SetAddressMode(4, 0);
    GetTextureStage().SetFilterMode(4, 1);

    TextureBinding* third = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(2);
    TextureView* thirdView = third ? third->view : 0;
    GetTextureStage().BindTexture(5, third, thirdView);
    GetTextureStage().SetAddressMode(5, 0);
    GetTextureStage().SetFilterMode(5, 1);

    TextureBinding* fourth = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(3);
    TextureView* fourthView = fourth ? fourth->view : 0;
    GetTextureStage().BindTexture(6, fourth, fourthView);
    GetTextureStage().SetAddressMode(6, 0);
    GetTextureStage().SetFilterMode(6, 1);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    int32_t width;
    int32_t height;
    ImageSpaceTexture_GetDimensions(RenderField<ShaderImages*>(this, imagesOffset)->dimensionsSource, width, height);
    float* fallback = &DAT_146722240.x;
    float* dimensions = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    dimensions[0] = DAT_143850cb8;
    dimensions[1] = DAT_143850cbc;
    dimensions[2] = 2.0f / (static_cast<float>(width) * DAT_143850cb8);
    dimensions[3] = 2.0f / (static_cast<float>(height) * DAT_143850cbc);

    float* weights = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), fallback);
    const Float4& blend = ImageSpaceManager_pInstance->GetInputs().GetBlendWeights();
    weights[0] = blend.x;
    weights[1] = blend.y;
    weights[2] = blend.z;
    weights[3] = blend.w;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142805ee0

// @f4 0x142b4b280
// `dynamic initializer for 'ImageSpaceManager::kBaseDataLock''   imagespacemanager.cpp:131
namespace f4m_142b4b290 {
extern char ImageSpaceManager_kBaseDataLock;
void BSReadWriteLock_ctor(void *object);

void init_kBaseDataLock() { BSReadWriteLock_ctor(&ImageSpaceManager_kBaseDataLock); }
}   // namespace f4m_142b4b290

// @f4 0x142b4b290
// `dynamic initializer for 'ImageSpaceManager::kInitBaseData''   imagespacemanager.cpp:130
namespace f4m_142b4b2a0 {
extern unsigned char ImageSpaceManager_kInitBaseData[];
void ImageSpaceBaseData_ctor(void*);

void init_kInitBaseData()
{
    ImageSpaceBaseData_ctor(ImageSpaceManager_kInitBaseData);
}
}   // namespace f4m_142b4b2a0

// @f4 0x142b4b2a0
// `anonymous namespace'::`dynamic initializer for 'PushedData''   imagespacemanager.cpp:1450
namespace f4m_142b4b2b0 {
extern unsigned char DAT_146722150[];
void ImageSpaceBaseData_ctor(void*);

void init_PushedData()
{
    ImageSpaceBaseData_ctor(DAT_146722150);
}
}   // namespace f4m_142b4b2b0
