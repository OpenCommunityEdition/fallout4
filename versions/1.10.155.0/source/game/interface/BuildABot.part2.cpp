#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x1409ecef0
// BuildABot::QueuePreviewMod   buildabot.cpp:2130
namespace f4m_1409ecf00 {
class BSExtraData;
class BaseExtraList;
class TBO_InstanceData;
class ActorValueInfo;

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

class BSAutoReadLock;
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const;
  char data[0x18];
};

class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

class BGSObjectInstanceExtra {
public:
  static BGSObjectInstanceExtra *MakeCopy(const BSExtraData &arCopy);
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&refCount)); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((newRefCount & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arActorValue) const;
};

class BSTEventSinkPad {
public:
  virtual ~BSTEventSinkPad();
  char pad[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkPad, public ActorValueOwner {
public:
  char pad60[0x100 - 0x60];
  ExtraDataList *extraList;
};

class Actor : public TESObjectREFR {};

class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pCarryWeight;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

extern float Actor_GetMaxCarryWeight(Actor *self);

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iHandle(other.iHandle) {}
  unsigned iHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iHandle) {
      unsigned index = aHandle.iHandle & 0x1fffff;
      unsigned age = aHandle.iHandle & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (spSmartPointerOut.pObject->refCount >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

template <class I> class BSPointerHandleSmartPointer;
template <class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> ahHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, *this);
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *p) {
    T *old = pObject;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pObject = p;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
  T *pObject;
};

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct ModTreeNode {
  char pad00[0x20];
  const BGSMod::Attachment::Mod **pMods;
  unsigned capacity;
  char pad2c[4];
  unsigned size;
  char pad34[0x48 - 0x34];
  unsigned uiSelected;
};

extern BSPointerHandle<TESObjectREFR> BuildABot_hBuildRobot;
extern BGSObjectInstanceExtra *BuildABot_pOriginalObjectInstanceExtra;
extern const BGSMod::Attachment::Mod *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;
extern bool BuildABot_PreviousModSet;
extern BSTSmartPointer<TBO_InstanceData> BuildABot_spOriginalInstanceData;
extern float BuildABot_OriginalHealth;
extern float BuildABot_OriginalCarryWeight;
extern ModTreeNode *BuildABot_pCurrentModNode;
extern const BGSMod::Attachment::Mod *BuildABot_pPreviousMod;

namespace BuildABot {
void QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod);
}

// src: PC_PDB_2019 0x1409ecf00
void BuildABot::QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod) {
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(
      BuildABot_hBuildRobot);
  BuildABot_pQueuedPreviewMod = apNewMod;
  BuildABot_QueuedPreviewMod = true;
  if (!BuildABot_pOriginalObjectInstanceExtra) {
    BuildABot_pOriginalObjectInstanceExtra = BGSObjectInstanceExtra::MakeCopy(*sprobot->extraList->GetByType(0x35));
    Actor *pactor = sprobot->cFormType == 0x41 ? static_cast<Actor *>(sprobot.pObject) : 0;
    BuildABot_spOriginalInstanceData = pactor->extraList->GetInstanceData();
    ActorValue &ractorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    BuildABot_OriginalHealth = pactor->GetActorValue(*ractorValues.pCarryWeight);
    BuildABot_OriginalCarryWeight = Actor_GetMaxCarryWeight(pactor);
  }
  if (apNewMod && !BuildABot_PreviousModSet) {
    if (apPrevMod) {
      BuildABot_pPreviousMod = apPrevMod;
    } else {
      ModTreeNode *pnode = BuildABot_pCurrentModNode;
      unsigned uiIndex = pnode->uiSelected;
      BuildABot_pPreviousMod = uiIndex < pnode->size ? pnode->pMods[uiIndex] : 0;
    }
    BuildABot_PreviousModSet = true;
  }
}
}   // namespace f4m_1409ecf00
