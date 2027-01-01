#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x140d36e40
// Main::Shutdown   main.cpp:10141
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d36e50 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

class VBase {
public:
    virtual ~VBase() {}
};

class MainInstance : public VBase {
public:
    uint8_t pad_08[0x20];
    bool bActive;
};

class TESInstance : public VBase {
public:
    uint8_t pad_08[0x90];
    void* pField98;
};

class VSlot2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

class VSlot3 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~SimpleArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class ArraySingleton {
public:
    void* pUnk00;
    SimpleArray items;
};

class INIPrefAccess : public SettingT<INIPrefSettingCollection> {
public:
    static __forceinline void WritePrefs() {
        InitCollection();
        INIPrefSettingCollection* pSrc = pCollection;
        InitCollection();
        const char* pName = pSrc->pSettingFile;
        INIPrefSettingCollection* pDst = pCollection;
        if (pName) {
            if (pName != pDst->pSettingFile)
                strcpy_s(pDst->pSettingFile, 0x104, pName);
        } else {
            pDst->pSettingFile[0] = 0;
        }
        if (pDst->Open(true)) {
            static_cast<INIPrefAccess*>(static_cast<void*>(pDst));
            // WriteSettings is protected on SettingCollection; call via helper
            WriteProtected(pDst);
            pDst->Close();
        }
    }
    struct CollectionAccess : public SettingCollection<Setting> {
        static __forceinline void CallWrite(SettingCollection<Setting>* p) {
            static_cast<CollectionAccess*>(p)->WriteSettings();
        }
    };
    static __forceinline void WriteProtected(SettingCollection<Setting>* p) {
        CollectionAccess::CallWrite(p);
    }
};

class GameSettingAccess : public SettingT<GameSettingCollection> {
public:
    static __forceinline void ClearSettings() {
        InitCollection();
        pCollection->Clear();
    }
};

static __forceinline void ReleaseNiRef(NiRefObject*& apPtr) {
    NiRefObject* p = apPtr;
    if (p) {
        apPtr = 0;
        p->DecRefCount();
    }
}

struct ScopedMemContext {
    uint32_t uiPrev;
    __forceinline ScopedMemContext(uint32_t auiCtx) { uiPrev = etMemContextS; etMemContextS = auiCtx; }
    __forceinline ~ScopedMemContext() { etMemContextS = uiPrev; }
};

class Main {
public:
    static void Shutdown();
};

extern MainInstance* appMain;
extern void* DAT_145aa46f0;
extern void* DAT_145a5fe10;
extern void* pIOManager;
extern void* DAT_1458cee90;
extern uint32_t DAT_1458cd0c8;
extern uint8_t DAT_1458cd0a8;
extern "C" void QInstance_2_destroy_instance();
extern void* DAT_1458e0ae8;
extern uint8_t TaskQueueInterface_bActive;
extern void* DAT_145a59110;
extern VBase* DAT_1458e2a30;
extern VBase* DAT_1458ceb30;
extern void* DAT_1458d32f0;
extern void* DAT_145a6ad70;
extern ArraySingleton* DAT_145a6bd90;
extern VBase* DAT_1458cee98;
extern NiRefObject* Main_spMenuRoot;
extern NiRefObject* Main_sp3DMenuRoot;
extern TESInstance* tes_f;
extern VBase* Sky_pInstance;
extern VBase* DAT_1458d3300;
extern NiRefObject* BSParticleSystemManager_spInstance;
extern VBase* DAT_1458d3308;
extern VBase* DAT_1458cd038;
extern VBase* DAT_145a5cd60;
extern ArraySingleton* DAT_145a6ab60;
extern void* DAT_1458d4980;
extern void* DAT_1458d4660;
extern void* DAT_1458d4bd0;
extern void* DAT_1458d0ac0;
extern void* DAT_145a6bda8;
extern VBase* DAT_145aa4720;
extern VBase* DAT_145aa4700;
extern void* DAT_145a6bdb0;
extern void* DAT_145aa4728;
extern VBase* DAT_145a6bd98;
extern void* DAT_1458d0af8;
extern void* DAT_1458d0880;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0890;
extern VBase* DAT_145aa4738;
extern void* DAT_1458d0a98;
extern void* DAT_1459da210;
extern void* DAT_1458d0780;
extern void* FileFinder_pFinder;
extern VBase* DAT_1458d0ad0;
extern void* DAT_1458d0ae0;
extern VBase* DAT_145aa4710;
extern void* DAT_1459d75c0;
extern VBase* DAT_1458d32f8;
extern VBase* DAT_1458d0778;
extern void* DAT_1459d75c8;
extern uint8_t BSGraphics_gRenderer;
extern void* DAT_1459d96a0;
extern void* DAT_1458ceb20;
extern ArraySingleton* DAT_145a057e0;
extern void* DAT_145a01710;

void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();
void PipboyCompanionService_KillSDM();
void BSPlatform_BSBethesdaPlatform_KillSDM();
void DeferredDeleter_EnableDeferredDeleter(bool);
void DeferredDeleter_DeleteAll();
void IOManager_Pause(void*);
void ModelLoader_Shutdown(void*);
void IOManager_Shutdown(void*);
void VatsEffectControl_Disable(bool);
void Main_ShutdownTextureUpdate();
void* BSPathManager_ctor(void*);
void BSPathManager_CancelCurrentPathsAndPause(void*);
void DynamicNavmesh_dtor(void*);
void FaceEmotionalIdles_KillVATSFaceIdles();
void FaceEmotionalIdles_KillSDM();
void NonMorphFaceManagement_KillSDM();
void EyeTrackingService_KillSDM();
void PendingHeadTrackQueue_KillSDM();
void* BSTSingletonImplicit_QInstance();
void BSTEventSource_Notify(void*, void*);
void TESTrackedEvents_KillSDM();
void MiscStatManager_KillSDM();
void WorldCameraMode_ReturnAllToNormal();
void WorldCameraMode_KillSDM();
void JobListManager_Kill();
void AttractionObjectLOSManager_dtor(void*);
void* BSGameStreamUtility_QInstance();
void DetectionManager_Destroy();
void VatsEffectControl_KillSDM();
void BGSScene_KillSDM();
void BGSMoviePlayer_Destroy();
void Projectile_Manager_dtor(void*);
void Explosion_Manager_dtor(void*);
void DestructibleObjectMapManager_KillSDM();
void AttachMapManager_KillSDM();
void TESTopicInfo_KillSDM();
void BGSRefAlias_KillSDM();
void BGSKeyword_KillSDM();
void BreakableFXManager_KillSDM();
void ProcessLists_DetachTempEffects(void*, bool);
void ScreenSplatter_Shutdown();
void BSImagespaceShaderLensFlare_ShutdownLensFlare();
void RadioManager_KillSDM();
void BGSAudioMonitors_KillSDM();
void TESAudio_KillSDM();
void BSAudioManager_Shutdown(void*);
void* BSAudioManager_QInstance();
void BGSAcousticSpaceListener_KillSDM();
void NiAVObject_AttachParent(void*, void*);
void Main_Shutdown_UI_Systems();
void GameVM_BeginShutdown(void*);
void BGSPerk_Kill();
void CellAttachDetachEventSource_UnregisterSink(void*);
void BSMTAManager_KillSDM();
void BSDynamicObjectQueryManager_KillSDM();
void LoadedAreaBound_KillSDM();
void BGSTerrainManager_DeallocateStaticNodes();
void BGSInventoryInterface_dtor(void*);
void BGSDecalManager_dtor(void*);
void BGSDismembermentManager_dtor(void*);
void Calendar_dtor(void*);
void MovementAvoidBoxManager_dtor(void*);
void MovementNavmeshBoundsManager_dtor(void*);
void MovementControllerSetDescriptions_dtor(void*);
void Actor_MessageMapKillSDM();
void NavMeshObstacleManager_dtor(void*);
void BSPathManager_Release(void*);
void BSFaceGenManager_dtor(void*);
void CombatManager_dtor(void*);
void BGSDynamicPersistenceManager_Destroy();
void* BSTaskletManager_QInstance();
void BSTreeManager_dtor(void*);
void BGSLoadedReferenceCollection_Destroy();
void EffectSettingCollection_Reset();
void BGSGrassManager_dtor(void*);
void TESObjectLAND_KillStatics();
void BSTempEffectWeaponBlood_ClearAllEffects();
void Rumble_KillSDM();
void ControlMap_dtor(void*);
void BSInputEnableManager_dtor(void*);
void BGSTerrainManager_KillSDM();
void TESModelDB_KillSDM();
void BSStaticTriShapeDB_KillSDM();
void BSShaderSDM_KillSDM();
void BSBatchRenderer_KillSDM();
void BSProceduralLightningController_KillSDM();
void BSCullingGroup_KillSDM();
void BSTextureArray_KillSDM();
void FileFinder_dtor(void*);
void AppResourceCaching_KillSDM();
void AppResourceLoaders_KillSDM();
void BSFaceGenDB_KillSDM();
void BSTValueEventSource_dtor(void*);
void BSTArray_dtor(void*);
void BGSPackageProcedureSDM_KillSDM();
void AnimationObjects_dtor(void*);
void BGSAnimationSystemUtils_KillSDM();
void AnimationSystemUtils_KillSDM();
void BSMusicManager_KillSDM();
void BSAudioManager_KillSDM();
void LipSynchAnimDB_KillSDM();
void BGSTerrainVisibilityDataDB_KillSDM();
void TESTopic_KillSDM();
void TES_KillSDM();
void BSTEventSource_dtor(void*);
void DeferredDeleter_Shutdown();
void HandleManager_KillSDM();
void bhkVisualDebugger_KillSDM();
void BGSAttachTechniques_KillSDM();
void BSShaderManager_Free(bool);
void BSGraphics_Renderer_ClearResources(void*);
void BSMaterialManager_dtor(void*);
void BSTextureStreamer_KillSDM();
void BSTextureDB_KillSDM();
void BSTScatterTableBase_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void BGSLocalizedStrings_KillSDM();
void BGSAudio_KillSDM();
void BShkbHkxDB_KillSDM();
void BSResource_KillSDM();
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Shutdown(void*);
void BSGraphics_Renderer_Unlock(void*);
void NVFlex_Shutdown();
void HavokSystem_Kill();
void NiStaticDataManager_Shutdown();
void BSStringPool_KillSDM();
void BSCore_KillSDM();
void BSJobs_ShutdownSystem();
void BSSystemFileStreamer_Enable(bool);

// src: PC_PDB_2019 0x140d36e50
void Main::Shutdown() {
    ScopedMemContext kMainCtx(0x56);
    appMain->bActive = false;
    if (DAT_145aa46f0)
        BSCompanionAutodiscover_KillSDM();
    if (DAT_145a5fe10) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
    BSPlatform_BSBethesdaPlatform_KillSDM();
    DeferredDeleter_EnableDeferredDeleter(false);
    DeferredDeleter_DeleteAll();
    if (pIOManager)
        IOManager_Pause(pIOManager);
    if (DAT_1458cee90)
        ModelLoader_Shutdown(DAT_1458cee90);
    if (pIOManager)
        IOManager_Shutdown(pIOManager);
    VatsEffectControl_Disable(true);
    Main_ShutdownTextureUpdate();
    if ((DAT_1458cd0c8 & 1) == 0) {
        DAT_1458cd0c8 |= 1;
        BSPathManager_ctor(&DAT_1458cd0a8);
        atexit(QInstance_2_destroy_instance);
    }
    BSPathManager_CancelCurrentPathsAndPause(&DAT_1458cd0a8);
    {
        ScopedMemContext kCtx47(0x47);
        if (DAT_1458e0ae8) {
            DynamicNavmesh_dtor(DAT_1458e0ae8);
            DAT_1458e0ae8 = 0;
        }
    }
    TaskQueueInterface_bActive = 0;
    FaceEmotionalIdles_KillVATSFaceIdles();
    FaceEmotionalIdles_KillSDM();
    NonMorphFaceManagement_KillSDM();
    EyeTrackingService_KillSDM();
    PendingHeadTrackQueue_KillSDM();
    {
        unsigned int uiStage = 3;
        void* pStageSrc = BSTSingletonImplicit_QInstance();
        BSTEventSource_Notify(pStageSrc, &uiStage);
    }
    TESTrackedEvents_KillSDM();
    MiscStatManager_KillSDM();
    WorldCameraMode_ReturnAllToNormal();
    WorldCameraMode_KillSDM();
    JobListManager_Kill();
    if (DAT_145a59110) {
        AttractionObjectLOSManager_dtor(DAT_145a59110);
        DAT_145a59110 = 0;
    }
    static_cast<VSlot3*>(BSGameStreamUtility_QInstance())->Slot3();
    DetectionManager_Destroy();
    if (DAT_1458e2a30) {
        DAT_1458e2a30->~VBase();
        DAT_1458e2a30 = 0;
    }
    VatsEffectControl_KillSDM();
    if (DAT_1458ceb30) {
        DAT_1458ceb30->~VBase();
        DAT_1458ceb30 = 0;
    }
    BGSScene_KillSDM();
    BGSMoviePlayer_Destroy();
    if (DAT_1458d32f0) {
        Projectile_Manager_dtor(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
    if (DAT_145a6ad70) {
        Explosion_Manager_dtor(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
    if (DAT_145a6bd90) {
        DAT_145a6bd90->~ArraySingleton();
        DAT_145a6bd90 = 0;
    }
    DestructibleObjectMapManager_KillSDM();
    AttachMapManager_KillSDM();
    TESTopicInfo_KillSDM();
    BGSRefAlias_KillSDM();
    BGSKeyword_KillSDM();
    BreakableFXManager_KillSDM();
    ProcessLists_DetachTempEffects(DAT_1458cee98, true);
    ReleaseNiRef(Main_spMenuRoot);
    ReleaseNiRef(Main_sp3DMenuRoot);
    if (tes_f->pField98) {
        delete Sky_pInstance;
        Sky_pInstance = 0;
    }
    if (DAT_1458d3300) {
        DAT_1458d3300->~VBase();
        DAT_1458d3300 = 0;
    }
    ScreenSplatter_Shutdown();
    BSImagespaceShaderLensFlare_ShutdownLensFlare();
    RadioManager_KillSDM();
    BGSAudioMonitors_KillSDM();
    TESAudio_KillSDM();
    BSAudioManager_Shutdown(BSAudioManager_QInstance());
    BGSAcousticSpaceListener_KillSDM();
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    ReleaseNiRef(BSParticleSystemManager_spInstance);
    Main_Shutdown_UI_Systems();
    GameVM_BeginShutdown(DAT_1458d3308);
    BGSPerk_Kill();
    CellAttachDetachEventSource_UnregisterSink(DAT_1458cd038 ? static_cast<char*>(static_cast<void*>(DAT_1458cd038)) + 0x40 : 0);
    CellAttachDetachEventSource_UnregisterSink(DAT_145a5cd60 ? static_cast<char*>(static_cast<void*>(DAT_145a5cd60)) + 0x08 : 0);
    BSMTAManager_KillSDM();
    BSDynamicObjectQueryManager_KillSDM();
    LoadedAreaBound_KillSDM();
    delete tes_f;
    tes_f = 0;
    BGSTerrainManager_DeallocateStaticNodes();
    if (DAT_145a6ab60) {
        DAT_145a6ab60->~ArraySingleton();
        DAT_145a6ab60 = 0;
    }
    if (DAT_1458d4980) {
        BGSInventoryInterface_dtor(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
    if (DAT_1458d4660) {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
    if (DAT_1458d4bd0) {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
    if (DAT_1458d0ac0) {
        Calendar_dtor(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
    {
        ScopedMemContext kCtx12(0x12);
        if (DAT_1458d3308) {
            DAT_1458d3308->~VBase();
            DAT_1458d3308 = 0;
        }
        etMemContextS = 0x47;
        if (DAT_145a6bda8) {
            MovementAvoidBoxManager_dtor(DAT_145a6bda8);
            DAT_145a6bda8 = 0;
        }
        if (DAT_145aa4720) {
            DAT_145aa4720->~VBase();
            DAT_145aa4720 = 0;
        }
        if (DAT_145aa4700) {
            DAT_145aa4700->~VBase();
            DAT_145aa4700 = 0;
        }
        if (DAT_145a6bdb0) {
            MovementNavmeshBoundsManager_dtor(DAT_145a6bdb0);
            DAT_145a6bdb0 = 0;
        }
        etMemContextS = 0x4c;
        if (DAT_145aa4728) {
            MovementControllerSetDescriptions_dtor(DAT_145aa4728);
            DAT_145aa4728 = 0;
        }
        if (DAT_145a5cd60) {
            DAT_145a5cd60->~VBase();
            DAT_145a5cd60 = 0;
        }
        if (DAT_145a6bd98) {
            DAT_145a6bd98->~VBase();
            DAT_145a6bd98 = 0;
        }
        Actor_MessageMapKillSDM();
        etMemContextS = 0x4b;
        if (DAT_1458d0af8) {
            NavMeshObstacleManager_dtor(DAT_1458d0af8);
            DAT_1458d0af8 = 0;
        }
        etMemContextS = 0x4a;
        if ((DAT_1458cd0c8 & 1) == 0) {
            DAT_1458cd0c8 |= 1;
            BSPathManager_ctor(&DAT_1458cd0a8);
            atexit(QInstance_2_destroy_instance);
        }
        BSPathManager_Release(&DAT_1458cd0a8);
        if (DAT_1458cd038) {
            DAT_1458cd038->~VBase();
            DAT_1458cd038 = 0;
        }
    }
    if (DAT_1458d0880) {
        BSFaceGenManager_dtor(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
    if (DAT_1459d9dc8) {
        CombatManager_dtor(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
    BGSDynamicPersistenceManager_Destroy();
    static_cast<VSlot2*>(BSTaskletManager_QInstance())->Slot2();
    if (DAT_1458d0890) {
        BSTreeManager_dtor(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
    if (DAT_145aa4738) {
        DAT_145aa4738->~VBase();
        DAT_145aa4738 = 0;
    }
    BGSLoadedReferenceCollection_Destroy();
    EffectSettingCollection_Reset();
    if (DAT_1458d0a98) {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
    TESObjectLAND_KillStatics();
    BSTempEffectWeaponBlood_ClearAllEffects();
    delete appMain;
    appMain = 0;
    Rumble_KillSDM();
    if (DAT_1459da210) {
        ControlMap_dtor(DAT_1459da210);
        DAT_1459da210 = 0;
    }
    if (DAT_1458d0780) {
        BSInputEnableManager_dtor(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
    INIPrefAccess::WritePrefs();
    BGSTerrainManager_KillSDM();
    TESModelDB_KillSDM();
    BSStaticTriShapeDB_KillSDM();
    BSShaderSDM_KillSDM();
    BSBatchRenderer_KillSDM();
    BSProceduralLightningController_KillSDM();
    BSCullingGroup_KillSDM();
    BSTextureArray_KillSDM();
    void* pFileFinder = FileFinder_pFinder;
    if (pFileFinder) {
        FileFinder_dtor(pFileFinder);
        MemoryManager::Instance().Deallocate(pFileFinder, false);
    }
    if (DAT_1458d0ad0) {
        DAT_1458d0ad0->~VBase();
        DAT_1458d0ad0 = 0;
    }
    AppResourceCaching_KillSDM();
    AppResourceLoaders_KillSDM();
    BSFaceGenDB_KillSDM();
    {
        ScopedMemContext kCtx42(0x42);
        void* pSubtitles = DAT_1458d0ae0;
        if (pSubtitles) {
            BSTValueEventSource_dtor(static_cast<char*>(pSubtitles) + 0x28);
            BSTArray_dtor(static_cast<char*>(pSubtitles) + 0x08);
            DAT_1458d0ae0 = 0;
        }
    }
    BGSPackageProcedureSDM_KillSDM();
    if (DAT_145aa4710) {
        DAT_145aa4710->~VBase();
        DAT_145aa4710 = 0;
    }
    if (DAT_1459d75c0) {
        AnimationObjects_dtor(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
    if (DAT_1458cee98) {
        DAT_1458cee98->~VBase();
        DAT_1458cee98 = 0;
    }
    BGSAnimationSystemUtils_KillSDM();
    AnimationSystemUtils_KillSDM();
    BSMusicManager_KillSDM();
    BSAudioManager_KillSDM();
    LipSynchAnimDB_KillSDM();
    BGSTerrainVisibilityDataDB_KillSDM();
    if (DAT_1458d32f8) {
        DAT_1458d32f8->~VBase();
        DAT_1458d32f8 = 0;
    }
    if (DAT_1458d0778) {
        DAT_1458d0778->~VBase();
        DAT_1458d0778 = 0;
    }
    TESTopic_KillSDM();
    TES_KillSDM();
    if (DAT_1459d75c8) {
        BSTEventSource_dtor(static_cast<char*>(DAT_1459d75c8) + 0x08);
        DAT_1459d75c8 = 0;
    }
    DeferredDeleter_Shutdown();
    HandleManager_KillSDM();
    bhkVisualDebugger_KillSDM();
    BGSAttachTechniques_KillSDM();
    BSShaderManager_Free(true);
    BSGraphics_Renderer_ClearResources(&BSGraphics_gRenderer);
    if (DAT_1459d96a0) {
        BSMaterialManager_dtor(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
    BSTextureStreamer_KillSDM();
    BSTextureDB_KillSDM();
    void* pRange = DAT_1458ceb20;
    if (pRange) {
        BSTScatterTableBase_dtor(static_cast<char*>(pRange) + 0x48);
        BSTScatterTableBase_dtor_2(static_cast<char*>(pRange) + 0x18);
        DAT_1458ceb20 = 0;
    }
    if (DAT_145a057e0) {
        DAT_145a057e0->~ArraySingleton();
        DAT_145a057e0 = 0;
    }
    BGSLocalizedStrings_KillSDM();
    DAT_145a01710 = 0;
    BGSAudio_KillSDM();
    BShkbHkxDB_KillSDM();
    BSResource_KillSDM();
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Shutdown(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    NVFlex_Shutdown();
    HavokSystem_Kill();
    NiStaticDataManager_Shutdown();
    GameSettingAccess::ClearSettings();
    BSStringPool_KillSDM();
    BSCore_KillSDM();
    CoUninitialize();
    BSJobs_ShutdownSystem();
    BSSystemFileStreamer_Enable(false);
}
}   // namespace f4m_140d36e50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
