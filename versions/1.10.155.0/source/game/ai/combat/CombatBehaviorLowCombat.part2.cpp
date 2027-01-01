#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x14115bcb0
// CombatBehaviorAttackLow::Update   combatbehaviorlowcombat.cpp:53
namespace f4m_14115bcc0 {
class HandleManager;
class Actor;

template <unsigned int BitCount, unsigned int ExtraBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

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

    NiPointer& operator=(T* obj)
    {
        if (m_pObject != obj)
        {
            if (obj != 0)
                obj->IncRefCount();
            T* prev = m_pObject;
            m_pObject = obj;
            if (prev != 0)
                prev->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct HandleTableEntry
{
    uint32_t flags;
    uint32_t padding;
    void* object;
};

extern HandleTableEntry g_handleTable[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aSmartPointer)
    {
        uint32_t raw = aHandle.uiHandle;
        if (raw != 0)
        {
            uint32_t index = raw & 0x1FFFFFu;
            uint32_t age = raw & 0x3E00000u;
            HandleTableEntry& entry = g_handleTable[index];
            T* candidate = entry.object ? reinterpret_cast<T*>(reinterpret_cast<char*>(entry.object) - 0x20) : 0;
            aSmartPointer = candidate;
            if ((entry.flags & 0x4000000u) == 0 || (entry.flags & 0x3E00000u) != age ||
                entry.object == 0)
            {
                aSmartPointer = 0;
                return false;
            }
            return aSmartPointer.m_pObject != 0;
        }
        aSmartPointer = 0;
        return false;
    }
};

class HitData
{
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor* apAttacker, Actor* apTarget, float afDamage);

    uint64_t fields[28];
};

class Actor
{
public:
    float GetDamagePerSecond(Actor* apTarget);
    bool IsFleeing();
    void HitMe(const HitData& arHitData);

    void IncRefCount() { refObj.IncRefCount(); }
    void DecRefCount() { refObj.DecRefCount(); }

    uint64_t formData[4];
    BSHandleRefObject refObj;
};

struct CombatHandlePtrProxy
{
    Actor* pCached;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;

    CombatHandlePtrProxy(Actor* apCached, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
        : pCached(apCached), hHandle(apCached ? BSUntypedPointerHandle_hNull : ahHandle)
    {}
};

struct CombatHandlePtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& aProxy)
        : spActor()
    {
        if (aProxy.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aProxy.hHandle, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = aProxy.pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }
};

class CombatController
{
public:
    uint64_t data00[13];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint64_t data70[33];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(pCachedAttacker, GetAttackerHandle());
    }

    CombatHandlePtrProxy GetTarget() const
    {
        return CombatHandlePtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t data00[13];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t data00[43];
    CombatBehaviorController* pController;

    CombatController* GetCombatController() const { return pController->pCombatController; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

namespace BSRandom {
float Float0To1();
}

extern float DAT_1437266d8;
extern float DAT_1437266c0;

class CombatBehaviorAction
{
};

class CombatBehaviorAttackLow : public CombatBehaviorAction
{
public:
    void Update();
};

// src: PC_PDB_2019 0x14115bcc0
void CombatBehaviorAttackLow::Update()
{
    CombatHandlePtr spattacker(CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker());
    CombatHandlePtr sptarget(CombatBehaviorController_pCurrentThread->GetCombatController()->GetTarget());

    float fDamage = spattacker->GetDamagePerSecond(sptarget);
    float fChance = sptarget->IsFleeing() ? DAT_1437266d8 : DAT_1437266c0;
    if (BSRandom::Float0To1() > fChance)
        return;

    HitData data;
    data.InitializeHitData(spattacker, sptarget, fDamage);
    sptarget->HitMe(data);
}
}   // namespace f4m_14115bcc0

// @f4 0x14115bea0
// CombatBehaviorPursueTarget::Enter   combatbehaviorlowcombat.cpp:70
namespace f4m_14115beb0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    if (ptr != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      T *old = ptr;
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct CombatPathRequest {
  char state[0x83];
  unsigned char bA : 1;
  unsigned char bB : 1;
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
  virtual void v2() throw();
  virtual void v3() throw();
  virtual void v4() throw();
  virtual void v5() throw();
  virtual void v6() throw();
  virtual void Start() throw();
  virtual void v8() throw();
  virtual void v9() throw();
  virtual void v10() throw();
  virtual void v11() throw();
  virtual void v12() throw();
  virtual void v13() throw();
  virtual void v14() throw();
  virtual void v15() throw();
  virtual void v16() throw();
  virtual CombatPathRequest *GetRequest() throw();
};
template <class T> class CombatFlagsT {
public:
  template <class F>
  CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
  T Flags;
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius,
                                CombatFlagsT<__int64> aParameters) throw();
};
class CombatBehaviorPursueTarget {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
// src: PC_PDB_2019 0x14115beb0
void CombatBehaviorPursueTarget::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  spPath.Set(CombatPathUtilities::CreatePath(spattacker.actor, sptarget.actor,
                                             -1.0f, CombatPathFlag(5)));
  spPath.ptr->Start();
}
}   // namespace f4m_14115beb0
