#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x140d3f5b0
// `anonymous namespace'::Main_InitStartCell   main.cpp:7941
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d3f5c0 {
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile;
class TESWorldSpace;
class TESObjectLAND;
class ExtraDataList;
class NavMeshArray;
class TESObjectREFR;
class GridCellArray;

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};


// src: PC_PDB_2019
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void GetWorldXandY(float& x, float& y) const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { if (IsInterior()) return 0; return pWorldSpace; }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    } ReferencesA;
    void* spAutoWater;
    struct {
        void* allocationContext;
        unsigned int size;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int freeIndex;
        const void* sentinel;
        void* allocator;
        void* entries;
    } WaterSet;
    BSSpinLock kSpinLock;
    union {
        TESWorldSpace* pWorldSpace;
        unsigned int iTempDataOffset;
    };
};

// src: PC_PDB_2019
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* LoadCell(int x, int y) throw();
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char type, unsigned int index);
    TESWorldSpace* GetExtCellDataFromFileByEditorID(const char* editorID, int& x, int& y);
    TESObjectCELL* GetCellFromCellCoord(int x, int y, TESWorldSpace* world, bool load) throw();
    void SetMasterFileLargeBuffer(int size);
};

// src: PC_PDB_2019
class GridCellArray {
public:
    void AttachAllLand3D();
};

// src: PC_PDB_2019
class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadInterior(TESObjectCELL* cell, const NiPoint3* position);
    void LeaveInterior(const NiPoint3* position);
    void InitGridCells(const NiPoint3& position, bool attach);

    TESObjectCELL* bufferedCell;
    GridCellArray* distantGrid;
    GridCellArray* loadedGrid;
    GridCellArray* gridCells;
};

// src: PC_PDB_2019
class BGSStoryTeller {
public:
    void RunStartUpQuests();
};

// src: PC_PDB_2019
class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace SendHUDMessage {
    void ShowHUD();  // src: PC_PDB_2019
}

extern TES* tes_f;
extern TESDataHandler* DAT_1458cf080;
extern BGSStoryTeller* DAT_1458d0778;
extern bool Main_bGameSystemsShouldUpdate;
extern const char* DAT_14378e8b8;
extern const char* DAT_14378e8d0;
extern const char* DAT_14378e8e8;
extern const char* DAT_14378e900;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const float DAT_142c4cfe8;
extern const float HALF_CELL_WIDTH_FLOAT;

namespace {

// src: PC_PDB_2019
struct FindStartingWorld {
    TESWorldSpace* world;
    BSFixedString editorID;
};

}  // namespace

TESForm* TESForm_GetFormByEditorID(const char* editorID);
void TES_SetWorldSpace(TES* tes, TESWorldSpace* world, bool load);
void TESDataHandler_ForEachFormOfType(TESDataHandler* dataHandler, unsigned int type, FindStartingWorld& func) throw();

namespace {

// src: PC_PDB_2019 0x140d3f5c0
bool Main_InitStartCell(TESObjectCELL*& apOutStartCell)
{
    tes_f->CancelMasterFileLoads();
    bool initGrid = true;
    apOutStartCell = nullptr;
    NiPoint3 pos(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);

    if (strlen(DAT_14378e8b8)) {
        apOutStartCell = static_cast<TESObjectCELL*>(TESForm_GetFormByEditorID(DAT_14378e8b8));
        if (!apOutStartCell) {
            int iy;
            int ix;
            ix = 0;
            iy = 0;
            TESWorldSpace* world = DAT_1458cf080->GetExtCellDataFromFileByEditorID(DAT_14378e8b8, ix, iy);
            if (world) {
                Main::DoBeforeNewOrLoad();
                SendHUDMessage::ShowHUD();
                Main_bGameSystemsShouldUpdate = true;
                DAT_1458d0778->RunStartUpQuests();
                TES_SetWorldSpace(tes_f, world, true);
                pos.x = static_cast<float>(ix * 4096) + DAT_142c4cfe8;
                pos.y = static_cast<float>(iy * 4096) + DAT_142c4cfe8;
                pos.z = 0.0f;
                tes_f->LeaveInterior(&pos);
                apOutStartCell = DAT_1458cf080->GetCellFromCellCoord(ix, iy, world, false);
                goto finish;
            }
        }
    } else if (strlen(DAT_14378e8e8) && strlen(DAT_14378e900)) {
        int ix = atoi(DAT_14378e8e8);
        int iy = atoi(DAT_14378e900);
        TESWorldSpace* world = static_cast<TESWorldSpace*>(DAT_1458cf080->GetFormOfTypeAtIndex(0x4a, 0));
        FindStartingWorld func = {world, DAT_14378e8d0};
        TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x4a, func);
        if (world) {
            apOutStartCell = world->LoadCell(ix, iy);
            if (!apOutStartCell) {
                apOutStartCell = DAT_1458cf080->GetCellFromCellCoord(ix, iy, world, true);
            }
        }
    }

    if (apOutStartCell) {
        Main::DoBeforeNewOrLoad();
        SendHUDMessage::ShowHUD();
        Main_bGameSystemsShouldUpdate = true;
        if (apOutStartCell) {
            if (apOutStartCell->IsInterior()) {
                tes_f->LoadInterior(apOutStartCell, &pos);
            } else {
                TES_SetWorldSpace(tes_f, apOutStartCell->GetWorldSpace(), true);
                apOutStartCell->GetWorldXandY(pos.x, pos.y);
                pos.x += HALF_CELL_WIDTH_FLOAT;
                pos.y += HALF_CELL_WIDTH_FLOAT;
                pos.z = 0.0f;
                tes_f->LeaveInterior(&pos);
            }
            initGrid = false;
        }
        DAT_1458cf080->SetMasterFileLargeBuffer(-1);
        if (initGrid) {
            tes_f->InitGridCells(pos, true);
            tes_f->gridCells->AttachAllLand3D();
        }
    }

finish:
    tes_f->ResumeMasterFileLoads();
    return apOutStartCell == nullptr;
}

}  // namespace
}   // namespace f4m_140d3f5c0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
