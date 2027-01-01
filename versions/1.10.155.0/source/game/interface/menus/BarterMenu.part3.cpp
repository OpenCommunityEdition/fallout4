#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>

// @f4 0x140af9810
// BarterMenuTentativeInventoryUIInterface::AddEntry   bartermenu.cpp:210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140af9820 {
#define BSTARRAY_SPECIAL_MEMBERS
class TESObjectREFR;
class TESBoundObject;
template <int I, int A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &rhs) { iBits = rhs.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &) const;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char stackState[0x18];
    ExtraDataList *spExtra;
  };
  const Stack *GetStackAt(unsigned) const;
};
class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const;
};
extern BGSInventoryInterface *DAT_1458d4980;
class InventoryInterface {
public:
  class Handle {
  public:
    Handle(ObjectHandle, TESBoundObject *);
    Handle(const Handle &rhs) { InventoryInterface_Handle_ctor(rhs); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor(const Handle &);
    void InventoryInterface_Handle_dtor();
    unsigned uiID;
  };
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    unsigned short internal[4];
    unsigned short *heap;
  } Buffer;
  void Deallocate();
  unsigned short *GetData() {
    return uiUsingInternalBuffer ? Buffer.internal : Buffer.heap;
  }
  BSTSmallArrayHeapAllocatorCore() {
    uiAllocSize = 0;
    uiUsingInternalBuffer = 1;
  }
};
class StackIndices : public BSTSmallArrayHeapAllocatorCore,
                     public BSTArrayBase {
public:
  StackIndices() {}
  StackIndices(const StackIndices &rhs) { rhs.BSTArray_CopyTo(*this); }
  bool BSTArray_CopyTo(StackIndices &) const;
  ~StackIndices() {
    if (GetData()) {
      Deallocate();
      size = 0;
    }
  }
};
class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  StackIndices usStackIndexA;
  void AddStackID(unsigned);
  InventoryUserUIInterfaceEntry(ObjectHandle &owner, TESBoundObject *object,
                                unsigned stackID)
      : hInvHandle(owner, object) {
    AddStackID(stackID);
  }
};
class ContainerMenuBase {
public:
  class ItemSorter {
  public:
    int operator()(const InventoryUserUIInterfaceEntry &,
                   const InventoryUserUIInterfaceEntry &) const;
  };
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void SortedInsert(const T &newEntry,
                                  ContainerMenuBase::ItemSorter &arSorter) {
    unsigned index = ~0u;
    if (size == 0) {
      index = 0;
    } else {
      int low = 0, high = int(size) - 1;
      while (low <= high && index == ~0u) {
        int mid = low + ((high - low) >> 1);
        int cmp = arSorter(newEntry, (*this)[unsigned(mid)]);
        if (cmp > 0)
          low = mid + 1;
        else if (cmp < 0)
          high = mid - 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = low;
    }
    if (index != ~0u)
      Insert(index, newEntry);
  }
  void Insert(unsigned index, const T &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (InsertUninitialized(functor, data, capacity, index, sizeof(T)))
      new (&(*this)[index]) T(value);
  }
};
class InventoryUserUIInterface {
public:
  char interfaceState[0x60];
  BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
      StackedEntriesA;
  bool bEntriesInvalid;
};
class BarterMenuTentativeInventoryUIInterface
    : public InventoryUserUIInterface {
public:
  void AddEntry(const BGSInventoryItem &, ObjectHandle, TESBoundObject *,
                unsigned, ContainerMenuBase::ItemSorter &) throw();
};

// src: PC_PDB_2019 0x140af9820
void BarterMenuTentativeInventoryUIInterface::AddEntry(
    const BGSInventoryItem &arItem, ObjectHandle ahRealOwnerRef,
    TESBoundObject *apObj, unsigned aStackID,
    ContainerMenuBase::ItemSorter &arSorter) throw() {
  bool found = false;
  const BGSInventoryItem::Stack *stack = arItem.GetStackAt(aStackID);
  for (InventoryUserUIInterfaceEntry &entry : StackedEntriesA) {
    const BGSInventoryItem *item =
        DAT_1458d4980->RequestInventoryItem(entry.hInvHandle.uiID);
    const BGSInventoryItem::Stack *existing =
        item->GetStackAt(entry.usStackIndexA.GetData()[0]);
    if (existing && item == &arItem &&
        !existing->spExtra->CompareListForUI(*stack->spExtra)) {
      found = true;
      entry.AddStackID(aStackID);
    }
  }
  if (!found) {
    InventoryUserUIInterfaceEntry newEntry(ahRealOwnerRef, apObj, aStackID);
    StackedEntriesA.SortedInsert(newEntry, arSorter);
  }
  bEntriesInvalid = false;
}
}   // namespace f4m_140af9820
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
