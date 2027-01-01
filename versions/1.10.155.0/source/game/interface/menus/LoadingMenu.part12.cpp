// @f4 0x141296d30
// LoadingMenu::~LoadingMenu   loadingmenu.cpp:263
#include "BSTArray.h"
#include <intrin.h>
class Actor;
class BSTArrayHeapAllocator;
class BackgroundScreenModel;
class HUDModeType;
class ImageSpaceManager;
class LoadingMenu;
class NiAVObject;
extern void BackgroundScreenModel_SetAttachedArtObject(BackgroundScreenModel *self, class NiAVObject * apObj);
extern void * BackgroundScreenModel_GetRenderer(BackgroundScreenModel *self);
extern void Interface3D_Renderer_MainScreen_ClearLights(void *self);
extern void BackgroundScreenModel_Hide(BackgroundScreenModel *self);
extern void * BSResource_RHandleType_op_assign(void *self, void * apRhs);
extern void Main_ForceUpgradeTextures(class NiAVObject * apRoot, bool aUndo, bool aWait);
extern class HUDModeType const & HUDMode_QLoading();
extern void SendHUDMessage_PopHudMode(class HUDModeType const & arHUDMode);
extern void LoadingMenu_ReleaseSounds(LoadingMenu *self);
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager *self, struct ImageSpaceLUTData const * apLUTData);
extern bool PowerArmor_QActorInPowerArmor(class Actor const & arActor);
extern void BSPrecomputedVisibility_EnableCameraZShift(bool abEnable);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void * apEntry);
extern void BSResource_EntryQueue_Push(void *self, void * apEntry);
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator *self);

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};
class SWFToCodeFunctionHandler { public: virtual ~SWFToCodeFunctionHandler(); unsigned refCount; };
class BSInputEventUser { public: virtual ~BSInputEventUser(); };
class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
protected:
    virtual ~GameMenuBase();
    char menuState[200];
};
class ProcessObjectsCheck {
    void* state[2];
public:
    ~ProcessObjectsCheck();
};
struct ImageSpaceLUTData { char state[112]; ~ImageSpaceLUTData(); };
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct EntryQueue { void* queueState[3]; };
struct ReleaseQueue { EntryQueue Buckets[512]; volatile unsigned uiStep;
    void Push(void* entry, unsigned delay) {
        delay += uiStep;
        delay &= 511;
        BSResource_EntryQueue_Push(&Buckets[delay], entry);
    }
};
struct ModelCache {
    char cacheState[0x88600];
    ReleaseQueue releases;
};
struct ModelDB {
    char databaseState[0x100];
    ModelCache cache;
};
extern ModelDB* DAT_1458cd0a0;
extern void BSResource_EntryBucketQueue_Process(ReleaseQueue*, ModelCache**);
struct ModelHandle {
    void* entry;
    ~ModelHandle() {
        if (entry) {
            ModelDB* db = DAT_1458cd0a0;
            void* releasing = entry;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(releasing)) {
                db->cache.releases.Push(releasing, 511);
            }
        }
    }
};
class TESLoadScreen;
class LoadingMenu : public GameMenuBase {
public:
    void* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*> ValidScreensA;
    ModelHandle hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    virtual ~LoadingMenu();
};
extern BackgroundScreenModel* DAT_145a5f890;
extern bool LoadingMenu_bLoadingToMainMenu_S, LoadingMenu_bLoadingToNewGame_S, LoadingMenu_bSetToSpinnerOnly_S, LoadingMenu_bInitForegroundModel, VatsEffectControl_bAlwaysRenderMask, ImageSpaceEffectModMenu_UsePowerArmorColor;
extern NiAVObject* LoadingMenu_spModel;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern Actor* pPlayer;

// src: PC_PDB_2019 0x141296d40
LoadingMenu::~LoadingMenu()
{
    if (DAT_145a5f890) {
        BackgroundScreenModel_SetAttachedArtObject(DAT_145a5f890, 0);
        Interface3D_Renderer_MainScreen_ClearLights(BackgroundScreenModel_GetRenderer(DAT_145a5f890));
        if (!LoadingMenu_bLoadingToMainMenu_S)
            BackgroundScreenModel_Hide(DAT_145a5f890);
    }
    LoadingMenu_bLoadingToMainMenu_S = false;
    LoadingMenu_bLoadingToNewGame_S = false;
    if (LoadingMenu_bInitForegroundModel)
        BSResource_RHandleType_op_assign(&hForegroundModel, 0);
    LoadingMenu_bInitForegroundModel = false;
    if (LoadingMenu_spModel) {
        Main_ForceUpgradeTextures(LoadingMenu_spModel, true, false);
        NiAVObject* previous = LoadingMenu_spModel;
        if (previous) {
            LoadingMenu_spModel = 0;
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->DeleteThis();
        }
    }
    SendHUDMessage_PopHudMode(HUDMode_QLoading());
    LoadingMenu_ReleaseSounds(this);
    VatsEffectControl_Disable(true);
    VatsEffectControl_bAlwaysRenderMask = false;
    ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager_pInstance, 0);
    ModelCache* cache = &DAT_1458cd0a0->cache;
    ReleaseQueue* queue = &cache->releases;
    for (unsigned i = 0; i < 512; ++i)
        BSResource_EntryBucketQueue_Process(queue, &cache);
    ImageSpaceEffectModMenu_UsePowerArmorColor = pPlayer && PowerArmor_QActorInPowerArmor(*pPlayer);
    BSPrecomputedVisibility_EnableCameraZShift(ImageSpaceEffectModMenu_UsePowerArmorColor);
    LoadingMenu_bSetToSpinnerOnly_S = false;
}
