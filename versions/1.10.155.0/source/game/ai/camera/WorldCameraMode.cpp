#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140840b50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140840b60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140840b60

// @f4 0x140840ba0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140840bb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140840bb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140840bb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140840bb0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140840bb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140840bb0** item)
{
    EntryManager140840bb0* manager = DAT_1458cd0a0;
    Entry140840bb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140840bb0

// @f4 0x140840bf0
// WorldCameraMode::ReturnAllToNormal   worldcameramode.cpp:248
namespace f4m_140840c00 {
extern "C" void WorldCameraMode_UndoCameraMoveTransition();
extern "C" void WorldCameraMode_ReturnWorldToNormal();
extern "C" void* Main_GetCameraPortalGraphEntry(void* self);
extern "C" void* appMain;
extern "C" uint8_t WorldCameraMode_bSwitchLODImmediately;
extern "C" uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern "C" uint8_t WorldCameraMode_bInMapMode;
extern "C" uint8_t BGSTerrainManager_bLockedUpdates;

extern "C" void WorldCameraMode_ReturnAllToNormal()
{
    WorldCameraMode_UndoCameraMoveTransition();
    if (WorldCameraMode_bInMapMode != 0) {
        if (WorldCameraMode_bSwitchLODImmediately != 0) {
            WorldCameraMode_ReturnWorldToNormal();
        }
        if (WorldCameraMode_bUndidCameraMoveTransition == 0) {
            WorldCameraMode_UndoCameraMoveTransition();
        }
        BGSTerrainManager_bLockedUpdates = 0;
        void* obj = Main_GetCameraPortalGraphEntry(appMain);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
        WorldCameraMode_bInMapMode = 0;
    }
}
}   // namespace f4m_140840c00

// @f4 0x140840c50
// WorldCameraMode::DoImmediateTransition   worldcameramode.cpp:255
namespace f4m_140840c60 {
extern void* pPlayer;
extern uint8_t WorldCameraMode_bInMapMode;
extern void* tes_f;
extern void* DAT_14374d8c8;
extern void* BGSTerrainManager_spLODLandRoot;
extern uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern uint8_t BGSTerrainManager_bEnablePrecompVis;
extern uint8_t WorldCameraMode_bLODCulled;
extern void* Main_spWorldRoot;
extern void* appMain;
extern uint8_t BGSTerrainManager_bLockedUpdates;
extern void* DAT_1458d0ab0;
extern uint8_t WorldCameraMode_bPreviousUnderwater;
extern uint8_t BSShaderAccumulator_bSimpleWaterMode;
extern uint8_t WorldCameraMode_bSwitchLODImmediately;

struct Object_140840c60;

struct GlobalRoot_140840c60
{
    uint8_t unk00[0x8b0];           
    Object_140840c60* actor;         
};

struct Controller_140840c60
{
    uint8_t unk00[0x58];            
    uint64_t unk58;                 
};

struct CellInfo_140840c60
{
    uint8_t unk00[0x3d];            
    uint8_t flag3d;                 
};

struct Settings_140840c60
{
    uint8_t unk00[0x108];           
    uint8_t unk108;                 
};

struct Target_140840c60
{
    uint8_t unk00[0xa0];            
    uint8_t unkA0;                  
};

struct Holder_140840c60
{
    uint8_t unk00[0x140];           
    Target_140840c60* unk140;       
};

struct DialogState_140840c60
{
    uint8_t unk00[0x139];           
    uint8_t unk139;                 
};

struct Effect_140840c60
{
    uint8_t unk00[0x10];            
    uint16_t flags10;               
};

struct PlayerState_140840c60
{
    uint8_t unk00[0xa0];            
    Object_140840c60* currentActor;  
    uint64_t unkA8;                 
    uint8_t unkB0;                  
};

Object_140840c60* TES_GetWorldSpace(Controller_140840c60* controller);
Object_140840c60* TESWorldSpace_GetParentWorldSimple(Object_140840c60* actor);
Object_140840c60* TESForm_GetFormByEditorID(void* source);
CellInfo_140840c60* TESWorldSpace_GetTerrainManager(Object_140840c60* actor, uint32_t index);
void BGSTerrainManager_Update(CellInfo_140840c60* cell, void* data, int* mode, uint32_t flags);
DialogState_140840c60* Main_GetCameraPortalGraphEntry(void* source);
Effect_140840c60* TESWaterSystem_FindWaterReflectionCubeMap(PlayerState_140840c60* player, uint32_t index);
void WorldCameraMode_Update();
void WorldCameraMode_SwitchWorldToLOD();

void WorldCameraMode_DoImmediateTransition()
{
    GlobalRoot_140840c60* root = (GlobalRoot_140840c60*)pPlayer;
    WorldCameraMode_bInMapMode = 1;
    Object_140840c60* actor = root->actor;

    if (!actor)
        actor = TES_GetWorldSpace((Controller_140840c60*)tes_f);

    while (actor && TESWorldSpace_GetParentWorldSimple(actor))
        actor = TESWorldSpace_GetParentWorldSimple(actor);

    if (!actor)
        actor = TESForm_GetFormByEditorID(DAT_14374d8c8);

    if (actor && !TESWorldSpace_GetTerrainManager(actor, 0)->flag3d)
        actor = TESForm_GetFormByEditorID(DAT_14374d8c8);

    Settings_140840c60* settings = (Settings_140840c60*)BGSTerrainManager_spLODLandRoot;
    WorldCameraMode_bUndidCameraMoveTransition = 0;
    uint8_t enabled = settings->unk108 & 1;
    BGSTerrainManager_bEnablePrecompVis = 0;
    WorldCameraMode_bLODCulled = enabled;

    Controller_140840c60* controller = (Controller_140840c60*)tes_f;
    if (controller->unk58 == 0 && actor == TES_GetWorldSpace(controller))
    {
        int mode = 2;
        Target_140840c60* target = ((Holder_140840c60*)Main_spWorldRoot)->unk140;
        BGSTerrainManager_Update(TESWorldSpace_GetTerrainManager(actor, 0), &target->unkA0, &mode, 0);
    }

    BGSTerrainManager_bLockedUpdates = 1;
    Main_GetCameraPortalGraphEntry(appMain)->unk139 = 0;

    PlayerState_140840c60* player = (PlayerState_140840c60*)DAT_1458d0ab0;
    WorldCameraMode_bPreviousUnderwater = player->unkB0;
    Effect_140840c60* effect = TESWaterSystem_FindWaterReflectionCubeMap(player, 0);
    if (effect)
        effect->flags10 |= 0x1000;

    BSShaderAccumulator_bSimpleWaterMode = 1;
    ((PlayerState_140840c60*)DAT_1458d0ab0)->currentActor = actor;
    ((PlayerState_140840c60*)DAT_1458d0ab0)->unkB0 = 0;
    WorldCameraMode_Update();

    if (WorldCameraMode_bSwitchLODImmediately)
        WorldCameraMode_SwitchWorldToLOD();
}
}   // namespace f4m_140840c60

// @f4 0x140840df0
// WorldCameraMode::UndoImmediateTransition   worldcameramode.cpp:351
namespace f4m_140840e00 {
extern "C" void WorldCameraMode_ReturnWorldToNormal();
extern "C" void WorldCameraMode_UndoCameraMoveTransition();
extern "C" void* Main_GetCameraPortalGraphEntry(void* self);
extern "C" char WorldCameraMode_bInMapMode;
extern "C" char WorldCameraMode_bSwitchLODImmediately;
extern "C" char WorldCameraMode_bUndidCameraMoveTransition;
extern "C" char BGSTerrainManager_bLockedUpdates;
extern "C" void* appMain;

extern "C" void WorldCameraMode_UndoImmediateTransition()
{
    if (WorldCameraMode_bInMapMode == 0) {
        return;
    }
    if (WorldCameraMode_bSwitchLODImmediately != 0) {
        WorldCameraMode_ReturnWorldToNormal();
    }
    if (WorldCameraMode_bUndidCameraMoveTransition == 0) {
        WorldCameraMode_UndoCameraMoveTransition();
    }
    void* self = appMain;
    BGSTerrainManager_bLockedUpdates = 0;
    void* obj = Main_GetCameraPortalGraphEntry(self);
    *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
    WorldCameraMode_bInMapMode = 0;
}
}   // namespace f4m_140840e00

// @f4 0x140840e50
// WorldCameraMode::DoCameraMoveTransition   worldcameramode.cpp:295
namespace f4m_140840e60 {
struct Type_145aa4288;
struct Type_1458d3300;
struct Result4;
struct Result6;
struct Type4_98;
struct Type5_80;
class Type6_10;
class Type7_18;

struct Type_145aa4288
{
	char pad00[0x98];
	Type4_98* p98;
};

struct Type_1458d3300
{
	char pad00[0x48];
	unsigned __int64 u48;
};

struct Result4
{
	char pad00[0x738];
	unsigned __int64 u738;
};

struct Result6
{
	char pad00[0x10];
	unsigned short u10;
};

struct Type4_98
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x50];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x10];
	Type6_10* p10;
	Type7_18* p18;
};

class Type6_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Type7_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

extern unsigned char WorldCameraMode_bSwitchLODImmediately;
extern unsigned char BGSTerrainManager_bLockedUpdates;
extern Type_145aa4288* tes_f;
extern unsigned char BSSegmentedTriShape_bDisableSegmentedTriShapes;
extern Type_1458d3300* DAT_1458d3300;
extern unsigned __int64 WorldCameraMode_pPreviousRegion;
extern unsigned __int64 DAT_1458d0ab0;
extern unsigned __int64 WorldCameraMode_pPreviousLightingTemplate;
extern unsigned __int64 ImageSpaceManager_pInstance;
extern char TESWeather_kImageSpaceBaseData[];
extern char TESWeather_kImageSpaceLUTData[];
void WorldCameraMode_SwitchWorldToLOD();
void Sky_StoreCloudTextures(Type4_98*);
void Sky_PerformWeatherStateOp(Type4_98*, unsigned int);
void Sky_SetMode(Type4_98*, unsigned int);
Result4* BSTSingletonImplicit_QInstance();
void Sky_ForceWeather(Type4_98*, unsigned __int64, unsigned char);
Result6* TESWaterSystem_FindWaterReflectionCubeMap(unsigned __int64, unsigned int);
void Sky_Update(Type4_98*, float);
void ImageSpaceManager_SetOverrideBaseData(unsigned __int64, void*);
void ImageSpaceManager_ResetToBaseData(unsigned __int64);
void ImageSpaceManager_FinishApplyModifiers(unsigned __int64);
void ImageSpaceManager_SetLUTData(unsigned __int64, void*);
void AppResourceCaching_Resume();

void WorldCameraMode_DoCameraMoveTransition()
{
	BGSTerrainManager_bLockedUpdates = 0;
	if (!WorldCameraMode_bSwitchLODImmediately)
	{
	WorldCameraMode_SwitchWorldToLOD();
	}
	Type_145aa4288* v0 = tes_f;
	BSSegmentedTriShape_bDisableSegmentedTriShapes = 1;
	Type4_98* v1 = v0->p98;
	if (v1)
	{
	WorldCameraMode_pPreviousRegion = DAT_1458d3300->u48;
	Sky_StoreCloudTextures(v1);
	Sky_PerformWeatherStateOp(v1, 0);
	Sky_SetMode(v1, 3);
	Result4* r4 = BSTSingletonImplicit_QInstance();
	unsigned __int64 v2 = r4->u738;
	if (v2)
	{
	Sky_ForceWeather(v1, v2, 1);
	}
	Result6* r6 = TESWaterSystem_FindWaterReflectionCubeMap(DAT_1458d0ab0, 0);
	if (r6)
	{
	r6->u10 = r6->u10 | 0x1000;
	}
	WorldCameraMode_pPreviousLightingTemplate = v1->u28;
	v1->u28 = 0;
	Sky_Update(v1, 0.0f);
	ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager_pInstance, TESWeather_kImageSpaceBaseData);
	ImageSpaceManager_ResetToBaseData(ImageSpaceManager_pInstance);
	ImageSpaceManager_FinishApplyModifiers(ImageSpaceManager_pInstance);
	ImageSpaceManager_SetLUTData(ImageSpaceManager_pInstance, TESWeather_kImageSpaceLUTData);
	v1->p80->p10->V45(1);
	v1->p80->p18->V45(1);
	}
	AppResourceCaching_Resume();
}
}   // namespace f4m_140840e60

// @f4 0x140840f90
// WorldCameraMode::UndoCameraMoveTransition   worldcameramode.cpp:369
namespace f4m_140840fa0 {
class BGSDistantObjectBlock;
class BGSTerrainChunk;
struct ImageSpaceBaseData;
class ImageSpaceManager;
class Sky;
class TESWaterReflections;
class TESWaterSystem;
class WorldCameraMode;
class BGSDistantObjectBlock {
public:
    static void SetMapMode(bool);
};
class BGSTerrainChunk {
public:
    static void AttachWater(bool);
    static void SetMapMode(bool);
};
class ImageSpaceManager {
public:
    void SetOverrideBaseData(ImageSpaceBaseData const *);
    void ResetToBaseData();
};
class Sky {
public:
    enum WeatherStateOperation {};
    friend class WorldCameraMode;
protected:
    void PerformWeatherStateOp(Sky::WeatherStateOperation);
public:
    void Update(float);
    void ClearStoredCloudTextures();
};
class TESWaterSystem {
public:
    TESWaterReflections * FindWaterReflectionCubeMap(bool);
};
class WorldCameraMode {
public:
    static void UndoCameraMoveTransition();
private:
    static void ReturnWorldToNormal();
};

extern uint8_t BGSTerrainManager_bEnablePrecompVis;
extern uint8_t * DAT_1458d0ab0;
extern int64_t DAT_1458d3300;
extern uint8_t BGSTerrainManager_bLockedUpdates;
extern char WorldCameraMode_bLODCulled;
extern char WorldCameraMode_bSwitchLODImmediately;
extern uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern char WorldCameraMode_bInMapMode;
extern uint8_t WorldCameraMode_bPreviousUnderwater;
extern uint64_t WorldCameraMode_pPreviousRegion;
extern uint64_t WorldCameraMode_pPreviousLightingTemplate;
extern int64_t tes_f;
extern uint8_t BSSegmentedTriShape_bDisableSegmentedTriShapes;
extern uint8_t * ImageSpaceManager_pInstance;

// src: PC_PDB_2019 0x140840fa0
void WorldCameraMode::UndoCameraMoveTransition()
{
    uint8_t *self;
    uint8_t *v1;

    if (WorldCameraMode_bInMapMode != '\0') {
        BGSTerrainManager_bLockedUpdates = 1;
        if (WorldCameraMode_bSwitchLODImmediately == '\0') {
            WorldCameraMode::ReturnWorldToNormal();
        }
        BSSegmentedTriShape_bDisableSegmentedTriShapes = 0;
        BGSTerrainManager_bEnablePrecompVis = 1;
        if (WorldCameraMode_bLODCulled != '\0') {
            BGSTerrainChunk::AttachWater(false);
        }
        BGSTerrainChunk::SetMapMode(false);
        BGSDistantObjectBlock::SetMapMode(false);
        self = *(uint8_t **)(tes_f + 0x98);
        if (self != (uint8_t *)0x0) {
            ((Sky *)(self))->PerformWeatherStateOp((Sky::WeatherStateOperation)(1));
            {
                uint64_t saved = WorldCameraMode_pPreviousRegion;
                *(uint64_t *)(DAT_1458d3300 + 0x48) = saved;
            }
            {
                uint8_t mode = WorldCameraMode_bPreviousUnderwater;
                DAT_1458d0ab0[0xb0] = mode;
            }
            ((ImageSpaceManager *)(ImageSpaceManager_pInstance))->SetOverrideBaseData((ImageSpaceBaseData const *)((uint8_t *)0x0));
            ((ImageSpaceManager *)(ImageSpaceManager_pInstance))->ResetToBaseData();
            *(uint64_t *)(self + 0x28) = WorldCameraMode_pPreviousLightingTemplate;
            WorldCameraMode_pPreviousLightingTemplate = 0;
            *(uint8_t *)(*(int64_t *)(self + 0x88) + 0x512) = 1;
            ((Sky *)(self))->Update(0.0f);
            ((Sky *)(self))->ClearStoredCloudTextures();
        }
        WorldCameraMode_pPreviousRegion = 0;
        v1 = ((uint8_t *)(((TESWaterSystem *)(DAT_1458d0ab0))->FindWaterReflectionCubeMap(false)));
        if (v1 != (uint8_t *)0x0) {
            *(uint16_t *)(v1 + 0x10) = *(uint16_t *)(v1 + 0x10) & 0xefff;
        }
        *(uint64_t *)(DAT_1458d0ab0 + 0xa0) = 0;
        WorldCameraMode_bUndidCameraMoveTransition = 1;
    }
    return;
}
}   // namespace f4m_140840fa0

// @f4 0x1408410e0
// WorldCameraMode::Update   worldcameramode.cpp:424
namespace f4m_1408410f0 {
// Reads the high-resolution performance counter.  src: reasoned name
extern "C" uint64_t BSTimer_GetHighPrecisionTime(void* timer);

// Updates the frame timer with the elapsed time.  src: reasoned name
extern "C" void BSTimer_Update(void* timer, uint64_t elapsed);

// The per-frame parameters handed to the renderer.  src: reasoned name
struct FrameParams {
    float value;         // 0x00
    uint64_t unknown08;  // 0x08
    uint64_t unknown10;  // 0x10
    uint32_t unknown18;  // 0x18
};

// Submits the frame parameters to the renderer object.  src: reasoned name
extern "C" void NiAVObject_Update(void* renderer, FrameParams* params);

// The timer baseline and its frequency.  src: reasoned name
extern "C" uint64_t WorldCameraMode_MapTimer;
extern "C" uint64_t BSTimer_uiFrequency;

// The renderer object and its frame-state gate.  src: reasoned name
extern "C" uint8_t* WorldCameraMode_spCloudLayer;
extern "C" uint32_t DAT_145a59328;

// The frame counter and its scaling constants.  src: reasoned name
extern "C" uint64_t DAT_145a59308;
extern "C" float DAT_142c4b1ec;
extern "C" float DAT_142c4b194;

// The toggled frame-state flag.  src: reasoned name
extern "C" uint32_t DAT_146721cc4;

// Advances the frame timer and submits a frame to the renderer when its state allows it.  src: reasoned name
void UpdateFrameTimer()
{
    uint64_t now = BSTimer_GetHighPrecisionTime(&WorldCameraMode_MapTimer);
    uint64_t elapsed = (now - WorldCameraMode_MapTimer) * 1000 / BSTimer_uiFrequency;
    BSTimer_Update(&WorldCameraMode_MapTimer, elapsed);

    if (WorldCameraMode_spCloudLayer != NULL && DAT_145a59328 == 0)
    {
        float value = (float)DAT_145a59308;
        value *= DAT_142c4b194;

        FrameParams params = { value, 0, 1, 0 };
        NiAVObject_Update(WorldCameraMode_spCloudLayer, &params);

        DAT_146721cc4 ^= 1;
    }
}
}   // namespace f4m_1408410f0

// @f4 0x140841190
// WorldCameraMode::KillSDM   worldcameramode.cpp:418
namespace f4m_1408411a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* WorldCameraMode_spCloudLayer;

void WorldCameraMode_KillSDM()
{
	RefCounted* pObject = WorldCameraMode_spCloudLayer;
	if (pObject)
	{
		WorldCameraMode_spCloudLayer = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1408411a0

// @f4 0x1408411c0
// WorldCameraMode::QCloudsVisible   worldcameramode.cpp:439
namespace f4m_1408411d0 {
// src: CommonLibF4, RE/N/NiAVObject.h
class NiAVObject
{
public:
    bool GetAppCulled() const { return (flags & 1) != 0; }

private:
    unsigned char unk00[0x108];
    uint64_t flags;
};

template<class T> class NiPointer
{
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

extern NiPointer<NiAVObject> WorldCameraMode_spCloudLayer;

class WorldCameraMode
{
public:
    static bool QCloudsVisible();
};

// src: PC_PDB_2019 0x1408411d0
bool WorldCameraMode::QCloudsVisible()
{
    return WorldCameraMode_spCloudLayer ? !WorldCameraMode_spCloudLayer->GetAppCulled() : false;
}
}   // namespace f4m_1408411d0

// @f4 0x1408411f0
// WorldCameraMode::SetCloudsVisible   worldcameramode.cpp:440
namespace f4m_140841200 {
// src: reasoned name. The settings object: virtual slot 45 switches it on or off, and its first flag bit at +0x108
// says it is off.
class SettingsSwitch {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void SetEnabled(bool enabled);  // 2D (reasoned name)

    char unk008[0x100];
    uint8_t disabled : 1;  // 108
};

extern SettingsSwitch* WorldCameraMode_spCloudLayer;  // the settings object, when it exists

// src: reasoned name. Switches the setting on unless the flag says otherwise.
void WorldCameraMode_SetCloudsVisible(bool disabled)
{
    if (WorldCameraMode_spCloudLayer) {
        WorldCameraMode_spCloudLayer->SetEnabled(!disabled);
    }
}
}   // namespace f4m_140841200

// @f4 0x140841220
// WorldCameraMode::DetermineMapWorld   worldcameramode.cpp:215
namespace f4m_140841230 {
// src: PC_PDB_2019 (BGSTerrainManager: whether its map terrain is ready at 0x3d, name assumed)
class BGSTerrainManager
{
public:
    char cData00[0x3d];
    bool bHasMapData;   // 0x3d
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

// src: PC_PDB_2019 (PlayerCharacter: the world the map is forced to at 0x8b0, name assumed)
class PlayerCharacter
{
public:
    char cData00[0x8b0];
    TESWorldSpace* pMapWorldOverride;   // 0x8b0
};

extern PlayerCharacter* pPlayer;   // the player
extern TES* tes_f;               // the world
extern const char* DAT_14374d8c8;        // the editor ID of the default map world

TESWorldSpace* TESForm_GetFormByEditorID(const char* apEditorID);   // the world space with that editor ID

// src: PC_PDB_2019 (WorldCameraMode)
class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
};

// The world the map shows: the player's forced map world or the current one, taken up to its root parent; the default
// world when there is none or its terrain has no map data.
// src: PC_PDB_2019 0x140841230
TESWorldSpace* WorldCameraMode::DetermineMapWorld()
{
    TESWorldSpace* pWorld = pPlayer->pMapWorldOverride;
    if (!pWorld)
        pWorld = tes_f->GetWorldSpace();
    while (pWorld && pWorld->GetParentWorldSimple())
        pWorld = pWorld->GetParentWorldSimple();
    if (!pWorld)
        pWorld = TESForm_GetFormByEditorID(DAT_14374d8c8);
    if (pWorld && !pWorld->GetTerrainManager(false)->bHasMapData)
        pWorld = TESForm_GetFormByEditorID(DAT_14374d8c8);
    return pWorld;
}
}   // namespace f4m_140841230

// @f4 0x1408412c0
// WorldCameraMode::SwitchWorldToLOD   worldcameramode.cpp:126
namespace f4m_1408412d0 {
class TESWorldSpace;
class BGSTerrainNode;
class TESObjectCELL;

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullA;
        bool bCullB;
        bool bCullC;
        bool bCullD;
        bool bCullE;

        CullState() { bCullD = false; bCullE = false; bCullA = false; bCullB = false; bCullC = false; }
    };

    void SetMapMode(bool abMapMode);
    void SetCullState(const CullState& arState);

    uint8_t unk00[0x10];
    BGSTerrainNode* pRootNode;
};

class BGSTerrainNode
{
public:
    void Show(bool abShow);
};

class BGSTerrainChunk
{
public:
    static void AttachWater(bool abAttach);
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESWorldSpace* GetParentWorldSimple() const;
};

class NiAVObject
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void SetAppCulled(bool abCulled);
};

class NiNode
{
public:
    uint8_t unk000[0x128];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint8_t unk00[0x10];
    uint32_t uiLength;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x38];
    TESObjectCELL* pInteriorCell;
};

class PlayerCharacter
{
public:
    uint8_t unk000[0x8b0];
    TESWorldSpace* pWorldSpace;
};

struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};

class BSShaderManager
{
public:
    static void SetLoadedRange(tagRECT* apRect);
};

struct CullCellNodeFunctor
{
    bool bCull;
};

struct MoveMapRefFunctor
{
    void* pData;
};

extern PlayerCharacter* pPlayer;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern bool WorldCameraMode_bLODCulled;
extern TES* tes_f;
extern uint32_t WorldCameraMode_CulledCellNodes[6];
extern void* BGSTerrainManager_spLODLandRoot;

void CullCellNodeFunctor_op_call(CullCellNodeFunctor* apFunctor, TESObjectCELL* apCell);
void TESObjectCELL_ForEachReference(TESObjectCELL* apCell, MoveMapRefFunctor* apFunctor);

class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
    static void SwitchWorldToLOD();
};

inline void CullCellNodes(TESObjectCELL* apCell)
{
    const uint32_t* pindex = WorldCameraMode_CulledCellNodes;
    for (size_t i = 0; i < 6; ++i, ++pindex)
    {
        uint32_t uiIndex = *pindex;
        NiNode* pnode = apCell->Get3D();
        if (pnode && uiIndex < pnode->usSize)
        {
            NiAVObject* pchild = pnode->ppChildren[uiIndex];
            if (pchild)
                pchild->SetAppCulled(true);
        }
    }
}

// src: PC_PDB_2019 0x1408412d0
void WorldCameraMode::SwitchWorldToLOD()
{
    TESWorldSpace* pmapWorld = DetermineMapWorld();
    for (TESWorldSpace* pworld = pPlayer->pWorldSpace;
         pworld && pworld != pmapWorld && pworld->GetTerrainManager(false);
         pworld = pworld->GetParentWorldSimple())
    {
        BGSTerrainNode* pnode = pworld->GetTerrainManager(false)->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    BGSTerrainManager* pcurrent = BGSTerrainManager_pActiveManager;
    if (pcurrent && pmapWorld && pcurrent != pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainNode* pnode = pcurrent->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    if (pmapWorld && pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainManager* pmanager = pmapWorld->GetTerrainManager(false);
        pmanager->SetMapMode(true);
        BGSTerrainManager::CullState kstate;
        kstate.bCullC = true;
        pmanager->SetCullState(kstate);
    }

    if (WorldCameraMode_bLODCulled)
        BGSTerrainChunk::AttachWater(true);

    TES* ptes = tes_f;
    {
    CullCellNodeFunctor kcullFunc;
    kcullFunc.bCull = true;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    if (pinterior)
    {
        CullCellNodes(pinterior);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        for (uint32_t x = 0; x < pgrid->uiLength; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiLength; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    CullCellNodes(pcell);
            }
        }

        TESObjectCELL* psky = ptes->GetSkyCell();
        if (psky && psky->cCellState == 8)
            CullCellNodeFunctor_op_call(&kcullFunc, psky);
    }
    }

    TESObjectCELL* psky2 = tes_f->GetSkyCell();
    if (psky2)
    {
        MoveMapRefFunctor kmoveFunc;
        kmoveFunc.pData = BGSTerrainManager_spLODLandRoot;
        TESObjectCELL_ForEachReference(psky2, &kmoveFunc);
    }

    tagRECT kemptyRect;
    kemptyRect.top = 0;
    kemptyRect.right = 0;
    kemptyRect.left = 0;
    kemptyRect.bottom = 0;
    BSShaderManager::SetLoadedRange(&kemptyRect);
}
}   // namespace f4m_1408412d0

// @f4 0x1408415b0
// WorldCameraMode::ReturnWorldToNormal   worldcameramode.cpp:181
namespace f4m_1408415c0 {
struct TESWorldSpace;
struct BGSTerrainManager;

struct CullCellNodeFunctor
{
    bool bCull;
};

extern void* pPlayer;
extern void* tes_f;
extern void* BGSTerrainManager_pActiveManager;
extern uint32_t WorldCameraMode_CulledCellNodes;

void* WorldCameraMode_DetermineMapWorld();
BGSTerrainManager* TESWorldSpace_GetTerrainManager(TESWorldSpace*, bool);
TESWorldSpace* TESWorldSpace_GetParentWorldSimple(TESWorldSpace*);
void BGSTerrainNode_Show(void*, bool);
void** GridCellArray_Get(void*, uint32_t, uint32_t);
void* TESObjectCELL_Get3D(void*);
void* TES_GetSkyCell(void*);
__declspec(noalias) uint32_t CullCellNodeFunctor_op_call(const CullCellNodeFunctor&, void*);
void BGSTerrainManager_SetMapMode(BGSTerrainManager*, bool);
void BGSTerrainManager_RestoreCullState(BGSTerrainManager*);

static inline void CullNode(void* node)
{
    (*(void (__fastcall **)(void*, int))(*(uintptr_t*)node + 0x168))(node, 0);
}

void WorldCameraMode_ReturnWorldToNormal()
{
    TESWorldSpace* mapWorld = (TESWorldSpace*)WorldCameraMode_DetermineMapWorld();
    TESWorldSpace* world = *(TESWorldSpace**)((uint8_t*)pPlayer + 0x8b0);

    while (world != 0 && world != mapWorld &&
        TESWorldSpace_GetTerrainManager(world, false) != 0)
    {
        BGSTerrainManager* terrainManager = TESWorldSpace_GetTerrainManager(world, false);
        void* terrainNode = *(void**)((uint8_t*)terrainManager + 0x10);
        if (terrainNode != 0)
        {
            BGSTerrainNode_Show(terrainNode, true);
        }
        world = TESWorldSpace_GetParentWorldSimple(world);
    }

    BGSTerrainManager* mapTerrainManager = (BGSTerrainManager*)BGSTerrainManager_pActiveManager;
    if (mapTerrainManager != 0 && mapWorld != 0)
    {
        if (mapTerrainManager != TESWorldSpace_GetTerrainManager(mapWorld, false))
        {
            void* terrainNode = *(void**)((uint8_t*)mapTerrainManager + 0x10);
            if (terrainNode != 0)
            {
                BGSTerrainNode_Show(terrainNode, true);
            }
        }
    }
    void* tes = tes_f;

    CullCellNodeFunctor cullNodeFunc;
    (&cullNodeFunc.bCull)[0] = false;
    void* __restrict cell = *(void**)((uint8_t*)tes + 0x58);

    if (cell != 0)
    {
        uint32_t* indices = &WorldCameraMode_CulledCellNodes;
        uint64_t count = 6;
        do
        {
            uint32_t index = *indices;
            void* node3D = TESObjectCELL_Get3D(cell);
            if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
            {
                void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                if (node != 0)
                {
                    CullNode(node);
                }
            }
            ++indices;
        } while (--count != 0);
    }
    else
    {
        uint32_t row = 0;
        void* grid = *(void**)((uint8_t*)tes + 0x18);
        
        uint64_t cullCount = (uint64_t)row + 6;
        if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
        {
            do
            {
                uint32_t column = 0;
                if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
                {
                    do
                    {
                        void** entry = GridCellArray_Get(grid, row, column);
                        void* gridCell = *entry;
                        if (gridCell != 0 && *(uint8_t*)((uint8_t*)gridCell + 0x44) == 8)
                        {
                            uint32_t* indices = &WorldCameraMode_CulledCellNodes;
                            uint64_t count = cullCount;
                            do
                            {
                                uint32_t index = *indices;
                                void* node3D = TESObjectCELL_Get3D(gridCell);
                                if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
                                {
                                    void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                                    void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                                    if (node != 0)
                                    {
                                        CullNode(node);
                                    }
                                }
                                ++indices;
                            } while (--count != 0);
                        }
                        ++column;
                    } while (column < *(uint32_t*)((uint8_t*)grid + 0x10));
                }
                ++row;
            } while (row < *(uint32_t*)((uint8_t*)grid + 0x10));
        }

        void* skyCell = TES_GetSkyCell(tes);
        if (skyCell != 0 && *(uint8_t*)((uint8_t*)skyCell + 0x44) == 8)
        {
            CullCellNodeFunctor_op_call(cullNodeFunc, skyCell);
        }
    }

    if (mapWorld != 0 && TESWorldSpace_GetTerrainManager(mapWorld, false) != 0)
    {
        BGSTerrainManager* terrainManager = TESWorldSpace_GetTerrainManager(mapWorld, false);
        BGSTerrainManager_SetMapMode(terrainManager, false);
        BGSTerrainManager_RestoreCullState(terrainManager);
    }
}
}   // namespace f4m_1408415c0

// @f4 0x140841840
// <lambda_70ccfebf8e29bd4d833dc48cb6165915>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140841850 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_70ccfebf_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140841850

// @f4 0x1408418c0
// <lambda_9fe1b1a381c43f7a6bfa0c99e6adbd92>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408418d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_9fe1b1a3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408418d0

// @f4 0x140841950
// <lambda_f148fc29c745e848579502f74808edf4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140841960 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_f148fc29_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140841960

// @f4 0x140841970
// <lambda_f148fc29c745e848579502f74808edf4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140841980 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f148fc29(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140841980

// @f4 0x1408419c0
// <lambda_14fd76e7b26e6abd0dc5640dce4dc964>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408419d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14fd76e7_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408419d0

// @f4 0x140841a10
// <lambda_14fd76e7b26e6abd0dc5640dce4dc964>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140841a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14fd76e7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140841a20

// @f4 0x140841b10
// GridCellArray::ForEachAttachedCell<`anonymous namespace'::CullCellNodeFunctor>   gridcell.h:118
namespace f4m_140841b20 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to CullCellNodeFunctor_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t CullCellNodeFunctor_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = CullCellNodeFunctor_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140841b20

// @f4 0x140841bc0
// TES::ForEachLoadedCell<`anonymous namespace'::CullCellNodeFunctor>   tes.h:522
namespace f4m_140841bd0 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 CullCellNodeFunctor_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = CullCellNodeFunctor_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = CullCellNodeFunctor_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_140841bd0

// @f4 0x140841d30
// BSTimer::BSTimer   bstimer.h:48
namespace f4m_140841d40 {
void BSTimer_Init(void*, int);

void* BSTimer_ctor(void* apArg1)
{
    BSTimer_Init(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_140841d40

// @f4 0x140841d70
// `anonymous namespace'::CullCellNodeFunctor::operator()   worldcameramode.cpp:109
namespace f4m_140841d80 {
extern "C" void* TESObjectCELL_Get3D(void* handle);
extern "C" uint32_t WorldCameraMode_CulledCellNodes;

struct Cls_140841d80_ctx {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" int CullCellNodeFunctor_op_call(uint8_t* self, void* handle)
{
    uint32_t* table = &WorldCameraMode_CulledCellNodes;
    uint64_t count = 6;
    do {
        uint32_t idx = *table;
        Cls_140841d80_ctx* ctx = static_cast<Cls_140841d80_ctx*>(TESObjectCELL_Get3D(handle));
        if (ctx != nullptr && idx < ctx->unk132) {
            void* obj = ctx->unk128[idx];
            if (obj != nullptr) {
                void** vtbl = *static_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x2d])(obj, *self);
            }
        }
        ++table;
        --count;
    } while (count != 0);
    return static_cast<int>(count + 1);
}
}   // namespace f4m_140841d80

// @f4 0x140841e00
// `anonymous namespace'::MoveMapRefFunctor::operator()   worldcameramode.cpp:89
namespace f4m_140841e10 {
struct FlagHolder_140841e10 { uint8_t pad[0x10]; uint32_t flags; bool IsSet() const { return (flags >> 28) & 1; } };
struct Inner_140841e10;
struct Link_140841e10 { virtual void p0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47(); virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51(); virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55(); virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59(); virtual void a60(); virtual void Notify(Inner_140841e10* obj); };
struct Inner_140841e10 { uint8_t pad[0x28]; Link_140841e10* link; };
struct Target_140841e10 {
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual void q63();
    virtual void q64();
    virtual void q65();
    virtual void q66();
    virtual void q67();
    virtual void q68();
    virtual void q69();
    virtual void q70();
    virtual void q71();
    virtual void q72();
    virtual void q73();
    virtual void q74();
    virtual void q75();
    virtual void q76();
    virtual void q77();
    virtual void q78();
    virtual void q79();
    virtual void q80();
    virtual void q81();
    virtual void q82();
    virtual void q83();
    virtual void q84();
    virtual void q85();
    virtual void q86();
    virtual void q87();
    virtual void q88();
    virtual void q89();
    virtual void q90();
    virtual void q91();
    virtual void q92();
    virtual void q93();
    virtual void q94();
    virtual void q95();
    virtual void q96();
    virtual void q97();
    virtual void q98();
    virtual void q99();
    virtual void q100();
    virtual void q101();
    virtual void q102();
    virtual void q103();
    virtual void q104();
    virtual void q105();
    virtual void q106();
    virtual void q107();
    virtual void q108();
    virtual void q109();
    virtual void q110();
    virtual void q111();
    virtual void q112();
    virtual void q113();
    virtual void q114();
    virtual void q115();
    virtual void q116();
    virtual void q117();
    virtual void q118();
    virtual void q119();
    virtual void q120();
    virtual void q121();
    virtual void q122();
    virtual void q123();
    virtual void q124();
    virtual void q125();
    virtual void q126();
    virtual void q127();
    virtual void q128();
    virtual void q129();
    virtual void q130();
    virtual void q131();
    virtual void q132();
    virtual void q133();
    virtual void q134();
    virtual void q135();
    virtual void q136();
    virtual void q137();
    virtual void q138();
    virtual void q139();
    virtual Inner_140841e10* GetInner();
    uint8_t pad[0xe0 - 8];
    FlagHolder_140841e10* holder;
};
struct Owner_140841e10 { virtual void p0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27(); virtual void b28(); virtual void b29(); virtual void b30(); virtual void b31(); virtual void b32(); virtual void b33(); virtual void b34(); virtual void b35(); virtual void b36(); virtual void b37(); virtual void b38(); virtual void b39(); virtual void b40(); virtual void b41(); virtual void b42(); virtual void b43(); virtual void b44(); virtual void b45(); virtual void b46(); virtual void b47(); virtual void b48(); virtual void b49(); virtual void b50(); virtual void b51(); virtual void b52(); virtual void b53(); virtual void b54(); virtual void b55(); virtual void b56(); virtual void b57(); virtual void Attach(Inner_140841e10* obj, bool flag); };
struct Mgr_140841e10 { Owner_140841e10* owner; };

int MoveMapRefFunctor_op_call(Mgr_140841e10* self, Target_140841e10* target)
{
    if (target && target->holder->IsSet())
    {
        Inner_140841e10* inner = target->GetInner();
        inner->link->Notify(inner);
        self->owner->Attach(inner, true);
    }
    return 1;
}
}   // namespace f4m_140841e10

// @f4 0x140841e90
// BSTimer::GetHighPrecisionTickCount   bstimer.h:96
namespace f4m_140841ea0 {
extern uint64_t BSTimer_uiFrequency;  // the tick frequency

// src: reasoned name. A timer holding its 64-bit start tick at +0.
class TickTimer {
public:
    uint64_t BSTimer_GetHighPrecisionTime();  // the current tick
    uint64_t BSTimer_GetHighPrecisionTickCount();

    uint64_t start;  // 00
};

// Returns the milliseconds elapsed since the start tick.
uint64_t TickTimer::BSTimer_GetHighPrecisionTickCount()
{
    return (BSTimer_GetHighPrecisionTime() - start) * 1000 / BSTimer_uiFrequency;
}
}   // namespace f4m_140841ea0

// @f4 0x140841f40
// BSTimer::Update   bstimer.h:58
namespace f4m_140841f50 {
extern uint64_t BSTimer_uiFrequency; // the timer frequency (ticks per second)

uint64_t BSTimer_GetHighPrecisionTime(); // the current tick count

// src: reasoned
struct Timer_140841f50
{
    void BSTimer_Update_2();
    void BSTimer_Update(uint64_t milliseconds);

    uint64_t start; // 0x00
};

// Reports the milliseconds elapsed since the start.
void Timer_140841f50::BSTimer_Update_2()
{
    BSTimer_Update((BSTimer_GetHighPrecisionTime() - start) * 1000 / BSTimer_uiFrequency);
}
}   // namespace f4m_140841f50

// @f4 0x142a6fb80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6fb90 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a6fb90

// @f4 0x142a6fbb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6fbc0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6fbc0

// @f4 0x142a6fbc0
// `dynamic initializer for 'WorldCameraMode::MapTimer''   worldcameramode.cpp:70
namespace f4m_142a6fbd0 {
extern unsigned char WorldCameraMode_MapTimer[];
void BSTimer_Init(void* apData, int aiValue);

void init_MapTimer()
{
	BSTimer_Init(WorldCameraMode_MapTimer, 0);
}
}   // namespace f4m_142a6fbd0

// @f4 0x142a6fbd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6fbe0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6fbe0

// @f4 0x142a6fbe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6fbf0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6fbf0

// @f4 0x142a6fbf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a6fc00 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6fc00

// @f4 0x142a6fc00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a6fc10 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6fc10

// @f4 0x142a6fc10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6fc20 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6fc20

// @f4 0x142a6fc20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6fc30 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a6fc30

// @f4 0x142a6fc30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6fc40 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a6fc40

// @f4 0x142a6fc40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6fc50 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a6fc50

// @f4 0x142a6fc50
// `dynamic initializer for 'WorldCameraMode::spCloudLayer''   worldcameramode.cpp:59
namespace f4m_142a6fc60 {
extern char destroy_spCloudLayer;
void atexit_f(void *object);

void init_spCloudLayer() { atexit_f(&destroy_spCloudLayer); }
}   // namespace f4m_142a6fc60

// @f4 0x142a6fc60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6fc70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6fc70

// @f4 0x142a6fc80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6fc90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6fc90

// @f4 0x142a6fca0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6fcb0 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_142a6fcb0

// @f4 0x142a6fcb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6fcc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6fcc0

// @f4 0x142a6fcd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6fce0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6fce0

// @f4 0x142a6feb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6fec0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6fec0

// @f4 0x142a6fed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6fee0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6fee0

// @f4 0x142a702a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a702b0 {
// Dynamic initializer for vBS2HkScaleSC // src: PDB 1.10.155

extern float fBS2HkScaleSC_f; // fBS2HkScaleSC // src: PDB 1.10.155

struct __m128 // src: reasoned
{
    float m128_f32[4];
};

extern __m128 vBS2HkScaleSC_f; // vBS2HkScaleSC // src: PDB 1.10.155

void bhkConvert_init_vBS2HkScaleSC(void)
{
    vBS2HkScaleSC_f.m128_f32[0] = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.m128_f32[1] = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f.m128_f32[2] = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a702b0

// @f4 0x142a702d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a702e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a59334;
extern float DAT_145a59338;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a59334 = fHk2BSScaleSC;
	DAT_145a59338 = fHk2BSScaleSC;
}
}   // namespace f4m_142a702e0

// @f4 0x142bc42a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc42b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc42b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc42b0

// @f4 0x142bc4300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc4310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc4310

// @f4 0x142bc4310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::
namespace f4m_142bc4320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc4320

// @f4 0x142bc4320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bc4330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc4330

// @f4 0x142bc4330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bc4340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc4340

// @f4 0x142bc4340
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc4350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc4350

// @f4 0x142bc4350
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc4360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc4360

// @f4 0x142bc4360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc4370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc4370

// @f4 0x142bc4370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc4380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc4380

// @f4 0x142bc4380
// `dynamic atexit destructor for 'WorldCameraMode::spCloudLayer''
namespace f4m_142bc4390 {
struct RefObject_142bc4390
{
    virtual ~RefObject_142bc4390();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bc4390* WorldCameraMode_spCloudLayer;

void destroy_spCloudLayer_2()
{
    RefObject_142bc4390* object = WorldCameraMode_spCloudLayer;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bc4390
