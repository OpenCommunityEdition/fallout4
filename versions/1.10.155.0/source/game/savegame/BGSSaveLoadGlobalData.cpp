#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140ce4460
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce4470 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce4470

// @f4 0x140ce44b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce44c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ce44c0

// @f4 0x140ce4500
// BGSSaveLoadGlobalData::SaveGlobalDataRange   bgssaveloadglobaldata.cpp:138
namespace f4m_140ce4510 {
// src: string "Unknown global data type %u in SaveGlobalData()" (the step it calls): writes the global data of each
// type in [first, last) to the save file and returns how many types were written.

struct SaveFile;

struct SaveBuffer {
    void* vtbl;
    char* data;
    uint32_t capacity;
    uint32_t position;
    uint64_t unk18;
};
void BGSSaveGameBuffer_ctor(SaveBuffer* buffer);
void BGSSaveGameBuffer_dtor(SaveBuffer* buffer);
void BGSSaveGameBuffer_Save(SaveBuffer* buffer, SaveFile* file);

bool BGSSaveLoadGlobalData_SaveGlobalData(uint32_t type, SaveBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobalData_2(uint32_t type, SaveFile* file);
void SaveGameDataToFileFunction(SaveFile* file, const void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);

uint32_t BGSSaveLoadGlobalData_SaveGlobalDataRange(SaveFile* file, uint32_t first, uint32_t last)
{
    uint32_t written = 0;
    SaveBuffer buffer;
    BGSSaveGameBuffer_ctor(&buffer);
    for (uint32_t type = first; type < last; ++type) {
        if (BGSSaveLoadGlobalData_SaveGlobalData(type, &buffer)) {
            SaveGameDataToFileFunction(file, &type, 4);
            BGSSaveGameBuffer_Save(&buffer, file);
            buffer.position = 0;
        } else if (type == 1001 || type == 9) {
            SaveGameDataToFileFunction(file, &type, 4);
            uint32_t size = 0;
            SaveGameDataToFileFunction(file, &size, 4);
            uint32_t start = BGSSaveLoadFile_GetFilePosition(file);
            BGSSaveLoadGlobalData_SaveGlobalData_2(type, file);
            size = BGSSaveLoadFile_GetFilePosition(file) - start;
            BGSSaveLoadFile_SeekSet(file, start - 4);
            SaveGameDataToFileFunction(file, &size, 4);
            BGSSaveLoadFile_SeekSet(file, start + size);
        } else {
            continue;
        }
        ++written;
    }
    BGSSaveGameBuffer_dtor(&buffer);
    return written;
}
}   // namespace f4m_140ce4510

// @f4 0x140ce4650
// BGSSaveLoadGlobalData::SaveGlobalData   bgssaveloadglobaldata.cpp:213
namespace f4m_140ce4660 {
// SaveGlobalData: writes one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSSaveFormBuffer;

extern void* tes_f;
extern void* DAT_1458cee98;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1458d0778;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_145a057e0;
extern void* DAT_1458ceb20;
extern void* DAT_1458e2a30;
extern void* DAT_1459d7608;
extern void* appMain;
extern void* DAT_145a6ad70;

void BGSSaveLoadGlobalData_SaveLocationData(BGSSaveFormBuffer* buffer);
void TES_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobals(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void CombatManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void UISaveLoadStaticData_SaveGame(BGSSaveFormBuffer* buffer);
void BGSCreatedObjectManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveEffects(BGSSaveFormBuffer* buffer);
void MiscStatManager_SaveGame(BGSSaveFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void ActorCause_SaveActorCausesList(BGSSaveFormBuffer* buffer);
void TESAudio_SaveGame(BGSSaveFormBuffer* buffer);
void TESWorldSpace_SaveAllSkyCellIDs(BGSSaveFormBuffer* buffer);
void BGSLocation_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void TESQuest_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void BGSStoryTeller_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESForm_SaveGameUnloadedFormData(BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalSaveGame(BGSSaveFormBuffer* buffer);
void PlayerControls_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void MenuTopicManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void* BSTSingletonImplicit_QInstance();
void BGSStoryEventManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void IngredientItem_SaveSharedData(BGSSaveFormBuffer* buffer);
void BGSSceneFillerSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSRangeFormationsSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void RadioManager_SaveGame(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveTempEffects(void* manager, BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveAnimation(void* manager, BGSSaveFormBuffer* buffer);
void VATS_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSynchronizedAnimationManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void Main_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESTopicInfo_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void Explosion_Manager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void SaveGameWarning(const char* format, ...);

bool BGSSaveLoadGlobalData_SaveGlobalData(uint32_t type, BGSSaveFormBuffer* buffer)
{
    switch (type) {
    case 1:
        BGSSaveLoadGlobalData_SaveLocationData(buffer);
        return true;
    case 2:
        TES_SaveGame(tes_f, buffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_SaveGlobals(buffer);
        return true;
    case 100:
        ProcessLists_SaveGame(DAT_1458cee98, buffer);
        return true;
    case 101:
        CombatManager_SaveGame(DAT_1459d9dc8, buffer);
        return true;
    case 102:
        UISaveLoadStaticData_SaveGame(buffer);
        return true;
    case 4:
        BGSCreatedObjectManager_SaveGame(DAT_1458d0788, buffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_SaveEffects(buffer);
        return true;
    case 0:
        MiscStatManager_SaveGame(buffer);
        return true;
    case 6:
        Sky_SaveGame(Sky_GetInstance(), buffer);
        return true;
    case 103:
        ActorCause_SaveActorCausesList(buffer);
        return true;
    case 7:
        TESAudio_SaveGame(buffer);
        return true;
    case 8:
        TESWorldSpace_SaveAllSkyCellIDs(buffer);
        return true;
    case 105:
        BGSLocation_SaveGameStaticData(buffer);
        return true;
    case 106:
        TESQuest_SaveGameStaticData(buffer);
        return true;
    case 10:
        BGSStoryTeller_SaveGame(DAT_1458d0778, buffer);
        return true;
    case 11:
        TESForm_SaveGameUnloadedFormData(buffer);
        return true;
    case 116:
        AnimationObjects_SaveGame(DAT_1459d75c0, buffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalSaveGame(buffer);
    case 109:
        PlayerControls_SaveGame(DAT_1459da218, buffer);
        return true;
    case 113:
        MenuTopicManager_SaveGame(DAT_1458ceb30, buffer);
        return true;
    case 110:
        BGSStoryEventManager_SaveGame(BSTSingletonImplicit_QInstance(), buffer);
        return true;
    case 111:
        IngredientItem_SaveSharedData(buffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_SaveGame(DAT_145a057e0, buffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_SaveGame(DAT_1458ceb20, buffer);
        return true;
    case 117:
        RadioManager_SaveGame(buffer);
        return true;
    case 1000:
        ProcessLists_SaveTempEffects(DAT_1458cee98, buffer);
        return true;
    case 1002:
        AnimationObjects_SaveAnimation(DAT_1459d75c0, buffer);
        return true;
    case 1003:
        VATS_SaveGame(DAT_1458e2a30, buffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_SaveGame(DAT_1459d7608, buffer);
        return true;
    case 1005:
        Main_SaveGame(appMain, buffer);
        return true;
    case 1006:
        TESTopicInfo_SaveGameStaticData(buffer);
        return true;
    case 1007:
        Explosion_Manager_SaveGame(DAT_145a6ad70, buffer);
        return true;
    default:
        SaveGameWarning("Unknown global data type %u in SaveGlobalData()", type);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace f4m_140ce4660

// @f4 0x140ce4a70
// BGSSaveLoadGlobalData::SaveGlobalData   bgssaveloadglobaldata.cpp:266
namespace f4m_140ce4a80 {
// src: string "Unknown global data type %u in SaveGlobalData()": saves global data types 9 and 1001 through a sized
// sub-stream of the save file; returns whether the data was written.

struct SaveFile;

struct SaveStream {
    char pad00[0x30];
};
void SaveStorageWrapper_ctor(SaveStream* stream, SaveFile* file);
void SaveStorageWrapper_dtor(SaveStream* stream);

bool BSInputEnableManager_SaveGame(void* system, SaveStream* stream);
void GameVM_SaveGame(void* system, SaveStream* stream);
void SaveGameWarning(const char* format, ...);

extern void* DAT_1458d3308;
extern void* DAT_1458d0780;
extern "C" const char DAT_142d37438[];

bool BGSSaveLoadGlobalData_SaveGlobalData_2(uint32_t type, SaveFile* file)
{
    SaveStream stream;
    SaveStorageWrapper_ctor(&stream, file);
    bool saved;
    switch (type) {
    case 9:
        saved = BSInputEnableManager_SaveGame(DAT_1458d0780, &stream);
        break;
    case 1001:
        GameVM_SaveGame(DAT_1458d3308, &stream);
        saved = true;
        break;
    default:
        SaveGameWarning(DAT_142d37438, type);
        saved = false;
        break;
    }
    SaveStorageWrapper_dtor(&stream);
    return saved;
}
}   // namespace f4m_140ce4a80

// @f4 0x140ce4b10
// BGSSaveLoadGlobalData::LoadGlobalData   bgssaveloadglobaldata.cpp:183
namespace f4m_140ce4b20 {
// src: string "Unknown global data type %u in LoadGlobalData()": reads count global data records from the save file;
// most types load through a work context, types 9 and 1001 through a sized sub-stream.

struct SaveFile;

struct LoadContext {
    char pad00[0x28];
};
void BGSLoadGameBuffer_ctor(LoadContext* context);
void BGSLoadGameBuffer_dtor(LoadContext* context);
void BGSLoadGameBuffer_Load(LoadContext* context, SaveFile* file);

struct LoadStream {
    char pad00[0x38];
};
void LoadStorageWrapper_ctor(LoadStream* stream, SaveFile* file);
void BSStorage_dtor(LoadStream* stream);

void BGSSaveLoadGlobalData_LoadGlobalData(uint32_t type, LoadContext* context);
void LoadGameDataFromFileFunction(SaveFile* file, void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);
void SaveGameWarning(const char* format, ...);
void GameVM_LoadGame(void* system, LoadStream* stream);
void BSInputEnableManager_LoadGame(void* system, LoadStream* stream);

extern void* DAT_1458d3308;
extern void* DAT_1458d0780;
extern "C" const char DAT_142d37468[];

static inline void LoadSizedData(uint32_t type, SaveFile* file)
{
    LoadStream stream;
    LoadStorageWrapper_ctor(&stream, file);
    switch (type) {
    case 9:
        BSInputEnableManager_LoadGame(DAT_1458d0780, &stream);
        break;
    case 1001:
        GameVM_LoadGame(DAT_1458d3308, &stream);
        break;
    default:
        SaveGameWarning(DAT_142d37468, type);
        break;
    }
    BSStorage_dtor(&stream);
}

void BGSSaveLoadGlobalData_LoadGlobalData_2(SaveFile* file, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        LoadContext context;
        BGSLoadGameBuffer_ctor(&context);
        uint32_t type = 0;
        LoadGameDataFromFileFunction(file, &type, 4);
        if (type != 1001 && type != 9) {
            BGSLoadGameBuffer_Load(&context, file);
            BGSSaveLoadGlobalData_LoadGlobalData(type, &context);
        } else {
            uint32_t size = 0;
            LoadGameDataFromFileFunction(file, &size, 4);
            uint32_t start = BGSSaveLoadFile_GetFilePosition(file);
            LoadSizedData(type, file);
            BGSSaveLoadFile_SeekSet(file, start + size);
        }
        BGSLoadGameBuffer_dtor(&context);
    }
}
}   // namespace f4m_140ce4b20

// @f4 0x140ce4c80
// BGSSaveLoadGlobalData::LoadGlobalData   bgssaveloadglobaldata.cpp:283
namespace f4m_140ce4c90 {
// LoadGlobalData: reads one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSLoadFormBuffer;

extern void* tes_f;
extern void* DAT_1458cee98;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1458d0778;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_145a057e0;
extern void* DAT_1458ceb20;
extern void* DAT_1458e2a30;
extern void* DAT_1459d7608;
extern void* appMain;
extern void* DAT_145a6ad70;

void BGSSaveLoadGlobalData_LoadLocationData(BGSLoadFormBuffer* buffer);
void TES_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadGlobals(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void CombatManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void UISaveLoadStaticData_LoadGame(BGSLoadFormBuffer* buffer);
void BGSCreatedObjectManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadEffects(BGSLoadFormBuffer* buffer);
void MiscStatManager_LoadGame(BGSLoadFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void ActorCause_LoadActorCausesList(BGSLoadFormBuffer* buffer);
void TESAudio_LoadGame(BGSLoadFormBuffer* buffer);
void TESWorldSpace_LoadAllSkyCellIDs(BGSLoadFormBuffer* buffer);
void BGSLocation_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void TESQuest_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void BGSStoryTeller_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESForm_LoadGameUnloadedFormData(BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalLoadGame(BGSLoadFormBuffer* buffer);
void PlayerControls_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void MenuTopicManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void* BSTSingletonImplicit_QInstance();
void BGSStoryEventManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void IngredientItem_LoadSharedData(BGSLoadFormBuffer* buffer);
void BGSSceneFillerSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSRangeFormationsSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void RadioManager_LoadGame(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadTempEffects(void* manager, BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadAnimation(void* manager, BGSLoadFormBuffer* buffer);
void VATS_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSynchronizedAnimationManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void Main_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESTopicInfo_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void Explosion_Manager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void SaveGameWarning(const char* format, ...);

bool BGSSaveLoadGlobalData_LoadGlobalData(uint32_t type, BGSLoadFormBuffer* buffer)
{
    switch (type) {
    case 1:
        BGSSaveLoadGlobalData_LoadLocationData(buffer);
        return true;
    case 2:
        TES_LoadGame(tes_f, buffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_LoadGlobals(buffer);
        return true;
    case 100:
        ProcessLists_LoadGame(DAT_1458cee98, buffer);
        return true;
    case 101:
        CombatManager_LoadGame(DAT_1459d9dc8, buffer);
        return true;
    case 102:
        UISaveLoadStaticData_LoadGame(buffer);
        return true;
    case 4:
        BGSCreatedObjectManager_LoadGame(DAT_1458d0788, buffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_LoadEffects(buffer);
        return true;
    case 0:
        MiscStatManager_LoadGame(buffer);
        return true;
    case 6:
        Sky_LoadGame(Sky_GetInstance(), buffer);
        return true;
    case 103:
        ActorCause_LoadActorCausesList(buffer);
        return true;
    case 7:
        TESAudio_LoadGame(buffer);
        return true;
    case 8:
        TESWorldSpace_LoadAllSkyCellIDs(buffer);
        return true;
    case 105:
        BGSLocation_LoadGameStaticData(buffer);
        return true;
    case 106:
        TESQuest_LoadGameStaticData(buffer);
        return true;
    case 10:
        BGSStoryTeller_LoadGame(DAT_1458d0778, buffer);
        return true;
    case 11:
        TESForm_LoadGameUnloadedFormData(buffer);
        return true;
    case 116:
        AnimationObjects_LoadGame(DAT_1459d75c0, buffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalLoadGame(buffer);
    case 109:
        PlayerControls_LoadGame(DAT_1459da218, buffer);
        return true;
    case 113:
        MenuTopicManager_LoadGame(DAT_1458ceb30, buffer);
        return true;
    case 110:
        BGSStoryEventManager_LoadGame(BSTSingletonImplicit_QInstance(), buffer);
        return true;
    case 111:
        IngredientItem_LoadSharedData(buffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_LoadGame(DAT_145a057e0, buffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_LoadGame(DAT_1458ceb20, buffer);
        return true;
    case 117:
        RadioManager_LoadGame(buffer);
        return true;
    case 1000:
        ProcessLists_LoadTempEffects(DAT_1458cee98, buffer);
        return true;
    case 1002:
        AnimationObjects_LoadAnimation(DAT_1459d75c0, buffer);
        return true;
    case 1003:
        VATS_LoadGame(DAT_1458e2a30, buffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_LoadGame(DAT_1459d7608, buffer);
        return true;
    case 1005:
        Main_LoadGame(appMain, buffer);
        return true;
    case 1006:
        TESTopicInfo_LoadGameStaticData(buffer);
        return true;
    case 1007:
        Explosion_Manager_LoadGame(DAT_145a6ad70, buffer);
        return true;
    default:
        SaveGameWarning("Unknown global data type %u in LoadGlobalData()", type);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace f4m_140ce4c90

// @f4 0x140ce5120
// BGSSaveLoadGlobalData::InitGlobalDataRange   bgssaveloadglobaldata.cpp:361
namespace f4m_140ce5130 {
// src: string "Unknown global data type %u in InitGlobalData()": runs the global data step for each id in [first, last)
// with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning(const char* format, ...);

extern void* tes_f;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d37498[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void ProcessLists_InitLoadGame(void* system, StepContext* context);
void ActorCause_InitLoadActorCausesList(StepContext* context);

void BGSSaveLoadGlobalData_InitGlobalDataRange(uint32_t first, uint32_t last)
{
    StepContext context;
    BGSLoadGameBuffer_ctor(&context);
    for (uint32_t id = first; id < last; ++id) {
        switch (id) {
        case 100:
            ProcessLists_InitLoadGame(DAT_1458cee98, &context);
            break;
        case 103:
            ActorCause_InitLoadActorCausesList(&context);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
        case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
        case 112: case 113: case 114: case 115: case 116: case 117:
        case 1000:
            break;
        case 1001: SkipStep(&context, 1); break;
        case 1003: SkipStep(&context, 3); break;
        case 1004: SkipStep(&context, 4); break;
        case 1005: SkipStep(&context, 5); break;
        case 1006: SkipStep(&context, 6); break;
        case 1007: SkipStep(&context, 7); break;
        default:
            SaveGameWarning(DAT_142d37498, id);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&context);
}
}   // namespace f4m_140ce5130

// @f4 0x140ce5290
// BGSSaveLoadGlobalData::InitGlobalData   bgssaveloadglobaldata.cpp:372
namespace f4m_140ce52a0 {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning(const char* format, ...);

extern void* tes_f;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d37498[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void ProcessLists_InitLoadGame(void* system, StepContext* context);
void ActorCause_InitLoadActorCausesList(StepContext* context);

bool BGSSaveLoadGlobalData_InitGlobalData(uint32_t id, StepContext* context)
{
    switch (id) {
    case 100:
        ProcessLists_InitLoadGame(DAT_1458cee98, context);
        return true;
    case 103:
        ActorCause_InitLoadActorCausesList(context);
        return true;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 116: case 117:
    case 1000:
        break;
    case 1001: SkipStep(context, 1); break;
    case 1003: SkipStep(context, 3); break;
    case 1004: SkipStep(context, 4); break;
    case 1005: SkipStep(context, 5); break;
    case 1006: SkipStep(context, 6); break;
    case 1007: SkipStep(context, 7); break;
    default:
        SaveGameWarning(DAT_142d37498, id);
        break;
    }
    return false;
}
}   // namespace f4m_140ce52a0

// @f4 0x140ce53d0
// BGSSaveLoadGlobalData::FinishLoadGlobalDataRange   bgssaveloadglobaldata.cpp:422
namespace f4m_140ce53e0 {
// Runs one step per system id in [first, last) with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning(const char* format, ...);

extern void* tes_f;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d374c8[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void BGSSaveLoadGlobalData_FinishLoadGlobalDataRange(uint32_t first, uint32_t last)
{
    StepContext context;
    BGSLoadGameBuffer_ctor(&context);
    for (uint32_t id = first; id < last; ++id) {
        switch (id) {
        case 2:
            TES_FinishLoadGame(tes_f, &context);
            break;
        case 101:
            CombatManager_FinishLoadGame(DAT_1459d9dc8, &context);
            break;
        case 102:
            UISaveLoadStaticData_FinishLoadGame(&context);
            break;
        case 4:
            BGSCreatedObjectManager_PerformQueuedDeletes(DAT_1458d0788);
            break;
        case 6:
            Sky_FinishLoadGame(Sky_GetInstance(), &context);
            break;
        case 116:
            AnimationObjects_FinishLoadGame(DAT_1459d75c0);
            break;
        case 109:
            PlayerControls_FinishLoadGame(DAT_1459da218, &context);
            break;
        case 113:
            MenuTopicManager_FinishLoadGame(DAT_1458ceb30, &context);
            break;
        case 1000:
            ProcessLists_FinishLoadTempEffects(DAT_1458cee98, &context);
            break;
        case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
        case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
        case 114: case 115: case 117:
            break;
        case 1001: SkipStep(&context, 1); break;
        case 1002: SkipStep(&context, 2); break;
        case 1003: SkipStep(&context, 3); break;
        case 1004: SkipStep(&context, 4); break;
        case 1005: SkipStep(&context, 5); break;
        case 1006: SkipStep(&context, 6); break;
        case 1007: SkipStep(&context, 7); break;
        default:
            SaveGameWarning(DAT_142d374c8, id);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&context);
}
}   // namespace f4m_140ce53e0

// @f4 0x140ce55f0
// BGSSaveLoadGlobalData::FinishLoadGlobalData   bgssaveloadglobaldata.cpp:433
namespace f4m_140ce5600 {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning(const char* format, ...);

extern void* tes_f;
extern void* DAT_1459d9dc8;
extern void* DAT_1458d0788;
extern void* DAT_1459d75c0;
extern void* DAT_1459da218;
extern void* DAT_1458ceb30;
extern void* DAT_1458cee98;
extern "C" const char DAT_142d374c8[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

bool BGSSaveLoadGlobalData_FinishLoadGlobalData(uint32_t id, StepContext* context)
{
    switch (id) {
    case 2:
        TES_FinishLoadGame(tes_f, context);
        return true;
    case 101:
        CombatManager_FinishLoadGame(DAT_1459d9dc8, context);
        return true;
    case 102:
        UISaveLoadStaticData_FinishLoadGame(context);
        return true;
    case 4:
        BGSCreatedObjectManager_PerformQueuedDeletes(DAT_1458d0788);
        return true;
    case 6:
        Sky_FinishLoadGame(Sky_GetInstance(), context);
        return true;
    case 116:
        AnimationObjects_FinishLoadGame(DAT_1459d75c0);
        return true;
    case 109:
        PlayerControls_FinishLoadGame(DAT_1459da218, context);
        return true;
    case 113:
        MenuTopicManager_FinishLoadGame(DAT_1458ceb30, context);
        return true;
    case 1000:
        ProcessLists_FinishLoadTempEffects(DAT_1458cee98, context);
        return true;
    case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
    case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
    case 114: case 115: case 117:
        break;
    case 1001: SkipStep(context, 1); break;
    case 1002: SkipStep(context, 2); break;
    case 1003: SkipStep(context, 3); break;
    case 1004: SkipStep(context, 4); break;
    case 1005: SkipStep(context, 5); break;
    case 1006: SkipStep(context, 6); break;
    case 1007: SkipStep(context, 7); break;
    default:
        SaveGameWarning(DAT_142d374c8, id);
        break;
    }
    return false;
}
}   // namespace f4m_140ce5600

// @f4 0x140ce5800
// BGSSaveLoadGlobalData::RevertGlobalData   bgssaveloadglobaldata.cpp:483
namespace f4m_140ce5810 {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData(uint32_t index, void* self, uint8_t flag);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalData_2(uint8_t flag)
{
    uint8_t buf[0x30];
    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0; i < 0xc; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData(i, buf, flag);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x64; i < 0x76; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData(i, buf, flag);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x3e8; i < 0x3f0; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData(i, buf, flag);
    }
    BGSLoadGameBuffer_dtor(buf);
}
}   // namespace f4m_140ce5810

// @f4 0x140ce58c0
// BGSSaveLoadGlobalData::RevertGlobalDataRange   bgssaveloadglobaldata.cpp:491
namespace f4m_140ce58d0 {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData(uint32_t index, void* self, uint8_t flag);
extern "C" void BGSLoadGameBuffer_dtor(void* self);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalDataRange(uint32_t start, uint32_t end, uint8_t flag)
{
    uint8_t buf[0x30];
    BGSLoadGameBuffer_ctor(buf);
    if (start < end) {
        do {
            BGSSaveLoadGlobalData_RevertGlobalData(start, buf, flag);
            ++start;
        } while (start < end);
    }
    BGSLoadGameBuffer_dtor(buf);
}
}   // namespace f4m_140ce58d0

// @f4 0x140ce5930
// BGSSaveLoadGlobalData::RevertGlobalData   bgssaveloadglobaldata.cpp:501
namespace f4m_140ce5940 {
struct RevertContext;
struct GlobalDataManager;
extern void SaveGameWarning(const char* message, ...);
extern GlobalDataManager* tes_f;
extern void TES_Revert(GlobalDataManager*, RevertContext*);
extern void BGSSaveLoadGlobalData_RevertGlobals();
extern GlobalDataManager* DAT_1458cee98;
extern void ProcessLists_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1459d9dc8;
extern void CombatManager_Revert(GlobalDataManager*, RevertContext*);
extern void UISaveLoadStaticData_Revert(RevertContext*);
extern GlobalDataManager* DAT_1458d0780;
extern void BSInputEnableManager_Revert(GlobalDataManager*);
extern void BGSSaveLoadGlobalData_RevertEffects();
extern void MiscStatManager_Revert();
extern GlobalDataManager* Sky_GetInstance();
extern void Sky_Revert(GlobalDataManager*, RevertContext*);
extern void ActorCause_RevertActorCausesList(RevertContext*);
extern void TESAudio_Revert(RevertContext*);
extern void BGSLocation_RevertStaticData(RevertContext*);
extern void TESQuest_RevertStaticData(RevertContext*);
extern GlobalDataManager* DAT_145a59110;
extern void AttractionObjectLOSManager_Clear(GlobalDataManager*);
extern GlobalDataManager* DAT_1458d0778;
extern void BGSStoryTeller_Revert(GlobalDataManager*, RevertContext*);
extern void TESForm_RevertUnloadedFormData(RevertContext*);
extern GlobalDataManager* DAT_1459d75c0;
extern void AnimationObjects_ReleaseAnimationObjects(GlobalDataManager*);
extern GlobalDataManager* pDetectionManager;
extern void DetectionManager_Clear(GlobalDataManager*);
extern GlobalDataManager* DAT_1459da218;
extern void PlayerControls_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458ceb30;
extern void MenuTopicManager_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonImplicit_QInstance();
extern void BGSStoryEventManager_Revert(GlobalDataManager*, RevertContext*);
extern void IngredientItem_RevertSharedData(RevertContext*);
extern GlobalDataManager* DAT_145a057e0;
extern void BGSSceneFillerSingleton_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458ceb20;
extern void BGSRangeFormationsSingleton_Revert(GlobalDataManager*, RevertContext*);
extern void RadioManager_Revert();
extern void ProcessLists_RevertTempEffects(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* DAT_1458d3308;
extern void GameVM_Revert(GlobalDataManager*);
extern GlobalDataManager* DAT_1458e2a30;
extern void VATS_SetMagicTimeSlowdown(GlobalDataManager*, float, float);
extern GlobalDataManager* DAT_1459d7608;
extern void BGSSynchronizedAnimationManager_Revert(GlobalDataManager*);
extern GlobalDataManager* appMain;
extern void Main_Revert(GlobalDataManager*, RevertContext*);
extern void TESTopicInfo_RevertStaticData(RevertContext*);
extern GlobalDataManager* DAT_145a6ad70;
extern void Explosion_Manager_Revert(GlobalDataManager*);

bool BGSSaveLoadGlobalData_RevertGlobalData(unsigned dataType, RevertContext* context, bool revertPlayer) {
    switch (dataType) {
    case 2:
        TES_Revert(tes_f, context);
        return true;
    case 3:
        if (!revertPlayer) return false;
        BGSSaveLoadGlobalData_RevertGlobals();
        return true;
    case 100:
        ProcessLists_Revert(DAT_1458cee98, context);
        return true;
    case 101:
        CombatManager_Revert(DAT_1459d9dc8, context);
        return true;
    case 102:
        UISaveLoadStaticData_Revert(context);
        return true;
    case 9:
        BSInputEnableManager_Revert(DAT_1458d0780);
        return true;
    case 5:
        BGSSaveLoadGlobalData_RevertEffects();
        return true;
    case 0:
        MiscStatManager_Revert();
        return true;
    case 6:
        Sky_Revert(Sky_GetInstance(), context);
        return true;
    case 103:
        ActorCause_RevertActorCausesList(context);
        return true;
    case 7:
        TESAudio_Revert(context);
        return true;
    case 105:
        BGSLocation_RevertStaticData(context);
        return true;
    case 106:
        TESQuest_RevertStaticData(context);
        return true;
    case 107:
        AttractionObjectLOSManager_Clear(DAT_145a59110);
        return true;
    case 10:
        BGSStoryTeller_Revert(DAT_1458d0778, context);
        return true;
    case 11:
        TESForm_RevertUnloadedFormData(context);
        return true;
    case 116:
        AnimationObjects_ReleaseAnimationObjects(DAT_1459d75c0);
        return true;
    case 104:
        DetectionManager_Clear(pDetectionManager);
        return true;
    case 109:
        PlayerControls_Revert(DAT_1459da218, context);
        return true;
    case 113:
        MenuTopicManager_Revert(DAT_1458ceb30, context);
        return true;
    case 110:
        BGSStoryEventManager_Revert(BSTSingletonImplicit_QInstance(), context);
        return true;
    case 111:
        IngredientItem_RevertSharedData(context);
        return true;
    case 114:
        BGSSceneFillerSingleton_Revert(DAT_145a057e0, context);
        return true;
    case 115:
        BGSRangeFormationsSingleton_Revert(DAT_1458ceb20, context);
        return true;
    case 117:
        RadioManager_Revert();
        return true;
    case 1000:
        ProcessLists_RevertTempEffects(DAT_1458cee98, context);
        return true;
    case 1001:
        GameVM_Revert(DAT_1458d3308);
        return true;
    case 1003:
        VATS_SetMagicTimeSlowdown(DAT_1458e2a30, 0.0f, 1.0f);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_Revert(DAT_1459d7608);
        return true;
    case 1005:
        Main_Revert(appMain, context);
        return true;
    case 1006:
        TESTopicInfo_RevertStaticData(context);
        return true;
    case 1007:
        Explosion_Manager_Revert(DAT_145a6ad70);
        return true;
    case 1:
    case 4:
    case 8:
    case 108:
    case 112:
    case 1002:
        return false;
    default:
        SaveGameWarning("Unknown global data type %u in RevertGlobalData()", dataType);
        return false;
    }
}
}   // namespace f4m_140ce5940

// @f4 0x140ce5d40
// BGSSaveLoadGlobalData::SaveLocationData   bgssaveloadglobaldata.cpp:564
namespace f4m_140ce5d50 {
class TESForm;
class TESWorldSpace;

class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char *Buffer;
    unsigned iBufferSize, iBufferPosition;
    template <class T>
    void Save(const T *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(T)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
            return;
        }
        T value = *source;
        unsigned end = iBufferPosition + sizeof(T);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
    void Save(const NiPoint3 *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(NiPoint3)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(NiPoint3), flags);
            return;
        }
        float x = source->x;
        float y = source->y;
        float z = source->z;
        unsigned end = iBufferPosition + sizeof(NiPoint3);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        NiPoint3 *pDest = reinterpret_cast<NiPoint3 *>(Buffer + iBufferPosition);
        pDest->x = x;
        pDest->y = y;
        pDest->z = z;
        iBufferPosition = end;
    }
};

class TES {
public:
    char tesState[0x48];
    int iCurrentGridX;
    int iCurrentGridY;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void CheckBorderRegion();
};

struct SaveLoadManager {
    char managerState[0xfa0];
    unsigned uiNextID;
};

extern const TESWorldSpace *TES_GetWorldSpace(const TES *self);
extern const TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self);
extern PlayerCharacter *pPlayer;
extern TES *tes_f;
extern SaveLoadManager *DAT_1458cf080;

class BGSSaveLoadGlobalData {
public:
    static void SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce5d50
void BGSSaveLoadGlobalData::SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer) {
    pPlayer->CheckBorderRegion();
    unsigned int uinextID = DAT_1458cf080->uiNextID;
    apSaveGameBuffer->Save(&uinextID, sizeof(uinextID));
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, reinterpret_cast<const TESForm *>(TES_GetWorldSpace(tes_f)), 0);
    int icurrentGridX = tes_f->iCurrentGridX;
    int icurrentGridY = tes_f->iCurrentGridY;
    apSaveGameBuffer->Save(&icurrentGridX, sizeof(icurrentGridX));
    apSaveGameBuffer->Save(&icurrentGridY, sizeof(icurrentGridY));
    const TESForm *playerLocation = reinterpret_cast<const TESForm *>(TESObjectREFR_GetWorldSpace(pPlayer));
    if (!playerLocation)
        playerLocation = reinterpret_cast<const TESForm *>(pPlayer->pParentCell);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, playerLocation, 0);
    NiPoint3 kPlayerPosition = pPlayer->data.Location;
    apSaveGameBuffer->Save(&kPlayerPosition, sizeof(kPlayerPosition));
}
}   // namespace f4m_140ce5d50

// @f4 0x140ce5ed0
// BGSSaveLoadGlobalData::LoadLocationData   bgssaveloadglobaldata.cpp:600
namespace f4m_140ce5ee0 {
struct Position { float x, y, z; };
class TESForm {
public:
    virtual void Destroy();
    char formHeader[0xc];
    unsigned formId;
    unsigned short changeFlags;
    unsigned char formType;
};
class TESWorldSpace : public TESForm {
public:
    char worldData[0x88 - sizeof(TESForm)];
    unsigned char worldFlags;
};
class TESObjectCELL : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    char referenceData[0x28 - sizeof(TESForm)];
    unsigned handleCount;
    char referenceState[0x8c];
    TESObjectCELL* parentCell;
    Position rotation;
    unsigned transformFlags;
    Position position;
};
struct WorldManager {
    char state[0x48];
    int gridX, gridY;
    char gridState[8];
    void* bufferedCell;
};
struct SaveGameManager { char state[0x360]; unsigned flags; };
struct CellEvent { unsigned playerHandle, cellId, flags; };
struct EventQueue {
    virtual void Destroy();
    virtual void Dispatch(CellEvent* event, unsigned flags);
};
struct LoadBuffer;
struct DataHandler;
struct LocationManager;
extern WorldManager* tes_f;
extern TESObjectREFR* pPlayer;
extern DataHandler* DAT_1458cf080;
extern SaveGameManager* pSaveLoadGame;
extern LocationManager* DAT_1458d0888;
extern bool DAT_143795e18;
extern const char* DAT_143789bb8;
extern unsigned BSUntypedPointerHandle_hNull;

void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer*, void*, unsigned size, unsigned alignment);
void BGSLoadGameBuffer_LoadFormID(LoadBuffer*, unsigned* id);
TESForm* TESForm_GetFormByNumericID(unsigned id);
void TES_SetWorldSpace(WorldManager*, TESWorldSpace*, bool);
void PlayerCharacter_PositionPlayer(TESObjectREFR*, Position*, Position*, TESObjectCELL*, bool);
void PlayerCharacter_PositionPlayerExterior(TESObjectREFR*, Position*, Position*, TESWorldSpace*, bool);
bool TESWorldSpace_GetHasBorderRegion(TESWorldSpace*);
bool TESWorldSpace_IsPointInBorderRegion(TESWorldSpace*, Position*);
bool TESWorldSpace_IsCoordValidForFixedWorld(TESWorldSpace*, Position*);
TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace*, unsigned grid);
void PlayerCharacter_ClearCellsIfTargetNotLoaded(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void TES_UpdateCurrentGridCell(WorldManager*, Position*, unsigned, unsigned);
TESObjectCELL* TESDataHandler_GetCellFromCellCoord(DataHandler*, int x, int y, TESWorldSpace*, bool create);
void* TESObjectCELL_Get3D(TESObjectCELL*);
void TESObjectCELL_RemoveReference(TESObjectCELL*, TESObjectREFR*);
void TES_LeaveInterior(WorldManager*, Position*);
EventQueue* BSTSingletonImplicit_QInstance_2();
void BSPointerHandleManagerInterface_CreateHandle(unsigned* handle, TESObjectREFR*);
void TES_ClearAllCells(WorldManager*, bool enable, bool force);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace*, int x, int y);
TESObjectCELL* TESDataHandler_NewCell(DataHandler*, int x, int y, unsigned flags, TESWorldSpace*);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL*, Position*, Position*, bool);
void DeferredDeleter_DeleteAll();
void NiObjectGarbage_ClearAll(unsigned);
void BGSDynamicPersistenceManager_RunQueuedTasks(LocationManager*);

static inline TESForm* ReadForm(LoadBuffer* buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &id);
    return TESForm_GetFormByNumericID(id);
}

static inline short GridCoordinate(float component) {
    float whole = static_cast<float>(static_cast<int>(component));
    if (!(component - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<short>(static_cast<int>(whole) >> 12);
}

void BGSSaveLoadGlobalData_LoadLocationData(LoadBuffer* buffer)
{
    unsigned version;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &version, 4, 4);
    TESWorldSpace* savedWorld = dynamic_cast<TESWorldSpace*>(ReadForm(buffer));
    int gridX, gridY;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &gridX, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &gridY, 4, 4);
    TESForm* location = ReadForm(buffer);
    Position position;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &position, sizeof(position), 4);
    if (location && location->formType == 0x3f) {
        if (savedWorld) TES_SetWorldSpace(tes_f, savedWorld, true);
        TESObjectCELL* cell = static_cast<TESObjectCELL*>(location);
        if (pPlayer->parentCell != cell)
            PlayerCharacter_PositionPlayer(pPlayer, &position, &pPlayer->rotation, cell, false);
        tes_f->gridX = gridX;
        tes_f->gridY = gridY;
    } else {
        if (location && location->formType == 0x4a) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(location);
            if (savedWorld) {
                TES_SetWorldSpace(tes_f, savedWorld, true);
                tes_f->bufferedCell = 0;
                if (savedWorld->worldFlags & 0x40) {
                    tes_f->gridX = 0x7fffffff;
                    tes_f->gridY = 0x7fffffff;
                }
            }
            if (!TESWorldSpace_GetHasBorderRegion(world) || !DAT_143795e18 ||
                (TESWorldSpace_IsPointInBorderRegion(world, &position) && TESWorldSpace_IsCoordValidForFixedWorld(world, &position))) {
                PlayerCharacter_ClearCellsIfTargetNotLoaded(pPlayer, TESWorldSpace_GetCellFromKey(world,
                    (static_cast<unsigned>(gridX) << 16) | static_cast<unsigned short>(gridY)), world);
                TES_SetWorldSpace(tes_f, world, true);
                Position origin = { float(static_cast<short>(gridX) * 4096),
                    float(static_cast<short>(gridY) * 4096), 0.0f };
                TES_UpdateCurrentGridCell(tes_f, &origin, 0, 0);
                short x = GridCoordinate(position.x);
                short y = GridCoordinate(position.y);
                TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, x, y, world, false);
                if (!cell || !TESObjectCELL_Get3D(cell)) {
                    if (pPlayer->parentCell) TESObjectCELL_RemoveReference(pPlayer->parentCell, pPlayer);
                    TES_LeaveInterior(tes_f, &origin);
                    cell = TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, x, y, world, true);
                }
                if (cell) {
                    EventQueue* queue = BSTSingletonImplicit_QInstance_2();
                    unsigned cellId = cell->formId;
                    unsigned handle;
                    if (pPlayer && !(pPlayer->handleCount & 0x3ff))
                        handle = BSUntypedPointerHandle_hNull;
                    else {
                        unsigned playerHandle;
                        BSPointerHandleManagerInterface_CreateHandle(&playerHandle, pPlayer);
                        handle = playerHandle;
                    }
                    CellEvent event = { handle, cellId, 0 };
                    queue->Dispatch(&event, 0);
                    pSaveLoadGame->flags |= 0x20;
                    PlayerCharacter_PositionPlayer(pPlayer, &position, &pPlayer->rotation, cell, false);
                    pSaveLoadGame->flags &= ~0x20;
                    goto finished;
                }
            }
        }
        pSaveLoadGame->flags |= 0x40;
        if (pPlayer->parentCell) TESObjectCELL_RemoveReference(pPlayer->parentCell, pPlayer);
        TES_ClearAllCells(tes_f, false, false);
        TESObjectREFR* marker = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(strtol(DAT_143789bb8, 0, 16)));
        if (marker) {
            Position start = { marker->position.x, marker->position.y, marker->position.z };
            Position rotation = { marker->rotation.x, marker->rotation.y, marker->rotation.z };
            TESObjectCELL* cell = marker->parentCell;
            TESWorldSpace* world = TESObjectREFR_GetWorldSpace(marker);
            if (world) {
                PlayerCharacter_PositionPlayerExterior(pPlayer, &start, &rotation, world, true);
                goto finished;
            }
            if (cell) {
                PlayerCharacter_PositionPlayer(pPlayer, &start, &rotation, cell, true);
                goto finished;
            }
        }
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(0x3c));
        if (world) {
            TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, 0);
            if (!cell) cell = TESWorldSpace_LoadCell(world, 0, 0);
            if (!cell) cell = TESDataHandler_NewCell(DAT_1458cf080, 0, 0, 0, world);
            if (cell) {
                Position rotation;
                TESObjectCELL_GetCOCPlacementInfo(cell, &position, &rotation, true);
                PlayerCharacter_PositionPlayer(pPlayer, &position, &rotation, cell, false);
            }
        }
    }
finished:
    TES_ClearAllCells(tes_f, true, false);
    DeferredDeleter_DeleteAll();
    NiObjectGarbage_ClearAll(0);
    BGSDynamicPersistenceManager_RunQueuedTasks(DAT_1458d0888);
}
}   // namespace f4m_140ce5ee0

// @f4 0x140ce6470
// BGSSaveLoadGlobalData::SaveGlobals   bgssaveloadglobaldata.cpp:816
namespace f4m_140ce6480 {
// Reads a value from the object (BGSSaveGameBuffer_StartVariableSizedValue), asks the manager in DAT_1458cf080 for entry 0xb about the object
// (the answer comes back in a small request struct), then passes both on to BGSSaveGameBuffer_SaveVariableSizedValue. Real names unknown.

struct Object140ce6480;
struct Manager140ce6480;

struct Request140ce6480
{
    Object140ce6480* object;   // 00
    uint32_t result;           // 08
};

extern Manager140ce6480* DAT_1458cf080;

uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Object140ce6480* object);
void TESDataHandler_ForEachFormOfType(Manager140ce6480* manager, uint32_t kind, Request140ce6480* request);
void BGSSaveGameBuffer_SaveVariableSizedValue(Object140ce6480* object, uint32_t result, uint32_t value);

void BGSSaveLoadGlobalData_SaveGlobals(Object140ce6480* object)
{
    uint32_t value = BGSSaveGameBuffer_StartVariableSizedValue(object);
    uint32_t result;
    {
        Request140ce6480 request;
        request.object = object;
        request.result = 0;
        TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0xb, &request);
        result = request.result;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(object, result, value);
}
}   // namespace f4m_140ce6480

// @f4 0x140ce67f0
// BGSSaveLoadGlobalData::RevertGlobals   bgssaveloadglobaldata.cpp:913
namespace f4m_140ce6800 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESForm;
class TESGlobal;

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap::AddForm)
class BGSConstructFormsInAllFilesMap
{
public:
    void AddForm(TESForm* apForm, unsigned int auiFile) throw();
};

// src: reasoned (the save/load manager: the forms-in-all-files map at 0x1a8)
class BGSSaveLoadGame
{
public:
    char cData[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsInAllFilesMap;   // 0x1a8
};

// src: reasoned (the data handler: the globals at 0x170)
class TESDataHandler
{
public:
    char cData[0x170];
    BSTArray<TESGlobal*> kGlobals;   // 0x170
};

extern BGSSaveLoadGame* pSaveLoadGame;   // the save/load manager
extern TESDataHandler* DAT_1458cf080;    // the data handler

class BGSSaveLoadGlobalData
{
protected:
    static void RevertGlobals();
};

// Re-registers every global with the forms-in-all-files map.
// src: PC_PDB_2019 0x140ce6800
void BGSSaveLoadGlobalData::RevertGlobals()
{
    ScopedMemoryContext kContext(0x58);
    BGSConstructFormsInAllFilesMap* pMap = &pSaveLoadGame->kConstructFormsInAllFilesMap;
    if (pMap)
    {
        const BSTArray<TESGlobal*>& rGlobals = DAT_1458cf080->kGlobals;
        for (BSTArray<TESGlobal*>::const_iterator it = rGlobals.begin(), itEnd = rGlobals.end(); it != itEnd; ++it)
        {
            TESGlobal* pGlobal = *it;
            if (pGlobal)
                pMap->AddForm(reinterpret_cast<TESForm*>(pGlobal), 0);
        }
    }
}
}   // namespace f4m_140ce6800

// @f4 0x140ce68c0
// BGSSaveLoadGlobalData::SaveEffects   bgssaveloadglobaldata.cpp:928
namespace f4m_140ce68d0 {
class BGSSaveGameBuffer;
class TESForm;
extern unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *self);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};

class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
  virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
  virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
  virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0();
  virtual void va8(); virtual void vb0(); virtual void vb8(); virtual void vc0(); virtual void vc8();
  virtual void vd0(); virtual void vd8(); virtual void ve0(); virtual void ve8(); virtual void vf0();
  virtual void vf8(); virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
  virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138(); virtual void v140();
  virtual void v148(); virtual void v150();
  virtual ImageSpaceModifierInstanceForm *IsForm();
  char pad08[0x10 - 0x08];
  float fStrength;   // +0x10
  char pad14[0x20 - 0x14];
  float fAge;        // +0x20
  unsigned uiFlags;  // +0x24
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
  TESForm *pImod;    // +0x28
};

class ImageSpaceManager {
public:
  char pad[0xa0];
  BSSimpleList<ImageSpaceModifierInstance *> kActiveEffects;  // +0xa0
};
extern ImageSpaceManager *tes_f;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;

class BGSSaveLoadGlobalData {
protected:
  static void SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce68d0
void BGSSaveLoadGlobalData::SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer)
{
  unsigned count = 0;
  unsigned start = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
  for (BSSimpleList<ImageSpaceModifierInstance *> *node = &tes_f->kActiveEffects; node; node = node->m_pkNext) {
    ImageSpaceModifierInstance *instance = node->m_item;
    if (instance && !(instance->uiFlags & 1)) {
      ImageSpaceModifierInstanceForm *form = instance->IsForm();
      if (form) {
        float fstrength = form->fStrength;
        apSaveGameBuffer->Save(&fstrength, sizeof(fstrength));
        float fimodAge = form->fAge;
        apSaveGameBuffer->Save(&fimodAge, sizeof(fimodAge));
        unsigned uiflags = form->uiFlags;
        apSaveGameBuffer->Save(&uiflags, sizeof(uiflags));
        BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, form->pImod, 0);
        ++count;
      }
    }
  }
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count, start);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeAge, 4);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4);
}
}   // namespace f4m_140ce68d0

// @f4 0x140ce6a80
// BGSSaveLoadGlobalData::LoadEffects   bgssaveloadglobaldata.cpp:969
namespace f4m_140ce6a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    float m20; // +0x20
    int m24; // +0x24
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfb18[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeDuration[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeAge[];
void* TESForm_GetFormByNumericID(int);
Object* ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(Object*);
void* ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(Object*);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

void BGSSaveLoadGlobalData_LoadEffects(void* apArg1)
{
    int result = BGSLoadGameBuffer_LoadVariableSizedValue(apArg1);
    {
        int tmp;
        int tmp2;
        int tmp3;
        int tmp4;
        if (result != 0)
        {
            unsigned __int64 cur = (unsigned int)result;
            do
            {
                tmp = 0;
                BGSLoadGameBuffer_LoadDataEndian(apArg1, &tmp, 4, 4);
                tmp2 = 0;
                BGSLoadGameBuffer_LoadDataEndian(apArg1, &tmp2, 4, 4);
                tmp3 = 0;
                BGSLoadGameBuffer_LoadDataEndian(apArg1, &tmp3, 4, 4);
                tmp4 = 0;
                BGSLoadGameBuffer_LoadFormID(apArg1, &tmp4);
                void* result6 = TESForm_GetFormByNumericID(tmp4);
                void* result7 = RTDynamicCast(result6, 0, DAT_1436cb140, DAT_1436cfb18, 0);
                if (result7 != 0)
                {
                    Object* result8 = (Object*)(ImageSpaceModifierInstanceForm_Trigger(result7, (*(float*)&tmp), 0));
                    if (result8 != 0)
                    {
                        result8->m20 = (*(float*)&tmp2);
                        result8->m24 = tmp3;
                        if ((tmp3 & 2) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(result8);
                        }
                        if ((tmp3 & 4) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(result8);
                        }
                    }
                }
                cur = cur - 1;
            } while ((cur) != 0);
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apArg1, ImageSpaceModifierInstanceForm_fCrossFadeAge, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg1, ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4, 4);
}
}   // namespace f4m_140ce6a90

// @f4 0x140ce6d60
// <lambda_1f14cd2c15eca0b5ad85562a306eee1f>::operator()   bgsbasealias.h:166
namespace f4m_140ce6d70 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_1f14cd2c_op_call: notify the optional object, then report success.
int lambda_1f14cd2c_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ce6d70

// @f4 0x140ce6d90
// <lambda_1f14cd2c15eca0b5ad85562a306eee1f>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140ce6da0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_1f14cd2c(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ce6da0

// @f4 0x140ce6dd0
// <lambda_0c791da354397d31ef093896614ac06c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce6de0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0c791da3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce6de0

// @f4 0x140ce6e50
// <lambda_44d266a9bfd950e17e4657674a7effcd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce6e60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_44d266a9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce6e60

// @f4 0x140ce6ed0
// <lambda_a500873d8f0575c6cb1c4faaa6da76bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce6ee0 {
struct Manager140ce6ee0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140ce6ee0* DAT_1458cd0a0;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140ce6ee0 {
    uint32_t id;

    bool lambda_a500873d_op_call(void* const* object);
};

bool Visitor140ce6ee0::lambda_a500873d_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140ce6ee0

// @f4 0x140ce6f60
// <lambda_e59b3065e45d331bec0ebc337f6bb87f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce6f70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e59b3065_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce6f70

// @f4 0x140ce6f80
// <lambda_e59b3065e45d331bec0ebc337f6bb87f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce6f90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e59b3065(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce6f90

// @f4 0x140ce6fd0
// <lambda_d992606e961549799833bc40e6d28f75>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce6fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d992606e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce6fe0

// @f4 0x140ce7020
// <lambda_d992606e961549799833bc40e6d28f75>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce7030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d992606e(ManagedObject* const& object)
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
}   // namespace f4m_140ce7030

// @f4 0x140ce70c0
// <lambda_da37b124e7e1b538101bf207d0e30704>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce70d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_da37b124_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ce70d0

// @f4 0x140ce7110
// <lambda_da37b124e7e1b538101bf207d0e30704>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce7120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_da37b124(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ce7120

// @f4 0x140ce7170
// BSCRC32::CRC<TESGlobal *>   bscrc32.h:107
namespace f4m_140ce7180 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140ce7180

// @f4 0x140ce7190
// BSCRC32::CRC<TESGlobal *>   bscrc32.h:96
namespace f4m_140ce71a0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140ce71a0

// @f4 0x140ce71b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:606
namespace f4m_140ce71c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140ce71c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ce71c0

// @f4 0x140ce7280
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddToGlobalsMapFunctor>   tesdatahandler.h:384
namespace f4m_140ce7290 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int AddToGlobalsMapFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && AddToGlobalsMapFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140ce7290

// @f4 0x140ce72f0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::RevertGlobalsFunctor>   tesdatahandler.h:384
namespace f4m_140ce7300 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// The forms built in every file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInAllFilesMap {
public:
    // BGSConstructFormsInAllFilesMap::AddForm  // src: modding community (Buffout 4 PDB)
    void BGSConstructFormsInAllFilesMap_AddForm(TESForm* form, uint32_t fileIndex);
};

namespace {
// Adds each global to the map of forms built in every file.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct RevertGlobalsFunctor {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        map->BGSConstructFormsInAllFilesMap_AddForm(form, 0);
        return BSContainer::kContinue;
    }

    BGSConstructFormsInAllFilesMap* map;
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::RevertGlobalsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_3(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_3<RevertGlobalsFunctor>(ENUM_FORM_ID type, RevertGlobalsFunctor& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140ce7300

// @f4 0x140ce7360
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::SaveGlobalsFunctor>   tesdatahandler.h:384
namespace f4m_140ce7370 {
class TESFile;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
struct TESFileContainer {
    TESFile** files;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class TESObjectList;
class DynamicMemoryManagementPol;
template <class Char, int N, class Policy>
class BSStringT
{
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESGlobal : public TESForm
{
public:
    // Names inferred from the editor ID and float value record chunks.
    BSStringT<char, -1, DynamicMemoryManagementPol> formEditorID;
    float fValue;
    bool IsConstant() const { return (iFormFlags & 0x40) != 0; } // name inferred
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm*, unsigned);
    // Inline writers (names and the multi-value path inferred; the multi-value path folds away here).
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);

    void SaveData(const float* values, unsigned length, unsigned version)
    {
        if (length == 1) {
            float value = *values;
            unsigned end = uiPosition + sizeof(value);
            if (end > uiCapacity)
                ExpandBuffer(end);
            *reinterpret_cast<float*>(pBuffer + uiPosition) = value;
            uiPosition = end;
        } else {
            SaveDataEndian(values, length, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(unsigned);
    // Field names inferred from buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

namespace
{
    struct SaveGlobalsFunctor
    {
        // Names inferred from the form write and saved-record count.
        BGSSaveGameBuffer* pBuffer;
        unsigned uiCount;

        void operator()(TESForm* form)
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && !global->IsConstant()) {
                pBuffer->SaveFormID(global, 0);
                float value = global->fValue;
                pBuffer->SaveData(&value, 1, 0);
                ++uiCount;
            }
        }
    };
}

enum ENUM_FORM_ID : int;
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140ce7370
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, SaveGlobalsFunctor&);
}   // namespace f4m_140ce7370

// @f4 0x140ce7420
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:962
namespace f4m_140ce7430 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140ce7430

// @f4 0x140ce74c0
// BGSLoadGameBuffer::LoadFormID<TESImageSpaceModifier>   bgsloadgamebuffer.h:123
namespace f4m_140ce74d0 {
// src: RTTI
class TESImageSpaceModifier : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESImageSpaceModifier; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESImageSpaceModifier** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140ce74d0

// @f4 0x140ce7520
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:438
namespace f4m_140ce7530 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ce7530

// @f4 0x140ce7690
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1058
namespace f4m_140ce76a0 {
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
}   // namespace f4m_140ce76a0

// @f4 0x140ce7720
// BSTDefaultScrapScatterTable<TESGlobal *,bool>::BSTDefaultScrapScatterTable<TESGlobal *,bool>   bstscraphashmap.h:61
namespace f4m_140ce7730 {
extern const char DAT_143789a30[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_143789a30;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ce7730

// @f4 0x140ce7780
// BSTHashMapBase<BSTHashMapTraits<TESGlobal *,bool,BSTDefaultScrapScatterTable<TESGlobal *,bool> > >::BSTHashMapBase<BSTHashMapTraits<TESGlobal *,bool,BSTDefaultScrapScatterTable<TESGlobal *,bool> > >   bsthashmap.h:151
namespace f4m_140ce7790 {
struct MemoryManager;

// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_143789a30;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_143789a30;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ce7790

// @f4 0x140ce77e0
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1004
namespace f4m_140ce77f0 {
extern const char DAT_143789a30[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_143789a30;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ce77f0

// @f4 0x140ce78b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,bool,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,bool,BSTScatterTableDefaultKVStor   bstscraphashmap.h:32
namespace f4m_140ce78c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ce78c0

// @f4 0x140ce78f0
// BSTScrapHashMap<TESGlobal *,bool>::BSTScrapHashMap<TESGlobal *,bool>   bstscraphashmap.h:81
namespace f4m_140ce7900 {
struct MemoryManager;

// The two handles the object takes from the database.
struct DatabaseHandles_140ce7900
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140ce7900
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140ce7900 handles; // 0x20
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_143789a30;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140ce7900* BSTScrapHashMap_ctor(InitObject_140ce7900* self)
{
    self->vtable = &DAT_143789a30;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140ce7900 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ce7900

// @f4 0x140ce79e0
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1024
namespace f4m_140ce79f0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140ce79f0

// @f4 0x140ce7b40
// `anonymous namespace'::AddToGlobalsMapFunctor::operator()   bgssaveloadglobaldata.cpp:831
namespace f4m_140ce7b50 {
// src: reasoned name; a stored pointer and its collision chain.
struct PointerTableEntry {
    void* value;
    PointerTableEntry* next;
};

// src: reasoned name; storage used by the insertion and growth operations.
struct PointerTable {
    uint64_t hashPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t generation;
    void* sentinel;
    void* entries;
};

// src: reasoned name; the table follows the owning object's header.
struct PointerTableOwner {
    uint64_t header;
    PointerTable table;
};

// src: reasoned name; indirect access to the table owner.
struct PointerTableHandle {
    PointerTableOwner* owner;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* value, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt(PointerTable* table, void* entries, uint32_t hash,
                         PointerTableEntry* value, bool* insert, bool* position);
extern void BSTScatterTableBase_Rehash(PointerTable* table);

// src: reasoned name; inserts a non-null pointer, growing the table as needed.
uint32_t AddToGlobalsMapFunctor_op_call(PointerTableHandle* handle, void* value)
{
    PointerTableEntry entry;
    entry.value = value;
    if (value) {
        PointerTable* table = &handle->owner->table;
        bool insert = true;
        uint32_t hashValue;
        bool position;
        BSCRC32_GenerateCRC(&hashValue, value, 0);
        uint32_t hash = hashValue;
        while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, &entry, &insert, &position)) {
            BSTScatterTableBase_Rehash(table);
        }
    }
    return true;
}
}   // namespace f4m_140ce7b50

// @f4 0x140ce7c10
// `anonymous namespace'::RevertGlobalsFunctor::operator()   bgssaveloadglobaldata.cpp:898
namespace f4m_140ce7c20 {
void BGSConstructFormsInAllFilesMap_AddForm(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RevertGlobalsFunctor_op_call(char* arg0, void* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    BGSConstructFormsInAllFilesMap_AddForm(value1, arg1, 0);
    return 1;
}
}   // namespace f4m_140ce7c20

// @f4 0x140ce7c30
// `anonymous namespace'::SaveGlobalsFunctor::operator()   bgssaveloadglobaldata.cpp:796
namespace f4m_140ce7c40 {
struct Object
{
    uint8_t pad0[0x10]; // +0x0
    uint32_t flags; // +0x10
    uint8_t pad14[0x1c]; // +0x14
    float fvalue; // +0x30
};

struct Buffer
{
    uint8_t pad0[8]; // +0x0
    void* data; // +0x8
    uint32_t capacity; // +0x10
    uint32_t pos; // +0x14
};

struct Functor
{
    Buffer* buffer; // +0x0
    uint32_t count; // +0x8
};

struct FloatHolder
{
    volatile float value; // +0x0
};

void BGSSaveGameBuffer_SaveFormID(Buffer*, void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

int SaveGlobalsFunctor_op_call(Functor* self, Object* apForm)
{
    unsigned int rawflags = apForm->flags;
    unsigned int shifted = rawflags >> (unsigned char)6;
    unsigned char bit = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (bit == 0)
    {
        BGSSaveGameBuffer_SaveFormID(self->buffer, apForm, 0);
        float fvalue = apForm->fvalue;
        FloatHolder holder;
        holder.value = fvalue;
        Buffer* buffer = self->buffer;
        uint32_t newpos = buffer->pos + 4;
        if (newpos > buffer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(buffer, (int)newpos);
        uint32_t pos = buffer->pos;
        *(float*)((uint8_t*)pos + (uintptr_t)buffer->data) = fvalue;
        buffer->pos = newpos;
        ++self->count;
    }
    return 1;
}
}   // namespace f4m_140ce7c40

// @f4 0x140ce7cb0
// BSTScatterTableEntry<TESGlobal *,bool,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ce7cc0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ce7cc0

// @f4 0x140ce7e90
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:236
namespace f4m_140ce7ea0 {
// BSTScatterTableEntry<TESGlobal*, bool>: one slot of the hash table.
struct TESGlobalBoolEntry {
    void* key;
    bool value;
    TESGlobalBoolEntry* next;
};

// BSTScatterTableKernel for keys TESGlobal* and values bool: the counts of a hash table.
struct TESGlobalBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESGlobalBoolEntry* GetNewEntry(TESGlobalBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESGlobalBoolEntry* TESGlobalBoolEntryKernel::GetNewEntry(TESGlobalBoolEntry* entries)
{
    TESGlobalBoolEntry* entry = nullptr;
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
}   // namespace f4m_140ce7ea0

// @f4 0x140ce7f30
// BSTScatterTableDefaultHashPolicy<TESGlobal *>::Hash   bstscattertable.h:1634
namespace f4m_140ce7f40 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140ce7f40

// @f4 0x140ce7fa0
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:148
namespace f4m_140ce7fb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140ce7fb0

// @f4 0x140ce7fb0
// ImageSpaceModifierInstance::QAge   imagespacemodifierinstance.h:72
namespace f4m_140ce7fc0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    float unk20;
};

float ImageSpaceModifierInstance_QAge(C* self)
{
    return self->unk20;
}
}   // namespace f4m_140ce7fc0

// @f4 0x140ce7fc0
// ImageSpaceModifierInstance::QFlags   imagespacemodifierinstance.h:101
namespace f4m_140ce7fd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int ImageSpaceModifierInstance_QFlags(const UnknownRecord* record)
{
    return record->unk24;
}
}   // namespace f4m_140ce7fd0

// @f4 0x140ce7fd0
// BSTScatterTableDefaultKVStorage<TESGlobal *,bool>::QKey   bstscattertable.h:1615
namespace f4m_140ce7fe0 {
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140ce7fe0

// @f4 0x140ce7fe0
// BSTScatterTableEntry<TESGlobal *,bool,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140ce7ff0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140ce7ff0

// @f4 0x140ce7ff0
// ImageSpaceModifierInstance::QPermanent   imagespacemodifierinstance.h:95
namespace f4m_140ce8000 {
struct Record_140ce8000
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool ImageSpaceModifierInstance_QPermanent(const Record_140ce8000* record)
{
    return record->flag;
}
}   // namespace f4m_140ce8000

// @f4 0x140ce8000
// ImageSpaceModifierInstance::QStrength   imagespacemodifierinstance.h:66
namespace f4m_140ce8010 {
struct Self140ce8010 {
    void* f000; void* f008;
    float value;
};

// src: reasoned - field accessor at offset 0x10
float ImageSpaceModifierInstance_QStrength(Self140ce8010* self)
{
    return self->value;
}
}   // namespace f4m_140ce8010

// @f4 0x140ce8010
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:163
namespace f4m_140ce8020 {
extern char DAT_143789a30;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143789a30;
}
}   // namespace f4m_140ce8020

// @f4 0x140ce8020
// BSTScatterTableDefaultKVStorage<TESGlobal *,bool>::QValue   bstscattertable.h:1616
namespace f4m_140ce8030 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140ce8030

// @f4 0x140ce8030
// BSTScatterTableEntry<TESGlobal *,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140ce8040 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140ce8040

// @f4 0x140ce8040
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:916
namespace f4m_140ce8050 {
// Element of the hashed array (0x18 bytes).
struct Node140ce8050 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140ce8050 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140ce8050* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls140ce8050*, Node140ce8050*, int, Node140ce8050*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140ce8050::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node140ce8050* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140ce8050* data = (Node140ce8050*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140ce8050), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140ce8050* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140ce8050* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140ce8050

// @f4 0x140ce8110
// BSTHashMapBase<BSTHashMapTraits<TESGlobal *,bool,BSTDefaultScrapScatterTable<TESGlobal *,bool> > >::Remove   bsthashmap.h:238
namespace f4m_140ce8120 {
struct UnkTable_140ce8120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140ce8120
{
    uint64_t unk00;
    UnkTable_140ce8120 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140ce8120* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140ce8120* owner, uint64_t* key)
{
    UnkTable_140ce8120* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140ce8120

// @f4 0x140ce8160
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:691
namespace f4m_140ce8170 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140ce8170

// @f4 0x140ce8180
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1159
namespace f4m_140ce8190 {
struct HashMap_140ce8190
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140ce8190* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140ce8190* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ce8190

// @f4 0x140ce81f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal    bstscattertable.h:370
namespace f4m_140ce8200 {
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
}   // namespace f4m_140ce8200

// @f4 0x140ce8340
// BSTScatterTableBase<BSTScatterTableTraits<TESGlobal *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESGlobal *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESGlobal *,   bstscattertable.h:1077
namespace f4m_140ce8350 {
struct HashMap_140ce8350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140ce8350* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140ce8350* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140ce8350* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140ce8350

// @f4 0x142a9c550
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9c560 {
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
}   // namespace f4m_142a9c560

// @f4 0x142a9c580
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9c590 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9c590

// @f4 0x142a9c590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c5a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c5a0

// @f4 0x142a9c5a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9c5b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9c5b0

// @f4 0x142a9c5b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9c5c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9c5c0

// @f4 0x142a9c5c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9c5d0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9c5d0

// @f4 0x142a9c5d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9c5e0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9c5e0

// @f4 0x142a9c5e0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9c5f0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a9c5f0

// @f4 0x142a9c600
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9c610 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a9c610

// @f4 0x142a9c620
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c630 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a9c630

// @f4 0x142a9c640
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c650 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a9c650

// @f4 0x142a9c660
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c670 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a9c670

// @f4 0x142a9c680
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c690 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a9c690

// @f4 0x142a9c6a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c6b0 {
struct FixedString
{
    const char* text;
};

extern FixedString BGSTypedItem_TypeName_5;
extern void destroy_TypeName_5();
FixedString* BSFixedString_ctor(FixedString* destination);
int atexit_f(void (*cleanup)());

void init_TypeName_5()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a9c6b0

// @f4 0x142a9c6c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c6d0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a9c6d0

// @f4 0x142a9c6e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c6f0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a9c6f0

// @f4 0x142a9c700
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c710 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a9c710

// @f4 0x142a9c720
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c730 {
void BSFixedString_ctor(void* dst);
void atexit_f(void* target);

extern unsigned char BGSTypedItem_TypeName_9;
extern unsigned char destroy_TypeName_9;

void init_TypeName_9() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_9);
    atexit_f(&destroy_TypeName_9);
}
}   // namespace f4m_142a9c730

// @f4 0x142a9c740
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c750 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a9c750

// @f4 0x142a9c760
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9c770 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a9c770

// @f4 0x142a9c780
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9c790 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9c790

// @f4 0x142a9c7a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9c7b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9c7b0

// @f4 0x142a9c7c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9c7d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9c7d0

// @f4 0x142a9c7d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9c7e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9c7e0

// @f4 0x142a9c7f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9c800 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9c800

// @f4 0x142a9c810
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9c820 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9c820

// @f4 0x142a9c830
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9c840 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9c840

// @f4 0x142a9c850
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142a9c860 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142a9c860

// @f4 0x142a9c880
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142a9c890 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142a9c890

// @f4 0x142a9c8b0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142a9c8c0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142a9c8c0

// @f4 0x142a9c8e0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142a9c8f0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142a9c8f0

// @f4 0x142a9c910
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142a9c920 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142a9c920

// @f4 0x142a9c940
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9c950 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73424;
extern float DAT_145a73428;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73424 = fBS2HkScaleSC_f;
	DAT_145a73428 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9c950

// @f4 0x142a9c970
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9c980 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73414;
extern float DAT_145a73418;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73414 = fHk2BSScaleSC;
	DAT_145a73418 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9c980

// @f4 0x142bd7fd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7fe0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd7fe0

// @f4 0x142bd8030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8040

// @f4 0x142bd8040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd8050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8050

// @f4 0x142bd8050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8060

// @f4 0x142bd8060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd8070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd8070

// @f4 0x142bd8070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd8080

// @f4 0x142bd8080
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bd8090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bd8090

// @f4 0x142bd8090
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142bd80a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bd80a0

// @f4 0x142bd80a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd80b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bd80b0

// @f4 0x142bd80b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd80c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bd80c0

// @f4 0x142bd80c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bd80d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bd80d0

// @f4 0x142bd80d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd80e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bd80e0

// @f4 0x142bd80e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd80f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bd80f0

// @f4 0x142bd80f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd8100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bd8100

// @f4 0x142bd8100
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd8110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bd8110

// @f4 0x142bd8110
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd8120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bd8120

// @f4 0x142bd8120
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd8130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bd8130

// @f4 0x142bd8130
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bd8140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bd8140

// @f4 0x142bd8140
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bd8150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bd8150

// @f4 0x142bd8150
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bd8160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bd8160

// @f4 0x142bd8160
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bd8170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bd8170

// @f4 0x142bd8170
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bd8180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bd8180

// @f4 0x142bd8180
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bd8190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bd8190

// @f4 0x142bd8190
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bd81a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bd81a0
