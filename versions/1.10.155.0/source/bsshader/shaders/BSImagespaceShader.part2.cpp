#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8280
// BSImagespaceShader::~BSImagespaceShader   bsimagespaceshader.cpp:83
namespace f4m_1428c8290 {
extern uint8_t DAT_14309d9a8[];
extern uint8_t DAT_14309da40[];
extern uint8_t DAT_14309da58[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSShader_dtor(uint64_t);
extern void BSShader_DeleteShaders(void);
extern void ImageSpaceEffect_dtor(uint64_t);

void BSImagespaceShader_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_14309d9a8);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_14309da40);
  argument1[0x23] = reinterpret_cast<uint64_t>(DAT_14309da58);
  BSShader_DeleteShaders();
  if (argument1[0x45] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x45));
    *(uint32_t *)(argument1 + 0x47) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x47));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x45));
  if (argument1[0x42] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x42));
    *(uint32_t *)(argument1 + 0x44) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x44));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x42));
  if (argument1[0x3f] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x3f));
    *(uint32_t *)(argument1 + 0x41) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x41));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x3f));
  if (argument1[0x3c] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x3c));
    *(uint32_t *)(argument1 + 0x3e) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x3e));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x3c));
  ImageSpaceEffect_dtor((uint64_t)(argument1 + 0x23));
  BSShader_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1428c8290

// @f4 0x1428c83c0
// BSImagespaceShader::SetupTechnique   bsimagespaceshader.cpp:246
namespace f4m_1428c83d0 {
// Sets up an image-space shader's technique: when the technique begins, the renderer state takes the image-space
// alpha-blend write mode (marking it dirty, bit 0x10, when it changes) and depth testing is switched off (dirty bit 4
// when it was on).
// Paired with the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0); Fallout 4's body differs and is
// written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (namespace, type, member and enumerator names)
namespace BSGraphics
{
    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2
    };

    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3
    };

    struct RendererShadowState
    {
        int uiDirty;                                    // 000
        uint8_t unknown004[0xA4];
        DepthStencilDepthMode eDepthStencilDepthMode;   // 0A8
        uint8_t unknown0AC[0x24];
        AlphaBlendWriteMode eAlphaBlendWriteMode;       // 0D0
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
extern BSGraphics::AlphaBlendWriteMode BSImagespaceShader_kAlphaBlendWriteMode;          // BSImagespaceShader::kAlphaBlendWriteMode (src: PDB 1.10.155)

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    // src: PDB 1.10.155 (function name)
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* context = BSGraphics_pCurContext;
        return context ? context->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }
}

// src: RTTI (BSShader)
class BSShader
{
public:
    // BSShader::BeginTechnique (src: PDB 1.10.155)
    bool BSShader_BeginTechnique(uint32_t vertexShader, uint32_t hullShader, uint32_t domainShader, uint32_t pixelShader);
};

// src: RTTI (BSImagespaceShader)
class BSImagespaceShader : public BSShader
{
public:
    bool SetupTechnique(uint32_t);
};

// src: PDB 1.10.155 (function name)
bool BSImagespaceShader::SetupTechnique(uint32_t)
{
    bool ready = BSShader_BeginTechnique(0, 0, 0, 0);
    if (ready) {
        BSGraphics::RendererShadowState& blendState = BSGraphics::GetRendererShadowState();
        BSGraphics::AlphaBlendWriteMode writeMode = BSImagespaceShader_kAlphaBlendWriteMode;
        if (blendState.eAlphaBlendWriteMode != writeMode) {
            blendState.uiDirty |= 0x10;
            blendState.eAlphaBlendWriteMode = writeMode;
        }
        BSGraphics::RendererShadowState& depthState = BSGraphics::GetRendererShadowState();
        if (depthState.eDepthStencilDepthMode != BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED) {
            depthState.uiDirty |= 4;
            depthState.eDepthStencilDepthMode = BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED;
        }
    }
    return ready;
}
}   // namespace f4m_1428c83d0

// @f4 0x1428c8480
// BSImagespaceShader::RestoreTechnique   bsimagespaceshader.cpp:263
namespace f4m_1428c8490 {
struct DebugShaderState_1428c8490 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x24];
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
};

struct DebugShaderContext_1428c8490 {
    char unknown[0x1b70];
    DebugShaderState_1428c8490 state;
};

extern __declspec(thread) DebugShaderContext_1428c8490* BSGraphics_pCurContext;
extern DebugShaderContext_1428c8490* BSGraphics_pDefaultContext;

struct BSImagespaceShaderVatsTargetDebug {
    void BSImagespaceShader_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderVatsTargetDebug* shader);

void BSImagespaceShaderVatsTargetDebug::BSImagespaceShader_RestoreTechnique()
{
    DebugShaderContext_1428c8490* context = BSGraphics_pCurContext;
    DebugShaderState_1428c8490& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(1);

    context = BSGraphics_pCurContext;
    DebugShaderState_1428c8490& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    BSShader_EndTechnique(this);
}
}   // namespace f4m_1428c8490
