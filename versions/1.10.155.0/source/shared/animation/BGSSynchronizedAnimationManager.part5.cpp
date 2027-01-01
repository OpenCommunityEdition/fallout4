#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>
#include "NiTransform.h"

// @f4 0x140811000
// BGSSynchronizedAnimationManager::EvaluateAction   bgssynchronizedanimationmanager.cpp:2046
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140811010 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A handle copy travels by address at each of the scene calls.
class ObjectRefHandle
    : public BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> {
public:
  ObjectRefHandle(unsigned bits) { iBits = bits; }
  ObjectRefHandle(const ObjectRefHandle &rhs) { iBits = rhs.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSAction;
class ActorState;
class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  NiPointer<TESObjectREFR> spRef;
  NiPointer<TESObjectREFR> spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() {}
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() {}
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};
extern unsigned BSUntypedPointerHandle_hNull;
// CreateHandle writes its return value through a hidden pointer.
extern ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR *);
static inline ObjectRefHandle GetHandle(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return ObjectRefHandle(BSUntypedPointerHandle_hNull);
  return BSPointerHandleManagerInterface_CreateHandle(ref);
}
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  explicit BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
struct CharacterData {
  char animationData[0x108];
  Handle hRefr;
  char animationState[0x142 - 0x10c];
  bool bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval;
  char flags[0x150 - 0x145];
};
struct CharacterArray
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator,
      BSTArrayBase {
  BSTArrayIterator<CharacterData> begin() const {
    CharacterData *first = !size ? 0 : static_cast<CharacterData *>(pBuffer);
    return BSTArrayIterator<CharacterData>(first);
  }
  BSTArrayIterator<CharacterData> end() const {
    CharacterData *last =
        !size ? 0 : static_cast<CharacterData *>(pBuffer) + size;
    return BSTArrayIterator<CharacterData>(last);
  }
};

class BGSSynchronizedAnimationInstance
    : public BSTEventSink<BSTransformDeltaEvent>,
      public BSIntrusiveRefCounted {
public:
  BGSSynchronizedAnimationInstance(unsigned);
  virtual ~BGSSynchronizedAnimationInstance();
  CharacterArray CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char sceneState[0xa0 - 0x48];
  void RevertActorForSyncAnim(Actor &);
  unsigned uiCurrentNumCharactersInScene;
  char sceneTiming[0xc0 - 0xa4];
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned ReleaseRef() {
    return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount));
  }
  bool AddCharactersToScene();
  void RemoveCharacter() {
    if (uiCurrentNumCharactersInScene)
      --uiCurrentNumCharactersInScene;
  }
};
typedef BGSSynchronizedAnimationInstance Scene;
// AddCharacter and SwitchPlayerPerspective take the scene first and a handle
// copy by address.
extern bool BGSSynchronizedAnimationInstance_AddCharacter(Scene *, ObjectRefHandle, const BSFixedString &);
extern void BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(Scene *, ObjectRefHandle);
struct ScenePtr {
  Scene *ptr;
  ScenePtr() : ptr(0) {}
  ScenePtr(const ScenePtr &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  void operator=(Scene *scene) {
    Scene *old = ptr;
    if (scene != old) {
      if (scene)
        scene->IncRef();
      ptr = scene;
      if (old && !old->ReleaseRef())
        delete old;
    }
  }
  ~ScenePtr() {
    if (ptr && !ptr->ReleaseRef())
      delete ptr;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationManager {
public:
  char managerBases[24];
  SceneArray<ScenePtr> CurrentSynchAnimA;
  BSReadWriteLock SynchAnimALock;
  long AtomicSyncLock;
  bool EvaluateAction(BGSActionData &, bool &);
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
// HasLineOfSight takes the manager first, followed by both reference pointers.
extern bool BGSSynchronizedAnimationManager_HasLineOfSight(BGSSynchronizedAnimationManager *,
                          const NiPointer<TESObjectREFR> &,
                          const NiPointer<TESObjectREFR> &);
struct WriteGuard {
  BSReadWriteLock *pLock;
  WriteGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForWrite(); }
  ~WriteGuard() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
// The manager is the receiver and the second argument holds the scene pointer.
// @f4-second-body 0x140810900
void BGSSynchronizedAnimationManager_CreateSynchronizedAnimationInstance(BGSSynchronizedAnimationManager *manager,
                   ScenePtr &arspAnimationInstance,
                   unsigned auiNumCharactersInScene) {
  WriteGuard guard(manager->SynchAnimALock);
  arspAnimationInstance =
      new (MemoryManager::Instance().Allocate(sizeof(Scene), 0, false))
          Scene(auiNumCharactersInScene);
  SceneArray<ScenePtr> &scenes = manager->CurrentSynchAnimA;
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&scenes);
  unsigned index =
      scenes.AddUninitialized(allocator, scenes.capacity, sizeof(ScenePtr));
  if (index != ~0u)
    new (static_cast<ScenePtr *>(scenes.data) + index)
        ScenePtr(arspAnimationInstance);
}
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
// The scene is the receiver and the copied handle is passed by address.
// @f4-second-body 0x14080ce90
bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(Scene *scene, ObjectRefHandle ahRefr,
                   bool abRemoveFromScene) {
  bool found = false;
  Actor *actor = 0;
  {
    ReadGuard guard(scene->CharacterALock);
    for (CharacterData &character : scene->CurSceneCharactersA) {
      found = character.bAddedToScene && character.hRefr == ahRefr;
      if (found) {

        if (abRemoveFromScene) {
          RefPointer sprefr;
          BSPointerHandleManagerInterface_GetSmartPointer(character.hRefr, sprefr);
          if (sprefr && sprefr->cFormType == 0x41)
            actor = static_cast<Actor *>(sprefr.m_pObject);
          character.bRemovedEarly = true;
          character.bFlaggedForEarlyRemoval = true;
        }
        break;
      }
    }
  }
  if (actor) {
    WriteGuard guard(scene->CharacterALock);
    scene->RevertActorForSyncAnim(*actor);
  }
  return found;
}
static inline bool IsSynchronized(const Actor *actor) {
  return actor->bInSyncAnim != 0;
}
// src: PC_PDB_2019 0x140811010
bool BGSSynchronizedAnimationManager::EvaluateAction(BGSActionData &arData,
                                                     bool &arStartedSyncSync) {
  bool result = true;
  const NiPointer<TESObjectREFR> &sourceRef = arData.spRef;
  ObjectRefHandle href(GetHandle(sourceRef).iBits);
  ObjectRefHandle htargetRef(GetHandle(arData.spTargetRef).iBits);
  arStartedSyncSync = false;
  const BSFixedString &targetEvent = arData.TargetAnimEvent;
  if (targetEvent.QLength()) {
    Actor *actor = sourceRef->cFormType == 0x41
                       ? static_cast<Actor *>(sourceRef.m_pObject)
                       : 0;
    Actor *target = arData.spTargetRef->cFormType == 0x41
                        ? static_cast<Actor *>(arData.spTargetRef.m_pObject)
                        : 0;
    if (_InterlockedIncrement(&AtomicSyncLock) == 1 && actor && target &&
        !IsSynchronized(actor) && !IsSynchronized(target) &&
        BGSSynchronizedAnimationManager_HasLineOfSight(this, arData.spRef, arData.spTargetRef)) {
      actor->bInSyncAnim = true;
      target->bInSyncAnim = true;
      ScenePtr spsynchScene;
      BGSSynchronizedAnimationManager_CreateSynchronizedAnimationInstance(DAT_1459d7608, spsynchScene, 2);
      BGSSynchronizedAnimationInstance *instance = spsynchScene.ptr;

      bool addedSource = BGSSynchronizedAnimationInstance_AddCharacter(instance, href, arData.AnimEvent);
      bool addedTarget = BGSSynchronizedAnimationInstance_AddCharacter(instance, htargetRef, targetEvent);
      if (addedTarget && addedSource) {
        result = instance->AddCharactersToScene();
        if (result) {
          TESActionData targetAction(arData.ePriority, arData.spTargetRef,
                                     arData.pAction, sourceRef, 0.0f);
          targetAction.AnimEvent = targetEvent;
          targetAction.TargetAnimEvent = arData.AnimEvent;
          if (!targetAction.DoIt())
            BGSSynchronizedAnimationInstance_SwitchPlayerPerspective(instance, htargetRef);
        }
        arStartedSyncSync = true;
      } else
        result = false;
      if (!result) {
        if (addedSource)
          instance->RemoveCharacter();
        if (addedTarget)
          instance->RemoveCharacter();
        arStartedSyncSync = false;
        result = false;
        actor->bInSyncAnim = false;
        target->bInSyncAnim = false;
      }
    }
    _InterlockedDecrement(&AtomicSyncLock);
    if (!arStartedSyncSync) {
      bool found = false;
      for (ScenePtr &scene : CurrentSynchAnimA) {
        found = BGSSynchronizedAnimationInstance_ContainsCharacterRefr(scene.ptr, href, false) &&
                BGSSynchronizedAnimationInstance_ContainsCharacterRefr(scene.ptr, htargetRef, false);
        if (found)
          break;
      }
      result = found;
    }
  }
  return result;
}
}   // namespace f4m_140811010
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140812c90
// ReadSyncAnimDataForSubgraph   bgssynchronizedanimationmanager.cpp:339
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140812ca0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BGSSynchronizedAnimationManager;
struct BSTObjectArenaScrapAllocBase;

extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern const char DAT_14374bc00[];
namespace BSStringUtilities {
  char *Rstrip(char *apString);
}
class ScrapHeap {
public:
  void *Allocate(size_t aSize, size_t aAlignment);
};
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase *);

struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor(SubgraphIdentifier *);
struct RawId {
  uint64_t identifier;
};
extern RawId *SubgraphIdentifier_ctor_2(RawId *, uint64_t);
struct SubgraphIdentifier {
  uint64_t identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor(this); }
};

class BSResourceNiBinaryStream {
public:
  unsigned GetLine(char *apDest, unsigned auiBufferSize, int aiDelim);
};

extern const NiTransform NiTransform_IDENTITY;

struct EventTransform : NiTransform {
  EventTransform() {
    // Q14: Copy the middle row by component and the translation before the final row.
    const NiTransform &src = NiTransform_IDENTITY;
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    m_Rotate.m_pEntry[1].v.x = src.m_Rotate.m_pEntry[1].v.x;
    m_Rotate.m_pEntry[1].v.y = src.m_Rotate.m_pEntry[1].v.y;
    m_Rotate.m_pEntry[1].v.z = src.m_Rotate.m_pEntry[1].v.z;
    m_Rotate.m_pEntry[1].v.w = src.m_Rotate.m_pEntry[1].v.w;
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
  }

  EventTransform(const EventTransform &src) {
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    m_fScale = 1.0f;
    // The fourth lane carries the scale.
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
  }
};

struct SceneEventData {
  EventTransform transform;
  unsigned crc;
  BSFixedString name;
  SceneEventData() : crc(0) {}
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
  BSTTuple(const K &k, const V &v) : first(k), second(v) {}
  BSTTuple(BSTTuple &&o) : first(static_cast<K &&>(o.first)), second(o.second) {}
};
typedef BSTTuple<BSFixedString, SceneEventData> EventTuple;

struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *scrapHeap;
  BSTObjectArenaScrapAllocBase() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct HeapArena;
class ScrapArena;
extern void BSTObjectArena_dtor(ScrapArena *);
// Reserve takes only the heap arena and returns a slot for one event.
extern void *BSTObjectArena_Reserve(HeapArena *);

struct HeapArena {
  struct Page;
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;
  HeapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  void push_back(EventTuple &&v) {
    EventTuple *p = static_cast<EventTuple *>(BSTObjectArena_Reserve(this));
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class ScrapArena : private BSTObjectArenaScrapAllocBase {
  struct Page {
    char buffer[sizeof(EventTuple) * 32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *free;
  char *end;
  char *begin;
  unsigned size;

public:
  ScrapArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
  ~ScrapArena() { BSTObjectArena_dtor(this); }
  void push_back(EventTuple &&v) {
    if (!tail || end == tail->buffer + sizeof(tail->buffer)) {
      Page *page;
      if (free) {
        page = free;
        free = free->next;
      } else {
        page = static_cast<Page *>(scrapHeap->Allocate(sizeof(Page), 0x10));
      }
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        page = 0;
        tail = 0;
      }
      // The event storage starts at the page address.
      end = reinterpret_cast<char *>(page);
      if (!begin)
        begin = end;
    }
    ++size;
    EventTuple *p = reinterpret_cast<EventTuple *>(end);
    end += sizeof(EventTuple);
    if (p)
      new (p) EventTuple(static_cast<EventTuple &&>(v));
  }
};

class SyncData {
public:
  HeapArena eventToSceneData;
  char pad38[0xc];
  NiPoint3 offset;
  const char *sentinel;
  void *pad58;
  void *zero60;
  char pad68[8];
  SyncData() {
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    sentinel = DAT_14374bc00;
    zero60 = 0;
  }
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};

// The third parameter receives the scrap arena by address.
extern unsigned BGSSynchronizedAnimationManager_AddSyncAnimData(BGSSynchronizedAnimationManager *, const SubgraphIdentifier &, const ScrapArena &, unsigned);

struct NiQuaternion {
  float w, x, y, z;
};

static inline NiQuaternion ParseQuaternion(char *buf) {
  NiQuaternion quat;
  quat.w = (float)atof(buf);
  char *q = strchr(buf + 1, ' ');
  quat.x = (float)atof(q);
  q = strchr(q + 1, ' ');
  quat.y = (float)atof(q);
  quat.z = (float)atof(strrchr(q, ' '));
  return quat;
}

// src: PC_PDB_2019 0x140812ca0
SyncData *ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream &arSyncAnimDataFile, unsigned auiVersion, bool abAdd) {
  SyncData *readData = abAdd ? 0 : new SyncData;
  SubgraphIdentifier subgraphID;
  char buf[0x400];
  if (auiVersion == 2) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    RawId tmp;
    subgraphID.identifier = SubgraphIdentifier_ctor_2(&tmp, _strtoui64(buf, 0, 10))->identifier;
  }
  arSyncAnimDataFile.GetLine(buf, 0x400, 10);
  unsigned count = atoi(buf);
  ScrapArena eventToSceneDataArena;

  for (unsigned i = 0; i < count; ++i) {
    SceneEventData eventData;
    char eventName[0x400];
    char eventName2[0x400];
    arSyncAnimDataFile.GetLine(eventName, 0x400, 10);
    BSStringUtilities::Rstrip(eventName);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    eventData.crc = (unsigned)_strtoui64(buf, 0, 10);
    if (auiVersion <= 3)
      arSyncAnimDataFile.GetLine(eventName2, 0x400, 10);
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    NiPoint3 &t = eventData.transform.m_Translate;
    t.x = (float)atof(buf);
    char *p = strchr(buf + 1, ' ');
    t.y = (float)atof(p);
    t.z = (float)atof(strrchr(p, ' '));
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    // Q14: Keep the parsed quaternion separate from the doubled components.
    NiQuaternion quat = ParseQuaternion(buf);
    float tx = quat.x * 2.0f;
    float ty = quat.y * 2.0f;
    float tz = quat.z * 2.0f;
    float wx = quat.w * tx;
    float wy = quat.w * ty;
    float wz = quat.w * tz;
    float xx = quat.x * tx;
    float xy = quat.x * ty;
    float xz = quat.x * tz;
    float yy = quat.y * ty;
    float yz = quat.y * tz;
    float zz = quat.z * tz;

    NiPoint4 *m = eventData.transform.m_Rotate.m_pEntry;
    m[0].v.x = 1.0f - (zz + yy);
    m[0].v.y = xy + wz;
    m[0].v.z = xz - wy;
    m[0].v.w = 0.0f;
    m[1].v.x = xy - wz;
    m[1].v.y = 1.0f - (zz + xx);
    m[1].v.z = yz + wx;
    m[1].v.w = 0.0f;
    m[2].v.x = xz + wy;
    m[2].v.y = yz - wx;
    m[2].v.z = 1.0f - (yy + xx);
    m[2].v.w = 0.0f;
    if (auiVersion <= 3) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    }

    BSFixedString eventNameFS(eventName);
    EventTuple tuple(eventNameFS, eventData);
    if (readData)
      readData->eventToSceneData.push_back(static_cast<EventTuple &&>(tuple));
    else
      eventToSceneDataArena.push_back(static_cast<EventTuple &&>(tuple));
  }
  if (auiVersion == 2) {
    if (abAdd)
      BGSSynchronizedAnimationManager_AddSyncAnimData(DAT_1459d7608, subgraphID, eventToSceneDataArena, 0);
  } else if (auiVersion >= 3) {
    arSyncAnimDataFile.GetLine(buf, 0x400, 10);
    BSStringUtilities::Rstrip(buf);
    int n = atoi(buf);
    unsigned crc = 0;
    for (int i = 0; i < n; ++i) {
      arSyncAnimDataFile.GetLine(buf, 0x400, 10);
      BSStringUtilities::Rstrip(buf);
      RawId tmp;
      subgraphID.identifier = SubgraphIdentifier_ctor_2(&tmp, _strtoui64(buf, 0, 10))->identifier;
      crc = BGSSynchronizedAnimationManager_AddSyncAnimData(DAT_1459d7608, subgraphID, eventToSceneDataArena, crc);
    }
  }
  return readData;
}
}   // namespace f4m_140812ca0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
