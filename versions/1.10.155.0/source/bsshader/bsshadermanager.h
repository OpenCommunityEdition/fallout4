#pragma once
#include <directxmath.h>
#include <windows.h>
#undef small // rpcndr.h defines it, Havok has variables of this name
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

class BSFixedString;
class BSFogProperty;
class BSGeometry;
class BSIStream;
class BSInstanceGroup;
class BSReloadShaderI;
class BSShader;
class BSShaderAccumulator;
class BSShaderManager;
class BSShaderTextureSet;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;
class NiColor;
class NiNode;
class ShadowSceneNode;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiRect;

class BSReloadShaderI {
public:
    virtual void ReloadShaders(BSIStream *) = 0;
};

#ifdef BETAVERSION
class BSRenderPass;
class DebugTextureViewer;
#endif

class BSShaderManager {
public:
    enum etRenderFlag {
        BSSM_RENDERFLAG_COLORWRITEDISABLE,
    };
    enum etShadowMode {
        BSSM_SHADOW_ISFILTER,
        BSSM_SHADOW_PCF4,
        BSSM_SHADOW_PCF9,
        BSSM_SHADOW_LOOPFILTER,
    };
    enum ShaderEnum {
        BSSM_SHADER_EFFECT,
        BSSM_SHADER_UTILITY,
        BSSM_SHADER_DISTANTTREE,
        BSSM_SHADER_PARTICLE,
        BSSM_SHADER_DFPREPASS,
        BSSM_SHADER_DFLIGHT,
        BSSM_SHADER_DFCOMPOSITE,
        BSSM_SHADER_SKY,
        BSSM_SHADER_LIGHTING,
        BSSM_SHADER_BLOODSPLATTER,
        BSSM_SHADER_WATER,
        BSSM_SHADER_FACE_CUSTOMIZATION,
        BSSM_SHADER_IMAGESPACE,
        BSSM_SHADER_COUNT,
    };
    enum BSShaderTimerMode {
        TIMER_MODE_DEFAULT,
        TIMER_MODE_DELTA,
        TIMER_MODE_SYSTEM,
        TIMER_MODE_REAL_DELTA,
        TIMER_MODE_FRAME_COUNT,
        TIMER_MODE_ACCUMULATED_DELTA,
        TIMER_MODE_COUNT,
    };
    enum eSceneGraphEnum {
        BSSM_SSN_WORLD,
        BSSM_SSN_UI_OLD,
        BSSM_SSN_PREVIEW,
        BSSM_SSN_UI_LOADING_MENU,
        BSSM_SSN_UI,
        BSSM_SSN_COUNT,
    };
    enum etRenderMode {
        BSSM_RENDER_NORMAL,
        BSSM_RENDER_NUMLIGHTS,
        BSSM_RENDER_NUMNONSHADOWLIGHTS,
        BSSM_RENDER_NUMSHADOWLIGHTS,
        BSSM_RENDER_NUMPASSES,
        BSSM_RENDER_SINGLEPASS,
        BSSM_RENDER_TEXUSAGE,
        BSSM_RENDER_DEGRADE,
        BSSM_RENDER_FADE,
        BSSM_RENDER_SHADOWSPLITDEBUG,
        BSSM_RENDER_TEXSIZE,
        BSSM_RENDER_FADENODETRIDEBUG,
        BSSM_RENDER_OVERDRAW,
        BSSM_RENDER_DEPTHPREPASS,
        BSSM_RENDER_OCCLUSION_MAP,
        BSSM_RENDER_SHADOWMAP,
        BSSM_RENDER_SHADOWMAP_DIR,
        BSSM_RENDER_SHADOWMAP_PB,
        BSSM_RENDER_LOCALMAP,
        BSSM_RENDER_FROZEN,
        BSSM_RENDER_SCREEN_SPLATTER,
        BSSM_RENDER_LODONLYNONOISE,
        BSSM_RENDER_SILHOUETTELOD,
        BSSM_RENDER_SILHOUETTE,
        BSSM_RENDER_DEFERRED_GBUFFER,
        BSSM_RENDER_DEFERRED_GB_0,
        BSSM_RENDER_DEFERRED_GB_DEBUGSTART = 25,
        BSSM_RENDER_DEFERRED_GB_1,
        BSSM_RENDER_DEFERRED_GB_2,
        BSSM_RENDER_DEFERRED_GB_3,
        BSSM_RENDER_DEFERRED_GB_4,
        BSSM_RENDER_DEFERRED_GB_5,
        BSSM_RENDER_DEFERRED_GB_DEBUGEND = 30,
        BSSM_RENDER_DEFERRED_GB_ALL,
        BSSM_RENDER_LIGHTVIS,
        BSSM_RENDER_VATS_MASK,
        BSSM_RENDER_VATS_MASK_DEBUG,
        BSSM_RENDER_VATS_MASK_PREPASS,
        BSSM_RENDER_VATS_QUERY,
        BSSM_RENDER_MAP_MAKER,
        BSSM_RENDER_SIMPLE_LIGHTING,
        BSSM_RENDER_COUNT,
    };
    enum eCameraInWaterState {
        CAMERA_STATE_ABOVE_WATER,
        CAMERA_STATE_PARTIALLY_ABOVE_WATER,
        CAMERA_STATE_PARTIALLY_UNDER_WATER,
        CAMERA_STATE_UNDER_WATER,
    };
    struct State {
    private:
        State(const BSShaderManager::State &);
    public:
        State();
        ~State();
    private:
        const BSShaderManager::State & operator=(const BSShaderManager::State &);
    public:
        ShadowSceneNode * pShadowSceneNode[5];  // 0x0
        float fTimerValues[6];  // 0x28
        unsigned int uiFrameCount;  // 0x40
        NiColorA LoadedRange;  // 0x44
#ifdef BETAVERSION
        BSRenderPass *pCurrentRenderPass;
#endif
        bool bInterior;  // 0x54
        bool bLiteBrite;  // 0x55
        bool bDeferredRGBEmit;  // 0x56
        bool bDeferredRGBSpec;  // 0x57
        bool bMenuScreenPremultAlpha;  // 0x58
        bool bMenuScreenPostAA;  // 0x59
        float fMenuScreenAlpha;  // 0x5c
        bool CharacterLightEnabled;  // 0x60
        bool ScreenSpaceReflectionsEnabled;  // 0x61
        bool ScreenSpaceSubsurfaceScatteringEnabled;  // 0x62
        unsigned int uiPipboyScreenTarget;  // 0x64
        NiPointer<NiTexture> spPipboyFXTexture;  // 0x68
        float fPipboyScreenEmitIntensity;  // 0x70
        float fPipboyScreenDiffuseIntensity;  // 0x74
        float fPipboyScreenEmitIntensityWA;  // 0x78
        float fPipboyScreenDiffuseIntensityWA;  // 0x7c
        float fSpecularLODStartFadeSquared;  // 0x80
        float fSpecularLODEndSquared;  // 0x84
        float fLandLOFadeSeconds;  // 0x88
        float fLeafAnimDampenDistStartSPU;  // 0x8c
        float fLeafAnimDampenDistEndSPU;  // 0x90
        NiPoint2 kOldGridArrayCenter;  // 0x94
        NiPoint2 kGridArrayCenter;  // 0x9c
        float kfGriddArrayLerpStart;  // 0xa4
        bool bLODFadeInProgress;  // 0xa8
        unsigned char cSceneGraph;  // 0xa9
        BSShaderManager::etRenderMode usDebugMode;  // 0xac
        unsigned int uiDebugColorWrite;  // 0xb0
        NiTransform DirectionalAmbientTransform;  // 0xc0
        NiTransform LocalDirectionalAmbientTransform;  // 0x100
        NiColorA AmbientSpecular;  // 0x140
        bool bAmbientSpecularEnabled;  // 0x150
        unsigned int uiTextureTransformCurrentBuffer;  // 0x154
        unsigned int uiTextureTransformFlipMode;  // 0x158
        unsigned int uiCameraInWaterState;  // 0x15c
        float fCameraNear;  // 0x160
        float fCameraFar;  // 0x164
        float fWaterIntersect;  // 0x168
        NiColorA MenuScreenBlendParams;  // 0x16c
        NiColorA DebugTintColor;  // 0x17c
        float fBoneTintingTiming;  // 0x18c
        NiPoint3 ForwardLightOffset;  // 0x190
        NiPoint3 ClipVolume[2];  // 0x19c
        NiPointer<BSGeometry> spClipVolumeGeom;  // 0x1b8
        NiColorA MaskRectParams;  // 0x1c0
        NiColorA pUIMaskRectsA[16];  // 0x1d0
        NiColorA pUIMaskRectColorsA[16];  // 0x2d0
        NiColorA CharacterLightParams;  // 0x3d0
        unsigned int uiForceDisableFrame;  // 0x3e0
        bool bEffectShaderVATSHighlight;  // 0x3e4
        bool ForceEffectShaderPremultAlpha;  // 0x3e5
        bool ForceDisableSSR;  // 0x3e6
        bool ForceDisableGodrays;  // 0x3e7
        bool ForceDisableDirLights;  // 0x3e8
        bool PendingForceDisableSSR;  // 0x3e9
        bool PendingForceDisableGodrays;  // 0x3ea
        bool PendingForceDisableDirLights;  // 0x3eb
    };
    typedef void (*SHADERERRORFUNC)(const char *, const NiAVObject *);
    typedef void (*GARBAGECOLLECTORADDFUNC)(NiAVObject *);
    typedef float (*FPTIMERFUNC)(int, bool);
    typedef BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> InstanceMap;
    static BSShader * GetShader(const int aiShaderIndex);
    static void Free(bool abFinal);
    static void Initialize();
    static void Reinitialize();
    static void RegisterStreamables();
    static void CreateTangentSpaceSimple(BSGeometry *, bool);
    static void (*GetShaderErrorCallback())(const char *, const NiAVObject *);
    static void SetShaderErrorCallback(void (*apErrorFunc)(const char *, const NiAVObject *)) { pShaderErrorCallback = apErrorFunc; }
    static void ReportError(const char * apErrorString, const NiAVObject * apObject) {}
    static void GarbageCollectorAdd(NiAVObject * apObject) { pGarbageCollectorCallback(apObject); }
    static void SetGarbageCollectorAddCallback(void (*apGarbageFunc)(NiAVObject *)) { pGarbageCollectorCallback = apGarbageFunc; }
    static bool QGarbageCollectorCallbackSet() { return pGarbageCollectorCallback != 0; }
    static void SetTimerFunc(float (*apFunc)(int, bool)) { pTimerFunction = apFunc; }
    static void UpdateTimers(bool abMenuMode);
    static float GetTimer(BSShaderManager::BSShaderTimerMode bDelta) { return St.fTimerValues[bDelta]; }
    static float GetTimer(bool bDelta);
    static unsigned int GetFrameCount() { return St.uiFrameCount; }
    static void SetStencilRenderTarget(unsigned int);
    static unsigned int QStencilRenderTarget();
    static BSShaderManager::State & QState() { return St; }
    static bool GetInterior() { return St.bInterior; }
    static void SetInterior(bool abIsInterior);
    static float GetWindMagnitude();
    static void SetWindMagnitude(float afMagnitude) { fWindMagnitude = afMagnitude; }
    static float GetWindAngle() { return fWindAngle; }
    static void SetWindAngle(float afAngleInRad) { fWindAngle = afAngleInRad; }
    static float GetWindMinSpeed() { return fWindMinSpeed; }
    static void SetWindMinSpeed(float afMinSpeed) { fWindMinSpeed = afMinSpeed; }
    static float GetWindMaxSpeed() { return fWindMaxSpeed; }
    static void SetWindMaxSpeed(float afMaxSpeed) { fWindMaxSpeed = afMaxSpeed; }
    static float GetWindFrequency() { return fWindFrequency; }
    static void SetWindFrequency(float afFrequency) { fWindFrequency = afFrequency; }
    static float GetWindShaderMultiplier() { return 3e+02f; }
    static unsigned int QPipboyScreenTarget() { return St.uiPipboyScreenTarget; }
    static void SetPipboyScreenTarget(unsigned int auiTarget) { St.uiPipboyScreenTarget = auiTarget; }
    static NiTexture * QPipboyFXTexture();
    static void SetPipboyFXTexture(NiTexture * apTexture) { St.spPipboyFXTexture = apTexture; }
    static void SetEmittanceRecurse(NiAVObject * apObject, const NiColor & aColor);
    static void SetExternalEmittanceRecurse(NiAVObject * apObject, NiColor * apColor);
    static bool GetLiteBrite() { return St.bLiteBrite; }
    static unsigned int QTextureTransformBufferIndex() { return St.uiTextureTransformCurrentBuffer; }
    static unsigned int QTextureTransformFlipMode() { return St.uiTextureTransformFlipMode; }
    static void FlipTextureTransformBufferIndex() { St.uiTextureTransformCurrentBuffer ^= 1; }
    static void SetLiteBrite(bool abLiteBrite) { St.bLiteBrite = abLiteBrite; }
    static void SetCurrentSceneGraph(unsigned char acSceneGraph) { St.cSceneGraph = acSceneGraph; }
    static unsigned char GetCurrentSceneGraph() { return St.cSceneGraph; }
    static void SetShadowSceneNode(int aiIndex, ShadowSceneNode * apSSN);
    static ShadowSceneNode * GetShadowSceneNode(int aiIndex) { return St.pShadowSceneNode[aiIndex]; }
    static void SetFogProperty(int aiShadowSceneNode, BSFogProperty * apFog);
    static BSFogProperty * GetFogProperty(int aiShadowSceneNode);
    static void GetTexture(const char * apFilename, bool abCheckHardDrive, NiPointer<NiTexture> & aspTexture, bool abCubeMap, bool abSRGB, bool abAllowDegrade);
    static bool ReloadTexture(const char * apFilename);
    static void SetRenderMode(unsigned int auiRenderMode);
    static bool IsDepthRenderMode(unsigned int auiMode) { return auiMode + 4294967283 <= 4; }
    static bool IsSilhouetteRenderMode(unsigned int auiRenderMode) { return auiRenderMode + 4294967274 <= 1; }
    static unsigned int GetRenderMode() { return usRenderMode; }
    static void SetDebugMode(BSShaderManager::etRenderMode aeDebugMode) { St.usDebugMode = aeDebugMode; }
    static void SetDebugChannels(unsigned int auiWriteMask) { St.uiDebugColorWrite = auiWriteMask; }
    static BSShaderManager::etRenderMode GetDebugMode() { return St.usDebugMode; }
    static unsigned int GetDebugChannels() { return St.uiDebugColorWrite; }
    static bool IsDebugColorMode() {
        return St.usDebugMode >= BSSM_RENDER_NUMSHADOWLIGHTS && St.usDebugMode <= BSSM_RENDER_FADENODETRIDEBUG;
    }
    static void SetFlatAmbientColor(const NiColor & arColor);
    static void SetDirectionalAmbientColors(const NiColor (*aColorA)[2], const NiColor & arSpecularTint, float afFresnelTerm);
    static void GetDirectionalAmbientColors(NiColor (*aOutColorsA)[2], bool abOriginalSettings);
    static void SetLocalDirectionalAmbientColors(const NiColor (*aColorA)[2]);
    static void GetLocalDirectionalAmbientColors(NiColor (*aOutColorsA)[2], bool abOriginalSettings);
    static const NiTransform & QDirectionalAmbientTransform() { return St.DirectionalAmbientTransform; }
    static const NiTransform & QLocalDirectionalAmbientTransform() { return St.LocalDirectionalAmbientTransform; }
    static const NiColorA & QAmbientSpecular() { return St.AmbientSpecular; }
    static bool QAmbientSpecularEnabled();
    static bool GetRenderFlag(unsigned int);
    static void SetRenderFlag(unsigned int, bool);
    static void EnableImageSpaceEffects(bool abEnable) { bImageSpaceEffects = abEnable; }
    static bool GetImageSpaceEffects();
    static void SetTintMipMaps(bool);
    static bool GetTintMipMaps();
    static void SetUseDirectionalMaterials(bool);
    static bool QUseDirectionalMaterials() { return bDirectionalMaterial; }
    static void UpdateSLIMode();
    static int GetSelfIllumCount();
    static void SetSelfIllumCount(int);
    static void ReloadShaders(const char * abClear);
    static void ReloadShaders(bool abClear);
    static void RegisterShaderLoader(const char * apFXPFilename, BSReloadShaderI * apShaderLoader);
    static void UnregisterShaderLoader(const char * apFXPFilename);
    static void SetLoadedRange(tagRECT * apLoadedRect);
    static NiColorA * GetLoadedRange() { return &St.LoadedRange; }
    static void ClearAllRenderPasses();
    static bool GetFullScreenMotionBlur() { return true; }
    static void SetFullScreenMotionBlurVATS(bool);
    static void AddMotionBluredObject() { ++iObjectMotionBlurCount; }
    static void RemoveMotionBluredObject();
    static void ResetMotionBluredObject() { iObjectMotionBlurCount = 0; }
    static bool AreThereMotionBlurredObjects();
    static BSShaderAccumulator * GetCurrentAccumulator();
    static void SetCurrentAccumulator(BSShaderAccumulator * apAccum);
    static void RecursiveSetForcedDarkness(NiAVObject * apObj, float afForcedDarkness);
    static void ClearAllShaderPassStages();
    static void SetFOV(float afFOV);
    static void SetUseHardDriveCache(bool abUseCache) { bUseHardDriveCache = abUseCache; }
    static bool GetUseHardDriveCache();
    static void ForceDisableSSRGodraysDirLight(bool abDisableSSR, bool abDisableGodrays, bool abDisableDirLight) {
        St.PendingForceDisableSSR = abDisableSSR;
        St.PendingForceDisableGodrays = abDisableGodrays;
        St.uiForceDisableFrame = St.uiFrameCount;
        St.PendingForceDisableDirLights = abDisableDirLight;
    }
    static void ResetForceDisable() {
        St.PendingForceDisableSSR = false;
        St.PendingForceDisableGodrays = false;
        St.PendingForceDisableDirLights = false;
    }
    static void UpdateForceDisableFromPending() {
        St.ForceDisableSSR = St.PendingForceDisableSSR;
        St.ForceDisableGodrays = St.PendingForceDisableGodrays;
        St.ForceDisableDirLights = St.PendingForceDisableDirLights;
    }
    static bool StartMapForInstancing();
    static void AddToMapForInstancing(NiNode * apSceneRoot);
    static void FinishInstancing();
private:
    BSShaderManager();
public:
    static const char DefaultErrorMapID[0];
    static const char DefaultNormalMapID[0];
private:
    static NiPointer<BSShader> pspShader[13];
#ifdef BETAVERSION
    static DebugTextureViewer *pDebugTextureViewer;
#endif
    static void (*pShaderErrorCallback)(const char *, const NiAVObject *);
public:
    static float actorVegetationCollisionsS[4][4];
    static void (*pGarbageCollectorCallback)(NiAVObject *);
    static const unsigned int BSSM_DISABLED;
    static const int BSS_AMBIENT;
    static const int BSS_DIFFUSE;
    static const int BSS_TEXTURE;
    static const int BSS_SPECULAR;
    static const int BSS_SHADOWS;
    static const int BSS_FULLMULTIPASSLIGHTING;
    static const int BSS_FULLMULTIPASSLIGHTING_PROJ;
    static float fGamma;
    static BSShaderManager::etShadowMode eShadowMode;
    static BSTArray<NiPointer<BSInstanceGroup>, BSTArrayHeapAllocator> InstanceGroups;
    static BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> IMap;
protected:
    static float (*pTimerFunction)(int, bool);
#ifdef BETAVERSION
    static int iEnabledPasses;
#endif
    static bool bInitialized;
    static const unsigned int NUM_RENDERFLAG_BITS;
    static unsigned short usRenderFlags;
    static int iSelfIllumCount;
    static unsigned int uiStencilRenderTarget;
    static unsigned int iShadowScale;
    static float fWindMagnitude;
    static float fWindAngle;
    static float fWindMinSpeed;
    static float fWindMaxSpeed;
    static float fWindFrequency;
public:
    static DirectX::XMMATRIX xmPipBoyWorldView;
    static BSTArray<BSShaderTextureSet *, BSTArrayHeapAllocator> DismembermentTextureArray;
    static bool bUseOptPasses;
    static bool bImageSpaceEffects;
    static int iWaterReflectionMultisample;
    static int iWaterReflectionWidth;
    static int iWaterReflectionHeight;
    static int iWaterNoiseWidth;
    static int iWaterNoiseHeight;
    static bool bTransparencyMultisampling;
    static bool bAnisoMinFiltering;
    static int iMaxDecals;
    static NiColorA pHairTint;
    static bool bOcclusionQuery;
    static NiCamera * spCamera;
    static NiPointer<NiCamera> spMainCamera;
    static bool bSLIMode;
    static float fShadowLODStartFadeSquared;
    static float fShadowLODEndSquared;
    static bool bUseHardDriveCache;
    static bool bDisplayLODLand;
    static float CloudParameters[4];
    static unsigned int iMaxLandTextures;
    static float fEnvMapLODStartFade;
    static float fEnvMapLODEnd;
    static float fEyeEnvMapLODStartFade;
    static float fEyeEnvMapLODEnd;
    static float fDecalLODStartFade;
    static float fDecalLODEnd;
    static float fSkinnedDecalLODStartFade;
    static float fSkinnedDecalLODEnd;
    static bool bWireframeDecals;
    static bool bDynamicWindowReflections;
    static bool bDoLODTexBlend;
    static bool bInLODWorld;
    static bool bFreezeGeometryBatch;
    static bool bFrozenBatchAcquired;
    static bool bFreezeCamera;
    static bool bMTRendering;
    static float fLODLandDrop;
    static float fLODNoiseMipBias;
    static bool bLODNoiseAniso;
    static bool bLODLandscapeNoise;
    static bool bUseDepthBias;
    static NiColor kBackgroundColor;
    static NiRect<float> kFramebufferViewport;
    static unsigned char ucCurrentMeshLODLevel;
    static bool bUseShaderPackages;
#ifdef BETAVERSION
    static bool bRendering;
    static bool bRefreshedShaders;
#endif
protected:
    static bool bTintMipMaps;
    static bool bDirectionalMaterial;
    static bool bFullScreenMotionBlurVATS;
    static int iObjectMotionBlurCount;
#ifdef BETAVERSION
public:
    static bool bIgnoreAlpha;
protected:
#endif
public:
    static float fMinAmbient;
    static bool bFakeFullScreenMotionBlur;
    static bool bSPUParticleVBPackEnable;
    static NiColorA fpInterfaceTint;
    static NiColor DirectionalAmbientColorsA[3][2];
    static NiColor LocalDirectionalAmbientColorsA[3][2];
    static unsigned int uiGlobalShaderVersion;
private:
    static BSTHashMap<BSFixedString, BSReloadShaderI *, BSTDefaultScatterTable> ShaderLoaderMap;
    static BSShaderManager::State St;
    static BSShaderAccumulator * pCurrentShaderAccumulator;
    static BSShaderManager::etRenderMode usRenderMode;
    static BSShaderManager Instance;
#ifdef BETAVERSION
public:
    static void EnableShadows(bool abShadows) {
        if (abShadows)
            iEnabledPasses |= 0x10;
        else
            iEnabledPasses &= ~0x10;
    }
    static bool GetShadows();
    static void SetEnabledPasses(int aiEnabledPasses) { iEnabledPasses = aiEnabledPasses; }
    static int GetEnabledPasses() { return iEnabledPasses; }
    static const char *QLoadWarningFile();
    static void SetLoadWarningFile(const char *apFilename);
    static bool GetRenderDebugTexture() { return pDebugTextureViewer != 0; }
    static void RenderDebugTexture();
    static void SetDebugRenderTexture(int aiRenderTarget);
#endif
};
