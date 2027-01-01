#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <dxgiformat.h>

// @f4 0x141d200e0
// BSGraphics::RendererShadowState::IsDirty   bsgraphicsrenderer_win32.h:902
namespace f4m_141d200f0 {
uint32_t BSGraphics_RendererShadowState_IsDirty(uint32_t* object, uint32_t count)
{
    uint32_t mask = 1u << count;
    return mask & *object;
}
}   // namespace f4m_141d200f0

// @f4 0x141d204d0
// BSGraphics::TextureStreamData::QChunkA   bsgraphicstypes.h:707
namespace f4m_141d204e0 {
struct C {
    long long unk00;
    char unk08;
};

void* BSGraphics_TextureStreamData_QChunkA(C* self)
{
    return &self->unk08;
}
}   // namespace f4m_141d204e0

// @f4 0x141d20550
// BSGraphics::Renderer::QPreviousPosAdjust   bsgraphicsrenderer.inl:1419
namespace f4m_141d20560 {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_QPreviousPosAdjust()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x2230);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x2230);
    }
}
}   // namespace f4m_141d20560

// @f4 0x141d20800
// BSGraphics::Renderer::RasterStateSetCullMode   bsgraphicsrenderer.inl:451
namespace f4m_141d20810 {
// The raster-state block sits 0x1b70 bytes past the renderer's current-state
// base.  A per-thread base is used when present, otherwise the module-wide one.
// src: PC_PDB_2019 0x141d20810
namespace BSGraphics {

enum class RasterStateCullMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xb8];   // +0x04
    uint32_t cullMode;    // +0xbc
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    void RasterStateSetCullMode(RasterStateCullMode mode);
};

void Renderer::RasterStateSetCullMode(RasterStateCullMode mode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->cullMode != value) {
        state->flags |= 8u;
        state->cullMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_141d20810

// @f4 0x141d20850
// BSGraphics::Renderer::RasterStateSetFillMode   bsgraphicsrenderer.inl:429
namespace f4m_141d20860 {
namespace BSGraphics {

enum class RasterStateFillMode : uint32_t {
    kSolid = 0,
    kWireframe = 1,
    kPoint = 2
};

struct Renderer {
    struct State {
        uint32_t flags;
        uint8_t gap[0xb4];
        RasterStateFillMode fillMode;
    };

    void RasterStateSetFillMode(RasterStateFillMode mode);
};

} // namespace BSGraphics

extern __declspec(thread) void* BSGraphics_pCurContext;
extern void* BSGraphics_pDefaultContext;

// src: shared symbol map (PDB)
void BSGraphics::Renderer::RasterStateSetFillMode(RasterStateFillMode mode)
{
    void* state;
    if (BSGraphics_pCurContext) {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pCurContext) + 0x1b70);
    } else {
        state = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(BSGraphics_pDefaultContext) + 0x1b70);
    }

    BSGraphics::Renderer::State* data = reinterpret_cast<BSGraphics::Renderer::State*>(state);
    if (data->fillMode != mode) {
        data->flags |= 8;
        data->fillMode = mode;
    }
}
}   // namespace f4m_141d20860

// @f4 0x141d208a0
// BSGraphics::Renderer::RasterStateSetScissorMode   bsgraphicsrenderer.inl:497
namespace f4m_141d208b0 {
namespace BSGraphics {

enum class RasterStateScissorMode : uint32_t {
    None = 0,
    Front = 1,
    Back = 2,
};

struct RasterStateBlock {
    uint32_t flags;       // +0x00
    uint8_t  pad[0xc0];   // +0x04
    uint32_t scissorMode; // +0xc4
};

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;

class Renderer {
public:
    // src: shared symbol map (PC_PDB_2019)
    void RasterStateSetScissorMode(RasterStateScissorMode mode);
};

void Renderer::RasterStateSetScissorMode(RasterStateScissorMode mode)
{
    RasterStateBlock* state;
    if (BSGraphics_pCurContext)
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pCurContext + 0x1b70);
    else
        state = reinterpret_cast<RasterStateBlock*>(BSGraphics_pDefaultContext + 0x1b70);

    const uint32_t value = static_cast<uint32_t>(mode);
    if (state->scissorMode != value) {
        state->flags |= 8u;
        state->scissorMode = value;
    }
}

} // namespace BSGraphics
}   // namespace f4m_141d208b0

// @f4 0x141d208f0
// BSGraphics::RenderTargetManager::RecreateRenderTargets   bsgraphicsrendertargetmanager.h:235
namespace f4m_141d20900 {
typedef void (*FUN_141d20900_Callback)();

struct FUN_141d20900_Owner
{
    void BSGraphics_RenderTargetManager_DestroyRenderTargets();
    void BSGraphics_RenderTargetManager_RecreateRenderTargets();

    uint8_t                unk000[0xfb8];
    FUN_141d20900_Callback callback; // 0xfb8
};

// Reasoned: does the base update, then runs the optional callback.
void FUN_141d20900_Owner::BSGraphics_RenderTargetManager_RecreateRenderTargets()
{
    BSGraphics_RenderTargetManager_DestroyRenderTargets();
    if (callback)
        callback();
}
}   // namespace f4m_141d20900

// @f4 0x141d20b40
// DirectX::SaveToDDSFile   directxtex.inl:214
namespace f4m_141d20b50 {
namespace DirectX {
enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4,
};
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};
struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};
HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, LPCWSTR szFile);
// src: PC_PDB_2019 0x141d20b50
HRESULT SaveToDDSFile(const Image& image, DWORD flags, LPCWSTR szFile)
{
    TexMetadata mdata;
    memset( &mdata, 0, sizeof(mdata) );
    mdata.width = image.width;
    mdata.height = image.height;
    mdata.depth = 1;
    mdata.arraySize = 1;
    mdata.mipLevels = 1;
    mdata.format = image.format;
    mdata.dimension = TEX_DIMENSION_TEXTURE2D;

    return SaveToDDSFile( &image, 1, mdata, flags, szFile );
}
}
}   // namespace f4m_141d20b50

// @f4 0x141d20e20
// BSGraphics::Renderer::SetTextureMode   bsgraphicsrenderer.inl:593
namespace f4m_141d20e30 {
struct StateBlock {
    char pad0[0x18];
    uint32_t dirtyMask;
    char pad1[0x360 - 0x1c];
    uint32_t valueA[16];
    uint32_t valueB[16];
};

struct RenderGlobals {
    char pad[0x1b70];
    StateBlock state;
};

extern __declspec(thread) RenderGlobals* BSGraphics_pCurContext;
extern RenderGlobals* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTextureMode(int, uint32_t slot, uint32_t a, uint32_t b)
{
    RenderGlobals* g = BSGraphics_pCurContext;
    StateBlock* s;
    if (g)
        s = &g->state;
    else
        s = &BSGraphics_pDefaultContext->state;
    if (s->valueA[slot] != a) {
        s->valueA[slot] = a;
        s->dirtyMask |= 1u << slot;
    }
    if (s->valueB[slot] != b) {
        s->valueB[slot] = b;
        s->dirtyMask |= 1u << slot;
    }
}
}   // namespace f4m_141d20e30
