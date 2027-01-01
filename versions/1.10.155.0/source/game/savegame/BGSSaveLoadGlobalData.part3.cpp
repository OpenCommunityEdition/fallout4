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
