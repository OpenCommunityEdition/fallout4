// @f4 0x1403acd30
// TESObjectCELL::~TESObjectCELL   tesobjectcell.cpp:1078
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

inline BaseFormComponent::~BaseFormComponent() {}
class BSFixedStringCS : public BSFixedString {
public:
  ~BSFixedStringCS();
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedStringCS cFullName;
};
class TESObjectCELL;
class GridCellArray {
public:
  void ReleaseCell(TESObjectCELL *);
};
struct TES {
  char state[0x18];
  GridCellArray *pGridCellA;
};
struct TESDataHandler {
  char state[0x100d];
  bool bClearingData;
};
struct CellGrassData;
class TESRegionList {
public:
  virtual ~TESRegionList();
  void Clear();
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};
class ExtraDataList {
public:
  long refCount;
  BSTArray<CellGrassData *> *GetGrassHandleArray(bool);
  void ClearGrassHandleArray();
  TESRegionList *GetRegionList();
};
class BGSGrassManager {
public:
  void RemoveCellGrass(TESObjectCELL &);
};
class TESWorldSpace {
public:
  void ReleaseCell(TESObjectCELL *);
};
class TESObjectLAND : public TESForm {};
class NavMesh;
template <class T> class NiPointer {
  T *ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  T *ptr;
};
class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>> {
public:
  void ClearAllMeshes();
};
class AutoWater {
public:
  virtual ~AutoWater();
  long refCount;
};
struct WaterUpdateSet {
  void *allocator;
  char table[40];
};
struct EntryQueue {
  void BSResource_EntryQueue_Push(void *);
  void *links[3];
};
struct VisibilityDB {
  char database[0x2700];
  struct {
    EntryQueue Buckets[32];
    volatile unsigned uiStep;
    void Push(void *entry, unsigned delay) {
      delay += uiStep;
      delay &= 31;
      Buckets[delay].BSResource_EntryQueue_Push(entry);
    }
  } ReleaseQueueData;
};
struct TESWaterSystem {
  char state[0x110];
  TESObjectCELL *pCell;
};
extern TESDataHandler *DAT_1458cf080;
extern TES *tes_f;
extern BGSGrassManager *DAT_1458d0a98;
extern TESObjectCELL *pLastCheckedPointCell;
extern TESWaterSystem *DAT_1458d0ab0;
extern VisibilityDB *DAT_145975e20;
extern __declspec(thread) unsigned etMemContextS;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

extern void BSTScatterTableBase_dtor(void *);
extern void ExtraDataList_dtor(ExtraDataList *);
struct CellExtraListPtr {
  ExtraDataList *ptr;
  ExtraDataList *operator->() const { return ptr; }
  ~CellExtraListPtr() {
    ExtraDataList *list = ptr;
    if (list && !_InterlockedDecrement(&list->refCount)) {
      ExtraDataList_dtor(list);
      MemoryManager::Instance().Deallocate(list, false);
    }
  }
};
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned category) : saved(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
class TESObjectCELL : public TESForm, public TESFullName {
public:
  ~TESObjectCELL();
  void ClearData();
  void ClearPortalGraph();
  bool HasFormFlag(unsigned n) const { return (iFormFlags >> n) & 1; }
  void ClearRefList();

private:
  void FreeLoadedData();

public:
  BSSpinLock GrassCreateLock, GrassTaskLock;
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  CellExtraListPtr spExtraList;
  void *pCellData;
  TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  BSTArray<NiPointer<TESObjectREFR>> ReferencesA;
  AutoWater *spAutoWater;
  WaterUpdateSet WaterSet;
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  void *pLoadedData;
  void *pLightingTemplate;
  void *hVisibilityData;
};

// src: PC_PDB_2019 0x1403acd40
TESObjectCELL::~TESObjectCELL() {
  {
    MemoryContext context(103);
    if (!(sCellFlags & 1) && !DAT_1458cf080->bClearingData)
      tes_f->pGridCellA->ReleaseCell(this);
    ClearPortalGraph();
    BSTArray<CellGrassData *> *grass = spExtraList->GetGrassHandleArray(false);
    if (grass && grass->size) {
      DAT_1458d0a98->RemoveCellGrass(*this);
      spExtraList->ClearGrassHandleArray();
    }
    if (!HasFormFlag(14)) {
      ClearRefList();
      if (pCellLand) {
        delete pCellLand;
        pCellLand = 0;
      }
      if (NavMeshArray *meshes = pNavMeshes) {
        meshes->ClearAllMeshes();
        meshes->~NavMeshArray();
        MemoryManager::Instance().Deallocate(meshes, false);
        pNavMeshes = 0;
      }
      if (TESRegionList *regions = spExtraList->GetRegionList()) {
        regions->Clear();
        delete regions;
      }
    }
    if (!DAT_1458cf080->bClearingData && !(sCellFlags & 1) && pWorldSpace)
      pWorldSpace->ReleaseCell(this);
    FreeLoadedData();
    pLastCheckedPointCell = (this == pLastCheckedPointCell) ? 0 : pLastCheckedPointCell;
    if (DAT_1458d0ab0->pCell == this)
      DAT_1458d0ab0->pCell = 0;
    ClearData();
  }
  if (void *entry = hVisibilityData) {
    VisibilityDB *db = DAT_145975e20;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
      db->ReleaseQueueData.Push(entry, 31);
  }
  BSTScatterTableBase_dtor(WaterSet.table);
  AutoWater *water = spAutoWater;
  if (water && !_InterlockedDecrement(&water->refCount))
    delete water;
}
