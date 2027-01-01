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
