#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140f6bbb0
// PlayerChairEnterHandler::executeHandler   animationeventhandlers.cpp:1679
namespace f4m_140f6bbc0 {
class BGSKeyword;
class TESObjectREFR;
class TBO_InstanceData;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const throw();
};

class TESObjectREFRSinks {
public:
  virtual ~TESObjectREFRSinks();
  char sinkData[0x18];
};

class ExtraDataList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public TESObjectREFRSinks,
                      public IKeywordFormBase {
public:
  char referenceState[0xe0 - 0x58];
  TESForm *pObjectReference;
  char referencePlacement[0x18];
  ExtraDataList *extraList;
  ObjectRefHandle GetHandle() throw();
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess {
public:
  ObjectRefHandle AIProcess_GetCurrentFurniture() const throw();
};
class Actor : public TESObjectREFR {
public:
  char magicAndActorState[0x134 - sizeof(TESObjectREFR)];
  unsigned actorStateFlags;
  char eventSources[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  ObjectRefHandle GetOccupiedFurniture() const {
    return pCurrentProcess ? ObjectRefHandle(pCurrentProcess->AIProcess_GetCurrentFurniture())
                           : ObjectRefHandle(BSUntypedPointerHandle_hNull);
  }
};
class PlayerCamera;
class BSInputEnableManager;
class BSInputEnableLayer {
public:
  unsigned uiLayer;
};
extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();

extern BGSKeyword *DAT_1458e34f0;
extern PlayerCamera *DAT_1458ceb28;
extern BSInputEnableManager *DAT_1458d0780;
extern void PlayerCamera_StopFurnitureMode(PlayerCamera *, bool) throw();
extern void ExtraDataList_GetInputEnableLayer(const ExtraDataList *, BSInputEnableLayer *&) throw();
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager *, unsigned, unsigned, bool,
                          int) throw();
extern bool TESFurniture_IsFirstOnly(const TESObjectREFR &) throw();
extern bool TESFurniture_IsThirdOnly(const TESObjectREFR &) throw();
extern bool TESFurniture_CanUseForCombat(const TESObjectREFR &) throw();
extern void TESObjectREFR_DisableInputForPlayer(TESObjectREFR *, const char *, unsigned) throw();
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *) throw();
struct InputLayerPtr {
  BSInputEnableLayer *ptr;
  InputLayerPtr() : ptr(0) {}
  ~InputLayerPtr() throw() {
    BSInputEnableLayer *layer = ptr;
    if (layer && !BSInputEnableLayer_DecRef(layer))
      MemoryManager::Instance().Deallocate(layer, false);
  }
};
class SitWaitMenu {
public:
  static void OnEnterFurniture(ObjectRefHandle) throw();
};
template <class T, class U> class IHandlerFunctor {
public:
  virtual ~IHandlerFunctor();
  virtual bool executeHandler(T &arActor, const U &) = 0;
  long refCount;
};
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
  virtual bool executeHandler(Actor &arActor, const BSFixedString &);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class PlayerChairEnterHandler : public ChairEnterHandler {
protected:
  virtual bool executeHandler(Actor &, const BSFixedString &) throw();
};

// src: PC_PDB_2019 0x140f6bbc0
bool PlayerChairEnterHandler::executeHandler(
    Actor &arActor, const BSFixedString &arPayload) throw() {
  if ((arActor.actorStateFlags & 0xc0000) == 0x40000) {
    ObjectRefHandle curFur = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurptr;
    RefManager::GetSmartPointer(curFur, spfurptr);
    bool hasKeyword = false;
    if (spfurptr) {
      BGSKeyword *keyword = PowerArmor_GetFurnitureKeyword();
      hasKeyword = spfurptr->HasKeyword(keyword, 0);
    }
    if (!hasKeyword)
      PlayerCamera_StopFurnitureMode(DAT_1458ceb28, true);
    const ObjectRefHandle occupied = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurniture;
    RefManager::GetSmartPointer(occupied, spfurniture);
    if (spfurniture && spfurniture->pObjectReference &&
        spfurniture->pObjectReference->cFormType != 0x37) {
      SitWaitMenu::OnEnterFurniture(spfurniture->GetHandle());
      InputLayerPtr penableLayer;
      ExtraDataList_GetInputEnableLayer(spfurniture->extraList, penableLayer.ptr);
      if (penableLayer.ptr) {
        BGSKeyword *keyword = DAT_1458e34f0;
        unsigned flags = 0x945;
        if ((!TESFurniture_IsFirstOnly(*spfurptr) && !TESFurniture_IsThirdOnly(*spfurptr)) ||
            (keyword && spfurniture->HasKeyword(keyword, 0)))
          flags |= 0x20;
        BSInputEnableManager_EnableUserEvent(DAT_1458d0780, penableLayer.ptr->uiLayer, flags, true, 1);
      }
      if (!TESFurniture_CanUseForCombat(*spfurniture))
        TESObjectREFR_DisableInputForPlayer(spfurniture, "ChairEnterHandler", 0x40);
    }
  }
  return ChairEnterHandler::executeHandler(arActor, arPayload);
}
}   // namespace f4m_140f6bbc0
