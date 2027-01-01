#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x1401d2f30
// GridCellArray::Detach   gridcell.cpp:248
namespace f4m_1401d2f40 {
class TESObjectCELL { char cellData[0x44]; public: unsigned char cCellState; };
extern void BSSpinLock_Lock(BSSpinLock *self, char const * __formal);
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void * arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize);
extern bool RemoveFirstEqual(void * arArray, class TESObjectCELL * const & arValue);
extern void TESObjectCELL_Detach(TESObjectCELL *self, bool abDetachHavok, bool abDetachingDuringCellUnload);

struct GridCell { TESObjectCELL* pCell; };
class GridCellArray;
struct GridMethods {
    void (*operations[6])();
    void (*ClearTileExtraPair)(GridCellArray*, unsigned, unsigned);
};
class GridArray {
protected:
    GridMethods* methods;
    int centerX, centerY;
    unsigned gridSize;
};
template<class T> struct GridQueue {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    unsigned Find(const T& item) const {
        unsigned found = ~0u;
        for (unsigned i = 0; i < array.size && found == ~0u; ++i)
            if (static_cast<T*>(allocator.data)[i].cell == item.cell)
                found = i;
        return found;
    }
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned index = BSTArrayBase_AddUninitialized(&array, &functor, allocator.capacity, sizeof(T));
        if (index != ~0u) new (static_cast<T*>(allocator.data) + index) T(item);
    }
};
class GridCellArray : public GridArray {
    struct QueuedAttach { TESObjectCELL* cell; };
    struct QueuedDetach { TESObjectCELL* cell; unsigned flags; };
    GridCell* pGridCellA;
    unsigned CellAttachDetachQueueDisabled;
    GridQueue<QueuedAttach> QueuedAttachA;
    GridQueue<QueuedDetach> QueuedDetachA;
    unsigned GetGridDimension() const { return gridSize; }
    GridCell* Get(unsigned x, unsigned y) const {
        unsigned dimension = GetGridDimension();
        if (x >= dimension || y >= dimension) return nullptr;
        return &pGridCellA[GetGridDimension() * x + y];
    }
public:
    void Detach(unsigned, unsigned);
};
extern bool DAT_1436d9b78;
extern BSSpinLock DAT_1458d5560;

// src: PC_PDB_2019 0x1401d2f40
void GridCellArray::Detach(unsigned aiX, unsigned aiY)
{
    GridCell* gridCell = Get(aiX, aiY);
    if (gridCell->pCell) {
        if (DAT_1436d9b78 && !CellAttachDetachQueueDisabled) {
            BSAutoLock<BSSpinLock> guard(DAT_1458d5560);
            if (gridCell->pCell->cCellState == 8) {
                QueuedDetach item = { gridCell->pCell, 0 };
                if (QueuedDetachA.Find(item) == ~0u)
                    QueuedDetachA.Add(item);
            } else {
                RemoveFirstEqual(&QueuedAttachA, gridCell->pCell);
            }
        } else {
            TESObjectCELL_Detach(gridCell->pCell, true, false);
        }
        methods->ClearTileExtraPair(this, aiX, aiY);
    }
}
}   // namespace f4m_1401d2f40

// @f4 0x1401d3220
// GridCellArray::AttachAllLand3D   gridcell.cpp:314
namespace f4m_1401d3230 {
// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_LAND = 105  // src: reasoned name
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

class TESObjectLAND;

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1403b1530
    TESObjectLAND* GetLand();

    // src: PC_PDB_2019 0x1403b49c0
    void SetupCellHfCollision();
};

// Land data of a cell.  src: RTTI
class TESObjectLAND {
public:
    // src: PC_PDB_2019 0x1403a18f0
    void Attach3D(bool attach);
};

// One slot of a grid.  src: PC_PDB_2019 (struct name)
struct GridCell {
    TESObjectCELL* cell;  // src: reasoned name
};

// A grid of items centred on a point.  src: RTTI
class GridArray {
public:
    virtual ~GridArray();

    uint64_t unk08;
    uint32_t length;  // src: reasoned name
};

// The grid of loaded cells.  src: RTTI
class GridCellArray : public GridArray {
public:
    // src: PC_PDB_2019 0x1401d2d00
    GridCell* Get(uint32_t x, uint32_t y) const
    {
        if (x < length && y < length) {
            return &cells[x * length + y];
        }
        return 0;
    }

    void AttachAllLand3D();

    GridCell* cells;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    bool landAttached;  // src: reasoned name
};

// src: PC_PDB_2019 0x1401d3230
void GridCellArray::AttachAllLand3D()
{
    if (!landAttached) {
        AutoMemContext memContext(MC_LAND, true, 0, 0);
        uint32_t size = length;
        for (uint32_t x = 0; x < size; ++x) {
            for (uint32_t y = 0; y < size; ++y) {
                GridCell* gridCell = Get(x, y);
                if (gridCell && gridCell->cell) {
                    gridCell->cell->GetLand()->Attach3D(true);
                    gridCell->cell->SetupCellHfCollision();
                }
            }
        }
        landAttached = true;
    }
}
}   // namespace f4m_1401d3230

// @f4 0x1401d3420
// GridCellArray::AttachToWorld   gridcell.cpp:379
namespace f4m_1401d3430 {
class TESObjectCELL {
  char cellData[0x44];

public:
  unsigned char cCellState;
};
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);

struct GridCell {
  TESObjectCELL *pCell;
};
class NiNode;
class TESObjectLAND;
class GridCellArray;
struct GridMethods {
  void (*operations[6])();
  void (*ClearTileExtraPair)(GridCellArray *, unsigned, unsigned);
};
class GridArray {
protected:
  GridMethods *methods;
  int centerX, centerY;
  unsigned gridSize;
};
template <class T> struct GridQueue {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  unsigned Find(const T &item) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < array.size && found == ~0u; ++i)
      if (static_cast<T *>(allocator.data)[i].cell == item.cell)
        found = i;
    return found;
  }
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned index =
        BSTArrayBase_AddUninitialized(&array, &functor, allocator.capacity, sizeof(T));
    if (index != ~0u)
      new (static_cast<T *>(allocator.data) + index) T(item);
  }
};
class GridCellArray : public GridArray {
  struct QueuedAttach {
    TESObjectCELL *cell;
    unsigned flags;
  };
  struct QueuedDetach {
    TESObjectCELL *cell;
    unsigned flags;
  };
  GridCell *pGridCellA;
  unsigned CellAttachDetachQueueDisabled;
  GridQueue<QueuedAttach> QueuedAttachA;
  GridQueue<QueuedDetach> QueuedDetachA;
  unsigned GetGridDimension() const { return gridSize; }
  GridCell *Get(unsigned x, unsigned y) const {
    unsigned dimension = GetGridDimension();
    if (x >= dimension || y >= dimension)
      return nullptr;
    return &pGridCellA[GetGridDimension() * x + y];
  }

public:
  void AttachToWorld(NiNode *, unsigned, unsigned);
};
extern bool DAT_1436d9b78;
extern BSSpinLock DAT_1458d5560;

extern class NiNode *TESObjectCELL_Load3D(TESObjectCELL *self);
extern void TESObjectCELL_LoadAndAttachVisibilityData(TESObjectCELL *self);
extern class TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern void TESObjectLAND_Attach3D(TESObjectLAND *self, bool abCreateHavokData);
extern bool RemoveFirstEqual_2(void *arArray, void *arValue);
extern void TESObjectCELL_AttachToWorld(TESObjectCELL *self, class NiNode *apRoot);

// src: PC_PDB_2019 0x1401d3430
void GridCellArray::AttachToWorld(NiNode *apRoot, unsigned aiX, unsigned aiY) {
  GridCell *gridCell = Get(aiX, aiY);
  if (gridCell->pCell) {
    if (DAT_1436d9b78 && !CellAttachDetachQueueDisabled) {
      BSAutoLock<BSSpinLock> guard(DAT_1458d5560);
      if (gridCell->pCell->cCellState != 8) {
        QueuedAttach item = {gridCell->pCell, 0};
        if (QueuedAttachA.Find(item) == ~0u)
          QueuedAttachA.Add(item);
        TESObjectCELL_Load3D(gridCell->pCell);
        TESObjectCELL_LoadAndAttachVisibilityData(gridCell->pCell);
        TESObjectLAND_Attach3D(TESObjectCELL_GetLand(gridCell->pCell), true);
        gridCell->pCell->cCellState = 6;
      } else {
        QueuedDetach item = {gridCell->pCell, 0};
        RemoveFirstEqual_2(&QueuedDetachA, &item);
      }
    } else {
      TESObjectCELL_AttachToWorld(gridCell->pCell, apRoot);
    }
  }
}
}   // namespace f4m_1401d3430

// @f4 0x1401d38d0
// GridCellArray::PerformQueuedCellAttachDetach   gridcell.cpp:618
namespace f4m_1401d38e0 {
class NiNode;
class TES {
public:
    char gridState[0x20];
    NiNode* pObjRoot;
    void UpdateLoadedAreaBound(bool);
};
extern TES* tes_f;
extern unsigned char DAT_1436d9b90, DAT_1436d9ba8;
extern BSSpinLock DAT_1458d5560;
class TESObjectCELL : public TESForm {
public:
    void Detach(bool, bool);
    void AttachToWorld(NiNode*);
    void AttachModels(bool);
    void RegisterCombinedObjectVisibility();
    void DetachHavokForActors();
    void DetachHavokForReferences();
    void DetachCombinedObjectArt();
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct IteratorBase { ~IteratorBase() {} };
    struct iterator : IteratorBase {
        T* pItem;
        iterator(T* item) : pItem(item) {}
        T& operator*() const { return *pItem; }
        bool operator!=(const iterator& other) const { return pItem != other.pItem; }
        iterator& operator++() { ++pItem; return *this; }
    };
    T* entries() const { return static_cast<T*>(data); }
    iterator begin() const { return size == 0 ? 0 : entries(); }
    iterator end() const { return size == 0 ? 0 : entries() + size; }
    void Clear() { if (data) { Deallocate(); size = 0; } }
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};
class GridCellArray {
public:
    class QueuedAttach {
    public:
        TESObjectCELL* pCell;
        unsigned eState;
    };
    class QueuedDetach {
    public:
        TESObjectCELL* pCell;
        unsigned eState;
    };
    char gridState[0x18];
    void* pGridCellA;
    unsigned CellAttachDetachQueueDisabled;
    BSTArray<QueuedAttach, BSTArrayHeapAllocator> QueuedAttachA;
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
    NiPoint3 WorldCenter;
    bool bLandAttached;
    void PerformQueuedCellAttachDetach(bool);
};

// src: PC_PDB_2019 0x1401d38e0
void GridCellArray::PerformQueuedCellAttachDetach(bool abAll) {
    if (!QueuedDetachA.size && !QueuedAttachA.size) return;
    BSAutoLock<BSSpinLock> lock(DAT_1458d5560);
    if (abAll) {
        for (QueuedDetach& item : QueuedDetachA)
            item.pCell->Detach(true, false);
        QueuedDetachA.Clear();
        for (QueuedAttach& item : QueuedAttachA) {
            TESObjectCELL* cell = item.pCell;
            cell->AttachToWorld(tes_f->pObjRoot);
            cell->AttachModels(true);
            cell->RegisterCombinedObjectVisibility();
        }
        QueuedAttachA.Clear();
    } else if (QueuedAttachA.size) {
        if (DAT_1436d9b90 == 1) {
            QueuedAttach& item = QueuedAttachA.entries()[0];
            switch (item.eState) {
            case 0:
                item.pCell->AttachToWorld(tes_f->pObjRoot);
                item.eState = 1;
                break;
            case 1:
                item.pCell->AttachModels(true);
                item.eState = 2;
                break;
            case 2:
                item.pCell->RegisterCombinedObjectVisibility();
                item.eState = 3;
                QueuedAttachA.Remove(0, 1);
                break;
            }
        } else {
            TESObjectCELL* cell = QueuedAttachA.entries()[0].pCell;
            cell->AttachToWorld(tes_f->pObjRoot);
            cell->AttachModels(true);
            cell->RegisterCombinedObjectVisibility();
            QueuedAttachA.Remove(0, 1);
        }
    } else if (QueuedDetachA.size) {
        if (DAT_1436d9ba8 == 1) {
            QueuedDetach& item = QueuedDetachA.entries()[0];
            switch (item.eState) {
            case 0:
                item.pCell->DetachHavokForActors();
                item.eState = 1;
                break;
            case 1:
                item.pCell->DetachHavokForReferences();
                item.eState = 2;
                break;
            case 2:
                item.pCell->DetachCombinedObjectArt();
                item.eState = 3;
                break;
            case 3:
                item.pCell->Detach(true, false);
                QueuedDetachA.Remove(0, 1);
                break;
            }
        } else {
            QueuedDetachA.entries()[0].pCell->Detach(true, false);
            QueuedDetachA.Remove(0, 1);
        }
    }
    tes_f->UpdateLoadedAreaBound(true);
}
}   // namespace f4m_1401d38e0

// @f4 0x1429b2180
// `dynamic initializer for 'bProgressiveCellAttach''   gridcell.cpp:44
namespace f4m_1429b2190 {
// src: PC_PDB_2019 0x1429b2190: bProgressiveCellAttach. One definition, two functions: its dynamic initializer 0x1429b2190 and its atexit
// destructor 0x142b5a930.
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
}   // namespace f4m_1429b2190

// @f4 0x1429b21e0
// `dynamic initializer for 'bProgressiveCellDetach''   gridcell.cpp:45
namespace f4m_1429b21f0 {
// src: PC_PDB_2019 0x1429b21f0: bProgressiveCellDetach. One definition, two functions: its dynamic initializer 0x1429b21f0 and its atexit
// destructor 0x142b5a970.
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);
}   // namespace f4m_1429b21f0

// @f4 0x1429b22c0
// `dynamic initializer for 'uGridsToLoad''   gridcell.cpp:40
namespace f4m_1429b22d0 {
// src: PC_PDB_2019 0x1429b22d0: uGridsToLoad. One definition, two functions: its dynamic initializer 0x1429b22d0 and its atexit
// destructor 0x142b5a9f0.
SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
}   // namespace f4m_1429b22d0

// @f4 0x142b5a920
// `dynamic atexit destructor for 'bProgressiveCellAttach''
namespace f4m_142b5a930 {
// src: PC_PDB_2019 0x1429b2190: bProgressiveCellAttach. One definition, two functions: its dynamic initializer 0x1429b2190 and its atexit
// destructor 0x142b5a930.
SettingT<INISettingCollection> bProgressiveCellAttach("bProgressiveCellAttach:General", false);
}   // namespace f4m_142b5a930

// @f4 0x142b5a960
// `dynamic atexit destructor for 'bProgressiveCellDetach''
namespace f4m_142b5a970 {
// src: PC_PDB_2019 0x1429b21f0: bProgressiveCellDetach. One definition, two functions: its dynamic initializer 0x1429b21f0 and its atexit
// destructor 0x142b5a970.
SettingT<INISettingCollection> bProgressiveCellDetach("bProgressiveCellDetach:General", false);
}   // namespace f4m_142b5a970

// @f4 0x142b5a9e0
// `dynamic atexit destructor for 'uGridsToLoad''
namespace f4m_142b5a9f0 {
// src: PC_PDB_2019 0x1429b22d0: uGridsToLoad. One definition, two functions: its dynamic initializer 0x1429b22d0 and its atexit
// destructor 0x142b5a9f0.
SettingT<INIPrefSettingCollection> uGridsToLoad("uGridsToLoad:General", 5u);
}   // namespace f4m_142b5a9f0
