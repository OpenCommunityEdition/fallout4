#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <float.h>
#include <emmintrin.h>
#include <new>
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141117170
// CombatBehaviorContextFlankingMovement::CheckShouldStalk   combatbehaviorflankingmovement.cpp:118
namespace f4m_141117180 {
// src: PC_PDB_2019 0x141117180 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter name and layout of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class CombatInventory;
class CombatTargetLocation;
class HandleManager;
class TESObjectCELL;

// The stalk range setting (src: PC_PDB_2019, the global fCombatFlankingStalkRange in the shared map)
extern SettingT<GameSettingCollection> fCombatFlankingStalkRange;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): a private
// stand-in because the shared BSHandleRefObject header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class, the virtual destructor, the size 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the assignment from a pointer, the
// conversion and the dereference)
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            TObject* pOldObject = m_pObject;
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, member, IsInUse and QAge)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1 << INDEX_BITS) - 1,
        AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
    };

    bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
    uint32_t QAge() const { return iBits & AGE_MASK; }

    uint32_t iBits;
};

// src: PDB 1.10.155 (class template, the base, the constructors)
template <class TObject, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& a) : Handle(a) {}
    BSPointerHandle(const Handle& a) : Handle(a) {}
};

// the invalid handle (src: PDB 1.10.155, BSUntypedPointerHandle<21,5>::hNull), read through its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// src: PDB 1.10.155 (the handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object)
struct BSHandleEntry
{
    BSUntypedPointerHandle21_5 hBits;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

// src: PDB 1.10.155 (class template; GetSmartPointer with its parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TObject>& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        const uint32_t uiBits = aHandle.iBits;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
            const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
            BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.pPointer);
            if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, members, the constructor, the conversion and the dereference)
template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject)
    {
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    TObject* pObject;                              // 00
    BSPointerHandle<TObject> hObject;              // 08
};

// src: PDB 1.10.155 (class template, members, the constructor from the proxy, the conversion and the dereference)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
            pObject = arProxy.pObject;
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject; // 00
    TObject* pObject;            // 08
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1b0];
    float fMaxRange; // 1b0
    uint8_t unknown1b4[0x1f8 - 0x1b4];
};

// src: PDB 1.10.155 (class, the members at their offsets, GetAttacker, GetTarget, the size 0x190)
class CombatController
{
public:
    uint8_t unknown000[0x50];
    CombatInventory* pCombatInventory; // 50
    uint8_t unknown058[0x68 - 0x58];
    BSPointerHandle<Actor> hAttacker; // 68
    BSPointerHandle<Actor> hTarget;   // 6c
    uint8_t unknown070[0x178 - 0x70];
    NiPointer<Actor> spCachedAttacker; // 178
    NiPointer<Actor> spCachedTarget;   // 180
    uint8_t unknown188[0x8];

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x78)
class CombatBehaviorController
{
public:
    uint8_t unknown000[0x68];
    CombatController* pCombatController; // 68
    uint8_t unknown070[0x8];
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x198)
class CombatBehaviorThread
{
public:
    uint8_t unknown000[0x158];
    CombatBehaviorController* pController; // 158
    uint8_t unknown160[0x198 - 0x160];
};

// the current combat behaviour thread (src: PDB 1.10.155, CombatBehaviorController::pCurrentThread), a
// thread-local global read through its placeholder
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (class, bases, the member at its offset, the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xb8 - 0x30];
    TESObjectCELL* pParentCell; // b8
    OBJ_REFR data;              // c0
    uint8_t unknown0f0[0x110 - 0xf0];
};

// src: PDB 1.10.155 (class, the first base, IsPointInAimCone with its parameters, the size 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afFOV) const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class)
class CombatTargetLocation
{
};

// src: PDB 1.10.155 (class, CalculateDistanceSquared with its parameters)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// the aim cone in degrees (src: PDB 1.10.155, the global DEG_60), read through its placeholder
extern const float DEG_60_f;

// src: PDB 1.10.155 (class, the member, the size 0x8)
class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStalk() const;

    NiPointer<CombatTargetLocation> spTargetLocation; // 00
};

// src: PC_PDB_2019 0x141117180
bool CombatBehaviorContextFlankingMovement::CheckShouldStalk() const
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    if (spattacker.pObject->IsPointInAimCone(sptarget.pObject->data.Location, DEG_60_f))
    {
        float fStalkRange = fCombatFlankingStalkRange.uValue.f;
        bResult = CombatUtilities::CalculateDistanceSquared(spattacker.pObject, sptarget.pObject) <
            (fStalkRange + CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->fMaxRange) *
            (fStalkRange + CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->fMaxRange);
    }
    return bResult;
}
}   // namespace f4m_141117180

// @f4 0x141117360
// CombatBehaviorContextFlankingMovement::CheckShouldStop   combatbehaviorflankingmovement.cpp:138
namespace f4m_141117370 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool GetMoving() const;
	const NiPoint3& GetPosition() const { return data.location; }

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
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

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};


extern const float DAT_142c48d60;

class CombatTargetLocation
{
public:
	bool CheckAngle(const NiPoint3& arTargetPos, const NiPoint3& arAttackerPos, float afAngle) const;
};

class CombatTargetMapUtilities
{
public:
	static bool ReserveCurrentLocation(Actor* apAttacker, Actor* apTarget, NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};

// src: PC_PDB_2019 0x141117370
bool CombatBehaviorContextFlankingMovement::CheckShouldStop(float afDistance)
{
	bool bResult = false;
	if (spTargetLocation)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
		if (!sptarget.pPointer->GetMoving() && !(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pPointer) >= afDistance * afDistance))
		{
			if (spTargetLocation->CheckAngle(sptarget.pPointer->GetPosition(), spattacker.pPointer->GetPosition(), DAT_142c48d60))
				bResult = true;
			else if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pPointer, sptarget.pPointer, spTargetLocation))
				bResult = true;
		}
	}
	return bResult;
}
}   // namespace f4m_141117370

// @f4 0x141117590
// CombatBehaviorContextFlankingMovement::CheckShouldDistract   combatbehaviorflankingmovement.cpp:159
namespace f4m_1411175a0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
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
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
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
class Actor;
class CombatGroup {
public:
  char groupState[0x30];
  unsigned int uiMemberCount;
};
extern Actor *CombatGroup_FindMemberEngagingActor(const CombatGroup *self, Actor *apTarget,
                            Actor *apIgnoreMember) throw();
class CombatBehaviorController;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x20];
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
class CombatUtilities {
public:
  static bool IsActorFightingTarget(Actor *apActor, Actor *apTarget) throw();
};
class CombatAIFormulas {
public:
  static float CalcDistractChance(Actor *apActor, Actor *apTarget) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatTargetLocation;
class CombatBehaviorContextFlankingMovement {
public:
  NiPointer<CombatTargetLocation> spTargetLocation;
  bool CheckShouldDistract() const;
};
// src: PC_PDB_2019 0x1411175a0
bool CombatBehaviorContextFlankingMovement::CheckShouldDistract() const {
  bool distract = false;
  CombatController *c = CurrentController();
  CombatGroup *group = c->pCombatGroup;
  if (group->uiMemberCount > 1) {
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    if (CombatUtilities::IsActorFightingTarget(sptarget.actor, spattacker.actor) &&
        CombatGroup_FindMemberEngagingActor(group, sptarget.actor, spattacker.actor))
      distract = CombatAIFormulas::CalcDistractChance(spattacker.actor, sptarget.actor) >=
                 BSRandom::Float0To1();
  }
  return distract;
}
}   // namespace f4m_1411175a0

// @f4 0x141117840
// CombatBehaviorFlank::Enter   combatbehaviorflankingmovement.cpp:798
namespace f4m_141117850 {
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The engine's global allocation and deallocation, written inline over the memory manager.
// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
// src: PC_PDB_2019 0x140003110
inline void operator delete(void* pointer) { MemoryManager::Instance().Deallocate(pointer, false); }

class HandleManager;
class BSPathingAvoidNode;
class CombatPath;
class CombatTargetLocationSearch;
class CombatFlankingSearchData;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // BSUntypedPointerHandle<21, 5>::hNull
extern float AITimer_fTimer;
extern float DAT_14371f820;
extern float DAT_14371f838;
extern float DAT_142c4b1f4;
extern uint8_t DAT_14374dd40[];

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t unknown008[0x18];
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << IndexBits) - 1,
		AGE_MASK = ((1 << AgeBits) - 1) << IndexBits,
		IN_USE_BIT = 1 << (IndexBits + AgeBits)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	unsigned int QAge() const { return iBits & AGE_MASK; }

	unsigned int iBits;
};

struct BSHandleEntry
{
	BSUntypedPointerHandle<21, 5> hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class PointerType, class HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& arHandle) : hUntyped(arHandle.hUntyped) {}
	BSPointerHandle(const HandleType& ahHandle) : hUntyped(ahHandle) {}
	operator bool() const { return hUntyped.iBits != 0; }

	HandleType hUntyped;
};

template <class HandleType, class ManagerType>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<HandleType>& arHandle, NiPointer<HandleType>& arSmartPointerOut)
	{
		const unsigned int uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const unsigned int uiIndex = uiBits & BSUntypedPointerHandle<21, 5>::INDEX_MASK;
			const unsigned int uiAge = uiBits & BSUntypedPointerHandle<21, 5>::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<HandleType*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || (static_cast<BSHandleRefObject*>(static_cast<HandleType*>(arSmartPointerOut))->m_uiRefCount >> 11) != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached pointer, or (when there is none) the handle to resolve.
template <class ActorType>
struct CombatHandlePtrProxy
{
	CombatHandlePtrProxy(ActorType* apPointer, const BSUntypedPointerHandle<21, 5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}

	ActorType* pPointer;
	BSPointerHandle<ActorType> hHandle;
};

template <class ActorType>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<ActorType>& arProxy)
	{
		if (arProxy.hHandle)
		{
			BSPointerHandleManagerInterface<ActorType, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = arProxy.pPointer;
	}

	NiPointer<ActorType> spPointer;
	ActorType* pPointer;
};

class CombatState
{
public:
	uint8_t unknown000[0x22];
	bool unknown022;
};

class CombatInventory
{
public:
	uint8_t unknown000[0x1b4];
	float unknown1b4;
};

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return CombatHandlePtrProxy<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

	uint8_t unknown000[0x48];
	CombatState* pCombatState;
	CombatInventory* pCombatInventory;
	uint8_t unknown058[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t unknown070[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
	uint8_t unknown000[0x68];
	CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t unknown000[0x158];
	CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatAIFormulas
{
public:
	static float CalcFlankDistance(Actor* apAttacker, Actor* apTarget);
};

template <class FlagInteger>
class CombatFlagsT
{
public:
	CombatFlagsT() : flags(0) {}
	CombatFlagsT(FlagInteger aFlags) : flags(aFlags) {}

	FlagInteger flags;
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
	CombatTargetLocationSearch(Actor* apAttacker, Actor* apTarget, float afDistance);
	virtual void DeleteThis();   // Q14: redeclared public so that the reference-count policy below can call it; a reconstruction, the access path of the original is not known

	uint8_t unknown010[0x78 - 0x10];
};

class CombatTargetLocationSearchResult : public NiRefObject
{
public:
	CombatTargetLocationSearchResult(CombatTargetLocationSearch* apSearch);

	uint8_t unknown010[0x20 - 0x10];
};

class CombatFlankingSearchData : public NiRefObject
{
public:
	CombatFlankingSearchData(float afFlankDistance, float afDistance);
	virtual void DeleteThis();   // Q14: redeclared public so that the reference-count policy below can call it; a reconstruction, the access path of the original is not known

	float unknown010[0x60 / 4 - 4];
};

class CombatPathDestinationActor
{
public:
	CombatPathDestinationActor(Actor* apActor, float afHeight);

	uint8_t unknown000[0x38];
	float fHeight;
	uint32_t unknown03c;
};

class CombatPathController : public NiRefObject
{
public:
	virtual ~CombatPathController();                                        // slot 0
	virtual unsigned int GetObjectType() const = 0;                         // slot 2
	virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;               // slot 3
	virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                     // slot 4
	virtual void Init(CombatPath* apPath);                                  // slot 5
	virtual void Start(CombatPath* apPath);                                 // slot 6
	virtual void Update(CombatPath* apPath) = 0;                            // slot 7
	virtual void Finish(CombatPath* apPath);                                // slot 8
	virtual void Fail(CombatPath* apPath);                                  // slot 9
	virtual void Shutdown(CombatPath* apPath);                              // slot 10

	NiPointer<CombatPathController> spNextController;
};

class CombatRange
{
public:
	CombatRange(float afMin, float afMax) : fMin(afMin), fMax(afMax) {}

	float fMin;
	float fMax;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
	CombatApproachTargetPathController(BSPointerHandle<Actor> ahTarget, float afDistance, float afTolerance)
		: hTarget(ahTarget), unknown01c(afDistance), unknown020(afDistance + afTolerance), unknown024(FLT_MAX), unknown028(5), unknown02c(-FLT_MAX), unknown030(-FLT_MAX), unknown034(0)
	{
	}

	unsigned int GetObjectType() const;
	void Update(CombatPath* apPath);

	BSPointerHandle<Actor> hTarget;
	float unknown01c;
	float unknown020;
	float unknown024;
	int unknown028;
	float unknown02c;
	float unknown030;
	uint32_t unknown034;
};

class CombatPath : public NiRefObject
{
public:
	virtual ~CombatPath();                                                  // slot 0
	virtual unsigned int GetObjectType() const = 0;                         // slot 2
	virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;               // slot 3
	virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                     // slot 4
	virtual void Update();                                                  // slot 5
	virtual void Queue();                                                   // slot 6
	virtual void Start();                                                   // slot 7

	void AddPathController(CombatPathController* apController);
	void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

class BSPathingAvoidNode
{
public:
	NiPoint3 Point1;
	NiPoint3 Point2;
	float fRadius;
	float fCost;
	unsigned int eType;
};

class CombatPathingRequest
{
public:
	virtual ~CombatPathingRequest();

	long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T*& arpPtr)
	{
		if (_InterlockedDecrement(&arpPtr->uiRefCount) == 0)
			delete arpPtr;
	}
};

template <class T>
struct BSTSmartPointerGamebryoRefCount
{
	static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
	static void Release(T*& arpPtr)
	{
		if (_InterlockedDecrement(reinterpret_cast<long*>(&arpPtr->m_uiRefCount)) == 0)
			arpPtr->DeleteThis();
	}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
			RefManager<T>::Acquire(pObject);
	}
	~BSTSmartPointer()
	{
		if (pObject)
			RefManager<T>::Release(pObject);
	}

	T* pObject;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

template <class Request>
class CombatPathRequest
{
public:
	BSTSmartPointer<CombatPathingRequest> spRequest;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> >
{
public:
	CombatPathRequestGeneric(const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy)
		: GoalData(arGoalPolicy), SearchData(arSearchPolicy)
	{
	}

	GoalPolicy GoalData;
	SearchPolicy SearchData;
};

class CombatPathUtilities
{
public:
	// @f4-second-body 0x14111ed90
	template <class GoalPolicy, class SearchPolicy, class Destination>
	static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy, const Destination& arDestination, CombatFlagsT<__int64> aFlags)
	{
		return CreateCombatPath(apActor, CombatPathRequestGeneric<GoalPolicy, SearchPolicy>(arGoalPolicy, arSearchPolicy), arDestination, aFlags);
	}

protected:
	template <class Request, class Destination>
	static CombatPath* CreateCombatPath(Actor* apActor, const Request& arRequest, const Destination& arDestination, CombatFlagsT<__int64> aFlags);

public:

	static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afRadius);
};

class CombatAimController : public NiRefObject
{
public:
	enum PRIORITY
	{
	};

	virtual ~CombatAimController();                                         // slot 0
	virtual void unknownVirtual010();                                              // slot 2
	virtual void unknownVirtual018();                                              // slot 3
	virtual void unknownVirtual020();                                              // slot 4
	virtual void unknownVirtual028();                                              // slot 5
	virtual void unknownVirtual030();                                              // slot 6
	virtual void unknownVirtual038();                                              // slot 7
	virtual void unknownVirtual040();                                              // slot 8
	virtual void unknownVirtual048();                                              // slot 9
	virtual void unknownVirtual050();                                              // slot 10
	virtual void unknownVirtual058();                                              // slot 11
	virtual void unknownVirtual060();                                              // slot 12
	virtual void Update();                                                  // slot 13

	void SetUpdateTimer(float afTime, float afInterval)
	{
		unknown038 = afTime;
		unknown03c = afInterval;
	}

	void CheckUpdate()
	{
		if (AITimer_fTimer - unknown038 >= unknown03c && QUpdateAllowed())
			Update();
	}

	bool QFlag(int aiFlag) const { return ((unknown034 >> aiFlag) & 1) != 0; }
	bool QUpdateAllowed() const { return !QFlag(1); }

	uint8_t unknown010[0x34 - 0x10];
	uint32_t unknown034;
	float unknown038;
	float unknown03c;
};

class CombatDisableAimController : public CombatAimController
{
public:
	CombatDisableAimController(CombatController* apController, PRIORITY aePriority, CombatFlagsT<int> aFlags);
};

template <class TupleFirst, class TupleSecond>
struct BSTTuple
{
	TupleFirst first;
	TupleSecond second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class HashKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class EntryKey, class EntryValue, class EntryStorage>
struct BSTScatterTableEntry
{
};

template <class AllocatorEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TraitsKey, class TraitsValue, class TraitsStorage, class TraitsHashPolicy, class TraitsAllocator, int TableSizeValue>
struct BSTScatterTableTraits
{
};

template <class MapKey, class MapValue, class MapTable>
class BSTHashMap;

template <class ScatterTraits>
class BSTScatterTableBase
{
public:
	BSTScatterTableBase()
		: unknown004(0), unknown008(0), unknown00c(0), unknown010((uint8_t*)DAT_14374dd40), unknown020(0)
	{
	}

protected:
	~BSTScatterTableBase();

	template <class MapKey, class MapValue, class MapTable>
	friend class BSTHashMap;

public:
	uint32_t unknown000;
	uint32_t unknown004;
	uint32_t unknown008;
	uint32_t unknown00c;
	uint8_t* unknown010;
	uint64_t unknown018;
	uint64_t unknown020;
};

template <class MapKey, class MapValue, class MapTable>
class BSTHashMap
{
public:
	uint64_t unknown000;
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage> >, 8> > ScatterTable;
};

struct CombatPathingGoalData
{
	uint64_t unknown000;
	uint16_t unknown008;
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
	CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch* apSearch)
		: unknown000(0), spTargetLocationSearch(apSearch)
	{
	}

	uint64_t unknown000;
	CombatPathingGoalData unknown008;
	NiPoint3 TargetLocation;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
	CombatPathingGoalPolicyFlank(CombatFlankingSearchData* apSearchData, CombatTargetLocationSearch* apSearch)
		: CombatPathingGoalPolicyFindTargetLocation(apSearch), spSearchData(apSearchData)
	{
	}

	NiPointer<CombatFlankingSearchData> spSearchData;
};

class CombatNavmeshSearch;

class CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicy() : pSearch(0) {}

	CombatNavmeshSearch* pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicyStandard()
		: pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false)
	{
	}

	CombatPathingRequest* pRequest;
	bool bBackwardSearch;
	bool bLargeActor;
	bool bCanWalk;
	bool bCanSwim;
	bool bCanFloat;
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard
{
public:
	CombatPathingSearchPolicyFlank(CombatFlankingSearchData* apSearchData, CombatTargetLocationSearch* apSearch)
		: spSearchData(apSearchData), spTargetLocationSearch(apSearch)
	{
	}

	CombatPathingSearchPolicyFlank(const CombatPathingSearchPolicyFlank& arOther);

	BSTSmartPointer<CombatFlankingSearchData, BSTSmartPointerGamebryoRefCount> spSearchData;
	BSTSmartPointer<CombatTargetLocationSearch, BSTSmartPointerGamebryoRefCount> spTargetLocationSearch;
	BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage> >, 8> > NodeMap;
};

class CombatBehaviorContextFlankingMovement
{
};

template <class ContextType>
class CombatBehaviorContextAction
{
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// src: PC_PDB_2019 0x141117850
void CombatBehaviorFlank::Enter()
{
	if (CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->unknown022)
	{
		CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
		CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
		float fDistance = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->unknown1b4;   // read back after calls; with this local 1585 bytes, without it 1649 bytes on the final text
		float fFlankDistance = CombatAIFormulas::CalcFlankDistance(spattacker.pPointer, sptarget.pPointer) + fDistance;
		spTargetLocationSearch = new CombatTargetLocationSearch(spattacker.pPointer, sptarget.pPointer, fDistance);
		spTargetLocationSearchResult = new CombatTargetLocationSearchResult(spTargetLocationSearch);
		NiPointer<CombatFlankingSearchData> spSearchData = new CombatFlankingSearchData(fFlankDistance, fDistance);
		CombatPathDestinationActor destination(sptarget.pPointer, fDistance);
		CombatPathingGoalPolicyFlank goalPolicy(spSearchData, spTargetLocationSearch);
		CombatPathingSearchPolicyFlank searchPolicy(spSearchData, spTargetLocationSearch);
		spPath = CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank, CombatPathDestinationActor>(spattacker.pPointer, goalPolicy, searchPolicy, destination, 0xd0004);
		spPath->AddPathController(new CombatApproachTargetPathController(CombatBehaviorController_pCurrentThread->pController->pCombatController->hTarget, fDistance, DAT_14371f838));
		spPath->AddAvoidNode(CombatPathUtilities::CreateActorAvoidNode(*sptarget.pPointer, DAT_142c4b1f4));
		spPath->Start();
		spAimController = new CombatDisableAimController(CombatBehaviorController_pCurrentThread->pController->pCombatController, static_cast<CombatAimController::PRIORITY>(5), 0xc0000000);
		spAimController->SetUpdateTimer(AITimer_fTimer, DAT_14371f820);
		spAimController->CheckUpdate();
	}
	else
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_141117850

// @f4 0x141117e90
// CombatBehaviorFlank::Update   combatbehaviorflankingmovement.cpp:829
namespace f4m_141117ea0 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESObjectREFR : public TESForm
{
};

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsMeleeAttacking() const;
	bool Actor_IsStartingMeleeAttack() const;   // Actor::IsMidMeleeAttack (unbound in the map)
	bool IsMovementAnimationDriven() const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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
	NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class RefCounted : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

class CombatTargetLocation : public RefCounted
{
};


class CombatObjectBase
{
public:
	static uint32_t GenerateClassType(const char* apName);
};

extern uint32_t DAT_145ad9020;
extern uint32_t DAT_145ad9024;

class CombatPathController
{
public:
	uint8_t pad00[0x34];
	uint8_t ucFlags;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
	static uint32_t GetClassType()
	{
		if (!(DAT_145ad9024 & 1))
		{
			DAT_145ad9024 |= 1;
			DAT_145ad9020 = CombatObjectBase::GenerateClassType("CombatApproachTargetPathController");
		}
		return DAT_145ad9020;
	}
};

class CombatPath : public RefCounted
{
public:
	enum PATH_STATE
	{
		PATH_STATE_FAILED = 6
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();

	void Stop();
	CombatPathController* GetPathController(uint32_t auiType) const;
	template <class T> T* GetPathController() const { return static_cast<T*>(GetPathController(T::GetClassType())); }
	bool IsActive() const { return eState >= 1 && eState <= 4; }

	uint32_t unk10;
	PATH_STATE eState;
	uint32_t eRequestState;
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatBehavior
{
protected:
	bool CheckTargetChanged();
};

class CombatTargetLocationSearch : public RefCounted
{
public:
	uint8_t pad10[0x60 - 0x10];
	float fStopDistance;
};

class CombatDisableAimController : public RefCounted
{
};

class CombatTargetLocationSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

template <class T>
class CombatBehaviorContextAction : public CombatBehavior
{
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
	void Update();
	static __forceinline void SetLocation(CombatTargetLocation* p) { CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextFlankingMovement>()->spTargetLocation = p; }
	static __forceinline bool GetShouldStop(float f) { CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread; uint32_t i = pThread->kCurrentObject.uiIndex; return pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextFlankingMovement>(i)->CheckShouldStop(f); }

	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// src: PC_PDB_2019 0x141117ea0
void CombatBehaviorFlank::Update()
{
	spPath->Update();
	NiPointer<CombatTargetLocation> sptargetLocation;
	if ((spPath->eRequestState == 1 || spPath->eRequestState == 7)
		&& !(spPath->eState == 1 || spPath->eState == 3 || spPath->eState == 7 || spPath->eState == 9)
		&& spTargetLocationSearchResult->GetResult(sptargetLocation))
	{
		SetLocation(sptargetLocation);
	}
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (spPath->IsActive() && (spPath->GetPathController<CombatApproachTargetPathController>()->ucFlags & 1)
		&& GetShouldStop(spTargetLocationSearch->fStopDistance))
	{
		spPath->Stop();
	}
	else if (spPath->IsActive() && spattacker.pPointer->IsMeleeAttacking() && !spattacker.pPointer->Actor_IsStartingMeleeAttack() && spattacker.pPointer->IsMovementAnimationDriven())
	{
		spPath->Stop();
	}
	if (spPath->eState == CombatPath::PATH_STATE_FAILED)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
	else if (!spPath->IsActive() || CheckTargetChanged())
	{
		CombatBehaviorController_pCurrentThread->Ascend();
	}
}
}   // namespace f4m_141117ea0

// @f4 0x141118860
// CombatBehaviorChase::Update   combatbehaviorflankingmovement.cpp:920
namespace f4m_141118870 {
class Actor;
class BSPathingLocation;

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
    __forceinline NiPointer& operator=(T* apObject)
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
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearchResult
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& aspLocation);
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 kLocation;
    void* pWorldSpace;
};

class CombatPathDestination
{
public:
    char pad000[0x58];
    char kPathingLocation[0x30];   // 58

    const BSPathingLocation& GetPathingLocation() const { return *reinterpret_cast<const BSPathingLocation*>(kPathingLocation); }
};

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

class CombatPathController
{
public:
    char pad000[0x34];
    uint8_t ucFlags;   // 34
};

extern unsigned int DAT_145ad9020;
extern unsigned int DAT_145ad9024;
extern const char DAT_142d69ad0[35];

class CombatApproachTargetPathController
{
public:
    // The class type is generated once, on first use.
    static unsigned int GetObjectClassType()
    {
        if (!(DAT_145ad9024 & 1))
        {
            DAT_145ad9024 |= 1;
            DAT_145ad9020 = CombatObjectBase::GenerateClassType(DAT_142d69ad0);
        }
        return DAT_145ad9020;
    }
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void CombatPath_v01();
    virtual void CombatPath_v02();
    virtual void CombatPath_v03();
    virtual void CombatPath_v04();
    virtual void Update();   // 28
    virtual void CombatPath_v06();
    virtual void CombatPath_v07();
    virtual void CombatPath_v08();
    virtual void CombatPath_v09();
    virtual void CombatPath_v0a();
    virtual void CombatPath_v0b();
    virtual void CombatPath_v0c();
    virtual void CombatPath_v0d();
    virtual void CombatPath_v0e();
    virtual void CombatPath_v0f();
    virtual void CombatPath_v10();
    virtual const CombatPathDestination* GetDestination() const;   // 88

    CombatPathController* GetPathController(unsigned int auiClassType) const;
    void Stop();

    bool IsPathing() const { return iPathState >= 1 && iPathState <= 4; }

    char pad008[0xc];
    int iPathState;   // 14
    int iRequestState;   // 18
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, bool abFlag);
};

class CombatGroup
{
public:
    char pad000[0x48];
    CombatState* pCombatState;   // 48
};

class CombatController
{
public:
    char pad000[0x68];
    CombatGroup* pCombatGroup;   // 68
};

struct CombatBehaviorStackFrame
{
    void* pNode;
    uint32_t uiContextOffset;
};

struct CombatBehaviorStack
{
    char* pBuffer;
    uint64_t uiBufferSize;
    uint32_t uiFrameCapacity;
    uint32_t uiFrameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (uiFrameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&pFrames) : pFrames;
    }

    CombatBehaviorStackFrame* pFrames;
};

struct CombatBehaviorFrameRef
{
    CombatBehaviorStack* pStack;
    uint32_t uiFrameIndex;

    __forceinline void* GetContext() const
    {
        return pStack->pBuffer + pStack->GetFrames()[uiFrameIndex].uiContextOffset;
    }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    char pad000[0x128];
    CombatBehaviorFrameRef kCurrentFrame;   // 128
    char pad138[0x158 - 0x138];
    CombatController* pCombatController;   // 158

    __forceinline void* GetContext()
    {
        CombatBehaviorFrameRef frame = kCurrentFrame;
        return frame.pStack->pBuffer + frame.pStack->GetFrames()[frame.uiFrameIndex].uiContextOffset;
    }

};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStop(float afDistance);

    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatBehavior
{
protected:
    bool CheckTargetChanged();
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehavior
{
public:
    __forceinline static Context* GetContext() { return static_cast<Context*>(CombatBehaviorController_pCurrentThread->GetContext()); }
};


struct CombatBehaviorChaseData
{
    char pad000[0x60];
    float fDistance;   // 60
    char pad064[4];
    int iMode;   // 68
};

class CombatBehaviorChase : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
    void Update();


    CombatPath* pPath;
    CombatBehaviorChaseData* pData;
    CombatTargetLocationSearchResult* pSearchResult;
    void* pUnk18;
};

// src: PC_PDB_2019
void CombatBehaviorChase::Update()
{
    pPath->Update();

    NiPointer<CombatTargetLocation> sptargetLocation;
    if (pPath->iRequestState == 1 || pPath->iRequestState == 7)
    {
        int istate = pPath->iPathState;
        if (istate != 1 && istate != 3 && istate != 7 && istate != 9 && pSearchResult->GetResult(sptargetLocation))
        {
            CombatTargetLocation* plocation = sptargetLocation;
            GetContext()->spTargetLocation = plocation;
        }
    }

    CombatPath* ppath = pPath;
    if (ppath->IsPathing() && (ppath->GetPathController(CombatApproachTargetPathController::GetObjectClassType())->ucFlags & 1))
    {
        float fdistance = pData->fDistance;
        if (GetContext()->CheckShouldStop(fdistance))
            pPath->Stop();
    }

    if (pPath->iPathState == 6)
    {
        if (pData->iMode != 2)
        {
            BGSWorldLocation location(pPath->GetDestination()->GetPathingLocation());
            CombatBehaviorController_pCurrentThread->pCombatController->pCombatGroup->pCombatState->ModifyUnreachableTargetDistance(0, location, pData->fDistance, true);
        }
        CombatBehaviorThread* pthread = CombatBehaviorController_pCurrentThread;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
    else if (!pPath->IsPathing() || CheckTargetChanged())
    {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace f4m_141118870

// @f4 0x141118c00
// CombatBehaviorStalk::Enter   combatbehaviorflankingmovement.cpp:981
namespace f4m_141118c10 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    unsigned int m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : int;
// Current AI time in seconds (name is a guess).
extern float AITimer_fTimer;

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

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

// A countdown measured on the AI clock (member names are guesses).
struct AITimer
{
    float fStartTime;  // +00
    float fDuration;   // +04

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    bool IsExpired() const
    {
        return AITimer_fTimer - fStartTime >= fDuration;
    }
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    bool UpdateStance();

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
    NiPointer<Actor> spCachedTarget;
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
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)

    // Accessor name is a guess.
    bool IsFlagClear(T aFlag) const { return (Flags & aFlag) == 0; }
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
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
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatAimControllerBase : public NiRefObject
{
};


class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class TESObjectREFR;

// Layout from the 2019 symbols.
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int;

    virtual void UnknownVirtual10();  // placeholder slots, not called here
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual bool CheckAim(float afTime);
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void Update();  // name is a guess (slot +68)

    CombatController* pCombatController;              // +10
    NiPoint3 AimLocation;                             // +18
    BSPointerHandle<TESObjectREFR> hTarget;           // +24
    PRIORITY ePriority;                               // +28
    PRIORITY eCurrentPriority;                        // +2C
    unsigned int uiOwnerID;                           // +30
    CombatFlagsT<int> Flags;                          // +34
    AITimer UpdateTimer;                              // +38
};

class CombatTrackTargetAimController : public CombatAimController
{
public:
    CombatTrackTargetAimController(CombatController* apCombatController, PRIORITY aePriority, float afUnknown,
                                   bool abUnknown);

    float fUnknown40;  // +40 meaning unknown (set from the constructor's float)
    bool bUnknown44;   // +44 meaning unknown (set from the constructor's bool)
};

float CombatAIFormulas_CalcStalkTime(Actor* apAttacker);  // CombatAIFormulas::CalcChargeDistance

class CombatPath;
class CombatBehaviorContextFlankingMovement
{
};

template <class Context>
class CombatBehaviorContextAction
{
};

class CombatBehaviorStalk : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                // +00
    AITimer StalkTimer;                                          // +08
    NiPointer<CombatTrackTargetAimController> spAimController;   // +10
};

// src: PC_PDB_2019 0x141118c10
void CombatBehaviorStalk::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    StalkTimer.Start(CombatAIFormulas_CalcStalkTime(spattacker.pPointer));
    CombatBehaviorController_pCurrentThread->pController->pCombatController->UpdateStance();
    spAimController = new CombatTrackTargetAimController(CombatBehaviorController_pCurrentThread->pController->pCombatController,
                                                         static_cast<CombatAimController::PRIORITY>(2), 768.0f, false);  // priority 2: name unknown
    if (spAimController->UpdateTimer.IsExpired() && spAimController->Flags.IsFlagClear(2))
        spAimController->Update();
}
}   // namespace f4m_141118c10

// @f4 0x14111e2c0
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistra   combatpathbuilder.inl:53
namespace f4m_14111e2d0 {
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
class CombatPathingGoalPolicyDistract {};
// src: RTTI
class CombatPathingSearchPolicyDistract {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>* CombatPathBuilderUtilities_CreateBuilder(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e2d0

// @f4 0x14111e3c0
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>   combatpathbuilder.inl:53
namespace f4m_14111e3d0 {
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
class CombatPathingGoalPolicyFlank {};
// src: RTTI
class CombatPathingSearchPolicyFlank {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>* CombatPathBuilderUtilities_CreateBuilder_2(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e3d0

// @f4 0x14111e4c0
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPoli   combatpathbuilder.inl:53
namespace f4m_14111e4d0 {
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
class CombatPathingGoalPolicyFlankDistant {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_3(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace f4m_14111e4d0

// @f4 0x14111ec60
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract,CombatPathDestinationActor>   combatpathutilities.inl:19
namespace f4m_14111ec70 {
struct Flags_14111ec70 {
    int64_t val;
};

struct RefObj_14111ec70 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14111ec70 {
    RefObj_14111ec70* ptr;
    SmartPtr_14111ec70() : ptr(0) {}
    ~SmartPtr_14111ec70() {
        RefObj_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2_14111ec70 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14111ec70 {
    RefObj2_14111ec70* ptr;
    SmartPtr2_14111ec70(const SmartPtr2_14111ec70& o) : ptr(o.ptr) {
        RefObj2_14111ec70* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_14111ec70() {
        RefObj2_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14111ec70 {
    RefObj2_14111ec70* ptr;
    RawSmartPtr2_14111ec70() {}
    ~RawSmartPtr2_14111ec70() {
        RefObj2_14111ec70* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14111ec70 {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags_14111ec70() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd_14111ec70 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14111ec70 flags;
    SearchStd_14111ec70() : u00(0), u08(0), flags() {}
    SearchStd_14111ec70(const SearchStd_14111ec70& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14111ec70 {
};

struct Scatter_14111ec70;
extern "C" void BSTScatterTableBase_dtor(Scatter_14111ec70* self);
struct Scatter_14111ec70 {
    uint64_t d[5];
    Scatter_14111ec70() {}
    ~Scatter_14111ec70() { BSTScatterTableBase_dtor(this); }
};
struct SearchFlank_14111ec70;
extern "C" void CombatPathingSearchPolicyFlank_ctor(SearchFlank_14111ec70* dst, const SearchFlank_14111ec70& src);
struct SearchFlank_14111ec70 {
    uint64_t u00, u08, u10;
    RawSmartPtr2_14111ec70 sp18;
    RawSmartPtr2_14111ec70 sp20;
    uint64_t u28;
    Scatter_14111ec70 tbl;
    SearchFlank_14111ec70(const SearchFlank_14111ec70& o) { CombatPathingSearchPolicyFlank_ctor(this, o); }
};
struct GoalBase_14111ec70 {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase_14111ec70(const GoalBase_14111ec70& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct Goal_14111ec70 : GoalBase_14111ec70 {
    float f18, f1c, f20;
    SmartPtr2_14111ec70 sp28;
    Goal_14111ec70(const Goal_14111ec70& o) : GoalBase_14111ec70(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28) {}
};
struct Req_14111ec70 {
    SmartPtr_14111ec70 sp;
    Goal_14111ec70 goal;
    SearchFlank_14111ec70 search;
    Req_14111ec70(const Goal_14111ec70& g, const SearchFlank_14111ec70& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath(void* actor, const Req_14111ec70& req, const void* dest, Flags_14111ec70 flags);
// src: PC_PDB_2019 0x14111ec70
void* CombatPathUtilities_CreateGenericPath(void* actor, const Goal_14111ec70& goal, const SearchFlank_14111ec70& search, const void* dest, Flags_14111ec70 flags) {
    Req_14111ec70 req(goal, search);
    return CombatPathUtilities_CreateCombatPath(actor, req, dest, flags);
}
}   // namespace f4m_14111ec70

// @f4 0x14111ed80
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank,CombatPathDestinationActor>   combatpathutilities.inl:19
namespace f4m_14111ed90 {
struct Flags_14111ed90 {
    int64_t val;
};

struct RefObj_14111ed90 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14111ed90 {
    RefObj_14111ed90* ptr;
    SmartPtr_14111ed90() : ptr(0) {}
    ~SmartPtr_14111ed90() {
        RefObj_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct RefObj2_14111ed90 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14111ed90 {
    RefObj2_14111ed90* ptr;
    SmartPtr2_14111ed90(const SmartPtr2_14111ed90& o) : ptr(o.ptr) {
        RefObj2_14111ed90* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2_14111ed90() {
        RefObj2_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14111ed90 {
    RefObj2_14111ed90* ptr;
    RawSmartPtr2_14111ed90() {}
    ~RawSmartPtr2_14111ed90() {
        RefObj2_14111ed90* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14111ed90 {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags_14111ed90() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd_14111ed90 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14111ed90 flags;
    SearchStd_14111ed90() : u00(0), u08(0), flags() {}
    SearchStd_14111ed90(const SearchStd_14111ed90& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14111ed90 {
};

struct Scatter_14111ed90;
extern "C" void BSTScatterTableBase_dtor(Scatter_14111ed90* self);
struct Scatter_14111ed90 {
    uint64_t d[5];
    Scatter_14111ed90() {}
    ~Scatter_14111ed90() { BSTScatterTableBase_dtor(this); }
};
struct SearchFlank_14111ed90;
extern "C" void CombatPathingSearchPolicyFlank_ctor(SearchFlank_14111ed90* dst, const SearchFlank_14111ed90& src);
struct SearchFlank_14111ed90 {
    uint64_t u00, u08, u10;
    RawSmartPtr2_14111ed90 sp18;
    RawSmartPtr2_14111ed90 sp20;
    uint64_t u28;
    Scatter_14111ed90 tbl;
    SearchFlank_14111ed90(const SearchFlank_14111ed90& o) { CombatPathingSearchPolicyFlank_ctor(this, o); }
};
struct GoalBase_14111ed90 {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase_14111ed90(const GoalBase_14111ed90& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct Goal_14111ed90 : GoalBase_14111ed90 {
    float f18, f1c, f20;
    SmartPtr2_14111ed90 sp28;
    SmartPtr2_14111ed90 sp30;
    Goal_14111ed90(const Goal_14111ed90& o) : GoalBase_14111ed90(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28), sp30(o.sp30) {}
};
struct Req_14111ed90 {
    SmartPtr_14111ed90 sp;
    Goal_14111ed90 goal;
    SearchFlank_14111ed90 search;
    Req_14111ed90(const Goal_14111ed90& g, const SearchFlank_14111ed90& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_2(void* actor, const Req_14111ed90& req, const void* dest, Flags_14111ed90 flags);
// src: PC_PDB_2019 0x14111ed90
void* CombatPathUtilities_CreateGenericPath_2(void* actor, const Goal_14111ed90& goal, const SearchFlank_14111ed90& search, const void* dest, Flags_14111ed90 flags) {
    Req_14111ed90 req(goal, search);
    return CombatPathUtilities_CreateCombatPath_2(actor, req, dest, flags);
}
}   // namespace f4m_14111ed90

// @f4 0x14112b170
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract> >::Build   combatpath.inl:120
namespace f4m_14112b180 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14112b180 {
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

// Owning reference to a Shared_14112b180.
struct SharedRef_14112b180 {
    SharedRef_14112b180(Shared_14112b180* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14112b180()
    {
        if (object)
            object->DecRef();
    }

    Shared_14112b180* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14112b180 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14112b180* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_14112b180* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14112b180 {
    RequestRef_14112b180(Request_14112b180* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14112b180()
    {
        Request_14112b180* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14112b180* request;
};

// The object whose first field the request is made for.
struct Source_14112b180 {
    Shared_14112b180* target;       // 0x00
};

struct Queue_14112b180;
struct Handler_14112b180;

extern Queue_14112b180* DAT_1458ceb18;
extern Handler_14112b180* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_14112b180* queue, const SharedRef_14112b180& target, const RequestRef_14112b180& request);
bool CombatPathManager_SetPath(Handler_14112b180* handler, void* argument, const SharedRef_14112b180& target,
                   const RequestRef_14112b180& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_14112b180* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14112b180 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14112b180

// @f4 0x14112b2e0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank> >::Build   combatpath.inl:120
namespace f4m_14112b2f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14112b2f0 {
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

// Owning reference to a Shared_14112b2f0.
struct SharedRef_14112b2f0 {
    SharedRef_14112b2f0(Shared_14112b2f0* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14112b2f0()
    {
        if (object)
            object->DecRef();
    }

    Shared_14112b2f0* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14112b2f0 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14112b2f0* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_14112b2f0* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14112b2f0 {
    RequestRef_14112b2f0(Request_14112b2f0* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14112b2f0()
    {
        Request_14112b2f0* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14112b2f0* request;
};

// The object whose first field the request is made for.
struct Source_14112b2f0 {
    Shared_14112b2f0* target;       // 0x00
};

struct Queue_14112b2f0;
struct Handler_14112b2f0;

extern Queue_14112b2f0* DAT_1458ceb18;
extern Handler_14112b2f0* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_14112b2f0* queue, const SharedRef_14112b2f0& target, const RequestRef_14112b2f0& request);
bool CombatPathManager_SetPath(Handler_14112b2f0* handler, void* argument, const SharedRef_14112b2f0& target,
                   const RequestRef_14112b2f0& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_2(Source_14112b2f0* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14112b2f0 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14112b2f0

// @f4 0x14112b450
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard> >::Build   combatpath.inl:120
namespace f4m_14112b460 {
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

struct _14112b460_Node {
    long refCount;
};

struct _14112b460_NodePtr {
    _14112b460_Node* ptr;
    _14112b460_NodePtr(_14112b460_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14112b460_NodePtr() {
        _14112b460_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14112b460_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14112b460_RefPtr {
    _14112b460_Ref* ptr;
    _14112b460_RefPtr(_14112b460_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14112b460_RefPtr() {
        _14112b460_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14112b460_RefPtr& a, _14112b460_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14112b460_RefPtr& a, _14112b460_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14112b460(_14112b460_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14112b460_NodePtr node(mem ? (_14112b460_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14112b460

// @f4 0x14112b5c0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_14112b5d0 {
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
}   // namespace f4m_14112b5d0

// @f4 0x14112b6c0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_14112b6d0 {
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

int CombatPathingRequestGeneric_GetClassType_2();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_2(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType_2()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14112b6d0

// @f4 0x14112b7c0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_14112b7d0 {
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

int CombatPathingRequestGeneric_GetClassType_3();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_3(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType_3()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14112b7d0

// @f4 0x14112e2d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Enter   combatbehaviortreenode.inl:260
namespace f4m_14112e2e0 {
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
class CombatBehaviorContextFlankingMovement;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> ContextBlackboard;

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
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextFlankingMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { CombatStaticBlackboard_ctor(); }

    // CombatStaticBlackboard<...FlankingMovement...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* CombatStaticBlackboard_ctor();
};

// The context CombatBehaviorContextFlankingMovement behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorContextFlankingMovement : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextFlankingMovement() : object(0) {}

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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextFlankingMovement) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextFlankingMovement();
    EnterContext(thread, object);
}
}   // namespace f4m_14112e2e0

// @f4 0x1411349c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_1411349d0 {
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

struct SingletonArray_1411367e0 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_1411367e0* GetSingletonArray_1411367e0();
class CombatBehaviorContextFlankingMovement : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatObject> spObj;
    __forceinline CombatBehaviorContextFlankingMovement() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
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

// src: PC_PDB_2019 0x1411349d0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_1411367e0()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextFlankingMovement();
    reinterpret_cast<CombatBehaviorContextFlankingMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1411349d0

// @f4 0x141134d50
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract> >::LoadGame   combatpath.inl:185
namespace f4m_141134d60 {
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
}   // namespace f4m_141134d60

// @f4 0x141134df0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank> >::LoadGame   combatpath.inl:185
namespace f4m_141134e00 {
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
void CombatPathRequest_LoadGame_2(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}
}   // namespace f4m_141134e00

// @f4 0x141134e90
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard> >::LoadGame   combatpath.inl:185
namespace f4m_141134ea0 {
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
void CombatPathRequest_LoadGame_3(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}
}   // namespace f4m_141134ea0

// @f4 0x141135070
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135080 {
class BGSLoadGameBuffer;
class CombatPathManager;
class MemoryManager;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void BSPathingSolution_dtor(void *self);

class BSPathingSolution {
public:
  volatile long refCount;
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      BSPathingSolution_dtor(p);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *DAT_145a5c770;

extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatCoveredPath : public CombatPath {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 0x10];
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char sharedData[0xb8 - 0x78];
  int eInternalState;
  char sharedTail[0xd0 - 0xbc];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = CombatObjectT_Load(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135080
template <>
void CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatCoveredPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135080

// @f4 0x141135560
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135570 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class BGSLoadGameBuffer;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};
class CombatObject : public NiRefObject {};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;
};

extern void BSPathingSolution_dtor(void* self);
class BSPathingSolution {
public:
    volatile long uiRefCount;
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0) pOld->DeleteThis();
        }
        return *this;
    }
};

class BSTSmartPointerRequest {
public:
    BSPathingRequest* m_pObject;
    BSTSmartPointerRequest(BSPathingRequest* p) : m_pObject(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointerRequest() {
        BSPathingRequest* p = m_pObject;
        if (p) { unsigned n = _InterlockedDecrement(&p->uiRefCount); if (n == 0) delete p; }
    }
};

class BSTSmartPointerSolution {
public:
    BSPathingSolution* m_pObject;
    BSTSmartPointerSolution() : m_pObject(0) {}
    ~BSTSmartPointerSolution() {
        BSPathingSolution* p = m_pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    }
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68();
    virtual void ReadSolution(BSTSmartPointerSolution* aspSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();
    BGSLoadGameBuffer* pBuffer;
    void* pad10;
};

class CombatPath;
class CombatPathManager;
extern CombatPathManager* DAT_145a5c770;
extern bool CombatPathManager_SetPath(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest, const BSTSmartPointerSolution& arspPath);
extern bool CombatPathManager_QueueRequest(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest);
extern void CombatSharedPathT_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathRequest_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern CombatObject* CombatObjectT_Load(BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathingSearchPolicyFlank_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathDestinationActor_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);

struct RequestGeneric {
    char pad[0x30];
    NiPointer<CombatObject> spTarget; // +0x30
    char SearchPolicy[0x90 - 0x38];  // +0x38
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
        CombatPathRequest_LoadGame(this, apLoadGameBuffer);
        spTarget = CombatObjectT_Load(apLoadGameBuffer);
        CombatPathingSearchPolicyFlank_LoadGame(SearchPolicy, apLoadGameBuffer);
    }
};
class CombatPathT {
public:
    virtual ~CombatPathT();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88();
    virtual BSPathingRequest* GetPathingRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad08[0x80 - 0x08];
    int eState;                 // +0x80
    char pad84[0x98 - 0x84];
    char Destination[0xd8 - 0x98];   // +0x98
    RequestGeneric Request;      // +0xd8
};

// src: PC_PDB_2019 0x141135570
void CombatPathT::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatSharedPathT_LoadGame(this, apLoadGameBuffer);
    Request.LoadGame(apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(Destination, apLoadGameBuffer);
    if (eState == 8) {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSTSmartPointerSolution sppath;
        static_cast<BSPathingStreamRead&>(stream).ReadSolution(&sppath);
        CombatPathManager_SetPath(DAT_145a5c770, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()), sppath);
    } else if (eState == 7) {
        CombatPathManager_QueueRequest(DAT_145a5c770, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()));
    }
}
}   // namespace f4m_141135570

// @f4 0x141135a50
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135a60 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BGSLoadGameBuffer;

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *DAT_145a5c770;

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual BSPathingRequest *GetPathingRequest() const;
  char cPathData[0x40 - 0x10];
  int eState;
  char cStateData[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout1[0x40];
};

class CombatPathingSearchPolicyDistract {
public:
  // CombatPathingSearchPolicyDistract::LoadGame (folded with CombatPathingSearchPolicyFlank::LoadGame in the game)
  void CombatPathingSearchPolicyFlank_LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout2[0x18];
};
class CombatPathingGoalPolicyDistract;

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout3[0x30];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.CombatPathingSearchPolicyFlank_LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135a60
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135a60

// @f4 0x141135f30
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135f40 {
class BGSLoadGameBuffer;
class CombatPathManager;
class CombatPath;
class MemoryManager;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void BSPathingSolution_dtor(void *self);

class BSPathingSolution {
public:
  volatile long refCount;
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      BSPathingSolution_dtor(p);
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *DAT_145a5c770;

extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatPath : public CombatObject {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  unsigned int uiPathFlags;
  int eInternalState;
  char pathData[0x40 - 0x18];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = CombatObjectT_Load(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135f40
template <>
void CombatPathT<CombatPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    DAT_145a5c770->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    DAT_145a5c770->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace f4m_141135f40

// @f4 0x141137330
// CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::SaveGame   combatpath.inl:196
namespace f4m_141137340 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;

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
extern "C" void CombatPathingGoalPolicyFindTargetLocation_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatObjectT_Save(BGSSaveGameBuffer* buf, void* ptr);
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

class CombatPathingGoalPolicyFlank {
public:
    uint8_t base[0x30];
    void* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(base, buf);
        CombatObjectT_Save(buf, obj);
    }
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t base[0x18];
    void* obj1;
    void* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        CombatObjectT_Save(buf, obj2);
        CombatObjectT_Save(buf, obj1);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void SaveGame_141137340(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SaveGame_141137340(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_141137340

// @f4 0x1411373f0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::SaveGame   combatpath.inl:196
namespace f4m_141137400 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
    __forceinline void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }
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
extern "C" void CombatPathingGoalPolicyFlankDistant_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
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

class CombatPathingGoalPolicyFlankDistant {};
class CombatPathingSearchPolicyStandard {};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    uint8_t goalPolicy[0x28];
    uint8_t searchPolicy[0x18];

    void SaveGame_141137400(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::SaveGame_141137400(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    CombatPathingGoalPolicyFlankDistant_SaveGame(goalPolicy, buf);
    CombatPathingSearchPolicyStandard_SaveGame(searchPolicy, buf);
}
}   // namespace f4m_141137400

// @f4 0x141139b70
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract> >::Start   combatpath.inl:95
namespace f4m_141139b80 {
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

class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139b80
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141139b80

// @f4 0x141139c50
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank> >::Start   combatpath.inl:95
namespace f4m_141139c60 {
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

class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139c60
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141139c60

// @f4 0x141139d30
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard> >::Start   combatpath.inl:95
namespace f4m_141139d40 {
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

class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139d40
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141139d40
