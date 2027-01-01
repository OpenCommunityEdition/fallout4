#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142878480
// NVGodrays::Initialize   nvgodrays.cpp:248
namespace f4m_142878490 {
// NVIDIA GameWorks god rays library (import names from the executable).
struct ID3D11Device;
struct GFSDK_GodraysLib_Ctx;
struct gfsdk_new_delete_t;
enum GFSDK_GodraysLib_Status
{
    GFSDK_GodraysLib_Status_Ok = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_OpenDX(unsigned int version, GFSDK_GodraysLib_Ctx** ctx,
                                                                      ID3D11Device* const device, unsigned int flags,
                                                                      gfsdk_new_delete_t* allocator);

// One quality preset, 16 bytes.
struct GodraysQualityPreset
{
    uint32_t values[4];
};

extern bool DAT_1438c9ef0;                     // god rays enabled
extern int DAT_1438c9f08;                      // god rays quality
extern ID3D11Device* DAT_1461e0958;            // renderer device
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;    // library context
extern GodraysQualityPreset QUALITY_SETTINGS[4];  // presets by quality
extern GodraysQualityPreset* NVGodrays_quality_settings;    // current preset
extern bool NVGodrays_override_disable;
extern bool NVGodrays_use_manual_settings;
extern bool NVGodrays_fog_enabled;
extern uint32_t NVGodrays_debug_mode;
extern float NVGodrays_distance_scale;
extern float NVGodrays_override_near_distance;
extern uint32_t NVGodrays_override_grid_resolution;
extern float NVGodrays_fog_multiscatter;
extern void* NVGodrays_absorption_color;
extern uint32_t DAT_146732988;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142c4b198;

// src: reasoned name (opens the NVIDIA god rays library and resets its settings).
void InitGodrays()
{
    if (DAT_1438c9ef0) {
        GFSDK_GodraysLib_OpenDX(0x10002, &NVGodrays_godrays_ctx, DAT_1461e0958, 0, 0);
        NVGodrays_override_disable = false;
        NVGodrays_use_manual_settings = false;
        NVGodrays_debug_mode = 0;
        NVGodrays_distance_scale = DAT_142c48d60;
        NVGodrays_override_near_distance = DAT_142c4b1f0;
        NVGodrays_fog_multiscatter = DAT_142c4b198;
        NVGodrays_fog_enabled = false;
        NVGodrays_absorption_color = 0;
        DAT_146732988 = 0;
        NVGodrays_override_grid_resolution = 0;
        int quality = DAT_1438c9f08;
        if (quality > 3) {
            quality = 3;
        } else if (quality < 0) {
            quality = 0;
        }
        NVGodrays_quality_settings = &QUALITY_SETTINGS[quality];
    }
}
}   // namespace f4m_142878490

// @f4 0x142878550
// NVGodrays::Shutdown   nvgodrays.cpp:291
namespace f4m_142878560 {
extern unsigned char DAT_1438c9ef0;
extern unsigned __int64 NVGodrays_godrays_ctx;

struct GFSDK_GodraysLib_Ctx;                 // src: PDB 1.10.155
enum GFSDK_GodraysLib_Status { GFSDK_GodraysLib_OK = 0 }; // src: PDB 1.10.155

__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_Close(GFSDK_GodraysLib_Ctx* ctx); // src: PDB 1.10.155

// NVGodrays::Shutdown  // src: PDB 1.10.155
void NVGodrays_Shutdown()
{
    if (DAT_1438c9ef0 == 1)
        GFSDK_GodraysLib_Close((GFSDK_GodraysLib_Ctx*)NVGodrays_godrays_ctx);
}
}   // namespace f4m_142878560

// @f4 0x142878570
// NVGodrays::IsEnabled   nvgodrays.cpp:300
namespace f4m_142878580 {
extern uint8_t DAT_1438c9ef0;
extern uint8_t NVGodrays_override_disable;

bool NVGodrays_IsEnabled()
{
    if (DAT_1438c9ef0 != 0) {
        if (NVGodrays_override_disable == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142878580

// @f4 0x142878590
// NVGodrays::GetBufferProperties   nvgodrays.cpp:306
namespace f4m_1428785a0 {
extern uint64_t NVGodrays_quality_settings;

void NVGodrays_GetBufferProperties(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        *reinterpret_cast<uint32_t*>(arg1) = value2;
        if (!(arg2 == 0)) {
            const uint64_t value4 = NVGodrays_quality_settings;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
            *reinterpret_cast<uint32_t*>(arg2) = value5;
            return;
        }
        return;
    }
    if (!(arg2 == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x4);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return;
    }
    return;
}
}   // namespace f4m_1428785a0

// @f4 0x142878db0
// NVGodrays::SetupDepthPass   nvgodrays.cpp:411
namespace f4m_142878dc0 {
struct IUnk {
    virtual long QueryInterface(void *, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11DepthStencilView : IUnk {};
struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_GetInternalDepth(
    GFSDK_GodraysLib_Ctx *, ID3D11DepthStencilView **);

struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
    unsigned int depthMode;
};
struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};
extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
inline RenderPassState &CurrentPassState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
struct DepthEntry {
    IUnk *res;
    IUnk *views[4][4];
    IUnk *a, *b;
};
struct Quality {
    unsigned bufferSize;
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern DepthEntry DAT_1461e2658[];
extern unsigned char BSGraphics_gRenderer;
extern GFSDK_GodraysLib_Ctx *NVGodrays_godrays_ctx;
extern const Quality *NVGodrays_quality_settings;
extern unsigned DAT_146541f68, DAT_146541f6c;

extern unsigned int BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(void *self, int aTarget);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_Renderer_UpdateViewPort(void *self, void *arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget);

static inline void SafeRelease(IUnk *&p) {
    if (p) {
        p->Release();
        p = 0;
    }
}

// src: PC_PDB_2019 0x142878dc0
namespace NVGodrays {
void SetupDepthPass() {
    ID3D11DepthStencilView *pLibDepthTarget;
    GFSDK_GodraysLib_GetInternalDepth(NVGodrays_godrays_ctx, &pLibDepthTarget);
    DepthEntry &e = DAT_1461e2658[BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10)];
    if (e.views[0][0] != pLibDepthTarget) {
        IUnk **p = &e.views[0][0];
        for (int i = 0; i < 4; i++, p++) {
            SafeRelease(p[0]);
            SafeRelease(p[4]);
            SafeRelease(p[8]);
            SafeRelease(p[12]);
        }
        SafeRelease(e.res);
        SafeRelease(e.a);
        SafeRelease(e.b);
        e.views[0][0] = pLibDepthTarget;
        pLibDepthTarget->AddRef();
    }
    {
        RenderPassState &state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10, 3, 0, false);
    {
        RenderPassState &state = CurrentPassState();
        state.dirty |= 1;
        state.useTexture = false;
    }
    for (unsigned i = 0; i < 8; i++)
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, i, -1, 3);
    unsigned shift = NVGodrays_quality_settings->bufferSize;
    unsigned w = DAT_146541f68 >> shift;
    unsigned h = DAT_146541f6c >> shift;
    BSGraphics_Renderer_UpdateViewPort(&BSGraphics_gRenderer, &CurrentPassState(), w, h, false);
}
}
}   // namespace f4m_142878dc0

// @f4 0x14287a440
// NVGodrays::EndAccumulation   nvgodrays.cpp:739
namespace f4m_14287a450 {
// src: PC_PDB_2019 0x14287a450
// NVGodrays::EndAccumulation
// Original source file: BSShader/NVGodrays.cpp
//
// Hands the frame accumulated on this thread to the Godrays library: the library context the shader
// system created at startup, and the D3D11 device context the thread submits with. Submitting is the
// last thing the function does, so it is reached as a tail call.

struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;

enum GFSDK_GodraysLib_Status
{
	GFSDK_GodraysLib_Status_OK = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_EndAccumulation(
	GFSDK_GodraysLib_Ctx* ctx, ID3D11DeviceContext* pDeviceContext);

// The godrays library context, created once at startup.
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;

// The per-thread godrays state: the accumulation working area, and the device context this thread
// renders with.
extern __declspec(thread) char DAT_146a8c000[0xb18];
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

class NVGodrays
{
public:
	static void EndAccumulation();
};

void NVGodrays::EndAccumulation()
{
	GFSDK_GodraysLib_EndAccumulation(NVGodrays_godrays_ctx, BSGraphics_pContext);
}
}   // namespace f4m_14287a450

// @f4 0x14287a9d0
// <lambda_5b7e26c90d16e37d66c0eba1935ba5dd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14287a9e0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5b7e26c9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287a9e0

// @f4 0x14287aa60
// <lambda_5e0ff5a463c7242bea0419b6ca1ab031>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14287aa70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5e0ff5a4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287aa70

// @f4 0x14287aa80
// <lambda_5e0ff5a463c7242bea0419b6ca1ab031>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14287aa90 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5e0ff5a4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287aa90

// @f4 0x142b4ddc0
// NVGodrays::`dynamic initializer for 'absorption_color''   nvgodrays.cpp:176
namespace f4m_142b4ddd0 {
extern unsigned char NVGodrays_absorption_color[];
void BSTPoint3_ctor(void*);

void NVGodrays_init_absorption_color()
{
    BSTPoint3_ctor(NVGodrays_absorption_color);
}
}   // namespace f4m_142b4ddd0
