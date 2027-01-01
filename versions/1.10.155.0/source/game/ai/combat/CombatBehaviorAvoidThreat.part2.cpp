#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x1410e0180
// CombatBehaviorContextAvoidThreat::CheckShouldEvade   combatbehavioravoidthreat.cpp:175
namespace f4m_1410e0190 {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

extern bool Actor_IsPathing(const Actor *self) throw();
extern bool Actor_IsStartingMeleeAttack(const Actor *self) throw();

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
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
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned DAT_145ad87ac;
extern unsigned DAT_145ad87a8;
extern unsigned DAT_145ad87b4;
extern unsigned DAT_145ad87b0;
class CombatThreatProjectile : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87ac & 1)) {
      DAT_145ad87ac |= 1;
      DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
    }
    return DAT_145ad87a8;
  }
};
class CombatThreatLOF : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87b4 & 1)) {
      DAT_145ad87b4 |= 1;
      DAT_145ad87b0 = CombatObjectBase::GenerateClassType("CombatThreatLOF");
    }
    return DAT_145ad87b0;
  }
};

class CombatAIFormulas {
public:
  static float CalcEvadeChance(Actor *apActor) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget) throw();
};
namespace CombatCoverActorUtilities {
bool IsActorUsingCover(const Actor &arActor) throw();
}
struct TargetingState {
  char state[0x90];
  Actor *target;
};
extern TargetingState *DAT_1458e2a30;

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldEvade() const;
};

// src: PC_PDB_2019 0x1410e0190
bool CombatBehaviorContextAvoidThreat::CheckShouldEvade() const {
  bool bShouldEvade = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  float fEvadeChance = CombatAIFormulas::CalcEvadeChance(spattacker);
  if (!(BSRandom::Float0To1() > fEvadeChance)) {
    unsigned uiType = spThreat->GetClassTypeNT();
    if ((uiType == CombatThreatProjectile::GetClassTypeStatic() || uiType == CombatThreatLOF::GetClassTypeStatic()) &&
        Actor_IsPathing(spattacker) && (spattacker->flyState == 0 || spattacker->flyState == 5) &&
        !Actor_IsStartingMeleeAttack(spattacker) && !CombatUtilities::IsTargetIncapacitated(spattacker) &&
        !CombatCoverActorUtilities::IsActorUsingCover(*spattacker)) {
      if (spattacker != DAT_1458e2a30->target) bShouldEvade = true;
    }
  }
  return bShouldEvade;
}
}   // namespace f4m_1410e0190

// @f4 0x1410e0580
// CombatBehaviorContextAvoidThreat::CheckShouldAvoid   combatbehavioravoidthreat.cpp:227
namespace f4m_1410e0590 {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  void *actorStateVtable;  // 0x128
  unsigned moveMode : 14;  // 0x130
  unsigned flyState : 3;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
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
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *apClassName) throw();
};
class CombatThreat {
public:
  virtual ~CombatThreat();
  virtual void ThreatMethod1();
  virtual unsigned GetClassType() const;
  unsigned GetClassTypeNT() const throw() { return GetClassType(); }
  long references;
  void IncRefCount() throw() { _InterlockedIncrement(&references); }
  void DecRefCount() throw();
};
extern unsigned DAT_145ad87a4;
extern unsigned DAT_145ad87a0;
class CombatThreatExplosion : public CombatThreat {
public:
  static unsigned GetClassTypeStatic() throw() {
    if (!(DAT_145ad87a4 & 1)) {
      DAT_145ad87a4 |= 1;
      DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
    }
    return DAT_145ad87a0;
  }
};

extern float CombatAIFormulas_CalcAvoidThreatChance(Actor *apActor) throw();
namespace BSRandom {
float Float0To1() throw();
}

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool CheckShouldAvoid() const;
};

// src: PC_PDB_2019 0x1410e0590
bool CombatBehaviorContextAvoidThreat::CheckShouldAvoid() const {
  bool bShouldAvoid = false;
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  CombatThreat *pThreat = spThreat;
  unsigned uiExplosion = CombatThreatExplosion::GetClassTypeStatic();
  if (pThreat->GetClassTypeNT() == uiExplosion) {
    float fDodgeChance = CombatAIFormulas_CalcAvoidThreatChance(spattacker);
    if (fDodgeChance >= BSRandom::Float0To1())
      bShouldAvoid = true;
  }
  return bShouldAvoid;
}
}   // namespace f4m_1410e0590

// @f4 0x1410e06c0
// CombatBehaviorContextAvoidThreat::CheckShouldUseCover   combatbehavioravoidthreat.cpp:241
namespace f4m_1410e06d0 {
class HandleManager;

// src: PDB 1.10.155 (enumeration COVER_TYPE: the enumerator the function uses)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
    COVER_TYPE_COUNT = 7
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural knowledge that the out-param address does not escape
    static __declspec(noalias) bool GetSmartPointer(
        const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TObject>& arSmartPointerOut);
};

// BSUntypedPointerHandle<21, 5>::hNull (the shared map binds the address only)
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;

template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_hNull : ahObject).iBits;
    }

    TObject* pObject;                                                   // 00
    BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > hObject;   // 08
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy) : spObject()
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }
    TObject& operator*() const { return *pObject; }

    NiPointer<TObject> spObject;   // 00
    TObject* pObject;               // 08
};

// src: PDB 1.10.155 (base; virtual slot 2 at +0x10; the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    // src: PC_PDB_2019 0x14108a550
    static unsigned int GenerateClassType(const char* apClassName);
};

// src: PDB 1.10.155 (base, members at their offsets)
class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;                                                     // 010
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // 014
    NiPoint3 ThreatLocation;                                                    // 018
    NiPoint3 ThreatAngle;                                                       // 024
    float fRadius;                                                              // 030
    float fDamage;                                                              // 034
    float fLength;                                                              // 038
    float fHeight;                                                              // 03c
    float fAngle;                                                               // 040
    float fGravity;                                                             // 044
    AITimeStamp fStartTimeStamp;                                                // 048
    AITimeStamp fEndTimeStamp;                                                  // 04c
    unsigned int Flags;                                                          // 050 (CombatFlagsT<unsigned int>)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // 054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // 058
    NiPoint3 CachedLinearVelocity;                                              // 05c
    AITimer CachedLinearVelocityTimer;                                          // 068
};

// The function-local static of CombatThreatProjectile::GetClassType (guard 0x145ad87ac, value 0x145ad87a8) and of
// CombatThreatExplosion::GetClassType (guard 0x145ad87a4, value 0x145ad87a0), inline in the function: the shared map
// binds their addresses only.
extern unsigned int DAT_145ad87ac;
extern unsigned int DAT_145ad87a8;
extern unsigned int DAT_145ad87a4;
extern unsigned int DAT_145ad87a0;

class CombatThreatProjectile : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int GetClassType()
    {
        unsigned int uiGuard = DAT_145ad87ac;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87ac = uiGuard | 1;
            DAT_145ad87a8 = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
        }
        return DAT_145ad87a8;
    }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    // Q14: GetClassType(), its function-local static written as the compiler emits it
    static unsigned int GetClassType()
    {
        unsigned int uiGuard = DAT_145ad87a4;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87a4 = uiGuard | 1;
            DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return DAT_145ad87a0;
    }
};

// src: PDB 1.10.155 (members; the size, 0x190)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.getPtr(), hAttacker);
    }

    unsigned char unk000[0x68];                                         // 000
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 068
    unsigned char unk06c[0x10c];                                        // 06c
    NiPointer<Actor> spCachedAttacker;                                  // 178
    unsigned char unk180[0x10];                                         // 180
};

// src: PDB 1.10.155 (members; the size, 0x78)
class CombatBehaviorController
{
public:
    const CombatController* QCombatController() const { return pCombatController; }

    unsigned char unk000[0x68];            // 000
    CombatController* pCombatController;   // 068
    unsigned char unk070[0x8];             // 070
};

// src: PDB 1.10.155 (members; the size, 0x198)
class CombatBehaviorThread
{
public:
    unsigned char unk000[0x158];             // 000
    CombatBehaviorController* pController;   // 158
    unsigned char unk160[0x38];              // 160
};

// the thread this behavior runs on: a thread-local pointer with no name in the shared map
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (the class and its static accessors)
class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread* GetThread() { return CombatBehaviorController_pCurrentThread; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        return GetThread()->pController->QCombatController()->GetAttacker();
    }
};

// src: PC_PDB_2019 0x141011130
namespace CombatCoverActorUtilities
{
    COVER_TYPE GetCoverType(const Actor& arActor);
}

// src: PDB 1.10.155 (base: CombatBehaviorContext<CombatBehaviorContextAvoidThreat>, a chain of empty blackboard classes
// over CombatBehaviorAccessors; member; the size, 0x8)
class CombatBehaviorContextAvoidThreat : public CombatBehaviorAccessors
{
public:
    bool CheckShouldUseCover() const;

    NiPointer<CombatThreat> spThreat;   // 000
};

// src: PC_PDB_2019 0x1410e06d0
bool CombatBehaviorContextAvoidThreat::CheckShouldUseCover() const
{
    bool bResult = false;
    if (spThreat->GetClassType() == CombatThreatProjectile::GetClassType() ||
        (spThreat->GetClassType() == CombatThreatExplosion::GetClassType() &&
         ((unsigned char)(spThreat->Flags >> 2) & 1)))   // Q14: the flag read as a byte, bit 2
    {
        CombatHandlePtr<Actor> spattacker = CombatBehaviorAccessors::GetAttacker();
        bResult = CombatCoverActorUtilities::GetCoverType(*spattacker) == COVER_LOW;
    }
    return bResult;
}
}   // namespace f4m_1410e06d0

// @f4 0x1410e15e0
// CombatBehaviorEvadeThreat::Update   combatbehavioravoidthreat.cpp:445
namespace f4m_1410e15f0 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char objectData[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  bool IsMovementAnimationDriven() const;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &, Actor *&);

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
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_GetSmartPointer(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern void BSPathingLocation_ctor(void *);
extern void BSPathingLocation_dtor(void *);
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() { BSPathingLocation_ctor(this); }
  ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};

class CombatUtilities {
public:
  static bool IsTargetIncapacitated(Actor *apTarget);
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};

struct CombatPath {
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Update();
  virtual void Start();
  virtual void Resume();
  virtual void Slot8();
  virtual bool GetEndLocation(BSPathingLocation &arLocation);
  long refCount;
  unsigned handleFlags, hActor, eState, eLastState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
class CombatAimController;

extern float DAT_143723258;

class CombatBehaviorAvoidThreatBase {
public:
  CombatPath *spPath;
  CombatPath *spInterruptedPath;
protected:
  void RestartInterruptedPath(const NiPoint3 &arStartLocation);
};
class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
  CombatAimController *spAimController;
  void Update();
};

// src: PC_PDB_2019 0x1410e15f0
void CombatBehaviorEvadeThreat::Update() {
  CombatController *pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  Actor *retained = spattacker.held;
  Actor *pAttacker = spattacker.actor;
  if (CombatUtilities::IsTargetIncapacitated(pAttacker)) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  } else {
    spPath->Update();
    BSPathingLocation destination;
    if (spPath->eState == 6) {
      CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
      pThread->SetFailed(true);
      pThread->Ascend();
    } else if (spPath->Running()) {
      if (!pAttacker->IsMovementAnimationDriven() && spPath->GetEndLocation(destination)) {
        float fDistance = DAT_143723258;
        if (!(CombatUtilities::CalculateDistanceSquared(pAttacker, destination.Location) >= fDistance * fDistance)) {
          RestartInterruptedPath(destination.Location);
          CombatBehaviorController_pCurrentThread->Ascend();
        }
      }
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  }
  if (retained)
    retained->handle.release();
}
}   // namespace f4m_1410e15f0

// @f4 0x1410e37b0
// CombatBehaviorAvoidThreat::SaveGame   combatbehavioravoidthreat.cpp:926
namespace f4m_1410e37c0 {
class BGSSaveGameBuffer;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (out: an owning reference)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor** appActor) throw();

class BGSSaveGameBuffer
{
public:
    template<class T>
    void Write(T value)
    {
        uint32_t end = size + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

    void* unknown00;
    uint8_t* data;         // 0x08
    uint32_t capacity;     // 0x10
    uint32_t size;         // 0x14
};

class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    float fStart;
    float fEnd;
};

template <class T> class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    T iFlags;
};

class CombatObject
{
public:
    virtual ~CombatObject();
};
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static void Save(S* apSaveGameBuffer, T* apObject) throw();
};

class CombatTargetSelector : public CombatObject
{
};

class BSPathingSolution;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite() throw();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void WriteSmartPointer(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPointer) throw();   // slot 12
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) throw();
    virtual ~PathingStreamSaveGame() throw();

    BGSSaveGameBuffer* pBuffer;
};


class CombatAimController {};

class CombatBehaviorAvoidThreatBase
{
public:
    NiPointer<CombatTargetSelector> spTargetSelector;                                   // 0x00
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;        // 0x08
};

class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatObject> spAimController;    // 0x10
    AITimer WaitTimer;                          // 0x18
    AITimer CheckThreatTimer;                   // 0x20
    float fThreatScore;                         // 0x28
};

// src: PC_PDB_2019 0x1410e37c0
void CombatBehaviorAvoidThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spTargetSelector.get());
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite& rStream = stream;
        rStream.WriteSmartPointer(spPath);
    }
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, spAimController.get());
    WaitTimer.SaveGame(apSaveGameBuffer);
    CheckThreatTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fThreatScore);
}
}   // namespace f4m_1410e37c0

// @f4 0x1410e4c30
// <lambda_627558ed2f36f2814ba651d21ffb7052>::operator()   combatbehavioravoidthreat.cpp:162
namespace f4m_1410e4c40 {
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1,
    };
}

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const = 0;

    static unsigned int GenerateClassType(const char* apName);
};

class CombatThreat : public CombatObjectBase
{
public:
    unsigned int unk10;
    unsigned int unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    AITimeStamp kStartTimeStamp;

    AITimeStamp GetStartTime() const { return kStartTimeStamp; }
};

class CombatThreatExplosion : public CombatThreat
{
public:
    static unsigned int GetClassTypeStatic()
    {
        unsigned int uiGuard = DAT_145ad87a4;
        if ((uiGuard & 1) == 0)
        {
            DAT_145ad87a4 = uiGuard | 1;
            DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return DAT_145ad87a0;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
    }

    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
        {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        if (pOld != arPointer.m_pObject)
        {
            if (arPointer.m_pObject)
            {
                arPointer.m_pObject->IncRefCount();
            }
            m_pObject = arPointer.m_pObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Q14: stand-in for AITimeStamp::operator float() const, which AITimeStamp.h does not declare
static inline float ToFloat(const AITimeStamp& arTimeStamp)
{
    return arTimeStamp.fTimeStamp;
}

struct lambda_627558ed2f36f2814ba651d21ffb7052
{
    NiPointer<CombatThreat>& rspTarget;
    const AITimeStamp& rkTimeStamp;

    BSContainer::ForEachResult operator()(const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410e4c40
BSContainer::ForEachResult lambda_627558ed2f36f2814ba651d21ffb7052::operator()(const NiPointer<CombatThreat>& arspThreat) const
{
    rspTarget = (arspThreat->GetClassType() == CombatThreatExplosion::GetClassTypeStatic() &&
                 !(ToFloat(arspThreat->GetStartTime()) > rkTimeStamp.fTimeStamp))
                    ? NiPointer<CombatThreat>()
                    : arspThreat;
    return rspTarget ? BSContainer::kAbort : BSContainer::kContinue;
}
}   // namespace f4m_1410e4c40

// @f4 0x1410e5540
// CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat,bool (__cdecl CombatBehaviorContextAvoidThreat::*)(void)const> > >   combatbehaviortree.inl:41
namespace f4m_1410e5550 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode(void* owner, bool flag);
void BSFixedString_op_assign(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode(void* result, void* name, void* owner, void* context)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    BSFixedString_op_assign(node->name, BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, context);
    CombatBehaviorTree_AddNode(result, name, context);
    return result;
}
}   // namespace f4m_1410e5550

// @f4 0x1410e5f00
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicy   combatpathbuilder.inl:53
namespace f4m_1410e5f10 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyAvoidThreat {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1410e5f10

// @f4 0x1410e5ff0
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathingGoalPolicyStandard,CombatPathingSearchPolicySta   combatpathbuilder.inl:53
namespace f4m_1410e6000 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyStandard {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_2(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_1410e6000

// @f4 0x1410e63e0
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat>   combatpathutilities.h:56
namespace f4m_1410e63f0 {
class Actor;
class CombatPath;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) pPtr->DeleteThis(1); }
    T* pPtr;
};

class CombatPathingRequest {
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 (deleting-destructor style, flag 1); name is a guess
    volatile long uiRefCount;
};

template<class T>
class CombatFlagsT {
public:
    T Flags;
};

class CombatPathingGoalPolicy {
public:
    unsigned __int64 uiUnknown00;   // meaning unknown
};

class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy {
public:
    float fCurrentThreatScore;   // +08
    float fActorHealth;          // +0C
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

class CombatPathDestinationNone {
};

template<class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric(const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy)
        : GoalPolicyCopy(arGoalPolicy), SearchPolicyCopy(arSearchPolicy) {}

    BSTSmartPointer<CombatPathingRequest> spRequest;   // meaning unknown
    GoalPolicy GoalPolicyCopy;
    SearchPolicy SearchPolicyCopy;
};

class CombatPathUtilities {
public:
    template<class GoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);

protected:
    template<class Request, class Destination>
    static CombatPath* CreateCombatPath(Actor* apActor, const Request& arRequest, const Destination& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1410e63f0
template<class GoalPolicy>
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric<GoalPolicy, CombatPathingSearchPolicyStandard> kRequest(arGoalPolicy, CombatPathingSearchPolicyStandard());
    CombatPathDestinationNone kDestination;
    return CreateCombatPath(apActor, kRequest, kDestination, aParameters);
}

template CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyAvoidThreat>(Actor*, const CombatPathingGoalPolicyAvoidThreat&, CombatFlagsT<__int64>);
}   // namespace f4m_1410e63f0

// @f4 0x1410e8180
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_1410e8190 {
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

class CombatPathingGoalPolicyAvoidThreat
{
public:
    CombatPathingGoalPolicyAvoidThreat() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch) { pSearch = apSearch; }

    CombatNavmeshSearch* pSearch;
    float fBestScore;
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

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> CombatNavmeshSearchAvoidThreat;

// src: PC_PDB_2019 0x1410e8190
template CombatNavmeshSearchAvoidThreat::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace f4m_1410e8190

// @f4 0x1410eb5f0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_1410eb600 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_1410eb600 {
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

// Owning reference to a Shared_1410eb600.
struct SharedRef_1410eb600 {
    SharedRef_1410eb600(Shared_1410eb600* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_1410eb600()
    {
        if (object)
            object->DecRef();
    }

    Shared_1410eb600* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_1410eb600 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_1410eb600* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_1410eb600* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_1410eb600 {
    RequestRef_1410eb600(Request_1410eb600* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_1410eb600()
    {
        Request_1410eb600* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_1410eb600* request;
};

// The object whose first field the request is made for.
struct Source_1410eb600 {
    Shared_1410eb600* target;       // 0x00
};

struct Queue_1410eb600;
struct Handler_1410eb600;

extern Queue_1410eb600* DAT_1458ceb18;
extern Handler_1410eb600* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_1410eb600* queue, const SharedRef_1410eb600& target, const RequestRef_1410eb600& request);
bool CombatPathManager_SetPath(Handler_1410eb600* handler, void* argument, const SharedRef_1410eb600& target,
                   const RequestRef_1410eb600& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_1410eb600* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_1410eb600 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_1410eb600

// @f4 0x1410eb760
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_1410eb770 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_1410eb770

// @f4 0x1410eba50
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjec   bstcreatefactory.h:110
namespace f4m_1410eba60 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    void* spPathController;
    int Flags;
};
class __declspec(novtable) CombatCoveredPath : public CombatPath {
    int eInternalState;
    CombatPath* spCoveredPath;
    void* spCoverLocation;
    void* spCoverSearchResult;
    void* spAimController;
    void* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};
extern void CombatSharedPathT_ctor(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_ctor(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410eba60
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace f4m_1410eba60

// @f4 0x1410ebae0
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>:   bstcreatefactory.h:110
namespace f4m_1410ebaf0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    void* spPathController;
    int Flags;
};
extern void CombatSharedPathT_ctor_2(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_ctor_2(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410ebaf0
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace f4m_1410ebaf0

// @f4 0x1410ec770
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Enter   combatbehaviortreenode.inl:260
namespace f4m_1410ec780 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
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
// src: RTTI (class key)
class CombatBehaviorContextAvoidThreat;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextAvoidThreat...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { CombatStaticBlackboard_ctor(); }

    // CombatStaticBlackboard<...AvoidThreat...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* CombatStaticBlackboard_ctor();
};

// The context CombatBehaviorContextAvoidThreat behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorContextAvoidThreat : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextAvoidThreat() : object(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    void* object;  // src: reasoned (cleared by the constructor)
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextAvoidThreat) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextAvoidThreat();
    EnterContext(thread, object);
}
}   // namespace f4m_1410ec780

// @f4 0x1410ef150
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_1410ef160 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatThreat : public CombatRefBase {};

class CombatThreatMap {
public:
    CombatThreat* GetThreat(uint32_t auiThreatID);
};

extern CombatThreatMap* DAT_1458d3478;
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_1410effb0 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_1410effb0* GetSingletonArray_1410effb0();
class CombatBehaviorContextAvoidThreat : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatThreat> spThreat;
    __forceinline CombatBehaviorContextAvoidThreat() : spThreat() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAvoidThreat, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        uint32_t uiThreatID = 0;
        apBuffer->LoadFormID(uiThreatID);
        spThreat.Set(DAT_1458d3478->GetThreat(uiThreatID));
    }
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410ef160
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_1410effb0()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextAvoidThreat();
    reinterpret_cast<CombatBehaviorContextAvoidThreat*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1410ef160

// @f4 0x1410ef460
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410ef470 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown1410ef470FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown1410ef470FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown1410ef470FrameTuple* heap;
        Unknown1410ef470FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown1410ef470FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

class BSPathingRequest;

// A smart pointer with an intrusive reference count.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 (CombatBehaviorContextAvoidThreat)
class CombatBehaviorContextAvoidThreat;

// The action base of a behavior with a context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// The base of the behaviors that avoid a threat.  src: PC_PDB_2019 CombatBehaviorAvoidThreatBase
class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSTSmartPointer<BSPathingRequest> spInterruptedPath;
};

// A behavior that dodges a threat.  src: PC_PDB_2019 CombatBehaviorDodgeThreat
class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
        spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        WaitTimer.LoadGame(apLoadGameBuffer);
        CheckThreatTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatAimController> spAimController;
    AITimer WaitTimer;
    AITimer CheckThreatTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1410ef470
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorDodgeThreat>();
    apThread->GetCurrentObject<CombatBehaviorDodgeThreat>()->LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410ef470

// @f4 0x1410ef600
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::LoadGame   combatpath.inl:185
namespace f4m_1410ef610 {
struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}
}   // namespace f4m_1410ef610

// @f4 0x1410f1120
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::Start   combatpath.inl:95
namespace f4m_1410f1130 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1410f1130
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_1410f1130
