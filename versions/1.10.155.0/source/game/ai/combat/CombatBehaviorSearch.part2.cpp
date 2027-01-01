#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1411960c0
// CombatBehaviorContextSearch::FindSearchLocation   combatbehaviorsearch.cpp:163
namespace f4m_1411960d0 {
class HandleManager;
class CombatSearchLocation;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    void* sourceFiles;                  // 08  container of the files that define or change the form
    uint32_t formFlags;                 // 10
    uint32_t formID;                    // 14
    uint16_t inGameFormFlags;           // 18
    uint8_t formType;                   // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x14102d2e0
    bool FindSearchLocation(Actor* apActor, uint32_t auiPriority, CombatSearchLocation& arSearchLocation,
        float afMinTime, float afMaxTime) const;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatGroup* pCombatGroup;          // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;
extern float DAT_143723b58;
extern float DAT_143723b40;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    // src: reasoned name (starts the timer now for the given time)
    void Start(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    float fStartTime;                   // 00
    float fTargetTime;                  // 04
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float fTimeStamp;                   // 00
};

// src: PC_PDB_2019 (CombatBehaviorContextSearch; 0x30 bytes)
class CombatBehaviorContextSearch
{
public:
    bool FindSearchLocation(CombatSearchLocation& arSearchLocation);

    uint64_t spCoverLocation;           // 00
    uint64_t unk8;                      // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    AITimer CheckInterruptTimer;        // 20
    AITimeStamp fCurrentSearchStartTimeStamp;   // 28
    uint32_t uiCurrentSearchPriority;   // 2c
};

// src: PC_PDB_2019 0x1411960d0
bool CombatBehaviorContextSearch::FindSearchLocation(CombatSearchLocation& arSearchLocation)
{
    bool bFound = false;
    if (AITimer_fTimer - CheckInterruptTimer.fStartTime >= CheckInterruptTimer.fTargetTime) {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup;
        float fMinTime;
        if (CheckInterruptTimer.fStartTime - DAT_143723b58 > fCurrentSearchStartTimeStamp.fTimeStamp)
            fMinTime = CheckInterruptTimer.fStartTime - DAT_143723b58;
        else
            fMinTime = fCurrentSearchStartTimeStamp.fTimeStamp;
        bFound = pGroup->FindSearchLocation(spattacker.GetPointer(), uiCurrentSearchPriority, arSearchLocation,
            fMinTime, AITimer_fTimer - DAT_143723b58);
        float fUpdateTime = DAT_143723b40;
        CheckInterruptTimer.fStartTime = AITimer_fTimer;
        CheckInterruptTimer.fTargetTime = fUpdateTime;
    }
    return bFound;
}
}   // namespace f4m_1411960d0

// @f4 0x141196390
// CombatBehaviorSearch::Enter   combatbehaviorsearch.cpp:379
namespace f4m_1411963a0 {
class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const NiPoint3 NiPoint3_ZERO;
class BGSWorldLocation {
public:
  BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
  NiPoint3 Point;
  TESForm *pSpace;
  float GetDistanceSquared(const BGSWorldLocation &) const;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  TESForm *GetSpace() const;
};
class TESRace {
public:
  char raceState[0x1a0];
  unsigned iFlags;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418 - sizeof(TESObjectREFR)];
  TESRace *pRace;
  ActorHandle GetActorHandle();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  explicit ActorRef(ActorHandle h) {
    ActorHandleManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorHandleManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else
      actor = source.direct;
  }
};
extern const float DAT_142d77678;
class CombatSearchLocation {
public:
  BGSWorldLocation WorldLoc;
  ActorHandle hActor;
  unsigned eType;
  float fTimeStamp, fRadius;
  unsigned Flags;
  CombatSearchLocation() : fTimeStamp(-FLT_MAX), Flags(0) {}
};
struct CombatMember {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  unsigned Flags;
  void *spCluster;
};
class BSPathingLOSGridMap {
public:
  char grid[0x80];
  long refs;
};
struct BSPathingLOSMap {
  char mapState[0x70];
  long refs;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  operator T *() const { return ptr; }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
};
struct CombatGroup {
  char groupState[0x20];
  CombatMember *members;
  unsigned memberCapacity, alignment, memberCount;
  char searchState[0xa0 - 0x34];
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spPathingLOSGridMap;
  char timers[0xbc - 0xa8];
  ActorHandle hSearchingMember;
  BGSWorldLocation SearchCenter;
  bool FindSearchLocation(Actor *, unsigned, CombatSearchLocation &, float,
                          float) const;
  void SetSearchingMember(Actor *);
};
struct CombatController {
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char inventoryState[0x68 - 0x48];
  ActorHandle hAttacker;
  char targetState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char executionState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
  void Restart();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
extern bool Actor_GetCurrentPathfindingGoal(Actor *, NiPoint3 &);
extern char DAT_142c496c8[], DAT_142c4a948[];
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  BSTArray(const BSTArray &other);
  void Append(const T &point) {
    unsigned index;
    {
      struct {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      } functor = {DAT_142c4a948, this};
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor),
                               capacity, sizeof(T));
      functor.vtable = DAT_142c496c8;
    }
    if (index != ~0u) {
      T *slot = static_cast<T *>(data) + index;
      if (slot) {
        slot->x = point.x;
        slot->y = point.y;
        slot->z = point.z;
      }
    }
  }
};
class CombatPathingGoalPolicySearch {
public:
  void *pSearch;
  ActorHandle hActor;
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spLOSGridMap;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
  NiPoint3 SearchLocation, GoalLocation;
  BSPathingLOSMap *spLOSMap;
  CombatPathingGoalPolicySearch(
      const ActorHandle &,
      const BSTSmartPointer<BSPathingLOSGridMap,
                            BSTSmartPointerIntrusiveRefCount> &,
      const NiPoint3 &);
  ~CombatPathingGoalPolicySearch();
  CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch &g)
      : pSearch(g.pSearch), hActor(g.hActor), spLOSGridMap(g.spLOSGridMap),
        IgnoreLocationArray(g.IgnoreLocationArray), spLOSMap(g.spLOSMap) {
    SearchLocation.x = g.SearchLocation.x;
    SearchLocation.y = g.SearchLocation.y;
    SearchLocation.z = g.SearchLocation.z;
    GoalLocation.x = g.GoalLocation.x;
    GoalLocation.y = g.GoalLocation.y;
    GoalLocation.z = g.GoalLocation.z;
    if (spLOSMap)
      _InterlockedIncrement(&spLOSMap->refs);
  }
};
class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refs;
};
template <class T> struct RequestPointer {
  T *ptr;
  RequestPointer(T *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refs);
  }
  ~RequestPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
};
class PathingLockData : public BSPathingLockData {
public:
  char state[0x48 - sizeof(BSPathingLockData)];
  PathingLockData(const unsigned *, bool);
};
class CombatSearchLockData : public PathingLockData {
public:
  CombatSearchLockData(ActorHandle handle)
      : PathingLockData(&handle.value, true) {}
};
struct BSPathingRequest {
  virtual ~BSPathingRequest();
  long refs;
};
extern void BSPathingRequest_SetActorLockData(BSPathingRequest *,
                          const RequestPointer<BSPathingLockData> &);
class CombatPath : public NiRefObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual BSPathingRequest *GetRequest();
};
struct CombatPathingSearchPolicyStandard {
  void *search;
  void *request;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard() : search(0), request(0) {
    bBackwardSearch = false;
    bLargeActor = false;
    bCanWalk = true;
    bCanSwim = false;
    bCanFloat = false;
  }
};
struct CombatPathRequestGeneric {
  RequestPointer<BSPathingRequest> spRequest;
  CombatPathingGoalPolicySearch GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  CombatPathRequestGeneric(const CombatPathingGoalPolicySearch &g,
                           const CombatPathingSearchPolicyStandard &s)
      : GoalData(g), SearchData(s) {}
};
struct CombatPathDestinationNone {
  CombatPathDestinationNone() {}
};
extern CombatPath *CombatPathUtilities_CreateCombatPath(Actor *, const CombatPathRequestGeneric &,
                                 const CombatPathDestinationNone &, __int64);
extern int CalculateSearchMovementSpeed_f();
extern float DAT_143723c00, DAT_143723bd0, AITimer_fTimer;
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  struct {
    float fStartTime, fTargetTime;
  } CheckTimer;
  void Enter();
};
// src: PC_PDB_2019 0x1411963a0
void CombatBehaviorSearch::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  CombatGroup *group = CurrentController()->pCombatGroup;
  BGSWorldLocation attackerWorldLoc = spattacker.actor->GetWorldLocation();
  if (!group->spPathingLOSGridMap || attackerWorldLoc.GetDistanceSquared(
                                         group->SearchCenter) > DAT_142d77678) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (group->hSearchingMember.value) {
    CombatBehaviorController_pCurrentThread->Restart();
    return;
  }
  CombatSearchLocation searchLocation;
  group->FindSearchLocation(spattacker.actor, 1, searchLocation, -FLT_MAX,
                            FLT_MAX);
  TESForm *space = searchLocation.WorldLoc.pSpace;
  const NiPoint3 &center = space == spattacker.actor->GetSpace()
                               ? searchLocation.WorldLoc.Point
                               : NiPoint3_ZERO;
  CombatPathingGoalPolicySearch goalPolicy(spattacker.actor->GetActorHandle(),
                                           group->spPathingLOSGridMap, center);
  for (unsigned i = 0; i < group->memberCount; ++i) {
    ActorRef spmember(group->members[i].hActor);
    NiPoint3 goalLocation;
    if (spmember.actor && Actor_GetCurrentPathfindingGoal(spmember.actor, goalLocation))
      goalPolicy.IgnoreLocationArray.Append(goalLocation);
  }
  unsigned __int64 flags = static_cast<__int64>(CalculateSearchMovementSpeed_f()) | 0x9800;

  flags = (flags & 0xffffffffffffULL) |
          static_cast<unsigned __int64>(static_cast<unsigned>(DAT_143723c00))
              << 48;
  CombatPath *path = CombatPathUtilities_CreateCombatPath(
      spattacker.actor,
      CombatPathRequestGeneric(goalPolicy, CombatPathingSearchPolicyStandard()),
      CombatPathDestinationNone(), flags);
  spPath.Assign(path);
  BSPathingRequest_SetActorLockData(
      spPath.ptr->GetRequest(),
      !static_cast<bool>((spattacker.actor->pRace->iFlags >> 20) & 1)
          ? RequestPointer<BSPathingLockData>(
                new (MemoryManager::Instance().Allocate(
                    sizeof(CombatSearchLockData), 0, false))
                    CombatSearchLockData(CurrentController()->hAttacker))
          : RequestPointer<BSPathingLockData>());
  spPath.ptr->Start();
  group->SetSearchingMember(spattacker.actor);
  float interval = DAT_143723bd0;
  CheckTimer.fStartTime = AITimer_fTimer;
  CheckTimer.fTargetTime = interval;
}
}   // namespace f4m_1411963a0

// @f4 0x141198410
// CombatBehaviorSearchLocation::LoadGame   combatbehaviorsearch.cpp:955
namespace f4m_141198420 {
// src: PC_PDB_2019 (class name)
class BGSLoadGameBuffer
{
};

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (class name)
class CombatObjectSaveLoadManager;

// src: PC_PDB_2019 (class name)
class BGSSaveGameBuffer;

// src: PC_PDB_2019 (class name)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    // src: PC_PDB_2019 0x14108b190
    static T* Load(LoadBuffer* buffer);
};

// src: PC_PDB_2019 (class name)
class AITimer
{
public:
    // src: PC_PDB_2019 0x140e8f110
    void LoadGame(BGSLoadGameBuffer* buffer);

    float startTime;
    float endTime;
};

// src: PC_PDB_2019 (class name)
class CombatSearchLocation
{
public:
    // src: PC_PDB_2019 0x141024d30
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 (class name)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
};

// Reads pathing data out of a save game buffer.  src: PC_PDB_2019 (class name)
class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    // src: PC_PDB_2019 0x140f3fa20
    PathingStreamLoadGame(BGSLoadGameBuffer* buffer);
    // src: PC_PDB_2019 0x140f3fa40
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* buffer;
};

// src: PC_PDB_2019 (class name)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x14248b130
    void Read(BSPathingStreamRead& stream);
};

// src: PC_PDB_2019 (class name)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectLoader;

// src: PC_PDB_2019 (class name)
class CombatBehaviorSearchLocation
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    NiPointer<CombatObject> object00;
    NiPointer<CombatObject> object08;
    NiPointer<CombatObject> object10;
    NiPointer<CombatObject> object18;
    NiPointer<CombatObject> object20;
    AITimer timer;
    CombatSearchLocation searchLocation;
    BSPathingLocation pathingLocation;
};

// Restores the referenced combat objects, the timer, the search location and the pathing location.
// src: PC_PDB_2019 0x141198420
void CombatBehaviorSearchLocation::LoadGame(BGSLoadFormBuffer* buffer)
{
    object00 = CombatObjectLoader::Load(buffer);
    object08 = CombatObjectLoader::Load(buffer);
    object10 = CombatObjectLoader::Load(buffer);
    object18 = CombatObjectLoader::Load(buffer);
    object20 = CombatObjectLoader::Load(buffer);
    searchLocation.LoadGame(buffer);
    timer.LoadGame(buffer);
    PathingStreamLoadGame stream(buffer);
    pathingLocation.Read(stream);
}
}   // namespace f4m_141198420

// @f4 0x141198610
// CombatBehaviorSearchCenter::Enter   combatbehaviorsearch.cpp:993
namespace f4m_141198620 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


extern SettingT<GameSettingCollection> fCombatSearchCenterRadius;

class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +0x00
    TESForm* pSpace;  // +0x10
};

template <class T>
class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer
{
public:
    T* pPtr;
};


class CombatTarget;
class CombatMember;
class CombatGroupDetectionListener;
class CombatCluster;
class CombatBlackboard;
class BSPathingLOSGridMap;
class CombatSearchLocation;
class CombatSearchDoor;

// A point in time on the AI clock (member name is a guess).
class AITimeStamp
{
public:
    float fTime;
};

// Members after SearchCenter are not used here.
class CombatGroup
{
public:
    unsigned int uiGroupID;                                  // +0x00
    unsigned int uiGroupNum;                                 // +0x04
    BSTArray<CombatTarget> TargetArray;                      // +0x08
    BSTArray<CombatMember> MemberArray;                      // +0x20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;  // +0x38
    BSTArray<NiPointer<CombatCluster> > ClusterArray;        // +0x40
    AITimer CombatStrengthTimer;                             // +0x58
    AITimer UpdateTimer;                                     // +0x60
    AITimer CombatMusicUpdateTimer;                          // +0x68
    AITimer StealthPointUpdateTimer;                         // +0x70
    CombatBlackboard* pCombatBlackboard;                     // +0x78
    float fMemberTotalHealth;                                // +0x80
    float fMemberWeightedDPS;                                // +0x84
    float fMemberCombatStrength;                             // +0x88
    float fTargetTotalHealth;                                // +0x8C
    float fTargetWeightedDPS;                                // +0x90
    float fTargetCombatStrength;                             // +0x94
    unsigned int uiSearchCount;                              // +0x98
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;  // +0xA0
    AITimer SearchUpdateTimer;                               // +0xA8
    AITimer SearchAreaUpdateTimer;                           // +0xB0
    AITimeStamp fSearchStartedTimeStamp;                     // +0xB8
    BSPointerHandle<Actor> hSearchingMember;                 // +0xBC
    BGSWorldLocation SearchCenter;                           // +0xC0
    float fSearchRadius;                                     // +0xD8
};

class BSNavmeshInfo;
class BSNavmesh;
class BSPathingCell;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint) = 0;  // parameter names are guesses
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char acTraversalFlags, float afUnknown08, float afUnknown0C);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint);

    float fUnknown08;              // +0x08 meaning unknown
    float fUnknown0C;              // +0x0C meaning unknown
    unsigned char cTraversalFlags; // +0x10 name is a guess
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;                                       // +0x00
    const BSNavmeshInfo* pNavMesh;                           // +0x10
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;        // +0x18
    BSTSmartPointer<BSPathingCell> spCell;                   // +0x20
    unsigned short usTriangle;                               // +0x28
    unsigned char uiFlags;                                   // +0x2A
    unsigned char uiClientData;                              // +0x2B
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

extern Pathing* DAT_1458cd038;  // Pathing::pinstanceS

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);  // parameter names are guesses
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};

class CombatPathUtilities
{
public:
    // parameter names are guesses
    static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afRadius, CombatFlagsT<__int64> aParameters);
};

void NiPointer_op_assign(NiPointer<CombatPath>* apThis, CombatPath* apPath);  // NiPointer<CombatPath>::operator=
bool CombatController_CheckMovement(CombatController* apController, const BGSWorldLocation& arLocation, float afUnknown);  // CombatController::CheckMovement
int CalculateSearchMovementSpeed_f();  // `anonymous namespace'::CalculateSearchMovementSpeed

class CombatBehaviorAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorAction
{
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +0x00
};

// src: PC_PDB_2019 0x141198620
void CombatBehaviorSearchCenter::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    BGSWorldLocation searchCenter;
    {
        CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup;
        searchCenter.Point.x = pGroup->SearchCenter.Point.x;
        searchCenter.Point.y = pGroup->SearchCenter.Point.y;
        searchCenter.Point.z = pGroup->SearchCenter.Point.z;
        searchCenter.pSpace = pGroup->SearchCenter.pSpace;
    }
    if (searchCenter.pSpace)
    {
        float fRadius = fCombatSearchCenterRadius.uValue.f;
        if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, searchCenter.Point) > fRadius * fRadius)
        {
            BSPathingLocation searchCenterPathingLocation(DAT_1458cd038->MakePathingLocation(searchCenter));
            FindTriangleForLocationTraversableFilter filter(spattacker.pPointer->GetTraversalFlags(), 0.0f, 64.0f);
            if (searchCenterPathingLocation.ResolveToClosestNavmeshAndTriangle(filter))
            {
                searchCenter.Point.x = searchCenterPathingLocation.Location.x;
                searchCenter.Point.y = searchCenterPathingLocation.Location.y;
                searchCenter.Point.z = searchCenterPathingLocation.Location.z;
                if (CombatController_CheckMovement(CombatBehaviorController_pCurrentThread->pController->pCombatController, searchCenter, 0.0f))
                {
                    NiPointer_op_assign(&spPath, CombatPathUtilities::CreatePath(spattacker.pPointer, searchCenter,
                                                                          fCombatSearchCenterRadius.uValue.f,
                                                                          CalculateSearchMovementSpeed_f() | 0x1800));
                    spPath->Start();
                }
            }
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_141198620

// @f4 0x141198cd0
// CombatBehaviorSearchInvestigateDoor::Update   combatbehaviorsearch.cpp:1102
namespace f4m_141198ce0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};
class Actor;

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
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
extern float AITimer_fTimer;
class CombatGroup;
class CombatArea;
struct CombatState {
  char state[0x22];
  bool bTargetKnown;
};
struct CombatInventory {
  char equipment[0x1b0];
  float fRange, fMinRange;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis();
  long refs;
};
template <class T> struct CombatPointer {
  T *ptr;
  static void release(T *p) {
    if (p && !_InterlockedDecrement(&p->refs))
      p->DeleteThis();
  }
  void clear() {
    T *old = ptr;
    ptr = 0;
    release(old);
  }
  void reset() {
    if (ptr)
      clear();
  }
};
class BSPathingLocation {
public:
  NiPoint3 Point;
  void *world;
  void *cell;
  void *navmesh;
  unsigned short triangle;
  unsigned char type, flags;
  BSPathingLocation();
  ~BSPathingLocation();
  bool ResolveNavMeshInfo();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatPath : public CombatObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &) const;
  unsigned hActor, eState, eLastState, eSpeed;
  AITimer RetryTimer, WaitTimer;
  bool Active() const { return eState >= 1 && eState <= 4; }
  bool Failed() const { return eState == 6; }
  void Stop();
};

extern void CombatGroup_FailedToInvestigateSearchDoor(CombatGroup *, TESObjectREFR *);
extern void CombatGroup_InvestigatedSearchDoor(CombatGroup *, TESObjectREFR *);
extern int Actor_GetCurrentProcessType(Actor const *);
extern void Actor_FadeOut(Actor *);
class CombatBehaviorSearchInvestigateDoor {
public:
  CombatPointer<CombatPath> spPath;
  RefHandle hSearchDoor;
  AITimer FadeTimer;
  void Update();
};
// src: PC_PDB_2019 0x141198ce0
void CombatBehaviorSearchInvestigateDoor::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->Failed()) {
      NiPointer<TESObjectREFR> spsearchDoor;
      RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
      if (spsearchDoor.ptr)
        CombatGroup_FailedToInvestigateSearchDoor(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      thread->SetFailed(true);
      thread->Ascend();
    } else if (!spPath.ptr->Active()) {
      spPath.reset();
    }
  } else {
    NiPointer<TESObjectREFR> spsearchDoor;
    RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
    if (spsearchDoor.ptr) {
      CombatGroup_InvestigatedSearchDoor(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      if (!Actor_GetCurrentProcessType(spattacker.actor)) {
        Actor_FadeOut(spattacker.actor);
        FadeTimer.fStartTime = AITimer_fTimer;
        FadeTimer.fTargetTime = 3.0f;
      }
      hSearchDoor.value = BSUntypedPointerHandle_hNull.value;
    } else if (AITimer_fTimer - FadeTimer.fStartTime >= FadeTimer.fTargetTime)
      CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace f4m_141198ce0

// @f4 0x14119a0b0
// `anonymous namespace'::CalculateSearchMovementSpeed   combatbehaviorsearch.cpp:79
namespace f4m_14119a0c0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the selected handle is read into eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x1410287b0
    bool GetTargetObserved(Actor* apTarget) const;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (its combat group at 40, the target's handle at 6c and its cached pointer at 180)
class CombatController
{
public:
    // src: reasoned name (the combat group this controller belongs to)
    // Q14: the group is read through this getter; read as a member in place, the controller is loaded into rcx
    // instead of rax.
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    CombatGroup* pCombatGroup;          // 40

    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint32_t unk68;                     // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    uint64_t unk168;          // 168
    uint64_t unk170;          // 170
    uint64_t unk178;          // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    CombatController* pCombatController;    // 68
};

// src: reasoned name (one entry of the behavior thread's context stack: where the node's data starts)
struct CombatBehaviorContextEntry
{
    uint64_t unk0;                      // 00
    uint32_t uiDataOffset;              // 08
    uint32_t unkc;                      // 0c
};

// src: reasoned name (the context memory of a behavior thread: a data buffer and a small array of entries)
struct CombatBehaviorContextMemory
{
    char* pData;                        // 00
    uint64_t unk8;                      // 08
    uint32_t uiCapacity;                // 10  the top bit is set while the entries are stored in place
    uint32_t unk14;                     // 14
    union
    {
        CombatBehaviorContextEntry* pEntries;
        CombatBehaviorContextEntry kLocalEntries[1];
    };                                  // 18

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiCapacity & 0x80000000) ? kLocalEntries : pEntries;
    }
};

// src: reasoned name (the data of the search behavior)
struct CombatBehaviorSearchData
{
    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint32_t unk28;                     // 28
    int32_t iSearchType;                // 2c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its context memory at 128, the current node at 130, its behavior controller at 158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentData() const
    {
        return (T*)(pMemory->pData + pMemory->GetEntries()[uiCurrentNode].uiDataOffset);
    }

    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    CombatBehaviorContextMemory* pMemory;   // 128
    uint32_t uiCurrentNode;             // 130
    uint32_t unk134;                    // 134
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    enum SPEED
    {
        SPEED_0,
    };
};

// src: PC_PDB_2019 (eMovementSpeedArray: the speed per search type, unobserved and observed)
extern CombatPath::SPEED eMovementSpeedArray_f[][2];

namespace
{
// src: PC_PDB_2019 0x14119a0c0
CombatPath::SPEED CalculateSearchMovementSpeed()
{
    // The search type of the running search behavior picks the row.
    int32_t iSearchType = CombatBehaviorController_pCurrentThread->GetCurrentData<CombatBehaviorSearchData>()->iSearchType;
    // Q14: the target is held in an inner block so it is released before the table is read; with the holder
    // living to the end of the function the table is read before the release and the function is 2 bytes shorter.
    bool bObserved;
    {
        // Look up the target of the combat controller.
        CombatHandlePtrProxy<Actor> target(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        // Q14: the looked-up reference is handed to a separate owning holder; with the proxy owning it, the
        // pointer is read back from the stack and the function is 14 bytes shorter.
        BSScopedHandleRef<Actor> sptarget(target.spObject);
        // Whether the combat group sees the target picks the column.
        CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        bObserved = pCombatController->GetCombatGroup()->GetTargetObserved(target.GetPointer());
    }
    return eMovementSpeedArray_f[iSearchType][bObserved];
}
}
}   // namespace f4m_14119a0c0

// @f4 0x14119b790
// CombatPathingGoalPolicySearch::SaveGame   combatbehaviorsearch.cpp:323
namespace f4m_14119b7a0 {
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveVariableSizedValue(unsigned aiVariableValue);
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }

  void WritePoint(const NiPoint3 &aPoint) {
    unsigned uiEnd = uiBufferPosition + sizeof(NiPoint3);
    float fX = aPoint.x;
    float fY = aPoint.y;
    float fZ = aPoint.z;
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    float *pDest = reinterpret_cast<float *>(pBuffer + uiBufferPosition);
    pDest[0] = fX;
    pDest[1] = fY;
    pDest[2] = fZ;
    uiBufferPosition = uiEnd;
  }

  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  void SaveData(const NiPoint3 *apData, unsigned auiSize) {
    if (auiSize == sizeof(NiPoint3))
      WritePoint(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(NiPoint3), 0);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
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

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(this->data); }
};

class CombatPathingGoalPolicy {
public:
  virtual ~CombatPathingGoalPolicy();
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;

  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
  void *spLOSGridMap;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
  NiPoint3 SearchLocation;
  NiPoint3 GoalLocation;
  void *spLOSMap;
};

// src: PC_PDB_2019 0x14119b7a0
void CombatPathingGoalPolicySearch::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedActor = hActor;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hSavedActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  const BSTArray<NiPoint3, BSTArrayHeapAllocator> *pArray = &IgnoreLocationArray;
  unsigned uiCount = pArray ? IgnoreLocationArray.size : 0;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned i = 0; i < uiCount; ++i)
    apSaveGameBuffer->SaveData(&pArray->entries()[i], sizeof(NiPoint3));
  apSaveGameBuffer->SaveData(&SearchLocation, sizeof(NiPoint3));
}
}   // namespace f4m_14119b7a0

// @f4 0x14119be20
// CombatPathingGoalPolicySearchWander::SaveGame   combatbehaviorsearch.cpp:577
namespace f4m_14119be30 {
// src: PC_PDB_2019 0x14119be30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for NiPoint3 0x140007c30; SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (member)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PDB 1.10.155 (the virtual destructor; the size, 0x8)
class CombatPathingGoalPolicy
{
public:
    virtual ~CombatPathingGoalPolicy();
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x30)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// Saves the actor the handle names (none when the handle is stale), then the place it wanders to. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatPathingGoalPolicySearchWander::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveData(&WanderLocation, sizeof(WanderLocation), 0);
}
}   // namespace f4m_14119be30

// @f4 0x1411a1dd0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_1411a1de0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatCoverSearch
{
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatPathingGoalPolicyCovered
{
public:
    CombatPathingGoalPolicyCovered() : pSearch(0), pCoverSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

inline void CombatPathingGoalPolicyCovered::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    pCoverSearch->SetRequest(apSearch->spRequest.pPtr);
}

class CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyLocation() : pLocationSearch(0) {}

    void SetupGoal(CombatPathingRequest* apRequest);

    CombatNavmeshSearch* pLocationSearch;
    float kLocationData[10];
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyCovered, public CombatPathingGoalPolicyLocation
{
public:
    void Setup(CombatNavmeshSearch* apSearch)
    {
        CombatPathingGoalPolicyCovered::Setup(apSearch);
        pLocationSearch = apSearch;
        SetupGoal(pSearch->spRequest.pPtr);
    }
};

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> CombatNavmeshSearchInvestigate;

// src: PC_PDB_2019 0x1411a1de0
template CombatNavmeshSearchInvestigate::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace f4m_1411a1de0

// @f4 0x1411a3c90
// CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch   combatbehaviorsearch.cpp:221
namespace f4m_1411a3ca0 {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingGoalPolicy() : pSearch(0) {}
};
class Actor;
template<int IndexBits,int GenerationBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
template<class T,class Handle> class BSPointerHandle : public Handle {};
struct BSTSmartPointerIntrusiveRefCount {};
class BSPathingLOSGridMap {
public:
    void IncRefCount() {
        // PDB layout exposes this counter at byte 128; shared headers do not yet expose the class.
        unsigned int* count = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 128);
        _InterlockedIncrement(reinterpret_cast<long*>(count));
    }
};
class BSPathingLOSMap;
template<class T,class Policy> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (other.pObject) other.pObject->IncRefCount();
    }
    ~BSTSmartPointer();
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class SearchArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SearchArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
extern NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    SearchArray<NiPoint3> IgnoreLocationArray;
    NiPoint3 SearchLocation, GoalLocation;
    BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
    CombatPathingGoalPolicySearch(const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
        const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
        const NiPoint3& arSearchLocation);
};
// src: PC_PDB_2019 0x1411a3ca0
CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch(
    const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
    const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
    const NiPoint3& arSearchLocation)
    : hActor(arhActor), spLOSGridMap(arspLOSGridMap), SearchLocation(arSearchLocation), GoalLocation(NiPoint3_ZERO)
{}
}   // namespace f4m_1411a3ca0

// @f4 0x1411aab60
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_1411aab70 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_1411aab70 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_1411aab70.
struct SharedRef_1411aab70 {
    SharedRef_1411aab70(Shared_1411aab70* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_1411aab70()
    {
        if (object)
            object->DecRef();
    }

    Shared_1411aab70* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_1411aab70 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_1411aab70* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_1411aab70* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_1411aab70 {
    RequestRef_1411aab70(Request_1411aab70* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_1411aab70()
    {
        Request_1411aab70* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_1411aab70* request;
};

// The object whose first field the request is made for.
struct Source_1411aab70 {
    Shared_1411aab70* target;       // 0x00
};

struct Queue_1411aab70;
struct Handler_1411aab70;

extern Queue_1411aab70* DAT_1458ceb18;
extern Handler_1411aab70* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_1411aab70* queue, const SharedRef_1411aab70& target, const RequestRef_1411aab70& request);
bool CombatPathManager_SetPath(Handler_1411aab70* handler, void* argument, const SharedRef_1411aab70& target,
                   const RequestRef_1411aab70& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_1411aab70* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_1411aab70 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_1411aab70

// @f4 0x1411aacd0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_1411aace0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _1411aace0_Node {
    long refCount;
};

struct _1411aace0_NodePtr {
    _1411aace0_Node* ptr;
    _1411aace0_NodePtr(_1411aace0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_1411aace0_NodePtr() {
        _1411aace0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _1411aace0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1411aace0_RefPtr {
    _1411aace0_Ref* ptr;
    _1411aace0_RefPtr(_1411aace0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_1411aace0_RefPtr() {
        _1411aace0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _1411aace0_RefPtr& a, _1411aace0_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _1411aace0_RefPtr& a, _1411aace0_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_1411aace0(_1411aace0_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _1411aace0_NodePtr node(mem ? (_1411aace0_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_1411aace0

// @f4 0x1411aae40
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_1411aae50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _1411aae50_Node {
    long refCount;
};

struct _1411aae50_NodePtr {
    _1411aae50_Node* ptr;
    _1411aae50_NodePtr(_1411aae50_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_1411aae50_NodePtr() {
        _1411aae50_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _1411aae50_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1411aae50_RefPtr {
    _1411aae50_Ref* ptr;
    _1411aae50_RefPtr(_1411aae50_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_1411aae50_RefPtr() {
        _1411aae50_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _1411aae50_RefPtr& a, _1411aae50_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _1411aae50_RefPtr& a, _1411aae50_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_1411aae50(_1411aae50_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _1411aae50_NodePtr node(mem ? (_1411aae50_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_1411aae50

// @f4 0x1411add70
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::Enter   combatbehaviortreenode.inl:260
namespace f4m_1411add80 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
class CombatBehaviorContextSearch;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Search...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance(); }
};

// The context search behaviors run in.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorContextSearch {
public:
    CombatBehaviorContextSearch() { CombatBehaviorContextSearch_ctor(); }

    // CombatBehaviorContextSearch::CombatBehaviorContextSearch(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextSearch* CombatBehaviorContextSearch_ctor();

    uint8_t data[0x30];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // CombatBehaviorTreeCreateContextNode<C>::EnterContext(CombatBehaviorThread*,CombatBehaviorStack::ObjectPtr)
    // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTreeCreateContextNode_EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextSearch) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextSearch();
    CombatBehaviorTreeCreateContextNode_EnterContext(thread, object);
}
}   // namespace f4m_1411add80

// @f4 0x1411b69a0
// CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::SaveGame   combatpath.inl:196
namespace f4m_1411b69b0 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void PathingStreamSaveGame_ctor(void* w, BGSSaveGameBuffer* b);
extern "C" void PathingStreamSaveGame_dtor(void* w);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { PathingStreamSaveGame_ctor(this, b); }
    __forceinline ~SaveWrapper() { PathingStreamSaveGame_dtor(this); }
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t base[0x38];
    float dist;
    uint32_t pad;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindCover_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void SaveGame_1411b69b0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::SaveGame_1411b69b0(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_1411b69b0
