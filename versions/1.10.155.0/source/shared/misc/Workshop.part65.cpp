#include "f4_common.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14020e250
// Workshop::ItemHasScrapComponents   workshop.cpp:5744
namespace f4m_14020e260 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSComponent: its scrap item at 0x98)
class BGSComponent : public TESForm
{
public:
    char cData2[0x98 - 0x1b];
    TESForm* pScrapItem;
};

// A component and its count.  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, 16 bytes)
struct ComponentEntry
{
    TESForm* pComponent;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (TESObjectMISC: its components at 0x158)
class TESObjectMISC : public TESForm
{
public:
    char cData2[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

// src: PC_PDB_2019 (TESObjectREFR: data.objectReference at 0xe0)
class TESObjectREFR
{
public:
    char cData[0xe0];
    TESForm* pObjectReference;
};

// The lambda of ItemHasScrapComponents: notes a component that can be scrapped into an item.
struct HasScrapComponentFunctor
{
    explicit HasScrapComponentFunctor(bool& arbResult) : rbResult(arbResult) {}
    HasScrapComponentFunctor(const HasScrapComponentFunctor& arOther) : rbResult(arOther.rbResult) {}

    BSContainer::ForEachResult operator()(const ComponentEntry& arEntry) const
    {
        const TESForm* pComponent = arEntry.pComponent;
        if (pComponent->cFormType == 8 && static_cast<const BGSComponent*>(pComponent)->pScrapItem)
            rbResult = true;
        return BSContainer::Continue;
    }

    bool& rbResult;
};

namespace Workshop
{
    bool ItemHasScrapComponents(const TESObjectREFR& arRef);
}

// Whether the reference's base object is a misc object with a component that scraps into an item.
// src: PC_PDB_2019 0x14020e260
bool Workshop::ItemHasScrapComponents(const TESObjectREFR& arRef)
{
    bool result = false;
    TESForm* pBase = arRef.pObjectReference;
    TESObjectMISC* pMisc = pBase && pBase->cFormType == 0x23 ? static_cast<TESObjectMISC*>(pBase) : 0;
    if (pMisc)
    {
        BSTArray<ComponentEntry>* pComponents = pMisc->pComponents;
        if (pComponents)
            pComponents->ForEach(HasScrapComponentFunctor(result));
    }
    return result;
}
}   // namespace f4m_14020e260

// @f4 0x14020e2e0
// <lambda_aef25697d67694155821533938e47ba6>::operator()   workshop.cpp:5753
namespace f4m_14020e2f0 {
bool lambda_aef25697_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value51 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
        if (!(value51 == 0)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value151) = 1;
        }
    }
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value211);
    return value261 == static_cast<uint8_t>(0);
}
}   // namespace f4m_14020e2f0

// @f4 0x14020e4c0
// Workshop::ItemCanBeMoved   workshop.cpp:5846
namespace f4m_14020e4d0 {
// Minimal game layouts used by this function.  src: PDB 1.10.155
struct TESBoundObject {
    char pad[0x14];
    unsigned int formID; // 0x14
};

struct OBJ_REFR {
    char pad[0x20];
    TESBoundObject* pObjectReference; // 0x20
};

class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char cFormType; // 0x1a
    char pad1[0xa5];
    OBJ_REFR data; // 0xc0
};

// A hash-table entry: the key and the next entry in the bucket chain.
struct ScatterEntry {
    unsigned int key; // 0x00
    char pad[4];
    ScatterEntry* next; // 0x08
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, unsigned int value, unsigned int seed);
}

void* ResolveExtraOrBaseReferenceData(const void* reference);

extern "C" unsigned DAT_1436dbd84;
extern "C" unsigned __int64 DAT_1436dbd90;
extern "C" unsigned __int64 DAT_1436dbda0;
extern "C" unsigned DAT_1436dbdb4;
extern "C" unsigned __int64 DAT_1436dbdc0;
extern "C" unsigned __int64 DAT_1436dbdd0;

namespace Workshop {

bool ItemHasScrapComponents(const TESObjectREFR& arItem);

static __forceinline bool InScrappableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(DAT_1436dbda0);
    ScatterEntry* entry = table ? &table[hash & (DAT_1436dbd84 - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(DAT_1436dbd90);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

static __forceinline bool InBuildableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(DAT_1436dbdd0);
    ScatterEntry* entry = table ? &table[hash & (DAT_1436dbdb4 - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(DAT_1436dbdc0);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

bool ItemCanBeMoved(TESObjectREFR& arItem) // src: PC_PDB_2019 0x14020e4d0
{
    TESObjectREFR* ref = (arItem.cFormType == 0x41) ? &arItem : nullptr;

    TESBoundObject* original = ref ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(&arItem))
                                   : arItem.data.pObjectReference;

    unsigned int formID = original->formID;

    return InScrappableMap(formID) || InBuildableMap(formID) || ItemHasScrapComponents(arItem);
}

} // namespace Workshop
}   // namespace f4m_14020e4d0

// @f4 0x14020ea90
// Workshop::IsMovingStackedItem   workshop.cpp:5960
namespace f4m_14020eaa0 {
template <uint32_t Bits, uint32_t Mask>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct StackedItemData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint32_t itemHandle;
    uint32_t field64;
    uint64_t field68;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern StackedItemData* Workshop_MovingStackedItemsA;
extern uint32_t DAT_1458e07c0;

static inline bool EqualHandle(RefHandle handle, uint32_t itemHandle)
{
    return itemHandle == (&handle.handle.handle)[0];
}

static inline uint32_t FindStackedItem(const RefHandle& arHandle)
{
    uint32_t count = DAT_1458e07c0;
    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFFu; ++i) {
        if (EqualHandle(arHandle, Workshop_MovingStackedItemsA[i].itemHandle)) {
            index = i;
        }
    }
    return index;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020eaa0
bool IsMovingStackedItem(TESObjectREFR& arItem)
{
    return FindStackedItem(arItem.GetHandle()) < 0xFFFFFFFFu;
}
}
}   // namespace f4m_14020eaa0

// @f4 0x14020ece0
// Workshop::CommitMovingStackedItems   workshop.cpp:6010
namespace f4m_14020ecf0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class NiTransform {
public:
  __declspec(align(16)) float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  char data[0x18];
};

class ExtraDataList {
public:
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList* spExtraList;
  bool HasGameFlag(unsigned bit) const {
    unsigned char flags = static_cast<unsigned char>(sInGameFormFlags >> bit);
    return (flags & 1) != 0;
  }
  void GetTransform(NiTransform&) const;
  void RegisterWithPrecomputedVisibility() const;
  void StoreRefAttachNodeInitialPosition();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T& object) : ptr(&object) { _InterlockedIncrement(&object.refCount); }
  void ReleaseHeld() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  T* begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return first;
  }
  T* end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  NiTransform childTransform;
  RefHandle hItem;
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern HeapArray<RefHandle> Workshop_MovingStackedWiresA;
class Actor : public TESObjectREFR {};
class DynamicNavmesh {
public:
  void UpdateNavmeshTransformsForObject(const TESObjectREFR* const, const NiTransform&, unsigned char);
};
extern DynamicNavmesh* DAT_1458e0ae8;
namespace Workshop {
struct ContextData;
class ExtraData : public BSExtraData {};
void MakeReferenceStatic(TESObjectREFR&);
void SetFurnitureUsed(TESObjectREFR&, bool);
unsigned char GetNavmeshLayer(TESObjectREFR* const);
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spItem;
  ItemMovedEvent(TESObjectREFR& workshop, TESObjectREFR& item) : spWorkshop(workshop), spItem(item) {}
};
}
template<class T> class BSTEventSource {
public:
  void Notify(const T&);
};
namespace Workshop {
template<class T> BSTEventSource<T>& QSource();
}
namespace PowerUtils { void UpdateMovingWirelessItem(TESObjectREFR&, Workshop::ExtraData&); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData*, TESObjectREFR&); }
extern void Workshop_DestroyItem(const Workshop::ContextData&, NiPointer<TESObjectREFR>&, bool, bool, bool);
namespace Workshop {
// src: PC_PDB_2019 0x14020ecf0
void CommitMovingStackedItems(const ContextData& arContext, TESObjectREFR& arWorkshop) {
  ExtraData* extra = static_cast<ExtraData*>(arWorkshop.spExtraList->GetByType(0xbf));
  for (BSTArrayIterator<MovingStackedItem> cursor(Workshop_MovingStackedItemsA.begin()), end(Workshop_MovingStackedItemsA.end()); cursor != end; ++cursor) {
    MovingStackedItem& item = *cursor;
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      TESObjectREFR* ref = spitemRef.ptr;
      MakeReferenceStatic(*ref);
      SetFurnitureUsed(*ref, false);
      Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
      if (!actor) {
        NiTransform parentXF;
        ref->GetTransform(parentXF);
        DynamicNavmesh* navmesh = DAT_1458e0ae8;
        navmesh->UpdateNavmeshTransformsForObject(ref, parentXF, GetNavmeshLayer(ref));
      }
      ref->RegisterWithPrecomputedVisibility();
      if (ref->HasGameFlag(2))
        ref->StoreRefAttachNodeInitialPosition();
      {
        ItemMovedEvent event(arWorkshop, *spitemRef);
        QSource<ItemMovedEvent>().Notify(event);
        event.spItem.ReleaseHeld();
        event.spWorkshop.ReleaseHeld();
      }
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(*spitemRef, *extra);
      spitemRef.ReleaseHeld();
    }
  }
  Workshop_MovingStackedItemsA.Clear();
  for (BSTArrayIterator<RefHandle> cursor(Workshop_MovingStackedWiresA.begin()), end(Workshop_MovingStackedWiresA.end()); cursor != end; ++cursor) {
    RefHandle& handle = *cursor;
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    TESObjectREFR* spline = spitem.ptr;
    if (spline) {
      spline->Enable(true);
      if (!SplineUtils::UpdateSpline(&arContext, *spline))
        Workshop_DestroyItem(arContext, spitem, true, false, true);
      spline->Release();
    }
  }
  Workshop_MovingStackedWiresA.Clear();
}
}
}   // namespace f4m_14020ecf0
