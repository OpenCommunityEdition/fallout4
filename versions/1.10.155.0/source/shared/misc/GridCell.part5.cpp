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

// @f4 0x1401d2cf0
// GridCellArray::Get   gridcell.cpp:85
namespace f4m_1401d2d00 {
class TESObjectCELL;

struct GridCellArray
{
    virtual ~GridCellArray();
    int32_t centerX;
    int32_t centerY;
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** GridCellArray_Get(uint32_t x, uint32_t y) const;
};

TESObjectCELL** GridCellArray::GridCellArray_Get(uint32_t x, uint32_t y) const
{
    if (x < length && y < length)
        return &cells[x * length + y];
    return nullptr;
}
}   // namespace f4m_1401d2d00

// @f4 0x1401d2d20
// GridCellArray::Set   gridcell.cpp:102
namespace f4m_1401d2d30 {
class DispatchInterface1401d2d30_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

void GridCellArray_Set(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        if (!(static_cast<uint32_t>(arg3) >= value1)) {
            if (!(arg4 == 0)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
                *reinterpret_cast<uint64_t*>(value2 + (static_cast<uint64_t>(((static_cast<uint32_t>(arg2) * value1) + static_cast<uint32_t>(arg3))) * 8)) = value3;
                return;
            }
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1401d2d30_26*>(arg1)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1401d2d30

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

// @f4 0x1401d2e30
// GridCellArray::HasPendingAttachDetach   gridcell.cpp:167
namespace f4m_1401d2e40 {
struct Object
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
    uint8_t unknown03c[0x14];
    uint32_t unknown050;
};

bool GridCellArray_HasPendingAttachDetach(Object* object)
{
    if (object->unknown050 == 0 && object->unknown038 == 0)
        return false;
    return true;
}
}   // namespace f4m_1401d2e40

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

// @f4 0x1401d30f0
// GridCellArray::MoveItem   gridcell.cpp:289
namespace f4m_1401d3100 {
// GridCell holds the loaded cell bound to one slot of the world grid.
struct GridCell {
    void* pLoadedCell;
};

// GridArray owns the grid dimensions and the virtual interface of the grid.
class GridArray {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void AttachCell(unsigned aiX, unsigned aiY) = 0;

    uint64_t pCellData;
    uint32_t uiGridSize;
};

class GridCellArray : public GridArray {
public:
    virtual void MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
};

// src: PC_PDB_2019 0x1401d3100
void GridCellArray::MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2)
{
    const unsigned size = uiGridSize;
    GridCell* pSource;
    if (aiX1 < size && aiY1 < size)
        pSource = &pGridCellA[aiX1 * size + aiY1];
    else
        pSource = 0;

    if (aiX2 >= size || aiY2 >= size)
        return;

    if (pSource)
        pGridCellA[aiX2 * size + aiY2] = *pSource;
    else
        AttachCell(aiX2, aiY2);
}
}   // namespace f4m_1401d3100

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

// @f4 0x1401d3310
// GridCellArray::UpdateDistantLandBlending   gridcell.cpp:337
namespace f4m_1401d3320 {
struct Grid_1401d3320 {
    uint8_t unk00[0x10];
    uint32_t size;
    uint8_t unk14[4];
    void** cells;
};

void* TESObjectCELL_GetLand(void* object);
void TESObjectLAND_InitDistantTextureBlending(void* object);

void GridCellArray_UpdateDistantLandBlending(Grid_1401d3320* grid)
{
    uint32_t size = grid->size;
    for (uint32_t row = 0; row < size; ++row)
    {
        for (uint32_t col = 0; col < size; ++col)
        {
            uint32_t count = grid->size;
            if (row >= count || col >= count)
                continue;
            void** cell = &grid->cells[row * count + col];
            if (cell == 0)
                continue;
            void* object = *cell;
            if (object == 0)
                continue;
            TESObjectLAND_InitDistantTextureBlending(TESObjectCELL_GetLand(object));
        }
    }
}
}   // namespace f4m_1401d3320

// @f4 0x1401d3390
// GridCellArray::RunReferenceMovement   gridcell.cpp:358
namespace f4m_1401d33a0 {
// One grid slot.  src: reasoned name
struct GridNode;

// The square grid: the edge count at +0x10 and the row-major cell array at
// +0x18.  src: reasoned name
struct Grid
{
    char pad00[0x10];
    uint32_t m_uiCount;   // +0x10
    char pad14[4];
    GridNode** m_apCells; // +0x18

    // Returns the addressed cell slot, or NULL when either index is out of
    // range.  src: reasoned name
    GridNode** Get(uint32_t iRow, uint32_t iColumn)
    {
        if (iRow >= m_uiCount || iColumn >= m_uiCount)
            return NULL;
        return &m_apCells[iRow * m_uiCount + iColumn];
    }
};

// Applies the grid node to the argument.  src: reasoned name
extern "C" void TESObjectCELL_RunReferenceMovement(GridNode* pNode, void* pArg);

// Visits every populated cell of the square grid.  src: reasoned name
void GridCellArray_RunReferenceMovement(Grid* pGrid, void* pArg)
{
    for (uint32_t iRow = 0; iRow < pGrid->m_uiCount; ++iRow)
    {
        for (uint32_t iColumn = 0; iColumn < pGrid->m_uiCount; ++iColumn)
        {
            GridNode** ppCell = pGrid->Get(iRow, iColumn);
            if (ppCell != NULL && *ppCell != NULL)
                TESObjectCELL_RunReferenceMovement(*ppCell, pArg);
        }
    }
}
}   // namespace f4m_1401d33a0

// @f4 0x1401d35c0
// GridCellArray::UpdateManagedNodes   gridcell.cpp:420
namespace f4m_1401d35d0 {
struct GridCell;
struct TaskQueue;

void TESObjectCELL_UpdateManagedNodes(GridCell* cell, float delta);
void BSJobs_JobList_AddJob(TaskQueue* queue, void (*task)(GridCell*), GridCell* cell, void* extra);
void UpdateManagedNodesJob_f(GridCell* cell);

// Square grid of cell pointers.
struct CellGrid
{
    uint8_t pad00[0x10];
    uint32_t dimension;  // 0x10
    uint32_t pad14;
    GridCell** cells;    // 0x18

    GridCell** GetCell(uint32_t row, uint32_t column) const
    {
        return (row < dimension && column < dimension) ? &cells[row * dimension + column] : 0;
    }

    void GridCellArray_UpdateManagedNodes(float delta, TaskQueue* queue);
};

// Updates every cell, either directly or by queueing the update task.
void CellGrid::GridCellArray_UpdateManagedNodes(float delta, TaskQueue* queue)
{
    uint32_t count = dimension;
    for (uint32_t row = 0; row < count; ++row)
    {
        for (uint32_t column = 0; column < count; ++column)
        {
            GridCell* cell = *GetCell(row, column);
            if (cell)
            {
                if (queue)
                    BSJobs_JobList_AddJob(queue, UpdateManagedNodesJob_f, cell, 0);
                else
                    TESObjectCELL_UpdateManagedNodes(cell, delta);
            }
        }
    }
}
}   // namespace f4m_1401d35d0

// @f4 0x1401d3680
// GridCellArray::RunAnimations   gridcell.cpp:458
namespace f4m_1401d3690 {
// src: PC_PDB_2019 0x1401d3690

struct RunAnimationsParams;

class TESObjectCELL
{
public:
	void RunAnimations(const RunAnimationsParams& arParams) const;
};

struct GridCell
{
	TESObjectCELL* pCell;
};

class GridArray
{
public:
	void* pUnknown0;
	void* pUnknown8;
	unsigned int iGridSize;
	unsigned int iUnknown14;
};

class GridCellArray : public GridArray
{
public:
	void RunAnimations(const RunAnimationsParams& arParams) const;

	const GridCell* Get(unsigned int aiX, unsigned int aiY) const
	{
		if (aiX >= iGridSize || aiY >= iGridSize) {
			return 0;
		}
		return &pGridCellA[aiX * iGridSize + aiY];
	}

	GridCell* pGridCellA;
};

void GridCellArray::RunAnimations(const RunAnimationsParams& arParams) const
{
	for (unsigned int uiX = 0; uiX < iGridSize; uiX++) {
		for (unsigned int uiY = 0; uiY < iGridSize; uiY++) {
			TESObjectCELL* pCell = Get(uiX, uiY)->pCell;
			if (pCell) {
				pCell->RunAnimations(arParams);
			}
		}
	}
}
}   // namespace f4m_1401d3690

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

// @f4 0x1401d3890
// GridCellArray::EnableQueuedCellAttachDetach   gridcell.cpp:600
namespace f4m_1401d38a0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void GridCellArray_PerformQueuedCellAttachDetach(Object*, unsigned char);

void GridCellArray_EnableQueuedCellAttachDetach(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	--apThis->u20;
	return;
	}
	if (!apThis->u20)
	{
	GridCellArray_PerformQueuedCellAttachDetach(apThis, 1);
	}
	++apThis->u20;
}
}   // namespace f4m_1401d38a0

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

// @f4 0x1401d3ce0
// UpdateManagedNodesJob   gridcell.cpp:178
namespace f4m_1401d3cf0 {
class TESObjectCELL { public: void UpdateManagedNodes(float); };
extern const float fCellAppTime;

void UpdateManagedNodesJob_2(TESObjectCELL* cell)
{
    if (cell)
        cell->UpdateManagedNodes(fCellAppTime);
}
}   // namespace f4m_1401d3cf0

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

// @f4 0x1401d3da0
// <lambda_56d7cc77579785814f4ac78f31f2f15a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d3db0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_56d7cc77_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d3db0

// @f4 0x1401d3e20
// <lambda_b5814f1013b14ca8f58375508b087ab8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401d3e30 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b5814f10_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d3e30

// @f4 0x1401d3ef0
// <lambda_d5cb1a2a578b684c8b96e3476f726bd7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d3f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d5cb1a2a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d3f00

// @f4 0x1401d3f40
// <lambda_d5cb1a2a578b684c8b96e3476f726bd7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d3f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d5cb1a2a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d3f50

// @f4 0x1401d3fc0
// <lambda_700ae99280b1bd729d84358dce3c959a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401d3fd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_700ae992_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d3fd0

// @f4 0x1401d3fe0
// <lambda_700ae99280b1bd729d84358dce3c959a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401d3ff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_700ae992(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d3ff0

// @f4 0x1401d4130
// Find<GridCellArray::QueuedAttach,ArrayEqualFunctor<GridCellArray::QueuedAttach,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:197
namespace f4m_1401d4140 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1401d4140

// @f4 0x1401d42c0
// RemoveFirstEqual<GridCellArray::QueuedAttach,ArrayEqualFunctor<GridCellArray::QueuedAttach,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:409
namespace f4m_1401d42d0 {
// RemoveFirstEqual_f: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool RemoveFirstEqual_f(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::RemoveFirstEqual_f(void* const& key)
{
    uint32_t index = Find(key);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401d42d0

// @f4 0x1401d4360
// RemoveFirstEqual<GridCellArray::QueuedAttach,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:417
namespace f4m_1401d4370 {
// Removes the first 16-byte entry whose key equals *key from a BSTArray; returns whether one was found.
// src: reasoned name unknown; kept as the placeholder.

struct ArrayEntry1401d4370 {
    void* key;
    void* value;
};

struct EntryArray1401d4370 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqual_2(EntryArray1401d4370* array, void* const* key)
{
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == -1; ++i) {
        if (static_cast<ArrayEntry1401d4370*>(array->allocator.data)[i].key == *key)
            index = i;
    }
    if (index != -1) {
        if (array->base.size == 1) {
            if (array->allocator.data)
                array->base.size = 0;
        } else {
            array->base.MoveItems(array->allocator.data, index, index + 1, array->base.size - index - 1, sizeof(ArrayEntry1401d4370));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace f4m_1401d4370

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

// @f4 0x1429b2120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429b2130 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429b2130

// @f4 0x1429b2130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429b2140 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429b2140

// @f4 0x1429b2140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429b2150 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429b2150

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

// @f4 0x1429b2170
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b2180 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b2180

// @f4 0x1429b22a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429b22b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429b22b0

// @f4 0x1429b2320
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429b2330 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d5584;
extern "C" float DAT_1458d5588;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d5584 = v;
    DAT_1458d5588 = v;
}
}   // namespace f4m_1429b2330

// @f4 0x1429b2350
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429b2360 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d5574;
extern "C" float DAT_1458d5578;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d5574 = v;
    DAT_1458d5578 = v;
}
}   // namespace f4m_1429b2360

// @f4 0x142b5a8e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b5a8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b5a8f0

// @f4 0x142b5a8f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b5a900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b5a900

// @f4 0x142b5a900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b5a910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b5a910

// @f4 0x142b5a910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b5a920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b5a920
