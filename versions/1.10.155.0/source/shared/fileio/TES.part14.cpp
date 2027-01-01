#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1400fb010
// TES::InitModelsToLoad   tes.cpp:7465
namespace f4m_1400fb020 {
class TESObjectCELL;
class TESWorldSpace;
struct GridCell;

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    bool GetAttached(unsigned int auiX, unsigned int auiY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abLoad);
};

extern TESDataHandler* DAT_1458cf080;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_ATTACHED,
    MODEL_COUNT_GRID
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);

    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x88];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 0x1400fb020
void TES::InitModelsToLoad(MODEL_COUNT_TYPE aeType)
{
    short sGridSize = static_cast<short>(uGridsToLoad.uValue.u);
    short sStartX = static_cast<short>(iCurrentGridX) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    short sStartY = static_cast<short>(iCurrentGridY) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    for (short sX = 0; sX < sGridSize; ++sX)
    {
        for (short sY = 0; sY < sGridSize; ++sY)
        {
            switch (aeType)
            {
            case MODEL_COUNT_ATTACHED:
                if (pGridCellA->GetAttached(sX, sY))
                    continue;
                break;
            case MODEL_COUNT_GRID:
                if (pGridCellA->Get(sX, sY))
                    continue;
                break;
            }
            if (pWorldSpace && !pWorldSpace->LoadCell(sStartX + sX, sStartY + sY))
                DAT_1458cf080->GetCellFromCellCoord(sStartX + sX, sStartY + sY, pWorldSpace, true);
        }
    }
}
}   // namespace f4m_1400fb020

// @f4 0x1400fb170
// TES::ShowLoadingMenu   tes.cpp:7518
namespace f4m_1400fb180 {
extern __declspec(thread) unsigned int etMemContextS;

struct BGSLocation;
struct BSFixedString { char data[16]; };
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_UPDATE = 0, UI_MESSAGE_TYPE_SHOW = 1 };
struct LoadingEvent { unsigned char flag; };

extern bool TES_bLoadingMenuOpen;                       // TES::bLoadingMenuOpen
extern bool TES_bLoadingMenuDisabled;                       // TES::bLoadingMenuDisabled
extern bool BGSTerrainManager_bLoadScreen;                       // BGSTerrainManager::bLoadScreen
extern bool DAT_1465422a1;                       // ImmediateTextureLoads
extern void* DAT_1458d0898;                      // UI instance
extern void* DAT_1458d0ac8;                      // UIMessageQueue instance
extern void* DAT_1458d0ae0;                      // SubtitleManager instance
extern void* ImageSpaceManager_pInstance;                      // ImageSpaceManager instance

extern "C" void Sky_StopPlayingAllWeatherSounds(void* apSky);
extern "C" void Rumble_PauseRumble();
extern "C" void SubtitleManager_KillSubtitles(void* apManager);
extern "C" void UI_CloseAllMenus(void* apUI);
extern "C" void SendUIMessage_ShowFaderMenu(bool aFade, bool aImmediate, float aTime, bool aSkip, float aDelay, void* apDone, bool aHold, unsigned int aFlags);
extern "C" BSFixedString const& InterfaceStrings_QLoadingMenu();
extern "C" void UIMessageQueue_AddMessage(void* apQueue, BSFixedString const& arText, UI_MESSAGE_TYPE aType);
extern "C" void UI_ProcessMessages(void* apUI);
extern "C" void JobListManager_SetLoading(bool aLoading);
extern "C" void ImageSpaceManager_SetUnderwaterBaseData(void* apManager, void* apData);
extern "C" void AppResourceCaching_Pause();
extern "C" void* LoadingStatusChanged_QEventSource();
extern "C" void BSTEventSource_Notify(void* apSource, LoadingEvent const& arEvent);
extern "C" BSFixedString const& InterfaceStrings_QLoadingMenuNewLocation();
extern "C" void SendLoadingMenuMessage(UI_MESSAGE_TYPE aType, BSFixedString const& arText, BGSLocation* apLocation, bool aInterior);

class TES {
    unsigned char before[0x98];
public:
    void* pSky;                                  // 0x98
private:
    unsigned char between[0x25];
public:
    bool bRunningCellTests;                      // 0xc5
    bool bRunningCellTests2;                     // 0xc6
private:
    unsigned char after[0x139];
public:
    // src: PC_PDB_2019 0x1400fb180
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView);
};

extern TES* tes_f;                       // tes

struct TagScope {
    unsigned int saved;
    TagScope() : saved(etMemContextS) { etMemContextS = 0x42; }
    ~TagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1400fb180
void TES::ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView)
{
    if (!TES_bLoadingMenuOpen) {
        if (!TES_bLoadingMenuDisabled) {
            TES* tes = tes_f;
            if (!tes || (!tes->bRunningCellTests && !tes->bRunningCellTests2)) {
                BGSTerrainManager_bLoadScreen = true;
                if (tes && tes->pSky)
                    Sky_StopPlayingAllWeatherSounds(tes->pSky);
                Rumble_PauseRumble();
                SubtitleManager_KillSubtitles(DAT_1458d0ae0);
                {
                    TagScope scope;
                    UI_CloseAllMenus(DAT_1458d0898);
                    SendUIMessage_ShowFaderMenu(false, true, 0.0f, true, 0.0f, nullptr, true, 0);
                    void* queue = DAT_1458d0ac8;
                    BSFixedString const& loadingText = InterfaceStrings_QLoadingMenu();
                    UIMessageQueue_AddMessage(queue, loadingText, UI_MESSAGE_TYPE_SHOW);
                }
                UI_ProcessMessages(DAT_1458d0898);
                JobListManager_SetLoading(true);
                TES_bLoadingMenuOpen = true;
                DAT_1465422a1 = true;
                ImageSpaceManager_SetUnderwaterBaseData(ImageSpaceManager_pInstance, nullptr);
                AppResourceCaching_Pause();
            }
        } else {
            int savedTag = etMemContextS;
            etMemContextS = 0x42;
            UI_CloseAllMenus(DAT_1458d0898);
            etMemContextS = savedTag;
        }
    }

    LoadingEvent event;
    event.flag = true;
    BSTEventSource_Notify(LoadingStatusChanged_QEventSource(), event);
    if (!aSimpleView) {
        BSFixedString const& text = InterfaceStrings_QLoadingMenuNewLocation();
        SendLoadingMenuMessage(UI_MESSAGE_TYPE_UPDATE, text, apLoadLocation, aLoadingToInterior);
    }
}
}   // namespace f4m_1400fb180

// @f4 0x1400fb760
// TES::CullMarkers   tes.cpp:1110
namespace f4m_1400fb770 {
class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESObjectCELL {
public:
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* unk28;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t unk44;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* DAT_1458cf080;
extern unsigned int DAT_1436d9b50;
extern class TES* tes_f;
extern TESObjectCELL* pBoundMarker;
extern void TESObjectCELL_ForEachReference(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
extern void SetCullCellMarkers(TESObjectCELL* pCell, bool abDohide);
}

class TES {
public:
    void CullMarkers(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    void* pLODLandRoot;                      // 0x28
    void* pObjLODWaterRoot;                  // 0x30
    void* pObjLight;                         // 0x38
    void* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    void* pTACRegionFilter;                  // 0x90
    void* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb770
void TES::CullMarkers(bool abDohide)
{
    if (!DAT_1458cf080)
        return;

    for (unsigned int i = 0; i < DAT_1436d9b50; ++i) {
        for (unsigned int j = 0; j < DAT_1436d9b50; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->unk44 == 8)
                SetCullCellMarkers(pCell, abDohide);
        }
    }

    if (tes_f->pInteriorCell)
        SetCullCellMarkers(tes_f->pInteriorCell, abDohide);

    if (tes_f->pWorldSpace) {
        TESObjectCELL* pSkyCell = tes_f->pWorldSpace->GetSkyCell();
        if (pSkyCell)
            SetCullCellMarkers(pSkyCell, abDohide);
    }

    NiUpdateData updateData;
    updateData.fTime = 0.0f;
    updateData.unk08 = 0;
    updateData.unk0c = 0;
    updateData.unk10 = 0;
    updateData.unk14 = 0;
    updateData.uiFlags = 0;
    pObjRoot->Update(updateData);
}
}   // namespace f4m_1400fb770

// @f4 0x1400fb870
// TES::CullMultibounds   tes.cpp:1149
namespace f4m_1400fb880 {
// src: PC_PDB_2019 0x1400fb880

class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESObjectCELL {
public:
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* unk28;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t unk44;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t unk10;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* DAT_1458cf080;
extern unsigned int DAT_1436d9b50;
extern class TES* tes_f;
extern TESObjectCELL* pBoundMarker;
extern void TESObjectCELL_ForEachReference(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
}

class TES {
public:
    void CullMultibounds(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    void* pLODLandRoot;                      // 0x28
    void* pObjLODWaterRoot;                  // 0x30
    void* pObjLight;                         // 0x38
    void* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    void* pTACRegionFilter;                  // 0x90
    void* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb880
void TES::CullMultibounds(bool abDohide)
{
    if (!DAT_1458cf080)
        return;

    for (unsigned int i = 0; i < DAT_1436d9b50; ++i) {
        for (unsigned int j = 0; j < DAT_1436d9b50; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->unk44 == 8) {
                SetCullMarkersMultiBoundFunctor kFunctor;
                kFunctor.pCell = pBoundMarker;
                kFunctor.abDohide = abDohide;
                TESObjectCELL_ForEachReference(pCell, &kFunctor);
            }
        }
    }

    if (tes_f->pInteriorCell) {
        SetCullMarkersMultiBoundFunctor kFunctor;
        kFunctor.pCell = pBoundMarker;
        kFunctor.abDohide = abDohide;
        TESObjectCELL_ForEachReference(tes_f->pInteriorCell, &kFunctor);
    }

    if (tes_f->pWorldSpace) {
        TESObjectCELL* pSkyCell = tes_f->pWorldSpace->GetSkyCell();
        if (pSkyCell) {
            SetCullMarkersMultiBoundFunctor kFunctor;
            kFunctor.pCell = pBoundMarker;
            kFunctor.abDohide = abDohide;
            TESObjectCELL_ForEachReference(pSkyCell, &kFunctor);
        }
    }

    NiUpdateData updateData;
    updateData.fTime = 0.0f;
    updateData.unk08 = 0;
    updateData.unk0c = 0;
    updateData.unk10 = 0;
    updateData.unk14 = 0;
    updateData.uiFlags = 0;
    pObjRoot->Update(updateData);
}
}   // namespace f4m_1400fb880

// @f4 0x1400fb9c0
// TES::SortExteriorBuffer   tes.cpp:4382
namespace f4m_1400fb9d0 {
// src: PC_PDB_2019 0x1400fb9d0
// TES::SortExteriorBuffer: compacts the exterior cell buffer around the queued grid centre.

class TESObjectCELL {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
};
extern "C" void TESObjectCELL_GetDataXandY(TESObjectCELL* apCell, int& aiX, int& aiY);

extern "C" int DAT_1436d4888;
extern "C" int DAT_1436d9b50;

class TES {
    unsigned char pad0[0x48];
public:
    int iCurrentGridX;          // 0x48
    int iCurrentGridY;          // 0x4c
    int iCurrentQueuedX;        // 0x50
    int iCurrentQueuedY;        // 0x54
    unsigned char pad58[0x68 - 0x58];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void SortExteriorBuffer();  // src: PC_PDB_2019 0x1400fb9d0
};

void TES::SortExteriorBuffer()
{
    if (iCurrentGridX == iCurrentQueuedX && iCurrentGridY == iCurrentQueuedY)
        return;

    unsigned int dest = 0;
    unsigned int i = (unsigned int)DAT_1436d9b50;
    int half = (int)(i >> 1);
    i = i * i;
    if (i >= (unsigned int)(DAT_1436d4888 - 1))
        return;

    for (; i < (unsigned int)(DAT_1436d4888 - 1); ++i) {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (!cell)
            break;
        int cellX, cellY;
        TESObjectCELL_GetDataXandY(cell, cellX, cellY);
        int dx = iCurrentQueuedX - cellX;
        int dy = iCurrentQueuedY - cellY;
        if (dx >= -half && dx <= half && dy >= -half && dy <= half && dest != 0) {
            memmove(&pExteriorBuffer[dest + 1], &pExteriorBuffer[dest], (i - dest) * sizeof(TESObjectCELL*));
            i = dest + 1;
            pExteriorBuffer[dest] = cell;
            dest = 0;
        } else {
            dest = i;
        }
    }
}
}   // namespace f4m_1400fb9d0

// @f4 0x1400fbaf0
// TES::MoveToEndOfExteriorBuffer   tes.cpp:4431
namespace f4m_1400fbb00 {
extern int32_t DAT_1436d4888;

class TESObjectCELL
{
public:
    uint8_t unk00[0x44];
    uint8_t cCellState; // 0x44
};

class TES
{
public:
    uint8_t unk00[0x68];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void MoveToEndOfExteriorBuffer(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x1400fbb00
void TES::MoveToEndOfExteriorBuffer(TESObjectCELL* apCell)
{
    if (!apCell)
    {
        return;
    }

    int32_t limit = DAT_1436d4888 - 1;
    for (int32_t i = 0; i < limit; ++i)
    {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (apCell == cell)
        {
            while (i < limit)
            {
                TESObjectCELL* next = pExteriorBuffer[i + 1];
                if (!next || next->cCellState != 8)
                {
                    break;
                }
                pExteriorBuffer[i] = next;
                ++i;
            }
            pExteriorBuffer[i] = apCell;
            return;
        }
        if (!cell)
        {
            return;
        }
    }
}
}   // namespace f4m_1400fbb00

// @f4 0x1400fbb90
// TES::RemoveCellFromExteriorBuffer   tes.cpp:4513
namespace f4m_1400fbba0 {
struct ObjectOwner {
    char pad_00[0x18];
    void* handler;
    char pad_20[0x48];
    void** slots;
};

extern uint32_t DAT_1436d4888;
extern void* DAT_1458cf080;
extern BSTArrayHeapAllocator DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;

void GridCellArray_ClearItemForCell(void* handler);
void TESDataHandler_UnloadCell(void* registry, void* item);

void TES_RemoveCellFromExteriorBuffer(ObjectOwner* owner, void* item, bool notify)
{
    bool removed = false;
    uint32_t index = 0;
    for (uint32_t count = DAT_1436d4888; index < count; ++index) {
        if (item == owner->slots[index]) {
            GridCellArray_ClearItemForCell(owner->handler);
            if (notify) {
                TESDataHandler_UnloadCell(DAT_1458cf080, item);
            }
            owner->slots[index] = 0;
            removed = true;
            while (index < DAT_1436d4888 - 1) {
                owner->slots[index] = owner->slots[index + 1];
                ++index;
            }
            owner->slots[DAT_1436d4888 - 1] = 0;
            break;
        }
    }

    uint32_t found = 0xFFFFFFFF;
    if (DAT_1458d0918.size != 0) {
        void** slot = static_cast<void**>(DAT_1458d0908.data);
        for (uint32_t i = 0; i < DAT_1458d0918.size && found == 0xFFFFFFFF; ++i, ++slot) {
            if (*slot == item) {
                found = i;
            }
        }
        if (found != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = DAT_1458d0918.size - found - 1;
            if (tail < count) {
                count = tail;
            }
            DAT_1458d0918.MoveItems(DAT_1458d0908.data, found, DAT_1458d0918.size - count, count, sizeof(void*));
            --DAT_1458d0918.size;
            if (!removed && notify) {
                TESDataHandler_UnloadCell(DAT_1458cf080, item);
            }
        }
    }
}
}   // namespace f4m_1400fbba0

// @f4 0x1400fbcf0
// TES::RemoveCellFromInteriorBuffer   tes.cpp:4557
namespace f4m_1400fbd00 {
class TESObjectCELL {
public:
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint32_t bit4 : 1;

    bool IsInterior() const {
        return bit4 != 0;
    }
};

struct InteriorCellArray {
    TESObjectCELL** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

extern InteriorCellArray DAT_1458d08f0;
extern void* DAT_1458cf080;
extern uint32_t DAT_1436d4870;

extern "C" void TESDataHandler_UnloadCell(void* mgr, TESObjectCELL* cell);

class TES {
public:
    uint8_t unk00[0x60];
    TESObjectCELL** exteriorCells;

    void RemoveCellFromInteriorBuffer(TESObjectCELL* pCell);
};

void TES::RemoveCellFromInteriorBuffer(TESObjectCELL* pCell) {
    if (pCell && pCell->IsInterior()) {
        uint32_t count = DAT_1458d08f0.base.size;
        int idx = -1;
        for (uint32_t i = 0; i < count && idx == -1; ++i) {
            if (DAT_1458d08f0.data[i] == pCell) {
                idx = static_cast<int>(i);
            }
        }
        if (idx != -1) {
            uint32_t c = 1;
            uint32_t rem = count - static_cast<uint32_t>(idx) - 1;
            if (rem < c) {
                c = rem;
            }
            DAT_1458d08f0.base.MoveItems(DAT_1458d08f0.data, static_cast<uint32_t>(idx), count - c, c, sizeof(TESObjectCELL*));
            --DAT_1458d08f0.base.size;
            TESDataHandler_UnloadCell(DAT_1458cf080, pCell);
        }
        return;
    }

    uint32_t extCount = DAT_1436d4870;
    uint32_t i = 0;
    for (; i < extCount; ++i) {
        if (pCell == exteriorCells[i]) {
            TESDataHandler_UnloadCell(DAT_1458cf080, pCell);
            exteriorCells[i] = nullptr;
            extCount = DAT_1436d4870;
            break;
        }
    }

    for (; i < extCount - 1; ++i) {
        exteriorCells[i] = exteriorCells[i + 1];
        extCount = DAT_1436d4870;
    }
    exteriorCells[extCount - 1] = nullptr;
}
}   // namespace f4m_1400fbd00

// @f4 0x1400fbe60
// TES::Pick   tes.cpp:7844
namespace f4m_1400fbe70 {
class Entry;
class Arg;

class Holder
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    void* source018;
    uint8_t unknown020[0x38];
    Entry* entry058;
};

extern uint32_t DAT_1436d9b50;

Entry* TESObjectCELL_Pick(Entry* entry, Arg* context);
Holder* GridCellArray_Get(void* source, uint32_t value, uint32_t value2);

Entry* TES_Pick(Holder* holder, Arg* context)
{
    Entry* entry = holder->entry058;
    if (!entry)
    {
        uint32_t value = DAT_1436d9b50 >> 1;
        Holder* found = GridCellArray_Get(holder->source018, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return TESObjectCELL_Pick(entry, context);
}
}   // namespace f4m_1400fbe70

// @f4 0x1400fbeb0
// TES::Pick   tes.cpp:7855
namespace f4m_1400fbec0 {
class Entry;
class Arg;

class Holder
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    void* source018;
    uint8_t unknown020[0x38];
    Entry* entry058;
};

extern uint32_t DAT_1436d9b50;

Entry* TESObjectCELL_Pick(Entry* entry, Arg* context);
Holder* GridCellArray_Get(void* source, uint32_t value, uint32_t value2);

Entry* TES_Pick_2(Holder* holder, Arg* context)
{
    Entry* entry = holder->entry058;
    if (!entry)
    {
        uint32_t value = DAT_1436d9b50 >> 1;
        Holder* found = GridCellArray_Get(holder->source018, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return TESObjectCELL_Pick(entry, context);
}
}   // namespace f4m_1400fbec0

// @f4 0x1400fbf00
// TES::GetMapNameForLocation   tes.cpp:7876
namespace f4m_1400fbf10 {
struct TESWorldSpace;

struct NiPoint3_1400fbf10
{
    float x;
    float y;
    float z;
};

extern uint32_t DAT_1458d0698;
extern char DAT_142c4bb83[];
extern uint8_t DAT_1458d0690[];
extern uintptr_t QEmptyString_2_destroy_empty;
void BGSLocalizedString_ctor(void*, void*);
extern "C" int atexit(void (*)(void));
const void* TESWorldSpace_GetMapNameForLocation(const TESWorldSpace*, const NiPoint3_1400fbf10&);

class TES_1400fbf10
{
public:
    const void* TES_GetMapNameForLocation(const NiPoint3_1400fbf10& arWorldLoc, TESWorldSpace* apWorldSpace) const;
    uint8_t pad0[0xd8];
    TESWorldSpace* pWorldSpace;
};

const void* TES_1400fbf10::TES_GetMapNameForLocation(const NiPoint3_1400fbf10& arWorldLoc, TESWorldSpace* apWorldSpace) const
{
    TESWorldSpace* space = apWorldSpace ? apWorldSpace : pWorldSpace;
    if (space != nullptr)
        return TESWorldSpace_GetMapNameForLocation(space, arWorldLoc);
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        BGSLocalizedString_ctor(DAT_1458d0690, DAT_142c4bb83);
        atexit((void (*)())&QEmptyString_2_destroy_empty);
    }
    return (const void*)DAT_1458d0690;
}
}   // namespace f4m_1400fbf10

// @f4 0x1400fbf70
// TES::ToggleCollision   tes.cpp:6826
namespace f4m_1400fbf80 {
extern "C" void* tes_f;
extern "C" void* DAT_1458d0a90;
extern "C" uint8_t TES_bCollisionDisable;
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);

extern "C" void TES_ToggleCollision()
{
    uint8_t bl = (TES_bCollisionDisable == 0) ? 1 : 0;
    TES_bCollisionDisable = bl;
    void* rax = tes_f;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x58);
    if (rcx != nullptr) {
        rcx = TESObjectCELL_GetbhkWorld(rcx);
    } else {
        void* p = DAT_1458d0a90;
        rcx = *reinterpret_cast<void**>(p);
    }
    if (rcx != nullptr) {
        uint8_t al = (bl == 0) ? 1 : 0;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x172) = al;
    }
}
}   // namespace f4m_1400fbf80

// @f4 0x1400fbfd0
// TES::SetCollisionState   tes.cpp:6897
namespace f4m_1400fbfe0 {
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void* tes_f;
extern "C" void* DAT_1458d0a90;

extern "C" void TES_SetCollisionState(void* self, uint8_t flag)
{
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tes_f) + 0x58);
    void* world;
    if (cell != nullptr) {
        world = TESObjectCELL_GetbhkWorld(cell);
    } else {
        world = *reinterpret_cast<void**>(DAT_1458d0a90);
    }
    if (world != nullptr) {
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(world) + 0x172) = (flag == 0);
    }
}
}   // namespace f4m_1400fbfe0
