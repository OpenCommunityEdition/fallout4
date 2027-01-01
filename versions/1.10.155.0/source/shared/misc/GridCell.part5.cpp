#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1401d2c20
// GridCellArray::~GridCellArray   gridcell.cpp:73
namespace f4m_1401d2c30 {
struct MemoryManager;
struct GridCell;
struct GridCellArray;

struct GridSettings
{
    uint8_t settingsHeader[0x100d];
    bool releaseSharedCells;
};

struct ArraySize
{
    uint32_t count;
};

struct GridEntries
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArraySize size;
};

struct GridCellArray
{
    const void* dispatch;
    uint32_t width;
    uint32_t height;
    uint64_t gridOrigin;
    GridCell** cells;
    void* cellState;
    GridEntries activeEntries;
    GridEntries pendingEntries;
};

extern const void* DAT_142c5f118[];
extern GridSettings* DAT_1458cf080;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void GridArray_dtor(GridCellArray* grid);
void GridArray_KillAll(GridCellArray* grid);
void TESObjectCELL_KillStatics();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayHeapAllocator_Deallocate(GridEntries* entries);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(GridEntries* entries);

inline void DestroyEntries(GridEntries& entries)
{
    if (entries.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&entries);
        entries.size.count = 0;
    }
    BSTArrayBase_dtor(&entries.size);
    BSTArrayHeapAllocator_dtor(&entries);
}

void GridCellArray_dtor(GridCellArray* grid)
{
    grid->dispatch = DAT_142c5f118;
    GridArray_KillAll(grid);
    if (DAT_1458cf080->releaseSharedCells)
        TESObjectCELL_KillStatics();

    GridCell** cells = grid->cells;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, cells, false);

    DestroyEntries(grid->pendingEntries);
    DestroyEntries(grid->activeEntries);
    return GridArray_dtor(grid);
}
}   // namespace f4m_1401d2c30

// @f4 0x1401d2d60
// GridCellArray::Set   gridcell.cpp:124
namespace f4m_1401d2d70 {
struct Self
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();

    uint8_t  m_auGap08[8];
    uint32_t m_uWidth10;
    uint8_t  m_auGap14[4];
    void**   m_pData18;
};

void GridCellArray_Set_2(Self* self, uint32_t x, uint32_t y, void* value)
{
    if (value)
    {
        void** p = (x < self->m_uWidth10 && y < self->m_uWidth10)
                 ? &self->m_pData18[x * self->m_uWidth10 + y]
                 : NULL;
        *p = value;
    }
    else
    {
        self->V6();
    }
}
}   // namespace f4m_1401d2d70

// @f4 0x1401d2da0
// GridCellArray::GetAttached   gridcell.cpp:139
namespace f4m_1401d2db0 {
struct TESObjectCELL {
    uint8_t pad00[0x44];
    uint8_t cellState;
};

struct CellGrid {
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** GetSlot(uint32_t x, uint32_t y)
    {
        if (x < length && y < length) {
            return &cells[y + length * x];
        }
        return 0;
    }
};

struct GridCellArray {
    uint8_t pad00[0x10];
    CellGrid grid;
};

bool GridCellArray_GetAttached(GridCellArray* self, uint32_t x, uint32_t y)
{
    TESObjectCELL* cell = *self->grid.GetSlot(x, y);
    if (cell != 0) {
        return cell->cellState == 8;
    }
    return false;
}
}   // namespace f4m_1401d2db0

// @f4 0x1401d2de0
// GridCellArray::HasAllCellsLoaded   gridcell.cpp:151
namespace f4m_1401d2df0 {
struct Cell_1401d2df0
{
    char pad00[0x44];
    uint8_t state;              // 0x44
};

struct Grid_1401d2df0
{
    char pad00[0x10];
    uint32_t dimension;         // 0x10
    char pad14[4];
    Cell_1401d2df0** cells;     // 0x18

    bool GridCellArray_HasAllCellsLoaded();
};

bool Grid_1401d2df0::GridCellArray_HasAllCellsLoaded()
{
    uint32_t count = dimension * dimension;
    bool ready = true;
    for (uint32_t i = 0; i < count && ready; ++i)
    {
        Cell_1401d2df0* cell = cells[i];
        if (!cell || cell->state != 4)
            ready = false;
    }
    return ready;
}
}   // namespace f4m_1401d2df0

// @f4 0x1401d2e50
// GridCellArray::Init   gridcell.cpp:191
namespace f4m_1401d2e60 {
void GridArray_Init();
void TESObjectCELL_InitStatics();

void GridCellArray_Init(void*, uint8_t value2)
{
    GridArray_Init();
    if (value2 != 0) {
        TESObjectCELL_InitStatics();
    }
}
}   // namespace f4m_1401d2e60

// @f4 0x1401d2e80
// GridCellArray::KillAll   gridcell.cpp:206
namespace f4m_1401d2e90 {
// Kills every cell of the grid as any grid array does, then the cells' statics while the data handler is clearing its data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESDataHandler); clearingData after CommonLibF4 TESDataHandler.h
class TESDataHandler
{
public:
    unsigned char unknown000[0x100D];
    bool clearingData;   // 100D
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h id 711558; F4SE GameData.cpp)

void TESObjectCELL_KillStatics();   // kills the cells' statics

// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    void GridArray_KillAll();   // the grid array's own KillAll
};

// src: RTTI (GridCellArray)
class GridCellArray : public GridArray
{
public:
    void GridCellArray_KillAll();
};

void GridCellArray::GridCellArray_KillAll()
{
    GridArray::GridArray_KillAll();
    if (DAT_1458cf080->clearingData)
        TESObjectCELL_KillStatics();
}
}   // namespace f4m_1401d2e90

// @f4 0x1401d2eb0
// GridCellArray::SetCenter   gridcell.cpp:221
namespace f4m_1401d2ec0 {
struct GridPosition {
    float x;
    float y;
    float z;
};

struct GridMover {
    uint8_t unk00[0x58];
    GridPosition position;
    bool moving;
};

bool GridArray_SetCenter(GridMover* mover, int32_t cellX, int32_t cellY);
void TESObjectCELL_MoveExteriorWorld(GridPosition* position);

// Moves to the given cell (4096 units per cell); false when the cell did not change.
bool GridCellArray_SetCenter(GridMover* mover, int32_t cellX, int32_t cellY) {
    if (GridArray_SetCenter(mover, cellX, cellY)) {
        mover->position.x = static_cast<float>(cellX << 12);
        mover->position.y = static_cast<float>(cellY << 12);
        mover->position.z = 0.0f;
        TESObjectCELL_MoveExteriorWorld(&mover->position);
        mover->moving = false;
        return true;
    }
    return false;
}
}   // namespace f4m_1401d2ec0

// @f4 0x1401d30b0
// GridCellArray::ClearItem   gridcell.cpp:274
namespace f4m_1401d30c0 {
// Clears a cell slot of the grid (no bounds: a null slot) and the flag at +0x64.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESObjectCELL;

// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();

    unsigned char unknown008[0x8];
};

// src: RTTI (GridCellArray); its fields are named by their offset
class GridCellArray : public GridArray
{
public:
    // The slot of a cell, or null outside the grid.
    TESObjectCELL** GetCellSlot(uint32_t x, uint32_t y)
    {
        if (x < unknown010 && y < unknown010)
            return &unknown018[x * unknown010 + y];
        return NULL;
    }

    void GridCellArray_ClearItem(uint32_t x, uint32_t y);

    uint32_t unknown010;          // 010
    TESObjectCELL** unknown018;   // 018
    unsigned char unknown020[0x44];
    bool unknown064;              // 064
};

void GridCellArray::GridCellArray_ClearItem(uint32_t x, uint32_t y)
{
    *GetCellSlot(x, y) = NULL;
    unknown064 = false;
}
}   // namespace f4m_1401d30c0

// @f4 0x1401d3150
// GridCellArray::SwapItem   gridcell.cpp:299
namespace f4m_1401d3160 {
class TESObjectCELL;

// src: PC_PDB_2019, cell entry in GridCellArray
struct GridCell
{
    TESObjectCELL* pCell; // src: reasoned, cell stored in the grid entry
};

// src: RTTI, base of GridCellArray
class GridArray
{
public:
    virtual ~GridArray();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Detach(unsigned int x, unsigned int y); // src: PC_PDB_2019 0x1401d2f40
    virtual void MoveItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2); // src: PC_PDB_2019 0x1401d3100
    virtual void SwapItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2);

protected:
    int centerX; // src: reasoned, grid center coordinates
    int centerY;
    unsigned int gridLength; // src: reasoned, coordinate bound and row stride
};

// src: PC_PDB_2019, GridCellArray layout and Get declaration
class GridCellArray : public GridArray
{
public:
    void Detach(unsigned int x, unsigned int y) override; // src: PC_PDB_2019 0x1401d2f40
    void SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2) override;

private:
    GridCell* Get(unsigned int x, unsigned int y) const
    {
        if (x < gridLength && y < gridLength)
            return &pGridCellA[gridLength * x + y];
        return nullptr;
    }

    void Set(unsigned int x, unsigned int y, const GridCell* item) // src: reasoned, assigns or detaches the cell at a grid coordinate
    {
        if (x < gridLength && y < gridLength)
        {
            if (item)
                pGridCellA[gridLength * x + y] = *item;
            else
                Detach(x, y);
        }
    }

    GridCell* pGridCellA;
};

// src: PC_PDB_2019 0x1401d3160
void GridCellArray::SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2)
{
    const GridCell first = *Get(aiX1, aiY1);
    // Q14: Guard the second lookup with the column bound.
    const GridCell* second = aiX2 < gridLength ? Get(aiX2, aiY2) : nullptr;
    Set(aiX1, aiY1, second);
    Set(aiX2, aiY2, &first);
}
}   // namespace f4m_1401d3160

// @f4 0x1401d3710
// GridCellArray::ShowLandBorders   gridcell.cpp:477
namespace f4m_1401d3720 {
// src: PC_PDB_2019 0x1401d3720
class TESObjectLAND
{
public:
    void DrawLandBorder(bool abShow, unsigned int auiColor);
};

class TESObjectCELL
{
public:
    char pad[0x44];
    unsigned char cCellState; // +0x44
    TESObjectLAND* GetLand();
};

class GridArray
{
public:
    void* vtbl;
    char pad08[8];
    unsigned int uiDimension; // +0x10
};

class GridCellArray : public GridArray
{
public:
    TESObjectCELL** ppCells;  // +0x18

    TESObjectCELL** GetCellPtr(unsigned int x, unsigned int y)
    {
        if (x < uiDimension && y < uiDimension)
            return &ppCells[x * uiDimension + y];
        return 0;
    }
    void ShowLandBorders(bool abShow);
};

void GridCellArray::ShowLandBorders(bool abShow)
{
    for (unsigned int x = 0; x < uiDimension; ++x)
    {
        for (unsigned int y = 0; y < uiDimension; ++y)
        {
            TESObjectCELL* pCell = *GetCellPtr(x, y);
            if (pCell && pCell->cCellState == 8)
            {
                TESObjectLAND* pLand = pCell->GetLand();
                if (pLand)
                    pLand->DrawLandBorder(abShow, 0);
            }
        }
    }
}
}   // namespace f4m_1401d3720

// @f4 0x1401d3b80
// GridCellArray::ReleaseCell   gridcell.cpp:724
namespace f4m_1401d3b90 {
class TESObjectCELL;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    template <class K>
    uint32_t Find(const K& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, class K>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const K& arValue);

// src: PC_PDB_2019 (class name)
struct GridCell {
    TESObjectCELL* pCell;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class GridArray {
public:
    virtual ~GridArray();
    virtual void KillAll();
    virtual bool SetCenter(int32_t x, int32_t y);
    virtual void Shift(int32_t x, int32_t y);  // src: reasoned name
    virtual void MoveItem(uint32_t fromX, uint32_t fromY, uint32_t toX, uint32_t toY);  // src: reasoned name
    virtual void SwapItem(uint32_t aX, uint32_t aY, uint32_t bX, uint32_t bY);  // src: reasoned name
    virtual void ClearItem(uint32_t x, uint32_t y);  // src: reasoned name

    int32_t iWorldX;  // src: reasoned name
    int32_t iWorldY;  // src: reasoned name
    uint32_t uiDimension;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class GridCellArray : public GridArray {
public:
    class QueuedAttach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };
    class QueuedDetach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };

    GridCell* GetCell(uint32_t x, uint32_t y)
    {
        if (x < uiDimension && y < uiDimension) {
            return &pGridCellA[x * uiDimension + y];
        }
        return 0;
    }

    void ReleaseCell(TESObjectCELL* apCell);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
    BSTArray<QueuedAttach, BSTArrayHeapAllocator> QueuedAttachA;
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
};

extern BSSpinLock DAT_1458d5560;  // AttachDetachQueueLock

// src: PC_PDB_2019 0x1401d3b90
void GridCellArray::ReleaseCell(TESObjectCELL* apCell)
{
    // The queues and the grid are searched with a copy; the parameter itself is handed to RemoveFirstEqual.
    TESObjectCELL* pCell = apCell;
    DAT_1458d5560.Lock();
    if (QueuedAttachA.size) {
        RemoveFirstEqual(QueuedAttachA, apCell);
    }
    if (QueuedDetachA.size) {
        uint32_t found = QueuedDetachA.Find(pCell);
        if (found != 0xFFFFFFFF) {
            QueuedDetachA.RemoveAt(found);
        }
    }
    for (uint32_t x = 0; x < uiDimension; ++x) {
        for (uint32_t y = 0; y < uiDimension; ++y) {
            if (GetCell(x, y)->pCell == pCell) {
                ClearItem(x, y);
            }
        }
    }
    DAT_1458d5560.Unlock();
}
}   // namespace f4m_1401d3b90

// @f4 0x1401d3d00
// <lambda_ecdd78d94333e470532fa0100c267576>::operator()   gridcell.cpp:624
namespace f4m_1401d3d10 {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);
uint64_t TESObjectCELL_RegisterCombinedObjectVisibility(uint64_t);

extern uint64_t tes_f;

uint64_t lambda_ecdd78d9_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = tes_f;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(arg2, value2);
    TESObjectCELL_AttachModels(arg2, 1);
    return TESObjectCELL_RegisterCombinedObjectVisibility(arg2);
}
}   // namespace f4m_1401d3d10

// @f4 0x1401d3d40
// <lambda_ecdd78d94333e470532fa0100c267576>::<helper_func_cdecl>   gridcell.cpp:632
namespace f4m_1401d3d50 {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);
uint64_t TESObjectCELL_RegisterCombinedObjectVisibility(uint64_t);

extern uint64_t tes_f;

uint64_t lambda_ecdd78d9(uint64_t arg1)
{
    const uint64_t value1 = tes_f;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(arg1, value2);
    TESObjectCELL_AttachModels(arg1, 1);
    return TESObjectCELL_RegisterCombinedObjectVisibility(arg1);
}
}   // namespace f4m_1401d3d50

// @f4 0x1401d4790
// GridCellArray::`scalar deleting destructor'
namespace f4m_1401d47a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void GridCellArray_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* GridCellArray_scalar_deleting_destructor(void* object, uint32_t flags)
{
    GridCellArray_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401d47a0

// @f4 0x1429b2150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429b2160 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429b2160

// @f4 0x1429b2160
// `anonymous namespace'::`dynamic initializer for 'AttachDetachQueueLock''   gridcell.cpp:48
namespace f4m_1429b2170 {
extern int DAT_1458d5564;

void init_AttachDetachQueueLock()
{
    DAT_1458d5564 = 0;
}
}   // namespace f4m_1429b2170

// @f4 0x142b5a910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b5a920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b5a920
