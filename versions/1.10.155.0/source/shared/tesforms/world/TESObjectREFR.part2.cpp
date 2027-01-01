#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <stdint.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "ENUM_FORM_ID.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSExtraData.h"
#include <float.h>
#include "TESObjectREFR.h"
#include <type_traits>
#include <utility>

// @f4 0x1403eb940
// TESObjectREFR::Predestroy   tesobjectrefr.cpp:634
namespace f4m_1403eb950 {
class TESObjectCELL;
class TESActorBase;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class ExtraDataList;
class TESObjectREFR;
class ProcessLists {
public:
  void ReferDestructorNullOut(TESObjectREFR*);
  void NullOutTargetRef(TESObjectREFR*, bool);
  void NullOutActorInCrimeList(TESObjectREFR*);
  void RemoveReferenceMuzzleFlash(TESObjectREFR*);
};
class NavMeshObstacleManager {
public:
  void RemoveObstacleForReference(TESObjectREFR*);
  void OnDoorRemove(TESObjectREFR*);
};
class PlayerCharacter { public: void RemoveAllActionsForObject(TESObjectREFR*); };
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
struct REF_ACTIVATE_DATA { Handle hRef; float fDelay; };
typedef BSSimpleList<REF_ACTIVATE_DATA*> ActivateList;
class ExtraDataList {
public:
  ActivateList* GetActivateParentList() const;
  ActivateList* GetActivateRefChildren();
  void CleanUpLinkedRefs(TESObjectREFR*, bool);
  void RemoveActivateRefChild(TESObjectREFR*);
  void RemoveActivateParent(TESObjectREFR*);
  TESActorBase* GetLevCreaOriginalBase() const;
  TESObjectCELL* GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL*);
};
class BSDoorHavokController { public: static void ReleaseDoor(TESObjectREFR*); };
class Script { public: static void RemoveDelayedScriptActionReference(TESObjectREFR*); };
class BGSDestructibleObjectForm { public: static void RemoveDestructibleObject(TESObjectREFR*); };
class RefrInteraction { public: static void ClearAllInteractions(TESObjectREFR&); };
extern NavMeshObstacleManager* DAT_1458d0af8;
extern ProcessLists* DAT_1458cee98;
extern PlayerCharacter* pPlayer;
class TESDataHandler {
public:
  char handlerState[0x100d];
  bool bClearingData;
  bool IsFormIDCreated(unsigned);
};
class TESObjectCELL {
public:
  void ClearPortalGraph();
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern TESDataHandler *DAT_1458cf080;
extern TES *tes_f;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
class NiAVObject;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  unsigned char alignment[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  void *pLoadedData, *pInventoryList;
  ExtraDataList *spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;
  bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *inventoryMethods[27];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  bool IsLeveledCreature() const;
  void RemoveLight(bool);
protected:
  void UpdateDynamicNavmesh(bool);
  void FreeLoadedData();
public:
  virtual void SetDelete(bool);
  virtual void Predestroy();
};
static inline bool IsReverting() { return ((BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) != 0; }
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }

};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;


// src: PC_PDB_2019 0x1403eb950
void TESObjectREFR::Predestroy() {
  if (bPredestroyed) return;
  if (!Flag(14)) {
    BSDoorHavokController::ReleaseDoor(this);
    if (DAT_1458cf080 && !DAT_1458cf080->bClearingData) {
      Script::RemoveDelayedScriptActionReference(this);
      if ((iFormFlags & 0x40000) && cFormType != 0x41) {
        DAT_1458cee98->ReferDestructorNullOut(this);
        pPlayer->RemoveAllActionsForObject(this);
        DAT_1458cee98->NullOutTargetRef(this, true);
        DAT_1458cee98->NullOutActorInCrimeList(this);
        DAT_1458cee98->RemoveReferenceMuzzleFlash(this);
      }
    }
    if (Flag(24)) BGSDestructibleObjectForm::RemoveDestructibleObject(this);
  }
  if (Flag(3)) {
    spExtraList->CleanUpLinkedRefs(this, true);
    ActivateList* parent = spExtraList->GetActivateParentList();
    while (parent && (parent->m_pkNext || parent->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(parent->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateRefChild(this);
      parent = parent->m_pkNext;
    }
    ActivateList* child = spExtraList->GetActivateRefChildren();
    while (child && (child->m_pkNext || child->m_item)) {
      RefPointer spref;
      RefManager::GetSmartPointer(child->m_item->hRef, spref);
      if (spref.ptr) spref.ptr->spExtraList->RemoveActivateParent(this);
      child = child->m_pkNext;
    }
  }
  RefrInteraction::ClearAllInteractions(*this);
  TESObjectREFR::SetDelete(true);
  if (data.pObjectReference && DAT_1458cf080 &&
      DAT_1458cf080->IsFormIDCreated(data.pObjectReference->iFormID) && IsLeveledCreature()) {
    delete data.pObjectReference;
    data.pObjectReference = spExtraList->GetLevCreaOriginalBase();
  }
  if (DAT_1458cf080 && TESDataHandler_bHotLoading && methods()->Get3D(this)) {
    unsigned id = data.pObjectReference->iFormID;
    if ((id == 0x15 || id == 0x1f || id == 0x20) && tes_f->IsCellLoaded(pParentCell, false))
      pParentCell->ClearPortalGraph();
  }
  if (!IsReverting()) RemoveLight(false);
  TESObjectCELL* persistentCell = spExtraList->GetPersistentCell();
  if (persistentCell) spExtraList->SetPersistentCell(persistentCell);
  methods()->Set3D(this, 0, true);
  methods()->DestroyInventoryList(this);
  if (DAT_1458d0af8 && data.pObjectReference) {
    if (GetObstacle()) DAT_1458d0af8->RemoveObstacleForReference(this);
    if (data.pObjectReference->cFormType == 0x20) DAT_1458d0af8->OnDoorRemove(this);
  }
  UpdateDynamicNavmesh(false);
  data.pObjectReference = 0;
  pParentCell = 0;
  FreeLoadedData();
  bPredestroyed = true;
}
}   // namespace f4m_1403eb950

// @f4 0x1403edd70
// TESObjectREFR::GetEditorLocation   tesobjectrefr.cpp:2327
namespace f4m_1403edd80 {
struct Lock_1403edd80
{
};

struct Manager_1403edd80
{
    void* unk00;
    uint8_t lookup[0x18];
    Lock_1403edd80 lock;
};

struct Record_1403edd80
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Object_1403edd80
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x25];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* related;
};

struct Object2_1403edd80
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Source_1403edd80
{
    void** vtbl;
    uint8_t unk08[0xb0];
    Object_1403edd80* unkB8;
    uint32_t unkC0;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
    uint8_t unkDC[0x24];
    Manager_1403edd80* unk100;
};

typedef Object_1403edd80* (*GetObjectFn_1403edd80)(Source_1403edd80*);

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
Object_1403edd80* ExtraDataList_GetStartingWorldOrCell(Manager_1403edd80* manager);
void* BaseExtraList_GetExtraData(void* lookup, uint8_t kind);

struct ScopeLock_1403edd80
{
    explicit ScopeLock_1403edd80(Lock_1403edd80* lock) : ptr(lock) { BSReadWriteLock_LockForRead(ptr); }
    ~ScopeLock_1403edd80() { if (ptr) BSReadWriteLock_UnlockRead(ptr); }

    Lock_1403edd80* ptr;
};

bool TESObjectREFR_GetEditorLocation(Source_1403edd80* self, Object2_1403edd80* outA, Object2_1403edd80* outB, Object_1403edd80** outHandle, Object_1403edd80* fallback)
{
    Object_1403edd80* found = ExtraDataList_GetStartingWorldOrCell(self->unk100);
    *outHandle = found;
    if (found != 0)
        goto found_1403edd80;

    Object_1403edd80* candidate = 0;
    Object_1403edd80* parent = self->unkB8;
    if (parent == 0)
        parent = ((GetObjectFn_1403edd80)self->vtbl[0xbe])(self);

    if (parent != 0 && (parent->flags & 1) == 0)
        candidate = (Object_1403edd80*)parent->related;

    *outHandle = candidate;
    if (candidate != 0)
        goto found_1403edd80;

    Object_1403edd80* value = self->unkB8;
    if (value == 0)
    {
        value = fallback;
        if (value == 0)
            goto check_1403edd80;
        if (value->kind == 0x3f && (value->flags & 1) == 0)
            value = (Object_1403edd80*)value->related;
    }
    *outHandle = value;

check_1403edd80:
    if (*outHandle != 0)
        goto found_1403edd80;
    return false;

found_1403edd80:
    Manager_1403edd80* manager = self->unk100;
    Lock_1403edd80* lock = &manager->lock;
    Record_1403edd80* record;
    {
        ScopeLock_1403edd80 guard(lock);
        record = (Record_1403edd80*)BaseExtraList_GetExtraData(&manager->lookup, 0xe);
    }

    if (record != 0)
    {
        outA->x = record->unk18;
        outA->y = record->unk1c;
        outA->z = record->unk20;
        outB->x = record->unk24;
        outB->y = record->unk28;
        outB->z = record->unk2c;
    }
    else
    {
        outA->x = self->unkD0;
        outA->y = self->unkD4;
        outA->z = self->unkD8;
        outB->x = self->unkC0;
        outB->y = self->unkC4;
        outB->z = self->unkC8;
    }

    return true;
}
}   // namespace f4m_1403edd80

// @f4 0x1403ef890
// TESObjectREFR::InitLoadGame   tesobjectrefr.cpp:2681
namespace f4m_1403ef8a0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BGSScene;
class BGSInventoryList;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The object a handle points to, or null.
template <class T>
inline NiPointer<T> GetSmartPointer(const BSPointerHandle<T>& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

// src: PC_PDB_2019 (BGSLoadFormBuffer: the form's change flags at 0x40)
class BGSLoadFormBuffer
{
public:
    char cData00[0x40];
    unsigned int uiChangeFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSScene: its flags at 0x28)
class BGSScene
{
public:
    bool QIsPlaying() const { return (cSceneFlags & 1) != 0; }   // name assumed

    char cData00[0x28];
    unsigned char cSceneFlags;   // 0x28
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();
    BGSScene* GetSceneExtra() const throw();
    void SetSceneExtra(BGSScene* apScene) throw();
};

// src: PC_PDB_2019 (TESForm: form flags at 0x10, form type at 0x1a)
class TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    void SetDisabled(bool abDisabled) throw();

    char cData08[8];
    unsigned int iFormFlags;              // 0x10
    char cData14[6];
    unsigned char cFormType;              // 0x1a
    char cData1b[5];
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the inventory at 0xf8 and the extra data at 0x100)
class TESObjectREFR : public TESForm
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);

    void DecRefCount() { kHandleRefObject.DecRefCount(); }
    void TESForm_InitLoadGame(BGSLoadFormBuffer* apBuffer) throw();   // TESForm::InitLoadGame
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const throw();
    bool TESObjectREFR_GetEnableStateInverse() const throw();   // whether the reference is enabled opposite to its enable parent
    void UpdateEnableStateChildrenFlagsRecursive() throw();

    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf8 - 0x30];
    BGSInventoryList* pInventoryList;     // 0xf8
    ExtraDataList* pExtraList;            // 0x100
};

// Finishes loading the reference from a save: its enable state from its enable parent, the extra data and inventory
// when they changed, and a stale scene.
// src: PC_PDB_2019 0x1403ef8a0
void TESObjectREFR::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_InitLoadGame(apLoadGameBuffer);
    NiPointer<TESObjectREFR> spParent = GetSmartPointer(GetEnableStateParent());
    if (spParent)
    {
        if (TESObjectREFR_GetEnableStateInverse())
            SetDisabled(!spParent->IsDisabled());
        else
            SetDisabled(spParent->IsDisabled());
    }
    UpdateEnableStateChildrenFlagsRecursive();
    const TESObjectREFR* pAsActor = cFormType == 0x41 ? this : 0;   // an actor (ACHR) has more extra-data change flags
    if (apLoadGameBuffer->uiChangeFlags & (pAsActor ? 0xa6061b40 : 0xa6021f40))
        pExtraList->InitLoadGame(apLoadGameBuffer);
    if ((apLoadGameBuffer->uiChangeFlags & 0x8000020) && pInventoryList)
        pInventoryList->InitLoadGame(apLoadGameBuffer);
    BGSScene* pScene = pExtraList->GetSceneExtra();
    if (pScene && !pScene->QIsPlaying())
        pExtraList->SetSceneExtra(0);
}
}   // namespace f4m_1403ef8a0

// @f4 0x1403f5d60
// TESObjectREFR::HasQuestObject   tesobjectrefr.cpp:19864
namespace f4m_1403f5d70 {
// Tests whether a reference's inventory holds a quest object: the inventory list's items are visited under its read
// lock; a reference without an inventory list has none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 TESObjectREFRs.h and BSLock.h.
struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::lock_read (src: CommonLibF4 BSLock.h, id 1573164)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& mutex) : lock(&mutex)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

private:
    BSReadWriteLock* lock;
};

// src: PDB 1.10.155 (type, member and method names)
class HasQuestObjectFunctor
{
public:
    HasQuestObjectFunctor() : bFound(false)
    {
    }

    bool QFound() const
    {
        return bFound;
    }

    bool bFound;  // 00
};

// The inventory list's item array (CommonLibF4: BSTArray<BGSInventoryItem>).
struct InventoryItemArray
{
    uint32_t BSTArray_ForEach(HasQuestObjectFunctor& functor) const;

    uint8_t unknown000[0x18];
};

class BGSInventoryList
{
public:
    uint8_t unknown000[0x58];
    InventoryItemArray data;  // 58
    uint8_t unknown070[0x8];
    BSReadWriteLock rwLock;   // 78
};

// src: RTTI (TESObjectREFR); the member after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    bool HasQuestObject() const;

    uint8_t unknown000[0xF8];
    BGSInventoryList* inventoryList;  // F8
};

// src: PDB 1.10.155 (function name)
bool TESObjectREFR::HasQuestObject() const
{
    HasQuestObjectFunctor hasQuestObject;
    BGSInventoryList* list = inventoryList;
    if (list) {
        {
            BSAutoReadLock locker(list->rwLock);
            list->data.BSTArray_ForEach(hasQuestObject);
        }
        return hasQuestObject.QFound();
    }
    return false;
}
}   // namespace f4m_1403f5d70

// @f4 0x1403f5dd0
// TESObjectREFR::HasAliasedObject   tesobjectrefr.cpp:19898
namespace f4m_1403f5de0 {
// Source: disassembly of 0x1403f5de0 (and the kept loops 0x1404dc380, 0x1401afab0, 0x1401ab280) + PC_PDB_2019 layouts
// (pdb_class BGSInventoryList, BGSInventoryItem) + shared headers TESForm.h, BSTEventSource.h, BSTArray.h,
// BSReadWriteLock.h, TESObjectREFR.h base list

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;
class TESBoundObject;
namespace BGSInventoryListEvent {
    struct Event;
}

// BSTSmartPointer: the shared headers hold only some specialisations; every one has the PDB field pPtr
template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x0
};

namespace BSContainer {
    enum ForEachResult {
        FOR_EACH_STOP = 0,       // src: reasoned (0x1401ab280 returns 0 once it found its item)
        FOR_EACH_CONTINUE = 1    // src: reasoned (0x1401afab0 goes on while the functor returns 1)
    };
}

enum EXTRA_DATA_TYPE {
    EXTRA_ALIAS_INSTANCE_ARRAY = 0x88   // src: reasoned (the extra this function looks for: an aliased object)
};

// BSReadWriteLock.h layout, plus its members (Q5 debt: flag-only; the PDB marks uiLock volatile, the shared header leaves it out)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;   // 0x4
};

class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;   // 0x0
};

// shared/misc/bgsinventoryitem.h (PDB size 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    bool HasExtra(EXTRA_DATA_TYPE eType) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, ::BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

// shared/misc/bgsinventorylist.h (PDB size 0x80)
// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template<class Functor> void ForEach(Functor& aFunctor) const
    {
        BSAutoReadLock kLock(&RWLock);
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::FOR_EACH_CONTINUE) {
                break;
            }
        }
    }

    typedef BSTArrayIterator<const BGSInventoryItem> const_iterator;
    const_iterator begin() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data)); }
    const_iterator end() const { return const_iterator(DataA.size == 0 ? 0 : static_cast<const BGSInventoryItem*>(DataA.data) + DataA.size); }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    float fCachedWeight;   // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    mutable BSReadWriteLock RWLock;   // 0x78
};

class TESContainer;

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; private in TESForm, not declared in TESForm.h, no map name)
BaseFormComponent* TESForm_GetFormComponent(TESForm* apForm, unsigned int auiComponentType);

// the captures of the lambda ForEachInventoryItem hands to TESContainer::ForEachContainerObject (0x140420e50 stores them
// at +0x20 / +0x28: the scratch item, then the functor)
template<class Functor> struct ContainerObjectClosure   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;   // 0x0
    Functor& rFunctor;   // 0x8
};

class HasAliasedObjectFunctor;
// TESContainer::ForEachContainerObject<lambda in ForEachInventoryItem<HasAliasedObjectFunctor>> (named in the map; its
// lambda type cannot be spelled, so it is called through its address with the capture block)
BSContainer::ForEachResult TESContainer_ForEachContainerObject(TESContainer* apContainer, const ContainerObjectClosure<HasAliasedObjectFunctor>& arClosure);

// TESObjectREFR.h layout, plus the member this file defines (Q5 debt: TESObjectREFR.h is flag-only)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool HasAliasedObject() const;

    // PC_PDB_2019 0x140420e50 (kept copy of the same template); body as its disassembly shows it
    template<class Functor> void ForEachInventoryItem(Functor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList) {
            pInventoryList->ForEach(arFunctor);
        } else if (!abSkipIfOriginalContainer && data.pObjectReference) {
            TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent(reinterpret_cast<TESForm*>(data.pObjectReference), 'CNTN'));   // Q14: TESBoundObject and TESContainer are not declared here
            if (pContainer) {
                ContainerObjectClosure<Functor> kClosure = { BGSInventoryItem::GetScratchItem(), arFunctor };
                TESContainer_ForEachContainerObject(pContainer, kClosure);
            }
        }
    }

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

static_assert(offsetof(BGSInventoryList, DataA) == 0x58, "DataA");
static_assert(offsetof(BGSInventoryList, RWLock) == 0x78, "RWLock");
static_assert(sizeof(BGSInventoryItem) == 0x10, "BGSInventoryItem");

// tesobjectrefr.cpp (PC_PDB_2019 class HasAliasedObjectFunctor, size 1: bFound at 0x0; operator() is 0x140428640)
class HasAliasedObjectFunctor
{
public:
    HasAliasedObjectFunctor() : bFound(false) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
            bFound = true;
            eResult = BSContainer::FOR_EACH_STOP;
        }
        return eResult;
    }

    bool bFound;   // 0x0
};

// src: PC_PDB_2019 0x1403f5de0
bool TESObjectREFR::HasAliasedObject() const
{
    HasAliasedObjectFunctor hasAliasedObject;
    const bool bSkipIfOriginalContainer = true;   // src: reasoned
    ForEachInventoryItem(hasAliasedObject, bSkipIfOriginalContainer);
    return hasAliasedObject.bFound;
}
}   // namespace f4m_1403f5de0

// @f4 0x1403f5f90
// TESObjectREFR::AddAddonNodes   tesobjectrefr.cpp:13420
namespace f4m_1403f5fa0 {
struct NiRTTI
{
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
class NiNode;
class NiControllerManager;
class TESDataHandler;
class NiLight;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual NiNode* IsNode();                // 0x20
    virtual const NiNode* IsNode() const;    // 0x18
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    void* m_pkParent;                 // 0x28
    unsigned char pad_0030[0xd8];
    unsigned __int64 m_uFlags;        // 0x108
    unsigned __int64 uiUserData;
    float fFadeAmount;
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSValueNode : public NiNode
{
public:
    unsigned char pad_0140[4];
    int iValue;   // 0x144
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual const char* GetModel();   // 0x38
    BSFixedString cModel;   // 0x08
};

class TESObjectLIGH
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0x154 - 0x78];
    unsigned int uiFlags;     // 0x154
    bool IsPortalStrict() const { return ((uiFlags >> 5) & 1) != 0; }
};

class BGSAddonNode
{
public:
    unsigned char pad_0000[0x68];
    TESModel kModel;          // 0x68
    unsigned char pad_0078[0xb8 - 0x78];
    TESObjectLIGH* pLight;    // 0xb8
    unsigned char pad_00c0[2];
    unsigned char ucFlags;    // 0xc2
};

namespace BSModelDB { namespace DBTraits {
struct ArgsType
{
    ArgsType() : pTexSub(0)
    {
        b0 = 0; b1 = 0; b2 = 1; b3 = 1; b4 = 0; b5 = 1;
    }
    void* pTexSub;
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
};
} }

extern const NiRTTI BSValueNode_ms_RTTI;
extern TESDataHandler* DAT_1458cf080;

BGSAddonNode* TESDataHandler_GetAddonNode(TESDataHandler* apThis, unsigned int auiIndex);
NiLight* TESObjectLIGH_GenDynamic(TESObjectLIGH* apThis, void* apRef, NiAVObject* apNode, bool a, bool b, bool c, void* p, float f, bool d);
struct AddonLightVisitor { BGSAddonNode** ppaddonNode; };
void BSVisit_TraverseScenegraphAVObjects(NiAVObject* apRoot, AddonLightVisitor& arFunc);
const char* BSFixedString_QString(const BSFixedString* apThis);
unsigned int BSFixedString_QLength(const BSFixedString* apThis);
NiObject* NiObject_Clone(NiObject* apThis);
NiControllerManager* NiControllerManager_GetNiControllerManager(const NiObjectNET* apObject);
int BSModelDB_Demand(const char* apPath, NiPointer<NiNode>& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);

inline bool IsKindOf(const NiObject* apObj, const NiRTTI* apRTTI)
{
    const NiRTTI* pRTTI = apObj->GetRTTI();
    while (pRTTI)
    {
        if (pRTTI == apRTTI)
            return true;
        pRTTI = pRTTI->m_pkBaseRTTI;
    }
    return false;
}

class TESObjectREFR
{
public:
    static bool AddAddonNodes(NiNode* apNode);
};

// vtable helpers
class NiNodeCalls : public NiNode
{
public:
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0(); virtual void va8(); virtual void vb0();
    virtual void vb8(); virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8(); virtual void ve0();
    virtual void ve8(); virtual void vf0(); virtual void vf8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138(); virtual void v140();
    virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160();
    virtual void SetAppCulled(bool abCulled);   // 0x168
    virtual void v170(); virtual void v178(); virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8(); virtual void v1c0(); virtual void v1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // 0x1d0
    virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0();
    virtual void DetachChildAt(unsigned int auiIndex);   // 0x1f8
};

// src: PC_PDB_2019 0x1403f5fa0
bool TESObjectREFR::AddAddonNodes(NiNode* apNode)
{
    if (!apNode)
        return false;
    NiNodeCalls* pNode = static_cast<NiNodeCalls*>(apNode);
    bool bAdded = false;
    if (IsKindOf(apNode, &BSValueNode_ms_RTTI))
    {
        BGSAddonNode* paddonNode = TESDataHandler_GetAddonNode(DAT_1458cf080, static_cast<BSValueNode*>(apNode)->iValue);
        if (paddonNode)
        {
            for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild && (!NiControllerManager_GetNiControllerManager(pChild) || !paddonNode->pLight))
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && BSFixedString_QString(&pChildNode->m_kName) && !strncmp(BSFixedString_QString(&pChildNode->m_kName), "BASE", 4))
                        static_cast<NiNodeCalls*>(pChildNode)->DetachChildAt(i);
                }
            }
            if (BSFixedString_QLength(&paddonNode->kModel.cModel) && !(paddonNode->ucFlags & 1))
            {
                BSModelDB::DBTraits::ArgsType argstype;
                NiPointer<NiNode> spnode;
                if (BSModelDB_Demand(paddonNode->kModel.GetModel(), spnode, argstype) == 0)
                {
                    NiAVObject* pClone = static_cast<NiAVObject*>(NiObject_Clone(spnode.m_pObject));
                    pNode->AttachChild(pClone, true);
                    bAdded = true;
                }
            }
            TESObjectLIGH* pLight = paddonNode->pLight;
            if (pLight)
            {
                if (pLight->IsPortalStrict())
                {
                    if (bAdded)
                        pNode->SetAppCulled(true);
                }
                else
                {
                    if (BSFixedString_QLength(&pLight->kModel.cModel))
                    {
                        BSModelDB::DBTraits::ArgsType argstype;
                        NiPointer<NiNode> spnode;
                        BSModelDB_Demand(pLight->kModel.GetModel(), spnode, argstype);
                        NiAVObject* pClone = static_cast<NiAVObject*>(NiObject_Clone(spnode.m_pObject));
                        pNode->AttachChild(pClone, true);
                    }
                    NiLight* pkLight = TESObjectLIGH_GenDynamic(pLight, 0, apNode, false, false, false, 0, 0.0f, false);
                    AddonLightVisitor kVisitor = { &paddonNode };
                    BSVisit_TraverseScenegraphAVObjects((NiAVObject*)pkLight, kVisitor);
                }
            }
        }
    }
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiNode* pChildNode = pChild->IsNode();
            if (pChildNode)
                bAdded |= AddAddonNodes(pChildNode);
        }
    }
    if (bAdded)
    {
        apNode->m_uFlags |= 2;
        apNode->m_uFlags &= ~0x10ULL;
    }
    return bAdded;
}
}   // namespace f4m_1403f5fa0

// @f4 0x1403f6b70
// TESObjectREFR::GetMapNameForLocation   tesobjectrefr.cpp:13996
namespace f4m_1403f6b80 {
extern __declspec(thread) uint32_t etMemContextS;

struct TLSScope
{
    TLSScope(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~TLSScope() { etMemContextS = saved; }
    uint32_t saved;
};


class BGSLocalizedString
{
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
    void* pData;
};

class TESWorldSpace
{
public:
    const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& arPos) const;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x28];
    BGSLocalizedString kFullName;
    char pad30[0x10];
    unsigned short cCellFlags;
    char pad42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern unsigned int DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;
extern "C" void __cdecl QEmptyString_2_destroy_empty();

static const BGSLocalizedString& EmptyMapName()
{
    if (!(DAT_1458d0698 & 1))
    {
        DAT_1458d0698 |= 1;
        ::new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d0690;
}

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual void vf03b();
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf04a();
    virtual void vf04b();
    virtual void vf04c();
    virtual void vf04d();
    virtual void vf04e();
    virtual void vf04f();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf05a();
    virtual void vf05b();
    virtual void vf05c();
    virtual void vf05d();
    virtual void vf05e();
    virtual void vf05f();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf06a();
    virtual void vf06b();
    virtual void vf06c();
    virtual void vf06d();
    virtual void vf06e();
    virtual void vf06f();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf07a();
    virtual void vf07b();
    virtual void vf07c();
    virtual void vf07d();
    virtual void vf07e();
    virtual void vf07f();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf08a();
    virtual void vf08b();
    virtual void vf08c();
    virtual void vf08d();
    virtual void vf08e();
    virtual void vf08f();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf09a();
    virtual void vf09b();
    virtual void vf09c();
    virtual void vf09d();
    virtual void vf09e();
    virtual void vf09f();
    virtual void vf0a0();
    virtual void vf0a1();
    virtual void vf0a2();
    virtual void vf0a3();
    virtual void vf0a4();
    virtual void vf0a5();
    virtual void vf0a6();
    virtual void vf0a7();
    virtual void vf0a8();
    virtual void vf0a9();
    virtual void vf0aa();
    virtual void vf0ab();
    virtual void vf0ac();
    virtual void vf0ad();
    virtual void vf0ae();
    virtual void vf0af();
    virtual void vf0b0();
    virtual void vf0b1();
    virtual void vf0b2();
    virtual void vf0b3();
    virtual void vf0b4();
    virtual void vf0b5();
    virtual void vf0b6();
    virtual void vf0b7();
    virtual void vf0b8();
    virtual void vf0b9();
    virtual void vf0ba();
    virtual void vf0bb();
    virtual void vf0bc();
    virtual void vf0bd();
    virtual TESObjectCELL* GetSaveParentCell() const;

    const BGSLocalizedString& GetMapNameForLocation() const;

    char pad08[0xb8 - 8];
    TESObjectCELL* pParentCell;
    char padc0[0x10];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 0x1403f6b80
const BGSLocalizedString& TESObjectREFR::GetMapNameForLocation() const
{
    TLSScope kScope(0x42);
    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->kFullName;
    TESObjectCELL* pCell = pParentCell;
    if (!pCell)
        pCell = GetSaveParentCell();
    const BGSLocalizedString* pName;
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
        pName = &pCell->pWorldSpace->GetMapNameForLocation(kLocation);
    else
        pName = &EmptyMapName();
    return *pName;
}
}   // namespace f4m_1403f6b80

// @f4 0x1403f6c60
// TESObjectREFR::GetActorBone   tesobjectrefr.cpp:16602
namespace f4m_1403f6c70 {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

void* BSUtilities_GetObjectByName(void* node, const BSFixedString& name, bool a, bool b);

struct Object_1403f6c70
{
    void* TESObjectREFR_GetActorBone(void* node, const char* name);
};

// Looks the name up under the node.
void* Object_1403f6c70::TESObjectREFR_GetActorBone(void* node, const char* name)
{
    return BSUtilities_GetObjectByName(node, BSFixedString(name), true, true);
}
}   // namespace f4m_1403f6c70

// @f4 0x1403f6e30
// TESObjectREFR::CollectAllKeywords   tesobjectrefr.cpp:9453
namespace f4m_1403f6e40 {
// TESObjectREFR::CollectAllKeywords (0x1403f6e40): gathers every keyword of the reference: its instance data's or base
// object's keywords, the keywords of the aliases that hold it, then the keyword overrides of its extra data.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};



class BGSKeyword;
class BGSBaseAlias;
class TESForm;
class TESBoundObject;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t AddUnique_f(const T& arItem);    // AddUnique
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual BGSKeyword* GetDefaultKeyword() const;      // 38

    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    // Adds this form's keywords and its default keyword.
    __forceinline void CollectKeywords(BSScrapArray<const BGSKeyword*>& arKeywords) const
    {
        const BGSKeyword* pKeyword;
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            pKeyword = ppKeywords[i];
            if (pKeyword)
                arKeywords.AddUnique_f(pKeyword);
        }
        if (BGSKeyword* pDefault = GetDefaultKeyword())
        {
            pKeyword = pDefault;
            arKeywords.AddUnique_f(pKeyword);
        }
    }

    char cPad08[0x10 - 0x08];
    BGSKeyword** ppKeywords;    // 10
    uint32_t uiNumKeywords;     // 18
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;     // 08
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    char cPad00[0x18];
};

// The aliases that hold a reference.  type 0x88
class ExtraAliasInstanceArray
{
public:
    struct ALIAS_INSTANCE
    {
        void* pQuest;                       // 00
        const BGSBaseAlias* pAlias;         // 08
        void* pInstancedPackages;           // 10
    };

    char cPad00[0x18];
    BSTArray<ALIAS_INSTANCE> Aliases;       // 18
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kExtraRWLock));
        return kExtraList.GetExtraData(aucType);
    }
    void ApplyKeywordOverrides(BSScrapArray<const BGSKeyword*>& arKeywords) const;

    char cPad00[0x08];
    BaseExtraList kExtraList;               // 08
    BSReadWriteLock kExtraRWLock;           // 20
};

// Alias keywords hash the alias pointer itself.
template <>
struct BSTScatterTableDefaultHashPolicy<const BGSBaseAlias*>
{
    unsigned int operator()(const BGSBaseAlias* const& kKey) const { return (unsigned int)((unsigned __int64)kKey >> 3); }
};

extern BSTHashMap<const BGSBaseAlias*, BGSKeywordForm*, BSTDefaultScatterTable> BGSRefAlias_AllKeywordDataMap;     // the keywords of each alias

class TESObjectREFR
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;

    char cPad08[0x90 - 0x08];
    TESBoundObject* pObjectReference;       // 90
    char cPad98[0xb0 - 0x98];
    ExtraDataList* pExtraList;              // b0
};

// src: PC_PDB_2019 0x1403f6e40
void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const
{
    const TBO_InstanceData* pInstanceData = apInstanceData ? apInstanceData : pExtraList->GetInstanceData();
    BGSKeywordForm* pKeywordForm = pInstanceData ? pInstanceData->GetKeywordData() : 0;
    if (!pKeywordForm)
        pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm((TESForm*)pObjectReference);
    if (pKeywordForm)
        pKeywordForm->CollectKeywords(arKeywords);

    const ExtraAliasInstanceArray* pAliasArray = (const ExtraAliasInstanceArray*)pExtraList->GetByType(0x88);
    if (pAliasArray)
    {
        const uint32_t uiCount = pAliasArray->Aliases.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            const BGSBaseAlias* pAlias = pAliasArray->Aliases[i].pAlias;
            if (pAlias)
            {
                const BSTScatterTableEntry<const BGSBaseAlias*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>* pEntry = BGSRefAlias_AllKeywordDataMap.GetEntry(pAlias);
                if (pEntry && pEntry->kValue)
                    pEntry->kValue->CollectKeywords(arKeywords);
            }
        }
    }
    pExtraList->ApplyKeywordOverrides(arKeywords);
}
}   // namespace f4m_1403f6e40

// @f4 0x1403f7400
// TESObjectREFR::GetWorldLocationMarkerRef   tesobjectrefr.cpp:23660
namespace f4m_1403f7410 {
// Handle, smart-pointer and GetSmartPointer classes follow library claim L0582's probe source.

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetWorldLocationMarkerRef() const;

    uint8_t pad30[0x88];
    TESObjectCELL* pParentCell;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// src: PC_PDB_2019 BGSLocation (layout to +0x74)
class BGSLocation : public TESForm {
public:
    bool IsLoaded() const { return (formFlags >> 11) & 1; }

    uint8_t pad20[0x50];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    BGSLocation* GetLocation();
};

// The world location marker of the location this reference's cell belongs to.
// src: PC_PDB_2019 0x1403f7410 TESObjectREFR::GetWorldLocationMarkerRef
// Q14: GetSmartPointer template body written in the file (library claim L0582).
TESObjectREFR* TESObjectREFR::GetWorldLocationMarkerRef() const
{
    TESObjectREFR* pResult = 0;
    if (pParentCell) {
        BGSLocation* pLocation = pParentCell->GetLocation();
        if (pLocation && pLocation->IsLoaded()) {
            NiPointer<TESObjectREFR> spMarker;
            const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarker = pLocation->hWorldLocMarker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hMarker, spMarker);
            pResult = spMarker;
        }
    }
    return pResult;
}
}   // namespace f4m_1403f7410

// @f4 0x1403f7640
// TESObjectREFR::ReenableInputForPlayer   tesobjectrefr.cpp:23726
namespace f4m_1403f7650 {
// src: PC_PDB_2019 0x1403f7650
// TESObjectREFR::ReenableInputForPlayer (Shared/TESForms/World/TESObjectREFR.cpp): drops the reference's input enable
// layer (marking the reference changed) so the player's input is no longer blocked by it.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitFence) throw();
};

extern unsigned int DAT_1438cce00;      // MemoryManager init fence
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (BSInputEnableLayer, reduced)
class BSInputEnableLayer
{
public:
    unsigned int DecRef() throw();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer) const throw();
    void SetInputEnableLayer(const BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    enum
    {
        CHANGE_REFR_INPUT_ENABLE_LAYER = 0x80000000
    };

    virtual ~TESObjectREFR();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(unsigned int auiChangeFlags);   // 13 (TESForm)

    void ReenableInputForPlayer();

    char unk08[0x100 - 0x08];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 100
};

void TESObjectREFR::ReenableInputForPlayer()
{
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spLayer;
    spExtraList.get()->GetInputEnableLayer(spLayer);
    if (spLayer.get())
    {
        AddChange(CHANGE_REFR_INPUT_ENABLE_LAYER);
        spExtraList.get()->SetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>());
    }
}
}   // namespace f4m_1403f7650

// @f4 0x1403fa2a0
// TESObjectREFR::RemoveStolenItems   tesobjectrefr.cpp:19426
namespace f4m_1403fa2b0 {
class BSTSmallArrayHeapAllocatorCore;
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock *apLock) throw() : lock(apLock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw() {
        if (lock)
            lock->UnlockWrite();
    }
    BSReadWriteLock *lock;
};

struct SmallAllocator16 {
    SmallAllocator16() throw() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        unsigned char buffer[16];
    };
    void *GetData() throw() { return local ? static_cast<void *>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() throw() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray() throw() {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TESForm {
public:
    virtual void Unk00();
    char pad08[0x12];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {};
class TESFaction : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *spStackData;
    TESForm *GetOwnerForm() const throw();
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BGSInventoryItem *pItems;
    unsigned int uiCapacity;
    char pad64[4];
    unsigned int uiSize;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESObjectREFR;
struct ObjectRefHandle {
    unsigned int iBits;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject *apObject, int aiCount, TESObjectREFR *apOtherContainer) throw()
        : pObject(apObject), iCount(aiCount), eReason(0), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
    SmallUIntArray StackData;
    TESBoundObject *pObject;
    int iCount;
    unsigned int eReason;
    TESObjectREFR *pOtherContainer;
    void *pDropLoc;
    void *pRotate;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);

    char padRefr[0xf8 - 0x20];
    BGSInventoryList *pInventoryList;

    bool MakeInventoryChanges() throw();
    TESForm *GetOwner() const throw();
    void RemoveStolenItems(TESObjectREFR *apOtherContainer);
};

class Actor : public TESObjectREFR {
public:
    virtual void ActorUnk06E();
    virtual void ActorUnk06F();
    virtual void ActorUnk070();
    virtual void ActorUnk071();
    virtual void ActorUnk072();
    virtual void ActorUnk073();
    virtual void ActorUnk074();
    virtual void ActorUnk075();
    virtual void ActorUnk076();
    virtual void ActorUnk077();
    virtual void ActorUnk078();
    virtual void ActorUnk079();
    virtual void ActorUnk07A();
    virtual void ActorUnk07B();
    virtual void ActorUnk07C();
    virtual void ActorUnk07D();
    virtual void ActorUnk07E();
    virtual void ActorUnk07F();
    virtual void ActorUnk080();
    virtual void ActorUnk081();
    virtual void ActorUnk082();
    virtual void ActorUnk083();
    virtual void ActorUnk084();
    virtual void ActorUnk085();
    virtual void ActorUnk086();
    virtual void ActorUnk087();
    virtual void ActorUnk088();
    virtual void ActorUnk089();
    virtual void ActorUnk08A();
    virtual void ActorUnk08B();
    virtual void ActorUnk08C();
    virtual void ActorUnk08D();
    virtual void ActorUnk08E();
    virtual void ActorUnk08F();
    virtual void ActorUnk090();
    virtual void ActorUnk091();
    virtual void ActorUnk092();
    virtual void ActorUnk093();
    virtual void ActorUnk094();
    virtual void ActorUnk095();
    virtual void ActorUnk096();
    virtual void ActorUnk097();
    virtual void ActorUnk098();
    virtual void ActorUnk099();
    virtual void ActorUnk09A();
    virtual void ActorUnk09B();
    virtual void ActorUnk09C();
    virtual void ActorUnk09D();
    virtual void ActorUnk09E();
    virtual void ActorUnk09F();
    virtual void ActorUnk0A0();
    virtual void ActorUnk0A1();
    virtual void ActorUnk0A2();
    virtual void ActorUnk0A3();
    virtual void ActorUnk0A4();
    virtual void ActorUnk0A5();
    virtual void ActorUnk0A6();
    virtual void ActorUnk0A7();
    virtual void ActorUnk0A8();
    virtual void ActorUnk0A9();
    virtual void ActorUnk0AA();
    virtual void ActorUnk0AB();
    virtual void ActorUnk0AC();
    virtual void ActorUnk0AD();
    virtual void ActorUnk0AE();
    virtual void ActorUnk0AF();
    virtual void ActorUnk0B0();
    virtual void ActorUnk0B1();
    virtual void ActorUnk0B2();
    virtual void ActorUnk0B3();
    virtual void ActorUnk0B4();
    virtual void ActorUnk0B5();
    virtual void ActorUnk0B6();
    virtual void ActorUnk0B7();
    virtual void ActorUnk0B8();
    virtual void ActorUnk0B9();
    virtual void ActorUnk0BA();
    virtual void ActorUnk0BB();
    virtual void ActorUnk0BC();
    virtual void ActorUnk0BD();
    virtual void ActorUnk0BE();
    virtual void ActorUnk0BF();
    virtual void ActorUnk0C0();
    virtual void ActorUnk0C1();
    virtual void ActorUnk0C2();
    virtual void ActorUnk0C3();
    virtual void ActorUnk0C4();
    virtual void ActorUnk0C5();
    virtual void ActorUnk0C6();
    virtual void ActorUnk0C7();
    virtual void ActorUnk0C8();
    virtual void ActorUnk0C9();
    virtual void ActorUnk0CA();
    virtual void ActorUnk0CB();
    virtual void ActorUnk0CC();
    virtual void ActorUnk0CD();
    virtual void ActorUnk0CE();
    virtual void ActorUnk0CF();
    virtual void ActorUnk0D0();
    virtual void ActorUnk0D1();
    virtual void ActorUnk0D2();
    virtual void ActorUnk0D3();
    virtual void ActorUnk0D4();
    virtual void ActorUnk0D5();
    virtual void ActorUnk0D6();
    virtual void ActorUnk0D7();
    virtual void ActorUnk0D8();
    virtual void ActorUnk0D9();
    virtual void ActorUnk0DA();
    virtual void ActorUnk0DB();
    virtual void ActorUnk0DC();
    virtual void ActorUnk0DD();
    virtual void ActorUnk0DE();
    virtual void ActorUnk0DF();
    virtual void ActorUnk0E0();
    virtual void ActorUnk0E1();
    virtual void ActorUnk0E2();
    virtual void ActorUnk0E3();
    virtual void ActorUnk0E4();
    virtual void ActorUnk0E5();
    virtual void ActorUnk0E6();
    virtual void ActorUnk0E7();
    virtual void ActorUnk0E8();
    virtual void ActorUnk0E9();
    virtual void ActorUnk0EA();
    virtual void ActorUnk0EB();
    virtual void ActorUnk0EC();
    virtual void ActorUnk0ED();
    virtual void ActorUnk0EE();
    virtual void ActorUnk0EF();
    virtual void ActorUnk0F0();
    virtual void ActorUnk0F1();
    virtual void ActorUnk0F2();
    virtual void ActorUnk0F3();
    virtual void ActorUnk0F4();
    virtual void ActorUnk0F5();
    virtual void ActorUnk0F6();
    virtual void ActorUnk0F7();
    virtual void ActorUnk0F8();
    virtual void ActorUnk0F9();
    virtual void ActorUnk0FA();
    virtual void ActorUnk0FB();
    virtual void ActorUnk0FC();
    virtual void ActorUnk0FD();
    virtual void ActorUnk0FE();
    virtual void ActorUnk0FF();
    virtual void ActorUnk100();
    virtual void ActorUnk101();
    virtual void ActorUnk102();
    virtual void ActorUnk103();
    virtual void ActorUnk104();
    virtual void ActorUnk105();
    virtual void ActorUnk106();
    virtual void ActorUnk107();
    virtual void ActorUnk108();
    virtual void ActorUnk109();
    virtual bool IsInFaction(const TESFaction *apFaction) const;
    TESNPC *GetNPC() const throw();
};

static __forceinline bool IsFactionOrContainerOwner(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    return (actor && actor->IsInFaction(static_cast<TESFaction *>(owner))) || apOtherContainer->GetOwner() == owner;
}
static __forceinline bool IsStolen(TESForm *owner, Actor *actor, TESObjectREFR *apOtherContainer) {
    if (owner->formType == 0x2d) {
        if (actor)
            return owner == actor->GetNPC();
        return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
    }
    return IsFactionOrContainerOwner(owner, actor, apOtherContainer);
}

// src: PC_PDB_2019 0x1403fa2b0
void TESObjectREFR::RemoveStolenItems(TESObjectREFR *apOtherContainer) {
    if (this == apOtherContainer)
        return;
    if (!apOtherContainer || !MakeInventoryChanges())
        return;
    BSAutoWriteLock lock(&pInventoryList->lock);
    unsigned int i = 0;
    BGSInventoryList *list = pInventoryList;
    BGSInventoryItem *item = i < list->uiSize ? &list->pItems[i] : 0;
    Actor *actor = apOtherContainer->formType == 0x41 ? static_cast<Actor *>(apOtherContainer) : 0;
    while (item) {
        TESForm *owner = item->GetOwnerForm();
        if (owner && IsStolen(owner, actor, apOtherContainer)) {
            RemoveItemData rem(item->pObject, 0x7fffffff, apOtherContainer);
            RemoveItem(rem);
        } else {
            ++i;
        }
        list = pInventoryList;
        item = i < list->uiSize ? &list->pItems[i] : 0;
    }
}
}   // namespace f4m_1403fa2b0

// @f4 0x1403fa570
// TESObjectREFR::DropItemIntoWorld   tesobjectrefr.cpp:19482
namespace f4m_1403fa580 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
};
struct __declspec(align(16)) NiMatrix3 {
    float m_pEntry[3][4];
    NiPoint3 operator*(const NiPoint3& p) const {
        return NiPoint3(m_pEntry[0][0]*p.x + m_pEntry[1][0]*p.y + m_pEntry[2][0]*p.z,
                        m_pEntry[0][1]*p.x + m_pEntry[1][1]*p.y + m_pEntry[2][1]*p.z,
                        m_pEntry[0][2]*p.x + m_pEntry[1][2]*p.y + m_pEntry[2][2]*p.z);
    }
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*);
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage> class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
class TESObjectREFR;
class PlayerCharacter;
struct TESWorldSpace;
struct TESObjectCELL {
    char form[64];
    unsigned short sCellFlags;
    char cellData[134];
    TESWorldSpace* pWorldSpace;
};
struct RefCount {
    virtual void destroy();
    virtual void DeleteThis();
    long count;
    void release() {
        long remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
struct ReferenceMethods {
    void* formOperations[13];
    void (*AddChange)(TESObjectREFR*, unsigned);
    void* refOperations[176];
    TESObjectCELL* (*GetSaveParentCell)(TESObjectREFR*);
};
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char form[24];
    RefCount references;
    char services[136];
    TESObjectCELL* pParentCell;
    struct Placement { NiPoint3 angle; float angleW; NiPoint3 location; } data;
    char loadedData[36];
    ExtraDataList* spExtraList;
    TESWorldSpace* GetWorldSpace() {
        TESWorldSpace* world = 0;
        TESObjectCELL* cell = pParentCell;
        if (!cell) cell = methods->GetSaveParentCell(this);
        if (cell && !(cell->sCellFlags & 1)) world = cell->pWorldSpace;
        return world;
    }
    ObjectRefHandle DropItemIntoWorld(TESBoundObject*, int, TESObjectREFR*, const NiPoint3*, const NiPoint3*, ExtraDataList*);
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    void* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    void* instanceFilter;
    void* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;

};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;
extern TESDataHandler* DAT_1458cf080;

extern bool PlayerCharacter_GetDropPoint(PlayerCharacter*, TESBoundObject*, NiPoint3&, bool, bool);
extern void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3*, float, float, float);
class TESDataHandler { public: ObjectRefHandle TESDataHandler_CreateReferenceAtLocation(NEW_REFR_DATA&); };
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
extern void ExtraDataList_SetCount(ExtraDataList*, short);

// src: PC_PDB_2019 0x1403fa580
ObjectRefHandle TESObjectREFR::DropItemIntoWorld(TESBoundObject* apObject, int ainumber, TESObjectREFR* apCreatedRef,
                                        const NiPoint3* apPoint, const NiPoint3* apRotate, ExtraDataList* apExtra) {
    NiPoint3 point;
    if (apPoint) point = *apPoint;
    else {
        point = data.location;
        if (this != TESObjectREFR_pPlayerRefr || !PlayerCharacter_GetDropPoint(pPlayer, apObject, point, true, true)) {
            NiMatrix3 rotation;
            NiMatrix3_FromEulerAnglesXYZ(&rotation, data.angle.x, data.angle.y, data.angle.z);
            point += rotation * NiPoint3(0.0f, 50.0f, 30.0f);
        }
    }
    NiPoint3 rot = apRotate ? *apRotate : data.angle;
    TESWorldSpace* world = GetWorldSpace();
    NEW_REFR_DATA refData;
    refData.location = point;
    refData.direction = rot;
    refData.object = apObject;
    refData.interior = pParentCell;
    refData.world = world;
    refData.reference = apCreatedRef;
    refData.addPrimitive = 0;
    refData.additionalData = 0;
    refData.extra.ptr = apExtra;
    if (apExtra) _InterlockedIncrement(&apExtra->refCount);
    refData.instanceFilter = 0;
    refData.modExtra = 0;
    refData.maxLevel = 0;
    refData.forcePersist = false;
    refData.clearStillLoadingFlag = true;
    refData.initializeScripts = true;
    refData.initiallyDisabled = false;
    ObjectRefHandle result = DAT_1458cf080->TESDataHandler_CreateReferenceAtLocation(refData);
    TESObjectREFR* retained = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&result, &retained);
    TESObjectREFR* spref = retained;
    if (spref) {
        if (ainumber > 1) ExtraDataList_SetCount(spref->spExtraList, static_cast<short>(ainumber));
        spref->methods->AddChange(spref, 0x400);
        spref->references.release();
    }
    return result;
}
}   // namespace f4m_1403fa580

// @f4 0x1403fa8c0
// TESObjectREFR::GetGoldAmount   tesobjectrefr.cpp:23487
namespace f4m_1403fa8d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESObject;
class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESContainer::IsGold)
class TESContainer
{
public:
    static bool IsGold(const TESObject* apObject);
};

enum
{
    FORM_COMPONENT_CONTAINER = 0x544e4343,   // the container component's type, 'CCNT'
};

TESContainer* TESForm_GetFormComponent(const TESBoundObject* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent

// The lambda in TESObjectREFR.cpp that finds the gold item: what it captures, in order.
struct GoldAmountFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (TESContainer::IsGold(reinterpret_cast<const TESObject*>(arItem.pObject)))
        {
            ruiAmount = arItem.SumStackCounts();
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int& ruiAmount;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const GoldAmountFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_2(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetGoldAmount() const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// The number of gold coins in the reference's inventory (or its base container).
// src: PC_PDB_2019 0x1403fa8d0
unsigned int TESObjectREFR::GetGoldAmount() const
{
    unsigned int uiamount = 0;
    const GoldAmountFunctor func = { uiamount };
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? TESForm_GetFormComponent(pObjectReference, FORM_COMPONENT_CONTAINER) : 0;
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_2(pContainer, kVisitor);
        }
    }
    return uiamount;
}
}   // namespace f4m_1403fa8d0

// @f4 0x1403fa9b0
// TESObjectREFR::PayGoldToContainer   tesobjectrefr.cpp:23474
namespace f4m_1403fa9c0 {
class TESBoundObject; // src: PDB 1.10.155
class NiPoint3; // src: PDB 1.10.155

// src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_DROP = 1,
    IRR_STEAL = 2,
    IRR_SELL = 3,
    IRR_STORE_IN_CONTAINER = 4
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t handle;
};

// src: PDB 1.10.155
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0A();
    virtual void vfunc0B();
    virtual void vfunc0C();
    virtual void vfunc0D();
    virtual void vfunc0E();
    virtual void vfunc0F();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc1A();
    virtual void vfunc1B();
    virtual void vfunc1C();
    virtual void vfunc1D();
    virtual void vfunc1E();
    virtual void vfunc1F();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc2A();
    virtual void vfunc2B();
    virtual void vfunc2C();
    virtual void vfunc2D();
    virtual bool IsBoundObject();
};

extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* core);

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <uint32_t N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator()
    {
        ExtendedBuffer.Core.uiAllocSize = 0;
        ExtendedBuffer.Core.uiUsingInternalBuffer = 1;
    }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
template <class T, uint32_t N>
struct BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
    BSTSmallArray()
    {
        BSTArrayBase_ctor(this);
    }

    ~BSTSmallArray()
    {
        if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0 ||
            this->ExtendedBuffer.Core.Buffer.pExternal != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&this->ExtendedBuffer.Core);
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData
    {
        BSTSmallArray<uint32_t, 4> StackDataA;
        TESBoundObject* pObject;
        int iNumber;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    virtual void vfunc2F();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc3A();
    virtual void vfunc3B();
    virtual void vfunc3C();
    virtual void vfunc3D();
    virtual void vfunc3E();
    virtual void vfunc3F();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc4A();
    virtual void vfunc4B();
    virtual void vfunc4C();
    virtual void vfunc4D();
    virtual void vfunc4E();
    virtual void vfunc4F();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc5A();
    virtual void vfunc5B();
    virtual void vfunc5C();
    virtual void vfunc5D();
    virtual void vfunc5E();
    virtual void vfunc5F();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual void vfunc6A();
    virtual void vfunc6B();
    virtual void vfunc6C();
    virtual BSPointerHandle* RemoveItem(BSPointerHandle* outHandle, RemoveItemData* data);

    void PayGoldToContainer(TESObjectREFR* apRef, int aiAmount);
};

// src: PC_PDB_2019 0x1403fa9c0
void TESObjectREFR::PayGoldToContainer(TESObjectREFR* apRef, int aiAmount)
{
    TESBoundObject* gold = (TESBoundObject*)TESForm_GetFormByNumericID(0xF);
    if (((TESForm*)gold)->IsBoundObject())
    {
        RemoveItemData data;
        data.pObject = gold;
        data.iNumber = aiAmount;
        data.eReason = IRR_STORE_IN_CONTAINER;
        data.pOtherContainer = apRef;
        data.pDropLoc = 0;
        data.pRotate = 0;
        BSPointerHandle handle;
        RemoveItem(&handle, &data);
    }
}
}   // namespace f4m_1403fa9c0

// @f4 0x1403faa90
// TESObjectREFR::RemoveOutfitItems   tesobjectrefr.cpp:18959
namespace f4m_1403faaa0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *pStackData;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
class BaseFormComponent;
class TESContainer;
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class BGSOutfit : public TESForm {};
extern BaseFormComponent *TESForm_GetFormComponent(TESForm *self, unsigned auiComponentType);

struct OutfitEntry {
  void *pObject;
  void *pData;
};

class TESObjectREFR : public TESForm {
public:
  class HandleOutfitItemsFunctor {
  public:
    union SecondData;
    HandleOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
        : uiCount(0), uiOutfitID(auiOutfitID), pList(0), pRef(apRef),
          pSetSecondData(SetSecondDataAsStackIndex) {}
    virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry) = 0;
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem &arItem);
    void HandleEntries() {
      for (OutfitEntry &entry : EntryA)
        if (HandleEntry(entry) != BSContainer::kContinue)
          break;
    }
    static void SetSecondDataAsStackIndex(ExtraDataList &arList, unsigned auiIndex, SecondData &arData);
    BSTArray<OutfitEntry> EntryA;
    unsigned uiCount;
    unsigned uiOutfitID;
    void *pList;
    TESObjectREFR *pRef;
    void (*pSetSecondData)(ExtraDataList &, unsigned, SecondData &);
  };
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  void RemoveOutfitItems(BGSOutfit *apOutfit);
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
  RemoveOutfitItemsFunctor(TESObjectREFR *apRef, unsigned auiOutfitID)
      : TESObjectREFR::HandleOutfitItemsFunctor(apRef, auiOutfitID) {}
  virtual BSContainer::ForEachResult HandleEntry(OutfitEntry &arEntry);
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  TESObjectREFR::HandleOutfitItemsFunctor &rFunctor;
};
extern void TESContainer_ForEachContainerObject_3(TESContainer *apContainer, ContainerVisitor &arVisitor);
extern bool bSkipRemovePart;

// src: PC_PDB_2019 0x1403faaa0
void TESObjectREFR::RemoveOutfitItems(BGSOutfit *apOutfit) {
  if (apOutfit) {
    bSkipRemovePart = true;
    RemoveOutfitItemsFunctor visit(this, apOutfit->formID);
    BGSInventoryList *list = pInventoryList;
    if (list) {
      BSAutoReadLock lock(&list->Lock);
      list->Data.ForEach(static_cast<TESObjectREFR::HandleOutfitItemsFunctor &>(visit));
    } else if (pObjectReference) {
      TESContainer *container = (TESContainer *)TESForm_GetFormComponent(pObjectReference, 'TNCC');
      if (container) {
        ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), visit};
        TESContainer_ForEachContainerObject_3(container, visitor);
      }
    }
    visit.HandleEntries();
    bSkipRemovePart = false;
  }
}
}   // namespace f4m_1403faaa0

// @f4 0x1403fadb0
// TESObjectREFR::HasOutfitItems   tesobjectrefr.cpp:19004
namespace f4m_1403fadc0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(this->data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(this->data) + size); }
  template <class F> __forceinline void ForEach(F &f) {
    for (T &item : *this)
      if (f(item) != 1)
        break;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BaseFormComponent;
class TESContainer;
class TESForm {
public:
  virtual ~TESForm();
  char pad08[0xc];
  unsigned formID;
};
class TESBoundObject : public TESForm {};
class BGSOutfit : public TESForm {};

class BaseExtraList {
public:
  bool HasExtra(unsigned char acType) const;
};
class ExtraOutfitItem {
public:
  char pad00[0x18];
  unsigned uiOutfitID;
};
class ExtraDataList {
public:
  void *vtable;
  BaseExtraList kExtraData;
  char pad10[0x20 - 0x8 - sizeof(BaseExtraList)];
  BSReadWriteLock kExtraRWLock;
};
extern ExtraOutfitItem *ExtraDataList_GetOutfitItem(const ExtraDataList *self);

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    unsigned refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackDataHead;
  static BGSInventoryItem &GetScratchItem();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArray<BGSInventoryItem> Data;
  char pad70[0x8];
  BSReadWriteLock Lock;
};
extern BaseFormComponent *TESForm_GetFormComponent(TESForm *self, unsigned auiComponentType);

static inline bool IsOutfitItemOf(const ExtraDataList &arList, unsigned auiOutfitID) {
  return ExtraDataList_GetOutfitItem(&arList)->uiOutfitID == auiOutfitID;
}

struct FindOutfitFunctor {
  BGSOutfit *pOutfit;
  TESBoundObject *pObject;
  bool bFound;
  FindOutfitFunctor(BGSOutfit *apOutfit) : pOutfit(apOutfit), pObject(0), bFound(false) {}
  __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem &arItem) {
    if (!pObject || pObject == arItem.pObject) {
      BGSInventoryItem::Stack *stack = arItem.pStackDataHead;
      do {
        if (!stack)
          break;
        ExtraDataList *extra = stack->spExtra;
        bool hasOutfit;
        {
          BSAutoReadLock lock(&extra->kExtraRWLock);
          hasOutfit = extra->kExtraData.HasExtra(0x8e);
        }
        bFound = hasOutfit && IsOutfitItemOf(*extra, pOutfit->formID);
        stack = stack->spNextStack;
      } while (!bFound);
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
  }
};

struct ContainerVisitor {
  BGSInventoryItem &rItem;
  FindOutfitFunctor &rFunctor;
};
extern void TESContainer_ForEachContainerObject_4(TESContainer *apContainer, ContainerVisitor &arVisitor);

class TESObjectREFR : public TESForm {
public:
  char pad18[0xe0 - 0x18];
  TESForm *pObjectReference;
  char padE8[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  bool HasOutfitItems(BGSOutfit *apOutfit);
};

// src: PC_PDB_2019 0x1403fadc0
bool TESObjectREFR::HasOutfitItems(BGSOutfit *apOutfit) {
  if (!apOutfit)
    return false;
  FindOutfitFunctor findOutfit(apOutfit);
  BGSInventoryList *list = pInventoryList;
  if (list) {
    BSAutoReadLock lock(&list->Lock);
    list->Data.ForEach(findOutfit);
  } else if (pObjectReference) {
    TESContainer *container = (TESContainer *)TESForm_GetFormComponent(pObjectReference, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), findOutfit};
      TESContainer_ForEachContainerObject_4(container, visitor);
    }
  }
  return findOutfit.bFound;
}
}   // namespace f4m_1403fadc0

// @f4 0x1403fb730
// TESObjectREFR::FindNextUniqueID   tesobjectrefr.cpp:18569
namespace f4m_1403fb740 {
struct UniqueIDEntry
{
    uint16_t key;
    UniqueIDEntry* next;
};

extern "C" UniqueIDEntry DAT_1436ea488[];

struct UniqueIDTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t goodCount;
    UniqueIDEntry* sentinel;
    uint64_t allocatorPad;
    UniqueIDEntry* entries;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

void BSTScatterTableBase_dtor(void* table);

class CollectUsedUniqueIDsVisitor
{
public:
    CollectUsedUniqueIDsVisitor()
    {
        table.capacity = 0;
        table.freeCount = 0;
        table.goodCount = 0;
        table.sentinel = DAT_1436ea488;
        table.entries = 0;
    }

    ~CollectUsedUniqueIDsVisitor()
    {
        BSTScatterTableBase_dtor(&table);
    }

    bool Contains(uint16_t uniqueID) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, uniqueID, 0);
        if (table.entries)
        {
            UniqueIDEntry* entry = &table.entries[crc & (table.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uniqueID)
                        return true;
                    entry = entry->next;
                } while (entry && entry != table.sentinel);
            }
        }
        return false;
    }

    uint64_t pad00;
    UniqueIDTable table;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& visitor) const;

    uint64_t form;
    uint64_t stack;
};

template <class T>
struct InventoryItemArray
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    iterator begin() const { return iterator(size == 0 ? 0 : data); }
    iterator end() const { return iterator(size == 0 ? 0 : data + size); }
};

struct BGSInventoryList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray<BGSInventoryItem> items;
    uint64_t unk70;
    BSReadWriteLock rwLock;
};

struct ContainerCollector
{
    BGSInventoryItem* scratchItem;
    CollectUsedUniqueIDsVisitor* visitor;
};

struct TESBoundObject;
void* TESForm_GetFormComponent(TESBoundObject* form, uint32_t componentTag);
void TESContainer_ForEachContainerObject_5(void* container, ContainerCollector* collector);

class TESObjectREFR
{
public:
    unsigned short FindNextUniqueID() const; // src: PC_PDB_2019 0x1403fb740

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESBoundObject* baseObject;
    uint64_t unke8;
    uint64_t unkf0;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fb740
unsigned short TESObjectREFR::FindNextUniqueID() const
{
    uint16_t result = 0;
    CollectUsedUniqueIDsVisitor visitor;
    BGSInventoryList* list = pInventoryList;
    if (list)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->rwLock);
        for (InventoryItemArray<BGSInventoryItem>::iterator it = list->items.begin(), end = list->items.end(); it != end; ++it)
        {
            it->ForEachExtraList(visitor);
        }
    }
    else if (baseObject)
    {
        void* container = TESForm_GetFormComponent(baseObject, 0x544e4343);
        if (container)
        {
            ContainerCollector collector;
            collector.scratchItem = &BGSInventoryItem::GetScratchItem();
            collector.visitor = &visitor;
            TESContainer_ForEachContainerObject_5(container, &collector);
        }
    }

    uint16_t candidate = result;
    do
    {
        if (candidate >= 0xffff)
            break;
        ++candidate;
        if (!visitor.Contains(candidate))
            result = candidate;
    } while (result == 0);

    return result;
}
}   // namespace f4m_1403fb740

// @f4 0x1403fd590
// TESObjectREFR::RemoveAllFromLeveledItem   tesobjectrefr.cpp:17182
namespace f4m_1403fd5a0 {
class BSReadWriteLock;
class TESForm;
class BGSInventoryItem;
struct TBO_InstanceData {
    char pad00[0x60];
    TESForm* ammo;
};
class BGSInventoryList;
class BaseFormComponent;
class TESBoundObject;
class TESForm;
class TESObjectREFR;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);
extern BaseFormComponent* TESForm_GetFormComponent(TESForm* self, unsigned int auiComponentType);
extern BGSInventoryItem& BGSInventoryItem_GetScratchItem();
extern unsigned int BGSInventoryList_FindItemIndex(BGSInventoryList const* self, TESBoundObject const* apObject);
extern TBO_InstanceData* BGSInventoryItem_GetInstanceData(BGSInventoryItem const* self, unsigned int auiStackID);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern int BSTArray_ForEach_2(void* self, void* functor);
extern void TESContainer_ForEachContainerObject_6(BaseFormComponent* self, void* functor);

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

struct SmallArrayFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSReadWriteLock {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct SmallAllocator16 {
    SmallAllocator16() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() { return local ? static_cast<void*>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray() {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Push(const unsigned& item) {
        SmallArrayFunctor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = static_cast<SmallAllocator16*>(this);
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            unsigned* slot = static_cast<unsigned*>(GetData()) + index;
            if (slot)
                *slot = item;
        }
    }
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemsBase;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESForm {
public:
    char pad00[0x14];
    unsigned formID;
    char pad18[2];
    unsigned char formType;
};

class TESBoundObject : public TESForm {
public:
    char pad1c[0x1f8 - 0x1c];
    TESForm* ammo;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* object, int count) : object(object), count(count), reason(0), unk30(0), unk38(0), unk40(0) {}
    SmallUIntArray stackData;
    TESBoundObject* object;
    int count;
    unsigned reason;
    void* unk30;
    void* unk38;
    void* unk40;
};

struct FindLeveledItemObjectFunctor {
    FindLeveledItemObjectFunctor(unsigned formID) : formID(formID), pObject(0), unk10(0), stackID(0xffffffffu), count(0) {}
    unsigned formID;
    TESBoundObject* pObject;
    void* unk10;
    unsigned stackID;
    int count;
};

struct ContainerCallback {
    BGSInventoryItem* item;
    FindLeveledItemObjectFunctor* functor;
};

class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void RemoveItem(unsigned* apDropped, RemoveItemData& arData);

    void RemoveAllFromLeveledItem(TESForm* apLeveledItem);

    char pad08[0xe0 - 8];
    TESBoundObject* objectReference;
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fd5a0
void TESObjectREFR::RemoveAllFromLeveledItem(TESForm* apLeveledItem)
{
    if (!apLeveledItem)
        return;
    FindLeveledItemObjectFunctor findLevItem(apLeveledItem->formID);
    do {
        BGSInventoryList* list = pInventoryList;
        if (list) {
            BSAutoReadLock lock(&list->lock);
            BSTArray_ForEach_2(&list->items, &findLevItem);
        } else if (objectReference) {
            BaseFormComponent* container = TESForm_GetFormComponent(objectReference, 0x544e4343);
            if (container) {
                ContainerCallback callback;
                callback.item = &BGSInventoryItem_GetScratchItem();
                callback.functor = &findLevItem;
                TESContainer_ForEachContainerObject_6(container, &callback);
            }
        }
        if (findLevItem.pObject) {
            if (findLevItem.pObject->formType == 0x2b) {
                TBO_InstanceData* instance = 0;
                if (pInventoryList) {
                    unsigned index = BGSInventoryList_FindItemIndex(pInventoryList, findLevItem.pObject);
                    BGSInventoryItem* item = 0;
                    if (index < pInventoryList->itemsBase.size)
                        item = reinterpret_cast<BGSInventoryItem*>(static_cast<char*>(pInventoryList->items.data) + (unsigned long long)index * 16);
                    if (item)
                        instance = BGSInventoryItem_GetInstanceData(item, 0);
                }
                RemoveAllFromLeveledItem(instance ? instance->ammo : findLevItem.pObject->ammo);
            }
            unsigned stackID = findLevItem.stackID;
            RemoveItemData removeData(findLevItem.pObject, findLevItem.count);
            if (stackID != 0xffffffffu)
                removeData.stackData.Push(stackID);
            unsigned dropped;
            RemoveItem(&dropped, removeData);
        }
    } while (findLevItem.pObject);
}
}   // namespace f4m_1403fd5a0

// @f4 0x1403fd9f0
// TESObjectREFR::InitScripts   tesobjectrefr.cpp:16722
namespace f4m_1403fda00 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class ExtraDataList;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown1403fda00SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown1403fda00SinkArray sinks;
    Unknown1403fda00SinkArray pendingRegisters;
    Unknown1403fda00SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

template <int I, int J>
class BSUntypedPointerHandle;
template <class T, class Handle>
class BSPointerHandle;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void InitScripts();
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: f4decomp_symbols.json (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle)
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000aac0
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// The handle that points at nothing.  src: f4decomp_symbols.json
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;

// The handle of an object; the null handle for an object no reference holds.
// src: PC_PDB_2019 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && (apObject->uiRefCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return CreateHandle(apObject);
}

// src: PC_PDB_2019 0x140411410
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetHandle()
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown1403fda00ContextScope {
    explicit Unknown1403fda00ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1403fda00ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: f4decomp_symbols.json (TESObjectREFR_Events::SendInitScript)
namespace TESObjectREFR_Events {
void SendInitScript(const NiPointer<TESObjectREFR>& arspRef);
}

// Sends the reference's script init event unless the reference is deleted.
// src: PC_PDB_2019 0x1403fda00
void TESObjectREFR::InitScripts()
{
    if (!IsDeleted()) {
        Unknown1403fda00ContextScope scope(0x14);
        TESObjectREFR_Events::SendInitScript(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(GetHandle()));
    }
}
}   // namespace f4m_1403fda00

// @f4 0x1403fe2e0
// TESObjectREFR::GetEquippedObject   tesobjectrefr.cpp:17495
namespace f4m_1403fe2f0 {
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
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1,
};

// Finds the equipped instance of an object, or of a form type worn on a body part.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    FindEquippedObjectFunctor(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) : pObject(0), eBodyPart(aeBodyPart), eFormType(aeFormType), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    BIPED_OBJECT eBodyPart;
    ENUM_FORM_ID eFormType;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of a form type worn on the body part (an empty instance if there is none).
// src: PC_PDB_2019 0x1403fe2f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const
{
    FindEquippedObjectFunctor findIt(aeBodyPart, aeFormType);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).BGSInventoryItem_IsEquipped(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace f4m_1403fe2f0

// @f4 0x1403fe3e0
// TESObjectREFR::GetEquippedObject   tesobjectrefr.cpp:17505
namespace f4m_1403fe3f0 {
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
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    // Drops a reference; returns the count left.
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (TBO_InstanceData: BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    mutable BSReadWriteLock rwLock;
};

// Finds the equipped instance of an object.  src: PC_PDB_2019 (FindEquippedObjectFunctor; layout from its use)
class FindEquippedObjectFunctor
{
public:
    explicit FindEquippedObjectFunctor(TESBoundObject* apObject) : pObject(apObject), iStackIndex(-1), uiCount(0), Instance(0, 0) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObject;
    int iStackIndex;
    unsigned int uiCount;
    BGSObjectInstance Instance;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    BGSObjectInstance GetEquippedObject(TESBoundObject* apObject) const;

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// The equipped instance of the object in the reference's inventory (an empty instance if it is not equipped).
// src: PC_PDB_2019 0x1403fe3f0
BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject* apObject) const
{
    FindEquippedObjectFunctor findIt(apObject);
    const BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if ((*it).BGSInventoryItem_IsEquipped(0) && findIt(*it) != BSContainer::Continue)
                break;
        }
    }
    return findIt.Instance;
}
}   // namespace f4m_1403fe3f0

// @f4 0x1403fe5f0
// TESObjectREFR::RemoveAllObjectsWorn   tesobjectrefr.cpp:17809
namespace f4m_1403fe600 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;
class TESBoundObject;

// Unequips every worn stack of an item from the reference.  src: PC_PDB_2019 (CompletelyRemoveWornFunctor)
class CompletelyRemoveWornFunctor
{
public:
    TESObjectREFR* pRef;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    template <class F>
    void Unequip(F& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    void SetCachedWeightDirty();

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    virtual void RemoveAllObjectsWorn();

    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// Takes off everything the reference wears.
// src: PC_PDB_2019 0x1403fe600
void TESObjectREFR::RemoveAllObjectsWorn()
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        CompletelyRemoveWornFunctor completelyRemoveWorn = { this };
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                (*it).Unequip(completelyRemoveWorn);
        }
        pInventoryList->SetCachedWeightDirty();
    }
}
}   // namespace f4m_1403fe600

// @f4 0x1403fe8c0
// TESObjectREFR::RemoveMostValuableItem   tesobjectrefr.cpp:17833
namespace f4m_1403fe8d0 {
class TESBoundObject;
class BGSKeyword;
class TESObjectREFR;
class BGSInventoryItem;

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual void vfn_3();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual void vfn_71();
    virtual void vfn_72();
    virtual void vfn_73();
    virtual void vfn_74();
    virtual void vfn_75();
    virtual void vfn_76();
    virtual void vfn_77();
    virtual void vfn_78();
    virtual void vfn_79();
    virtual void vfn_80();
    virtual void vfn_81();
    virtual void vfn_82();
    virtual void vfn_83();
    virtual void vfn_84();
    virtual void vfn_85();
    virtual void vfn_86();
    virtual void vfn_87();
    virtual void vfn_88();
    virtual void vfn_89();
    virtual void vfn_90();
    virtual void vfn_91();
    virtual void vfn_92();
    virtual void vfn_93();
    virtual void vfn_94();
    virtual void vfn_95();
    virtual void vfn_96();
    virtual void vfn_97();
    virtual void vfn_98();
    virtual void vfn_99();
    virtual void vfn_100();
    virtual void vfn_101();
    virtual void vfn_102();
    virtual void vfn_103();
    virtual void vfn_104();
    virtual void vfn_105();
    virtual void vfn_106();
    virtual void vfn_107();
    virtual void vfn_108();
    virtual void vfn_109();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119();
    virtual void vfn_120();
    virtual void vfn_121();
    virtual void vfn_122();
    virtual void vfn_123();
    virtual void vfn_124();
    virtual void vfn_125();
    virtual void vfn_126();
    virtual void vfn_127();
    virtual void vfn_128();
    virtual void vfn_129();
    virtual void vfn_130();
    virtual void vfn_131();
    virtual void vfn_132();
    virtual void vfn_133();
    virtual void vfn_134();
    virtual void vfn_135();
    virtual void vfn_136();
    virtual void vfn_137();
    virtual void vfn_138();
    virtual void vfn_139();
    virtual void vfn_140();
    virtual void vfn_141();
    virtual void vfn_142();
    virtual void vfn_143();
    virtual void vfn_144();
    virtual void vfn_145();
    virtual void vfn_146();
    virtual void vfn_147();
    virtual void vfn_148();
    virtual void vfn_149();
    virtual void vfn_150();
    virtual void vfn_151();
    virtual void vfn_152();
    virtual void vfn_153();
    virtual void vfn_154();
    virtual void vfn_155();
    virtual void vfn_156();
    virtual void vfn_157();
    virtual void vfn_158();
    virtual void vfn_159();
    virtual void vfn_160();
    virtual void vfn_161();
    virtual void vfn_162();
    virtual void vfn_163();
    virtual void vfn_164();
    virtual void vfn_165();
    virtual void vfn_166();
    virtual void InitInventoryIfRequired(void* a_container);
    uint8_t pad08[0x08];
    union {
        uint32_t formFlags;
        struct {
            uint32_t padFlags0 : 5;
            uint32_t bDeleted : 1;
        };
    };
    uint8_t pad14[0x06];
    uint8_t formType;
    uint8_t pad1B[0x05];
    bool IsDeleted() const { return (formFlags & 0x20) != 0; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    uint32_t pad0C;
};

template <typename T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            BSHandleRefObject* refObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(m_pObject) + 0x20);
            if ((_InterlockedDecrement(&refObj->uiRefCount) & 0x3FF) == 0) {
                refObj->DeleteThis();
            }
        }
    }
};

class ExtraDataList {
public:
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& a_out, const TESBoundObject* a_filter);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiThreadID;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad14;

    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    bool HasData() const { return pData != 0; }
    void Deallocate();
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t pad04;
    union {
        void* pData;
        uint8_t local[16];
    };

    bool HasData() const { return bLocal || pData != 0; }
    void Deallocate();
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() {
        uiCapacity = 0;
        bLocal = 1;
    }
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* self);

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayBase_ctor(this);
    }

    ~BSTArray() {
        if (Allocator::HasData()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    template <typename U, typename OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& a_dest) const;
};

struct BGSInventoryItemLayout {
    TESBoundObject* object;
};

struct BGSInventoryList {
    uint8_t pad00[0x58];
    uint8_t data[0x20];
    BSReadWriteLock rwLock;
};

struct RemoveItemData {
    BSTArray<uint32_t, BSTSmallArrayHeapAllocator<16> > stackIDs;
    TESBoundObject* object;
    int32_t count;
    int32_t reason;
    TESObjectREFR* moveToRef;
    void* unk38;
    void* unk40;
};

struct LambdaCapture {
    BGSKeyword** apIgnoreKeyword;
    BGSInventoryItemLayout** pbestItem;
    int32_t* ibestVal;
    BSTArray<uint32_t, BSScrapArrayAllocator>* bestStackIDA;
};

extern "C" void* TESForm_GetFormComponent(TESForm* form, uint32_t componentId);
extern "C" void BSTArray_ForEach_3(void* invArray, LambdaCapture* lambda);

class Actor {
public:
    void* vtable;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xC0];
    TESForm* baseObject;
    uint8_t padE8[0x10];
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;

    TESBoundObject* RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog);
};

// src: PC_PDB_2019 0x1403fe8d0
TESBoundObject* TESObjectREFR::RemoveMostValuableItem(TESObjectREFR* apOtherContainer, bool abOwner, BGSKeyword* apIgnoreKeyword, bool abDog) {
    TESBoundObject* pResult = 0;
    NiPointer<TESObjectREFR> spdroppedWeapon;
    spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);

    if (apOtherContainer) {
        TESObjectREFR* pActor = (apOtherContainer->formType == 0x41) ? apOtherContainer : 0;
        if (spdroppedWeapon.m_pObject && !spdroppedWeapon.m_pObject->IsDeleted() && pActor && !abDog) {
            typedef void (*PickUpObjectFn)(TESObjectREFR*, TESObjectREFR*, int32_t, bool);
            (*reinterpret_cast<PickUpObjectFn**>(pActor))[0x760 / 8](pActor, spdroppedWeapon.m_pObject, 1, true);
        }
    }

    if (this == apOtherContainer) {
        return 0;
    }
    if (!pInventoryList) {
        TESForm* pBase = baseObject;
        if (pBase) {
            void* pContainer = TESForm_GetFormComponent(pBase, 0x544E4343);
            if (pContainer) {
                InitInventoryIfRequired(pContainer);
            }
        }
    }
    if (!pInventoryList) {
        return 0;
    }
    {
        {
            BGSInventoryItemLayout* pbestItem = 0;
            BSTArray<uint32_t, BSScrapArrayAllocator> bestStackIDA;
            int32_t ibestVal = 0;
            {
                BGSInventoryList* pInv = pInventoryList;
                LambdaCapture capture;
                capture.apIgnoreKeyword = &apIgnoreKeyword;
                capture.pbestItem = &pbestItem;
                capture.ibestVal = &ibestVal;
                capture.bestStackIDA = &bestStackIDA;
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pInv->rwLock);
                BSTArray_ForEach_3(pInv->data, &capture);
            }

            if (pbestItem) {
                pResult = pbestItem->object;
                RemoveItemData rem;
                rem.object = pResult;
                rem.count = 0x7FFFFFFF;
                rem.moveToRef = apOtherContainer;
                rem.unk38 = 0;
                rem.unk40 = 0;
                rem.reason = abOwner ? 1 : 0;
                bestStackIDA.CopyTo(rem.stackIDs);
                uint32_t handle;
                typedef void (*RemoveItemFn)(TESObjectREFR*, uint32_t*, RemoveItemData*);
                (*reinterpret_cast<RemoveItemFn**>(this))[0x368 / 8](this, &handle, &rem);
            }
        }
    }

    return pResult;
}
}   // namespace f4m_1403fe8d0

// @f4 0x1403ffe90
// TESObjectREFR::GetKeywordItemCount   tesobjectrefr.cpp:20294
namespace f4m_1403ffea0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: reasoned (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESForm;
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSKeyword;
class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSKeywordForm::GetFormAsKeywordForm)
class BGSKeywordForm
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted; next stack at 0x10, count at 0x20, flags at 0x24)
    class Stack
    {
    public:
        enum
        {
            EQUIP_STATE_MASK = 7,   // src: reasoned (the equip-state bits of the flags)
        };

        virtual ~Stack();

        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        bool IsEquipped() const { return (usFlags & EQUIP_STATE_MASK) != 0; }

        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        void* spExtra;             // 0x18
        unsigned int iCount;       // 0x20
        unsigned short usFlags;    // 0x24
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        Stack* pStack = pStackData;
        while (eResult == BSContainer::Continue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->pNextStack;
        }
        return eResult;
    }

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    unsigned int uiPad70;
    float fCachedWeight;
    mutable BSReadWriteLock RWLock;
};

// TESForm::GetFormComponent (PC_PDB_2019 0x140154b60; no map name)
TESContainer* TESForm_GetFormComponent(const TESBoundObject* apForm, unsigned int auiComponentType);

// Counts the items of a type whose stacks have the keyword, optionally only equipped ones.
struct KeywordItemCountFunctor   // src: reasoned name
{
    KeywordItemCountFunctor(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly, BSScrapArray<TESForm*>* apOutObjects)
        : pOutObjects(apOutObjects), pKeywordForm(0), pKeyword(apKeyword), pCurrentObject(0), uiCount(0),
          eFilterType(aeFilterType), bEquippedOnly(abEquippedOnly)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
        if (!eFilterType || (arItem.pObject && arItem.pObject->cFormType == eFilterType))
        {
            pCurrentObject = arItem.pObject;
            arItem.ForEachStack(*this);
        }
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pKeywordForm))
        {
            uiCount += arStack.iCount;
            if (pOutObjects)
                AddUnique(*pOutObjects, pCurrentObject);
        }
        return BSContainer::Continue;
    }

    BSScrapArray<TESForm*>* pOutObjects;
    BGSKeywordForm* pKeywordForm;
    const BGSKeyword* pKeyword;
    TESForm* pCurrentObject;
    unsigned int uiCount;
    ENUM_FORM_ID eFilterType;
    bool bEquippedOnly;
};

// The captures of the lambda handed to TESContainer::ForEachContainerObject (the scratch item, then the functor).
struct ContainerObjectVisitor   // src: reasoned (the lambda's capture block)
{
    BGSInventoryItem& rScratchItem;
    KeywordItemCountFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_7(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                     BSScrapArray<TESForm*>* apOutObjects) const;

    char cTESForm[0xe0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR[0x10];
    BGSInventoryList* pInventoryList;
};

// How many items with the keyword the reference holds (in its inventory, or its base container).
// src: PC_PDB_2019 0x1403ffea0
unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm*>* apOutObjects) const
{
    KeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(&pList->RWLock);
        pList->DataA.ForEach(func);
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? TESForm_GetFormComponent(pObjectReference, 'TNCC') : 0;   // src: reasoned (the container component's type)
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_7(pContainer, kVisitor);
        }
    }
    return func.uiCount;
}
}   // namespace f4m_1403ffea0

// @f4 0x140400360
// TESObjectREFR::GetComponentItemCount   tesobjectrefr.cpp:20384
namespace f4m_140400370 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct Obj400370 {
    uint8_t unk00[0xe0];
    void* ptrE0;
    uint8_t unkE8[0x10];
    InnerF8* innerF8;
};

struct Args400370 {
    void** pArg2;
    uint8_t* pArg3;
    uint32_t* pRes;
};

struct Pair400370 {
    void* a;
    Args400370* b;
};

extern void BSTArray_ForEach_4(void* sub58, Args400370* args);
extern void* TESForm_GetFormComponent(void* ptrE0, uint32_t tag);
extern void* BGSInventoryItem_GetScratchItem();
extern void TESContainer_ForEachContainerObject_8(void* sub, Pair400370* pair);

// src: PC_PDB_2019 0x140400370
uint32_t fn_140400370(Obj400370* self, void* arg2, uint8_t arg3) {
    uint32_t res = 0;
    Args400370 args;
    args.pArg2 = &arg2;
    args.pArg3 = &arg3;
    args.pRes = &res;
    InnerF8* inner = self->innerF8;
    if (inner) {
        {
            ScopedReadLock guard(&inner->lock78);
            BSTArray_ForEach_4(inner->sub58, &args);
        }
        return res;
    }
    if (self->ptrE0) {
        void* sub = TESForm_GetFormComponent(self->ptrE0, 0x544e4343);
        if (sub) {
            Pair400370 pair;
            pair.a = BGSInventoryItem_GetScratchItem();
            pair.b = &args;
            TESContainer_ForEachContainerObject_8(sub, &pair);
        }
        return res;
    }
    return 0;
}
}   // namespace f4m_140400370

// @f4 0x140400630
// TESObjectREFR::GetPermanentActorValue   tesobjectrefr.cpp:22614
namespace f4m_140400640 {
struct Target {
    uint8_t pad0[0x18];
    uint8_t sub[1];
};

struct Inner {
    uint8_t pad0[0x8];
    uint8_t table[0x18];
    uint8_t lock[1];
};

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
Target* BaseExtraList_GetExtraData(void*, uint8_t);
float* ActorValueStorage_GetModifiers(void*, void*);

struct Guard {
    void* p;
    Guard(void* q) : p(q) { BSReadWriteLock_LockForRead(p); }
    ~Guard() { if (p) BSReadWriteLock_UnlockRead(p); }
};

class Entity {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetBase();
    float Compute(void* key);
    uint8_t pad8[0xa0];
    Inner* inner;
};

float Entity::Compute(void* key)
{
    float base = GetBase();
    Inner* in = inner;
    Target* t;
    {
        Guard g(in->lock);
        t = BaseExtraList_GetExtraData((uint8_t*)in + 8, 0xc2);
    }
    if (t)
    {
        void* sub = t->sub;
        if (sub)
        {
            float* p = ActorValueStorage_GetModifiers(sub, key);
            base = base + (p ? *p : 0.0f);
        }
    }
    return base;
}
}   // namespace f4m_140400640

// @f4 0x1404006d0
// TESObjectREFR::GetBaseActorValue   tesobjectrefr.cpp:22631
namespace f4m_1404006e0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct InnerA8 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Entry4006e0 {
    uint8_t unk00[0x18];
    uint8_t sub18[8];
};

struct Arg4006e0 {
    uint8_t unk00[0x184];
    float f184;
};

struct Obj4006e0 {
    uint8_t unk00[0x88];
    void* ptr88;
    uint8_t unk90[0x18];
    InnerA8* innerA8;
};

extern Entry4006e0* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern float ActorValueStorage_GetBaseActorValue(void* sub18, Arg4006e0* arg);
extern void* TESForm_GetFormComponent(void* ptr88, uint32_t tag);
extern float BGSPropertySheet_GetPropertyValue(void* p, Arg4006e0* arg);

// src: PC_PDB_2019 0x1404006e0
float fn_1404006e0(Obj4006e0* self, Arg4006e0* arg) {
    float val = arg->f184;
    InnerA8* inner = self->innerA8;
    Entry4006e0* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0xc2);
    }
    if (e && e->sub18) {
        val = ActorValueStorage_GetBaseActorValue(e->sub18, arg);
    }
    void* p = TESForm_GetFormComponent(self->ptr88, 0x53525043);
    if (p) {
        val += BGSPropertySheet_GetPropertyValue(p, arg);
    }
    return val;
}
}   // namespace f4m_1404006e0

// @f4 0x140400a90
// TESObjectREFR::GetModifier   tesobjectrefr.cpp:22792
namespace f4m_140400aa0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
};
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    __forceinline explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        BSReadWriteLock_LockForRead(lock);
    }
    __forceinline ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

struct ValueKey;
struct ValueTable;
float* ActorValueStorage_GetModifiers(ValueTable* table, ValueKey* key);

struct ValueExtra {
    uint8_t unk00[0x18];
    uint8_t table[8];
};

struct BaseExtraList;
ValueExtra* BaseExtraList_GetExtraData(BaseExtraList* list, uint8_t type);

struct ExtraDataList {
    uint64_t unk00;
    uint8_t list[0x18];
    BSReadWriteLock lock;
};

struct ValueOwner {
    float TESObjectREFR_GetModifier(int32_t index, ValueKey* key);

    uint8_t unk00[0xa8];
    ExtraDataList* extraList;
};

// Reads value index of the key's table in extra data 0xC2.
float ValueOwner::TESObjectREFR_GetModifier(int32_t index, ValueKey* key) {
    ExtraDataList* extras = extraList;
    ValueExtra* extra;
    {
        BSAutoReadLock locker(&extras->lock);
        extra = BaseExtraList_GetExtraData(reinterpret_cast<BaseExtraList*>(extras->list), 0xc2);
    }
    if (extra) {
        ValueTable* table = reinterpret_cast<ValueTable*>(extra->table);
        if (table) {
            float* values = ActorValueStorage_GetModifiers(table, key);
            if (values) {
                return values[index];
            }
        }
    }
    return 0.0f;
}
}   // namespace f4m_140400aa0

// @f4 0x140401540
// TESObjectREFR::UsesStaticVisibility   tesobjectrefr.cpp:23113
namespace f4m_140401550 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadAndWriteLockPolicy: the read side)
template <class T>
struct BSAutoReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSet over a scatter table: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key kKey;
        Entry* pNext;
    };

    // Whether the key is in the set.
    __forceinline bool Contains(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == aKey)
                        return true;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return false;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// src: PC_PDB_2019 (ExtraDataList: the list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    char cData00[0x08];
    BaseExtraList kExtraData;       // 0x08
    char cData09[0x20 - 0x09];
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// The cell extra (type 0x15) listing the form IDs of the references drawn with static visibility (names assumed).
class ExtraStaticVisibilityRefs
{
public:
    enum
    {
        EXTRA_TYPE = 0x15
    };

    char cData00[0x18];
    BSTSet<unsigned int> RefIDs;   // 0x18
};

// src: PC_PDB_2019 (TESObjectCELL: its extra data at 0x48)
class TESObjectCELL
{
public:
    char cData00[0x48];
    ExtraDataList* pExtraList;   // 0x48
};

// src: PC_PDB_2019 (TESForm: its form ID at 0x14)
class TESForm
{
public:
    bool IsCreated() const;

    char cData00[0x14];
    unsigned int uiFormID;   // 0x14
};

// src: PC_PDB_2019 (TESObjectREFR: its cell at 0xb8)
class TESObjectREFR : public TESForm
{
public:
    bool UsesStaticVisibility(bool* apbOutHasAnims) const;

    char cData18[0xb8 - 0x18];
    TESObjectCELL* pParentCell;   // 0xb8
};

// Whether the reference is one its cell draws with static visibility; references created at run time never are.
// (This build does not report animations through apbOutHasAnims.)
// src: PC_PDB_2019 0x140401550
bool TESObjectREFR::UsesStaticVisibility(bool* apbOutHasAnims) const
{
    bool bResult = false;
    if (!IsCreated())
    {
        const TESObjectCELL* pCell = pParentCell;
        if (pCell)
        {
            ExtraDataList* pExtraList = pCell->pExtraList;
            const ExtraStaticVisibilityRefs* pExtra;
            {
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kLock(pExtraList->kExtraRWLock);
                pExtra = reinterpret_cast<const ExtraStaticVisibilityRefs*>(pExtraList->kExtraData.GetExtraData(ExtraStaticVisibilityRefs::EXTRA_TYPE));
            }
            if (pExtra)
                bResult = pExtra->RefIDs.Contains(uiFormID);
        }
    }
    return bResult;
}
}   // namespace f4m_140401550

// @f4 0x140401630
// TESObjectREFR::RegisterWithPrecomputedVisibility   tesobjectrefr.cpp:23294
namespace f4m_140401640 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject;
class TESObjectCELL;
struct BSExtraData;

// src: PC_PDB_2019 (NiLight, BSLight: reference counted)
class NiLight : public NiRefObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT: the light of a reference and its renderer light)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 0x00
    NiPointer<BSLight> spBSLight;     // 0x08
    float fFade;                      // 0x10
};

// src: PC_PDB_2019 (BSTTuple<void (*)(void*, bool), void*>)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}

    T1 first;
    T2 second;
};

typedef void (*VisibilityCallback)(void* apData, bool abVisible);

bool TryCopyExtraDataValue(void* apExtraList, void* apValue);   // ExtraDataList::GetLight (the map files it under this name)

namespace
{
    void UpdateLightVisibility(void* apLight, bool abVisible);
}

namespace BSPrecomputedVisibility
{
    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiFormID, bool abOpen);
    }

    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
}

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObject, const BSTTuple<VisibilityCallback, void*>& arCallback);
    void UpdateIDto3DMap(unsigned int auiFormID, NiAVObject* apObject);
}

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
};

// src: PC_PDB_2019 (TESForm: the form flags at 0x10, the id at 0x14, the in-game flags at 0x18, the type at 0x1a)
class TESForm
{
public:
    virtual void unresolved_vfunc_form_000();
    virtual void unresolved_vfunc_form_001();
    virtual void unresolved_vfunc_form_002();
    virtual void unresolved_vfunc_form_003();
    virtual void unresolved_vfunc_form_004();
    virtual void unresolved_vfunc_form_005();
    virtual void unresolved_vfunc_form_006();
    virtual void unresolved_vfunc_form_007();
    virtual void unresolved_vfunc_form_008();
    virtual void unresolved_vfunc_form_009();
    virtual void unresolved_vfunc_form_010();
    virtual void unresolved_vfunc_form_011();
    virtual void unresolved_vfunc_form_012();
    virtual void unresolved_vfunc_form_013();
    virtual void unresolved_vfunc_form_014();
    virtual void unresolved_vfunc_form_015();
    virtual void unresolved_vfunc_form_016();
    virtual void unresolved_vfunc_form_017();
    virtual void unresolved_vfunc_form_018();
    virtual void unresolved_vfunc_form_019();
    virtual void unresolved_vfunc_form_020();
    virtual void unresolved_vfunc_form_021();
    virtual void unresolved_vfunc_form_022();
    virtual void unresolved_vfunc_form_023();
    virtual void unresolved_vfunc_form_024();
    virtual void unresolved_vfunc_form_025();
    virtual void unresolved_vfunc_form_026();
    virtual void unresolved_vfunc_form_027();
    virtual void unresolved_vfunc_form_028();
    virtual void unresolved_vfunc_form_029();
    virtual void unresolved_vfunc_form_030();
    virtual void unresolved_vfunc_form_031();
    virtual void unresolved_vfunc_form_032();
    virtual void unresolved_vfunc_form_033();
    virtual void unresolved_vfunc_form_034();
    virtual void unresolved_vfunc_form_035();
    virtual void unresolved_vfunc_form_036();
    virtual void unresolved_vfunc_form_037();
    virtual void unresolved_vfunc_form_038();
    virtual void unresolved_vfunc_form_039();
    virtual void unresolved_vfunc_form_040();
    virtual void unresolved_vfunc_form_041();
    virtual void unresolved_vfunc_form_042();
    virtual void unresolved_vfunc_form_043();
    virtual void unresolved_vfunc_form_044();
    virtual void unresolved_vfunc_form_045();
    virtual void unresolved_vfunc_form_046();
    virtual void unresolved_vfunc_form_047();
    virtual void unresolved_vfunc_form_048();
    virtual void unresolved_vfunc_form_049();
    virtual void unresolved_vfunc_form_050();
    virtual void unresolved_vfunc_form_051();
    virtual void unresolved_vfunc_form_052();
    virtual void unresolved_vfunc_form_053();
    virtual void unresolved_vfunc_form_054();
    virtual void unresolved_vfunc_form_055();
    virtual void unresolved_vfunc_form_056();
    virtual void unresolved_vfunc_form_057();
    virtual void unresolved_vfunc_form_058();
    virtual void unresolved_vfunc_form_059();
    virtual void unresolved_vfunc_form_060();
    virtual void unresolved_vfunc_form_061();
    virtual void unresolved_vfunc_form_062();
    virtual void unresolved_vfunc_form_063();
    virtual void unresolved_vfunc_form_064();
    virtual void unresolved_vfunc_form_065();
    virtual void unresolved_vfunc_form_066();
    virtual void unresolved_vfunc_form_067();
    virtual void unresolved_vfunc_form_068();
    virtual void unresolved_vfunc_form_069();
    virtual void unresolved_vfunc_form_070();
    virtual void unresolved_vfunc_form_071();
    virtual void unresolved_vfunc_form_072();
    virtual void unresolved_vfunc_form_073();
    virtual void unresolved_vfunc_form_074();
    virtual void unresolved_vfunc_form_075();
    virtual void unresolved_vfunc_form_076();
    virtual void unresolved_vfunc_form_077();
    virtual void unresolved_vfunc_form_078();
    virtual void unresolved_vfunc_form_079();
    virtual bool IsLightOn() const;   // slot 80 (+0x280): name assumed

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    unsigned char ucFormType;       // 0x1a
};

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool IsHidden() const
    {
        const bool bResult = (usFlags >> 13) & 1;
        return bResult;
    }
};

enum
{
    FORM_TYPE_LIGH = 0x22,
    EXTRA_DOOR_STATE = 0x6d   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slots 139/140; the parent cell at 0xb8, the base object at 0xe0, the
// loaded data at 0xf0, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D() const;                     // slot 140 (+0x460): overloads are laid out in reverse
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    bool UsesStaticVisibility(bool* apbDoor = 0) const;
    bool IsInitiallyDisabled() const
    {
        const bool bResult = (usInGameFlags >> 2) & 1;
        return bResult;
    }
    bool Is3DHidden() const
    {
        if (pLoadedData)
            return (pLoadedData->usFlags >> 13) & 1;
        return false;
    }
    bool IsFormFlag14Set() const
    {
        const bool bResult = (uiFormFlags >> 14) & 1;
        return bResult;
    }
    bool IsMarker() const;
    void RegisterWithPrecomputedVisibility() const;

    char cData08[0x10 - 0x08];
    unsigned int uiFormFlags;       // 0x10
    unsigned int uiFormID;          // 0x14
    unsigned short usInGameFlags;   // 0x18
    char cData1A[0xb8 - 0x1a];
    TESObjectCELL* pParentCell;     // 0xb8
    char cDataC0[0xe0 - 0xc0];
    TESForm* pObjectReference;      // 0xe0
    char cDataE8[0xf0 - 0xe8];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char cDataF8[0x100 - 0xf8];
    ExtraDataList* pExtraList;      // 0x100
};

extern TES* tes_f;                                                  // the TES singleton
extern TESObjectREFR* pPlayer;                                        // the player
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;     // the multi-cell visibility data
extern bool DAT_1436d9990;

// Registers the reference's 3D with the precomputed visibility system, once its cell is loaded.
// src: PC_PDB_2019 0x140401640
void TESObjectREFR::RegisterWithPrecomputedVisibility() const
{
    if (!Get3D() || !pParentCell || !tes_f->IsCellLoaded(pParentCell, true))
        return;
    if (UsesStaticVisibility())
    {
        if (pExtraList->GetByType(EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
        return;
    }
    if (IsInitiallyDisabled() && Is3DHidden() && !DAT_1436d9990)
        return;
    NiAVObject* p3D = Get3D();
    if (pObjectReference->ucFormType == FORM_TYPE_LIGH)
    {
        if (pObjectReference->IsLightOn())
        {
            REFR_LIGHT light;
            TryCopyExtraDataValue(pExtraList, &light);
            if (light.spLight)
            {
                DAT_1458d0aa8->RegisterDynamicObject(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)));
                if (light.spBSLight && !IsFormFlag14Set())
                {
                    const BSTTuple<VisibilityCallback, void*> callback(UpdateLightVisibility, light.spBSLight);
                    BSPreCulledObjects::AddVisibilityCallBackForObj(reinterpret_cast<NiAVObject*>(static_cast<NiLight*>(light.spLight)), callback);
                }
            }
        }
        else
            DAT_1458d0aa8->RegisterDynamicObject(p3D);
    }
    else if (p3D != pPlayer->Get3D(true) && !IsMarker())
        DAT_1458d0aa8->RegisterDynamicObject(p3D);
    BSPreCulledObjects::UpdateIDto3DMap(uiFormID, 0);
}
}   // namespace f4m_140401640

// @f4 0x140401800
// TESObjectREFR::UnregisterFromPrecomputedVisibility   tesobjectrefr.cpp:23362
namespace f4m_140401810 {
// src: PC_PDB_2019 0x140401810
// TESObjectREFR::UnregisterFromPrecomputedVisibility (Shared/TESForms/World/TESObjectREFR.cpp): takes the reference
// out of the precomputed-visibility data. A marker light unregisters its light node; a reference with static
// visibility that has door-state extra data first marks its door as open; everything else unregisters its 3D.

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            uint32_t newRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (newRefCount == 0)
                pObject->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class NiLight : public NiAVObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;       // 00
    NiPointer<BSLight> spBSLight;     // 08
    float fWantDimmer;                // 10
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;               // 00
    BSExtraData** ppTail;             // 08
    unsigned char* pFlags;            // 10
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;      // 00
    unsigned int uiLockCount;         // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    enum
    {
        EXTRA_DOOR_STATE = 0x6D       // the extra data that ties a door to its precomputed-visibility door state
    };

    bool GetLight(REFR_LIGHT& aLight) const;

    __forceinline BSExtraData* GetByType(unsigned char aeType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    volatile long uiRefCount;                 // 00
    BaseExtraList ExtraData;                  // 08
    mutable BSReadWriteLock ExtraRWLock;      // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
    class MultiCellVisibilityData
    {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };

    namespace DoorStateData
    {
        void SetDoorIDOpen(unsigned int auiDoorID, bool abOpen);
    }
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;   // MultiCellVisibilityData::pinstance

// src: PC_PDB_2019 (TESForm, reduced: virtual slots listed up to TESObject::IsMarker)
class TESForm
{
public:
    enum
    {
        kLIGH = 0x22
    };

    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();

    void* pSourceFiles;               // 08
    unsigned int uiFormFlags;         // 10
    unsigned int uiFormID;            // 14
    unsigned short usInGameFormFlags; // 18
    unsigned char cFormType;          // 1a
};

// src: PC_PDB_2019 (TESObject)
class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESBoundObject : public TESObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    bool UsesStaticVisibility(bool* apbIsDoor = 0) const;
    void UnregisterFromPrecomputedVisibility() const;

    char cBaseData20[0xc0];                        // 20 the other bases and fields up to OBJ_REFR's base object
    TESBoundObject* pObjectReference;              // e0 data.objectReference
    char cData28[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;    // 100
};

void TESObjectREFR::UnregisterFromPrecomputedVisibility() const
{
    TESBoundObject* pBase = pObjectReference;
    if (pBase->cFormType == kLIGH)
    {
        if (pBase->IsMarker())
        {
            REFR_LIGHT light;
            spExtraList->GetLight(light);
            if (light.spLight)
                DAT_1458d0aa8->UnregisterDynamicObject(light.spLight);
            return;
        }
    }
    else if (UsesStaticVisibility())
    {
        if (spExtraList->GetByType(ExtraDataList::EXTRA_DOOR_STATE))
            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
    }
    BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = DAT_1458d0aa8;
    pVisibility->UnregisterDynamicObject(Get3D());
}
}   // namespace f4m_140401810

// @f4 0x140401960
// TESObjectREFR::DropAddOn3DReplacement   tesobjectrefr.cpp:16482
namespace f4m_140401970 {
class __declspec(align(16)) NiPoint4 {
public:
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float m_pt[4];
  };
  void Set(float a, float b, float c, float d) {
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.v.x, other.v.y, other.v.z, other.v.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class BSFadeNode;
class NiAVObject;
class TESObjectREFR;
class NiNode;
class NiCollisionObject;
struct NiBound {
  NiPoint3 center;
  float radius;
};
template <class T> struct NiTFlags {
  T bits;
  bool IsSet(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
};
struct SceneMethods {
  void *objectMethods[6];
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char objectNet[0x20];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  NiTransform m_kPreviousWorld;
  NiCollisionObject *m_spCollisionObject;
  NiTFlags<unsigned __int64> m_uFlags;
  TESObjectREFR *pUserData;
  bool HasFlag(unsigned bit) const { return m_uFlags.IsSet(bit); }
};
class BSFadeNode : public NiAVObject {};
class hknpBSWorld;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const *);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class TESObjectCELL;
struct ReferenceMethods {
  void *formAndReferenceMethods[133];
  void (*InitHavok)(TESObjectREFR *);
  void *sceneMethods[2];
  void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
};
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0x98];
  TESObjectCELL *pParentCell;
  void DropAddOn3DReplacement(NiAVObject *);
  void CheckAnimsNeedTransformUpdates(BSFadeNode &) const;
  void Set3DSimple(NiAVObject *, bool);
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern bool bhkWorld_RemoveObjects(NiAVObject *, bool, bool);
extern void TESObjectCELL_AttachReference3D(TESObjectCELL *, TESObjectREFR *, bool, bool);
extern void bhkUtilFunctions_MoveFirstCollisionObjectToRoot(NiAVObject &, NiAVObject *);
extern bool bhkWorld_SetMotion(NiAVObject *, int, bool, bool, bool);
extern void bhkUtilFunctions_SetLayer(NiAVObject *, int);
// src: PC_PDB_2019 0x140401970
void TESObjectREFR::DropAddOn3DReplacement(NiAVObject *ap3d) {
  if (!ap3d || !ap3d->HasFlag(14))
    return;
  BSFadeNode *fade = ap3d->methods->IsFadeNode(ap3d);
  if (!fade || !pParentCell)
    return;
  CheckAnimsNeedTransformUpdates(*fade);
  WorldLock lock(TESObjectCELL_GetbhkWorld(pParentCell));
  ap3d->m_kLocal.translate = ap3d->m_kWorld.translate;
  for (int row = 0; row < 2; ++row)
    ap3d->m_kLocal.rotate.m_pEntry[row] = ap3d->m_kWorld.rotate.m_pEntry[row];
  const NiPoint4 &src = ap3d->m_kWorld.rotate.m_pEntry[2];
  NiPoint4 &dst = ap3d->m_kLocal.rotate.m_pEntry[2];
  const float x = src.v.x;
  const float w = src.v.w;
  const float z = src.v.z;
  const float y = src.v.y;
  dst.v.x = x;
  ReferenceMethods *methods = *reinterpret_cast<ReferenceMethods **>(this);
  dst.v.y = y;
  dst.v.z = z;
  dst.v.w = w;
  methods->Set3D(this, 0, true);
  Set3DSimple(ap3d, true);
  bhkWorld_RemoveObjects(ap3d, true, false);
  fade->pUserData = this;
  TESObjectCELL_AttachReference3D(pParentCell, this, false, false);
  bhkUtilFunctions_MoveFirstCollisionObjectToRoot(*ap3d, 0);
  bhkWorld_SetMotion(ap3d, 1, true, true, true);
  (*reinterpret_cast<ReferenceMethods **>(this))->InitHavok(this);
  bhkUtilFunctions_SetLayer(ap3d, 5);
}
}   // namespace f4m_140401970

// @f4 0x140401f80
// TESObjectREFR::GetMagicCaster   tesobjectrefr.cpp:12094
namespace f4m_140401f90 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    virtual ~BSExtraData();
    BSExtraData* pNext;   // 08
    uint64_t unk10;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aeType) const {
        BSAutoReadLock kLocker(&kExtraRWLock);
        return kExtraList.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoWriteLock kLocker(&kExtraRWLock);
        return kExtraList.AddExtra(apExtra);
    }
    uint64_t unk00;
    BaseExtraList kExtraList;                  // 08
    mutable BSReadWriteLock kExtraRWLock;      // 20
};

class MagicCaster {
public:
    virtual ~MagicCaster();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster {
public:
    ExtraMagicCaster();
};

class TESObjectREFR;

class NonActorMagicCaster : public ExtraMagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* apRef) : pCasterReference(apRef), kState() {}
    virtual ~NonActorMagicCaster();
    TESObjectREFR* pCasterReference;   // 60
    struct State { State() : uiFlags(0) {} uint32_t uiFlags; } kState;   // 68
};

namespace MagicSystem {
enum CastingSource { kLeftHand = 0, kRightHand = 1, kOther = 2, kInstant = 3 };
}

class TESObjectREFR {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void AddChange(uint32_t auiChangeFlags);

    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    ExtraDataList* spExtraList;   // 100
};

// src: PC_PDB_2019 0x140401f90
MagicCaster* TESObjectREFR::GetMagicCaster(MagicSystem::CastingSource) {
    BSAutoWriteLock kLocker(&spExtraList->kExtraRWLock);
    NonActorMagicCaster* pCaster = dynamic_cast<NonActorMagicCaster*>(spExtraList->GetByType(0x31));
    if (!pCaster) {
        pCaster = new NonActorMagicCaster(this);
        spExtraList->AddExtra(pCaster);
        AddChange(0x80000000);
    }
    return pCaster;
}
}   // namespace f4m_140401f90

// @f4 0x1404023e0
// TESObjectREFR::FilteredAddObject   tesobjectrefr.cpp:12281
namespace f4m_1404023f0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiObjectNET : public NiObject {
    BSFixedString name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
};

struct NiTransform { float rotation[3][4]; NiPoint3 translate; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;

public:
    enum { SELECTIVE_UPDATE = 2, SELECTIVE_UPDATE_TRANSFORMS = 4, SELECTIVE_UPDATE_RIGID = 16 };
    uint64_t flags;
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }

protected:
    NiAVObject* m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};
class bhkWorld;
namespace bhkWorldNS {
    enum OBJECTACTION : int;
    struct ObjectRecData {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        union UDATA { uintptr_t words[5]; } uDataA;
        bool bRecurse;
    };
}

class bhkWorld {
public:
    static void AddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
enum ENUM_FORM_ID { kLIGH = 0x22 };

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {
    unsigned char boundObjectFields[0x68 - sizeof(TESObject)];
};
class TESBoundAnimObject : public TESBoundObject {};

struct OBJ_LIGH {
    enum { kCanCarryBit = 1 };
    int32_t time;
    uint32_t radius, color, flags;
};

class TESObjectLIGH : public TESBoundAnimObject {
    unsigned char formComponents[0x148 - sizeof(TESBoundAnimObject)];
    OBJ_LIGH data;

public:
    bool CanCarry() const { return (data.flags >> OBJ_LIGH::kCanCarryBit) & 1; }
};

class TESContainer {
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    unsigned char interfacesAndEvents[0xb8 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

public:
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    static void FilteredAddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data);
};

extern SettingT<INISettingCollection> bPreventHavokAddAll;
extern SettingT<INISettingCollection> bPreventHavokAddClutter;

// src: PC_PDB_2019 0x1404023f0
void TESObjectREFR::FilteredAddObject(bhkNPCollisionObject* object, bhkWorldNS::ObjectRecData& data)
{
    if (!bPreventHavokAddAll.uValue.b) {
        bool add = true;
        if (bPreventHavokAddClutter.uValue.b && object) {
            NiAVObject* sceneObject = object->GetSceneObject();
            NiPointer<TESObjectREFR> reference = FindReferenceFor3D(sceneObject);
            if (reference && reference->GetObjectReference() &&
                TESContainer::ContainerCanHoldType(reference->GetObjectReference()->GetFormType())) {
                add = false;
                TESObjectLIGH* light = 0;
                if (reference->GetObjectReference()->GetFormType() == kLIGH)
                    light = static_cast<TESObjectLIGH*>(reference->GetObjectReference());
                if (light && !light->CanCarry())
                    add = true;
                if (!add) {
                    sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
                    sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
                    data.bRecurse = false;
                }
            }
        }
        if (add)
            bhkWorld::AddObject(object, data);
    } else {
        NiAVObject* sceneObject = object->GetSceneObject();
        sceneObject->flags &= ~(NiAVObject::SELECTIVE_UPDATE | NiAVObject::SELECTIVE_UPDATE_TRANSFORMS);
        sceneObject->flags |= NiAVObject::SELECTIVE_UPDATE_RIGID;
        data.bRecurse = false;
    }
}
}   // namespace f4m_1404023f0

// @f4 0x140402670
// TESObjectREFR::InitHavok   tesobjectrefr.cpp:12654
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
#pragma push_macro("VIRTUAL_SLOT")
namespace f4m_140402680 {
class TESObjectREFR;
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiNode;
class BGSPrimitive;
class hclBSWorld;
class BSExtraData;

enum FormType : uint32_t {
    kAcousticSpace = 0x13,
    kActivator = 0x1b,
    kDoor = 0x20,
    kLight = 0x22,
    kStatic = 0x24,
    kStaticCollection = 0x25,
    kMovableStatic = 0x26
};

enum ExtraDataType : uint8_t {
    kPhysicsAttachCallbacks = 0x16,
    kSavedPhysicsState = 0x3c,
    kDeferredCollision = 0x90
};

// The unused slots preserve the layout of the virtual interface.
#define VIRTUAL_SLOT(n) virtual void UnusedSlot##n();
#define SLOTS_2(n) VIRTUAL_SLOT(n##0) VIRTUAL_SLOT(n##1)
#define SLOTS_4(n) SLOTS_2(n##0) SLOTS_2(n##1)
#define SLOTS_8(n) SLOTS_4(n##0) SLOTS_4(n##1)
#define SLOTS_16(n) SLOTS_8(n##0) SLOTS_8(n##1)
#define SLOTS_32(n) SLOTS_16(n##0) SLOTS_16(n##1)
#define SLOTS_64(n) SLOTS_32(n##0) SLOTS_32(n##1)

class TESForm {
public:
    SLOTS_32(formA)
    VIRTUAL_SLOT(formSlot32)
    virtual bool HasWaterfall() const;
    SLOTS_8(formB)
    SLOTS_4(formC)
    SLOTS_2(formD)
    VIRTUAL_SLOT(formSlot48)
    virtual bool IsWater() const;

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    enum RecordFlags {
        kStartDynamic = 1 << 8,
        kInitiallyDisabledPhysicsBit = 21
    };

    uint8_t formSource[8];
    uint32_t formFlags;
    uint32_t formID;
    uint16_t formData;
    uint8_t formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer() {
        if (object)
            object->DecRef();
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

class TESModel {
public:
    SLOTS_4(modelA)
    SLOTS_2(modelB)
    VIRTUAL_SLOT(modelSlot6)
    virtual const char* GetModel() const;
    BSFixedString model;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
    float entry[3][4];
};

class NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct hknpMotionPropertiesId {
    enum Preset { kStatic = 0, kDynamic = 1 };
};

struct hknpBodyId {
    bool IsValid() const { return value != 0x7fffffff; }
    int value;
};

class hknpBody {
public:
    bool IsDynamic() const { return (flags & (kStatic | kKeyframed)) == 0; }

private:
    enum { kStatic = 1, kKeyframed = 4 };
    uint8_t bodyTransform[0x40];
    uint32_t flags;
};

class bhkNPCollisionObject {
public:
    bool GetLinearVelocity(hkVector4f&) const;
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class hknpBSWorld {
public:
    void hknpBSWorld_markForWrite(); // Lock for writes.
    void hknpBSWorld_unmarkForWrite(); // Release the write lock.
    void hknpBSWorld_unmarkForRead(); // Release the read lock.
};

class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject*, NiAVObject*);
    static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);

    uint8_t worldData[0x60];
    hknpBSWorld* physicsWorld;
    uint8_t worldSettings[0xe0];
    hclBSWorld* clothWorld;
};

class TESObjectCELL {
public:
    enum State : uint8_t { kAttaching = 7, kAttached = 8 };

    bhkWorld* GetHavokWorld();
    NiNode* DynamicNode() const;
    static void QueueAttachChild(TESObjectREFR*, NiNode*, bool);

    uint8_t cellData[0x44];
    State state;
};

class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
    bool HasExtra(uint8_t) const;
    void GetAttachRef(NiPointer<TESObjectREFR>&) const;
};

struct LoadedRefData {
    uint8_t sceneData[0x20];
    uint16_t flags;

    bool IsHavokInitialized() const { return (static_cast<uint8_t>(flags) & 1) == 1; }
    void MarkHavokInitialized() { flags |= 1; }
};

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR*);
    static bool ShouldAttachLargeRef(TESObjectREFR*);
};

struct BGSChangeFlags {
    enum Change { kHavokMoved = 1 << 2 };

    explicit BGSChangeFlags(Change change) : flags(change) {}
    uint32_t flags;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
    bool HasChange(TESForm* form, BGSChangeFlags::Change change) {
        const BGSChangeFlags& flags = BGSChangeFlags(change);
        return GetChange(form, flags);
    }
    bool IsLoading() const { return static_cast<uint8_t>(flags >> 1) & 1; }

    uint8_t saveLoadData[0x360];
    uint32_t flags;
};

class ExtraObjectBreakable {
public:
    static void InitializeBreakableData(TESObjectREFR&);
};

class BSXFlags {
public:
    static BSXFlags* Find(NiObjectNET*);
    bool HasConveyorBelt() const { return static_cast<uint8_t>(flags >> 14) & 1; }

    uint8_t extraData[0x18];
    uint32_t flags;
};

class BSClothExtraData {
public:
    void SetWorld(hclBSWorld*);
};

namespace BSClothUtils {
BSClothExtraData* CreateClothFor3d(NiAVObject&, const char*, const NiTransform&, NiAVObject*);
}

namespace BGSConveyorBelt {
enum Errors { kSuccess };
Errors Add(TESObjectREFR&, NiAVObject&);
}

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject*);
void AddVelocity(NiAVObject*, const NiPoint3&, bool);
}

namespace TESHavokUtilities {
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR&, bool);
}

namespace TESObjectREFR_ExtraDataNS {
void AttachToParentPhysics(NiAVObject*, NiAVObject*);
}

extern TESForm* pCollisionMarker; // Collision object base form.
extern BGSSaveLoadGame* pSaveLoadGame;
extern const hkVector4f DAT_143828470; // Zero velocity.
extern const NiPoint3 NiPoint3_UNIT_Z; // Positive world Z direction.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // This thread already controls physics access.
struct DeferredCollisionVisitor {};
int BSVisit_TraverseScenegraphNPCollision(NiAVObject*, const DeferredCollisionVisitor&);
void ExtraInitActions_OnInit(BSExtraData*, TESObjectREFR*);

class ScopedPhysicsWorldLock {
public:
    explicit ScopedPhysicsWorldLock(bhkWorld* world) : mode(kWrite) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            physicsWorld = world->physicsWorld;
            if (physicsWorld)
                physicsWorld->hknpBSWorld_markForWrite();
        } else {
            physicsWorld = nullptr;
            mode = kNone;
        }
    }

    ~ScopedPhysicsWorldLock() {
        if (physicsWorld) {
            if (mode == kRead)
                physicsWorld->hknpBSWorld_unmarkForRead();
            else
                physicsWorld->hknpBSWorld_unmarkForWrite();
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* physicsWorld;
    Mode mode;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS_64(refA)
    SLOTS_16(refB)
    SLOTS_2(refC)
    VIRTUAL_SLOT(refSlot132)
    virtual void InitHavok();
    SLOTS_4(refPre3D)
    VIRTUAL_SLOT(refSlot138)
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    SLOTS_2(refE)
    VIRTUAL_SLOT(refSlot143)
    virtual TESModel* GetTESModel() const;

    void InitHavokForPlaceableWater();
    void InitHavokForCollisionObject();
    void InitHavokForAcousticSpace();
    void InitHavokForPrimitiveTrigger();
    void InitHavokForWaterfall();
    bool IsFurniture() const;
    void InitModHavok(NiAVObject*);
    BSExtraData* GetExtraData(uint8_t) const;
    void UpdateReference3DStencilRef();
    NiMatrix3& GetOrientation(NiMatrix3&) const;
    float GetScale() const;
    static bool IsAshPile(const TESForm&);

    bool IsHavokInitialized() const {
        return loadedData ? loadedData->IsHavokInitialized() : false;
    }

    bool IsDoorOrLight() const {
        return baseObject->formType == kDoor || baseObject->formType == kLight;
    }

    uint8_t referenceComponents[0x88];
    TESObjectCELL* parentCell;
    uint8_t rotationData[0x10];
    NiPoint3 position;
    TESForm* baseObject;
    uint8_t referenceData[8];
    LoadedRefData* loadedData;
    uint8_t loadedDataState[8];
    ExtraDataList* extraList;
};

#undef SLOTS_64
#undef SLOTS_32
#undef SLOTS_16
#undef SLOTS_8
#undef SLOTS_4
#undef SLOTS_2
#undef VIRTUAL_SLOT

// src: shared symbol registry (TESObjectREFR::InitHavok, 0x140402680)
void TESObjectREFR::InitHavok() {
    if (BGSLargeRefData::IsLargeRef(this) && !BGSLargeRefData::ShouldAttachLargeRef(this))
        return;
    if (parentCell && parentCell->state != TESObjectCELL::kAttaching && parentCell->state != TESObjectCELL::kAttached)
        return;

    NiAVObject* object = Get3D();
    if (!object)
        return;

    if (!IsHavokInitialized()) {
        if (IsWater()) {
            InitHavokForPlaceableWater();
        } else if (baseObject == pCollisionMarker) {
            InitHavokForCollisionObject();
        } else if (baseObject->formType == kAcousticSpace) {
            InitHavokForAcousticSpace();
        } else if (extraList->GetPrimitive() && baseObject->formType == kActivator) {
            InitHavokForPrimitiveTrigger();
        } else if (baseObject->formType == kStatic || baseObject->formType == kMovableStatic) {
            if (IsWater()) {
                InitHavokForWaterfall();
            } else if (TESForm* form = baseObject) {
                switch (form->GetFormType()) {
                case kStatic:
                case kMovableStatic:
                    if (form->HasWaterfall())
                        InitHavokForWaterfall();
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (!IsFurniture() && !IsHavokInitialized())
        InitModHavok(object);

    if (parentCell) {
        bhkWorld* world = parentCell->GetHavokWorld();
        bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
        if (world && collision) {
            ScopedPhysicsWorldLock lock(world);
            if (extraList->HasExtra(kDeferredCollision) && !extraList->HasExtra(kSavedPhysicsState) &&
                !pSaveLoadGame->HasChange(this, BGSChangeFlags::kHavokMoved)) {
                BSVisit_TraverseScenegraphNPCollision(object, DeferredCollisionVisitor());
            }
            world->AddObjectsAndMoveController(object, object);

            if (IsAshPile(*this)) {
                hkVector4f velocity;
                collision->GetLinearVelocity(velocity);
                if (((pSaveLoadGame->IsLoading() || (static_cast<uint8_t>(formFlags >> kInitiallyDisabledPhysicsBit) & 1)) &&
                     velocity.equals3(DAT_143828470, 0.001f)) || IsDoorOrLight() || !(formFlags & kStartDynamic)) {
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                }
            }

            ExtraObjectBreakable::InitializeBreakableData(*this);
            if (BSXFlags* flags = BSXFlags::Find(object)) {
                if (flags->HasConveyorBelt())
                    BGSConveyorBelt::Add(*this, *object);
            }

            NiPointer<TESObjectREFR> attachRef;
            extraList->GetAttachRef(attachRef);
            if (attachRef) {
                TESObjectREFR_ExtraDataNS::AttachToParentPhysics(attachRef->Get3D(), object);
            } else {
                if (BSExtraData* callbacks = GetExtraData(kPhysicsAttachCallbacks))
                    ExtraInitActions_OnInit(callbacks, this);

                switch (baseObject->GetFormType()) {
                case kStatic:
                case kStaticCollection:
                    bhkWorld::SetMotion(object, hknpMotionPropertiesId::kStatic, true, false, true);
                    break;
                default:
                    if (!IsDoorOrLight() && (formFlags & kStartDynamic)) {
                        bhkWorld::SetMotion(object, hknpMotionPropertiesId::kDynamic, true, true, true);
                        if (collision->GetBodyId().IsValid()) {
                            const hknpBody* body = collision->GetBody();
                            if (body && body->IsDynamic())
                                bhkUtilFunctions::AddVelocity(object, NiPoint3_UNIT_Z * -1.0f, false);
                        }
                        TESHavokUtilities::NotifyReferenceOfDynamicMovement(*this, true);
                        if (!IsDoorOrLight())
                            formFlags &= ~kStartDynamic;
                    }
                    break;
                }
            }
        }
    }

    if (!IsHavokInitialized())
        UpdateReference3DStencilRef();

    const char* modelPath = nullptr;
    TESModel* model = GetTESModel();
    if (model && model->GetModel() && model->model.QLength())
        modelPath = model->GetModel();

    NiTransform transform;
    GetOrientation(transform.rotate);
    transform.translate = position;
    transform.scale = GetScale();
    if (BSClothExtraData* cloth = BSClothUtils::CreateClothFor3d(*object, modelPath, transform, nullptr)) {
        if (TESObjectCELL* cell = parentCell) {
            if (NiNode* node = cell->DynamicNode())
                TESObjectCELL::QueueAttachChild(this, node, true);
            if (bhkWorld* world = cell->GetHavokWorld())
                cloth->SetWorld(world->clothWorld);
        }
    }

    if (loadedData)
        loadedData->MarkHavokInitialized();
}
}   // namespace f4m_140402680
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")
#pragma pop_macro("VIRTUAL_SLOT")

// @f4 0x140402ca0
// TESObjectREFR::InitModHavok   tesobjectrefr.cpp:12463
namespace f4m_140402cb0 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0402cb0 {
    uint8_t unk00[0x1a];
    uint8_t type1a;
    uint8_t unk1b[0xb8 - 0x1b];
    void* subB8;
    uint8_t unkC0[0x40];
    Inner100* inner100;
};

extern void* TESObjectCELL_GetbhkWorld(void* subB8);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void TESObjectREFR_InitModHavok(void* p, void* a2, void* e, bool flag);

// src: PC_PDB_2019 0x140402cb0
void fn_140402cb0(Obj0402cb0* self, void* a2) {
    void* p = self->subB8 ? TESObjectCELL_GetbhkWorld(self->subB8) : nullptr;
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x35);
    }
    TESObjectREFR_InitModHavok(p, a2, e, self->type1a == 0x41);
}
}   // namespace f4m_140402cb0

// @f4 0x140402d40
// TESObjectREFR::InitModHavok   tesobjectrefr.cpp:12522
namespace f4m_140402d50 {
class BGSObjectInstanceExtra {
public:
    unsigned int GetNumMods(bool includeDisabled) const;
};

class bhkNPWorld;
class hknpBSWorld;
class ScrapHeap;
class NiAVObject;
class NiCamera;
class NiCullingProcess;

class bhkWorld {
public:
    char worldBase[0x60];
    bhkNPWorld* world;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), cullingProcess(0), flags(0) {}

    float time;
    NiCamera* camera;
    NiCullingProcess* cullingProcess;
    unsigned int flags;
};

struct NiAVObjectVTable {
    void* inheritedMethods[0x1b0 / sizeof(void*)];
    void (*UpdateTransforms)(NiAVObject*, NiUpdateData&);
};

class NiAVObject {
public:
    void UpdateTransforms(NiUpdateData& update) { methods->UpdateTransforms(this, update); }

private:
    const NiAVObjectVTable* methods;
};

struct hknpBodyId {
    explicit hknpBodyId(unsigned int id) : value(id) {}
    bool operator==(const hknpBodyId& other) const { return value == other.value; }
    bool isValid() const { return value != 0x7fffffff; }

    unsigned int value;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    bool IsBodyStatic() const;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    explicit __forceinline hkLocalArray(int capacity) : localCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bufferSize(capacity)));
        } else {
            this->m_data = 0;
        }
        localData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (localData == this->m_data) {
            this->m_size = 0;
        }
        void* buffer = localData;
        const int bytes = bufferSize(localCapacity);
        hkMemoryRouter::getInstance().stack().fastBlockFree(buffer, bytes);
    }

private:
    static __forceinline int bufferSize(int capacity) { return (capacity * static_cast<int>(sizeof(T)) + 127) & -128; }
    T* localData;
    int localCapacity;
};

namespace bhkUtilFunctions {
void AttachBodies(hknpBSWorld& world, hknpBodyId body, const hkLocalArray<hknpBodyId>& attachments);
}

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

struct CollisionPair {
    bhkNPCollisionObject* parent;
    bhkNPCollisionObject* child;
};

class CollisionPairArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit CollisionPairArray(unsigned int count)
    {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(CollisionPair));
    }
    ~CollisionPairArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    CollisionPair* begin() { return static_cast<CollisionPair*>(data); }
    CollisionPair& operator[](unsigned int index) { return begin()[index]; }
    unsigned int GetSize() const { return size; }
};

struct CollisionCountVisitor {
    CollisionCountVisitor(bhkNPCollisionObject*& firstCollision, unsigned int& count, bhkWorld*& world)
        : firstCollision(firstCollision), count(count), world(world)
    {}

    bhkNPCollisionObject*& firstCollision;
    unsigned int& count;
    bhkWorld*& world;
};

struct CollisionPairVisitor {
    CollisionPairVisitor(bhkWorld*& world, bhkNPCollisionObject*& firstCollision, NiAVObject*& scene,
                         CollisionPairArray& pairs)
        : world(world), firstCollision(firstCollision), scene(scene), pairs(pairs)
    {}

    bhkWorld*& world;
    bhkNPCollisionObject*& firstCollision;
    NiAVObject*& scene;
    CollisionPairArray& pairs;
};

extern bool DoAttachedModsHavePhysicsRec(NiAVObject* scene, bool inheritedMarker);
extern int BSVisit_TraverseScenegraphNPCollision_2(NiAVObject* scene, const CollisionCountVisitor& visitor);
extern int BSVisit_TraverseScenegraphNPCollision_3(NiAVObject* scene, const CollisionPairVisitor& visitor);
extern hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collision);
extern void hknpBSWorld_markForWrite(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForRead(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForWrite(bhkNPWorld* world);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

enum WorldLockMode { ReadLock, WriteLock, NoLock };

static inline bhkNPWorld* LockWorld(bhkWorld* world, WorldLockMode& mode)
{
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            bhkNPWorld* lockedWorld = world->world;
            if (lockedWorld) {
                hknpBSWorld_markForWrite(lockedWorld);
            }
            return lockedWorld;
        }
    } else {
        mode = NoLock;
    }
    return 0;
}

static inline void UnlockWorld(bhkNPWorld* world, WorldLockMode mode)
{
    if (world) {
        if (mode == ReadLock) {
            hknpBSWorld_unmarkForRead(world);
        } else {
            hknpBSWorld_unmarkForWrite(world);
        }
    }
}

class TESObjectREFR {
public:
    static void InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool isActor);
};

// src: PC_PDB_2019 0x140402d50
void TESObjectREFR::InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool)
{
    if (!scene) {
        return;
    }
    if (!mods || !mods->GetNumMods(false) || !world || !DoAttachedModsHavePhysicsRec(scene, false)) {
        return;
    }

    WorldLockMode mode = WriteLock;
    bhkNPWorld* lockedWorld = LockWorld(world, mode);
    NiUpdateData update;
    scene->UpdateTransforms(update);

    unsigned int count = 0;
    bhkNPCollisionObject* firstCollision = 0;
    BSVisit_TraverseScenegraphNPCollision_2(scene, CollisionCountVisitor(firstCollision, count, world));
    if (firstCollision) {
        hknpBSWorld* physicsWorld = bhkNPCollisionObject_AccessWorld(firstCollision);
        if (physicsWorld) {
            CollisionPairArray pairs(count);
            BSVisit_TraverseScenegraphNPCollision_3(scene, CollisionPairVisitor(world, firstCollision, scene, pairs));

            hkLocalArray<hknpBodyId> attachments(pairs.GetSize());
            for (unsigned int i = 0; i < pairs.GetSize(); ++i) {
                attachments.clear();
                bhkNPCollisionObject* root = pairs[i].parent;
                if (!root) {
                    continue;
                }

                // Follow parent links to the root of this collision group.
                bool foundParent;
                do {
                    foundParent = false;
                    unsigned int j = 0;
                    if (j < pairs.GetSize()) {
                        const CollisionPair* entry = pairs.begin();
                        do {
                            if (foundParent) {
                                break;
                            }
                            if (root == entry->child) {
                                root = entry->parent;
                                foundParent = true;
                            }
                            ++j;
                            ++entry;
                        } while (j < pairs.GetSize());
                    }
                } while (foundParent);

                if (!root) {
                    continue;
                }
                const hknpBodyId rootId = root->GetBodyId();
                if (root->IsBodyStatic() || !rootId.isValid()) {
                    continue;
                }

                // Rescan to pick up descendants whose parents were found on a later pass.
                bool addedBody;
                do {
                    addedBody = false;
                    for (unsigned int j = 0; j < pairs.GetSize(); ++j) {
                        bhkNPCollisionObject* parent = pairs[j].parent;
                        if (parent && (parent == root || attachments.indexOf(parent->GetBodyId()) != -1)) {
                            if (!pairs[j].child->IsBodyStatic()) {
                                attachments.pushBack(pairs[j].child->GetBodyId());
                                addedBody = true;
                            }
                            pairs[j].parent = 0;
                        }
                    }
                } while (addedBody);
                bhkUtilFunctions::AttachBodies(*physicsWorld, rootId, attachments);
            }
        }
    }
    UnlockWorld(lockedWorld, mode);
}
}   // namespace f4m_140402d50

// @f4 0x140404400
// TESObjectREFR::AttachEmbeddedWeapons   tesobjectrefr.cpp:6919
namespace f4m_140404410 {
class NiAVObject;
class TESObjectWEAP;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        T* operator->() const { return current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectWEAP : public TESBoundObject
{
public:
    // Weapon data flag 19: the weapon can be embedded in a target.
    bool GetEmbeddedWeapon() const { return ((uiWeaponFlags >> 19) & 1) != 0; }

    unsigned char pad1b[0x2a8 - 0x1b];
    unsigned int uiWeaponFlags;
    unsigned char pad2ac[0x2e0 - 0x2ac];
    NiAVObject* pEmbeddedNode;
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    unsigned char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    unsigned char pad70[0x8];
    BSReadWriteLock rwLock;
};

class TESObjectREFR : public TESForm
{
public:
    bool MakeInventoryChanges();
    void AttachEmbeddedWeapon(TESObjectWEAP* apWeapon, NiAVObject* apRef3D);
    void AttachEmbeddedWeapons(NiAVObject* apRef3D);

    unsigned char pad1b[0xf8 - 0x1b];
    BGSInventoryList* pInventoryList;
};

// Attaches every embeddable weapon this actor carries to its 3D.
// src: PC_PDB_2019 0x140404410
void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject* apRef3D)
{
    TESObjectREFR* pActor = formType == 0x41 ? this : 0;
    if (pActor && apRef3D && MakeInventoryChanges())
    {
        BGSInventoryList* pList = pInventoryList;
        BSAutoReadLock lock(&pList->rwLock);
        for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (it->pObject->formType == 0x2b)
            {
                TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(it->pObject);
                if (pWeapon->GetEmbeddedWeapon() && pWeapon->pEmbeddedNode)
                    AttachEmbeddedWeapon(pWeapon, apRef3D);
            }
        }
    }
}
}   // namespace f4m_140404410

// @f4 0x140405c50
// TESObjectREFR::PostAttach   tesobjectrefr.cpp:8988
namespace f4m_140405c60 {
class BGSAction;
class BGSKeyword;
class TESIdleForm;
class TBO_InstanceData;

class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();

  const char *pData;
};

class NiAVObject {
public:
  void SetAppCulled(bool abCulled) throw() {
    (*reinterpret_cast<void (***)(NiAVObject *, bool)>(this))[45](this,
                                                                  abCulled);
  }
};

class TESForm {
public:
  virtual ~TESForm();

  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();

  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
      DeleteThis();
    }
  }

  volatile long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);

  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() {
    bool bResult = NotifyAnimationGraphImpl(arEventName);
    return bResult;
  }
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;

  bool HasKeyword(const BGSKeyword *apKeyword) const throw() {
    return HasKeyword(apKeyword, 0);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase {
public:
  void PostAttach(bool abAnimCallback);
  bool IsFurniture() const throw();
  bool QHasExtra(unsigned char aType) const throw();
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const
      throw();
  NiAVObject *Get3D() const throw() {
    return (*reinterpret_cast<NiAVObject *(***)(const TESObjectREFR *)>(
        const_cast<TESObjectREFR *>(this)))[140](this);
  }
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject) {
      pObject->DecRefCount();
    }
  }
  void Set(T *apValue) throw() {
    T *pOld = pObject;
    if (pOld != apValue) {
      if (apValue) {
        apValue->IncRefCount();
      }
      pObject = apValue;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
  }
  NiPointer(const NiPointer &arRhs) throw() : pObject(arRhs.pObject) {
    if (pObject) {
      pObject->IncRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }

  T *pObject;
};

struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    unsigned int uiValue = aHandle.uiHandle;
    if (!uiValue) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned int uiIndex = uiValue & 0x1fffff;
      HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
      spSmartPointerOut.Set(static_cast<T *>(rEntry.pObject));
      if (!(rEntry.uiState & 0x4000000) ||
          ((rEntry.uiState ^ uiValue) & 0x3e00000) != 0 ||
          (static_cast<unsigned int>(spSmartPointerOut.pObject->refCount) >>
           11) != uiIndex) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.pObject != 0;
  }
};

extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();

class BGSDefaultObjectManager {
public:
  char cDefaultObjects[0x178];
  BGSAction *pPostAttachAction;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) throw() {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned int u;
    };
    Data(float afValue) : f(afValue) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();

  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned int ePriority;
  Data ActionData;
};

class ActionOutput {
public:
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  unsigned int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
  BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR *apSource,
                BGSAction *apAction, TESObjectREFR *apTarget,
                Data aData) throw()
      : ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0) {}
  virtual ~BGSActionData() throw() {}

  unsigned int uiFlags;
};

class TESIdleManager {
public:
  TESIdleForm *GetIdleToPlay(BGSActionData *apActionData) throw();
};
extern TESIdleManager *DAT_1458d0aa0;

// src: PC_PDB_2019 0x140405c60
void TESObjectREFR::PostAttach(bool abAnimCallback) {
  if (abAnimCallback) {
    ModifyInitialAnimationState(false);
  }
  if (IsFurniture() &&
      HasKeyword(PowerArmor_GetFurnitureKeyword())) {
    NiPointer<Actor> spusingActor = ResolveActor(GetMarkerUser(0, false));
    if (spusingActor) {
      if (spusingActor->QHasExtra(0xcd) && Get3D()) {
        Get3D()->SetAppCulled(true);
        BGSDefaultObjectManager &rDefaults =
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        BGSActionData actionData(ActionInput::Normal, this,
                                 rDefaults.pPostAttachAction, 0,
                                 ActionInput::Data(0.0f));
        DAT_1458d0aa0->GetIdleToPlay(&actionData);
        if (actionData.AnimEvent.QLength()) {
          NotifyAnimationGraph(actionData.AnimEvent);
        }
      }
    }
  }
}
}   // namespace f4m_140405c60

// @f4 0x140406b40
// TESObjectREFR::InitHavokForCollisionObject   tesobjectrefr.cpp:7436
namespace f4m_140406b50 {
class TESObjectCELL;
class bhkWorld;
class NiAVObject;
class BSFixedString;

class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        kBox = 1,
        kSphere = 2,
        kPlane = 3
    };

    void* vtable;
    PRIMITIVE_TYPE type;
    NiPoint3 bounds;
};

class CollisionData
{
public:
    unsigned int layer;
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    CollisionData* GetCollisionData() const;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct NiUpdateData
{
    float time;
    void* controllerContext;
    void* updateContext;
    unsigned int traversalState;
};

class NiAVObject
{
public:
    char sceneObjectData[0x6c];
    float localScale;

    inline void SetLocalScale(float scale)
    {
        localScale = static_cast<float>(fabs(static_cast<double>(scale)));
    }
};

void ProcessForwardableRequest(void* object, void* data);

class Handler_140421f00
{
public:
    void Dispatch(void* name, void* result);
};

class hknpShape : public hkReferencedObject {};

class hknpConvexShape : public hknpShape
{
public:
    struct BuildConfig
    {
        BuildConfig();
        hkUint64 settings[7];
    };

    static hknpConvexShape* createFromHalfExtents(const hkVector4f& halfExtents, float convexRadius,
        const BuildConfig& config);
};

class hknpSphereShape : public hknpConvexShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);
};

class hknpMaterial
{
public:
    hknpMaterial();
    hkUint64 properties[10];
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    int m_reservedBodyId;
    int m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionProperties;
struct hknpMotionCinfo;
struct hknpConstraintCinfo;

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<hkReferencedObject>> m_referencedObjects;
    hkStringPtr m_name;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* instance, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// Only the virtual members used here are named in these layout views.
template <unsigned int Slot>
class SceneVirtualSlots : public SceneVirtualSlots<Slot - 1>
{
    virtual void ReservedSlot(SceneVirtualSlots<Slot>*);
};

template <>
class SceneVirtualSlots<0>
{
    virtual void ReservedFirstSlot();
};

class bhkPhysicsSystem
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char physicsSystemData[0x28];
};

class NiCollisionObject : public SceneVirtualSlots<39>
{
public:
    virtual void SetSceneGraphObject(NiAVObject* object);
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bhkNPCollisionObject(unsigned int bodyIndex, bhkPhysicsSystem& system);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual void UpdateWorldData(NiUpdateData& data);
    virtual void ReservedCollisionSlot42();
    virtual void ReservedCollisionSlot43();
    virtual void ReservedCollisionSlot44();
    virtual void CreateInstance(bhkWorld& world);
    virtual void AddToWorld(bhkWorld& world);

private:
    char collisionObjectData[0x28];
};

class TESObjectREFR : public SceneVirtualSlots<139>
{
public:
    virtual NiAVObject* Get3D() const;
    void SetScale(float scale);
    void InitHavokForCollisionObject();

private:
    char referenceFormData[0xb0];
    TESObjectCELL* parentCell;
    char referenceRuntimeData[0x40];
    ExtraDataList* extraList;
};

enum MemoryContext
{
    kInitializeCollision = 0x36,
    kBuildCollisionShape = 0x37,
    kAttachCollision = 0x41
};

extern __declspec(thread) MemoryContext etMemContextS;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(MemoryContext context) : savedContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = savedContext;
    }

private:
    MemoryContext savedContext;
};

extern float fBS2HkScaleSC; // Game units to Havok units.
extern const hkVector4f DAT_143828470;
extern BSFixedString BSXFlags_TagS; // BSXFlags extra-data key.

// src: PC_PDB_2019 0x140406b50
void TESObjectREFR::InitHavokForCollisionObject()
{
    ScopedMemoryContext memoryContext(kInitializeCollision);
    BGSPrimitive* primitive = extraList->GetPrimitive();
    bhkWorld* world = parentCell ? parentCell->GetHavokWorld() : 0;
    if (world && primitive) {
        hknpShape* shape = 0;
        SetScale(1.0f);
        Get3D()->SetLocalScale(1.0f);
        NiUpdateData update = { 0.0f, 0, 0, 0 };
        ProcessForwardableRequest(Get3D(), &update);

        {
            ScopedMemoryContext shapeMemoryContext(kBuildCollisionShape);
            hkVector4f extents;
            const float convexRadius = 0.01f;
            switch (primitive->type) {
            case BGSPrimitive::kBox: {
                extents(0) = primitive->bounds.x;
                extents(1) = primitive->bounds.y;
                extents(2) = primitive->bounds.z;
                const float scale = fBS2HkScaleSC;
                extents(3) = 0.0f;
                extents(0) *= scale;
                extents(1) *= scale;
                extents(2) *= scale;
                shape = hknpConvexShape::createFromHalfExtents(extents, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            case BGSPrimitive::kSphere:
                shape = hknpSphereShape::createSphereShape(DAT_143828470, fBS2HkScaleSC * primitive->bounds.x);
                break;
            case BGSPrimitive::kPlane: {
                float width = primitive->bounds.x;
                float height = primitive->bounds.z;
                if (!(width >= 0.001f))
                    width = 1.0f;
                if (!(height >= 0.001f))
                    height = 1.0f;
                const float scale = fBS2HkScaleSC;
                extents(0) = scale * width;
                extents(1) = scale * convexRadius;
                extents(2) = scale * height;
                extents(3) = 0.0f;
                shape = hknpConvexShape::createFromHalfExtents(extents, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            }
        }

        hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
        hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
        const CollisionData* collisionData = extraList->GetCollisionData();
        const unsigned int collisionFilterInfo = (collisionData ? collisionData->layer : 3) | 0x30000;
        unsigned int& filterInfo = body.m_collisionFilterInfo;
        filterInfo = collisionFilterInfo;
        body.m_motionId = 0x7fffffff;
        body.m_shape = shape;
        body.m_materialId = static_cast<hkUint16>(systemData->m_materials.getSize());
        systemData->m_materials.expandOne();
        systemData->m_referencedObjects.pushBack(hkRefPtr<hkReferencedObject>(shape));
        shape->removeReference();

        bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
        systemData->removeReference();
        unsigned int extraFlags;
        reinterpret_cast<Handler_140421f00*>(Get3D())->Dispatch(&BSXFlags_TagS, &extraFlags);
        ScopedMemoryContext collisionMemoryContext(kAttachCollision);
        bhkNPCollisionObject* collision = new bhkNPCollisionObject(0, *system);
        collision->SetSceneGraphObject(Get3D());
        collision->AddToWorld(*world);
    }
}
}   // namespace f4m_140406b50

// @f4 0x140407d70
// TESObjectREFR::UpdateReference3D   tesobjectrefr.cpp:7618
namespace f4m_140407d80 {
// Refreshes a placed reference after its 3D or state changed: re-registers it
// with the managers, updates the 3D, and for actors re-runs their setup.

class ParentCell
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual bool IsLoaded();     // slot 80

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t unk14;
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
};

class BaseForm
{
public:
    virtual void V00();
    uint64_t unk08;
    uint32_t flags;              // +0x10
};

struct LoadedData
{
    uint64_t unk00;
    void*    root;               // +0x08
    uint64_t unk10[2];
    uint8_t  flags;              // +0x20
};

struct ExtraLock
{
    uint32_t unk00[2];
};

struct ExtraList
{
    uint64_t  unk00;
    uint64_t  data[3];           // +0x08
    ExtraLock lock;              // +0x20
};

class HandleObject
{
public:
    virtual void V00();
    virtual void DeleteThis();
    long refCount;               // +0x08
};

class AIProcess
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void SetState(uint32_t state);   // slot 35
    virtual int32_t GetState();              // slot 36
};

class ScriptHolder
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void Refresh(bool full);         // slot 45
};

class ObjectRef
{
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004();
    virtual void V005(); virtual void V006(); virtual void V007(); virtual void V008(); virtual void V009();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void V013(); virtual void V014();
    virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034();
    virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044();
    virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048(); virtual void V049();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064();
    virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073(); virtual void V074();
    virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094();
    virtual void V095(); virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104();
    virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124();
    virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129();
    virtual void V130(); virtual void V131(); virtual void V132();
    virtual void Update3DPosition();         // slot 133
    virtual void V134(); virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138();
    virtual void V139();
    virtual ScriptHolder* GetScriptHolder(); // slot 140

    uint64_t     unk08;
    uint32_t     flags;          // +0x10
    uint32_t     unk14;
    uint16_t     unk18;
    uint8_t      formType;       // +0x1a
    uint8_t      unk1b[5];
    HandleObject handle;         // +0x20
    uint64_t     unk30[17];
    BaseForm*    baseForm;       // +0xb8
    uint64_t     unkc0[4];
    ParentCell*  parentCell;     // +0xe0
    uint64_t     unke8;
    LoadedData*  loadedData;     // +0xf0
    uint64_t     unkf8;
    ExtraList*   extraList;      // +0x100
    uint64_t     unk108[4];
    AIProcess    process;        // +0x128
    uint64_t     unk130[58];
    void*        combatGroup;    // +0x300
};

struct AnimUpdate
{
    float    time;
    void*    unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class RefManager
{
public:
    bool ModelLoader_IsReferenceQueued(ObjectRef* ref);
    void ModelLoader_QueueReference(ObjectRef* ref, uint32_t cellIndex, bool add);
};

class ActorManager
{
public:
    void ProcessLists_RemoveActorFromTempChangeList(ObjectRef* actor);
};

class CellGrid
{
public:
    uint32_t TES_GetCellPriority(BaseForm* base, uint32_t unused);
};

struct SettingsBlock
{
    uint8_t  unk000[0x360];
    uint32_t flags;              // +0x360
};

extern __declspec(thread) ObjectRef* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) void* TESObjectREFR_pBackgroundLoading3D;
extern bool DAT_14378f110;
extern bool DAT_14378f0f8;
extern ParentCell* pPortalMarker;
extern ParentCell* pRoomMarker;
extern ParentCell* pPlaneMarker;
extern ParentCell* pCollisionMarker;
extern RefManager* DAT_1458cee90;
extern ActorManager* DAT_1458cee98;
extern CellGrid* tes_f;
extern SettingsBlock* pSaveLoadGame;

bool TESObjectCELL_CheckRefWants3D(BaseForm* base, ObjectRef* ref);
void Actor_MovetoHigh(ObjectRef* actor);
void BSReadWriteLock_LockForRead(ExtraLock* lock);
void BSReadWriteLock_UnlockRead(ExtraLock* lock);
bool BaseExtraList_HasExtra(uint64_t* data, uint8_t type);
void TESObjectREFR_RestoreRagDollData(ObjectRef* ref, bool force);
void NiAVObject_Update(void* root, AnimUpdate* update);
bool Workshop_IsSelectedWorkshopItem(ObjectRef* ref);
void Actor_CreateDismemberedLimbs(ObjectRef* actor);
void Actor_RestoreDismembermentData(ObjectRef* actor);
void ExtraDataList_RestoreSavedHavokData(ExtraList* extra, ObjectRef* ref);
void Actor_ApplyCriticalStage(ObjectRef* actor);
void Actor_UpdateDismemberedLimbVel(ObjectRef* actor);
bool Actor_DoesFly(ObjectRef* actor);
bool AIProcess_Get3DUpdateFlag(void* group, uint32_t mask);
void Actor_ClearPath(ObjectRef* actor);
void AIProcess_InitActorAnimPose(void* group, ObjectRef* actor);
bool Actor_HasRequestedFlight(ObjectRef* actor);
void Actor_StartFlight(ObjectRef* actor, uint32_t state);
void* ExtraDataList_GetPrimitive(ExtraList* extra);

struct ReadLocker
{
    explicit ReadLocker(ExtraLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
    ~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ExtraLock* lock;
};

static inline bool HasExtra(ExtraList* extra, uint8_t type)
{
    ReadLocker guard(&extra->lock);
    return BaseExtraList_HasExtra(extra->data, type);
}

static inline void* Get3D(ObjectRef* ref)
{
    void* root = 0;
    if (ref == TESObjectREFR_pBackgroundLoadingRef)
        root = TESObjectREFR_pBackgroundLoading3D;
    else if (ref->loadedData)
        root = ref->loadedData->root;
    return root;
}

static inline bool IsFullyLoaded(ObjectRef* ref)
{
    if (!ref->loadedData)
        return false;
    return (bool)(ref->loadedData->flags & 1);
}

static inline ObjectRef* AsActor(ObjectRef* ref)
{
    return ref->formType == 0x41 ? ref : 0;
}

static inline bool IsDisabledActor(ObjectRef* ref)
{
    ObjectRef* actor = AsActor(ref);
    if (!actor)
        return false;
    return (bool)((ref->flags >> 9) & 1);
}

void TESObjectREFR_UpdateReference3D(ObjectRef* ref)
{
    bool skip = false;
    if (!DAT_14378f110 && ref->parentCell && ref->parentCell->IsLoaded()) {
        ParentCell* cell = ref->parentCell;
        if (cell && cell->formType != 0x22 && cell != pPortalMarker && cell != pRoomMarker && cell != pPlaneMarker
            && cell != pCollisionMarker)
            skip = true;
    }

    void* root = Get3D(ref);
    if (!root || (ref->flags & 0x80000)) {
        if (!DAT_1458cee90->ModelLoader_IsReferenceQueued(ref) && !(bool)((ref->flags >> 5) & 1) && !skip
            && TESObjectCELL_CheckRefWants3D(ref->baseForm, ref)) {
            ObjectRef* actor = AsActor(ref);
            if (actor && !IsDisabledActor(actor)) {
                Actor_MovetoHigh(actor);
                DAT_1458cee98->ProcessLists_RemoveActorFromTempChangeList(actor);
            }
            RefManager* manager = DAT_1458cee90;
            manager->ModelLoader_QueueReference(ref, tes_f->TES_GetCellPriority(ref->baseForm, 0), true);
        }
    }

    if (Get3D(ref)) {
        bool has = HasExtra(ref->extraList, 0x3c);
        if (!has)
            TESObjectREFR_RestoreRagDollData(ref, false);

        AnimUpdate update;
        update.time = 0.0f;
        update.unk08 = 0;
        update.unk10 = 0;
        update.unk18 = 0;
        NiAVObject_Update(Get3D(ref), &update);

        if (!Workshop_IsSelectedWorkshopItem(ref))
            ref->Update3DPosition();

        ObjectRef* actor = AsActor(ref);
        if (actor) {
            _InterlockedIncrement(&actor->handle.refCount);
            if (IsFullyLoaded(ref)) {
                Actor_CreateDismemberedLimbs(actor);
                Actor_RestoreDismembermentData(actor);
                ExtraDataList_RestoreSavedHavokData(ref->extraList, ref);
                Actor_ApplyCriticalStage(actor);
                Actor_UpdateDismemberedLimbVel(actor);
            }
            if (Actor_DoesFly(actor) && actor->combatGroup && ref->baseForm
                && (bool)((ref->baseForm->flags >> 13) & 1)
                && !(bool)((pSaveLoadGame->flags >> 1) & 1)
                && !AIProcess_Get3DUpdateFlag(actor->combatGroup, 0x80)) {
                int32_t state = actor->process.GetState();
                if (state != 3 && state != 7) {
                    actor->process.SetState(0);
                    Actor_ClearPath(actor);
                    AIProcess_InitActorAnimPose(actor->combatGroup, actor);
                    if (!Actor_HasRequestedFlight(actor))
                        Actor_StartFlight(actor, 2);
                }
            }
            HandleObject* handle = &actor->handle;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        } else if (ref->loadedData && (ref->loadedData->flags & 1)) {
            ExtraDataList_RestoreSavedHavokData(ref->extraList, ref);
        }
    } else if (ExtraDataList_GetPrimitive(ref->extraList)) {
        ref->Update3DPosition();
    }

    if (ref->parentCell && ref->parentCell->IsLoaded()) {
        ParentCell* cell = ref->parentCell;
        if (cell && cell->formType != 0x22 && ref->GetScriptHolder())
            ref->GetScriptHolder()->Refresh(!DAT_14378f0f8);
    }
}
}   // namespace f4m_140407d80

// @f4 0x140409ce0
// TESObjectREFR::AttachTorch   tesobjectrefr.cpp:9200
namespace f4m_140409cf0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    __forceinline static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        T* pNew = arPointer.pObject;
        if (pNew != pObject) {
            T* pOld = pObject;
            pObject = pNew;
            if (pNew) {
                RefManager<T>::Acquire(pNew);
            }
            if (pOld) {
                RefManager<T>::Release(pOld);
            }
        }
        return *this;
    }

    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectLIGH;
class NiAVObject;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void AttachBipedTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);
};

namespace TESAudio
{
void LockAcousticSpace(bool abLock);
}

struct LOADED_REF_DATA
{
    char pad00[0x8];
    NiAVObject* data3D;  // 08
};

class TESObjectREFR;

extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;  // A1
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;           // A2

    NiAVObject* Get3D() const
    {
        if (this == TESObjectREFR_pBackgroundLoadingRef) {
            return TESObjectREFR_pBackgroundLoading3D;
        }
        return loadedData ? loadedData->data3D : 0;
    }

    void AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex);

    char pad08[0x1A - 0x08];
    uint8_t formType;  // 1A
    char pad1B[0xF0 - 0x1B];
    LOADED_REF_DATA* loadedData;  // F0
};

class Actor;

class AIProcess
{
public:
    void StartTorchSound(Actor* apActor);
};

class ActorState
{
public:
    bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual void Unk_C6();
    virtual void Unk_C7();
    virtual void Unk_C8();
    virtual void Unk_C9();
    virtual void Unk_CA();
    virtual void Unk_CB();
    virtual void Unk_CC();
    virtual void Unk_CD();
    virtual void Unk_CE();
    virtual void Unk_CF();
    virtual void Unk_D0();
    virtual void Unk_D1();
    virtual void Unk_D2();
    virtual void Unk_D3();
    virtual void Unk_D4();
    virtual void Unk_D5();
    virtual void Unk_D6();
    virtual void Unk_D7();
    virtual void Unk_D8();
    virtual void Unk_D9();
    virtual void Unk_DA();
    virtual void Unk_DB();
    virtual void Unk_DC();
    virtual void Unk_DD();
    virtual void Unk_DE();
    virtual void Unk_DF();
    virtual void Unk_E0();
    virtual void Unk_E1();
    virtual void Unk_E2();
    virtual void Unk_E3();
    virtual void Unk_E4();
    virtual void Unk_E5();
    virtual void Unk_E6();
    virtual void Unk_E7();
    virtual void Unk_E8();
    virtual void Unk_E9();
    virtual void Unk_EA();
    virtual void Unk_EB();
    virtual void Unk_EC();
    virtual void Unk_ED();
    virtual void Unk_EE();
    virtual void Unk_EF();
    virtual void Unk_F0();
    virtual void Unk_F1();
    virtual void Unk_F2();
    virtual void Unk_F3();
    virtual void Unk_F4();
    virtual void Unk_F5();
    virtual void Unk_F6();
    virtual void Unk_F7();
    virtual void Unk_F8();
    virtual void Unk_F9();
    virtual void Unk_FA();
    virtual void Unk_FB();

    void InitLightingPropertyPtr(NiAVObject* apObject);

    char padF8[0x128 - 0xF8];
    ActorState actorState;  // 128
    char pad129[0x300 - 0x129];
    AIProcess* currentProcess;  // 300
};

// src: PC_PDB_2019 0x140409cf0
void TESObjectREFR::AttachTorch(TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex)
{
    if (!Get3D()) {
        return;
    }
    BSTSmartPointer<BipedAnim> spBiped;
    TESAudio::LockAcousticSpace(true);
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    if (!pActor || !pActor->actorState.IsSwimming()) {
        if (this == TESObjectREFR_pPlayerRefr) {
            spBiped = GetBiped(true);
            if (spBiped.get()) {
                spBiped->AttachBipedTorch(apTorch, aEquipIndex);
            }
            spBiped = GetBiped(false);
        } else {
            spBiped = GetCurrentBiped();
        }
        if (spBiped.get()) {
            spBiped->AttachBipedTorch(apTorch, aEquipIndex);
        }
        if (pActor) {
            pActor->currentProcess->StartTorchSound(pActor);
            pActor->InitLightingPropertyPtr(Get3D());
            pActor->Unk_FB();
        }
    }
    TESAudio::LockAcousticSpace(false);
}
}   // namespace f4m_140409cf0

// @f4 0x140409f10
// TESObjectREFR::AttachAmmo   tesobjectrefr.cpp:9254
namespace f4m_140409f20 {
class TESAmmo;
class NiAVObject;
class NiNode;
class Actor;
class TESObjectREFR;
class BGSEquipIndex {
  unsigned uiIndex;
};
namespace TESAudio {
void LockAcousticSpace(bool);
}
class BipedAnim {
  long refCount;

public:
  ~BipedAnim();
  void AttachBipedAmmo(TESAmmo *);
  void AddRef() { _InterlockedIncrement(&refCount); }
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      this->~BipedAnim();
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static T *Acquire(T *p) {
    if (p)
      p->AddRef();
    return p;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    if (ptr)
      ptr->Release();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *const &value = other.ptr;
    if (value != ptr) {
      T *old = ptr;
      ptr = Policy::Acquire(value);
      if (old)
        old->Release();
    }
    return *this;
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
struct ReferenceMethods {
  void *baseMethods[161];
  const BipedPtr &(*GetBipedForView)(TESObjectREFR *, bool);
  const BipedPtr &(*GetCurrentBiped)(TESObjectREFR *);
  void *actorMethods[88];
  void (*RefreshEquipment)(Actor *);
};
struct LoadedRefData {
  void *handle;
  NiAVObject *root;
};
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern Actor *TESObjectREFR_pPlayerRefr;
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formRecord[18];
  unsigned char formType;
  char components[213];
  LoadedRefData *pLoadedData;
  NiAVObject *Get3D() const {
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      return TESObjectREFR_pBackgroundLoading3D;
    return pLoadedData ? pLoadedData->root : 0;
  }
  void AttachAmmo(TESAmmo *, BGSEquipIndex);
};
class Actor : public TESObjectREFR {
public:
  void AdjustArrowsInQuiver(const BipedPtr &, BGSEquipIndex, NiNode *);
  void InitLightingPropertyPtr(NiAVObject *);
};
// src: PC_PDB_2019 0x140409f20
void TESObjectREFR::AttachAmmo(TESAmmo *apAmmo, BGSEquipIndex aEquipIndex) {
  if (!Get3D())
    return;
  BipedPtr spbiped;
  TESAudio::LockAcousticSpace(true);
  Actor *actor = formType == 65 ? static_cast<Actor *>(this) : 0;
  if (this == TESObjectREFR_pPlayerRefr) {
    spbiped = methods->GetBipedForView(this, true);
    if (spbiped.ptr)
      spbiped.ptr->AttachBipedAmmo(apAmmo);
    spbiped = methods->GetBipedForView(this, false);
  } else {
    spbiped = methods->GetCurrentBiped(this);
  }
  if (spbiped.ptr)
    spbiped.ptr->AttachBipedAmmo(apAmmo);
  if (actor) {
    actor->AdjustArrowsInQuiver(spbiped, aEquipIndex, 0);
    actor->InitLightingPropertyPtr(Get3D());
    actor->methods->RefreshEquipment(actor);
  }
  TESAudio::LockAcousticSpace(false);
}
}   // namespace f4m_140409f20

// @f4 0x14040bb20
// TESObjectREFR::GetActivateText   tesobjectrefr.cpp:1396
namespace f4m_14040bb30 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Sub20 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* vfn40();
};

struct Sub18 {
    uint8_t unk00[0x20];
    Sub20 sub20;
};

struct Entry40bb30 {
    uint8_t unk00[0x18];
    Sub18* sub18;
};

struct Obj40bb30;
struct SubE0 {
    // 0x300 / 8 = 96
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual bool vfn300(Obj40bb30* obj, void* arg2);
};

struct Obj40bb30 {
    uint8_t unk00[0xe0];
    SubE0* subE0;
    uint8_t unkE8[0x18];
    Inner100* inner100;
};

extern char DAT_142c72c24[];
extern Entry40bb30* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void* TESObjectREFR_GetDisplayFullName(Obj40bb30* self);
extern void BSStringT_SPrintF(void* arg2, const char* fmt, void* s, void* r);

// src: PC_PDB_2019 0x14040bb30
bool fn_14040bb30(Obj40bb30* self, void* arg2) {
    Inner100* inner = self->inner100;
    Entry40bb30* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0xc4);
    }
    if (e && e->sub18) {
        void* r = e->sub18->sub20.vfn40();
        void* s = TESObjectREFR_GetDisplayFullName(self);
        BSStringT_SPrintF(arg2, DAT_142c72c24, s, r);
        return true;
    }
    return self->subE0->vfn300(self, arg2);
}
}   // namespace f4m_14040bb30

// @f4 0x14040c260
// TESObjectREFR::BuildPathToTarget   tesobjectrefr.cpp:23510
namespace f4m_14040c270 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESWorldSpace;

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : worldSpace; }

    char pad1B[0x40 - 0x1B];
    uint16_t cellFlags;  // 40
    char pad42[0xC8 - 0x42];
    TESWorldSpace* worldSpace;  // C8
};

class TESWorldSpace : public TESForm
{
};

class ExtraDataList
{
public:
    TESObjectCELL* GetPersistentCell() const;
};

class TeleportPath
{
public:
    void Clear();
};

class TESObjectREFR : public TESForm
{
public:
    TESForm* GetParentSpace() const
    {
        if (parentCell) {
            TESWorldSpace* pWorldSpace = parentCell->GetWorldSpace();
            return pWorldSpace ? static_cast<TESForm*>(pWorldSpace) : static_cast<TESForm*>(parentCell);
        }
        TESObjectCELL* pCell = extraList->GetPersistentCell();
        return pCell ? pCell->GetWorldSpace() : 0;
    }

    bool BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apPath, bool abAllowLockedDoors, bool abStraightLine);

    char pad1B[0xB8 - 0x1B];
    TESObjectCELL* parentCell;  // B8
    char padC0[0x100 - 0xC0];
    ExtraDataList* extraList;  // 100
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char pad00[0x30];
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const uint32_t* apActorHandle, bool abLock);
    virtual ~PathingLockData();

    char pad08[0x48];
};

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION
{
    DOOR_LOCK_ALLOW = 1,
    DOOR_LOCK_AVOID = 2
};
}

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    bool BuildLowStraightLinePath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath);
    bool BuildLowPath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath, BSPathingLockData* apLockData,
                      BSPathing::DOOR_LOCK_DISPOSITION aeDoors, bool abFlag);
};

namespace TESObjectREFR_Util
{
bool ExistInSameSpace(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB, bool abFlag);
}

extern Pathing* DAT_1458cd038;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 0x14040c270
bool TESObjectREFR::BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apPath, bool abAllowLockedDoors, bool abStraightLine)
{
    if (!apTarget || !apTarget->GetParentSpace() || !apPath) {
        return false;
    }
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    BSPathingLocation kStart(pActor ? DAT_1458cd038->MakePathingLocation(pActor) : DAT_1458cd038->MakePathingLocation(this));
    BSPathingLocation kEnd(DAT_1458cd038->MakePathingLocation(apTarget));
    uint32_t uiActorHandle = (pActor ? pActor->GetActorHandle() : BSUntypedPointerHandle_hNull).uiHandle;
    PathingLockData kLockData(&uiActorHandle, true);
    apPath->Clear();
    bool bResult;
    if (abStraightLine && TESObjectREFR_Util::ExistInSameSpace(this, apTarget, true)) {
        bResult = DAT_1458cd038->BuildLowStraightLinePath(kStart, kEnd, apPath);
    } else {
        bResult = DAT_1458cd038->BuildLowPath(kStart, kEnd, apPath, &kLockData,
                                              abAllowLockedDoors ? BSPathing::DOOR_LOCK_ALLOW : BSPathing::DOOR_LOCK_AVOID, true);
    }
    if (!bResult) {
        apPath->Clear();
    }
    return bResult;
}
}   // namespace f4m_14040c270

// @f4 0x14040c740
// TESObjectREFR::ActivateRef   tesobjectrefr.cpp:10417
#pragma push_macro("FORM_SLOT")
#pragma push_macro("FORM_SLOTS")
namespace f4m_14040c750 {
class Actor;
class BGSKeyword;
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;
class TBO_InstanceData;
struct REF_ACTIVATE_DATA;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const;
};

class TESForm;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* form);
};

enum class FormType : unsigned {
    Armor = 0x1D,
    Book = 0x1E,
    Container = 0x1F,
    Door = 0x20,
    Ingredient = 0x21,
    Light = 0x22,
    Misc = 0x23,
    Static = 0x24,
    StaticCollection = 0x25,
    MoveableStatic = 0x26,
    Weapon = 0x2B,
    Ammo = 0x2C,
    Key = 0x2F,
    AlchemyItem = 0x30,
    IdleMarker = 0x31,
    Note = 0x32,
    Projectile = 0x33,
    Actor = 0x41
};

// These declarations reserve the intervening entries of the form vtable.
#define FORM_SLOT(n) virtual void UnrecoveredSlot##n();
#define FORM_SLOTS(p) FORM_SLOT(p##0) FORM_SLOT(p##1) FORM_SLOT(p##2) FORM_SLOT(p##3) FORM_SLOT(p##4) FORM_SLOT(p##5) FORM_SLOT(p##6) FORM_SLOT(p##7)

class TESForm {
public:
    FORM_SLOTS(0)
    FORM_SLOTS(1)
    FORM_SLOTS(2)
    FORM_SLOTS(3)
    FORM_SLOTS(4)
    FORM_SLOT(50) FORM_SLOT(51) FORM_SLOT(52) FORM_SLOT(53) FORM_SLOT(54) FORM_SLOT(55)
    virtual bool IsBoundObject() const;
    FORM_SLOT(57) FORM_SLOT(60) FORM_SLOT(61)
    virtual const TESObjectREFR* AsReference() const;
    FORM_SLOT(63) FORM_SLOT(64) FORM_SLOT(65) FORM_SLOT(66) FORM_SLOT(67)
    FORM_SLOT(70) FORM_SLOT(71) FORM_SLOT(72) FORM_SLOT(73) FORM_SLOT(74) FORM_SLOT(75) FORM_SLOT(76)
    virtual bool ActivateDefault(TESObjectREFR* target, TESObjectREFR* activator);
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator, TESBoundObject* object, int count);

    enum RecordFlags {
        kInaccessible = 0x100
    };
    enum { kMarkerFlagBit = 23 };

    uint8_t formData[8];
    uint32_t recordFlags;
    uint32_t formID;
    unsigned formVersion : 16;
    FormType formType : 8;
    unsigned formState : 8;
    uint8_t formDataTail[4];
};

class TESBoundObject : public TESForm {};

class TESObjectDOOR : public TESBoundObject {
public:
    enum DoorFlags { kAutomatic = 2 };

    uint8_t doorData[0x110];
    uint8_t doorFlags;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0)
            DeleteThis();
    }
    bool HasReferences() const { return (refCount & kRefCountMask) != 0; }

private:
    enum { kRefCountMask = 0x3FF };
};

template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
protected:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(unsigned value) : value(value) {}

    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(unsigned value) : Handle(value) {}

    const unsigned* GetValueAddress() const { return &this->value; }
    bool HasValue() const { return this->value != 0; }
    unsigned GetValue() const { return this->value; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* reference);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class DoorTeleportData {
public:
    TESObjectREFR* destination;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    FORM_SLOT(81) FORM_SLOT(82) FORM_SLOT(83) FORM_SLOT(84) FORM_SLOT(85) FORM_SLOT(86) FORM_SLOT(87)
    FORM_SLOTS(9)
    FORM_SLOTS(a)
    FORM_SLOTS(b)
    FORM_SLOTS(c)
    FORM_SLOTS(d)
    FORM_SLOTS(e)
    FORM_SLOT(f0) FORM_SLOT(f1) FORM_SLOT(f2) FORM_SLOT(f3) FORM_SLOT(f4) FORM_SLOT(f5)
    virtual bool IsChild() const;

    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool suppressEvent,
                     bool skipChecks, bool tryAlternate);
    DoorTeleportData* GetTeleport() const;
    bool IsActivationBlocked() const;
    bool IsFurniture() const;
    void InitChildActivates(TESObjectREFR* activator);

    uint8_t referenceData[0xB0];
    TESBoundObject* baseObject;
    uint8_t placementData[0x18];
    ExtraDataList* extraData;
};

#undef FORM_SLOTS
#undef FORM_SLOT

enum EXTRA_FLAGS_ENUM { kSuppressActivate = 8 };
enum OBJECT_ACTION { kUseDefault = 1, kActivationAction = 2 };

class ExtraDataList {
public:
    ObjectRefHandle GetAshPileRef();
    ObjectRefHandle GetOpenCloseActivateRef();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* activator);
    bool IsActivateParentOnly() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
    bool GetAction(OBJECT_ACTION action) const;
    void SetActionAndRef(OBJECT_ACTION action, TESObjectREFR* activator);
    void NotifyGuardsAboutActivation(TESObjectREFR* target, TESObjectREFR* activator, bool activated);
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

enum COMMAND_TYPE { kPickUpObject = 6 };

class AIProcess {
public:
    enum FADE_STATE { kSuppressActivationEvents = 4 };
    FADE_STATE GetFadeState() const;
    COMMAND_TYPE QCommandType();
    ObjectRefHandle AIProcess_GetOccupiedFurniture();
};

namespace EffectArchetypes {
enum ArchetypeID { kAnyArchetype = -1 };
}

class Actor : public TESObjectREFR {
public:
    bool CanChildUseObject(TESObjectREFR* target) const;
    void ActivatedReference(TESObjectREFR* target, TESBoundObject* object, int count, bool fromAction);
    void DispelAlteredStates(EffectArchetypes::ArchetypeID archetype);

    uint8_t actorData[0x1F8];
    AIProcess* process;
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* target) const;
    bool ObjectCloseEnoughToPickUp(const TESObjectREFR* target) const;
    void SetCurrentCommandTarget(TESObjectREFR* target);
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR* target);
    void SayCommand();
    void CheckForQuestTargetUpdate(TESObjectREFR* activator);

    enum CommandState { kSelectTarget = 3 };

    uint8_t playerData[0x820];
    CommandState commandState;
};

class PlayerCamera {
    friend class TESObjectREFR;

    bool QCameraEquals(unsigned state) const;
};

template <class T>
class NiPointer {
public:
    enum AdoptReference { kAdoptReference };
    NiPointer(T* object, AdoptReference) : object(object) {}

    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }
    T* Get() const { return object; }

private:
    T* object;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

namespace TESObjectREFR_Events {
void SendActivate(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
void SendExitFurniture(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingAdds;
    SinkArray pendingRemoves;
    bool notifying;
};

namespace Activation {
struct Event {
    Actor* activator;
    TESObjectREFR* target;
};
}

struct PickRefStateChangedEvent {
    bool refresh;
    bool activated;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource {
    public:
        explicit EventSource(KillSDMEventSource* owner);

        void* sinkVtable;
        void* singletonBase;
        BSTEventSource<Event> source;
    };

    KillSDMEventSource* GetKillSource()
    {
        return &killSource;
    }

private:
    void* globalEventData[2];
    KillSDMEventSource killSource;
};

typedef BSTGlobalEvent::EventSource<PickRefStateChangedEvent> PickRefEventSource;

extern "C" {
extern BSSpinLock DAT_1459d7488;
extern const BGSKeyword* DAT_1459d7468;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;
extern PlayerCamera* DAT_1458ceb28;
extern bool bscriptactivate;
extern unsigned BSUntypedPointerHandle_hNull;
extern BSTGlobalEvent* DAT_1458cec18;
extern PickRefEventSource* DAT_1458d42c0;
extern PickRefEventSource DAT_1458d42d0;

Actor* GetAsActor(TESObjectREFR* reference);
BSTEventSource<Activation::Event>* Activation_QEventSource();
}

bool ResolveHandle_14000ac90(const unsigned* handle, SmartPtr_14000ac90& reference);

static inline TESObjectREFR* ResolveObjectRef(const ObjectRefHandle& handle)
{
    SmartPtr_14000ac90 reference;
    reference.object = nullptr;
    ResolveHandle_14000ac90(handle.GetValueAddress(), reference);
    return reference.object;
}

static inline Actor* AsActor(TESObjectREFR& reference)
{
    return reference.formType == FormType::Actor ? static_cast<Actor*>(&reference) : nullptr;
}

static inline ObjectRefHandle GetReferenceHandle(TESObjectREFR* reference)
{
    if (!reference->HasReferences())
        return ObjectRefHandle(BSUntypedPointerHandle_hNull);
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(reference);
}

// src: PC_PDB_2019 0x14040c750
bool TESObjectREFR::ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool suppressEvent,
                               bool skipChecks, bool tryAlternate)
{
    enum ActivationResult { kFailed = -1, kPending, kSucceeded };
    enum { kRestrictedCameraState = 5 };

    BSAutoLock<BSSpinLock> guard(DAT_1459d7488);
    ActivationResult deferredResult = kPending;
    bool activatorFading = false;

    {
        const TESForm* form;
        if (AsReference())
            form = baseObject;
        else if (IsBoundObject())
            form = this;
        else
            goto ashPileDone;

        const BGSKeywordForm* keywords = BGSKeywordForm::GetFormAsKeywordFormConst(form);
        if (keywords && keywords->HasKeyword(DAT_1459d7468, nullptr)) {
            const NiPointer<TESObjectREFR> ashPile(ResolveObjectRef(extraData->GetAshPileRef()),
                                                  NiPointer<TESObjectREFR>::kAdoptReference);
            if (TESObjectREFR* ashReference = ashPile.Get()) {
                const bool activated = ashReference->ActivateRef(activator, object, count, suppressEvent, false, false);
                deferredResult = activated ? kSucceeded : kFailed;
            }
        }
    }
ashPileDone:

    bscriptactivate = false;
    if (deferredResult == kPending && activator && AsActor(*activator)) {
        AIProcess* process = static_cast<Actor*>(activator)->process;
        if (process && process->GetFadeState() == AIProcess::kSuppressActivationEvents)
            activatorFading = true;
    }

    if (!skipChecks) {
        if (deferredResult != kPending)
            goto finish;

        if (activator && activator == TESObjectREFR_pPlayerRefr) {
            if (DAT_1458ceb28->QCameraEquals(kRestrictedCameraState)) {
                deferredResult = kFailed;
                goto finish;
            }
            if (pPlayer->IsChild() && !pPlayer->CanChildUseObject(this)) {
                deferredResult = kFailed;
                goto finish;
            }

            Actor* commandedActor = pPlayer->GetActorDoingPlayerCommand();
            Actor* targetActor = GetAsActor(this);
            const bool issueCommand = commandedActor &&
                (!pPlayer->CloseEnoughForPlayerToActivate(this) || commandedActor == targetActor ||
                 pPlayer->commandState == PlayerCharacter::kSelectTarget);

            TESBoundObject* base = baseObject;
            const uint8_t type = static_cast<uint8_t>(base->formType);
            if (!(type == static_cast<uint8_t>(FormType::Door) &&
                  (static_cast<TESObjectDOOR*>(base)->doorFlags & TESObjectDOOR::kAutomatic)) && issueCommand) {
                switch (type) {
                case static_cast<uint8_t>(FormType::Armor):
                case static_cast<uint8_t>(FormType::Book):
                case static_cast<uint8_t>(FormType::Container):
                case static_cast<uint8_t>(FormType::Ingredient):
                case static_cast<uint8_t>(FormType::Light):
                case static_cast<uint8_t>(FormType::Misc):
                case static_cast<uint8_t>(FormType::Weapon):
                case static_cast<uint8_t>(FormType::Ammo):
                case static_cast<uint8_t>(FormType::Key):
                case static_cast<uint8_t>(FormType::AlchemyItem):
                case static_cast<uint8_t>(FormType::Note):
                case static_cast<uint8_t>(FormType::Projectile):
                    if (pPlayer->ObjectCloseEnoughToPickUp(this))
                        break;
                    // An out-of-reach pickup is issued as a companion command.
                default:
                    pPlayer->SetCurrentCommandTarget(this);
                    pPlayer->EvaluateAndSetCommandTypeForTarget(this);
                    pPlayer->SayCommand();
                    deferredResult = kSucceeded;
                    goto finish;
                }
            }
        }

        if ((static_cast<uint8_t>(recordFlags >> kMarkerFlagBit) & 1u) && !AsActor(*this))
            goto blocked;
        if (baseObject->formType == FormType::Door && activator && AsActor(*activator)) {
            const char* name = TESFullName::GetFullName(baseObject);
            if ((!name || !*name) && (!GetTeleport() || !GetTeleport()->destination))
                goto blocked;
        }
        if (baseObject->formType == FormType::Door && (recordFlags & kInaccessible))
            goto blocked;
        if (extraData->IsActivateParentOnly() && !extraData->GetActivateData(activator)) {
            deferredResult = kFailed;
            goto finish;
        }
    } else if (deferredResult != kPending) {
        goto finish;
    }

    if (activator && !activatorFading && !suppressEvent) {
        Actor* actor = AsActor(*activator);
        if (!skipChecks && extraData->GetExtraFlag(kSuppressActivate)) {
            deferredResult = kFailed;
            goto finish;
        }

        if (actor && actor->process) {
            const unsigned handle = GetReferenceHandle(this).GetValue();
            if (actor->process->AIProcess_GetOccupiedFurniture().GetValue() == handle) {
                TESObjectREFR_Events::SendExitFurniture(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(activator));
                goto activationEventSent;
            }
        }
        TESObjectREFR_Events::SendActivate(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(activator));
    activationEventSent:

        if (this != TESObjectREFR_pPlayerRefr && !extraData->GetAction(kUseDefault)) {
            extraData->SetActionAndRef(kActivationAction, activator);
            if (!bscriptactivate && actor)
                actor->ActivatedReference(this, object, count, true);
            deferredResult = bscriptactivate ? kSucceeded : kFailed;
        }

        if (!(actor && actor == pPlayer->GetActorDoingPlayerCommand() &&
              !pPlayer->ObjectCloseEnoughToPickUp(this) && actor->process &&
              actor->process->QCommandType() == kPickUpObject) && IsActivationBlocked()) {
            deferredResult = kFailed;
            goto finish;
        }
        if (deferredResult != kPending)
            goto finish;
    }

    extraData->NotifyGuardsAboutActivation(this, activator, true);
    switch (static_cast<unsigned>(baseObject->formType)) {
    case static_cast<unsigned>(FormType::Door):
        if (GetTeleport() && activator == pPlayer && extraData->GetOpenCloseActivateRef().HasValue()) {
            deferredResult = kFailed;
            goto finish;
        }
        break;
    case static_cast<unsigned>(FormType::Static):
    case static_cast<unsigned>(FormType::StaticCollection):
    case static_cast<unsigned>(FormType::MoveableStatic):
    case static_cast<unsigned>(FormType::IdleMarker):
    blocked:
        deferredResult = kFailed;
        goto finish;
    }

    if (!activator || activator != TESObjectREFR_pPlayerRefr || !IsFurniture())
        InitChildActivates(activator);

    {
        int itemCount;
        if (tryAlternate && baseObject->ActivateDefault(this, activator)) {
            itemCount = count;
        } else {
            itemCount = count;
            if (!baseObject->Activate(this, activator, object, itemCount))
                goto finish;
        }
        if (activator) {
            if (Actor* actor = AsActor(*activator)) {
                actor->ActivatedReference(this, object, itemCount, false);
                if (activator != TESObjectREFR_pPlayerRefr)
                    pPlayer->CheckForQuestTargetUpdate(activator);
            }
        }
        bscriptactivate = true;
        deferredResult = kSucceeded;
    }

finish:
    const bool succeeded = deferredResult == kSucceeded;
    if (succeeded) {
        Actor* actor;
        if (activator) {
            if (Actor* alteredActor = AsActor(*activator))
                alteredActor->DispelAlteredStates(EffectArchetypes::kAnyArchetype);
            actor = AsActor(*activator);
        } else {
            actor = nullptr;
        }

        Activation::Event event = {actor, this};
        Activation_QEventSource()->Notify(event);

        const PickRefStateChangedEvent pickEvent = {true, true};
        PickRefEventSource* source = DAT_1458d42c0;
        if (!source) {
            source = new (&DAT_1458d42d0) PickRefEventSource(DAT_1458cec18->GetKillSource());
            DAT_1458d42c0 = source;
        }
        source->source.Notify(pickEvent);
    }
    return succeeded;
}
}   // namespace f4m_14040c750
#pragma pop_macro("FORM_SLOT")
#pragma pop_macro("FORM_SLOTS")

// @f4 0x14040da80
// TESObjectREFR::Enable   tesobjectrefr.cpp:11131
namespace f4m_14040da90 {
class BSHandleRefObject : public NiRefObject {
  public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

extern unsigned BSUntypedPointerHandle_hNull;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
class TESObjectREFR;
class Actor;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
    static HandleType CreateHandle(T *apPtr);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

typedef BSSimpleList<ObjectRefHandle> ObjectRefHandleList;
extern void BSSimpleList_RemoveAll(ObjectRefHandleList *self, void *apDeallocateFn, void *apArg); // BSSimpleList::RemoveAll

class BSReadWriteLock {
  public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    unsigned int uiLock;
};
template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T &lock) { lock.LockForRead(); }
    static void Unlock(T &lock) { lock.UnlockRead(); }
};
class BSExtraData;
class BaseExtraList {
  public:
    bool HasExtra(unsigned char acType) const;
    BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
};
class ExtraDataList {
  public:
    bool HasType(unsigned char acType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }
    ObjectRefHandle GetAshPileRef();
    bool ShouldPopOutWhenDisabledByParent();
    bool ShouldPopInWhenEnabledByParent();

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

namespace SpecialRefMetaData {
enum FLAG { kDisabled = 1 };
}
class BGSLocation {
  public:
    static void SetRefMetaDataFlag(unsigned int auiRefID, SpecialRefMetaData::FLAG aeFlag, bool abVal);
};

class BGSOutfit;
class NiAVObject;
enum ENUM_FORM_ID { kFormCONT = 0x1f, kFormNPC = 0x2d, kFormACHR = 0x41 };
inline bool TestFlagBit(unsigned int auiFlags, unsigned int auiBit) { return ((auiFlags >> auiBit) & 1) != 0; }
class TESForm {
  public:
    virtual ~TESForm();
    virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4();
    virtual void formVf5(); virtual void formVf6(); virtual void formVf7(); virtual void formVf8();
    virtual void formVf9(); virtual void formVf10(); virtual void formVf11(); virtual void formVf12();
    virtual void formVf13(); virtual void formVf14(); virtual void formVf15(); virtual void formVf16();
    virtual void formVf17(); virtual void formVf18(); virtual void formVf19(); virtual void formVf20();
    virtual void formVf21(); virtual void formVf22(); virtual void formVf23(); virtual void formVf24();
    virtual void formVf25(); virtual void formVf26(); virtual void formVf27(); virtual void formVf28();
    virtual void formVf29(); virtual void formVf30(); virtual void formVf31(); virtual void formVf32();
    virtual void formVf33(); virtual void formVf34(); virtual void formVf35(); virtual void formVf36();
    virtual void formVf37(); virtual void formVf38(); virtual void formVf39(); virtual void formVf40();
    virtual void SetAltered(bool abAltered);
    virtual void formVf42(); virtual void formVf43(); virtual void formVf44(); virtual void formVf45();
    virtual void formVf46(); virtual void formVf47(); virtual void formVf48(); virtual void formVf49();
    virtual void formVf50(); virtual void formVf51(); virtual void formVf52(); virtual void formVf53();
    virtual void formVf54(); virtual void formVf55(); virtual void formVf56(); virtual void formVf57();
    virtual void formVf58(); virtual void formVf59(); virtual void formVf60(); virtual void formVf61();
    virtual void formVf62(); virtual void formVf63(); virtual void formVf64(); virtual void formVf65();
    virtual void formVf66(); virtual void formVf67(); virtual void formVf68(); virtual void formVf69();
    virtual void formVf70(); virtual void formVf71(); virtual void formVf72(); virtual void formVf73();
    virtual void formVf74(); virtual void formVf75(); virtual void formVf76(); virtual void formVf77();
    virtual void formVf78(); virtual void formVf79(); virtual void formVf80(); virtual void formVf81();
    virtual void formVf82(); virtual void formVf83(); virtual void formVf84(); virtual void formVf85();
    virtual void formVf86(); virtual void formVf87(); virtual void formVf88(); virtual void formVf89();
    virtual void formVf90(); virtual void formVf91(); virtual void formVf92(); virtual void formVf93();
    virtual void formVf94(); virtual void formVf95(); virtual void formVf96(); virtual void formVf97();
    virtual void formVf98(); virtual void formVf99(); virtual void formVf100(); virtual void formVf101();
    virtual void formVf102(); virtual void formVf103(); virtual void formVf104(); virtual void formVf105();
    virtual void formVf106(); virtual void formVf107(); virtual void formVf108(); virtual void formVf109();
    virtual void AddWornOutfitImpl(BGSOutfit *apOutfit, bool abQueueItem);
    virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
    virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
    virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
    virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
    virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
    virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
    virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
    virtual void formVf139();
    virtual NiAVObject *Get3D() const;
    virtual void formVf141(); virtual void formVf142(); virtual void formVf143(); virtual void formVf144();
    virtual void formVf145(); virtual void formVf146(); virtual void formVf147(); virtual void formVf148();
    virtual void formVf149(); virtual void formVf150(); virtual void formVf151(); virtual void formVf152();
    virtual void formVf153(); virtual void formVf154(); virtual void formVf155(); virtual void formVf156();
    virtual void formVf157(); virtual void formVf158(); virtual void formVf159(); virtual void formVf160();
    virtual void formVf161(); virtual void formVf162(); virtual void formVf163(); virtual void formVf164();
    virtual void formVf165(); virtual void formVf166(); virtual void formVf167(); virtual void formVf168();
    virtual void formVf169(); virtual void formVf170(); virtual void formVf171(); virtual void formVf172();
    virtual void formVf173(); virtual void formVf174(); virtual void formVf175();
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);

    void SetDisabled(bool abDisabled);
    bool IsCreated() const;
    bool GetFormFlag(unsigned bit) const { return TestFlagBit(iFormFlags, bit); }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void *pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObjectCONT : public TESForm {
  public:
    char pad20[0x149 - 0x20];
    char cFlags;
};
class TESNPC : public TESForm {
  public:
    char pad20[0x70 - 0x20];
    int iActorBaseFlags;
    char pad74[0x2b0 - 0x74];
    BGSOutfit *pDefOutfit;
};
class TESObjectCELL {
  public:
    char pad00[0x44];
    unsigned char cCellState;
};
struct __declspec(align(16)) OBJ_REFR {
    char Angle[0x10];
    char Location[0x10];
    TESForm *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    void Enable(bool aResetInventory);
    static bool IsAshPile(const TESForm &arForm);
    void InitFromLeveledItemBase();
    bool HasNonStartsEnabledAlias() const;
    ObjectRefHandleList *GetEnableStateChildList();
    ObjectRefHandle GetHandle() {
        if ((m_uiRefCount & 0x3ff) == 0)
            return ObjectRefHandle();
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
    bool ShouldRespawn() const {
        bool bRespawn = false;
        if (!IsCreated()) {
            switch (data.pObjectReference->GetFormType()) {
            case kFormCONT:
                bRespawn = TestFlagBit(static_cast<TESObjectCONT *>(data.pObjectReference)->cFlags, 1);
                break;
            case kFormNPC:
                bRespawn = TestFlagBit(static_cast<TESNPC *>(data.pObjectReference)->iActorBaseFlags, 3);
                break;
            default:
                bRespawn = !GetFormFlag(30);
                break;
            }
        }
        return bRespawn;
    }

    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padf0[0x100 - 0xf0];
    ExtraDataList *spExtraList;
    char pad108[8];
};
extern bool TESObjectREFR_GetEnableStateInverse(TESObjectREFR *self); // TESObjectREFR::IsEnableStateInverse

enum PROCESS_TYPE { kProcessHigh = 0, kProcessLow = 3 };
enum IO_TASK_PRIORITY { kIOPriorityNone };
class Actor;
class ProcessLists;
class ModelLoader;
class TES;
extern ProcessLists *DAT_1458cee98;
extern TES *tes_f;
extern ModelLoader *DAT_1458cee90;
struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
};
class TESPackage : public TESForm {
  public:
    PACKAGE_DATA PackData;
};
struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage *pPackage;
};
class AIProcess {
  public:
    AIProcess();
    ~AIProcess();
    void FadeIn(Actor *, bool abTeleport);
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    void *pMiddleLow;
    void *pMiddleHigh;
    void *pHigh;
    ActorPackage CurrentPackage;
    char pad28[0xe8 - 0x28];
};
class Actor : public TESObjectREFR {
  public:
    ActorHandle GetActorHandle();
    bool RecalcLeveledActor(unsigned int auiCurrentTime);
    TESNPC *GetNPC() const;
    bool ChangeProcessLevel(bool &abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
    void EvaluatePackageAfter3DLoaded(bool abResetAI);
    void Process(float afDelta);
    void EquipBestWeapon();

    char pad110[0x300 - 0x110];
    AIProcess *pCurrentProcess;
    char pad308[0x43c - 0x308];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
};
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor *self); // Actor::GetProcessLevel
extern void Actor_ForceMovementControllerToHigh(Actor *self);
extern void Actor_ForceMovementControllerToNotHigh(Actor *self);

class ProcessLists {
  public:
    static ProcessLists *GetSingleton() { return DAT_1458cee98; }
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
    void AddActorToTempChangeList(Actor *apActor);
};
class NiPoint3;
class TES {
  public:
    static TES *GetSingleton() { return tes_f; }
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
};
class ModelLoader {
  public:
    static ModelLoader *GetSingleton() { return DAT_1458cee90; }
    bool IsReferenceQueued(const TESObjectREFR *apRef) const;
    void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};
class PlayerCharacter {
  public:
    void CheckForQuestTargetUpdate(TESObjectREFR *apMovingRef);
};
namespace DeferredDeleter {
void Add(const ObjectRefHandle &ahRef);
}
extern PlayerCharacter *pPlayer;

// src: PC_PDB_2019 0x14040da90
void TESObjectREFR::Enable(bool aResetInventory) {
    if (GetFormFlag(11)) {
        SetAltered(true);
        SetDisabled(false);
        if (!spExtraList->HasType(0x36) && !(sInGameFormFlags & 1))
            BGSLocation::SetRefMetaDataFlag(iFormID, SpecialRefMetaData::kDisabled, false);
        ObjectRefSmartPointer spashpileref(spExtraList->GetAshPileRef());
        if (spashpileref && IsAshPile(*spashpileref))
            spashpileref->Enable(true);
        Actor *pActor = GetFormType() == kFormACHR ? static_cast<Actor *>(this) : 0;
        if (pActor) {
            if (pActor->pCurrentProcess) {
                ProcessLists::GetSingleton()->RemoveReference(pActor->GetActorHandle(), Actor_GetProcessLevel(pActor));
                delete pActor->pCurrentProcess;
            }
            pActor->uiFlags |= 0x10000000;
            pActor->pCurrentProcess = new AIProcess;
            ProcessLists::GetSingleton()->AddReference(pActor->GetActorHandle(), kProcessLow);
        }
        switch (data.pObjectReference->GetFormType()) {
        case kFormCONT:
            if (aResetInventory)
                ResetInventory(!ShouldRespawn());
            break;
        case kFormNPC:
            if (pActor && aResetInventory) {
                if (!pActor->HasNonStartsEnabledAlias())
                    pActor->RecalcLeveledActor(0xffffffff);
                pActor->ResetInventory(!pActor->ShouldRespawn());
                if (!TestFlagBit(pActor->uiMoreFlags, 12)) {
                    BGSOutfit *pOutfit = pActor->GetNPC()->pDefOutfit;
                    AddWornOutfitImpl(pOutfit, pParentCell ? pParentCell->cCellState != 0 : false);
                }
            }
            break;
        default:
            InitFromLeveledItemBase();
            break;
        }
        bool bQueued = false;
        if (pParentCell) {
            if (TES::GetSingleton()->IsCellLoaded(pParentCell, false) && !Get3D() && !ModelLoader::GetSingleton()->IsReferenceQueued(this)) {
                bQueued = true;
                if (pActor)
                    ProcessLists::GetSingleton()->AddActorToTempChangeList(pActor);
                if (!GetFormFlag(5))
                    ModelLoader::GetSingleton()->QueueReference(this, TES::GetSingleton()->GetCellPriority(pParentCell, 0), false);
            }
        }
        if (pActor) {
            bool bDeleteMeOut = false;
            if (!bQueued) {
                pActor->ChangeProcessLevel(bDeleteMeOut, false, false);
                if (bDeleteMeOut) {
                    DeferredDeleter::Add(pActor->GetHandle());
                    return;
                }
            }
            if (pActor->pCurrentProcess) {
                pActor->EvaluatePackageAfter3DLoaded(true);
                if (Actor_GetProcessLevel(pActor) != kProcessHigh)
                    pActor->Process(0.0f);
                pActor->pCurrentProcess->FadeIn(pActor, true);
                if (Actor_GetProcessLevel(pActor) == kProcessHigh)
                    Actor_ForceMovementControllerToHigh(pActor);
                else
                    Actor_ForceMovementControllerToNotHigh(pActor);
                TESPackage *pPackage = pActor->pCurrentProcess->CurrentPackage.pPackage;
                if (pPackage && TestFlagBit(pPackage->PackData.iPackFlags, 23))
                    pActor->EquipBestWeapon();
            }
        }
        pPlayer->CheckForQuestTargetUpdate(this);
        ObjectRefHandleList *pChildList = GetEnableStateChildList();
        while (pChildList) {
            ObjectRefHandleList *pNext = pChildList->m_pkNext;
            if (!pNext && !pChildList->m_item.iBits)
                break;
            ObjectRefSmartPointer spchild(pChildList->m_item);
            if (spchild) {
                if (TESObjectREFR_GetEnableStateInverse(spchild)) {
                    spchild->spExtraList->ShouldPopOutWhenDisabledByParent();
                    spchild->Disable();
                } else {
                    if (spchild->spExtraList->ShouldPopInWhenEnabledByParent())
                        spchild->iFormFlags |= 0x8000000;
                    spchild->Enable(true);
                }
                pChildList = pNext;
            } else {
                ObjectRefHandleList *pRemoved = pChildList->m_pkNext;
                if (pRemoved) {
                    pChildList->m_pkNext = pRemoved->m_pkNext;
                    pChildList->m_item.iBits = pRemoved->m_item.iBits;
                    pRemoved->m_pkNext = 0;
                    BSSimpleList_RemoveAll(pRemoved, 0, 0);
                    MemoryManager::Instance().Deallocate(pRemoved, false);
                } else {
                    pChildList->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_14040da90

// @f4 0x14040ecc0
// TESObjectREFR::MarkAsPickedUp   tesobjectrefr.cpp:9342
namespace f4m_14040ecd0 {
// src: PC_PDB_2019 0x14040ecd0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int QRefCount() const { return m_uiRefCount & 0x3FF; }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                _InterlockedIncrement(&pObject->m_uiRefCount);
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char aeType);

    void* pHead;
    void* pTail;
    void* pFlags;
};

class TESObjectREFR;
class NiAVObject;

enum EXTRA_DATA_TYPE { EXTRA_DROPPED_ITEM = 0x90 };

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetItemDropper() const;
    void RemoveDroppedItem(BSPointerHandle<TESObjectREFR> ahItem);

    bool RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        return BaseExtra.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtra;       // 0x08
    BSReadWriteLock ExtraRWLock;   // 0x20
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;  // the null handle

// Looks up the reference a handle names; the handle is evaluated before the smart pointer is built.
inline NiPointer<TESObjectREFR> GetRefByHandle(const BSPointerHandle<TESObjectREFR>& ahHandle) {
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spRef);
    return spRef;
}

class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void SetDelete(bool abSet);   // 40
    virtual void SetAltered(bool abSet);  // 41
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void Set3D(NiAVObject* apObject, bool abQueueAttach);  // 136

    void* pSourceFiles;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void MarkAsPickedUp();

    BSPointerHandle<TESObjectREFR> GetHandle() {
        if (QRefCount() == 0) {
            return BSUntypedPointerHandle_hNull;
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    ExtraDataList* spExtraList;  // 0x100
};

// Clears the dropped-item link to whoever dropped this reference, then marks it deleted and altered and drops its 3D.
void TESObjectREFR::MarkAsPickedUp() {
    NiPointer<TESObjectREFR> spdropper = GetRefByHandle(spExtraList->GetItemDropper());
    if (spdropper) {
        spdropper->spExtraList->RemoveDroppedItem(GetHandle());
        spdropper = nullptr;
    }
    spExtraList->RemoveByType(EXTRA_DROPPED_ITEM);
    SetDelete(true);
    SetAltered(true);
    Set3D(nullptr, true);
}
}   // namespace f4m_14040ecd0

// @f4 0x14040eef0
// TESObjectREFR::MoveToStartingLocation   tesobjectrefr.cpp:11958
namespace f4m_14040ef00 {
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
    uint64_t data;
};

struct AutoReadLock {
    __forceinline explicit AutoReadLock(BSReadWriteLock* lock) : lock(lock) {
        lock->BSReadWriteLock_LockForRead();
    }
    __forceinline ~AutoReadLock() {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }
    BSReadWriteLock* lock;
};

struct ExtraData {
    uint8_t unk00[0x18];
    uint8_t valueA[0xc];
    uint8_t valueB[4];
};

struct BaseExtraList {
    ExtraData* BaseExtraList_GetExtraData(uint8_t type) const;
    uint64_t head;
};

struct ExtraDataList {
    uint64_t unk00;
    BaseExtraList base;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

struct Reference {
    void TESObjectREFR_SetAngleOnReference(void* value);
    void TESObjectREFR_SetLocationOnReference(void* value);
    void TESObjectREFR_MoveToStartingLocation();

    uint8_t unk000[0x100];
    ExtraDataList* extraList;
};

// Applies the reference's type-0xe extra data.
void Reference::TESObjectREFR_MoveToStartingLocation() {
    ExtraDataList* list = extraList;
    ExtraData* extra;
    {
        AutoReadLock locker(&list->lock);
        extra = list->base.BaseExtraList_GetExtraData(0xe);
    }
    if (extra) {
        TESObjectREFR_SetAngleOnReference(extra->valueB);
        TESObjectREFR_SetLocationOnReference(extra->valueA);
    }
}
}   // namespace f4m_14040ef00

// @f4 0x14040ef70
// TESObjectREFR::GetStartingPosition   tesobjectrefr.cpp:11970
namespace f4m_14040ef80 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Entry30 {
    uint8_t unk00[0x18];
    NiPoint3 pt18;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj040ef80 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern Entry30* BaseExtraList_GetExtraData(void* sub, uint8_t idx);

// src: PC_PDB_2019 0x14040ef80
void fn_14040ef80(Obj040ef80* self, NiPoint3* outPt) {
    Inner100* inner = self->inner100;
    Entry30* entry;
    {
        ScopedReadLock guard(&inner->lock20);
        entry = BaseExtraList_GetExtraData(inner->sub8, 0xe);
    }
    if (entry) {
        outPt->x = entry->pt18.x;
        outPt->y = entry->pt18.y;
        outPt->z = entry->pt18.z;
    }
}
}   // namespace f4m_14040ef80

// @f4 0x14040f070
// TESObjectREFR::GetEditorLocation   tesobjectrefr.cpp:11979
namespace f4m_14040f080 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
};

class BGSLocation;

class BGSEncounterZone {
public:
    char beforeLocation[0x28];
    BGSLocation* pLocation;
};

class TESWorldSpace {
public:
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : pWorldSpace; }

private:
    char beforeCellFlags[0x40];
    unsigned short sCellFlags;
    char beforeWorldSpace[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

class ExtraStartingPosition : public BSExtraData {
public:
    NiPoint3 position;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

private:
    char extraListFields[0x18];
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int state[2];
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class ExtraDataList {
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetEditorLocation() const;
    BGSLocation* GetLocation() const;

    enum { kStartingPosition = 0xe };
    char beforeExtraList[8];
    BaseExtraList extraList;
    mutable BSReadWriteLock extraLock;
};

class TESObjectREFR {
public:
    virtual BGSLocation* GetEditorLocation() const;

private:
    struct VTable {
        void* beforeGetSaveParentCell[0x5f0 / sizeof(void*)];
        TESObjectCELL* (*GetSaveParentCell)(const TESObjectREFR*);
    };

    TESObjectCELL* GetSaveParentCell() const
    {
        return (*reinterpret_cast<const VTable* const*>(this))->GetSaveParentCell(this);
    }

    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char beforeExtraList[0x100 - 0xe0];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14040f080
BGSLocation* TESObjectREFR::GetEditorLocation() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (zone && zone->pLocation)
        return zone->pLocation;

    if (pParentCell && pParentCell->IsInterior())
        return pParentCell->GetLocation();

    TESObjectCELL* cell = pParentCell;
    if (!cell)
        cell = GetSaveParentCell();
    TESWorldSpace* world = cell ? cell->GetWorldSpace() : nullptr;
    if (world) {
        NiPoint3 position = data.location;
        const ExtraStartingPosition* startingPosition;
        {
            ExtraDataList* extra = spExtraList;
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extra->extraLock);
            startingPosition = static_cast<ExtraStartingPosition*>(extra->extraList.GetExtraData(ExtraDataList::kStartingPosition));
        }
        if (startingPosition)
            position = startingPosition->position;
        return world->GetLocationForWorldCoord(position);
    }

    BGSLocation* location = spExtraList->GetEditorLocation();
    return location ? location : spExtraList->GetLocation();
}
}   // namespace f4m_14040f080

// @f4 0x140410730
// TESObjectREFR::UpdateAddonNodeSoundsRecursive   tesobjectrefr.cpp:14974
namespace f4m_140410740 {
// Walks a 3D tree and attaches (or detaches) the sound handle extra data of every addon node in it.

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiNode;
class NiExtraData;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNodeConst_() const;
    virtual NiNode* IsNode();

    volatile long m_uiRefCount;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    char pad028[0xe0];
    uint64_t m_uFlags;        // 0x108
    uint64_t uiUserData;      // 0x110
    float fFadeAmount;        // 0x118
    char pad11c[0x4];
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
    float m_fMaxWeight_;                       // 0x138
    char pad13c[0x4];
};

class BSValueNode : public NiNode
{
public:
    char pad140[0x4];
    int iValue;   // 0x144
};

extern const NiRTTI BSValueNode_ms_RTTI;   // BSValueNode's RTTI

inline bool IsBSValueNode_(const NiAVObject* apObject)
{
    for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &BSValueNode_ms_RTTI)
            return true;
    }
    return false;
}

class BGSSoundDescriptorForm;

class BGSAddonNode
{
public:
    char pad00[0xb0];
    BGSSoundDescriptorForm* pSoundDescriptor;   // 0xb0

    BGSSoundDescriptorForm* GetSound_() const { return pSoundDescriptor; }
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int auiIndex);
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler's instance
extern BSFixedString* BGSAddonNodeSoundHandleExtra_pTag;    // the extra data's name

class NiExtraData
{
public:
    virtual ~NiExtraData();
};

class BGSAddonNodeSoundHandleExtra : public NiExtraData
{
public:
    BGSAddonNodeSoundHandleExtra(NiAVObject& arObject, const BGSSoundDescriptorForm& arSound);

    char pad08[0x18];
};

class TESObjectREFR
{
public:
    void UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll);
};

// src: PC_PDB_2019 0x140410740
void TESObjectREFR::UpdateAddonNodeSoundsRecursive(NiAVObject* apRoot, bool abDetachAll)
{
    if (!apRoot)
        return;

    bool bDetach = (apRoot->m_uFlags & 1) ? true : abDetachAll;
    if (IsBSValueNode_(apRoot))
    {
        BGSAddonNode* pAddonNode = DAT_1458cf080->GetAddonNode(static_cast<BSValueNode*>(apRoot)->iValue);
        BGSSoundDescriptorForm* pSound = pAddonNode ? pAddonNode->GetSound_() : nullptr;
        if (pSound)
        {
            NiExtraData* pExtra = apRoot->GetExtraData(*BGSAddonNodeSoundHandleExtra_pTag);
            if (bDetach)
            {
                if (pExtra)
                    apRoot->RemoveExtraData(*BGSAddonNodeSoundHandleExtra_pTag);
            }
            else if (!pExtra)
            {
                apRoot->AddExtraData(new BGSAddonNodeSoundHandleExtra(*apRoot, *pSound));
            }
        }
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode)
    {
        for (unsigned int i = 0; i < pNode->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
            if (pChild)
                UpdateAddonNodeSoundsRecursive(pChild, bDetach);
        }
    }
}
}   // namespace f4m_140410740

// @f4 0x140411720
// TESObjectREFR::SetBoneCulled   tesobjectrefr.cpp:22810
namespace f4m_140411730 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void BSFixedString_ctor(BSFixedString_FUN_141b41e60* self) throw();

struct Registry_140411730;
uint8_t AnimationUtils_CullBoneHelper(void* self, void* id, uint8_t flag, BSFixedString_FUN_141b41e60* name) throw();
void ExtraDataList_AddCulledBone(Registry_140411730* reg, void* id, BSFixedString_FUN_141b41e60* name) throw();
void ExtraDataList_RemoveCulledBone(Registry_140411730* reg, void* id) throw();

class Owner_140411730
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Notify(uint32_t flags);      // 0x68

    char pad[0x100 - 8];
    Registry_140411730* registry;             // 0x100

    uint8_t TESObjectREFR_SetBoneCulled(void* id, uint8_t flag);
};

uint8_t Owner_140411730::TESObjectREFR_SetBoneCulled(void* id, uint8_t flag)
{
    BSFixedString_FUN_141b41e60 name;
    BSFixedString_ctor(&name);
    uint8_t result = AnimationUtils_CullBoneHelper(this, id, flag, &name);
    if (result)
    {
        if (flag)
        {
            ExtraDataList_AddCulledBone(registry, id, &name);
            Notify(0x80000000);
        }
        else
            ExtraDataList_RemoveCulledBone(registry, id);
    }
    return result;
}
}   // namespace f4m_140411730

// @f4 0x140412120
// TESObjectREFR::CreateLoadedData   tesobjectrefr.cpp:15600
namespace f4m_140412130 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject : public NiRefObject {};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
};

struct ENCOUNTER_ZONE_DATA {
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    signed char ownerRank; // guessed name
    unsigned char minimumLevel; // guessed name
    signed char flags; // guessed name
};
class BGSEncounterZone : public TESForm {
public:
    bool IsWorkshop() const { return (Data.flags & 8) != 0; } // guessed name: flag 8 is taken to mark a workshop zone
    ENCOUNTER_ZONE_DATA Data;
};

struct LOADED_REF_DATA {
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
    unsigned short flags; // guessed name
    unsigned short uiUnknown22; // meaning unknown

    LOADED_REF_DATA() : uiUnknown00(0), uiUnknown08(0), uiUnknown10(0),
        fUnknown18(-FLT_MAX), fUnknown1C(-1.0f), flags(0), uiUnknown22(0) {}

    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

class BGSInventoryList;
class TBO_InstanceData;
class ExtraDataList {
public:
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BGSEncounterZone* GetEncounterZone() const;
protected:
    void CreateLoadedData();
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 0x140412130
void TESObjectREFR::CreateLoadedData()
{
    if (pLoadedData)
        return;

    AutoMemContext context(static_cast<MEM_CONTEXT>(100), false, 0, 0);
    pLoadedData = new LOADED_REF_DATA;
    BGSEncounterZone* zone = GetEncounterZone();
    if (zone && zone->IsWorkshop() && pLoadedData)
        pLoadedData->flags |= 0x8000;
    spExtraList->CreateInstanceData(data.pObjectReference, true);
}
}   // namespace f4m_140412130

// @f4 0x140412fd0
// RefrAudioUtils::KillRefrLoopingSound   tesobjectrefr.cpp:14812
namespace f4m_140412fe0 {
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

extern uint32_t BSUntypedPointerHandle_hNull;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

class HandleManager;
template <class T, class Handle>
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle(T* object)
    {
        *this = GetHandle(object);
    }
    static BSPointerHandle GetHandle(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            return BSPointerHandle();
        return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    static void DestructEntry(Entry* entry);

    __forceinline bool RemoveAt(Entry* table, unsigned int hash, const Key& key)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            DestructEntry(entry);
                        } else {
                            DestructEntry(entry);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::RemoveAt(this->entries, hash, key);
    }
};

namespace RefrAudioUtils {
class RefrLoopingSoundEntry {
public:
    uint64_t unk00;
};
void KillRefrLoopingSound(TESObjectREFR& arRef);
}

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

extern uint16_t DAT_1436ea1a0;
extern BSSpinLock RefrAudioUtils_RefrLoopLock;
extern BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> > DAT_1436ea3f0;

extern "C" void StopLoopingSoundOnRefr_f(TESObjectREFR& arRef, uint16_t auiSlot);

// src: PC_PDB_2019 0x140412fe0
void RefrAudioUtils::KillRefrLoopingSound(TESObjectREFR& arRef)
{
    StopLoopingSoundOnRefr_f(arRef, DAT_1436ea1a0);
    BSAutoLock<BSSpinLock> lock(RefrAudioUtils_RefrLoopLock);
    BSPointerHandle<TESObjectREFR> handle(&arRef);
    DAT_1436ea3f0.RemoveAt(handle);
}
}   // namespace f4m_140412fe0

// @f4 0x140416f20
// <lambda_d477fbafef1d7201ec510220a167b427>::<helper_func_cdecl>   tesobjectrefr.cpp:14863
namespace f4m_140416f30 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a stale handle is cleared and gives nothing.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

namespace RefrAudioUtils {
// A looping sound playing on a reference.  src: PC_PDB_2019 RefrAudioUtils::RefrLoopingSoundEntry
struct RefrLoopingSoundEntry;
}

// src: PC_PDB_2019 BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>
template <class T, template <class> class RefManager>
class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// (anonymous namespace)::StopLoopingSoundOnRefr.  src: PC_PDB_2019 0x140416d10
void StopLoopingSoundOnRefr_f(TESObjectREFR& arRef, unsigned int aFadeMS);

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown140416f30Handle;

// The lambda that stops the looping sound of every reference in the table.
struct Unknown140416f30Lambda {
    BSContainer::ForEachResult operator()(Unknown140416f30Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>&) const
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aRefHndl, spref);
        if (spref.m_pObject) {
            StopLoopingSoundOnRefr_f(*spref.m_pObject, 0);
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }

    // The lambda as a plain function.
    static BSContainer::ForEachResult lambda_d477fbaf(Unknown140416f30Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>& p0);
};

// src: PC_PDB_2019 0x140416f30 (a lambda's helper function)
BSContainer::ForEachResult Unknown140416f30Lambda::lambda_d477fbaf(Unknown140416f30Handle aRefHndl, BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>& p0)
{
    return Unknown140416f30Lambda()(aRefHndl, p0);
}
}   // namespace f4m_140416f30

// @f4 0x140418130
// `anonymous namespace'::CreateActorValueStorage   tesobjectrefr.cpp:22574
namespace f4m_140418140 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForRead(); }
    ~BSAutoReadLock() { if (m_pLock) m_pLock->UnlockRead(); }
    BSReadWriteLock* m_pLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (m_pLock) m_pLock->UnlockWrite(); }
    BSReadWriteLock* m_pLock;
};

class BSExtraData {
public:
    BSExtraData(uint8_t aType) : pNext(0), usFlags(0), ucType(aType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* GetExtraData(uint8_t aType) const;
    bool HasExtra(uint8_t aType) const;
};

class ExtraDataList {
public:
    uint8_t pad00[0x08];
    BaseExtraList m_ExtraData;
    uint8_t pad09[0x17];
    BSReadWriteLock m_Lock;
};

class ActorValueStorage {
public:
    ActorValueStorage() throw();
    uint8_t data[0x38];
};

class ExtraActorValueStorage : public BSExtraData {
public:
    ExtraActorValueStorage() : BSExtraData(0xC2) {}
    virtual ~ExtraActorValueStorage();

    ActorValueStorage storage;
};

class TESObjectREFR {
public:
    bool HasExtra(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.HasExtra(aType);
    }
    BSExtraData* GetExtraData(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.GetExtraData(aType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra) {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoWriteLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.AddExtra(apExtra);
    }

    uint8_t pad00[0x100];
    ExtraDataList* spExtraList;
};

namespace {

// src: PC_PDB_2019 0x140418140
ActorValueStorage* CreateActorValueStorage(TESObjectREFR& arReference) {
    if (arReference.HasExtra(0xC2)) {
        ExtraActorValueStorage* pkExtra = static_cast<ExtraActorValueStorage*>(arReference.GetExtraData(0xC2));
        if (pkExtra) {
            return &pkExtra->storage;
        }
        return 0;
    } else {
        void* pMem = MemoryManager::Instance()->Allocate(sizeof(ExtraActorValueStorage), 0, false);
        ExtraActorValueStorage* pkExtra = pMem ? new (pMem) ExtraActorValueStorage() : 0;
        arReference.AddExtra(pkExtra);
        return &pkExtra->storage;
    }
}

}
}   // namespace f4m_140418140

// @f4 0x140419ef0
// <lambda_e407fc683c0335438ce7f5db8abae51e>::operator()   bgsinventoryitem.h:585
namespace f4m_140419f00 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

struct LookupResult {
    ~LookupResult() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    void* key;
    NiRefObject* object;
};

LookupResult BGSObjectInstance_ctor(void* key, void* unused);

struct ValueSource {
    void* key;
};

struct Value;
Value* BGSEquipType_GetEquipSlot(ValueSource* source);

class ResultTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6a();
    virtual void Unk6b();
    virtual void Unk6c();
    virtual void Unk6d();
    virtual void Unk6e();
    virtual void Unk6f();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Apply(const LookupResult& result, Value* value);
};

struct ApplyVisitor {
    uint32_t lambda_e407fc68_op_call();

    ResultTarget** target;
    ValueSource* source;
};

// Looks the source key up and applies the result to the target; always continues.
uint32_t ApplyVisitor::lambda_e407fc68_op_call() {
    void* key = source->key;
    Value* value = BGSEquipType_GetEquipSlot(source);
    ResultTarget** destination = target;
    LookupResult result = BGSObjectInstance_ctor(key, 0);
    (*destination)->Apply(result, value);
    return 1;
}
}   // namespace f4m_140419f00

// @f4 0x14041b670
// BGSInventoryList::ForEach<<lambda_30569f16f70f07f0bec06e17d02fac17> >   bgsinventorylist.h:227
namespace f4m_14041b680 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CompletelyRemoveWornFunctor;

struct UnequipEachFunctor
{
    CompletelyRemoveWornFunctor& unequipFunctor;
};

class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void BGSInventoryList_ForEach(const UnequipEachFunctor& arFunctor) const;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x14041b680 (BGSInventoryList::ForEach<lambda>; placeholder name)
void BGSInventoryList::BGSInventoryList_ForEach(const UnequipEachFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunctor.unequipFunctor);
}
}   // namespace f4m_14041b680

// @f4 0x14041b700
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_3fa7211a206cbe8713fa76b8db17b899> >   bstarray.h:712
namespace f4m_14041b710 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14041b710Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14041b710Functor {
    const void* const* vtable;
    Unknown14041b710Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown14041b710Array {
    void Add(TESBoundObject* object)
    {
        Unknown14041b710Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.data) + index;
        if (slot) {
            *slot = object;
        }
    }

    Unknown14041b710Allocator allocator;
    BSTArrayBase base;
};

enum EXTRA_DATA_TYPE {
};

// An object and its stacks.  src: PC_PDB_2019 0x1401a5eb0
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Collects the object of every item that carries extra data 0x8e.
struct Unknown14041b710Visit {
    void operator()(BGSInventoryItem item) const
    {
        if (item.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
            objects.Add(item.pObject);
        }
    }

    Unknown14041b710Array& objects;
};

// A BSTArray of inventory items.  src: PC_PDB_2019 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator> layout)
class Unknown14041b710ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult BSTArray_ForEach_5(const Unknown14041b710Visit& functor) const;
};

// Visits every item of the array.  src: PC_PDB_2019 0x14041b710
BSContainer::ForEachResult Unknown14041b710ItemArray::BSTArray_ForEach_5(const Unknown14041b710Visit& functor) const
{
    BGSInventoryItem* last = nullptr;
    BGSInventoryItem* first = nullptr;
    if (size) {
        first = static_cast<BGSInventoryItem*>(data);
        last = first + size;
    }
    for (BGSInventoryItem* item = first; item != last; ++item) {
        functor(*item);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14041b710

// @f4 0x14041c1d0
// BSTArray<TBO_InstanceData *,BSTSmallArrayHeapAllocator<512> >::ForEach<<lambda_cabe194b51389450c378396b1f0927a0> >   bstarray.h:700
namespace f4m_14041c2b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;   // a BSTSmartPointer in the game; its release is written out in the destructor
};

class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};
// Class name from RTTI. Slot 0 name is a guess (an operator() overload next to the one-argument operator());
// slot 1 is pure here and GetBestWeaponFunctor overrides it as ItemQualifies.
class InventoryScoringFunctor {
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem&, const BGSObjectInstance&);
    virtual bool ItemQualifies(const BGSObjectInstance& arInstance) const = 0;
};

struct lambda_cabe194b51389450c378396b1f0927a0 {
    InventoryScoringFunctor* pScorer;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(TBO_InstanceData* const& apData) const {
        TESForm* pObject = rItem.pObject;
        return (*pScorer)(rItem, BGSObjectInstance(pObject, apData));
    }
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000u) ? local : pHeap; }
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the high capacity bit is set.
    };
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pItem = rhs.pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->GetBuffer())); }
    iterator end() { return iterator(this->size ? static_cast<T*>(this->GetBuffer()) + this->size : 0); }

    // src: PC_PDB_2019 0x14041c2b0
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) {
        iterator aIt(0);
        aIt = begin();
        const iterator aEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach(const lambda_cabe194b51389450c378396b1f0927a0&);
}   // namespace f4m_14041c2b0

// @f4 0x14041c820
// BGSInventoryList::ForEach<CollectUsedUniqueIDsVisitor>   bgsinventorylist.h:147
namespace f4m_14041c830 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CollectUsedUniqueIDsVisitor;

class BGSInventoryItem
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void BGSInventoryList_ForEach_2(CollectUsedUniqueIDsVisitor& arFunctor) const;

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }};

// src: PC_PDB_2019 0x14041c830 (BGSInventoryList::ForEach<CollectUsedUniqueIDsVisitor>; a member template, so placeholder name)
void BGSInventoryList::BGSInventoryList_ForEach_2(CollectUsedUniqueIDsVisitor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (const BGSInventoryItem& item : *this)
        item.ForEachExtraList(arFunctor);
}
}   // namespace f4m_14041c830

// @f4 0x14041d990
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor>   bsanimationgraphmanager.h:157
namespace f4m_14041d9a0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_op_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_op_call(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_14041d9a0

// @f4 0x14041ead0
// TESContainer::ForEachContainerObject<<lambda_bc8a8526d3b2b5cae6912dc382b03b12> >   tescontainer.h:183
namespace f4m_14041eae0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14041eae0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14041eae0Functor {
    const void* const* vtable;
    Unknown14041eae0Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown14041eae0Array {
    void Add(TESBoundObject* object)
    {
        Unknown14041eae0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESBoundObject**>(allocator.data) + index) TESBoundObject*(object);
    }

    Unknown14041eae0Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Unknown14041eae0Stack {
    void* vtable;
    uint32_t refCount;
    void* next;
    void* extra;
    uint32_t count;
};

enum EXTRA_DATA_TYPE {
};

// An object and its stacks.  src: PC_PDB_2019 0x1401a5eb0
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    Unknown14041eae0Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Adds the item's object to the array when the item carries extra data 0x8e.
inline void Collect(Unknown14041eae0Array*& objects, BGSInventoryItem copy)
{
    if (copy.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
        objects->Add(copy.pObject);
    }
}

// What the visit captures: the item to fill and the array collecting the objects.
struct Unknown14041eae0Visit {
    BGSInventoryItem& item;
    Unknown14041eae0Array*& objects;


};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult TESContainer_ForEachContainerObject_9(const Unknown14041eae0Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and collects the
// objects whose copied item carries extra data 0x8e.  src: PC_PDB_2019 0x14041eae0
BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject_9(const Unknown14041eae0Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Collect(arFunc.objects, arFunc.item);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14041eae0

// @f4 0x140421280
// ExtraDataList::ForEachLinkedRef<<lambda_9109c88bb22e68e9fcce86d96663f57f> >   extradatalist.h:1185
namespace f4m_140421290 {
// src: PC_PDB_2019 0x140421290
class BSReadWriteLock { public: void LockForRead(); void UnlockRead(); };
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& l) : lock(&l) { l.LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class BaseExtraList { public: char listState[24]; BSExtraData* GetExtraData(unsigned char) const; };
class LinkedRefs : public BSExtraData { public: char refs; };
struct Callback;
struct Visitor { const Callback& callback; LinkedRefs* record; bool& continued; };
void BSTArray_ForEach_6(void*,const Visitor&);
class ExtraDataList {
    void* state; BaseExtraList base; mutable BSReadWriteLock lock;
public:
    void ExtraDataList_ForEachLinkedRef(const Callback& callback) const;
};
void ExtraDataList::ExtraDataList_ForEachLinkedRef(const Callback& callback) const {
    LinkedRefs* record;
    {
        ReadGuard guard(lock);
        record=static_cast<LinkedRefs*>(base.GetExtraData(0x50));
    }
    if (record) {
        bool continued = true;
        Visitor visitor = {callback,record,continued};
        BSTArray_ForEach_6(&record->refs,visitor);
    }
}
}   // namespace f4m_140421290

// @f4 0x140421a00
// BGSInventoryItem::ForEachStack<InitWornFunctor>   bgsinventoryitem.h:256
namespace f4m_140421a10 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
enum SEX { SEX_MALE, SEX_FEMALE };

class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class TESRace;
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char data[0x46];
    unsigned short usIndex;
  };
  char armoData[0x2a6 - sizeof(TESForm)];
  unsigned short usIndex;
  static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor,
                         TESRace *apRace,
                         const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex,
                         unsigned short auiIndex);
};
class TESNPC : public TESForm {
public:
  char npcData[0x70 - sizeof(TESForm)];
  unsigned int uiActorBaseFlags;
  char npcData2[0x1b8 - 0x74];
  TESRace *pRace;
  SEX GetSex() const { return (SEX)(uiActorBaseFlags & 1); }
};
class TESObjectREFR {
public:
  char refData[0xe0];
  TESForm *pBaseObject;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    long refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };
  TESForm *pObject;
  Stack *spStackData;
  template <class F>
  BSContainer::ForEachResult ForEachStack(F &arFunctor) const;
};

class InitWornFunctor;
struct WeaponWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
struct LightWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex(const unsigned int &auiSlots,
                          const WeaponWornLambda &arFunc);
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex_2(const unsigned int &auiSlots,
                          const LightWornLambda &arFunc);

class InitWornFunctor {
public:
  TESObjectREFR *pRef;
  const BSTSmartPointer<BipedAnim> &spBiped;
  unsigned int uiUnk10;
  int eFormType;
  TESForm *pObject;
  bool bUnk20;
  bool bArmorAdded;
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack *apStack) {
    BGSObjectInstance instance(pObject, apStack->spExtra->GetInstanceData());
    switch (eFormType) {
    case 0x2b: {
      WeaponWornLambda func = {&instance, this};
      BGSInventoryEquipSlots_ForEachEquipSlotIndex(apStack->usFlags & 7, func);
    } break;
    case 0x22: {
      LightWornLambda func = {&instance, this};
      BGSInventoryEquipSlots_ForEachEquipSlotIndex_2(apStack->usFlags & 7, func);
    } break;
    case 0x1d:
      if (apStack->usFlags & 7) {
        TESNPC *npc = static_cast<TESNPC *>(pRef->pBaseObject);
        BGSObjectInstanceT<TESObjectARMO> armor(
            pObject, apStack->spExtra->GetInstanceData());
        unsigned short index =
            armor.pInstanceData
                ? static_cast<TESObjectARMO::InstanceData *>(
                      armor.pInstanceData)->usIndex
                : static_cast<TESObjectARMO *>(armor.pObject)->usIndex;
        TESObjectARMO::AddToBiped(armor, npc->pRace, spBiped, npc->GetSex(),
                                  index);
        bArmorAdded = true;
      }
      break;
    }
    return BSContainer::Continue;
  }
};

template <>
// src: PC_PDB_2019 0x140421a10
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack<InitWornFunctor>(InitWornFunctor &arFunctor) const {
  BSContainer::ForEachResult result = BSContainer::Continue;
  const Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = arFunctor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}
}   // namespace f4m_140421a10

// @f4 0x140421d70
// NiExtraDataContainer::GetOrCreate<<lambda_4a6cf03ddac61ebc18057a83d9773920> >   niextradata.h:166
namespace f4m_140421d80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSReadWriteLock_140421d80
{
    void BSReadWriteLock_LockForWrite() throw();   // LockForWrite
    void BSReadWriteLock_UnlockWrite() throw();   // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140421d80
{
    explicit BSAutoWriteLock_140421d80(BSReadWriteLock_140421d80* l) throw() : lock(l) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_140421d80() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockWrite();
    }

    BSReadWriteLock_140421d80* lock;
};

struct BSFixedString;
struct NiExtraData;

struct NiExtraDataContainer
{
    NiExtraData** data;                 // 0x00
    char pad08[0x10];
    BSReadWriteLock_140421d80 Lock;     // 0x18

    NiExtraData* NiExtraDataContainer_GetOrCreate(const BSFixedString& arKey);
};

int NiExtraDataContainer_FindIndex(NiExtraDataContainer* self, const BSFixedString& key);       // FindIndex
void NiExtraDataContainer_CheckLargeSize(NiExtraDataContainer* self);                                // CheckLargeSize
void BSTArray_Add(NiExtraDataContainer* self, NiExtraData* item);             // BSTArray::Add
NiExtraData* BSXFlags_ctor(void* memory, int flags);                           // BSXFlags::BSXFlags

NiExtraData* NiExtraDataContainer::NiExtraDataContainer_GetOrCreate(const BSFixedString& arKey)
{
    BSAutoWriteLock_140421d80 guard(&Lock);
    NiExtraData* result;
    int index = NiExtraDataContainer_FindIndex(this, arKey);
    if (index >= 0)
    {
        result = data[(uint32_t)index];
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
        result = memory ? BSXFlags_ctor(memory, 2) : 0;
        if (result)
        {
            BSTArray_Add(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace f4m_140421d80

// @f4 0x140421e30
// NiExtraDataContainer::GetOrCreate<<lambda_be24b7a490a1a42e2f5160351d55356f> >   niextradata.h:166
namespace f4m_140421e40 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock_140421e40
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_140421e40(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock_140421e40()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* BSXFlags_ctor_2(void* memory);

struct Map_1401cd540_140421e40
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* NiExtraDataContainer_GetOrCreate_2(const void* key);
};

int NiExtraDataContainer_FindIndex(Map_1401cd540_140421e40* map, const void* key);
void BSTArray_Add(Map_1401cd540_140421e40* map, Entry_1401cd540* entry);
void NiExtraDataContainer_CheckLargeSize(Map_1401cd540_140421e40* map);

Entry_1401cd540* Map_1401cd540_140421e40::NiExtraDataContainer_GetOrCreate_2(const void* key)
{
    BSAutoWriteLock_140421e40 locker(&lock);
    Entry_1401cd540* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)BSXFlags_ctor_2(memory) : 0;
        if (result) {
            BSTArray_Add(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace f4m_140421e40

// @f4 0x140422170
// ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader,ShaderReferenceEffect>   referenceeffect.h:67
namespace f4m_140422180 {
// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140422180 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases and layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

class BGSArtObject;
class NiAVObject;
class ReferenceEffectController;
class TESEffectShader;
class TESObjectREFR;

// src: PDB 1.10.155 (member, the default constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(unsigned int aiBits) : iBits(aiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

// src: PDB 1.10.155 (the null handle the map does not name)
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

// src: PDB 1.10.155 (base, the constructors taking the handle and an unsigned int, the size, 0x4)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle(0) {}
    BSPointerHandle(unsigned int aiBits) : Handle(aiBits) {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base, the size, 0x120)
class NiAVObject : public NiRefObject
{
private:
    uint8_t unknown010[0x110];
};

// src: PDB 1.10.155 (the virtual destructor, the size, 0x8)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: PDB 1.10.155 (base, members, the default constructor, the size, 0x28)
class OwnedController : public ReferenceEffectController
{
public:
    OwnedController()
        : pShader(0), pArt(0), spAttachRootOverride(0), hTarget(0), hFacingTarget(BSUntypedPointerHandle_hNull)
    {
    }
    OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget,
                    NiAVObject* apAttachRootOverride);

private:
    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiPointer<NiAVObject> spAttachRootOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFacingTarget;
};

// src: PDB 1.10.155 (base, member, the constructor, the size, 0x30)
class OwnedCameraEffectController : public OwnedController
{
public:
    OwnedCameraEffectController(TESEffectShader*, bool) : OwnedController(), bInheritRotation(false) {}

private:
    bool bInheritRotation;
};

// src: PDB 1.10.155 (the virtual destructor, the size, 0x30)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();

private:
    uint8_t unknown008[0x28];
};

// src: PDB 1.10.155 (base, members, InitializeTransientHitEffect and its parameters, the size, 0x48)
class ReferenceEffect : public BSTempEffect
{
public:
    template <class TShader, class TEffect>
    static TEffect* InstantiateTransientHitEffect(TESObjectREFR* apRefObject, TESEffectShader* apArt, float afTime,
                                                  TESObjectREFR* apFacingTarget, bool abAttachToCamera,
                                                  bool abInheritRotation, NiAVObject* ap3D, bool abInterfaceEffect);

    static void InitializeTransientHitEffect(ReferenceEffect* apEffect, float afTime, bool abInterfaceEffect);

private:
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAimAtTarget;
    bool bFinished;
    bool bOwnController;
    uint8_t unknown042[0x6];
};

// src: PDB 1.10.155 (base, ShaderReferenceEffect's constructor and its parameter, the size, 0x120)
class ShaderReferenceEffect : public ReferenceEffect
{
public:
    ShaderReferenceEffect(ReferenceEffectController& arController);

private:
    uint8_t unknown048[0xd8];
};

template <>
ShaderReferenceEffect* ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(
    TESObjectREFR* apRefObject, TESEffectShader* apArt, float afTime, TESObjectREFR* apFacingTarget,
    bool abAttachToCamera, bool abInheritRotation, NiAVObject* ap3D, bool abInterfaceEffect)
{
    OwnedController* pController;

    if (abAttachToCamera)
        pController = new OwnedCameraEffectController(apArt, abInheritRotation);
    else
        pController = new OwnedController(apRefObject, apArt, apFacingTarget, ap3D);

    ShaderReferenceEffect* pEffect = new ShaderReferenceEffect(*pController);
    InitializeTransientHitEffect(pEffect, afTime, abInterfaceEffect);
    return pEffect;
}
}   // namespace f4m_140422180

// @f4 0x140422890
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:962
namespace f4m_1404228a0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the function template instance, its parameters, and the class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESObjectREFR;
class HandleManager;
class BGSSoundDescriptorForm;

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* pOldPtr = pPtr;
        if (apRhs != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (this != &aRhs)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge, and the assignment from a value)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignments from a pointer and
// from a NiPointer, the conversion, the dereference, getPtr and the comparisons)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (this != &arPtr)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale entry clears the handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructor from a handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown028[0xe8];
};

namespace
{
    // src: PC_PDB_2019 0x140416d10
    void StopLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short aFadeMS);
}

namespace RefrAudioUtils
{
    // src: PDB 1.10.155 (base, members; the size, 0x18)
    class RefrLoopingSoundEntry : public BSIntrusiveRefCounted
    {
    public:
        const BGSSoundDescriptorForm* pSound;
        float MaxDistSq;
        bool Active;
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (captures and call operator of <lambda_d477fbafef1d7201ec510220a167b427>: captureless, the handle by value)
class lambda_d477fbafef1d7201ec510220a167b427
{
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aRefHndl,
                                          const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>& arValue) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefHndl);
        if (spref.getPtr() != 0)
            StopLoopingSoundOnRefr(*spref, 0);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

namespace HandleDetail
{
    // src: PDB 1.10.155 (struct HandleDetail::AsKeyStorage: Key, Value, QKey and QValue)
    template <class TLookup, class TStored>
    struct AsKeyStorage
    {
        TLookup QKey() const { return Key; }
        const TStored& QValue() const { return Value; }

        TLookup Key;
        TStored Value;
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the storage base)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage : public HandleDetail::AsKeyStorage<TLookup, TStored>
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    TLookup QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableBase<...>::KillTable<<lambda_d477fbafef1d7201ec510220a167b427> > (src: PDB 1.10.155): a
    // function-template instance over a lambda type, written under its placeholder name
    void BSTScatterTableBase_KillTable(lambda_d477fbafef1d7201ec510220a167b427& aFunctor, bool abFreeMemory);

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::BSTScatterTableBase_KillTable(lambda_d477fbafef1d7201ec510220a167b427& aFunctor, bool abFreeMemory)
{
    EntryType* pEntry = pTable;
    if (pEntry)
    {
        unsigned int uiCount = this->uiSize;
        while (uiCount--)
        {
            if (pEntry->pNext)
            {
                aFunctor(pEntry->QKey(), pEntry->QValue());
                pEntry->~EntryType();
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                                        BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>,
                                                        BSTScatterTableDefaultKVStorage,
                                                        BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >,
                                                        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                                                                                     BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>,
                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                        8> >::BSTScatterTableBase_KillTable(lambda_d477fbafef1d7201ec510220a167b427& aFunctor, bool abFreeMemory);
}   // namespace f4m_1404228a0

// @f4 0x1404244c0
// BGSInventoryList::UnequipAll<CompletelyRemoveWornFunctor>   bgsinventorylist.h:155
namespace f4m_1404244d0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CompletelyRemoveWornFunctor;

class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void BGSInventoryList_UnequipAll(CompletelyRemoveWornFunctor& arFunc);

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1404244d0 (BGSInventoryList::UnequipAll<CompletelyRemoveWornFunctor>; a member template, so placeholder name)
void BGSInventoryList::BGSInventoryList_UnequipAll(CompletelyRemoveWornFunctor& arFunc)
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunc);
}
}   // namespace f4m_1404244d0

// @f4 0x140425680
// BSAnimationGraphEvent::BSAnimationGraphEvent   bsanimationgraphevent.h:35
namespace f4m_140425690 {
extern void BSFixedString_ctor(void *string);
class BSFixedString {
public:
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString(const BSFixedString &source);
  ~BSFixedString();
  const char *data;
};
// src: reasoned — constructs a named context with an empty auxiliary string.
struct NamedContextRecord {
  void *context;
  BSFixedString name;
  BSFixedString auxiliary;
  NamedContextRecord(const BSFixedString &source, void *initialContext);
};
NamedContextRecord::NamedContextRecord(const BSFixedString &source,
                                       void *initialContext)
    : context(initialContext), name(source), auxiliary() {}
}   // namespace f4m_140425690

// @f4 0x140428390
// FindOutfitFunctor::operator()   tesobjectrefr.cpp:16867
namespace f4m_1404283a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BaseExtraList, 24 bytes)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    void* pHead;
    void* pTail;
    unsigned char* pFlags;
};

// src: PC_PDB_2019 (ExtraOutfitItem: the outfit's form id at 0x18)
class ExtraOutfitItem
{
public:
    char cBSExtraData[0x18];
    unsigned int iOutfitID;
};

// src: PC_PDB_2019 (ExtraDataList, 40 bytes)
class ExtraDataList
{
public:
    // Whether the list holds extra data of the type.
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }

    ExtraOutfitItem* ExtraDataList_GetOutfitItem() const;   // ExtraDataList::GetOutfitItem

    unsigned int uiRefCount;
    unsigned int uiPad04;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BGSOutfit: form id at 0x14)
class BGSOutfit
{
public:
    char cData[0x14];
    unsigned int iFormID;
};

// Whether the list's outfit item names the outfit.
inline bool IsItemOfOutfit(const ExtraDataList& arList, const BGSOutfit& arOutfit)
{
    const unsigned int iOutfitID = arOutfit.iFormID;
    return arList.ExtraDataList_GetOutfitItem()->iOutfitID == iOutfitID;
}

// Looks for the extra data list of an item that belongs to the outfit.  src: PC_PDB_2019 (FindOutfitFunctor, 24 bytes)
struct FindOutfitFunctor
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arList);

    const BGSOutfit& rOutfit;
    TESBoundObject* pTargetObj;
    bool bFound;
};

// Stops at the first list whose outfit item names the outfit.
// src: PC_PDB_2019 0x1404283a0
BSContainer::ForEachResult FindOutfitFunctor::operator()(const ExtraDataList& arList)
{
    bFound = arList.HasType(0x8e) && IsItemOfOutfit(arList, rOutfit);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1404283a0

// @f4 0x140428920
// InventoryScoringFunctor::operator()   tesobjectrefr.cpp:20028
namespace f4m_140428930 {
// src: PC_PDB_2019 0x140428930
// BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
// (Shared/TESForms/World/TESObjectREFR.cpp): gathers the item's instance data from its stacks, then scores each
// instance for the user; the visit result decides whether the inventory walk goes on.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayBase constructor / destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TBO_InstanceData;
class TESForm;
class TESBoundObject;
class InventoryScoringFunctor;

typedef BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> > InstanceDataArray140428930;

// The lambda that collects each stack's instance data.
struct CollectLambda140428930
{
    InstanceDataArray140428930* pInstances;
};

// The lambda that scores each collected instance.
struct ScoreLambda140428930
{
    InventoryScoringFunctor* pFunctor;
    const class BGSInventoryItem* pItem;
};

// BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach<lambda>
BSContainer::ForEachResult BSTArray_ForEach_7(InstanceDataArray140428930* apArray, ScoreLambda140428930& arFunctor);

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    void BGSInventoryItem_ForEachStack(CollectLambda140428930& arFunctor) const;   // ForEachStack<lambda>

    TESBoundObject* pObject;   // 00
    void* spStackData;         // 08
};

// src: PC_PDB_2019 (InventoryScoringFunctor)
class InventoryScoringFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const TESForm* pUser;                 // 08
    void* BestCandidate[2];               // 10 BGSObjectInstance
    unsigned int uiBestCandidateCount;    // 20
    float fBestScore;                     // 24
};

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
{
    InstanceDataArray140428930 instances;
    CollectLambda140428930 collect = { &instances };
    arItem.BGSInventoryItem_ForEachStack(collect);
    ScoreLambda140428930 score = { this, &arItem };
    return BSTArray_ForEach_7(&instances, score);
}
}   // namespace f4m_140428930

// @f4 0x1429cd5a0
// `dynamic initializer for 'bLeveledCreaturesAreMarkers''   tesobjectrefr.cpp:20567
namespace f4m_1429cd5b0 {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace f4m_1429cd5b0

// @f4 0x1429cd600
// `dynamic initializer for 'bPreventHavokAddAll''   tesobjectrefr.cpp:495
namespace f4m_1429cd610 {
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
}   // namespace f4m_1429cd610

// @f4 0x1429cd660
// `dynamic initializer for 'bPreventHavokAddClutter''   tesobjectrefr.cpp:493
namespace f4m_1429cd670 {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace f4m_1429cd670

// @f4 0x1429cd780
// `dynamic initializer for 'fDogmeatAttachWEAPRotX''   tesobjectrefr.cpp:499
namespace f4m_1429cd790 {
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
}   // namespace f4m_1429cd790

// @f4 0x1429cd7f0
// `dynamic initializer for 'fDogmeatAttachWEAPRotY''   tesobjectrefr.cpp:500
namespace f4m_1429cd800 {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace f4m_1429cd800

// @f4 0x1429cd860
// `dynamic initializer for 'fDogmeatAttachWEAPRotZ''   tesobjectrefr.cpp:501
namespace f4m_1429cd870 {
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
}   // namespace f4m_1429cd870

// @f4 0x1429cd910
// `dynamic initializer for 'fPrimitiveAlphaAcousticSpace''   tesobjectrefr.cpp:430
namespace f4m_1429cd920 {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace f4m_1429cd920

// @f4 0x1429cd980
// `dynamic initializer for 'fPrimitiveAlphaActivator''   tesobjectrefr.cpp:428
namespace f4m_1429cd990 {
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
}   // namespace f4m_1429cd990

// @f4 0x1429cd9f0
// `dynamic initializer for 'fPrimitiveAlphaCollision''   tesobjectrefr.cpp:435
namespace f4m_1429cda00 {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace f4m_1429cda00

// @f4 0x1429cda60
// `dynamic initializer for 'fPrimitiveAlphaCurrent''   tesobjectrefr.cpp:436
namespace f4m_1429cda70 {
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
}   // namespace f4m_1429cda70

// @f4 0x1429cdad0
// `dynamic initializer for 'fPrimitiveAlphaDecalVolume''   tesobjectrefr.cpp:439
namespace f4m_1429cdae0 {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace f4m_1429cdae0

// @f4 0x1429cdb40
// `dynamic initializer for 'fPrimitiveAlphaLODClipVolume''   tesobjectrefr.cpp:438
namespace f4m_1429cdb50 {
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
}   // namespace f4m_1429cdb50

// @f4 0x1429cdbb0
// `dynamic initializer for 'fPrimitiveAlphaLight''   tesobjectrefr.cpp:437
namespace f4m_1429cdbc0 {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace f4m_1429cdbc0

// @f4 0x1429cdc20
// `dynamic initializer for 'fPrimitiveAlphaMultibound''   tesobjectrefr.cpp:429
namespace f4m_1429cdc30 {
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
}   // namespace f4m_1429cdc30

// @f4 0x1429cdc90
// `dynamic initializer for 'fPrimitiveAlphaMultiplier''   tesobjectrefr.cpp:440
namespace f4m_1429cdca0 {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace f4m_1429cdca0

// @f4 0x1429cdd00
// `dynamic initializer for 'fPrimitiveAlphaOcclusion''   tesobjectrefr.cpp:432
namespace f4m_1429cdd10 {
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
}   // namespace f4m_1429cdd10

// @f4 0x1429cdd70
// `dynamic initializer for 'fPrimitiveAlphaPortal''   tesobjectrefr.cpp:433
namespace f4m_1429cdd80 {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace f4m_1429cdd80

// @f4 0x1429cdde0
// `dynamic initializer for 'fPrimitiveAlphaRoom''   tesobjectrefr.cpp:434
namespace f4m_1429cddf0 {
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
}   // namespace f4m_1429cddf0

// @f4 0x142b69c10
// `dynamic atexit destructor for 'bLeveledCreaturesAreMarkers''
namespace f4m_142b69c20 {
// src: PC_PDB_2019 0x1429cd5b0: bLeveledCreaturesAreMarkers. One definition, two functions: its dynamic initializer 0x1429cd5b0 and its atexit
// destructor 0x142b69c20.
SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);
}   // namespace f4m_142b69c20

// @f4 0x142b69c50
// `dynamic atexit destructor for 'bPreventHavokAddAll''
namespace f4m_142b69c60 {
// src: PC_PDB_2019 0x1429cd610: bPreventHavokAddAll. One definition, two functions: its dynamic initializer 0x1429cd610 and its atexit
// destructor 0x142b69c60.
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
}   // namespace f4m_142b69c60

// @f4 0x142b69c90
// `dynamic atexit destructor for 'bPreventHavokAddClutter''
namespace f4m_142b69ca0 {
// src: PC_PDB_2019 0x1429cd670: bPreventHavokAddClutter. One definition, two functions: its dynamic initializer 0x1429cd670 and its atexit
// destructor 0x142b69ca0.
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
}   // namespace f4m_142b69ca0

// @f4 0x142b69e10
// `dynamic atexit destructor for 'fDogmeatAttachWEAPRotX''
namespace f4m_142b69e20 {
// src: PC_PDB_2019 0x1429cd790: fDogmeatAttachWEAPRotX. One definition, two functions: its dynamic initializer 0x1429cd790 and its atexit
// destructor 0x142b69e20.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
}   // namespace f4m_142b69e20

// @f4 0x142b69e50
// `dynamic atexit destructor for 'fDogmeatAttachWEAPRotY''
namespace f4m_142b69e60 {
// src: PC_PDB_2019 0x1429cd800: fDogmeatAttachWEAPRotY. One definition, two functions: its dynamic initializer 0x1429cd800 and its atexit
// destructor 0x142b69e60.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
}   // namespace f4m_142b69e60

// @f4 0x142b69e90
// `dynamic atexit destructor for 'fDogmeatAttachWEAPRotZ''
namespace f4m_142b69ea0 {
// src: PC_PDB_2019 0x1429cd870: fDogmeatAttachWEAPRotZ. One definition, two functions: its dynamic initializer 0x1429cd870 and its atexit
// destructor 0x142b69ea0.
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
}   // namespace f4m_142b69ea0

// @f4 0x142b69ed0
// `dynamic atexit destructor for 'fPrimitiveAlphaAcousticSpace''
namespace f4m_142b69ee0 {
// src: PC_PDB_2019 0x1429cd920: fPrimitiveAlphaAcousticSpace. One definition, two functions: its dynamic initializer 0x1429cd920 and its atexit
// destructor 0x142b69ee0.
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
}   // namespace f4m_142b69ee0

// @f4 0x142b69f10
// `dynamic atexit destructor for 'fPrimitiveAlphaActivator''
namespace f4m_142b69f20 {
// src: PC_PDB_2019 0x1429cd990: fPrimitiveAlphaActivator. One definition, two functions: its dynamic initializer 0x1429cd990 and its atexit
// destructor 0x142b69f20.
SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
}   // namespace f4m_142b69f20

// @f4 0x142b69f50
// `dynamic atexit destructor for 'fPrimitiveAlphaCollision''
namespace f4m_142b69f60 {
// src: PC_PDB_2019 0x1429cda00: fPrimitiveAlphaCollision. One definition, two functions: its dynamic initializer 0x1429cda00 and its atexit
// destructor 0x142b69f60.
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
}   // namespace f4m_142b69f60

// @f4 0x142b69f90
// `dynamic atexit destructor for 'fPrimitiveAlphaCurrent''
namespace f4m_142b69fa0 {
// src: PC_PDB_2019 0x1429cda70: fPrimitiveAlphaCurrent. One definition, two functions: its dynamic initializer 0x1429cda70 and its atexit
// destructor 0x142b69fa0.
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
}   // namespace f4m_142b69fa0

// @f4 0x142b69fd0
// `dynamic atexit destructor for 'fPrimitiveAlphaDecalVolume''
namespace f4m_142b69fe0 {
// src: PC_PDB_2019 0x1429cdae0: fPrimitiveAlphaDecalVolume. One definition, two functions: its dynamic initializer 0x1429cdae0 and its atexit
// destructor 0x142b69fe0.
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
}   // namespace f4m_142b69fe0

// @f4 0x142b6a010
// `dynamic atexit destructor for 'fPrimitiveAlphaLODClipVolume''
namespace f4m_142b6a020 {
// src: PC_PDB_2019 0x1429cdb50: fPrimitiveAlphaLODClipVolume. One definition, two functions: its dynamic initializer 0x1429cdb50 and its atexit
// destructor 0x142b6a020.
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
}   // namespace f4m_142b6a020

// @f4 0x142b6a050
// `dynamic atexit destructor for 'fPrimitiveAlphaLight''
namespace f4m_142b6a060 {
// src: PC_PDB_2019 0x1429cdbc0: fPrimitiveAlphaLight. One definition, two functions: its dynamic initializer 0x1429cdbc0 and its atexit
// destructor 0x142b6a060.
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
}   // namespace f4m_142b6a060

// @f4 0x142b6a090
// `dynamic atexit destructor for 'fPrimitiveAlphaMultibound''
namespace f4m_142b6a0a0 {
// src: PC_PDB_2019 0x1429cdc30: fPrimitiveAlphaMultibound. One definition, two functions: its dynamic initializer 0x1429cdc30 and its atexit
// destructor 0x142b6a0a0.
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
}   // namespace f4m_142b6a0a0

// @f4 0x142b6a0d0
// `dynamic atexit destructor for 'fPrimitiveAlphaMultiplier''
namespace f4m_142b6a0e0 {
// src: PC_PDB_2019 0x1429cdca0: fPrimitiveAlphaMultiplier. One definition, two functions: its dynamic initializer 0x1429cdca0 and its atexit
// destructor 0x142b6a0e0.
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
}   // namespace f4m_142b6a0e0

// @f4 0x142b6a110
// `dynamic atexit destructor for 'fPrimitiveAlphaOcclusion''
namespace f4m_142b6a120 {
// src: PC_PDB_2019 0x1429cdd10: fPrimitiveAlphaOcclusion. One definition, two functions: its dynamic initializer 0x1429cdd10 and its atexit
// destructor 0x142b6a120.
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
}   // namespace f4m_142b6a120

// @f4 0x142b6a150
// `dynamic atexit destructor for 'fPrimitiveAlphaPortal''
namespace f4m_142b6a160 {
// src: PC_PDB_2019 0x1429cdd80: fPrimitiveAlphaPortal. One definition, two functions: its dynamic initializer 0x1429cdd80 and its atexit
// destructor 0x142b6a160.
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
}   // namespace f4m_142b6a160

// @f4 0x142b6a190
// `dynamic atexit destructor for 'fPrimitiveAlphaRoom''
namespace f4m_142b6a1a0 {
// src: PC_PDB_2019 0x1429cddf0: fPrimitiveAlphaRoom. One definition, two functions: its dynamic initializer 0x1429cddf0 and its atexit
// destructor 0x142b6a1a0.
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
}   // namespace f4m_142b6a1a0

// @f4 0x142b6a1d0
// `dynamic atexit destructor for 'fPrimitiveAlphaSoundEmitter''
namespace f4m_142b6a1e0 {
// src: PC_PDB_2019 0x1429cde60: fPrimitiveAlphaSoundEmitter. One definition, two functions: its dynamic initializer 0x1429cde60 and its atexit
// destructor 0x142b6a1e0.
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
}   // namespace f4m_142b6a1e0
