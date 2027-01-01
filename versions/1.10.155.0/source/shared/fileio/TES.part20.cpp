#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400f8800
// TES::FindFirstGridCellWithWater   tes.cpp:1924
namespace f4m_1400f8810 {
class TESObjectCELL {
public:
    char pad0[0x40];
    unsigned short cellFlags;
    bool HasWater() const { return ((cellFlags >> 1) & 1) != 0; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {};

extern GridCell* GridCellArray_Get(GridCellArray const* self, unsigned int aiX, unsigned int aiY);
extern unsigned DAT_1436d9b50;

class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    GridCell* FindFirstGridCellWithWater();
};

static inline bool CellHasWater(GridCell* cell)
{
    return cell && cell->pCell && cell->pCell->HasWater();
}

// src: PC_PDB_2019 0x1400f8810
GridCell* TES::FindFirstGridCellWithWater()
{
    GridCell* result = 0;
    unsigned half = DAT_1436d9b50 / 2;
    for (unsigned i = 0; i < half; ++i) {
        if (i == 0) {
            GridCell* cell = GridCellArray_Get(pGridCellA, half, half);
            if (CellHasWater(cell))
                result = cell;
        } else {
            unsigned lo = half - i;
            unsigned hi = half + i;
            for (unsigned x = lo; x <= hi; ++x) {
                GridCell* cell = GridCellArray_Get(pGridCellA, x, hi);
                if (CellHasWater(cell)) {
                    result = cell;
                    break;
                }
                cell = GridCellArray_Get(pGridCellA, x, lo);
                if (CellHasWater(cell)) {
                    result = cell;
                    break;
                }
            }
            if (!result) {
                for (unsigned y = lo + 1; y < hi; ++y) {
                    GridCell* cell = GridCellArray_Get(pGridCellA, lo, y);
                    if (CellHasWater(cell)) {
                        result = cell;
                        break;
                    }
                    cell = GridCellArray_Get(pGridCellA, hi, y);
                    if (CellHasWater(cell)) {
                        result = cell;
                        break;
                    }
                }
            }
        }
        if (result)
            break;
    }
    return result;
}
}   // namespace f4m_1400f8810

// @f4 0x1400f89b0
// TES::GetGridCellCell   tes.cpp:2005
namespace f4m_1400f89c0 {
struct Cell_1400f89c0;

struct Grid_1400f89c0
{
    char pad00[0x18];
    void* cells;
    char pad20[0x28];
    int32_t originX;
    int32_t originY;
    char pad50[0x88];
    void* owner;
};

extern int32_t DAT_1436d9b50;
extern void* DAT_1458cf080;

Cell_1400f89c0** GridCellArray_Get(void* cells, int32_t x, int32_t y);
Cell_1400f89c0* TESDataHandler_GetCellFromCellCoord(void* p, int x, int y, void* owner, bool flag);

Cell_1400f89c0* TES_GetGridCellCell(Grid_1400f89c0* self, int32_t x, int32_t y)
{
    int32_t size = DAT_1436d9b50;
    int32_t half = (uint32_t)size >> 1;
    int32_t cx = half - self->originX + x;
    int32_t cy = half - self->originY + y;
    Cell_1400f89c0* result = 0;
    if (cx < size && cy < size && cx >= 0 && cy >= 0)
    {
        result = *GridCellArray_Get(self->cells, cx, cy);
        if (result)
            return result;
    }
    if (self->owner)
        result = TESDataHandler_GetCellFromCellCoord(DAT_1458cf080, (short)x, (short)y, self->owner, false);
    return result;
}
}   // namespace f4m_1400f89c0

// @f4 0x1400f8a50
// TES::GetGridCellForCell   tes.cpp:2023
namespace f4m_1400f8a60 {
struct GridCell
{
    uint8_t formData[0x40];
    uint8_t cellFlags;
};

struct CellGrid;
struct WorldSpace;

struct WorldGrid
{
    uint8_t worldData[0x18];
    CellGrid* grid;
    uint8_t currentCellData[0x28];
    int32_t centerX;
    int32_t centerY;
    uint64_t centerState;
    WorldSpace* displacedWorld;
    uint8_t displacedWorldData[0x18];
    int32_t displacedCenterX;
    int32_t displacedCenterY;
};

extern int32_t DAT_1436d9b50;
void TESObjectCELL_GetDataXandY(GridCell* cell, int32_t* x, int32_t* y);
GridCell** GridCellArray_Get(CellGrid* grid, uint32_t x, uint32_t y);

GridCell** TES_GetGridCellForCell(WorldGrid* world, GridCell* cell)
{
    if (cell && !(cell->cellFlags & 1))
    {
        int32_t cellX;
        int32_t cellY;
        TESObjectCELL_GetDataXandY(cell, &cellX, &cellY);

        const int32_t centerX = world->displacedWorld ? world->displacedCenterX : world->centerX;
        const int32_t width = DAT_1436d9b50;
        const int32_t radius = static_cast<uint32_t>(width) / 2;
        const int32_t x = radius - centerX + cellX;
        const int32_t centerY = world->displacedWorld ? world->displacedCenterY : world->centerY;
        const int32_t y = radius - centerY + cellY;
        if (x < width && y < width && x >= 0 && y >= 0)
            return GridCellArray_Get(world->grid, x, y);
    }
    return 0;
}
}   // namespace f4m_1400f8a60

// @f4 0x1400f8af0
// TES::GetCellPriority   tes.cpp:7895
namespace f4m_1400f8b00 {
// src: reasoned names for the priority results
enum IO_TASK_PRIORITY
{
    kInteriorCellPriority = 1,
    kDefaultCellPriority = 5
};

class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class GridDistantArray;
class GridCellArray;
class TESFile;
class PositionPlayerEvent;

namespace BSResource
{
namespace Archive2
{
    class StreamOpenedEvent;
}
}

// src: RTTI and PC_PDB_2019 class layouts
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
    TESFile** sourceFiles;  // src: modding community
    unsigned int formFlags;  // src: modding community
    unsigned int formID;  // src: modding community
    unsigned short inGameFormFlags;  // src: modding community
    unsigned char formType;  // src: modding community
};

class TESFullName : public BaseFormComponent
{
    const char* fullName;  // src: modding community
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void GetDataXandY(int& x, int& y) const;  // src: PC_PDB_2019 0x1403b1080

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);

private:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};

extern const IO_TASK_PRIORITY gridPrioityA[7];

// src: PC_PDB_2019 0x1400f8b00
IO_TASK_PRIORITY TES::GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos)
{
    const unsigned short kInteriorCell = 1;  // src: reasoned from the cell flags
    IO_TASK_PRIORITY priority = kDefaultCellPriority;
    if (apCell && (apPos || (pInteriorCell != nullptr) ==
                                (static_cast<unsigned char>(apCell->sCellFlags) & kInteriorCell)))
    {
        if (apCell->sCellFlags & kInteriorCell)
            priority = kInteriorCellPriority;
        else
        {
            int64_t gridX;
            int64_t gridY;
            if (apPos)
            {
                float x = static_cast<float>(static_cast<int>(apPos->x));
                if (!(apPos->x - x >= 0.0f))
                    x -= 1.0f;
                gridX = static_cast<int64_t>(static_cast<int>(x)) >> 12;

                float y = static_cast<float>(static_cast<int>(apPos->y));
                if (!(apPos->y - y >= 0.0f))
                    y -= 1.0f;
                gridY = static_cast<int64_t>(static_cast<int>(y)) >> 12;
            }
            else
            {
                gridX = iCurrentGridX;
                gridY = iCurrentGridY;
            }

            int iy;
            int ix;
            apCell->GetDataXandY(ix, iy);
            const int64_t dx = _abs64(ix - gridX);
            const int64_t dy = _abs64(iy - gridY);
            const int64_t diagonal = dx < dy ? dx : dy;
            priority = gridPrioityA[dy - (diagonal >> 1) + dx < 6
                                       ? dy - (diagonal >> 1) + dx
                                       : 6];
        }
    }
    return priority;
}
}   // namespace f4m_1400f8b00

// @f4 0x1400f8c30
// TES::GetCellForPoint   tes.cpp:2046
namespace f4m_1400f8c40 {
// src: PC_PDB_2019 0x1400f8c40

extern "C" float DAT_142c48d60;
extern "C" void* TES_GetGridCellCell(void* self, int32_t x, int32_t y);

struct Point { float x, y; };
struct TES { uint8_t pad[0x58]; void* cachedCell; };
struct Cell { uint8_t pad[0x44]; uint8_t flags; };

void* GetCellForPoint(TES* self, const Point* pt) {
    if (self->cachedCell) return self->cachedCell;
    float one = DAT_142c48d60;
    float xv = pt->x;
    float xi = (float)(int32_t)xv;
    float xf = xv - xi;
    if (xf >= 0.0f) {} else xi -= one;
    int32_t gx = (int32_t)xi >> 12;
    float yv = pt->y;
    float yi = (float)(int32_t)yv;
    float yf = yv - yi;
    if (yf >= 0.0f) {} else yi -= one;
    int32_t gy = (int32_t)yi >> 12;
    Cell* cell = (Cell*)TES_GetGridCellCell(self, gx, gy);
    if (cell) {
        uint32_t f = (uint32_t)cell->flags;
        if (f >= 6 && f <= 8) return cell;
    }
    return nullptr;
}
}   // namespace f4m_1400f8c40

// @f4 0x1400f8cc0
// TES::RunReferenceMovement   tes.cpp:4694
namespace f4m_1400f8cd0 {
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();  // BSTArrayBase::BSTArrayBase
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();  // BSTArrayBase::~BSTArrayBase

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            DestroyRange(static_cast<T*>(data), size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    static __forceinline void DestroyRange(T* p, unsigned int n) {
        for (unsigned int i = 0; i < n; ++i)
            p[i].~T();
    }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw() {
        unsigned int remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(T* p) throw() : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) throw() {
        T* p = arPointer.ptr;
        ptr = p;
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
};

class TESWorldSpace;
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESWorldSpace* GetWorldspace() throw();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld) throw();
};

class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cCellState;
    enum CELL_STATE { CS_NOT_LOADED, CS_UNLOADING, CS_LOADING_DATA, CS_LOADING, CS_LOADED, CS_DETACHING, CS_ATTACH_QUEUED, CS_ATTACHING, CS_ATTACHED };
    CELL_STATE GetState() const { return static_cast<CELL_STATE>(cCellState); }
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsToMoveToNewSpacesA) throw();
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abAdd) throw();
    bool IsAttached() const {
        switch (GetState()) {
        case CS_ATTACH_QUEUED:
        case CS_ATTACHING:
        case CS_ATTACHED:
            return true;
        default:
            return false;
        }
    }
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell() throw();
};

class GridCellArray {
public:
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsToMoveToNewSpacesA) throw();
};

class TES;
extern TES* tes_f;

class TES {
public:
    char tesData[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    static TESObjectCELL* GetSkyCell() {
        TESWorldSpace* pWorld = tes_f->pWorldSpace;
        return pWorld ? pWorld->GetSkyCell() : 0;
    }
    void RunReferenceMovement();
};

// src: PC_PDB_2019 0x1400f8cd0
void TES::RunReferenceMovement()
{
    BSScrapArray<NiPointer<TESObjectREFR> > refsToMoveToNewSpacesA;
    if (pInteriorCell)
        pInteriorCell->RunReferenceMovement(refsToMoveToNewSpacesA);
    else
        pGridCellA->RunReferenceMovement(refsToMoveToNewSpacesA);
    if (GetSkyCell()) {
        TESObjectCELL* pSkyCell = GetSkyCell();
        if (pSkyCell && pSkyCell->IsAttached())
            GetSkyCell()->RunReferenceMovement(refsToMoveToNewSpacesA);
    }
    for (unsigned int i = 0; i < refsToMoveToNewSpacesA.size; ++i) {
        NiPointer<TESObjectREFR> spRef(refsToMoveToNewSpacesA[i]);
        if (spRef) {
            TESObjectREFR::MoveRefToNewSpace(spRef, 0, spRef->GetWorldspace());
            TESObjectCELL::QueueMovingRefOperation(spRef, true);
        }
    }
}
}   // namespace f4m_1400f8cd0

// @f4 0x1400f8e60
// TES::RunAnimations   tes.cpp:4730
namespace f4m_1400f8e70 {
struct UpdateData {
    float delta;
    float time;
};

struct Target;

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* link;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Target* active;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* source;
};

void TESObjectCELL_RunAnimations(Target* target, UpdateData* data);
void GridCellArray_RunAnimations(void* link);
void* TESWorldSpace_GetSkyCell(void* source);

extern uint8_t TES_bCollisionDisable;
extern float fCellAppTime;

void TES_RunAnimations(Owner* self, UpdateData* data)
{
    float t = fCellAppTime;
    if (!TES_bCollisionDisable) {
        t += data->delta;
        fCellAppTime = t;
    }
    data->time = t;
    if (self->active)
        TESObjectCELL_RunAnimations(self->active, data);
    else
        GridCellArray_RunAnimations(self->link);
    if (self->source) {
        Target* t2 = (Target*)TESWorldSpace_GetSkyCell(self->source);
        if (t2)
            TESObjectCELL_RunAnimations(t2, data);
    }
}
}   // namespace f4m_1400f8e70

// @f4 0x1400f8ee0
// TES::SetAtmosphere   tes.cpp:4596
namespace f4m_1400f8ef0 {
struct PackageData {
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsConditional() const { return ((flags >> 7) & 1) != 0; }
    bool IsAlwaysOn() const { return ((flags >> 8) & 1) != 0; }

    uint8_t unk00[0x40];
    uint16_t flags;
};

struct MiddleProcess {
    uint8_t unk00[0x28];
    void* target;
    uint8_t unk30[0x33c];
    uint32_t active;
    uint8_t unk370[0x24];
    uint32_t processFlags;

    void SetFollowing(bool following) {
        if (following) {
            processFlags |= 0x80;
        } else {
            processFlags &= ~0x80;
        }
    }
};

struct TargetHolder {
    uint8_t unk00[0x190];
    void* target;
};

bool TESWorldSpace_GetNoSky(TargetHolder* holder);
void Sky_SetMode(MiddleProcess* process, uint32_t mode);

struct ActorPackage {
    void TES_SetAtmosphere(const PackageData* data);

    uint8_t unk00[0x98];
    MiddleProcess* process;
    uint8_t unka0[0x38];
    TargetHolder* holder;
};

// Picks the process mode from the package flags (or the holder's target) and applies it.
void ActorPackage::TES_SetAtmosphere(const PackageData* data) {
    if (!process->active) {
        return;
    }
    uint32_t mode = 3;
    if (data && data->IsEnabled()) {
        if (!data->IsConditional()) {
            mode = 1;
        } else if (!data->IsAlwaysOn()) {
            mode = 2;
        }
    }
    bool found = false;
    void* target = 0;
    if (mode == 3 && holder) {
        found = TESWorldSpace_GetNoSky(holder);
        target = holder->target;
        if (target) {
            mode = found ? 1 : 2;
        }
    }
    process->SetFollowing(found);
    process->target = target;
    Sky_SetMode(process, mode);
}
}   // namespace f4m_1400f8ef0

// @f4 0x1400f8fc0
// TES::RunCellTest   tes.cpp:8502
namespace f4m_1400f8fd0 {
// addr: 0x1400f8fd0
// src: public PC_PDB_2019 0x1400f8fd0 TES::RunCellTest
//
// Runs the cell tests: god mode is enabled, every world space is handed to the
// cell-test functor, then all interior cells are sorted and tested in turn.

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class TESObjectCELL_1400f8fd0;
class TESWorldSpace_1400f8fd0;

struct RunCellTestFunctor_1400f8fd0 {
    unsigned __int64 m_uiTick;     // +0x00
    unsigned int m_uiOptions;      // +0x08
};

__declspec(noalias) int RunCellTestFunctor_op_call(RunCellTestFunctor_1400f8fd0* apFunctor, TESWorldSpace_1400f8fd0* apWorld);

template <class T>
struct FormArray_1400f8fd0 {
    T* data;              // +0x00
    unsigned int capacity;// +0x08
    unsigned int pad0C;   // +0x0C
    unsigned int size;    // +0x10

    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : data; }
    T* end() { return empty() ? 0 : data + size; }
};

class TESDataHandler_1400f8fd0 {
public:
    unsigned char pad_0000[0x758];
    FormArray_1400f8fd0<TESWorldSpace_1400f8fd0*> WorldSpaces;   // +0x758

    void TESDataHandler_SortInteriorCells();
    unsigned int TESDataHandler_GetInteriorCellCount() const;
    TESObjectCELL_1400f8fd0* TESDataHandler_GetInteriorCellByIndex(unsigned int auiIndex);
};

class PlayerCharacter_1400f8fd0 {
public:
    static void PlayerCharacter_SetGodMode(bool abEnable);
};

extern TESDataHandler_1400f8fd0* DAT_1458cf080;

class TES_1400f8fd0 {
public:
    unsigned char pad_0000[0xC6];
    bool bRunningCellTests;   // +0xC6

    void TES_TestCell(TESObjectCELL_1400f8fd0* apCell, unsigned int aiOptions, unsigned __int64 auiStart);
    void TES_RunCellTest(unsigned int aiOptions);
};

void TES_1400f8fd0::TES_RunCellTest(unsigned int aiOptions)
{
    bRunningCellTests = true;
    PlayerCharacter_1400f8fd0::PlayerCharacter_SetGodMode(true);

    unsigned __int64 uiStartTime = GetTickCount64();
    RunCellTestFunctor_1400f8fd0 func;
    func.m_uiTick = GetTickCount64();
    func.m_uiOptions = aiOptions;

    FormArray_1400f8fd0<TESWorldSpace_1400f8fd0*>& kArray = DAT_1458cf080->WorldSpaces;
    TESWorldSpace_1400f8fd0** pIter = kArray.begin();
    TESWorldSpace_1400f8fd0** pEnd = kArray.end();
    for (; pIter != pEnd; ++pIter) {
        if (*pIter && !RunCellTestFunctor_op_call(&func, *pIter))
            break;
    }

    DAT_1458cf080->TESDataHandler_SortInteriorCells();
    unsigned int uiCellCount = DAT_1458cf080->TESDataHandler_GetInteriorCellCount();
    for (unsigned int i = 0; i < uiCellCount; ++i)
        TES_TestCell(DAT_1458cf080->TESDataHandler_GetInteriorCellByIndex(i), aiOptions, uiStartTime);

    bRunningCellTests = false;
}
}   // namespace f4m_1400f8fd0
