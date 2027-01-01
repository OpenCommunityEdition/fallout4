#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140202540
// <lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>::operator()   workshop.cpp:2620
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140202550 {
#define BSTARRAY_SPECIAL_MEMBERS

class ActorValue {
public:
  char values[0x340];
  ActorValueInfo *powerGenerated;
  char otherValues[0x408 - 0x348];
  ActorValueInfo *inputCount;
};
class ActorValueReader {
public:
  virtual ~ActorValueReader();
  virtual float GetActorValue(const ActorValueInfo &) const = 0;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const = 0;
  virtual float GetBaseActorValue(const ActorValueInfo &) const = 0;
};
struct PowerInputArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline PowerInputArray() throw() {}
  void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  void *BSTArray_scalar_deleting_destructor(unsigned);
};
struct VisitPowerInputs {
  TESObjectREFR *&owner;
  PowerInputArray *&inputs;
  VisitPowerInputs(TESObjectREFR *&refr, PowerInputArray *&array)
      : owner(refr), inputs(array) {}
};
struct InputMap {
  void *storagePolicy;
  unsigned tableData[6];
  void *entries;
  bool BSTScatterTableKernel_SetAt(void *, unsigned, TESObjectREFR *const &,
                     PowerInputArray *const &, struct IgnoreOldInputs &);
  void BSTScatterTableBase_Rehash();
};
struct IgnoreOldInputs {};
struct NetworkInputs {
  void *mapPolicy;
  InputMap inputs;
};
class WireSet;
struct ConnectionState {
  TESObjectREFR *&changedReference;
  const bool &interrupts;
  WireSet &disconnected;
};
struct PowerNode {
  unsigned formID;
};
struct CollectPowerNode {
  ConnectionState &state;
  void *generators;
  void *interrupted;
  NetworkInputs &network;
  unsigned operator()(const PowerNode &arNode) const;
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern ActorValue &BSTSingletonImplicit_QInstance();
extern bool PowerUtils_ItemInterruptsPower(TESObjectREFR &);
extern bool lambda_58352a7c_op_call(WireSet *, TESObjectREFR *);
extern unsigned AddUnique(void *, TESObjectREFR *const &);
extern bool BSTBTreePolicy_SetAtImpl(void *, TESObjectREFR *const &,
                          TESObjectREFR *const &);
extern void ExtraDataList_ForEachPowerLink(ExtraDataList *, const VisitPowerInputs &);
extern void BSCRC32_GenerateCRC(unsigned &, uint64_t, unsigned);
inline unsigned HashReference(TESObjectREFR *ref) {
  unsigned hash;
  BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(ref), 0);
  return hash;
}
inline float GeneratedPower(TESObjectREFR &ref) {
  ActorValueInfo *info = BSTSingletonImplicit_QInstance().powerGenerated;
  ActorValueReader &values =
      reinterpret_cast<ActorValueReader &>(static_cast<ActorValueOwner &>(ref));
  return values.GetBaseActorValue(*info);
}
inline float RequiredInputs(TESObjectREFR &ref) {
  ActorValueInfo *info = BSTSingletonImplicit_QInstance().inputCount;
  return ref.GetActorValue(*info);
}

// <lambda_ad2bacf630a3b2a6c2dc56862e4d85e3>::operator()
// src: PC_PDB_2019 0x140202550
unsigned CollectPowerNode::operator()(const PowerNode &arNode) const {
  TESObjectREFR *prefr =
      static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(arNode.formID));
  TESObjectREFR *found = prefr;
  if (found) {
    if (GeneratedPower(*found) > 0) {
      ConnectionState &changes = state;
      TESObjectREFR *source = prefr;
      bool interrupts =
          changes.changedReference &&
                  changes.changedReference->iFormID == source->iFormID
              ? changes.interrupts
              : PowerUtils_ItemInterruptsPower(*source);
      if (!interrupts && !lambda_58352a7c_op_call(&changes.disconnected, source))
        AddUnique(generators, prefr);
      else
        BSTBTreePolicy_SetAtImpl(interrupted, prefr, prefr);
    }
    TESObjectREFR *nodeRef = prefr;
    if (nodeRef && static_cast<int>(RequiredInputs(*nodeRef))) {
      PowerInputArray *pinputsA = new PowerInputArray;
      if (pinputsA) {
        ExtraDataList *extra = prefr->spExtraList.pPtr;
        ExtraDataList_ForEachPowerLink(extra, VisitPowerInputs(prefr, pinputsA));
        if (pinputsA->size) {
          InputMap &map = network.inputs;
          unsigned hash = HashReference(prefr);
          IgnoreOldInputs handler;
          while (
              !map.BSTScatterTableKernel_SetAt(map.entries, hash, prefr, pinputsA, handler))
            map.BSTScatterTableBase_Rehash();
        } else
          pinputsA->BSTArray_scalar_deleting_destructor(1);
      }
    }
  }
  return 1;
}
}   // namespace f4m_140202550
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140247bc0
// Workshop::RequestScrapCallback::OnAccept   workshop.cpp:8187
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140247bd0 {
enum EXTRA_FLAGS_ENUM { PowerConnection = 0x40 };
class ExtraDataList {
public:
  bool GetExtraFlag(EXTRA_FLAGS_ENUM) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  ExtraDataList &GetExtraList() const { return *spExtraList; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}

#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Clear() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
  ~BSTArray() throw() { Clear(); }
  static void operator delete(void *pointer) {
    MemoryManager::Instance().Deallocate(pointer, false);
  }
};
namespace ExamineConfirmMenu {
class ICallback {
public:
  virtual ~ICallback();
  virtual void OnAccept();
  unsigned uiRefCount;
};
} // namespace ExamineConfirmMenu
class Actor;
namespace Workshop {
struct ContextData {
  ContextData(const Actor &) throw();
  char context[48];
};
class PlacementItemData {
public:
  void Clear() throw();
};
class RequestScrapCallback : public ExamineConfirmMenu::ICallback {
public:
  virtual void OnAccept();
  ObjectRefHandle hScrapRef;
  BSTArray<BSTTuple<TESBoundObject *, unsigned>> *pRewardsA;
  const ContextData Context;
};
} // namespace Workshop
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern unsigned BSUntypedPointerHandle_hNull, Workshop_hPlacementItem;
extern bool Workshop_bActiveEdit, Workshop_bEditMode;
extern unsigned short Workshop_uiCurrentRow;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern Actor *pPlayer;
extern void BSFixedString_ctor(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class BSExtraData;
class TESObjectREFR;
extern bool TESForm_IsCreated(TESForm const *self) throw();
extern bool PowerUtils_ItemIsPowerConnection(class TESObjectREFR const &arRefr) throw();
extern class BSExtraData *TESObjectREFR_GetExtraData(TESObjectREFR const *self,
                                        unsigned char aType) throw();
extern void Workshop_CheckPowerConnection(void *arExtra,
                          class TESObjectREFR &arConnection) throw();
extern void Workshop_CancelActiveEdit(const void *arContext) throw();
extern void Workshop_ScrapReference(const void *arContext, void *arspScrapRef,
                          void *apRewardsA) throw();
extern class BSFixedString const &InterfaceStrings_QWorkshopMenu() throw();
extern void BSUIMessageData_SendUIStringMessage(class BSFixedString const &arMenuName, int aeType,
                          class BSFixedString const &arFixedString) throw();
extern void UIUtils_PlayMenuSound(char const *apSoundNameA) throw();
extern void *Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow,
                           unsigned int &auiColumn) throw();
extern bool Workshop_GetAvailableCount(unsigned int &auiTotalAvailable, unsigned int auiRow,
                          unsigned int auiColumn) throw();
extern void Workshop_ToggleEditMode(const void *arContext) throw();

// src: PC_PDB_2019 0x140247bd0
void Workshop::RequestScrapCallback::OnAccept() {
  NiPointer<TESObjectREFR> spscrapRef(hScrapRef);
  if (!spscrapRef.ptr)
    return;
  if (!TESForm_IsCreated(spscrapRef.ptr) && PowerUtils_ItemIsPowerConnection(*spscrapRef.ptr) &&
      !spscrapRef.ptr->GetExtraList().GetExtraFlag(PowerConnection)) {
    NiPointer<TESObjectREFR> spworkshop(Workshop_hCurrentWorkshop);
    if (spworkshop.ptr) {
      BSExtraData *extra = TESObjectREFR_GetExtraData(spworkshop.ptr, 0xbf);
      if (extra)
        Workshop_CheckPowerConnection(extra, *spscrapRef.ptr);
    }
  }
  if (Workshop_hPlacementItem != BSUntypedPointerHandle_hNull && Workshop_bActiveEdit)
    Workshop_CancelActiveEdit(&Context);
  Workshop_ScrapReference(&Context, &spscrapRef, pRewardsA);
  if (pRewardsA) {
    pRewardsA->Clear();
    delete pRewardsA;
  }
  BSFixedString strItemScrapped;
  BSFixedString_ctor(&strItemScrapped, "ItemScrapped");
  BSUIMessageData_SendUIStringMessage(InterfaceStrings_QWorkshopMenu(), 6, strItemScrapped);
  UIUtils_PlayMenuSound("UIWorkshopModeItemScrapGeneric");
  if (Workshop_bActiveEdit) {
    Workshop_CurrentPlacementItemData.Clear();
    Workshop_bEditMode = false;
    Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
    Workshop_bActiveEdit = false;
  }
  unsigned column = 0, total = 0;
  if (Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column) &&
      Workshop_GetAvailableCount(total, Workshop_uiCurrentRow, column) && total &&
      !(Workshop_hPlacementItem != BSUntypedPointerHandle_hNull && Workshop_bActiveEdit)) {
    ContextData workshopContext(*pPlayer);
    Workshop_ToggleEditMode(&workshopContext);
  }
  BSFixedString_dtor(&strItemScrapped);
}
}   // namespace f4m_140247bd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
