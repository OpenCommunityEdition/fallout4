#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1427d4dc0
// BSShaderManager::GetShader   bsshadermanager.cpp:808
namespace f4m_1427d4dd0 {
extern void* BSShaderManager_pspShader[];

void* BSShaderManager_GetShader(int32_t index)
{
    return BSShaderManager_pspShader[index];
}
}   // namespace f4m_1427d4dd0

// @f4 0x1427d4de0
// BSShaderManager::Free   bsshadermanager.cpp:559
namespace f4m_1427d4df0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object* __restrict DAT_146721bd8;
extern Object2* DAT_146721d28;
extern Object5* BSShaderManager_spMainCamera;
extern uint32_t DAT_1438cce00;
extern int DAT_146721b68;
extern unsigned char DAT_1438cc980[];
extern unsigned char BSGraphics_gState[];
extern unsigned char BSShaderManager_bInitialized;
extern bool BSShaderManager_pspShader[];
extern void* BSShaderManager_pCurrentShaderAccumulator;
extern void* BSShaderManager_spCamera;
extern void* BSShaderManager_DismembermentTextureArray;
extern void* ImageSpaceManager_pInstance;
void* BSsprintf(void*, int, const char*, int, int);
void* MemoryManager_Deallocate(void*, void*, int32_t);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSGraphics_State_DestroyDefaultTextures(void*);
void* ImageSpaceManager_dtor(void*);
void* BSDismemberCompute_KillSDM();
void* BSLight_KillSDM();
void* BSDFDecals_Compute_KillSDM();
void* BSSkinnedDecalCompute_KillSDM();
void* BSMeshCombinerComputeShader_KillSDM();

void BSShaderManager_Free(unsigned char apArg1)
{
    unsigned char tmp[256];
    if (apArg1 != 0)
    {
        BSGraphics_State_DestroyDefaultTextures(BSGraphics_gState);
        if (DAT_146721bd8 != 0)
        {
            Object* value2 = DAT_146721bd8;
            DAT_146721bd8 = 0;
            long count0 = _InterlockedDecrement((long*)&value2->m8);
            if (!count0)
            {
                value2->vf1();
            }
        }
        if (DAT_146721d28 != 0)
        {
            Object2* value4 = DAT_146721d28;
            DAT_146721d28 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf1();
            }
        }
        BSShaderManager_spCamera = 0;
        void* value10 = ImageSpaceManager_pInstance;
        if (ImageSpaceManager_pInstance != 0)
        {
            void* value6 = ImageSpaceManager_pInstance;
            ImageSpaceManager_dtor(ImageSpaceManager_pInstance);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value6, 0);
            value10 = value6;
        }
        ImageSpaceManager_pInstance = 0;
        int cur2 = 0;
        Object3* cur = (Object3*)BSShaderManager_pspShader;
        do
        {
            if (cur->m0 != 0)
            {
                if (1 < cur->m0->m8)
                {
                    BSsprintf(tmp, 0xff, "Shader %i is leaking.  There are %u references to it on shutdown.", cur2, cur->m0->m8);
                }
                if (cur->m0 != 0)
                {
                    Object4* value14 = cur->m0;
                    (&cur->m0)[0] = 0;
                    if (_InterlockedDecrement((long*)&value14->m8) == 0)
                    {
                        value14->vf1();
                    }
                }
            }
            auto t1 = (uint8_t*)cur;
            cur = (Object3*)(t1 + 0x8);
            cur2 = cur2 + 1;
        } while ((cur2) < 0xd);
        BSShaderManager_bInitialized = 0;
        BSShaderManager_pCurrentShaderAccumulator = 0;
        BSLight_KillSDM();
        BSDismemberCompute_KillSDM();
        BSDFDecals_Compute_KillSDM();
        BSMeshCombinerComputeShader_KillSDM();
        BSSkinnedDecalCompute_KillSDM();
    }
    if (BSShaderManager_spMainCamera != 0)
    {
        Object5* value21 = BSShaderManager_spMainCamera;
        BSShaderManager_spMainCamera = 0;
        if (_InterlockedDecrement((long*)&value21->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (BSShaderManager_DismembermentTextureArray != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&BSShaderManager_DismembermentTextureArray);
        DAT_146721b68 = 0;
    }
}
}   // namespace f4m_1427d4df0

// @f4 0x1427d5c50
// BSShaderManager::Reinitialize   bsshadermanager.cpp:630
namespace f4m_1427d5c60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct ImageSpaceManager1427d5c60;

extern bool BSShaderManager_bInitialized;
extern ImageSpaceManager1427d5c60* ImageSpaceManager_pInstance;

void BSShaderManager_Initialize();
void BSBatchRenderer_InitSDM();
void ImageSpaceManager_dtor(ImageSpaceManager1427d5c60* manager);
ImageSpaceManager1427d5c60* ImageSpaceManager_ctor(void* memory);

// Rebuilds the global manager, or takes the other path when the feature is off.
void BSShaderManager_Reinitialize()
{
    if (!BSShaderManager_bInitialized) {
        BSShaderManager_Initialize();
        return;
    }
    BSBatchRenderer_InitSDM();
    ImageSpaceManager1427d5c60* old = ImageSpaceManager_pInstance;
    if (old) {
        ImageSpaceManager_dtor(old);
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
        ImageSpaceManager_pInstance = nullptr;
    }
    void* memory = MemoryManager_Allocate(GetMemoryManager(), 0x1b8, 0, false);
    ImageSpaceManager_pInstance = memory ? ImageSpaceManager_ctor(memory) : nullptr;
}
}   // namespace f4m_1427d5c60

// @f4 0x1427d5d30
// BSShaderManager::RegisterStreamables   bsshadermanager.cpp:663
namespace f4m_1427d5d40 {
// Reference: FO3 stream loader registration; target strings and factory addresses checked in private image.
struct Object;
typedef Object* (*Loader)();
int NiStream_RegisterLoader(const char*,Loader);
void RegisterBSFadeNode();
Object* BSLightingShaderProperty_CreateObject();
Object* CreateNS_BSWaterShaderProperty_Create();
Object* BSEffectShaderProperty_CreateObject();
Object* CreateNS_BSSkyShaderProperty_Create();
Object* BSGrassShaderProperty_CreateObject();
Object* CreateNS_BSShaderTextureSet_Create();
Object* CreateNS_BSTreeNode_Create();
Object* CreateNS_BSLightingShaderPropertyFloatController_Create();
Object* CreateNS_BSLightingShaderPropertyUShortController_Create();
Object* CreateNS_BSLightingShaderPropertyColorController_Create();
Object* CreateNS_BSEffectShaderPropertyFloatController_Create();
Object* CreateNS_BSEffectShaderPropertyColorController_Create();
Object* CreateNS_BSNiAlphaPropertyTestRefController_Create();
Object* CreateNS_BSPSysSimpleColorModifier_Create();
Object* CreateNS_BSPSysLODModifier_Create();
Object* CreateNS_BSOrderedNode_Create();
Object* CreateNS_BSLeafAnimNode_Create();
Object* CreateNS_BSMeshLODTriShape_Create();
Object* CreateNS_BSPackedCombinedGeomDataExtra_Create();
Object* CreateNS_BSEyeCenterExtraData_Create();
Object* CreateNS_BSPackedCombinedSharedGeomDataExtra_Create();
void BSShaderManager_RegisterStreamables(){
    NiStream_RegisterLoader("BSLightingShaderProperty",BSLightingShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSWaterShaderProperty",CreateNS_BSWaterShaderProperty_Create);
    NiStream_RegisterLoader("BSEffectShaderProperty",BSEffectShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSSkyShaderProperty",CreateNS_BSSkyShaderProperty_Create);
    NiStream_RegisterLoader("BSGrassShaderProperty",BSGrassShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSShaderTextureSet",CreateNS_BSShaderTextureSet_Create);
    RegisterBSFadeNode();
    NiStream_RegisterLoader("BSTreeNode",CreateNS_BSTreeNode_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyFloatController",CreateNS_BSLightingShaderPropertyFloatController_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyUShortController",CreateNS_BSLightingShaderPropertyUShortController_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyColorController",CreateNS_BSLightingShaderPropertyColorController_Create);
    NiStream_RegisterLoader("BSEffectShaderPropertyFloatController",CreateNS_BSEffectShaderPropertyFloatController_Create);
    NiStream_RegisterLoader("BSEffectShaderPropertyColorController",CreateNS_BSEffectShaderPropertyColorController_Create);
    NiStream_RegisterLoader("BSNiAlphaPropertyTestRefController",CreateNS_BSNiAlphaPropertyTestRefController_Create);
    NiStream_RegisterLoader("BSPSysSimpleColorModifier",CreateNS_BSPSysSimpleColorModifier_Create);
    NiStream_RegisterLoader("BSPSysLODModifier",CreateNS_BSPSysLODModifier_Create);
    NiStream_RegisterLoader("BSOrderedNode",CreateNS_BSOrderedNode_Create);
    NiStream_RegisterLoader("BSLeafAnimNode",CreateNS_BSLeafAnimNode_Create);
    NiStream_RegisterLoader("BSMeshLODTriShape",CreateNS_BSMeshLODTriShape_Create);
    NiStream_RegisterLoader("BSPackedCombinedGeomDataExtra",CreateNS_BSPackedCombinedGeomDataExtra_Create);
    NiStream_RegisterLoader("BSEyeCenterExtraData",CreateNS_BSEyeCenterExtraData_Create);
    NiStream_RegisterLoader("BSPackedCombinedSharedGeomDataExtra",CreateNS_BSPackedCombinedSharedGeomDataExtra_Create);
}
}   // namespace f4m_1427d5d40

// @f4 0x1427d5ee0
// BSShaderManager::State::State   bsshadermanager.cpp:202
namespace f4m_1427d5ef0 {
// Game types used by this constructor (src: PDB 1.10.155).
struct NiColorA {
    float r, g, b, a;
};

struct NiPoint2 {
    float x, y;
};

struct __declspec(align(16)) NiTransform {
    unsigned char pad[0x3c];
    float m_fScale;
};

// BSShaderManager::State (src: PDB 1.10.155)
struct ShaderState {
    void* pShadowSceneNode[5];                      // 0x00
    float fTimerValues[6];                          // 0x28
    unsigned int uiFrameCount;                      // 0x40
    NiColorA LoadedRange;                           // 0x44
    bool bInterior;                                 // 0x54
    bool bLiteBrite;                                // 0x55
    bool bDeferredRGBEmit;                          // 0x56
    bool bDeferredRGBSpec;                          // 0x57
    bool bMenuScreenPremultAlpha;                   // 0x58
    bool bMenuScreenPostAA;                         // 0x59
    unsigned char pad5a[2];
    float fMenuScreenAlpha;                         // 0x5c
    bool CharacterLightEnabled;                     // 0x60
    bool ScreenSpaceReflectionsEnabled;             // 0x61
    bool ScreenSpaceSubsurfaceScatteringEnabled;    // 0x62
    unsigned char pad63;
    unsigned int uiPipboyScreenTarget;              // 0x64
    void* spPipboyFXTexture;                        // 0x68
    float fPipboyScreenEmitIntensity;               // 0x70
    float fPipboyScreenDiffuseIntensity;            // 0x74
    float fPipboyScreenEmitIntensityWA;             // 0x78
    float fPipboyScreenDiffuseIntensityWA;          // 0x7c
    float fSpecularLODStartFadeSquared;             // 0x80
    float fSpecularLODEndSquared;                   // 0x84
    float fLandLOFadeSeconds;                       // 0x88
    float fLeafAnimDampenDistStartSPU;              // 0x8c
    float fLeafAnimDampenDistEndSPU;                // 0x90
    NiPoint2 kOldGridArrayCenter;                   // 0x94
    NiPoint2 kGridArrayCenter;                      // 0x9c
    float kfGriddArrayLerpStart;                    // 0xa4
    bool bLODFadeInProgress;                        // 0xa8
    unsigned char cSceneGraph;                      // 0xa9
    unsigned char padAA[2];
    unsigned int usDebugMode;                       // 0xac
    unsigned int uiDebugColorWrite;                 // 0xb0
    unsigned char padB4[0x0c];
    NiTransform DirectionalAmbientTransform;        // 0xc0
    NiTransform LocalDirectionalAmbientTransform;   // 0x100
    NiColorA AmbientSpecular;                       // 0x140
    bool bAmbientSpecularEnabled;                   // 0x150
    unsigned char pad151[3];
    unsigned int uiTextureTransformCurrentBuffer;   // 0x154
    unsigned int uiTextureTransformFlipMode;        // 0x158
    unsigned int uiCameraInWaterState;              // 0x15c
    float fCameraNear;                              // 0x160
    float fCameraFar;                               // 0x164
    float fWaterIntersect;                          // 0x168
    NiColorA MenuScreenBlendParams;                 // 0x16c
    NiColorA DebugTintColor;                        // 0x17c
    float fBoneTintingTiming;                       // 0x18c
    unsigned char pad190[0x24];                     // ForwardLightOffset, ClipVolume
    void* spClipVolumeGeom;                         // 0x1b8
    NiColorA MaskRectParams;                        // 0x1c0
    NiColorA pUIMaskRectsA[16];                     // 0x1d0
    NiColorA pUIMaskRectColorsA[16];                // 0x2d0
    NiColorA CharacterLightParams;                  // 0x3d0
    unsigned int uiForceDisableFrame;               // 0x3e0
    bool bEffectShaderVATSHighlight;                // 0x3e4
    bool ForceEffectShaderPremultAlpha;             // 0x3e5
    bool ForceDisableSSR;                           // 0x3e6
    bool ForceDisableGodrays;                       // 0x3e7
    bool ForceDisableDirLights;                     // 0x3e8
    bool PendingForceDisableSSR;                    // 0x3e9
    bool PendingForceDisableGodrays;                // 0x3ea
    bool PendingForceDisableDirLights;              // 0x3eb
};

extern "C" {
extern unsigned NiColorA_BLACK;  // NiColorA::BLACK.r  (src: PDB 1.10.155)
extern unsigned DAT_143848cb4;  // NiColorA::BLACK.g  (src: PDB 1.10.155)
extern unsigned DAT_143848cb8;  // NiColorA::BLACK.b  (src: PDB 1.10.155)
extern unsigned DAT_143848cbc;  // NiColorA::BLACK.a  (src: PDB 1.10.155)
extern unsigned __int64 NiPoint2_ZERO;  // NiPoint2::ZERO  (src: PDB 1.10.155)
}

// BSShaderManager::State::State  (src: PDB 1.10.155)
ShaderState* BSShaderManager_State_ctor(ShaderState* pState)
{
    ShaderState* st = pState;
    int colorCount = 15;
    int maskCount = 15;

    st->uiFrameCount = 0;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.r) = NiColorA_BLACK;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.g) = DAT_143848cb4;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.b) = DAT_143848cb8;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.a) = DAT_143848cbc;
    st->bInterior = 0;
    st->bLiteBrite = 0;
    st->bDeferredRGBEmit = 1;
    st->bDeferredRGBSpec = 1;
    std::atomic_signal_fence(std::memory_order_release);

    st->bMenuScreenPremultAlpha = 0;
    st->bMenuScreenPostAA = 0;
    st->fMenuScreenAlpha = 0.0f;
    st->CharacterLightEnabled = 1;
    st->ScreenSpaceReflectionsEnabled = 0;
    st->ScreenSpaceSubsurfaceScatteringEnabled = 0;

    st->uiPipboyScreenTarget = 0;
    st->spPipboyFXTexture = nullptr;
    st->fPipboyScreenEmitIntensity = 0.0f;
    st->fPipboyScreenDiffuseIntensity = 0.0f;
    st->fPipboyScreenEmitIntensityWA = 0.0f;
    st->fPipboyScreenDiffuseIntensityWA = 0.0f;
    st->fSpecularLODStartFadeSquared = 0.0f;
    st->fSpecularLODEndSquared = 0.0f;
    st->fLandLOFadeSeconds = 1.0f;
    st->fLeafAnimDampenDistStartSPU = 0.0f;

    st->fLeafAnimDampenDistEndSPU = 0.0f;
    st->kOldGridArrayCenter = *reinterpret_cast<NiPoint2*>(&NiPoint2_ZERO);
    NiPoint2 zeroPoint = *reinterpret_cast<NiPoint2*>(&NiPoint2_ZERO);
    st->kfGriddArrayLerpStart = 0.0f;
    st->kGridArrayCenter = zeroPoint;
    std::atomic_signal_fence(std::memory_order_release);

    st->bLODFadeInProgress = 0;
    st->cSceneGraph = 0;
    st->usDebugMode = 0;
    st->uiDebugColorWrite = 5;

    st->DirectionalAmbientTransform.m_fScale = 1.0f;
    st->LocalDirectionalAmbientTransform.m_fScale = 1.0f;
    st->AmbientSpecular.r = 0.0f;
    st->AmbientSpecular.g = 0.0f;
    st->AmbientSpecular.b = 0.0f;
    st->AmbientSpecular.a = 0.0f;
    st->bAmbientSpecularEnabled = 0;
    st->uiTextureTransformCurrentBuffer = 0;
    st->uiTextureTransformFlipMode = 1;
    st->uiCameraInWaterState = 0;

    st->fCameraNear = 0.0f;
    st->fCameraFar = 0.0f;
    st->fWaterIntersect = 0.0f;
    st->MenuScreenBlendParams.r = 0.0f;
    st->MenuScreenBlendParams.g = 0.0f;
    st->MenuScreenBlendParams.b = 0.0f;
    st->MenuScreenBlendParams.a = 0.0f;
    st->DebugTintColor.r = 0.0f;
    st->DebugTintColor.g = 0.0f;
    st->DebugTintColor.b = 0.0f;
    st->DebugTintColor.a = 0.0f;
    st->fBoneTintingTiming = 0.0f;
    st->spClipVolumeGeom = nullptr;

    st->MaskRectParams.r = 0.0f;
    st->MaskRectParams.g = 0.0f;
    st->MaskRectParams.b = 0.0f;
    st->MaskRectParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    float* pMask = &st->pUIMaskRectsA[0].b;
    do {
        --maskCount;
        *(reinterpret_cast<unsigned __int64*>(pMask) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pMask) = 0;
        pMask += 4;
    } while (maskCount >= 0);

    float* pColor = &st->pUIMaskRectColorsA[0].b;
    do {
        --colorCount;
        *(reinterpret_cast<unsigned __int64*>(pColor) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pColor) = 0;
        pColor += 4;
    } while (colorCount >= 0);

    st->CharacterLightParams.r = 0.02f;
    st->CharacterLightParams.g = 0.0f;
    st->CharacterLightParams.b = 0.0f;
    st->CharacterLightParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    st->uiForceDisableFrame = 0;
    st->bEffectShaderVATSHighlight = 1;
    st->ForceEffectShaderPremultAlpha = 0;
    st->ForceDisableSSR = 0;
    st->ForceDisableGodrays = 0;
    st->ForceDisableDirLights = 0;
    st->PendingForceDisableSSR = 0;
    st->PendingForceDisableGodrays = 0;
    st->PendingForceDisableDirLights = 0;

    memset(st->pShadowSceneNode, 0, sizeof(st->pShadowSceneNode));
    st->fTimerValues[5] = 0.0f;

    return st;
}
}   // namespace f4m_1427d5ef0

// @f4 0x1427d60a0
// BSShaderManager::State::~State   bsshadermanager.cpp:226
namespace f4m_1427d60b0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427d60b0_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427d60b0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSShaderManager_State_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
    if (!(value131 == 0)) {
        const uint32_t atomicValue251 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue251 != 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1427d60b0_22*>(value131)->Invoke();
        }
    }
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value371 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value371);
            reinterpret_cast<DispatchInterface1427d60b0_37*>(value371)->Invoke();
        }
    }
}
}   // namespace f4m_1427d60b0

// @f4 0x1427d60f0
// BSShaderManager::SetInterior   bsshadermanager.cpp:544
namespace f4m_1427d6100 {
extern uint8_t DAT_146721bc4;
extern float BSShadowLight_fFadeDistance;
extern float BSShadowLight_fFadeDistanceSquared;

void BSShaderManager_SetInterior(uint8_t value)
{
    DAT_146721bc4 = value;
    BSShadowLight_fFadeDistance = 200000.0f;
    BSShadowLight_fFadeDistanceSquared = 40000000000.0f;
}
}   // namespace f4m_1427d6100

// @f4 0x1427d6120
// BSShaderManager::SetEmittanceRecurse   bsshadermanager.cpp:731
namespace f4m_1427d6130 {
extern "C" void BSVisit_TraverseScenegraphGeometries(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetEmittanceRecurse(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        BSVisit_TraverseScenegraphGeometries(param_rcx, &ptr);
    }
}
}   // namespace f4m_1427d6130

// @f4 0x1427d6150
// BSShaderManager::SetExternalEmittanceRecurse   bsshadermanager.cpp:770
namespace f4m_1427d6160 {
extern "C" void BSVisit_TraverseScenegraphGeometries_2(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetExternalEmittanceRecurse(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        BSVisit_TraverseScenegraphGeometries_2(param_rcx, &ptr);
    }
}
}   // namespace f4m_1427d6160

// @f4 0x1427d6180
// BSShaderManager::SetShadowSceneNode   bsshadermanager.cpp:784
namespace f4m_1427d6190 {
extern void* BSShaderManager_St[];

// Stores value in slot index of the global table at 0x146721b70.
void BSShaderManager_SetShadowSceneNode(int32_t index, void* value)
{
    BSShaderManager_St[index] = value;
}
}   // namespace f4m_1427d6190

// @f4 0x1427d61a0
// BSShaderManager::SetFogProperty   bsshadermanager.cpp:798
namespace f4m_1427d61b0 {
extern void* BSShaderManager_St[];
void ShadowSceneNode_SetFogProperty(void* entry);

// Calls ShadowSceneNode_SetFogProperty on slot index of the table at 0x146721b70.
void BSShaderManager_SetFogProperty(int32_t index)
{
    ShadowSceneNode_SetFogProperty(BSShaderManager_St[index]);
}
}   // namespace f4m_1427d61b0

// @f4 0x1427d61c0
// BSShaderManager::GetFogProperty   bsshadermanager.cpp:793
namespace f4m_1427d61d0 {
extern void* BSShaderManager_St[];

// The pointer at +0x230 of entry index of the table at 0x146721b70.
void* BSShaderManager_GetFogProperty(int32_t index)
{
    return *reinterpret_cast<void**>(static_cast<char*>(BSShaderManager_St[index]) + 0x230);
}
}   // namespace f4m_1427d61d0

// @f4 0x1427d6380
// BSShaderManager::ReloadTexture   bsshadermanager.cpp:1072
namespace f4m_1427d6390 {
int32_t BSTextureDB_Reload(const char* text);

// True for an empty or missing text, or one BSTextureDB_Reload does not classify as 3.
bool BSShaderManager_ReloadTexture(const char* text)
{
    if (text && *text) {
        return BSTextureDB_Reload(text) != 3;
    }
    return true;
}
}   // namespace f4m_1427d6390

// @f4 0x1427d63b0
// BSShaderManager::SetRenderMode   bsshadermanager.cpp:1097
namespace f4m_1427d63c0 {
extern uint32_t BSShaderManager_usRenderMode;
extern void* BSShaderAccumulator_pRegisterObjectFunc[];
extern void* BSShaderAccumulator_pFinishAccumulatingFunc[];
extern void* BSShaderAccumulator_RegisterObjectCurrent;
extern void* BSShaderAccumulator_FinishAccumulatingCurrent;

// Selects entry index of both tables (entry 0 when it is empty) as the current pair.
void BSShaderManager_SetRenderMode(uint32_t index)
{
    BSShaderManager_usRenderMode = index;
    void* first = BSShaderAccumulator_pRegisterObjectFunc[index];
    if (!first) {
        first = BSShaderAccumulator_pRegisterObjectFunc[0];
    }
    BSShaderAccumulator_RegisterObjectCurrent = first;
    void* second = BSShaderAccumulator_pFinishAccumulatingFunc[index];
    if (!second) {
        second = BSShaderAccumulator_pFinishAccumulatingFunc[0];
    }
    BSShaderAccumulator_FinishAccumulatingCurrent = second;
}
}   // namespace f4m_1427d63c0

// @f4 0x1427d6410
// BSShaderManager::SetFlatAmbientColor   bsshadermanager.cpp:1398
namespace f4m_1427d6420 {
class NiColor {
public:
    float r, g, b;
};
class NiColorA {
public:
    float r, g, b, a;
};
class NiPoint4 {
public:
    float x, y, z, w;

    // Q14: Matrix rows use component-wise assignment.
    NiPoint4& operator=(const NiPoint4& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
class BSShaderManager {
public:
    static void SetFlatAmbientColor(const NiColor& arColor);
};

extern NiColor BSShaderManager_DirectionalAmbientColorsA[3][2];
extern const NiMatrix3 NiMatrix3_ZERO;
extern NiTransform DAT_146721c30;
extern const NiColorA NiColorA_BLACK;
extern __declspec(align(16)) NiColorA DAT_146721cb0;
extern bool DAT_146721cc0;

// src: PC_PDB_2019 0x1427d6420
void BSShaderManager::SetFlatAmbientColor(const NiColor& arColor) {
    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned side = 0; side < 2; ++side)
            BSShaderManager_DirectionalAmbientColorsA[axis][side] = arColor;
    }
    DAT_146721c30.rotate = NiMatrix3_ZERO;
    DAT_146721c30.translate.x = arColor.r;
    DAT_146721c30.translate.y = arColor.g;
    DAT_146721c30.translate.z = arColor.b;
    DAT_146721c30.scale = 1.0f;
    DAT_146721cb0 = NiColorA_BLACK;
    DAT_146721cc0 = false;
}
}   // namespace f4m_1427d6420

// @f4 0x1427d64d0
// BSShaderManager::SetDirectionalAmbientColors   bsshadermanager.cpp:1428
namespace f4m_1427d64e0 {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint NiColor_BLACK;
extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform DAT_146721c30;

extern AxisPoint DAT_146721cb0;
extern float DAT_146721cbc;
extern bool DAT_146721cc0;

void BSShaderManager_SetDirectionalAmbientColors(const AxisLine* lines, const AxisPoint& weights, float scale)
{
    AxisPoint center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        BSShaderManager_DirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_DirectionalAmbientColorsA[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        DAT_146721c30.basis[i].direction = (end - start) * 0.5f;
    }
    DAT_146721c30.translation = center * (1.0f / 6.0f);
    DAT_146721c30.scale = 1.0f;
    DAT_146721cc0 = weights.x + weights.y + weights.z > 0.0f;
    DAT_146721cb0.x = weights.x;
    DAT_146721cb0.y = weights.y;
    DAT_146721cb0.z = weights.z;
    DAT_146721cbc = scale > 1.0f ? scale : 1.0f;
}
}   // namespace f4m_1427d64e0

// @f4 0x1427d67a0
// BSShaderManager::GetDirectionalAmbientColors   bsshadermanager.cpp:1471
namespace f4m_1427d67b0 {
struct AxisPoint {
    float x, y, z;

    float &operator[](unsigned axis) {
        return (&x)[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    union {
        float v[4];
        __m128 reg;
    };
    AxisVector &operator+=(AxisVector rhs) {
        reg = _mm_add_ps(reg, rhs.reg);
        return *this;
    }
    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform DAT_146721c30;
extern AxisPoint NiPoint3_ZERO;

void BSShaderManager_GetDirectionalAmbientColors(AxisLine *lines, bool cached) {
    if (cached) {
        for (unsigned i = 0; i < 3; ++i)
            for (int j = 0; j < 2; ++j) {
                lines[i].ends[j] = BSShaderManager_DirectionalAmbientColorsA[i].ends[j];
            }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = NiPoint3_ZERO;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform &t = DAT_146721c30;
            AxisVector offset;
            offset.v[0] = t.translation.x;
            offset.v[1] = t.translation.y;
            offset.v[2] = t.translation.z;
            __declspec(align(16)) float rotated[4];
            rotated[0] = t.basis[1][0] * unit.y + t.basis[0][0] * unit.x + t.basis[2][0] * unit.z;
            rotated[1] = t.basis[1][1] * unit.y + t.basis[0][1] * unit.x + t.basis[2][1] * unit.z;
            rotated[2] = t.basis[1][2] * unit.y + t.basis[0][2] * unit.x + t.basis[2][2] * unit.z;
            AxisVector step;
            step.reg = _mm_mul_ps(_mm_load_ps(rotated), _mm_set1_ps(t.scale));
            AxisVector result = offset + step;
            __m128 point = result.reg;
            lines[axis].ends[end].x = point.m128_f32[0];
            lines[axis].ends[end].y = point.m128_f32[1];
            lines[axis].ends[end].z = point.m128_f32[2];
        }
    }
}
}   // namespace f4m_1427d67b0

// @f4 0x1427d69b0
// BSShaderManager::SetLocalDirectionalAmbientColors   bsshadermanager.cpp:1514
namespace f4m_1427d69c0 {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint NiColor_BLACK;
extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform DAT_146721c70;

void BSShaderManager_SetLocalDirectionalAmbientColors(const AxisLine* lines)
{
    AxisPoint center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        DAT_146721c70.basis[i].direction = (end - start) * 0.5f;
    }
    DAT_146721c70.translation = center * (1.0f / 6.0f);
    DAT_146721c70.scale = 1.0f;
}
}   // namespace f4m_1427d69c0

// @f4 0x1427d6c10
// BSShaderManager::GetLocalDirectionalAmbientColors   bsshadermanager.cpp:1551
namespace f4m_1427d6c20 {
struct AxisPoint {
    union {
        struct {
            float x, y, z;
        };
        float coordinates[3];
    };

    float& operator[](unsigned axis) {
        return coordinates[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    // Only the three spatial lanes are stored in an endpoint.
    union {
        float coordinates[3];
        __m128 packed;
    };

    AxisVector operator*(float scale) const {
        AxisVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    AxisVector& operator+=(AxisVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform DAT_146721c70;
extern AxisPoint NiPoint3_ZERO;

void BSShaderManager_GetLocalDirectionalAmbientColors(AxisLine* lines, bool cached) {
    if (cached) {
        for (unsigned axis = 0; axis < 3; ++axis) {
            for (int end = 0; end < 2; ++end) {
                lines[axis].ends[end] = BSShaderManager_LocalDirectionalAmbientColorsA[axis].ends[end];
            }
        }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = NiPoint3_ZERO;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform& transform = DAT_146721c70;
            AxisVector offset;
            offset.coordinates[0] = transform.translation.x;
            offset.coordinates[1] = transform.translation.y;
            offset.coordinates[2] = transform.translation.z;
            AxisVector rotated;
            rotated.coordinates[0] = transform.basis[1][0] * unit.y + transform.basis[0][0] * unit.x +
                                     transform.basis[2][0] * unit.z;
            rotated.coordinates[1] = transform.basis[1][1] * unit.y + transform.basis[0][1] * unit.x +
                                     transform.basis[2][1] * unit.z;
            rotated.coordinates[2] = transform.basis[1][2] * unit.y + transform.basis[0][2] * unit.x +
                                     transform.basis[2][2] * unit.z;
            const AxisVector result = offset + rotated * transform.scale;
            lines[axis].ends[end].x = result.coordinates[0];
            lines[axis].ends[end].y = result.coordinates[1];
            lines[axis].ends[end].z = result.coordinates[2];
        }
    }
}
}   // namespace f4m_1427d6c20

// @f4 0x1427d6e20
// BSShaderManager::UpdateSLIMode   bsshadermanager.cpp:1599
namespace f4m_1427d6e30 {
// Does nothing (an empty override or callback).
void BSShaderManager_UpdateSLIMode()
{
}
}   // namespace f4m_1427d6e30

// @f4 0x1427d6e30
// BSShaderManager::ReloadShaders   bsshadermanager.cpp:818
namespace f4m_1427d6e40 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t BSShaderManager_pspShader[];
extern uint64_t ImageSpaceManager_pInstance;
extern void BSSystemFileStreamer_UncacheAll(uint8_t);
extern void ImageSpaceManager_ReloadShaders(uint64_t);
extern void BSDismemberCompute_ReloadShaders(void);
extern void BSDFDecals_Compute_ReloadShaders(void);
extern void BSSkinnedDecalCompute_ReloadShaders(void);
extern void BSMeshCombinerComputeShader_ReloadShaders(void);

void BSShaderManager_ReloadShaders(uint8_t argument1)
{
  int64_t *value1;
  int64_t *value2;
  int64_t value3;

  BSSystemFileStreamer_UncacheAll((uint8_t)(1));
  value2 = (int64_t *)BSShaderManager_pspShader;
  value3 = 0xd;
  do {
    value1 = (int64_t *)*value2;
    if (value1 != (int64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  ImageSpaceManager_ReloadShaders((uint64_t)(ImageSpaceManager_pInstance));
  BSDFDecals_Compute_ReloadShaders();
  BSDismemberCompute_ReloadShaders();
  BSSkinnedDecalCompute_ReloadShaders();
  BSMeshCombinerComputeShader_ReloadShaders();
  return;
}
}   // namespace f4m_1427d6e40

// @f4 0x1427d6eb0
// BSShaderManager::ReloadShaders   bsshadermanager.cpp:858
namespace f4m_1427d6ec0 {
// Does nothing (an empty override or callback).
void BSShaderManager_ReloadShaders_2()
{
}
}   // namespace f4m_1427d6ec0

// @f4 0x1427d6ec0
// BSShaderManager::RegisterShaderLoader   bsshadermanager.cpp:883
namespace f4m_1427d6ed0 {
// Does nothing (an empty override or callback).
void BSShaderManager_RegisterShaderLoader()
{
}
}   // namespace f4m_1427d6ed0

// @f4 0x1427d6ed0
// BSShaderManager::UnregisterShaderLoader   bsshadermanager.cpp:900
namespace f4m_1427d6ee0 {
// Does nothing (an empty override or callback).
void BSShaderManager_UnregisterShaderLoader()
{
}
}   // namespace f4m_1427d6ee0

// @f4 0x1427d6ee0
// BSShaderManager::SetLoadedRange   bsshadermanager.cpp:916
namespace f4m_1427d6ef0 {
// BSShaderManager::SetLoadedRange  // src: PDB 1.10.155
// Stores the loaded rectangle's centre and half-extents into the global range.

extern float DAT_146721bb4; // r
extern float DAT_146721bb8; // g
extern float DAT_146721bbc; // b
extern float DAT_146721bc0; // a

struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
};

void BSShaderManager_SetLoadedRange(tagRECT* apLoadedRect)
{
    int halfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    int halfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;

    DAT_146721bb4 = (float)apLoadedRect->left + (float)halfWidth;
    DAT_146721bb8 = (float)apLoadedRect->bottom + (float)halfHeight;
    DAT_146721bbc = (float)halfWidth;
    DAT_146721bc0 = (float)halfHeight;
}
}   // namespace f4m_1427d6ef0

// @f4 0x1427d6f50
// BSShaderManager::ClearAllRenderPasses   bsshadermanager.cpp:1584
namespace f4m_1427d6f60 {
struct Node_1427d6f60
{
    uint32_t        BSPortalGraph_GetAlwaysRenderArrayCount();               // child count
    Node_1427d6f60* BSPortalGraph_GetAlwaysRenderAt(uint32_t index); // child
};

struct Root_1427d6f60
{
    uint8_t         unk000[0x238];
    Node_1427d6f60* children; // 0x238
};

extern Root_1427d6f60* BSShaderManager_St;

inline Node_1427d6f60* Children_1427d6f60()
{
    return BSShaderManager_St->children;
}

void BSShaderUtil_ClearRenderPasses(void* object);

// Processes the root and then each of its children.
void BSShaderManager_ClearAllRenderPasses()
{
    BSShaderUtil_ClearRenderPasses(BSShaderManager_St);
    if (Children_1427d6f60())
    {
        for (uint32_t i = 0; i < Children_1427d6f60()->BSPortalGraph_GetAlwaysRenderArrayCount(); ++i)
        {
            BSShaderUtil_ClearRenderPasses(Children_1427d6f60()->BSPortalGraph_GetAlwaysRenderAt(i));
        }
    }
}
}   // namespace f4m_1427d6f60

// @f4 0x1427d6fe0
// BSShaderManager::GetCurrentAccumulator   bsshadermanager.cpp:694
namespace f4m_1427d6ff0 {
extern void* BSShaderManager_pCurrentShaderAccumulator;

void* BSShaderManager_GetCurrentAccumulator()
{
    return BSShaderManager_pCurrentShaderAccumulator;
}
}   // namespace f4m_1427d6ff0

// @f4 0x1427d6ff0
// BSShaderManager::SetCurrentAccumulator   bsshadermanager.cpp:702
namespace f4m_1427d7000 {
extern void* BSShaderManager_pCurrentShaderAccumulator;

void BSShaderManager_SetCurrentAccumulator(void* rcx)
{
    BSShaderManager_pCurrentShaderAccumulator = rcx;
}
}   // namespace f4m_1427d7000

// @f4 0x1427d7000
// BSShaderManager::RecursiveSetForcedDarkness   bsshadermanager.cpp:1139
namespace f4m_1427d7010 {
struct FloatTarget_1427d7010
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint8_t field08[0xc4];           
    float value;                   
};

struct Holder_1427d7010
{
    uint8_t unk00[0x138];          
    FloatTarget_1427d7010* target; 
};

struct Parent_1427d7010
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Holder_1427d7010* unk40();
    uint8_t field08[0x120];          
    Parent_1427d7010** children;   
    uint8_t unk130[2];             
    uint16_t childCount;           
};

extern uint8_t BSLightingShaderProperty_ms_RTTI;
extern uint8_t BSGrassShaderProperty_ms_RTTI;

void BSShaderManager_RecursiveSetForcedDarkness(Parent_1427d7010* parent, float value)
{
    Holder_1427d7010* holder = parent->unk40();
    if (holder)
    {
        FloatTarget_1427d7010* target = holder->target;
        if (target)
        {
            if (target->unk10() == &BSLightingShaderProperty_ms_RTTI || target->unk10() == &BSGrassShaderProperty_ms_RTTI)
                target->value = value;
        }
    }

    if (parent->unk20())
    {
        for (uint32_t index = 0; index < parent->childCount; ++index)
        {
            Parent_1427d7010* child = parent->children[index];
            if (child)
                BSShaderManager_RecursiveSetForcedDarkness(child, value);
        }
    }
}
}   // namespace f4m_1427d7010

// @f4 0x1427d70c0
// BSShaderManager::ClearAllShaderPassStages   bsshadermanager.cpp:1180
namespace f4m_1427d70d0 {
// Does nothing (an empty override or callback).
void BSShaderManager_ClearAllShaderPassStages()
{
}
}   // namespace f4m_1427d70d0

// @f4 0x1427d70d0
// BSShaderManager::SetFOV   bsshadermanager.cpp:1188
namespace f4m_1427d70e0 {
extern float DAT_143086c84;  // degrees to radians
extern float DAT_143086c8c;  // reference half angle, radians
extern float BSParticleShader_fFOVAdjust;  // field-of-view scale

// Tangent from sine and cosine.
inline float TangentOf(float angle) {
    return sinf(angle) / cosf(angle);
}

// Sets the field-of-view scale: tan of half the new angle relative to the reference half angle.
void BSShaderManager_SetFOV(float fieldOfView) {
    float halfAngle = fieldOfView * 0.5f * DAT_143086c84;
    BSParticleShader_fFOVAdjust = TangentOf(halfAngle) / TangentOf(DAT_143086c8c);
}
}   // namespace f4m_1427d70e0

// @f4 0x1427d7260
// BSShaderManager::AddToMapForInstancing   bsshadermanager.cpp:1348
namespace f4m_1427d7270 {
extern char BSShaderManager_IMap[];
void* BSVisit_TraverseScenegraphAVObjects(void* object, void** value);

// Calls BSVisit_TraverseScenegraphAVObjects with the address of the global at 0x1438c50c8.
void* BSShaderManager_AddToMapForInstancing(void* object)
{
    void* value = BSShaderManager_IMap;
    return BSVisit_TraverseScenegraphAVObjects(object, &value);
}
}   // namespace f4m_1427d7270

// @f4 0x1427d7290
// BSShaderManager::FinishInstancing   bsshadermanager.cpp:1358
namespace f4m_1427d72a0 {
// src: PC_PDB_2019 0x1427d72a0

struct InstancingEntry
{
    void* m_a;              // 0x00
    void* m_b;              // 0x08
    void* m_instancing;     // 0x10
};

struct InstancingCounts
{
    int m_count;            // 0x00
    int m_active;           // 0x04
    int m_total;            // 0x08
};

class BSShaderManager
{
public:
    static void FinishInstancing();
};

extern InstancingEntry* DAT_1438c50f0;
extern InstancingCounts DAT_1438c50d4;

extern "C" void lambda_76939555_op_call(void* self, void* a, void* b);

void BSShaderManager::FinishInstancing()
{
    if (DAT_1438c50f0 != 0)
    {
        int count = DAT_1438c50d4.m_count;
        if (count != 0)
        {
            InstancingEntry* entry = DAT_1438c50f0;
            while (count)
            {
                --count;
                if (entry->m_instancing != 0)
                {
                    char closure;
                    lambda_76939555_op_call(&closure, entry->m_a, entry->m_b);
                    entry->m_instancing = 0;
                }
                ++entry;
            }
            DAT_1438c50d4.m_active = DAT_1438c50d4.m_count;
            DAT_1438c50d4.m_total = DAT_1438c50d4.m_count;
        }
        else
        {
            DAT_1438c50d4.m_active = DAT_1438c50d4.m_count;
            DAT_1438c50d4.m_total = DAT_1438c50d4.m_count;
        }
    }
    else
    {
        DAT_1438c50d4.m_count = 0;
        DAT_1438c50d4.m_active = 0;
        DAT_1438c50d4.m_total = 0;
    }
}
}   // namespace f4m_1427d72a0

// @f4 0x1427d7340
// BSShaderManager::BSShaderManager   bsshadermanager.cpp:347
namespace f4m_1427d7350 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount(){_InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));}
    void DecRefCount(){unsigned int remaining=_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));if(remaining==0)DeleteThis();}
};
class NiTexture:public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* object){T* old=m_pObject;if(old!=object){if(object)object->IncRefCount();m_pObject=object;if(old)old->DecRefCount();}return *this;}
};
class NiColor {public:float r,g,b;};
class BSShaderManager {
    BSShaderManager();
public:static void SetFlatAmbientColor(const NiColor&);
};
extern void* BSShaderManager_pTimerFunction;
extern bool BSShaderManager_bInitialized,BSShaderManager_bImageSpaceEffects,BSShaderManager_bOcclusionQuery,DAT_146721c19;
extern unsigned int BSShaderManager_iSelfIllumCount;
extern NiPointer<NiTexture> BSShaderManager_pspShader[13];
extern const float DAT_143086c88,DAT_143086c8c;
extern float BSParticleShader_fFOVAdjust;
extern void* BSShaderManager_spCamera;
extern void* ImageSpaceManager_pInstance;
extern const NiColor NiColor_WHITE;
// src: PC_PDB_2019 0x1427d7350
BSShaderManager::BSShaderManager() {
    BSShaderManager_pTimerFunction=0;
    BSShaderManager_bInitialized=false;
    for(int i=0;i<13;++i)BSShaderManager_pspShader[i]=static_cast<NiTexture*>(0);
    DAT_146721c19=false;
    BSShaderManager_bImageSpaceEffects=true;
    BSShaderManager_iSelfIllumCount=0;
    BSShaderManager_bOcclusionQuery=false;
    BSParticleShader_fFOVAdjust=(sinf(DAT_143086c88)/cosf(DAT_143086c88))/(sinf(DAT_143086c8c)/cosf(DAT_143086c8c));
    BSShaderManager_spCamera=0;
    ImageSpaceManager_pInstance=0;
    SetFlatAmbientColor(NiColor_WHITE);
}
}   // namespace f4m_1427d7350

// @f4 0x1427d7450
// <lambda_76939555118b93b7ec8519f76f5c29bd>::operator()   bsshadermanager.cpp:1361
namespace f4m_1427d7460 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown1427d7460Allocate(MemoryManager& manager, size_t size, uint32_t alignment, bool aligned)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, alignment, aligned);
}

inline void Unknown1427d7460Deallocate(MemoryManager& manager, void* block)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&manager, &DAT_1438cce00);
    }
    manager.Deallocate(block, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1427d7460Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The out-of-line destructors of the BSTArray bases.  src: f4decomp_symbols.json
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

class BSGeometry;
class NiAVObject;

// A group of geometry drawn as instances.  src: f4decomp_symbols.json (BSInstanceGroup)
class BSInstanceGroup {
public:
    BSInstanceGroup() throw();
    virtual ~BSInstanceGroup();
    virtual void DeleteThis();

    void Add(BSGeometry* geometry);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
    char unk0c[0xbc - 0x0c];
    float unkbc;
    char unkc0[0x108 - 0xc0];
    uint64_t flags;
};

// A counted reference to an instance group.
class Unknown1427d7460Ptr {
public:
    explicit Unknown1427d7460Ptr(BSInstanceGroup* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    Unknown1427d7460Ptr& operator=(BSInstanceGroup* newObject)
    {
        BSInstanceGroup* old = object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    BSInstanceGroup* operator->() const { return object; }

    BSInstanceGroup* object;
};

// A BSTArray of instance groups on the heap allocator.
class Unknown1427d7460Groups : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1427d7460Ptr& operator[](uint32_t index) { return static_cast<Unknown1427d7460Ptr*>(data)[index]; }

    uint32_t Add()
    {
        Unknown1427d7460Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1427d7460Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1427d7460Ptr* slot = static_cast<Unknown1427d7460Ptr*>(data) + index;
            if (slot) {
                new (slot) Unknown1427d7460Ptr(nullptr);
            }
        }
        return index;
    }
};

// A BSTArray of geometry on the heap allocator.
class Unknown1427d7460GeometryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSGeometry*& operator[](int64_t index) { return static_cast<BSGeometry**>(data)[index]; }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
static const size_t kBSInstanceGroupSize = 0x55f0;

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);
};

// The object that holds the portal graph.
class Unknown1427d7460Scene {
public:
    char unk00[0x238];
    BSPortalGraph* portalGraph;
};

extern Unknown1427d7460Groups BSShaderManager_InstanceGroups;
extern Unknown1427d7460Scene* BSShaderManager_St;

// The visitor of BSShaderManager that turns a list of geometry into one instance group: the group is kept, attached
// to the portal graph as always rendered, and the list is freed.
// src: PC_PDB_2019 0x1427d7460
class Unknown1427d7460Visitor {
public:
    uint32_t lambda_76939555_op_call(void* parameter0, Unknown1427d7460GeometryArray* apGArray);
};

uint32_t Unknown1427d7460Visitor::lambda_76939555_op_call(void* parameter0, Unknown1427d7460GeometryArray* apGArray)
{
    uint32_t count = apGArray->size;
    if (static_cast<int32_t>(count) > 1) {
        uint32_t index = BSShaderManager_InstanceGroups.Add();
        BSShaderManager_InstanceGroups[index] = new (Unknown1427d7460Allocate(DAT_1438cc980, kBSInstanceGroupSize, 16, true)) BSInstanceGroup;
        BSInstanceGroup* created = BSShaderManager_InstanceGroups[index].object;
        created->flags |= 0x800;
        created->unkbc = 1.0f;
        BSInstanceGroup* group = BSShaderManager_InstanceGroups[index].object;
        for (int64_t i = 0; i < count; ++i) {
            group->Add((*apGArray)[i]);
        }
        BSShaderManager_St->portalGraph->AttachAlwaysRenderChild(reinterpret_cast<NiAVObject*>(BSShaderManager_InstanceGroups[index].object));
        apGArray->Destroy();
        Unknown1427d7460Deallocate(DAT_1438cc980, apGArray);
    }
    return 1;
}
}   // namespace f4m_1427d7460

// @f4 0x1427d7670
// <lambda_c2cd3784ea6a5802e94851f2dc7df448>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427d7680 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c2cd3784_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427d7680

// @f4 0x1427d7700
// <lambda_641810c858c10da2179e6357064ae42b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427d7710 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_641810c8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427d7710

// @f4 0x1427d7720
// <lambda_641810c858c10da2179e6357064ae42b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427d7730 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_641810c8(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427d7730

// @f4 0x1427d77e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:342
namespace f4m_1427d77f0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1427d77f0

// @f4 0x1427d7850
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_1427d7860 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1427d7860

// @f4 0x1427d7910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:962
namespace f4m_1427d7920 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1427d7920

// @f4 0x1427d79d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:962
namespace f4m_1427d79e0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1427d79e0
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1427d79e0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1427d79e0
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1427d79e0* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1427d79e0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void lambda_76939555_op_call(EntryOwner_1427d79e0* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_3(HashMap_1427d79e0* map, EntryOwner_1427d79e0* owner, bool freeBuckets)
{
    MapEntry_1427d79e0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    lambda_76939555_op_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427d79e0

// @f4 0x1427d7a90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:438
namespace f4m_1427d7aa0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7aa0

// @f4 0x1427d7c00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1058
namespace f4m_1427d7c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1427d7c10

// @f4 0x1427d7c90
// BSVisit::TraverseScenegraphAVObjects<DoAddToInstanceMap>   bsnodevisitation.h:394
namespace f4m_1427d7ca0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoAddToInstanceMap_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoAddToInstanceMap_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7ca0

// @f4 0x1427d7d60
// BSVisit::TraverseScenegraphGeometries<SetEmittanceFunctor>   bsnodevisitation.h:130
namespace f4m_1427d7d70 {
struct Node_1427d7d70;
struct Leaf_1427d7d70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1427d7d70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1427d7d70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1427d7d70* AsLeaf();
};

struct Node_1427d7d70 {
    uint8_t unk00[0x128];
    Object_1427d7d70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int SetEmittanceFunctor_op_call(void* visitor, Leaf_1427d7d70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1427d7d70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427d7d70* leaf = object->AsLeaf()) {
            result = SetEmittanceFunctor_op_call(visitor, leaf);
        } else if (Node_1427d7d70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427d7d70* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7d70

// @f4 0x1427d7e20
// BSVisit::TraverseScenegraphGeometries<SetExternalEmittanceFunctor>   bsnodevisitation.h:130
namespace f4m_1427d7e30 {
struct Node_1427d7e30;
struct Leaf_1427d7e30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1427d7e30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1427d7e30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1427d7e30* AsLeaf();
};

struct Node_1427d7e30 {
    uint8_t unk00[0x128];
    Object_1427d7e30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int SetExternalEmittanceFunctor_op_call(void* visitor, Leaf_1427d7e30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1427d7e30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427d7e30* leaf = object->AsLeaf()) {
            result = SetExternalEmittanceFunctor_op_call(visitor, leaf);
        } else if (Node_1427d7e30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427d7e30* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1427d7e30

// @f4 0x1427d7f00
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::BSTArray<BSGeometry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427d7f10 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f10

// @f4 0x1427d7f20
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427d7f30 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f30

// @f4 0x1427d7f40
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427d7f50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d7f50

// @f4 0x1427d81a0
// SettingT<INIPrefSettingCollection>::SettingT<INIPrefSettingCollection>   setting.h:992
namespace f4m_1427d81b0 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _1427d81b0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _1427d81b0_Coll* SettingT_pCollection;

struct _1427d81b0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _1427d81b0_Setting(void* a2, void* a3);
};

_1427d81b0_Setting::_1427d81b0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_1427d81b0

// @f4 0x1427d8250
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::~BSTArray<BSGeometry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427d8260 {
struct BSGeometry;  // BSGeometry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGeometryPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1427d8260

// @f4 0x1427d8290
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::~BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427d82a0 {
struct BSShaderTextureSet;  // BSShaderTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSShaderTextureSetPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1427d82a0

// @f4 0x1427d82d0
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1427d82e0 {
struct RefBase_1427d82e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1427d82e0 { RefBase_1427d82e0* obj; };

struct ScrapArr_1427d82e0 {
    Elem_1427d82e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_3();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1427d82e0::BSTArray_dtor_3() {
    Elem_1427d82e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1427d82e0

// @f4 0x1427d8370
// BSTHashMap<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable>::~BSTHashMap<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable>   bsthashmap.h:460
namespace f4m_1427d8380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_1427d8380

// @f4 0x1427d8380
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSReloadShaderI *,BSTDefaultScatterTable<BSFixedString,BSReloadShaderI *> > >::~BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSReloadShaderI *,BSTDefault   bsthashmap.h:163
namespace f4m_1427d8390 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_2(void*);

void BSTHashMapBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_2(&apArg1->m8);
}
}   // namespace f4m_1427d8390

// @f4 0x1427d8390
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *> > >::~BSTHashMap   bsthashmap.h:163
namespace f4m_1427d83a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMapBase_dtor_2(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_1427d83a0

// @f4 0x1427d83a0
// BSTScatterTable<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::~BSTScatterTable<BSFixedString,BSReloadShaderI *,BSTSc
namespace f4m_1427d83b0 {
void BSTScatterTableBase_dtor_2();

void BSTScatterTable_dtor(void)
{
    BSTScatterTableBase_dtor_2();
    return;
}
}   // namespace f4m_1427d83b0

// @f4 0x1427d83b0
// BSTScatterTable<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::~BSTScatterTable<unsig
namespace f4m_1427d83c0 {
void BSTScatterTableBase_dtor();

void BSTScatterTable_dtor_2(void)
{
    BSTScatterTableBase_dtor();
    return;
}
}   // namespace f4m_1427d83c0

// @f4 0x1427d83c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_1427d83d0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1427d83d0

// @f4 0x1427d8490
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1024
namespace f4m_1427d84a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1427d84a0

// @f4 0x1427d8620
// NiPointer<BSInstanceGroup>::operator=   nismartpointer.h:155
namespace f4m_1427d8630 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1427d8630

// @f4 0x1427d8660
// NiPointer<BSShader>::operator=   nismartpointer.h:155
namespace f4m_1427d8670 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1427d8670

// @f4 0x1427d8710
// DoAddToInstanceMap::operator()   bsshadermanager.cpp:1233
namespace f4m_1427d8720 {
void* AllocateDefaultAlignedBytes(unsigned __int64 size);
void BSCRC32_GenerateCRC_2(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_3(uint32_t* out, const void* data, uint32_t size, uint32_t seed);
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
extern void* BSLightingShaderProperty_ms_RTTI;

struct TextureSet {
    virtual void v00();
    virtual void DeleteThis();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual const void* GetTexturePath(uint32_t index);
    long refCount;
};

struct Material {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual uint32_t GetType();
    char pad08[0x70];
    TextureSet* textureSet; // +0x78
};

struct ShaderProperty {
    virtual void v00(); virtual void v01();
    virtual void* GetRTTI();
    char pad08[0x28];
    uint64_t flags;     // +0x30
    char pad38[0x20];
    Material* material; // +0x58
};

struct AlphaProperty {
    char pad00[0x28];
    uint16_t flags; // +0x28
};

struct Shape {
    char pad00[0x130];
    AlphaProperty* alpha;   // +0x130
    ShaderProperty* shader; // +0x138
    void* skin;             // +0x140
    uint64_t vertexDesc;    // +0x148
};

struct Object {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual Shape* AsShape();
    char pad08[0x100];
    uint8_t flags; // +0x108
};

struct ShapeList : BSTArrayHeapAllocator, BSTArrayBase {};

struct MaterialKey {
    uint32_t type;
    uint32_t textures[6];
    uint32_t srcBlend;
    uint32_t dstBlend;
    bool blend;
    bool flagA;
    bool flagB;
    bool flagC;
};

inline uint32_t HashKey(const uint64_t& k)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, k, 0);
    return hash;
}

struct BatchMap;
struct BatchMapEntry;
bool BSTScatterTableKernel_SetAt(BatchMap* map, void* entries, uint32_t hash, uint64_t* key, ShapeList** value, uint8_t* out);
void BSTScatterTableBase_Rehash(BatchMap* map);

struct BatchMap {
    struct Entry {
        uint64_t key;
        ShapeList* value;
        Entry* next;
    };

    Entry* Find(const uint64_t& k) const
    {
        uint32_t hash = HashKey(k);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(const uint64_t& k, ShapeList*& v) const
    {
        Entry* e = Find(k);
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};


struct BatchTable {
    uint64_t pad00;
    BatchMap map; // +0x08
};

struct Batcher {
    BatchTable* table;
};

int DoAddToInstanceMap_op_call(Batcher* self, Object* object)
{
    if (object->flags & 1)
        return 2;

    Shape* shape = object->AsShape();
    if (shape && !shape->skin) {
        ShaderProperty* shader = shape->shader;
        if (shader && shader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
            if (!((shader->flags & 0x2000000000000000ULL) > 0)) {
                AlphaProperty* alpha = shape->alpha;
                if (!alpha || !(alpha->flags & 1) || (shader->flags & 0x4000000) > 0) {
                    Material* material = shader->material;
                    TextureSet* textureSet = material->textureSet;
                    if (textureSet)
                        _InterlockedIncrement(&textureSet->refCount);

                    MaterialKey key;
                    key.type = material->GetType();
                    if (textureSet) {
                        BSCRC32_GenerateCRC_2(&key.textures[0], textureSet->GetTexturePath(0), 2, 0);
                        BSCRC32_GenerateCRC_2(&key.textures[1], textureSet->GetTexturePath(1), 2, 0);
                        BSCRC32_GenerateCRC_2(&key.textures[2], textureSet->GetTexturePath(2), 2, 0);
                        BSCRC32_GenerateCRC_2(&key.textures[3], textureSet->GetTexturePath(7), 2, 0);
                        BSCRC32_GenerateCRC_2(&key.textures[4], textureSet->GetTexturePath(4), 2, 0);
                        BSCRC32_GenerateCRC_2(&key.textures[5], textureSet->GetTexturePath(2), 2, 0);
                    } else {
                        key.textures[0] = 0;
                        key.textures[1] = 0;
                        key.textures[2] = 0;
                        key.textures[3] = 0;
                        key.textures[4] = 0;
                        key.textures[5] = 0;
                    }
                    if (alpha) {
                        key.blend = alpha->flags & 1;
                        key.srcBlend = (alpha->flags >> 1) & 0xf;
                        key.dstBlend = (alpha->flags >> 5) & 0xf;
                    } else {
                        key.blend = false;
                        key.srcBlend = 6;
                        key.dstBlend = 7;
                    }
                    key.flagA = (shader->flags & 0x4000000) > 0;
                    key.flagB = (shader->flags & 0x1000) > 0;
                    key.flagC = (shader->flags & 0x2000000000000000ULL) > 0;

                    uint32_t crc = 0;
                    BSCRC32_GenerateCRC_3(&crc, &key, sizeof(key), 0);
                    uint64_t id = ((uint64_t)crc << 32) | shape->vertexDesc;

                    uint64_t key2 = id;

                    ShapeList* list;
                    ShapeList* slot;
                    if (self->table->map.Lookup(id, slot)) {
                        list = slot;
                    } else {
                        list = (ShapeList*)AllocateDefaultAlignedBytes(sizeof(ShapeList));
                        if (list) {
                            BSTArrayHeapAllocator_ctor(list);
                            BSTArrayBase_ctor(static_cast<BSTArrayBase*>(list));
                            slot = list;
                        } else {
                            list = 0;
                            slot = 0;
                        }
                        BatchMap* map = &self->table->map;
                        uint32_t hash = HashKey(id);
                        uint8_t out;
                        while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, &key2, &slot, &out))
                            BSTScatterTableBase_Rehash(map);
                    }
                    uint32_t index = list->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(list), list->capacity, sizeof(Shape*));
                    if (index != (uint32_t)-1) {
                        Shape** item = &((Shape**)list->data)[index];
                        if (item)
                            *item = shape;
                    }

                    if (textureSet) {
                        if (_InterlockedDecrement(&textureSet->refCount) == 0)
                            textureSet->DeleteThis();
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427d8720

// @f4 0x1427d8b20
// SetEmittanceFunctor::operator()   bsshadermanager.cpp:712
namespace f4m_1427d8b30 {
// A 12-byte integer triple.  src: reasoned name
struct Triple
{
    uint32_t m_auValue[3];
};

// The object whose virtual type is queried.  src: reasoned name
class Target
{
public:
    virtual void Slot0();        // 0x00
    virtual void Slot1();        // 0x08
    virtual void* GetType();     // 0x10

    uint8_t m_auUnk008[0x28];    // 0x18
    volatile uint32_t m_uiFlags; // 0x30
    uint8_t m_auUnk034[0x84];    // 0x34
    Triple* m_pTriple;           // 0xb8
};

// The argument that references the target.  src: reasoned name
struct Arg
{
    uint8_t m_auUnk000[0x138];
    Target* m_pTarget;           // 0x138
};

// The object that supplies the source triple.  src: reasoned name
struct Source
{
    Triple* m_pTriple;           // 0x00
};

extern "C" char BSLightingShaderProperty_ms_RTTI;

// Copies the triple into a matching target of the right type.  src: reasoned name
int32_t SetEmittanceFunctor_op_call(Source* pSource, Arg* pArg)
{
    Target* pTarget = pArg->m_pTarget;
    if (pTarget != NULL)
    {
        uint64_t uiFlags = pTarget->m_uiFlags;
        if ((uiFlags & 0x20000000) > 0)
        {
            if (pTarget->GetType() == &BSLightingShaderProperty_ms_RTTI)
            {
                Triple* pDst = pTarget->m_pTriple;
                Triple* pSrc = pSource->m_pTriple;
                *pDst = *pSrc;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1427d8b30

// @f4 0x1427d8b80
// SetExternalEmittanceFunctor::operator()   bsshadermanager.cpp:745
namespace f4m_1427d8b90 {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_CONTINUE = 0,
        BSVC_STOP = 1
    };
}

class NiColor;

class NiRTTI;

class BSShaderProperty
{
public:
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI();    // 0x10

    void SetFlag(uint32_t flag, bool value);

    char pad08[0x2c - 0x08];
    uint32_t emitMultiple;              // 0x2c
    uint64_t flags;                     // 0x30
    char pad38[0x78 - 0x38];
    NiColor* pEmitColor;                // 0x78
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void ReplaceEmitColor(NiColor* apColor);
};

class BSGeometry
{
public:
    char pad00[0x138];
    BSShaderProperty* shaderProperty;   // 0x138
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern NiRTTI BSEffectShaderProperty_ms_RTTI;

class SetExternalEmittanceFunctor
{
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    NiColor* pEmitColor;
};

// src: PC_PDB_2019 0x1427d8b90
BSVisit::BSVisitControl SetExternalEmittanceFunctor::operator()(BSGeometry* apGeometry)
{
    BSShaderProperty* pShader = apGeometry->shaderProperty;
    if (pShader && (pShader->flags & 0x20000000) > 0)
    {
        if (pShader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
        {
            ((BSLightingShaderProperty*)pShader)->ReplaceEmitColor(pEmitColor);
        }
        else if (pShader->GetRTTI() == &BSEffectShaderProperty_ms_RTTI)
        {
            NiColor* color = pEmitColor;
            pShader->pEmitColor = color;
            pShader->SetFlag(0x3e, color == 0);
            pShader->emitMultiple = 0x7fffffff;
        }
    }
    return BSVisit::BSVC_CONTINUE;
}
}   // namespace f4m_1427d8b90

// @f4 0x1427d8c20
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1427d8c30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1427d8c30

// @f4 0x1427d8ca0
// BSTScatterTableEntry<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1427d8cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427d8cb0

// @f4 0x1427d8d00
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1427d8d10 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object1427d8d10 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1427d8d10* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1427d8d10* Object1427d8d10::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427d8d10

// @f4 0x1427d8d50
// NiPointer<BSInstanceGroup>::`scalar deleting destructor'
namespace f4m_1427d8d60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427d8d60

// @f4 0x1427d8dc0
// ImageSpaceManager::`scalar deleting destructor'
namespace f4m_1427d8dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceManager_dtor(void*, int);

void* ImageSpaceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427d8dd0

// @f4 0x1427d8e40
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427d8e50 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_1427d8e50

// @f4 0x1427d8ea0
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427d8eb0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSShaderTextureSet* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSShaderTextureSetPtrArray::Add(BSShaderTextureSet* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSShaderTextureSet**>(data)[index]) BSShaderTextureSet*(item);
    }
    return index;
}
}   // namespace f4m_1427d8eb0

// @f4 0x1427d8f00
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1427d8f10 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_2(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_1427d8f10

// @f4 0x1427d8f60
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427d8f70 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGeometryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGeometry*));
}
}   // namespace f4m_1427d8f70

// @f4 0x1427d8fa0
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427d8fb0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSShaderTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSShaderTextureSet*));
}
}   // namespace f4m_1427d8fb0

// @f4 0x1427d8fe0
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427d8ff0 {
struct NiPointerBSInstanceGroup;  // NiPointer<BSInstanceGroup>

// BSTArray<NiPointer<BSInstanceGroup>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSInstanceGroupArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSInstanceGroup>) */);
}
}   // namespace f4m_1427d8ff0

// @f4 0x1427d9020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1427d9030 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427d9030

// @f4 0x1427d9070
// BSTArray<BSGeometry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427d9080 {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGeometryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d9080

// @f4 0x1427d90a0
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427d90b0 {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShaderTextureSetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d90b0

// @f4 0x1427d90d0
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427d90e0 {
struct RefBase_1427d90e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1427d90e0 {
    RefBase_1427d90e0* obj;
};
struct Elem16_1427d90e0 {
    RefBase_1427d90e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1427d90e0 {
    Elem8_1427d90e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1427d90e0::BSTArray_Clear(bool freeMem) {
    Elem8_1427d90e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427d90e0

// @f4 0x1427d91a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1427d91b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427d91b0

// @f4 0x1427d91e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1427d91f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427d91f0

// @f4 0x1427d9250
// BSTArray<BSShaderTextureSet *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427d9260 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1427d9260

// @f4 0x1427d9260
// BSTArray<NiPointer<BSInstanceGroup>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427d9270 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1427d9270

// @f4 0x1427d92d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:301
namespace f4m_1427d92e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1427d92e0

// @f4 0x1427d9330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1133
namespace f4m_1427d9340 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1427d9340
{
    uint64_t key;
    uint64_t value;
    HashEntry_1427d9340* next;
};

struct HashMap_1427d9340
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1427d9340* sentinel;
    uint64_t unk18;
    HashEntry_1427d9340* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1427d9340* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1427d9340* found = nullptr;
    if (map->entries) {
        HashEntry_1427d9340* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1427d9340

// @f4 0x1427d93d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:236
namespace f4m_1427d93e0 {
// BSTScatterTableEntry<unsigned___int64, BSTArray<BSGeometry*,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry {
    uint64_t key;
    void* value;
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTArray<BSGeometry*,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries)
{
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427d93e0

// @f4 0x1427d94b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_1427d94c0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1427d94c0

// @f4 0x1427d94c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:148
namespace f4m_1427d94d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1427d94d0

// @f4 0x1427d94d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSReloadShaderI *>::QKey   bstscattertable.h:1615
namespace f4m_1427d94e0 {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1427d94e0

// @f4 0x1427d94e0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_1427d94f0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) {
    return self;
}
}   // namespace f4m_1427d94f0

// @f4 0x1427d94f0
// BSTScatterTableEntry<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1427d9500 {
void* BSTScatterTableEntry_QKey(void* self) {
    return self;
}
}   // namespace f4m_1427d9500

// @f4 0x1427d9500
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1427d9510 {
void* BSTScatterTableEntry_QKey_2(void* self) {
    return self;
}
}   // namespace f4m_1427d9510

// @f4 0x1427d9510
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:163
namespace f4m_1427d9520 {
extern char DAT_1438c51fc;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1438c51fc;
}
}   // namespace f4m_1427d9520

// @f4 0x1427d9520
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:163
namespace f4m_1427d9530 {
extern char DAT_1438c51f8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_1438c51f8;
}
}   // namespace f4m_1427d9530

// @f4 0x1427d9530
// BSTScatterTableDefaultKVStorage<BSFixedString,BSReloadShaderI *>::QValue   bstscattertable.h:1616
namespace f4m_1427d9540 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9540

// @f4 0x1427d9540
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_1427d9550 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9550

// @f4 0x1427d9550
// BSTScatterTableEntry<BSFixedString,BSReloadShaderI *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1427d9560 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9560

// @f4 0x1427d9560
// BSTScatterTableEntry<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1427d9570 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427d9570

// @f4 0x1427d9570
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:916
namespace f4m_1427d9580 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1427d9580

// @f4 0x1427d96e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatte   bstscattertable.h:370
namespace f4m_1427d96f0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1427d96f0

// @f4 0x1427d9830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTArray<BSGeometry *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterT   bstscattertable.h:1077
namespace f4m_1427d9840 {
struct HashMap_1427d9840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1427d9840* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1427d9840* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1427d9840* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1427d9840

// @f4 0x1427d98c0
// BSEffectShaderProperty::SetExternalEmitColor   bseffectshaderproperty.h:277
namespace f4m_1427d98d0 {
uint64_t BSShaderProperty_SetFlag(uint64_t, uint32_t, bool);

uint64_t BSEffectShaderProperty_SetExternalEmitColor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = arg2;
    const uint64_t callResult1 = BSShaderProperty_SetFlag(arg1, 0x3e, arg2 == 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0x7fffffff;
    return callResult1;
}
}   // namespace f4m_1427d98d0

// @f4 0x142b4ad70
// `dynamic initializer for 'BSShaderManager::DirectionalAmbientColorsA''   bsshadermanager.cpp:305
namespace f4m_142b4ad80 {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor BSShaderManager_DirectionalAmbientColorsA[6];
void init_DirectionalAmbientColorsA() {
    for (int i = 0; i < 6; ++i) {
        new (&BSShaderManager_DirectionalAmbientColorsA[i]) NiColor();
    }
}
}   // namespace f4m_142b4ad80

// @f4 0x142b4ada0
// `dynamic initializer for 'BSShaderManager::DismembermentTextureArray''   bsshadermanager.cpp:247
namespace f4m_142b4adb0 {
extern unsigned char BSShaderManager_DismembermentTextureArray[];
extern unsigned char DAT_146721b68[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_DismembermentTextureArray();

void init_DismembermentTextureArray()
{
    BSTArrayHeapAllocator_ctor(BSShaderManager_DismembermentTextureArray);
    BSTArrayBase_ctor(DAT_146721b68);
    atexit_f(destroy_DismembermentTextureArray);
}
}   // namespace f4m_142b4adb0

// @f4 0x142b4add0
// `dynamic initializer for 'BSShaderManager::IMap''   bsshadermanager.cpp:146
namespace f4m_142b4ade0 {
void atexit_f(void (*)());
void destroy_IMap();

void init_IMap()
{
    atexit_f(destroy_IMap);
}
}   // namespace f4m_142b4ade0

// @f4 0x142b4ade0
// `dynamic initializer for 'BSShaderManager::Instance''   bsshadermanager.cpp:238
namespace f4m_142b4adf0 {
extern unsigned char BSShaderManager_Instance[];
void BSShaderManager_ctor(void*);

void init_Instance()
{
    BSShaderManager_ctor(BSShaderManager_Instance);
}
}   // namespace f4m_142b4adf0

// @f4 0x142b4adf0
// `dynamic initializer for 'BSShaderManager::InstanceGroups''   bsshadermanager.cpp:145
namespace f4m_142b4ae00 {
extern unsigned char BSShaderManager_InstanceGroups[];
extern unsigned char DAT_146721b50[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_InstanceGroups();

void init_InstanceGroups()
{
    BSTArrayHeapAllocator_ctor(BSShaderManager_InstanceGroups);
    BSTArrayBase_ctor(DAT_146721b50);
    atexit_f(destroy_InstanceGroups);
}
}   // namespace f4m_142b4ae00

// @f4 0x142b4ae20
// `dynamic initializer for 'BSShaderManager::LocalDirectionalAmbientColorsA''   bsshadermanager.cpp:306
namespace f4m_142b4ae30 {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor BSShaderManager_LocalDirectionalAmbientColorsA[6];
void init_LocalDirectionalAmbientColorsA() {
    for (int i = 0; i < 6; ++i) {
        new (&BSShaderManager_LocalDirectionalAmbientColorsA[i]) NiColor();
    }
}
}   // namespace f4m_142b4ae30

// @f4 0x142b4ae50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4ae60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4ae60

// @f4 0x142b4ae60
// `dynamic initializer for 'BSShaderManager::ShaderLoaderMap''   bsshadermanager.cpp:340
namespace f4m_142b4ae70 {
void atexit_f(void (*)());
void destroy_ShaderLoaderMap();

void init_ShaderLoaderMap()
{
    atexit_f(destroy_ShaderLoaderMap);
}
}   // namespace f4m_142b4ae70

// @f4 0x142b4ae70
// `dynamic initializer for 'BSShaderManager::St''   bsshadermanager.cpp:230
namespace f4m_142b4ae80 {
struct GlobalObject;
extern GlobalObject BSShaderManager_St;
void BSShaderManager_State_ctor(GlobalObject* object);
void destroy_St();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_St()
{
    BSShaderManager_State_ctor(&BSShaderManager_St);
    return atexit_f(destroy_St);
}
}   // namespace f4m_142b4ae80

// @f4 0x142b4ae90
// `dynamic initializer for 'BSShaderManager::fpInterfaceTint''   bsshadermanager.cpp:303
namespace f4m_142b4aea0 {
extern int NiColorA_BLACK;
extern int DAT_143848cb4;
extern int DAT_143848cb8;
extern int DAT_143848cbc;
extern int BSShaderManager_fpInterfaceTint;
extern int DAT_146722024;
extern int DAT_146722028;
extern int DAT_14672202c;

int init_fpInterfaceTint()
{
    BSShaderManager_fpInterfaceTint = NiColorA_BLACK;
    DAT_146722024 = DAT_143848cb4;
    DAT_146722028 = DAT_143848cb8;
    DAT_14672202c = DAT_143848cbc;
    return DAT_143848cbc;
}
}   // namespace f4m_142b4aea0

// @f4 0x142b4aed0
// `dynamic initializer for 'BSShaderManager::kBackgroundColor''   bsshadermanager.cpp:270
namespace f4m_142b4aee0 {
extern int NiColor_BLACK;
extern int DAT_145c0a04c;
extern int DAT_145c0a050;
extern int BSShaderManager_kBackgroundColor;
extern int DAT_146722014;
extern int DAT_146722018;

int init_kBackgroundColor()
{
    BSShaderManager_kBackgroundColor = NiColor_BLACK;
    DAT_146722014 = DAT_145c0a04c;
    DAT_146722018 = DAT_145c0a050;
    return DAT_145c0a050;
}
}   // namespace f4m_142b4aee0

// @f4 0x142b4af00
// `dynamic initializer for 'BSShaderManager::pspShader''   bsshadermanager.cpp:243
namespace f4m_142b4af10 {
struct Block_142b4af10
{
    uint64_t words[13];
};

extern Block_142b4af10 BSShaderManager_pspShader;

void destroy_pspShader();
int atexit_f(void (*function)());

// Clears BSShaderManager_pspShader and schedules destroy_pspShader for exit.
void init_pspShader()
{
    for (int i = 0; i < 13; ++i)
        BSShaderManager_pspShader.words[i] = 0;
    atexit_f(destroy_pspShader);
}
}   // namespace f4m_142b4af10

// @f4 0x142b4af30
// `dynamic initializer for 'BSShaderManager::spMainCamera''   bsshadermanager.cpp:263
namespace f4m_142b4af40 {
void atexit_f(void (*)());
void destroy_spMainCamera();

void init_spMainCamera()
{
    atexit_f(destroy_spMainCamera);
}
}   // namespace f4m_142b4af40

// @f4 0x142b4b1b0
// `dynamic initializer for 'iTrilinearThreshold''   bsshadermanager.cpp:124
namespace f4m_142b4b1c0 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting iTrilinearThreshold_f;
extern IniSettingCollection* SettingT_pCollection_2;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection_2();
void destroy_iTrilinearThreshold();
void atexit_f(void (*cleanup)());

void init_iTrilinearThreshold()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&iTrilinearThreshold_f);
    *context = previous;
    return atexit_f(destroy_iTrilinearThreshold);
}
}   // namespace f4m_142b4b1c0

// @f4 0x142c08a00
// `dynamic atexit destructor for 'BSShaderManager::DismembermentTextureArray''
namespace f4m_142c08a10 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSShaderManager_DismembermentTextureArray;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_DismembermentTextureArray()
{
    if (BSShaderManager_DismembermentTextureArray.heap.data) {
        BSTArray_DestructItems(&BSShaderManager_DismembermentTextureArray, 0, BSShaderManager_DismembermentTextureArray.base.size);
        BSShaderManager_DismembermentTextureArray.heap.Deallocate();
        BSShaderManager_DismembermentTextureArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BSShaderManager_DismembermentTextureArray.base);
    BSTArrayHeapAllocator_dtor(&BSShaderManager_DismembermentTextureArray.heap);
}
}   // namespace f4m_142c08a10

// @f4 0x142c08a60
// `dynamic atexit destructor for 'BSShaderManager::IMap''
namespace f4m_142c08a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c50d0;
void BSTScatterTableBase_dtor(void *object);

void destroy_IMap() { BSTScatterTableBase_dtor(&DAT_1438c50d0); }
}   // namespace f4m_142c08a70

// @f4 0x142c08a70
// `dynamic atexit destructor for 'BSShaderManager::InstanceGroups''
namespace f4m_142c08a80 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_146721b50;
extern void* BSShaderManager_InstanceGroups;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void destroy_InstanceGroups()
{
    Object* value7 = (Object*)BSShaderManager_InstanceGroups;
    if (BSShaderManager_InstanceGroups != 0)
    {
        Object* value6 = (Object*)BSShaderManager_InstanceGroups;
        if (DAT_146721b50 != 0)
        {
            void* value = BSShaderManager_InstanceGroups;
            int value2 = DAT_146721b50;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BSShaderManager_InstanceGroups);
        DAT_146721b50 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_146721b50);
    BSTArrayHeapAllocator_dtor(&BSShaderManager_InstanceGroups);
}
}   // namespace f4m_142c08a80

// @f4 0x142c08af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c08b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c08b00

// @f4 0x142c08b00
// `dynamic atexit destructor for 'BSShaderManager::ShaderLoaderMap''
namespace f4m_142c08b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c5110;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_ShaderLoaderMap() { BSTScatterTableBase_dtor_2(&DAT_1438c5110); }
}   // namespace f4m_142c08b10

// @f4 0x142c08b10
// `dynamic atexit destructor for 'BSShaderManager::St''
namespace f4m_142c08b20 {
extern "C" void* DAT_146721d28;
extern "C" void* DAT_146721bd8;

extern "C" void destroy_St()
{
    void* p = DAT_146721d28;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    void* q = DAT_146721bd8;
    if (q != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(q) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtable[1])(q);
        }
    }
}
}   // namespace f4m_142c08b20

// @f4 0x142c08b60
// `dynamic atexit destructor for 'BSShaderManager::pspShader''
namespace f4m_142c08b70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of thirteen reference-counted pointers; destroy_pspShader is its atexit destructor.
extern NiPointer<NiRefObject> BSShaderManager_pspShader[13];

void destroy_pspShader()
{
	NiPointer<NiRefObject>* element = BSShaderManager_pspShader + 13;
	for (int count = 12; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142c08b70

// @f4 0x142c08bb0
// `dynamic atexit destructor for 'BSShaderManager::spMainCamera''
namespace f4m_142c08bc0 {
struct RefObject_142c08bc0
{
    virtual ~RefObject_142c08bc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c08bc0* BSShaderManager_spMainCamera;

void destroy_spMainCamera()
{
    RefObject_142c08bc0* object = BSShaderManager_spMainCamera;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c08bc0

// @f4 0x142c08d50
// `dynamic atexit destructor for 'iTrilinearThreshold''
namespace f4m_142c08d60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection_2;
extern void* iTrilinearThreshold_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "iTrilinearThreshold:Display" (the key of the setting at iTrilinearThreshold_f)
void DestroyINISetting_iTrilinearThreshold_Display()
{
	iTrilinearThreshold_f = DAT_142c4a930;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&iTrilinearThreshold_f));
	Setting_dtor(&iTrilinearThreshold_f);
}
}   // namespace f4m_142c08d60
