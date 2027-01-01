#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x140ebe290
// PlayerCharacter::PreloadLinkedAreas   playercharacter.cpp:3611
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_140ebe2a0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class TESObjectREFR;
class TESWorldSpace;
class ExteriorCellLoader;
struct TES {
  char grids[0x58];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL **pInteriorBuffer;
  char loadingState[0xc5 - 0x68];
  bool bRunningCellTests, bRunningCellTests2;
};
class PlayerCharacter {
  char referenceData[0xb8];
  TESObjectCELL *pParentCell;
  char playerData[0xe00 - 0xc0];
  unsigned char playerFlags;

protected:
  void PreloadLinkedAreas() throw();
};
struct BSReadWriteLock {
  unsigned state[2];
};
struct LoadedReferenceMap {
  BSReadWriteLock Lock;
  struct {
    void *allocator;
    char table;
  } ReferenceMap;
};
struct BGSLoadedReferenceCollection {
  char lists[0x150];
  LoadedReferenceMap TeleportDoorMap;
};
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern TES *tes_f;
extern ExteriorCellLoader *pExteriorCellLoader;
extern bool DAT_143795c18;
extern float DAT_143795c00;
extern unsigned LoadedReferenceMap_GetCount(LoadedReferenceMap *) throw();
extern void BSReadWriteLock_LockForRead(void *) throw();
extern void BSReadWriteLock_UnlockRead(void *) throw();
extern unsigned TES_GetInteriorBufferSize(const TES *) throw();
extern void TES_RemoveCellFromInteriorBuffer(TES *, TESObjectCELL *) throw();
extern TESWorldSpace *TES_GetWorldSpace(const TES *) throw();
extern void ExteriorCellLoader_CancelAllCellLoads(ExteriorCellLoader *) throw();
extern bool TES_ClearOldestBufferedCell(TES *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray(unsigned capacity) {
    BSTArrayBase_ctor(this);
    struct Functor {
      const void **vtable;
      BSScrapArrayAllocator *allocator;
    };
    Functor allocator = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, &allocator, capacity, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  struct IteratorBase {};
  struct Iterator : IteratorBase {
    T *p;
    explicit Iterator(T *cursor) : p(cursor) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() { return Iterator(empty() ? 0 : static_cast<T *>(data)); }
  Iterator end() {
    return Iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
  int Find(T value) {
    int found = -1;
    unsigned i = 0;
    if (size) {
      T *items = static_cast<T *>(data);
      for (; i < size && found == -1; ++i, ++items)
        if (*items == value)
          found = i;
    }
    return found;
  }
};
struct CollectDoors {
  float &fmaxdistsq;
  BSScrapArray<TESObjectREFR *> &doorA;
};
struct HandleCell {
  BSScrapArray<TESObjectCELL *> &cellA;
  unsigned &uiintindex;
  unsigned &uimaxints;
};
struct HandleDoor {
  bool &bqueuedexterior;
  HandleCell &handleCellFunc;
};
extern void BSTScatterTableBase_ForEachImpl(void *, CollectDoors &) throw();
extern void lambda_419f76bc_op_call(HandleCell *, TESObjectCELL *) throw();
extern int lambda_c4e693f9_op_call(HandleDoor *, TESObjectREFR *) throw();

// src: PC_PDB_2019 0x140ebe2a0
void PlayerCharacter::PreloadLinkedAreas() throw() {
  if (!DAT_143795c18 || (playerFlags & 0x10) || !pParentCell ||
      pParentCell->TestFlag(4) || tes_f->bRunningCellTests ||
      tes_f->bRunningCellTests2)
    return;
  LoadedReferenceMap &doors = pLoadedReferenceCollection->TeleportDoorMap;
  bool foundDoors = false;
  unsigned count = LoadedReferenceMap_GetCount(&doors);
  if (count) {
    BSScrapArray<TESObjectREFR *> doorA(count);
    float fmaxdistsq = DAT_143795c00 * DAT_143795c00;
    {
      CollectDoors collect = {fmaxdistsq, doorA};
      LoadedReferenceMap *lock = &doors;
      BSReadWriteLock_LockForRead(lock);
      BSTScatterTableBase_ForEachImpl(&doors.ReferenceMap.table, collect);
      if (lock)
        BSReadWriteLock_UnlockRead(lock);
    }
    if (doorA.size) {
      foundDoors = true;
      bool bqueuedexterior = !tes_f->pInteriorCell;
      unsigned uimaxints = TES_GetInteriorBufferSize(tes_f);
      unsigned uiintindex = 0;
      BSScrapArray<TESObjectCELL *> cellA(uimaxints);
      HandleCell handleCellFunc = {cellA, uiintindex, uimaxints};
      lambda_419f76bc_op_call(&handleCellFunc, tes_f->pInteriorCell);
      {
        HandleDoor handleDoor = {bqueuedexterior, handleCellFunc};
        for (auto it = doorA.begin(), last = doorA.end(); it != last; ++it)
          if (lambda_c4e693f9_op_call(&handleDoor, *it) != 1)
            break;
      }
      if (uiintindex < uimaxints) {
        for (unsigned i = 0; i < uimaxints; ++i) {
          TESObjectCELL *cell = tes_f->pInteriorBuffer[i];
          if (cell && cellA.Find(cell) == -1) {
            TES_RemoveCellFromInteriorBuffer(tes_f, cell);
            --i;
          }
        }
      }
    }
  }
  if (!foundDoors) {
    if (tes_f->pInteriorCell && TES_GetWorldSpace(tes_f)) {
      ExteriorCellLoader_CancelAllCellLoads(pExteriorCellLoader);
      TES_ClearOldestBufferedCell(tes_f);
    }
    unsigned i = 0;
    while (TESObjectCELL *cell = tes_f->pInteriorBuffer[i]) {
      if (cell != tes_f->pInteriorCell)
        TES_RemoveCellFromInteriorBuffer(tes_f, cell);
      else
        ++i;
    }
  }
}
}   // namespace f4m_140ebe2a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
