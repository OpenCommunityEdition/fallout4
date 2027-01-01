#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include <windows.h>

// @f4 0x1400f70a0
// TES::PurgeBufferedCells   tes.cpp:3263
namespace f4m_1400f70a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTSingletonImplicit_QInstance(void*);
void* lambda_089a2d41_op_call(void*);
void* MemoryLevelManager_FreeReleasedObjects(void*);
void* MemoryLevelManager_BeginMemoryFree(void*, void*, int, unsigned char);
void* MemoryLevelManager_EndMemoryFree(void*, void*);
void MemoryManager_CleanCompactingStore(void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void TES_PurgeBufferedCells(void* apThis)
{
    {
        void* tmp;
        char tmp2;
        tmp = apThis;
        void* result = BSTSingletonImplicit_QInstance(apThis);
        MemoryLevelManager_BeginMemoryFree(result, &tmp2, 0, 1);
        lambda_089a2d41_op_call(&tmp);
        MemoryLevelManager_FreeReleasedObjects(result);
        MemoryLevelManager_EndMemoryFree(result, &tmp2);
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_CleanCompactingStore(DAT_1438cc980, 0);
}
}   // namespace f4m_1400f70a0

// @f4 0x1400f7180
// TES::ClearCellsForWorld   tes.cpp:3565
namespace f4m_1400f7180 {
extern "C" {
extern uint32_t DAT_1436d4888;
void TES_RemoveCellFromExteriorBuffer(void* owner, void* entry, bool remove);
}

// src: reasoned name
void RemoveEntriesMatchingSource(void* owner, const void* source)
{
    uint32_t count = DAT_1436d4888;
    for (uint32_t index = 0; index < count; ++index) {
        void** entries = *reinterpret_cast<void***>(
            static_cast<uint8_t*>(owner) + 0x68);
        uint8_t* entry = static_cast<uint8_t*>(entries[index]);
        if (entry) {
            const void* entrySource = (entry[0x40] & 1)
                ? 0
                : *reinterpret_cast<void* const*>(entry + 0xc8);
            if (entrySource == source) {
                TES_RemoveCellFromExteriorBuffer(owner, entry, true);
                count = DAT_1436d4888;
                --index;
            }
        }
    }
}
}   // namespace f4m_1400f7180

// @f4 0x1400f7200
// TES::IsCoordInLoadedArea   tes.cpp:1612
namespace f4m_1400f7200 {
class TESObjectCELL;

extern unsigned int DAT_1436d9b50;   // uGridsToLoad: the loaded area is this many cells across

// Rounds toward negative infinity.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (!(afValue - fResult >= 0.0f))
        fResult -= 1.0f;
    return fResult;
}

// src: PC_PDB_2019 (TES, reduced)
class TES
{
public:
    bool IsCoordInLoadedArea(const NiPoint3& aCoord);

    void* pSinks[2];                // 00 BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;            // 10
    void* pGridCellA;               // 18
    void* pObjRoot;                 // 20
    void* pLODLandRoot;             // 28
    void* pObjLODWaterRoot;         // 30
    void* pObjLight;                // 38
    void* pObjFog;                  // 40
    int iCurrentGridX;              // 48
    int iCurrentGridY;              // 4c
    int iCurrentQueuedX;            // 50
    int iCurrentQueuedY;            // 54
    TESObjectCELL* pInteriorCell;   // 58
};

// src: PC_PDB_2019 0x1400f7200 (Shared/FileIO/TES.cpp): an interior counts as loaded everywhere; outside, the coordinate's
// cell (4096 units a side) must lie in the uGridsToLoad square around the current grid centre.
bool TES::IsCoordInLoadedArea(const NiPoint3& aCoord)
{
    if (pInteriorCell)
        return true;

    int iCellX = (int)FloorFloat(aCoord.x) >> 12;
    int iCellY = (int)FloorFloat(aCoord.y) >> 12;
    int iMinX = iCurrentGridX - (int)(DAT_1436d9b50 >> 1);
    int iMinY = iCurrentGridY - (int)(DAT_1436d9b50 >> 1);
    if (iCellX >= iMinX && iCellX < (int)(DAT_1436d9b50 + iMinX) && iCellY >= iMinY && iCellY < (int)(DAT_1436d9b50 + iMinY))
        return true;
    return false;
}
}   // namespace f4m_1400f7200

// @f4 0x1400f72b0
// TES::IsCellInLoadedArea   tes.cpp:1636
namespace f4m_1400f72b0 {
// src: PC_PDB_2019 0x1400f72b0

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

struct TESObjectCELL
{
	uint8_t pad00[0x40];
	uint8_t flags;				// 0x40
	uint8_t pad41[0xC8 - 0x41];
	uintptr_t unkC8;			// 0xC8
	void GetDataXandY(int& outX, int& outY) const;
};

struct TES
{
	uint8_t pad00[0x48];
	int iCenterX;				// 0x48
	int iCenterY;				// 0x4C
	int iCenterX2;				// 0x50
	int iCenterY2;				// 0x54
	TESObjectCELL* unk58;	// 0x58
	uint8_t pad60[0xD8 - 0x60];
	uintptr_t unkD8;			// 0xD8
	bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
};

bool TES::IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued)
{
	if (!apCell)
		return false;
	if (this->unk58)
		return apCell == this->unk58 ? true : false;
	TESObjectCELL* cellLand;
	if (apCell->flags & 1)
		cellLand = 0;
	else
		cellLand = (TESObjectCELL*)apCell->unkC8;
	if (this->unkD8 != (uintptr_t)cellLand)
		return false;
	int icellx;
	int icelly;
	apCell->GetDataXandY(icellx, icelly);
	int minx;
	int miny;
	minx = this->iCenterX - (int)(uGridsToLoad.uValue.u >> 1);
	miny = this->iCenterY - (int)(uGridsToLoad.uValue.u >> 1);
	if (icellx >= minx && icellx < minx + (int)uGridsToLoad.uValue.u && icelly >= miny && icelly < miny + (int)uGridsToLoad.uValue.u)
		return true;
	if (abIncludeQueued)
	{
		int minx2 = this->iCenterX2 - (int)(uGridsToLoad.uValue.u >> 1);
		int miny2 = this->iCenterY2 - (int)(uGridsToLoad.uValue.u >> 1);
		if (icellx >= minx2 && icellx < minx2 + (int)uGridsToLoad.uValue.u && icelly >= miny2 && icelly < miny2 + (int)uGridsToLoad.uValue.u)
			return true;
	}
	return false;
}
}   // namespace f4m_1400f72b0

// @f4 0x1400f73a0
// TES::IsCellLoaded   tes.cpp:1681
namespace f4m_1400f73a0 {
struct Item_1400f73a0
{
    uint8_t pad00[0x44];
    uint8_t type;               // 0x44
};

struct Checker_1400f73a0
{
    bool TES_IsCellLoaded(Item_1400f73a0* item, bool flag);
};
bool Checker_1400f73a0::TES_IsCellLoaded(Item_1400f73a0* item, bool flag)
{
    bool result = false;
    if (item)
    {
        int type = item->type;
        switch (type)
        {
        case 3:
        case 4:
        case 5:
            result = !flag;
            break;
        case 6:
        case 7:
        case 8:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400f73a0

// @f4 0x1400f73d0
// TES::MoveInteriorCellToBufferPosition   tes.cpp:4134
namespace f4m_1400f73d0 {
extern uint32_t DAT_1436d4870;

struct SlotTable_1400f73d0
{
    uint8_t unk00[0x60];  
    void** slots;         
};

void TES_MoveInteriorCellToBufferPosition(SlotTable_1400f73d0* table, void* value, uint32_t index)
{
    uint32_t count = DAT_1436d4870;
    if (index >= count)
        return;

    if (table->slots[index] == value)
        return;

    for (uint32_t i = 0; i < count; ++i) {
        if (table->slots[i] == value) {
            if (i != index) {
                table->slots[i] = table->slots[index];
                table->slots[index] = value;
            }
            break;
        }
    }
}
}   // namespace f4m_1400f73d0

// @f4 0x1400f7450
// TES::GetLoadedAreaRect   tes.cpp:1365
namespace f4m_1400f7450 {
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

namespace BSResource {
namespace Archive2 {
struct StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES
    : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
    , public BSTEventSink<PositionPlayerEvent>
{
public:
    void GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
};

// src: PC_PDB_2019 0x1400f7450
void TES::GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside)
{
    int iHalfGrid = uGridsToLoad.uValue.u >> 1;
    int iMinX = iCurrentGridX - iHalfGrid;
    int iMinY = iCurrentGridY - iHalfGrid;
    int iMaxX = iCurrentGridX + iHalfGrid;
    int iMaxY = iCurrentGridY + iHalfGrid;
    int iOffset = (int)afOffsetInside;

    aOutRect.left = (iMinX << 12) + iOffset;
    aOutRect.bottom = (iMinY << 12) + iOffset;
    aOutRect.right = ((iMaxX + 1) << 12) - iOffset;
    aOutRect.top = ((iMaxY + 1) << 12) - iOffset;
}
}   // namespace f4m_1400f7450

// @f4 0x1400f74c0
// TES::LineIntersectsLoadedCells   tes.cpp:1390
namespace f4m_1400f74c0 {
struct Vec2_1400f74c0 { float x; float y; };
struct Rect_1400f74c0 { int a; int b; int c; int d; };
struct Flag_1400f74c0 { char pad[0x58]; void* active; };
struct Obj_1400f74c0 { char pad0[0x48]; int cellX; int cellY; char pad1[0x88]; void* extra; };

extern Flag_1400f74c0* tes_f;
extern int DAT_1436d9b50;
extern void* DAT_1458cf080;

bool TES_LineVsRect(Rect_1400f74c0* r, void* a, void* b, Vec2_1400f74c0* pos);
void* TESDataHandler_GetCellFromWorldCoord(void* world, float x, float y, void* extra, uint8_t flag);

void* TES_LineIntersectsLoadedCells(Obj_1400f74c0* self, void* a, void* b, Vec2_1400f74c0* pos, float margin)
{
    if (tes_f->active)
        return 0;
    int m = (int)margin;
    int half = (unsigned)DAT_1436d9b50 >> 1;
    Rect_1400f74c0 r;
    r.a = ((self->cellX - half) << 12) + m;
    r.d = ((self->cellY - half) << 12) + m;
    r.c = ((half + 1 + self->cellX) << 12) - m;
    r.b = ((half + 1 + self->cellY) << 12) - m;
    void* result = 0;
    if (TES_LineVsRect(&r, a, b, pos))
        result = TESDataHandler_GetCellFromWorldCoord(DAT_1458cf080, pos->x, pos->y, self->extra, 0);
    return result;
}
}   // namespace f4m_1400f74c0

// @f4 0x1400f7a80
// TES::GetWorldSpace   tes.cpp:7738
namespace f4m_1400f7a80 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* TES_GetWorldSpace(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1400f7a80

// @f4 0x1400f7a90
// TES::SetWorldSpace   tes.cpp:7753
namespace f4m_1400f7a90 {
struct TESWorldSpace;
struct TESObjectCELL;
struct NiNode;
struct GridCellArray;
struct Sky;
struct BSPortalGraph;
struct BGSEncounterZone;

struct GridCellArray
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_1436d4858;
extern unsigned int DAT_1436d4870;
extern void* DAT_1458cf080;
extern void* DAT_1458d0a98;

void BSFixedString_ctor(void*);
void BSFixedString_dtor(void* object);
void BSFixedString_op_assign(void*, void*);
void TESWorldSpace_CreatePortalGraph(void*);
void TESWorldSpace_ReleaseLowResMaxHeightData(void*);
void TESWorldSpace_LoadLowResMaxHeightData(void*);
void TES_DetachGridCells(void*);
unsigned int TES_FreeExteriorBuffer(void*, uint8_t, TESWorldSpace*);
char TESObjectCELL_IsRefListLocked(void*);
void TESDataHandler_UnloadCell(void*, void*);
void BSTextureDB_PurgeUnusedTextures(bool);
TESObjectCELL* TESWorldSpace_GetSkyCell(void*);
void TESObjectCELL_Detach(void*, bool, int);
bool TESObjectCELL_LoadAllTempData(void*);
void TESObjectCELL_ChangeWorldSpace(void*, TESWorldSpace*);
void TESObjectCELL_AttachToWorld(void*, NiNode*);
BSPortalGraph* TESWorldSpace_GetPortalGraph(void*);
void TESObjectCELL_SetPortalGraph(void*, BSPortalGraph*);
void TESObjectCELL_AttachToPortalGraph(void*);
void BGSGrassManager_Clear(void*);
void* TESWorldSpace_GetEncounterZone(void*);
void BGSEncounterZone_DetermineLevel(void*);
void GridCellArray_EnableQueuedCellAttachDetach(void*, bool);
void TESObjectLAND_ClearLandShaderBuffers();
void Sky_SetWetnessEnvMap(void*, const BSFixedString&);

struct TES
{
    void* __restrict base0;
    void* base8;
    void* pGridDistantA;
    GridCellArray* __restrict pGridCellA;
    NiNode* pObjRoot;
    void* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** __restrict pInteriorBuffer;
    TESObjectCELL** __restrict pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* __restrict pfnTACCallbackFunc;
    void* __restrict pTACCallbackData;
    void* pTACRegionFilter;
    Sky* pSky;
    void* listActiveImageSpaceModifiers0;
    void* listActiveImageSpaceModifiers1;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    uint8_t bShowLANDborders;
    char bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    char bRunningCellTests2;
    bool bRunningGraphicsTests;
    uint8_t bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;

    void TES_SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars);
};

void TES::TES_SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars)
{
    BSFixedString WetnessEnvMapName;
    BSFixedString_ctor(&WetnessEnvMapName);
    if (apWorldSpace != 0 && this->pWorldSpace != apWorldSpace)
    {
        TESWorldSpace_CreatePortalGraph(apWorldSpace);
        if (this->pWorldSpace)
        {
            TESWorldSpace_ReleaseLowResMaxHeightData(this->pWorldSpace);
        }
        TESWorldSpace_LoadLowResMaxHeightData(apWorldSpace);
        int result = 0;
        if (DAT_1436d4858 != 0)
        {
            if (this->pInteriorCell != 0)
            {
                TES_DetachGridCells(this);
            }
            unsigned int freed = TES_FreeExteriorBuffer(this, true, this->pWorldSpace);
            if (this->pInteriorCell == 0)
            {
                int loaded = 0;
                unsigned int index = 0;
                if (index < DAT_1436d4870)
                {
                    do
                    {
                        TESObjectCELL* cell = *(this->pInteriorBuffer + index);
                        if (0 != cell)
                        {
                            if (this->pInteriorCell == 0 || cell != this->pInteriorCell)
                            {
                                if (!TESObjectCELL_IsRefListLocked(cell))
                                {
                                    TESDataHandler_UnloadCell(DAT_1458cf080, this->pInteriorBuffer[index]);
                                    this->pInteriorBuffer[index] = 0;
                                    loaded = loaded + 1;
                                }
                            }
                        }
                        index = index + 1;
                    } while (index < DAT_1436d4870);
                }
                freed = loaded + freed;
            }
            if (freed != 0 && this->bAllowUnusedPurge)
            {
                BSTextureDB_PurgeUnusedTextures(false);
            }
        }
        TESObjectCELL* oldSkyCell = 0;
        if (this->pWorldSpace != 0)
        {
            oldSkyCell = TESWorldSpace_GetSkyCell((this->pWorldSpace));
        }
        TESObjectCELL* newSkyCell = TESWorldSpace_GetSkyCell(apWorldSpace);
        if (oldSkyCell != newSkyCell)
        {
            if (0 != oldSkyCell)
            {
                TESObjectCELL_Detach(oldSkyCell, true, 0);
                TESDataHandler_UnloadCell(DAT_1458cf080, oldSkyCell);
            }
            if (0 != newSkyCell)
            {
                TESObjectCELL_LoadAllTempData(newSkyCell);
                TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
                auto t3 = this->pObjRoot;
                TESObjectCELL_AttachToWorld(newSkyCell, t3);
            }
        }
        else if (newSkyCell != 0)
        {
            TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
            TESObjectCELL_SetPortalGraph(newSkyCell, (TESWorldSpace_GetPortalGraph(apWorldSpace)));
            TESObjectCELL_AttachToPortalGraph(newSkyCell);
        }
        BGSGrassManager_Clear(DAT_1458d0a98);
        this->pWorldSpace = apWorldSpace;
        BGSEncounterZone* zone;
        zone = (BGSEncounterZone*)TESWorldSpace_GetEncounterZone(apWorldSpace);
        if (0 != zone)
        {
            BGSEncounterZone_DetermineLevel(zone);
        }
        if (DAT_1458cf080 != 0)
        {
            GridCellArray* grid = this->pGridCellA;
            GridCellArray_EnableQueuedCellAttachDetach(grid, false);
            this->pGridCellA->vf1();
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(grid, true);
        }
        if (abInitPositionVars != 0)
        {
            this->iCurrentGridX = 0x7fffffff;
            this->iCurrentGridY = 0x7fffffff;
            this->iCurrentQueuedX = 0x7fffffff;
            this->iCurrentQueuedY = 0x7fffffff;
            this->iSaveGridX = 0x7fffffff;
            this->iSaveGridY = 0x7fffffff;
        }
        BSFixedString_op_assign(&WetnessEnvMapName, (uint8_t*)apWorldSpace + 0x250u);
    }
    if (0 != this->pSky)
    {
        auto t2 = this->pSky;
        Sky_SetWetnessEnvMap(t2, (const BSFixedString&)WetnessEnvMapName);
    }
    BSFixedString_dtor(&WetnessEnvMapName);
}
}   // namespace f4m_1400f7a90
