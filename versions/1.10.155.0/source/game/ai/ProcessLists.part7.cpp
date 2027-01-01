#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140f09ac0
// ProcessLists::MoveActorsToJailMarker   processlists.cpp:4265
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f09ad0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
    m_pObject = rhs.m_pObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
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
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }

  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
class Actor;
class DoorTeleportData;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const;
  float GetDistanceSqFromPoint(const NiPoint3 &) const;
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
  } PackData;
  void SetWaiting(bool);
};
class AIProcess;
extern TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *);
enum PROCESS_TYPE {
  ProcessHigh,
  ProcessMiddleHigh,
  ProcessMiddleLow,
  ProcessLow
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorState[0x2d0];
  AIProcess *pCurrentProcess;
  void WaitforPlayerAtJailMarker(TESObjectREFR *, bool);
  PROCESS_TYPE GetCurrentProcessType() const;
  bool IsWaiting();
};
class PlayerCharacter : public Actor {
public:
  bool IsActorFollowingPlayer(Actor *);
};
extern PlayerCharacter *pPlayer_f;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle() : handle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs)
      : handle(rhs.handle) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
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
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int handle = aHandle.handle;
  if (handle) {
    const unsigned int iIndex = handle & 0x1fffff;
    const unsigned int iAge = handle & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {

      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

class DoorTeleportData {
public:
  void *pTransitionCell;
  BSPointerHandle<TESObjectREFR> hLinkedDoor;
  const NiPoint3 &GetTeleportPosition();
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *p) : pCurrent(p) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const {
    return pCurrent != arOther.pCurrent;
  }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *items() const { return static_cast<T *>(this->data); }
  BSTArrayIterator<T> begin() const {
    return BSTArrayIterator<T>(!size ? 0 : items());
  }
  BSTArrayIterator<T> end() const {
    return BSTArrayIterator<T>(!size ? 0 : items() + size);
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
  explicit BSScrapArray(unsigned reserve) {
    InitialReserve(Functor(this), reserve, sizeof(T));
  }
  ~BSScrapArray() {
    T *p = items();
    if (p) {
      if (size) {
        size_t left = size;
        do {
          p->~T();
          ++p;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  void Add(const T &value) {
    unsigned index;
    {
      Functor f(this);
      index = AddUninitialized(f, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (items() + index) T(value);
  }
  unsigned Find(const T &value) const {
    unsigned result = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && result == ~0u; ++i)
      if (items()[i] == value)
        result = static_cast<unsigned>(i);
    return result;
  }
};
class ProcessLists {
public:
  typedef BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HandleArray;
  char processState[0x40];
  HandleArray HighActorHandleArray, LowActorHandleArray,
      MiddleHighActorHandleArray, MiddleLowActorHandleArray;
  HandleArray *AllProcessArrays[4];
  void MoveActorsToJailMarker(TESObjectREFR *apDoor,
                              TESObjectREFR *apMarkercheck, bool abSetWaiting);
};
// src: PC_PDB_2019 0x140f09ad0
void ProcessLists::MoveActorsToJailMarker(TESObjectREFR *apDoor,
                                          TESObjectREFR *apMarkercheck,
                                          bool abSetWaiting) {
  typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
  BSScrapArray<NiPointer<Actor>> actorsmoved(HighActorHandleArray.size);
  for (unsigned process = 0; process < 4; ++process) {
    HandleArray *list = AllProcessArrays[process];
    if (!list)
      continue;
    NiPointer<Actor> spfirst;
    ActorHandles::GetSmartPointer(
        static_cast<const BSPointerHandle<Actor> &>(list->items()[0]), spfirst);
    for (BSPointerHandle<Actor> hactor : *list) {
      NiPointer<Actor> spactor;
      ActorHandles::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor;
      if (!actor)
        continue;
      if (actorsmoved.Find(spactor) == ~0u &&
          pPlayer_f->IsActorFollowingPlayer(actor) && apDoor) {
        actor->WaitforPlayerAtJailMarker(apDoor, abSetWaiting);
        Actor *first = spfirst;
        if (!first ||
            actor->GetCurrentProcessType() != first->GetCurrentProcessType())
          --process;
        actorsmoved.Add(spactor);
      } else if (actor->IsWaiting()) {
        TESPackage *package = AIProcess_GetPackageThatIsRunning(actor->pCurrentProcess);
        if (((package->PackData.iPackFlags >> 16) & 1) && apMarkercheck) {
          const BSPointerHandle<TESObjectREFR> handle =
              apMarkercheck->GetTeleport()->hLinkedDoor;
          NiPointer<TESObjectREFR> spinsideprison;
          BSPointerHandleManagerInterface<
              TESObjectREFR, HandleManager>::GetSmartPointer(handle,
                                                             spinsideprison);
          TESObjectREFR *inside = spinsideprison;
          if (inside) {
            DoorTeleportData *teleport = inside->GetTeleport();
            if (teleport && !(actor->GetDistanceSqFromPoint(
                                  teleport->GetTeleportPosition()) >= 40000.0f))
              package->SetWaiting(false);
          }
        }
      }
    }
  }
}
}   // namespace f4m_140f09ad0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f0c570
// ProcessLists::RunActorPrePhysicsUpdates   processlists.cpp:1819
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f0c580 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  float SqrLength() const {
    __m128 squares = _mm_load_ps(&x);
    squares = _mm_mul_ps(squares, squares);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(squares);
  }
};

template <class T1, class T2> struct BSTTuple {
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &arOther) : first(arOther.first), second(arOther.second) {}
  T1 first;
  T2 second;
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(uint32_t auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    if (this->QBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() const {
    T *pFirst;
    if (!size)
      pFirst = 0;
    else
      pFirst = static_cast<T *>(data);
    return iterator(pFirst);
  }
  iterator end() const {
    T *pLast;
    if (!size)
      pLast = 0;
    else
      pLast = static_cast<T *>(data) + size;
    return iterator(pLast);
  }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
    return uiIndex;
  }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(uint32_t auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

struct BSHandleRefObject;
struct BSHandleRefObjectVirtuals {
  void *pDestructor;
  void (*DeleteThis)(BSHandleRefObject *);
};
struct BSHandleRefObject {
  BSHandleRefObjectVirtuals *pHandleVirtuals;
  void DeleteThis() { pHandleVirtuals->DeleteThis(this); }
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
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

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}
  ~BSTSmartPointer() {
    T *pObject = pPointer;
    if (pObject) {
      if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
        delete pObject;
    }
  }
  T *operator->() const { return pPointer; }
  T *pPointer;
};

class Actor;
class AIProcess;
class NiAVObject;
class TESObjectCELL;
class bhkNPCollisionObject;
class hclBSWorld;
class PlayerCamera;
namespace BSJobs {
class JobList;
}

class bhkRagdollPenetrationUtil {
public:
  virtual ~bhkRagdollPenetrationUtil();
  bool Initialize(NiAVObject *apRoot, int aiGroup);
  void Update();
  long uiRefCount;
  char utilData[0x48 - 0xc];
  bool bNeedsInit;
};

class CFilter {
public:
  CFilter() {}
  CFilter(const CFilter &arOther) : uiFilter(arOther.uiFilter) {}
  unsigned GetSystemGroup() const { return uiFilter >> 16; }
  unsigned uiFilter;
};

class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *apWorld);
};

class bhkWorld {
public:
  char worldData[0x148];
  hclBSWorld *pClothWorld;
};


class AIProcess {
public:
  bhkNPCollisionObject *GetPoseBound() const;
  const BSTArray<BSClothExtraData *> *GetClothExtraDataCache(const Actor &arActor) const;
};

struct ActorVirtuals {
  void *slots0[139];
  NiAVObject *(*Get3D1)(const Actor *, bool);
  NiAVObject *(*Get3D)(const Actor *);
};
struct ActorStateVirtuals {
  void *slots0[36];
  unsigned (*GetKnockState)(const void *);
};
class ActorState {
public:
  ActorStateVirtuals *pVirtuals;
  unsigned GetKnockState() const { return pVirtuals->GetKnockState(this); }
};

class TESForm {
public:
  ActorVirtuals *pVirtuals;
  char formData[8];
  unsigned iFormFlags;
  char formData2[0xc];
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char refData[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char angle[0x10];
  NiPoint3 location;
  char refData2[0x10a - 0xdc];
  unsigned char eModelState;
  char refData3[0x128 - 0x10b];
  ActorState actorState;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;

  bool TestFormFlag(unsigned auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
  bool IsDeleted() const { return TestFormFlag(21); }
  AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
  NiAVObject *Get3D(bool abFirstPerson) const { return pVirtuals->Get3D1(this, abFirstPerson); }
  NiAVObject *Get3D() const { return pVirtuals->Get3D(this); }
  CFilter GetCollisionFilter() const;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
      const unsigned iIndex = iBits & 0x1fffff;
      const unsigned iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
        aHandle.iBits = 0;
        spSmartPointerOut = 0;
      }
    } else {
      spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern bool Actor_GetRagdollPenetrationUtil(const Actor *self, BSTSmartPointer<bhkRagdollPenetrationUtil> &arRagdollPen);
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos);
extern void ProcessListJobs_AddRagdollVelocityUpdateJob(BSJobs::JobList &arJobList, NiAVObject *apObj);
extern unsigned int JobListManager_QNumJobListManagerThreads();
extern void UpdatePoseBounds(const BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > &arActorAndPoseBoundA);

struct ActorScoreFunctor {};
extern unsigned ArrayPartitionRecursive(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                              const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);
extern void ArrayQuickSortRecursive_f(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &arArray,
                          const ActorScoreFunctor &arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class F, class A>
inline void ArrayQuickSortRecursive(BSTArray<T, A> &arArray, const F &arFunctor, unsigned auiLow, unsigned auiHigh) {
  if (auiLow < auiHigh) {
    unsigned uiPivot = ArrayPartitionRecursive(arArray, arFunctor, auiLow, auiHigh);
    if (uiPivot > 0)
      ArrayQuickSortRecursive_f(arArray, arFunctor, auiLow, uiPivot - 1);
    if (uiPivot < arArray.size - 1)
      ArrayQuickSortRecursive_f(arArray, arFunctor, uiPivot + 1, auiHigh);
  }
}
template <class T, class F, class A> inline void ArrayQuickSort(BSTArray<T, A> &arArray, const F &arFunctor) {
  if (arArray.size > 1)
    ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread;
  volatile unsigned uiLock;
};
struct BSAutoReadLock {
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct RefHandleTable;
struct ClothRefVisitor {
  const NiPoint3 *pCameraPos;
  BSScrapArray<BSTTuple<Actor *, float> > *pActorAndDistSqrA;
};
struct ClothRefVisitorCall {
  const ClothRefVisitor *pFunctor;
};
extern void BSTScatterTableBase_ForEachImpl(const RefHandleTable *self, const ClothRefVisitorCall &arFunctor);
struct RefHandleTable {
  void ForEach(const ClothRefVisitor &arFunctor) const {
    ClothRefVisitorCall call = {&arFunctor};
    BSTScatterTableBase_ForEachImpl(this, call);
  }
};
struct LockedRefHandleMap {
  BSReadWriteLock lock;
  void *pSentinel;
  RefHandleTable table;
  void ForEach(const ClothRefVisitor &arFunctor) {
    BSAutoReadLock locker(lock);
    table.ForEach(arFunctor);
  }
};
struct ClothRefOwner {
  char ownerData[0xe0];
  LockedRefHandleMap clothRefs;
};

class PlayerCharacter : public Actor {};

extern PlayerCamera *DAT_1458ceb28;
extern Actor *TESObjectREFR_pPlayerRefr;
struct PlayerCharacterPtr {
  PlayerCharacter *pPlayer;
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter &operator*() const { return *pPlayer; }
  operator PlayerCharacter *() const { return pPlayer; }
};
extern PlayerCharacterPtr pPlayer_f;


extern ClothRefOwner *pLoadedReferenceCollection;

class ProcessLists {
public:
  char listData[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
  void UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer, float aInvThreadCount,
                      unsigned int &arClothInstanceCount, float &arCurrentClothTiming);
  void RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList);
};

// src: PC_PDB_2019 0x140f0c580
void ProcessLists::RunActorPrePhysicsUpdates(BSJobs::JobList &arJobList) {
  MemoryContextScope context(0x73);
  BSScrapArray<BSTTuple<Actor *, bhkNPCollisionObject *> > actorAndPoseBoundA(HighActorHandleArray.size);
  BSScrapArray<BSTTuple<Actor *, float> > actorAndDistSqrA(HighActorHandleArray.size);
  NiPoint3 cameraPos;
  PlayerCamera_GetCameraPosition(DAT_1458ceb28, cameraPos, true);
  for (ActorHandle &hactor : HighActorHandleArray) {
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ActorHandle(hactor), spactor);
    BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
    if (spactor && !spactor->IsDeleted() && spactor->eModelState == 2) {
      if (Actor_GetRagdollPenetrationUtil(spactor, spragdollPenUtil)) {
        if (spragdollPenUtil->bNeedsInit)
        {
          int igroup = spactor->GetCollisionFilter().GetSystemGroup();
          bhkRagdollPenetrationUtil *putil = spragdollPenUtil.pPointer;
          putil->Initialize(spactor->Get3D(), igroup);
        }

        spragdollPenUtil->Update();
      }
      AIProcess *pprocess = spactor->pCurrentProcess;
      if (pprocess) {
        if (pprocess->GetPoseBound())
          actorAndPoseBoundA.Add(BSTTuple<Actor *, bhkNPCollisionObject *>(spactor.m_pObject, pprocess->GetPoseBound()));
        if (spactor != TESObjectREFR_pPlayerRefr) {
          const BSTArray<BSClothExtraData *> *pclothCache = pprocess->GetClothExtraDataCache(*spactor);
          if (pclothCache && pclothCache->size > 0) {
            NiPoint3A offset;
            offset.x = cameraPos.x - spactor->location.x;
            offset.y = cameraPos.y - spactor->location.y;
            offset.z = cameraPos.z - spactor->location.z;
            actorAndDistSqrA.Add(BSTTuple<Actor *, float>(spactor.m_pObject, offset.SqrLength()));
          }
        }
      }
      if (spactor->actorState.GetKnockState())
        ProcessListJobs_AddRagdollVelocityUpdateJob(arJobList, spactor->Get3D(false));
    }
  }
  if (pPlayer_f->actorState.GetKnockState())
    ProcessListJobs_AddRagdollVelocityUpdateJob(arJobList, pPlayer_f->Get3D(false));
  ClothRefVisitor visitor = {&cameraPos, &actorAndDistSqrA};
  pLoadedReferenceCollection->clothRefs.ForEach(visitor);
  ArrayQuickSort(actorAndDistSqrA, ActorScoreFunctor());
  unsigned int uiclothActorCount = 0;
  float currentClothTiming = 0.0f;
  float invThreadCount = 1.0f / static_cast<float>(JobListManager_QNumJobListManagerThreads());
  for (BSTTuple<Actor *, float> &actorAndDistSqr : actorAndDistSqrA)
    UpdateClothLOD(*actorAndDistSqr.first, actorAndDistSqr.second, invThreadCount, uiclothActorCount,
                   currentClothTiming);
  AIProcess *pplayerProcess = pPlayer_f->GetCurrentProcess();
  if (pplayerProcess) {
    hclBSWorld *pclothWorld = 0;
    TESObjectCELL *pcell = pPlayer_f->pParentCell;
    if (pcell) {
      bhkWorld *pworld = TESObjectCELL_GetbhkWorld(pcell);
      if (pworld)
        pclothWorld = pworld->pClothWorld;
    }
    const BSTArray<BSClothExtraData *> *pclothCache = pplayerProcess->GetClothExtraDataCache(*pPlayer_f);
    if (pclothCache) {
      for (BSClothExtraData *pcloth : *pclothCache)
        pcloth->SetWorld(pclothWorld);
    }
  }
  if (!pPlayer_f->IsDeleted() && pPlayer_f->GetCurrentProcess() && pPlayer_f->GetCurrentProcess()->GetPoseBound())
    actorAndPoseBoundA.Add(
        BSTTuple<Actor *, bhkNPCollisionObject *>(pPlayer_f, pPlayer_f->GetCurrentProcess()->GetPoseBound()));
  UpdatePoseBounds(actorAndPoseBoundA);
}
}   // namespace f4m_140f0c580
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
