#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include "Setting.h"
#include <float.h>
#include <type_traits>

// @f4 0x1409b4d70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b4d80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4d80

// @f4 0x1409b4dc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b4dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409b4dd0

// @f4 0x1409b4e10
// CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior   combattacticalutilities.cpp:78
namespace f4m_1409b4e20 {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern float AITimer_fTimer;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    long refCount;   // 0x08
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;

template <class T, class U>
class BSPointerHandle
{
public:
    uint32_t bits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle_1409b4e20;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class AITimer
{
public:
    AITimer() : fStart(AITimer_fTimer), fEnd(3.402823466e+38f) {}
    float fStart;
    float fEnd;
};

class CombatSuppressiveFireBehavior;

template <class T>
class CombatBlackboardKey
{
public:
    int id;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

struct ActorCombat
{
    char pad[0x58];
    CombatBlackboard* pCombatBlackboard;
};

class Actor
{
public:
    ActorHandle_1409b4e20 GetActorHandle() throw();

    char pad[0x328];
    ActorCombat* combat;        // 0x328
};

extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> CombatSuppressiveFireBehaviorKey_f;

// src: RTTI (vtable ??_7CombatSuppressiveFireBehavior@@6B@)
class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    enum TYPE { TYPE_0 };

    CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags);
    virtual ~CombatSuppressiveFireBehavior();

    float tx, ty, tz;           // 0x10
    ActorHandle_1409b4e20 hSuppressor;    // 0x1c
    ActorHandle_1409b4e20 hRequester;     // 0x20
    AITimer WaitTimer;          // 0x24
    TYPE eType;                 // 0x2c
    CombatFlagsT<int> Flags;    // 0x30
};

// src: PC_PDB_2019 0x1409b4e20
CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags)
    : tx(arThreatLocation.x), ty(arThreatLocation.y), tz(arThreatLocation.z), hSuppressor(apSuppressor->GetActorHandle()), hRequester(apRequester->GetActorHandle()), eType(aeType), Flags(aFlags)
{
    ActorCombat* combat = apSuppressor->combat;
    if (combat)
        combat->pCombatBlackboard->Set<CombatSuppressiveFireBehavior*>(CombatSuppressiveFireBehaviorKey_f, this);
    if (apSuppressor == apRequester)
        Flags.Flags &= ~1;
}
}   // namespace f4m_1409b4e20

// @f4 0x1409b4ee0
// CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior   combattacticalutilities.cpp:90
namespace f4m_1409b4ef0 {
extern void* DAT_142d0fde0[];
void CombatSuppressiveFireBehavior_ClearSuppressor(void* apThis);
void CombatObjectBase_dtor(void* apThis);

void CombatSuppressiveFireBehavior_dtor(void** apThis)
{
	*apThis = DAT_142d0fde0;
	CombatSuppressiveFireBehavior_ClearSuppressor(apThis);
	CombatObjectBase_dtor(apThis);
}
}   // namespace f4m_1409b4ef0

// @f4 0x1409b4f10
// CombatSuppressiveFireBehavior::ClearSuppressor   combattacticalutilities.cpp:96
namespace f4m_1409b4f20 {
// addr: 0x1409b4f20
// src: RTTI (CombatSuppressiveFireBehavior); PC_PDB_2019 0x1409b4f20 (CombatSuppressiveFireBehavior::ClearSuppressor); Gamebryo (NiPointer<T>)

struct HandleRef_1409b4f20 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Blackboard_1409b4f20;
struct Controller_1409b4f20 {
    char pad00[0x58];
    Blackboard_1409b4f20* blackboard;
};

struct Actor_1409b4f20 {
    char pad00[0x20];
    HandleRef_1409b4f20 handleRef;
    char pad01[0x328 - 0x20 - sizeof(HandleRef_1409b4f20)];
    Controller_1409b4f20* controller;
};

struct NiPointer_1409b4f20 {
    Actor_1409b4f20* m_pObject;
};
struct Pair_1409b4f20 {
    NiPointer_1409b4f20 sp;
    void* extra;
};

struct CombatSuppressiveFireBehavior_1409b4f20 {
    char pad00[0x1c];
    uint32_t handle;
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern char CombatSuppressiveFireBehaviorKey_f[];

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, NiPointer_1409b4f20& out) throw();
void CombatBlackboard_Remove(Blackboard_1409b4f20* bb, const void* key) throw();

void CombatSuppressiveFireBehavior_ClearSuppressor(CombatSuppressiveFireBehavior_1409b4f20* self) {
    if (self->handle) {
        Pair_1409b4f20 pr;
        uint32_t h = self->handle;
        pr.sp.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(h, pr.sp);
        Actor_1409b4f20* actor = pr.sp.m_pObject;
        if (actor) {
            if (actor->controller) {
                CombatBlackboard_Remove(actor->controller->blackboard, CombatSuppressiveFireBehaviorKey_f);
            }
        }
        self->handle = BSUntypedPointerHandle_hNull;
        if (actor) {
            HandleRef_1409b4f20* ref = &actor->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_1409b4f20

// @f4 0x1409b4fb0
// CombatSuppressiveFireBehavior::CheckReady   combattacticalutilities.cpp:111
namespace f4m_1409b4fc0 {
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
    Handle m_handle;
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;    // src: PC_PDB_2019 0x140e00b50
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current AI clock in seconds)
extern float AITimer_fTimer;
// src: reasoned name (the equip index the attack check uses)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatSharedObject; 0x10 bytes)
// src: reasoned name (a counted object shared by combat members; the count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior; 0x38 bytes)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;

    NiPoint3 ThreatLocation;                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
    AITimer WaitTimer;                      // 24
    uint32_t eType;                         // 2c
    int Flags;                              // 30
};

// src: PC_PDB_2019 0x1409b4fc0
bool CombatSuppressiveFireBehavior::CheckReady() const
{
    // One member is needed when the suppressor also made the request, two otherwise.
    uint32_t uiNeeded = (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) ? 1 : 2;
    // Q14: the result is assigned in every branch; with it preset to true and only cleared when the wait is not
    // over, the 'true' return is placed after the 'false' return.
    bool bReady;
    if (!hSuppressor.m_handle.m_handle || uiRefCount < uiNeeded) {
        // No suppressor yet, or not enough members: nothing to wait for.
        bReady = true;
    } else if (AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
        // The wait is over. A suppressor that made the request itself must not be starting an attack.
        bReady = true;
        if (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) {
            CombatHandlePtrProxy<Actor> suppressor(hSuppressor);
            // Q14: the looked-up pointer is copied out and its reference dropped by hand; with an owning holder
            // that drops it in its destructor, the saved registers for the actor and the result are exchanged.
            Actor* spsuppressor = suppressor.spObject;
            bReady = spsuppressor && !spsuppressor->IsStartingAttack(BGSEquipIndex_INVALID);
            if (spsuppressor)
                spsuppressor->DecRefCount();
        }
    } else {
        // Still waiting.
        bReady = false;
    }
    return bReady;
}
}   // namespace f4m_1409b4fc0

// @f4 0x1409b5480
// CombatSuppressiveFireBehavior::LoadGame   combattacticalutilities.cpp:182
namespace f4m_1409b5490 {
uint64_t CombatObjectT_LoadGame();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t CombatFlagsT_LoadGame(uint64_t, uint64_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);

uint64_t CombatSuppressiveFireBehavior_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatObjectT_LoadGame();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadFormID(arg2, arg1 + 0x1c);
    BGSLoadGameBuffer_LoadFormID(arg2, arg1 + 0x20);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x2c, 4, 4);
    CombatFlagsT_LoadGame(arg1 + 0x30, arg2);
    return AITimer_LoadGame(arg1 + 0x24, arg2);
}
}   // namespace f4m_1409b5490

// @f4 0x1409b5500
// CombatSuppressiveFireBehavior::GetObjectType   combattacticalutilities.cpp:69
namespace f4m_1409b5510 {
extern uint32_t DAT_145a5d104;
extern const char DAT_142d0fe08[];
extern uint32_t DAT_145a5d100;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatSuppressiveFireBehavior_GetObjectType()
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = CombatObjectBase_GenerateClassType(DAT_142d0fe08);
    }
    return DAT_145a5d100;
}
}   // namespace f4m_1409b5510

// @f4 0x1409b5a60
// CombatSuppressiveFireRequest::CreateSuppressiveFireBehavior   combattacticalutilities.cpp:274
namespace f4m_1409b5a70 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class Actor;

template <class T>
class CombatFlagsT
{
public:
	T value;
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
	enum TYPE
	{
		kNone = 0
	};
	CombatSuppressiveFireBehavior(Actor* a_suppressor, Actor* a_actor, const NiPoint3& a_threat, TYPE a_type, CombatFlagsT<int> a_flags) throw();
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				_InterlockedIncrement(&a_object->m_refCount);
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

class CombatSuppressiveFireRequest
{
public:
	NiPointer<CombatSuppressiveFireBehavior> const& CreateSuppressiveFireBehavior(Actor* apSuppressor);

	void*                                    unk00;           // 00
	void*                                    unk08;           // 08
	void*                                    unk10;           // 10
	Actor*                                   pActor;          // 18
	float                                    unk20;           // 20
	float                                    unk24;           // 24
	float                                    unk28;           // 28
	NiPoint3                                 threatLocation;  // 2C
	float                                    unk38;           // 38
	float                                    unk3c;           // 3C
	NiPointer<CombatSuppressiveFireBehavior> spBehavior;      // 40
	CombatSuppressiveFireBehavior::TYPE      eType;           // 48
	CombatFlagsT<int>                        flags;           // 4C
};

// src: PC_PDB_2019 0x1409b5a70
NiPointer<CombatSuppressiveFireBehavior> const& CombatSuppressiveFireRequest::CreateSuppressiveFireBehavior(Actor* apSuppressor)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0x38, 0, false);
	CombatSuppressiveFireBehavior* behavior = new (memory) CombatSuppressiveFireBehavior(apSuppressor, pActor, threatLocation, eType, flags);
	spBehavior = behavior;
	return spBehavior;
}
}   // namespace f4m_1409b5a70

// @f4 0x1409b5b10
// CombatTacticalUtilities::IsSuppressing   combattacticalutilities.cpp:283
namespace f4m_1409b5b20 {
// src: PC_PDB_2019 0x1409b5b20
class CombatSuppressiveFireBehavior {
public:
    char state[8];
    unsigned participants;
    char targets[16];
    unsigned first, second;
};
template<class T> class CombatBlackboardKey {};
class CombatBlackboard {
public:
    template<class T> bool Get(const CombatBlackboardKey<T>& key, T& value) const;
};
extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> CombatSuppressiveFireBehaviorKey_f;
struct CombatController { char state[0x58]; CombatBlackboard* blackboard; };
class Actor { public: char state[0x328]; CombatController* combatController; };
class CombatTacticalUtilities {
public:
    static bool IsSuppressing(Actor*);
};
bool CombatTacticalUtilities::IsSuppressing(Actor* actor) {
    CombatSuppressiveFireBehavior* behavior = 0;
    return actor->combatController &&
        actor->combatController->blackboard->Get(CombatSuppressiveFireBehaviorKey_f, behavior) &&
        behavior && behavior->first && behavior->participants >= (behavior->first == behavior->second ? 1u : 2u);
}
}   // namespace f4m_1409b5b20

// @f4 0x1409b5b80
// CombatTacticalUtilities::CanRequestSuppressiveFire   combattacticalutilities.cpp:292
namespace f4m_1409b5b90 {
struct Inner
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Middle
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
    Inner* unknown040;
};

struct Object
{
    uint8_t unknown000[0x328];
    Middle* unknown328;
};

extern uint32_t CombatEventT_uiEventID;

bool CombatTacticalUtilities_CanRequestSuppressiveFire(Object* object)
{
    Middle* middle = object->unknown328;
    return middle != nullptr &&
           (middle->unknown040->unknown030 > 1 ||
            (middle->unknown038 & (1 << CombatEventT_uiEventID)) > 0);
}
}   // namespace f4m_1409b5b90

// @f4 0x1409b5bc0
// CombatTacticalUtilities::CheckSuppressiveFireAvailable   combattacticalutilities.cpp:302
namespace f4m_1409b5bd0 {
extern "C" void CombatController_NotifyGroupMembers(void* a, void* b, uint32_t c);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct Cls_1409b5bd0 {
    uint8_t unk00[0x18];
    void* ptr18;
    uint8_t unk20[0x2c];
    uint32_t flags4c;
};

extern "C" bool CombatTacticalUtilities_CheckSuppressiveFireAvailable(Cls_1409b5bd0* self)
{
    self->flags4c |= 0x80000000U;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr18) + 0x328);
    CombatController_NotifyGroupMembers(p, self, 0);
    bool result = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) > 0;
    if (*reinterpret_cast<void**>(self) != nullptr) {
        BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(self));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    self->flags4c &= 0x7FFFFFFFU;
    return result;
}
}   // namespace f4m_1409b5bd0

// @f4 0x1409b5c30
// CombatTacticalUtilities::RequestSuppressiveFireBehavior   combattacticalutilities.cpp:342
namespace f4m_1409b5c40 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char pad08[0x8];
  unsigned flags;
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }

};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x2d0 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  unsigned uiFlags;   // 2d0
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    unsigned bits = handle.value;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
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
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle &handle) throw() {
    ActorManager::GetSmartPointer(handle, held);
    actor = held.ptr;
  }
};

class CombatDialogueManager {
public:
  bool StartDialogue(Actor *apSpeaker, TESObjectREFR *apTarget, int aiDialogueType,
                     int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const throw();
};
extern CombatDialogueManager *DAT_145a5c978;

class CombatSuppressiveFireBehavior {
public:
  char behaviorState[0x1c];
  ActorHandle hTarget;        // 1c
  ActorHandle hLastTarget;    // 20
  char pad24[0x2c - 0x24];
  int eDialogueType;          // 2c
  unsigned uiFlags;           // 30
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
class CombatSuppressiveFireRequest {
public:
  char requestState[0x18];
  Actor *pActor;              // 18
};

class CombatTacticalUtilities {
protected:
  static CombatSuppressiveFireBehavior *FindSuppressor(CombatSuppressiveFireRequest &arRequest) throw();
public:
  static CombatSuppressiveFireBehavior *RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest);
};

// src: PC_PDB_2019 0x1409b5c40
CombatSuppressiveFireBehavior *CombatTacticalUtilities::RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest) {
  CombatSuppressiveFireBehavior *pSuppressor = FindSuppressor(arRequest);
  if (pSuppressor) {
    pSuppressor->uiFlags |= 8;
    if (pSuppressor->hTarget.value != pSuppressor->hLastTarget.value && !pSuppressor->TestFlag(1) &&
        !arRequest.pActor->TestFlag(14)) {
      bool bStarted;
      {
        const int eType = pSuppressor->eDialogueType;
        const int edialogueTopicArray[5] = {0x2a, 0x2a, 0x2a, 0x29, 0x2a};
        ActorHandle hTarget(pSuppressor->hTarget.value);
        ActorRef sptarget(hTarget);
        bStarted = DAT_145a5c978->StartDialogue(arRequest.pActor, sptarget.actor, 3,
                                                edialogueTopicArray[eType], false, -1.0f);
      }
      if (bStarted)
        pSuppressor->uiFlags |= 4;
      else
        pSuppressor->uiFlags &= ~4u;
    }
  }
  return pSuppressor;
}
}   // namespace f4m_1409b5c40

// @f4 0x1409b5d80
// CombatTacticalUtilities::FindAlternateTarget   combattacticalutilities.cpp:370
namespace f4m_1409b5d90 {
struct ScratchContext_1409b5d90
{
    void* arg1;                
    void* arg2;                
    void* arg3;                
    float* floatSlot;          
    void** resultSlot;         
};

struct ScratchManager_1409b5d90
{
    uint8_t unk00[0x10];       
    void* unk10;               
    uint8_t unk18[0x290];      
};

struct GlobalState_1409b5d90
{
    uint8_t unk000[0x2a0];                 
    ScratchManager_1409b5d90 scratch;      
};

extern GlobalState_1409b5d90* pLoadedReferenceCollection;

void BSReadWriteLock_LockForRead(ScratchManager_1409b5d90* manager, void* arg2, void* arg3);
void BSTScatterTableBase_ForEachImpl(void* worker, ScratchContext_1409b5d90** context);
void BSReadWriteLock_UnlockRead(ScratchManager_1409b5d90* manager);

void* CombatTacticalUtilities_FindAlternateTarget(void* arg1, void* arg2, void* arg3)
{
    ScratchManager_1409b5d90* manager = &pLoadedReferenceCollection->scratch;
    float zero = 0.0f;
    void* result = 0;
    ScratchContext_1409b5d90 context = { arg1, arg2, arg3, &zero, &result };

    BSReadWriteLock_LockForRead(manager, arg2, arg3);

    ScratchContext_1409b5d90* contextPtr = &context;
    BSTScatterTableBase_ForEachImpl(&manager->unk10, &contextPtr);

    if (manager)
        BSReadWriteLock_UnlockRead(manager);

    return result;
}
}   // namespace f4m_1409b5d90

// @f4 0x1409b5e10
// CombatTacticalUtilities::CheckAlternateTarget   combattacticalutilities.cpp:399
namespace f4m_1409b5e20 {
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS();

extern "C" bool CombatTacticalUtilities_CheckAlternateTarget()
{
    float val = CombatTacticalUtilities_CalculateAlternateTargetDPS();
    return (val > 0.0f);
}
}   // namespace f4m_1409b5e20

// @f4 0x1409b6450
// CombatTacticalUtilities::CheckPartner   combattacticalutilities.cpp:517
namespace f4m_1409b6460 {
struct Info_1409b6460
{
    char pad00[0x27];
    uint8_t blocked;                // 0x27
};

struct Holder_1409b6460
{
    char pad00[0x48];
    Info_1409b6460* info;           // 0x48
};

struct Object_1409b6460
{
    char pad00[0x328];
    Holder_1409b6460* holder;       // 0x328
};

struct Checker_1409b6460;

struct Options_1409b6460
{
    uint32_t bits;
    bool Test() const { return (bits & 1) != 0; }
    bool Has1() const { return (bits >> 1) & 1; }
    bool Has2() const { return (bits >> 2) & 1; }
    bool Has3() const { return (bits >> 3) & 1; }
};

bool CombatController_IsFleeing(Holder_1409b6460* holder);
bool CombatTacticalUtilities_CheckPartnerMovement(Checker_1409b6460* self, Object_1409b6460* object);
bool CombatUtilities_IsActorUsingMelee(Object_1409b6460* object);
bool CombatUtilities_IsActorUsingRanged(Object_1409b6460* object);

bool CombatTacticalUtilities_CheckPartner(Checker_1409b6460* self, Object_1409b6460* object, Options_1409b6460 flags)
{
    bool result = true;
    if (result && flags.Has1())
    {
        if (object->holder->info->blocked != 0)
            result = false;
    }
    if ((!flags.Has2() || CombatUtilities_IsActorUsingRanged(object)) && (!flags.Has3() || CombatUtilities_IsActorUsingMelee(object)) && (!flags.Test() || CombatTacticalUtilities_CheckPartnerMovement(self, object)))
    {
        if (CombatController_IsFleeing(object->holder))
            result = false;
        return result;
    }
    return false;
}
}   // namespace f4m_1409b6460

// @f4 0x1409b6640
// CombatTacticalUtilities::FindSuppressor   combattacticalutilities.cpp:321
namespace f4m_1409b6650 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        return this->size == 0 ? 0 : GetData() + this->size;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;

    template <class A>
    explicit BSTArrayIterator(A& arArray)
    {
        pCurrent = arArray.size == 0 ? 0 : arArray.GetData();
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class Actor;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;

class CombatEventSource
{
public:
    char pad0000[0x30];
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

class CombatController : public CombatEventSource
{
public:
    template <class T>
    void NotifyGroupMembers(const T& arEvent, Actor* apIgnoreMember) throw();
};

class Actor
{
public:
    char pad0000[0x328];
    CombatController* pCombatController;
};

struct CombatControllerScoreFunctor
{
    bool operator()(const BSTTuple<float, CombatController*>& a, const BSTTuple<float, CombatController*>& b) const;
};

typedef BSTTuple<float, CombatController*> CombatControllerScore;
typedef BSTArray<CombatControllerScore, BSTArrayHeapAllocator> CombatControllerScoreArray;

class CombatSuppressiveFireRequest
{
public:
    CombatControllerScoreArray SuppressorArray;
    Actor* pActor;
    char pad0020[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    int eType;
    unsigned int Flags;
};

extern unsigned int ArrayPartitionRecursive_f(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern void ArrayQuickSortRecursive_f(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern bool CombatEventSource_NotifyInternal(CombatEventSource* self, CombatSuppressiveFireRequest& arEvent) throw();

struct CombatLockRelease
{
    BSSpinLock* pLock;

    explicit CombatLockRelease(BSSpinLock& arLock) throw()
    {
        pLock = arLock.owningThread == GetCurrentThreadId() ? &arLock : 0;
        if (pLock)
            pLock->Unlock();
    }

    ~CombatLockRelease() throw()
    {
        if (pLock)
            pLock->Lock();
    }
};

static inline void SortControllers(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor) throw()
{
    if (arArray.size > 1)
    {
        unsigned int uiLast = arArray.size - 1;
        if (uiLast > 0)
        {
            unsigned int uiPivot = ArrayPartitionRecursive_f(arArray, arFunctor, 0, uiLast);
            if (uiPivot)
                ArrayQuickSortRecursive_f(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_f(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

class CombatTacticalUtilities
{
protected:
    static CombatSuppressiveFireBehavior* FindSuppressor(CombatSuppressiveFireRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b6650
CombatSuppressiveFireBehavior* CombatTacticalUtilities::FindSuppressor(CombatSuppressiveFireRequest& arRequest)
{
    CombatLockRelease kRelease(arRequest.pActor->pCombatController->Lock);
    arRequest.pActor->pCombatController->NotifyGroupMembers(arRequest, 0);
    arRequest.Flags |= 0x20000000;
    SortControllers(arRequest.SuppressorArray, CombatControllerScoreFunctor());
    BSTArrayIterator<CombatControllerScore> it(arRequest.SuppressorArray);
    CombatControllerScore* pEnd = arRequest.SuppressorArray.end();
    for (; it.pCurrent != pEnd; ++it.pCurrent)
    {
        CombatEventSource_NotifyInternal(it.pCurrent->second, arRequest);
        if (arRequest.spBehavior)
            break;
    }
    return arRequest.spBehavior;
}
}   // namespace f4m_1409b6650

// @f4 0x1409b67c0
// <lambda_38b77bb390bfccf3512af3911a838003>::operator()   combatpathingrequest.h:70
namespace f4m_1409b67d0 {
struct Node_1409b67d0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b67d0* a_node, Node_1409b67d0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1409b67d0
{
    Node_1409b67d0* node;
};

uint32_t lambda_38b77bb3_op_call(NodeRef_1409b67d0* a_this, Node_1409b67d0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b67d0

// @f4 0x1409b6830
// <lambda_c074e16195b3c0f8c04a12cef5aa6f54>::operator()   combatpathingrequest.h:71
namespace f4m_1409b6840 {
struct Condition
{
    uint16_t operation;
    uint8_t valueType;
    uint8_t flags;
};

typedef uint8_t (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionVisitor
{
    const Condition* input;
    uint32_t lambda_c074e161_op_call(const Condition* condition);
};

uint32_t ConditionVisitor::lambda_c074e161_op_call(const Condition* condition)
{
    if (!(condition->flags & 0x80))
    {
        const Condition* operand = input;
        const uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->valueType][operand->valueType](condition, operand);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1409b6840

// @f4 0x1409b68a0
// <lambda_c7828306c8eae5e9aa7b1c18d5665a01>::operator()   combatpathingrequest.h:72
namespace f4m_1409b68b0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_c7828306_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409b68b0

// @f4 0x1409b6970
// <lambda_594372bb65509685445b7fcd65f9513b>::operator()   combattacticalutilities.cpp:330
namespace f4m_1409b6980 {
class WalkContext;

// src: reasoned name. What the walk fills: its found entry at +0x40.
struct WalkState {
    char unk00[0x40];
    void* found;  // 40
};

// src: reasoned name. A visitor holding the walk state.
struct WalkVisitor {
    WalkState* state;  // 00
};

// src: reasoned name. The item visited: its node at +8.
struct WalkItem {
    void* unk00;  // 00
    void* node;   // 08
};

void CombatEventSource_NotifyInternal(void* node, WalkState* state);  // walks the node

// src: reasoned name (one instance of a visitor template). Walks the item's node and asks for the next item while
// nothing has been found.
bool lambda_594372bb_op_call(WalkVisitor* visitor, WalkItem* item)
{
    CombatEventSource_NotifyInternal(item->node, visitor->state);
    return visitor->state->found == 0;
}
}   // namespace f4m_1409b6980

// @f4 0x1409b69d0
// <lambda_9172fddc16330e6238d3ea2873cac6b4>::operator()   combattacticalutilities.cpp:377
namespace f4m_1409b69e0 {
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS(void* a, void* b, void* c, void* d);

struct FUN_1409b69e0_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int lambda_9172fddc_op_call(FUN_1409b69e0_Struct* self, void* param)
{
    float result = CombatTacticalUtilities_CalculateAlternateTargetDPS(self->unk00, self->unk08, param, self->unk10);
    float* threshold = self->unk18;
    if (result > *threshold) {
        *threshold = result;
        *self->unk20 = param;
    }
    return 1;
}
}   // namespace f4m_1409b69e0

// @f4 0x1409b6c50
// <lambda_295c099c6f1800ac68304466f31c5e3b>::operator()   combattacticalutilities.cpp:505
namespace f4m_1409b6c60 {
struct Array_1409b6c60 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

struct Holder_1409b6c60
{
    Array_1409b6c60* array;
};

int lambda_295c099c_op_call(Holder_1409b6c60* holder, const uint32_t* value)
{
    Array_1409b6c60* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
        new ((uint32_t*)array->data + index) uint32_t(*value);
    return 1;
}
}   // namespace f4m_1409b6c60

// @f4 0x1409b6cd0
// <lambda_2b722ae71cd82c21f623dba828de5096>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b6ce0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_2b722ae7_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b6ce0

// @f4 0x1409b6d50
// <lambda_19def3731f1abbd98ff8d766ce65cfa8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409b6d60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_19def373_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b6d60

// @f4 0x1409b6de0
// <lambda_927639c220c8d3c90ae37297918664f4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b6df0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_927639c2_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b6df0

// @f4 0x1409b6e00
// <lambda_927639c220c8d3c90ae37297918664f4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b6e10 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_927639c2(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b6e10

// @f4 0x1409b6e50
// <lambda_fb0aa32f45681263be15d86cda104737>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409b6e60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409b6e60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409b6e60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409b6e60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1409b6e60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fb0aa32f_op_call(void* context, Entry1409b6e60** item)
{
    EntryManager1409b6e60* manager = DAT_1438ccfd0;
    Entry1409b6e60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409b6e60

// @f4 0x1409b6ea0
// <lambda_fb0aa32f45681263be15d86cda104737>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409b6eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fb0aa32f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409b6eb0

// @f4 0x1409b6f10
// <lambda_cb2e72eae2deb7b04761e4e2006723cc>::operator()   bgsloadedreferencecollection.h:59
namespace f4m_1409b6f20 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void** out);
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS(void* a, void* b, void* c, void* d);

struct RefCounted_1409b6f20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1409b6f20 {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int lambda_cb2e72ea_op_call(Cls_1409b6f20* self, void* a, void* b)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(b, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        Cls_1409b6f20* inner = *reinterpret_cast<Cls_1409b6f20**>(self);
        float f = CombatTacticalUtilities_CalculateAlternateTargetDPS(inner->unk00, inner->unk08, rbx, inner->unk10);
        float* pf = inner->unk18;
        if (f > *pf) {
            *pf = f;
            void** slot = inner->unk20;
            *slot = rbx;
        }
        RefCounted_1409b6f20* rc = reinterpret_cast<RefCounted_1409b6f20*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1409b6f20

// @f4 0x1409b6fd0
// AllocateSufficient<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1409b6fe0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Makes sure there is room for count more 0x4-byte
// items, asking 0x141b10f40 for the larger capacity only when needed.
void AllocateSufficient_f(HeapArrayForResize* array, uint32_t count)
{
    uint32_t needed = array->size + count;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, needed, 0x4);
    }
}
}   // namespace f4m_1409b6fe0

// @f4 0x1409b7010
// ArrayPartitionRecursive<BSTTuple<float,CombatController *>,<lambda_906c912406b860f26c3f0094a73ca3e5>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1409b7020 {
// src: PC_PDB_2019 0x1409b7020

class CombatController;

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct CombatControllerScoreFunctor {
	int operator()(const BSTTuple<float, CombatController*>& arLeft, const BSTTuple<float, CombatController*>& arRight) const
	{
		if (arLeft.first > arRight.first)
			return -1;
		return arLeft.first < arRight.first;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<float, CombatController*>, CombatControllerScoreFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>&, const CombatControllerScoreFunctor&, unsigned int, unsigned int);
}   // namespace f4m_1409b7020

// @f4 0x1409b71c0
// ArrayQuickSortRecursive<BSTTuple<float,CombatController *>,<lambda_906c912406b860f26c3f0094a73ca3e5>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1409b71d0 {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive_f(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_f(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = ArrayPartitionRecursive_f(array, compare, low, high);
        if (pivot > 0) {
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_1409b71d0

// @f4 0x1409b7250
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float> const &>   bstarray.inl:1352
namespace f4m_1409b7260 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

class Actor;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1409b7260
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1409b7260

// @f4 0x1409b7310
// FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,floa   bstarrayalg.inl:262
namespace f4m_1409b7320 {
// src: PC_PDB_2019 0x1409b7320

class Actor;

template <unsigned int T_BITS, unsigned int T_FLAGS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class T_HANDLE>
class BSPointerHandle
{
public:
    T_HANDLE kHandle;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad14;
};

template <class T, class T_ALLOC>
class BSTArray : public T_ALLOC, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->pData)[auiIndex];
    }
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct SecondObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            int iRet = 0;
            if (arA.Second > arB.Second)
                iRet = 1;
            else if (arA.Second < arB.Second)
                iRet = -1;
            return iRet;
        }
    };

    template <class T1, class T2>
    struct SecondObjectReverseSortingFunctor : public SecondObjectSortingFunctor<T1, T2>
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            return -SecondObjectSortingFunctor<T1, T2>::operator()(arA, arB);
        }
    };
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> ActorFloatTuple;
typedef TupleUtils::SecondObjectReverseSortingFunctor<ActorHandle, float> ActorFloatReverseFunctor;

template <class T, class T_FUNCTOR, class T_ALLOC, class T_KEY>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, T_ALLOC>& arArray,
    const T_KEY& arValue,
    const T_FUNCTOR& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    ActorFloatTuple,
    ActorFloatReverseFunctor,
    BSScrapArrayAllocator,
    ActorFloatTuple>(
    const BSTArray<ActorFloatTuple, BSScrapArrayAllocator>& arArray,
    const ActorFloatTuple& arValue,
    const ActorFloatReverseFunctor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0)
    {
        uiFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp > 0)
            {
                iLow = iMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = iMid - 1;
            }
            else
            {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu)
            uiFound = static_cast<unsigned int>(iLow);
    }

    return uiFound;
}
}   // namespace f4m_1409b7320

// @f4 0x1409b73a0
// FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,floa   bstarrayalg.inl:210
namespace f4m_1409b73b0 {
class Actor;
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};
template <class T, class H>
class BSPointerHandle : public H {
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

namespace TupleUtils
{
    template <class A, class B>
    struct SecondObjectReverseSortingFunctor
    {
        int operator()(const BSTTuple<A, B>& a, const BSTTuple<A, B>& b) const
        {
            int r = 0;
            if (a.Second > b.Second)
                r = 1;
            else if (b.Second > a.Second)
                r = -1;
            return -r;
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
            { found = mid; foundExact = true; }
    }
    return low;
}

// src: PC_PDB_2019 0x1409b73b0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>>(const BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator>& arArray, const BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arKey, const TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1409b73b0

// @f4 0x1409b7450
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::ForEach<<lambda_295c099c6f1800ac68304466f31c5e3b> >   bstarray.h:700
namespace f4m_1409b7460 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409b7460Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A handle to an actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
class Unknown1409b7460Handle {
public:
    uint32_t uiHandle;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.
class Unknown1409b7460HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409b7460Handle& item)
    {
        Unknown1409b7460Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409b7460Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown1409b7460Handle* slot = static_cast<Unknown1409b7460Handle*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// An actor and a value.  src: PC_PDB_2019 (BSTTuple<BSPointerHandle<Actor>,float>)
struct Unknown1409b7460Tuple {
    Unknown1409b7460Handle first;
    float second;
};

// The lambda visited on every pair: copies its actor handle into an array.
struct Unknown1409b7460Lambda {
    Unknown1409b7460HandleArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown1409b7460Tuple& item) const
    {
        pArray->Add(item.first);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown1409b7460Iterator {
public:
    explicit Unknown1409b7460Iterator(Unknown1409b7460Tuple* item) : item(item) {}
    Unknown1409b7460Tuple*& Get() { return item; }
    Unknown1409b7460Tuple& operator*() const { return *item; }
    Unknown1409b7460Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1409b7460Iterator& other) const { return item != other.item; }

    Unknown1409b7460Tuple* item;
};

// A BSScrapArray<BSTTuple<BSPointerHandle<Actor>, float> >.
class Unknown1409b7460Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1409b7460Iterator begin()
    {
        Unknown1409b7460Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1409b7460Tuple*>(data);
        }
        return Unknown1409b7460Iterator(first);
    }
    Unknown1409b7460Iterator end()
    {
        Unknown1409b7460Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1409b7460Tuple*>(data) + size;
        }
        return Unknown1409b7460Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x1409b7460
    BSContainer::ForEachResult BSTArray_ForEach(const Unknown1409b7460Lambda& functor);
};

BSContainer::ForEachResult Unknown1409b7460Array::BSTArray_ForEach(const Unknown1409b7460Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown1409b7460Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409b7460

// @f4 0x1409b7510
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::ForEach<<lambda_594372bb65509685445b7fcd65f9513b> >   bstarray.h:700
namespace f4m_1409b7520 {
struct Entry_1409b7520
{
    void* key;                  // 0x00
    void* object;               // 0x08
};

struct ItemArray_1409b7520
{
    Entry_1409b7520* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1409b7520* begin() { return size == 0 ? 0 : data; }
    Entry_1409b7520* end() { return size == 0 ? 0 : data + size; }
};

struct Context_1409b7520
{
    char pad00[0x40];
    void* pending;              // 0x40
};

void CombatEventSource_NotifyInternal(void* object, Context_1409b7520* context);

// Visits each entry's object until the context has no pending item; returns 1 when all were visited.
int BSTArray_ForEach_2(ItemArray_1409b7520* list, Context_1409b7520** context)
{
    Entry_1409b7520* it = list->begin();
    Entry_1409b7520* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        CombatEventSource_NotifyInternal(it->object, *context);
        result = (*context)->pending == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409b7520

// @f4 0x1409b75c0
// CombatGroup::ForEachActiveMemberT<<lambda_be87cff8af2b271e3c28f2b28210baab> const >   combatgroup.h:614
namespace f4m_1409b75d0 {
// addr: 0x1409b75d0
// src: RTTI, PC_PDB_2019 0x1409b75d0

class TESForm_1409b75d0 {
public:
    virtual void Slot0();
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
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool checkEssential) const throw();
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class BSHandleRefObject_1409b75d0 {
public:
    virtual void Method0();
    virtual void DeleteThis() throw();
    long refCount;
};
class Actor : public TESForm_1409b75d0, public BSHandleRefObject_1409b75d0 {
public:
    bool IsInActiveCombat() const throw();
};
bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& handle, Actor*& actor) throw();
struct MemberLookup_1409b75d0 { Actor* raw; Actor* member; };
struct ActorHandle_1409b75d0 {
    uint32_t handle;
    Actor* get() const throw()
    {
        MemberLookup_1409b75d0 lookup;
        lookup.raw = 0;
        uint32_t copy = handle;
        BSPointerHandleManagerInterface_GetSmartPointer(copy, lookup.raw);
        lookup.member = lookup.raw;
        return lookup.member;
    }
};
struct CombatMember_1409b75d0 {
    ActorHandle_1409b75d0 hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    void* spCluster;
};
struct MemberArray_1409b75d0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatGroup_1409b75d0 {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    MemberArray_1409b75d0 TargetArray;
    MemberArray_1409b75d0 MemberArrayData;
    int CombatGroup_ForEachActiveMemberT(const void* functor, Actor* ignore) const;
};
int lambda_be87cff8_op_call(const void* functor, Actor* actor) throw();

int CombatGroup_1409b75d0::CombatGroup_ForEachActiveMemberT(const void* functor, Actor* ignore) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArrayData.base.size && result == 1; ++i) {
        Actor* spmember = ((CombatMember_1409b75d0*)MemberArrayData.allocator.data)[i].hActor.get();
        if (spmember) {
            if (spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != ignore)
                result = lambda_be87cff8_op_call(functor, spmember);
            BSHandleRefObject_1409b75d0* ref = spmember;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return result;
}
}   // namespace f4m_1409b75d0

// @f4 0x1409b77d0
// LoadedReferenceMap::ForEachRef<<lambda_9172fddc16330e6238d3ea2873cac6b4> >   bgsloadedreferencecollection.h:59
namespace f4m_1409b77e0 {
class LockedKeyCollection;
class KeyTable1409b77e0;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable1409b77e0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_1409b77e0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable1409b77e0* table = reinterpret_cast<KeyTable1409b77e0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_1409b77e0

// @f4 0x1409b7810
// CombatBlackboard::Get<CombatSuppressiveFireBehavior *>   combatblackboard.inl:58
namespace f4m_1409b7820 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b7820
template <>
bool CombatBlackboard::Get<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior*& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace f4m_1409b7820

// @f4 0x1409b7960
// CombatEventSource::IsRegistered<CombatSuppressiveFireRequest const >   combatevent.inl:140
namespace f4m_1409b7970 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

extern uint32_t CombatEventT_uiEventID;
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed) throw();

struct HandlerEntry1409b7970 {
    uint32_t key;
    void* handler;
    HandlerEntry1409b7970* next;
};

struct HandlerTable1409b7970 {
    char pad00[0xc];
    uint32_t capacity;
    char pad10[8];
    HandlerEntry1409b7970* sentinel;
    char pad20[8];
    HandlerEntry1409b7970* entries;
    BSSpinLock lock;

    bool Get(const uint32_t& key, void*& handler)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        HandlerEntry1409b7970* result = 0;
        if (entries) {
            HandlerEntry1409b7970* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool found = result != 0;
        if (found) {
            handler = result->handler;
        }
        return found;
    }
};

bool IsInArray(void* handler, void* arg) throw();

// Looks up the handler registered for the current key under the table's lock and passes it the argument.
bool CombatEventSource_IsRegistered(HandlerTable1409b7970* table, void* arg)
{
    BSAutoLock guard(&table->lock);
    bool handled = false;
    uint32_t key = CombatEventT_uiEventID;
    void* handler;
    if (table->Get(key, handler)) {
        handled = IsInArray(handler, arg);
    }
    return handled;
}
}   // namespace f4m_1409b7970

// @f4 0x1409b7b40
// CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatSuppressiveFireBehavior>   combatobject.h:46
namespace f4m_1409b7b50 {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_2(ResultSource* source, ResultValue** out)
{
    *out = CombatObjectT_Load(source);
}
}   // namespace f4m_1409b7b50

// @f4 0x1409b7b60
// CombatBlackboardUtilities::LoadObject<CombatSuppressiveFireBehavior *>   combatblackboard.inl:414
namespace f4m_1409b7b70 {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatBlackboardUtilities_LoadObject(ResultSource* source, ResultValue** out)
{
    *out = CombatObjectT_Load(source);
}
}   // namespace f4m_1409b7b70

// @f4 0x1409b7ba0
// CombatController::NotifyGroupMembers<CombatSuppressiveFireRequest>   combatcontroller.h:225
namespace f4m_1409b7bb0 {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct UnlockGuard {
    explicit UnlockGuard(BSSpinLock* l)
        : target(l->owningThread == GetCurrentThreadId() ? l : 0) {
        if (target) {
            target->Unlock();
        }
    }
    ~UnlockGuard() {
        if (target) {
            target->Lock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1409b7bb0 {
    uint8_t unk00[0x30];
    BSSpinLock lock;
    uint8_t unk38[8];
    void* ptr40;
};

extern "C" void CombatGroup_NotifyMembers(void* p, void* a, void* b);

void CombatController_NotifyGroupMembers(Obj_1409b7bb0* self, void* a, void* b) {
    UnlockGuard guard(&self->lock);
    CombatGroup_NotifyMembers(self->ptr40, a, b);
}
}   // namespace f4m_1409b7bb0

// @f4 0x1409b8010
// CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>   combatgroup.h:582
namespace f4m_1409b8020 {
struct NiPointerActor;

extern "C" {
void __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(unsigned int* handle, NiPointerActor* outActor);
void CombatEventSource_NotifyInternal_2(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];
};

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct HandleRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    HandleRefObject refObject;
    char pad1[0x2F8];
    void* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x1409b8020
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                CombatEventSource_NotifyInternal_2(pCombatController, &arEvent);
            HandleRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace f4m_1409b8020

// @f4 0x1409b80d0
// QuickSort<BSTTuple<float,CombatController *>,<lambda_906c912406b860f26c3f0094a73ca3e5>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1409b80e0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1409b80e0

// @f4 0x1409b8150
// CombatBlackboard::Remove<CombatSuppressiveFireBehavior *>   combatblackboard.inl:126
namespace f4m_1409b8160 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b8160
template <>
void CombatBlackboard::Remove<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace f4m_1409b8160

// @f4 0x1409b82d0
// CombatBlackboard::Set<CombatSuppressiveFireBehavior *>   combatblackboard.inl:38
namespace f4m_1409b82e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b82e0
template <>
void CombatBlackboard::Set<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior* const& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_1409b82e0

// @f4 0x1409b84c0
// SortedInsert<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArray   bstarrayalg.inl:336
namespace f4m_1409b84d0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1409b84d0

// @f4 0x1409b8500
// AutoRegisterCombatObject<CombatSuppressiveFireBehavior>::AutoRegisterCombatObject<CombatSuppressiveFireBehavior>   combatobject.h:106
namespace f4m_1409b8510 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0ff08;
extern char DAT_142d0ff48;
extern unsigned int DAT_145a5d100;
extern unsigned int DAT_145a5d104;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = CombatObjectBase_GenerateClassType("CombatSuppressiveFireBehavior");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d100;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0ff08;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d0ff48;
    return object;
}
}   // namespace f4m_1409b8510

// @f4 0x1409b85f0
// AutoRegisterCreator<CombatSuppressiveFireBehavior,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatSuppressiveFireBehavior,BSTCreateFactoryManager<unsigned int,C   bstcreatefactory.h:124
namespace f4m_1409b8600 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatSuppressiveFireBehavior;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409b8600

// @f4 0x1409b8640
// AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatSuppress   bstfactory.h:205
namespace f4m_1409b8650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatSuppressiveFireBehavior;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409b8650

// @f4 0x1409b8690
// BSScrapArray<BSTTuple<BGSExplosion *,float> >::BSScrapArray<BSTTuple<BGSExplosion *,float> >   bsscraparray.inl:23
namespace f4m_1409b86a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b86a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b86a0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1409b86a0* Cls1409b86a0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409b86a0

// @f4 0x1409b86c0
// BSScrapArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float> >::BSScrapArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float> >   bsscraparray.inl:23
namespace f4m_1409b86d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b86d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b86d0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1409b86d0* Cls1409b86d0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409b86d0

// @f4 0x1409b86f0
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1409b8700 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1409b8700

// @f4 0x1409b8710
// BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1409b8720 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b8720 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b8720* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1409b8720* Cls1409b8720::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409b8720

// @f4 0x1409b8740
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocato   bstarray.inl:43
namespace f4m_1409b8750 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b8750 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b8750* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls1409b8750* Cls1409b8750::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409b8750

// @f4 0x1409b8800
// CombatBlackboardKey<CombatSuppressiveFireBehavior *>::CombatBlackboardKey<CombatSuppressiveFireBehavior *>   combatblackboard.inl:513
namespace f4m_1409b8810 {
extern void* DAT_142d0fe88[];  // the vtable of CombatBlackboardKey<CombatSuppressiveFireBehavior*> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>), seen as its vtable.
struct CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_QInstance_2();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // registers the key

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* CombatBlackboardKey_ctor(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = DAT_142d0fe88;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance_2(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace f4m_1409b8810

// @f4 0x1409b8870
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>   combatblackboard.h:54
namespace f4m_1409b8880 {
extern char DAT_142d0fe38;

struct VtableObject {
    void* vtable;
};

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_ctor(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &DAT_142d0fe38;
    return object;
}
}   // namespace f4m_1409b8880

// @f4 0x1409b88e0
// CombatAutoUnlockSpinlock::CombatAutoUnlockSpinlock   combatevent.h:103
namespace f4m_1409b88f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

struct OwnedUnlock_1409b88f0
{
    BSSpinLock* lock;
    OwnedUnlock_1409b88f0* CombatAutoUnlockSpinlock_ctor(BSSpinLock* l);
};

OwnedUnlock_1409b88f0* OwnedUnlock_1409b88f0::CombatAutoUnlockSpinlock_ctor(BSSpinLock* l)
{
    BSSpinLock* p = (l->owningThread == GetCurrentThreadId()) ? l : 0;
    lock = p;
    if (p)
    {
        uint32_t expected = p->lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            p->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p->lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&p->lockCount);
        }
    }
    return this;
}
}   // namespace f4m_1409b88f0

// @f4 0x1409b89b0
// BSScrapArray<BSTTuple<BGSExplosion *,float> >::~BSScrapArray<BSTTuple<BGSExplosion *,float> >
namespace f4m_1409b89c0 {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSExplosionFloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1409b89c0

// @f4 0x1409b89e0
// BSScrapArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float> >::~BSScrapArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float> >
namespace f4m_1409b89f0 {
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1409b89f0

// @f4 0x1409b8a10
// BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1409b8a20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409b8a20

// @f4 0x1409b8a40
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocat   bstarray.inl:155
namespace f4m_1409b8a50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409b8a50

// @f4 0x1409b8c50
// AutoRegisterCombatObject<CombatSuppressiveFireBehavior>::`scalar deleting destructor'
namespace f4m_1409b8c60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8c60

// @f4 0x1409b8ca0
// AutoRegisterCreator<CombatSuppressiveFireBehavior,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409b8cb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8cb0

// @f4 0x1409b8cf0
// AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409b8d00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8d00

// @f4 0x1409b8d40
// BSTDerivedCreator<CombatSuppressiveFireBehavior,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409b8d50 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatSuppressiveFireBehavior_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409b8d50

// @f4 0x1409b8d90
// CombatBlackboardKey<CombatSuppressiveFireBehavior *>::`scalar deleting destructor'
namespace f4m_1409b8da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardKey_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409b8da0

// @f4 0x1409b8df0
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::`scalar deleting destructor'
namespace f4m_1409b8e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409b8e00

// @f4 0x1409b8e50
// CombatSuppressiveFireBehavior::`scalar deleting destructor'
namespace f4m_1409b8e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class CombatSuppressiveFireBehavior
{
public:
    virtual ~CombatSuppressiveFireBehavior();
    CombatSuppressiveFireBehavior* CombatSuppressiveFireBehavior_scalar_deleting_destructor(uint32_t deletionFlags);
};

void CombatSuppressiveFireBehavior_ClearSuppressor(CombatSuppressiveFireBehavior* behavior);
void CombatObjectBase_dtor(CombatSuppressiveFireBehavior* behavior);

inline CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior()
{
    CombatSuppressiveFireBehavior_ClearSuppressor(this);
    CombatObjectBase_dtor(this);
}

CombatSuppressiveFireBehavior* CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior_scalar_deleting_destructor(
    uint32_t deletionFlags)
{
    this->CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409b8e60

// @f4 0x1409b8f00
// BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409b8f10 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409b8f10

// @f4 0x1409b8f30
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409b8f40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409b8f40

// @f4 0x1409b8f60
// BSTDerivedCreator<CombatSuppressiveFireBehavior,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1409b8f70 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// Fires at where a target hides.  src: RTTI (vtable name); layout src: reasoned
class CombatSuppressiveFireBehavior : public CombatObjectBase {
public:
    CombatSuppressiveFireBehavior()
    {
    }
    ~CombatSuppressiveFireBehavior();

    uint8_t unknown10[0xc];
    Counter shots;
    Counter hits;
    FloatRange time;
    uint32_t unknown2c;
    Counter state;
    uint32_t unknown34;
};

// Allocates and constructs a new CombatSuppressiveFireBehavior.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(CombatSuppressiveFireBehavior)
    return memory ? new (memory) CombatSuppressiveFireBehavior : 0;
}
}   // namespace f4m_1409b8f70

// @f4 0x1409b8fe0
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::CreateObject   combatblackboard.h:58
namespace f4m_1409b8ff0 {
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}
}   // namespace f4m_1409b8ff0

// @f4 0x1409b8ff0
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::CreateObject   combatblackboard.h:57
namespace f4m_1409b9000 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts a null
// pointer in the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_2(void* owner, void** slot)
{
    new (slot) void*(0);
}
}   // namespace f4m_1409b9000

// @f4 0x1409b9000
// BSTDerivedCreator<CombatSuppressiveFireBehavior,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409b9010 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409b9010

// @f4 0x1409b9020
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::DestroyObject   combatblackboard.h:59
namespace f4m_1409b9030 {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject()
{
}
}   // namespace f4m_1409b9030

// @f4 0x1409b9030
// BSTArray<BSTTuple<BGSExplosion *,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1409b9040 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1409b9040

// @f4 0x1409b9040
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1409b9050 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1409b9050

// @f4 0x1409b9050
// CombatSuppressiveFireBehavior::GetClassType   combattacticalutilities.h:66
namespace f4m_1409b9060 {
extern uint32_t DAT_145a5d104;
extern const char DAT_142d0fe08[];
extern uint32_t DAT_145a5d100;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatSuppressiveFireBehavior_GetClassType()
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = CombatObjectBase_GenerateClassType(DAT_142d0fe08);
    }
    return DAT_145a5d100;
}
}   // namespace f4m_1409b9060

// @f4 0x1409b90a0
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::GetObjectSize   combatblackboard.h:56
namespace f4m_1409b90b0 {
// src: reasoned — constant 8
int CombatBlackboardMember_GetObjectSize()
{
    return 8;
}
}   // namespace f4m_1409b90b0

// @f4 0x1409b90b0
// Actor::GetSearchingInCombat   actor.h:798
namespace f4m_1409b90c0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetSearchingInCombat(Obj* self) { return (self->m_value >> 14) & 1; }
}   // namespace f4m_1409b90c0

// @f4 0x1409b90c0
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1409b90d0 {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle_1409b90d0
{
    ActorHandle_1409b90d0(const ActorHandle_1409b90d0& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat_1409b90d0
{
    ActorHandle_1409b90d0 first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_1409b90d0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray_1409b90d0
{
    bool BSTArray_Insert(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray_1409b90d0::BSTArray_Insert(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue)
{
    bool inserted = InsertUninit_1409b90d0(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat_1409b90d0));
    if (inserted)
        new (&static_cast<HandleFloat_1409b90d0*>(data)[aiIndex]) HandleFloat_1409b90d0(aValue);
    return inserted;
}
}   // namespace f4m_1409b90d0

// @f4 0x1409b9140
// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1409b9150 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x8);
}
}   // namespace f4m_1409b9150

// @f4 0x1409b9180
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::LoadObject   combatblackboard.inl:488
namespace f4m_1409b9190 {
void* CombatObjectT_Load(void* object);  // what the object gives

// src: reasoned name (the first parameter is the unused owner). Stores what the object gives in the result.
void CombatBlackboardMember_LoadObject(void* owner, void* object, void** result)
{
    *result = CombatObjectT_Load(object);
}
}   // namespace f4m_1409b9190

// @f4 0x1409b91a0
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::MergeObjects   combatblackboard.inl:470
namespace f4m_1409b91b0 {
void CombatBlackboardUtilities_MergeObjects(void* first, void* second);  // the call

// src: reasoned name. Calls 0x1409b91c0 with what both handles hold (the owner is unused).
void CombatBlackboardMember_MergeObjects(void* owner, void* const* first, void* const* second)
{
    CombatBlackboardUtilities_MergeObjects(*first, *second);
}
}   // namespace f4m_1409b91b0

// @f4 0x1409b91b0
// CombatBlackboardUtilities::MergeObjects   combatblackboard.inl:417
namespace f4m_1409b91c0 {
// src: reasoned name (variadic callback stub that always fails)
bool AlwaysFalseVariadic_1409b91c0(...)
{
    return false;
}
}   // namespace f4m_1409b91c0

// @f4 0x1409b91d0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1409b91e0 {
// src: reasoned name. An object with a uint32_t field at +0x8.
struct FieldHolder_u32_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t BSTArray_QAllocSize(const FieldHolder_u32_8* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b91e0

// @f4 0x1409b91e0
// CombatController::QCombatBehaviorController   combatcontroller.h:122
namespace f4m_1409b91f0 {
// src: reasoned name. An object with a void* field at +0x60.
struct FieldHolder_ptr_60 {
    char unk00[0x60];
    void* field;  // 60
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBehaviorController(const FieldHolder_ptr_60* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b91f0

// @f4 0x1409b91f0
// BGSAttractionRule::QCombatTarget   bgsattractionrule.h:62
namespace f4m_1409b9200 {
// src: reasoned name. An object with a uint8_t field at +0x2d.
struct FieldHolder_u8_2d {
    char unk00[0x2d];
    uint8_t field;  // 2d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BGSAttractionRule_QCombatTarget(const FieldHolder_u8_2d* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b9200

// @f4 0x1409b9200
// CombatSuppressiveFireBehavior::QFlag   combattacticalutilities.h:43
namespace f4m_1409b9210 {
bool CombatSuppressiveFireBehavior_QFlag(unsigned* flags, uint32_t mask)
{
    return (flags[12] & mask) != 0;
}
}   // namespace f4m_1409b9210

// @f4 0x1409b9210
// CombatSuppressiveFireBehavior::QRequester   combattacticalutilities.h:51
namespace f4m_1409b9220 {
// CombatSuppressiveFireBehavior_QRequester: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1409b9220 {
    Handle_1409b9220(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1409b9220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t handle;  // 20

    Handle_1409b9220 CombatSuppressiveFireBehavior_QRequester();
};

Handle_1409b9220 Object_1409b9220::CombatSuppressiveFireBehavior_QRequester()
{
    return Handle_1409b9220(handle);
}
}   // namespace f4m_1409b9220

// @f4 0x1409b9220
// CombatSuppressiveFireRequest::QSuppressiveFireBehavior   combattacticalutilities.h:91
namespace f4m_1409b9230 {
// src: reasoned name. An owner with an embedded member at +0x40.
struct MemberOwner40 {
    char unk00[0x40];
    char member[1];  // 40
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireRequest_QSuppressiveFireBehavior(MemberOwner40* owner)
{
    return owner->member;
}
}   // namespace f4m_1409b9230

// @f4 0x1409b9230
// CombatSuppressiveFireBehavior::QSuppressor   combattacticalutilities.h:50
namespace f4m_1409b9240 {
// CombatSuppressiveFireBehavior_QSuppressor: returns the 32-bit handle at +0x1C by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1409b9240 {
    Handle_1409b9240(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1409b9240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t handle;  // 1C

    Handle_1409b9240 CombatSuppressiveFireBehavior_QSuppressor();
};

Handle_1409b9240 Object_1409b9240::CombatSuppressiveFireBehavior_QSuppressor()
{
    return Handle_1409b9240(handle);
}
}   // namespace f4m_1409b9240

// @f4 0x1409b9240
// CombatSuppressiveFireRequest::QSuppressorArray   combattacticalutilities.h:101
namespace f4m_1409b9250 {
// Returns the object itself so callers can use the instance as the result.
struct PlacedObject;

PlacedObject* CombatSuppressiveFireRequest_QSuppressorArray(PlacedObject* object)
{
    return object;
}
}   // namespace f4m_1409b9250

// @f4 0x1409b9250
// CombatSuppressiveFireBehavior::QType   combattacticalutilities.h:60
namespace f4m_1409b9260 {
// src: reasoned name. An object with a uint32_t field at +0x2c.
struct FieldHolder_u32_2c {
    char unk00[0x2c];
    uint32_t field;  // 2c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatSuppressiveFireBehavior_QType(const FieldHolder_u32_2c* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b9260

// @f4 0x1409b9260
// CombatSuppressiveFireBehavior::QUseDialogue   combattacticalutilities.h:57
namespace f4m_1409b9270 {
// src: reasoned name. The fields this function touches.
struct Record_1409b9270 {
    char unk0[0x1c];
    uint32_t first;  // 1c
    uint32_t second;  // 20
};

// src: reasoned name. Whether the two counts differ.
bool CombatSuppressiveFireBehavior_QUseDialogue(const Record_1409b9270* record)
{
    return record->first != record->second;
}
}   // namespace f4m_1409b9270

// @f4 0x1409b9270
// CombatBlackboardMember<CombatBlackboardMemberBase,CombatSuppressiveFireBehavior *>::SaveObject   combatblackboard.inl:479
namespace f4m_1409b9280 {
void CombatObjectT_Save(void* first, void* second);  // the call

// src: reasoned name. Calls 0x14108bd10 with the first argument and what the handle holds (the owner is unused).
void CombatBlackboardMember_SaveObject(void* owner, void* first, void* const* second)
{
    CombatObjectT_Save(first, *second);
}
}   // namespace f4m_1409b9280

// @f4 0x1409b9280
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1409b9290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_1409b9290

// @f4 0x1409b92e0
// BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1409b92f0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_1409b92f0

// @f4 0x1409b9320
// BSTArrayInternal::SwapItems<BSTTuple<float,CombatController *>,16>::Swap   bstarray.inl:1231
namespace f4m_1409b9330 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_1409b9330

// @f4 0x142a73260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a73270 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a73270

// @f4 0x142a73290
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a732a0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a732a0

// @f4 0x142a732a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a732b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a732b0

// @f4 0x142a732b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a732c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a732c0

// @f4 0x142a732c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a732d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a732d0

// @f4 0x142a732d0
// `dynamic initializer for 'CombatEventT<CombatSuppressiveFireRequest>::uiEventID''   combatevent.inl:23
namespace f4m_142a732e0 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a732e0

// @f4 0x142a732f0
// `dynamic initializer for 'CombatSuppressiveFireBehaviorKey''   combattacticalutilities.cpp:60
namespace f4m_142a73300 {
struct KeyObject {
    void* vtable;
};

extern KeyObject CombatSuppressiveFireBehaviorKey_f;
extern char DAT_142d0fe88;
extern char DAT_142d0fec8;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_2();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatSuppressiveFireBehaviorKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatSuppressiveFireBehaviorKey() {
    CombatBlackboardMemberBase_ctor(&CombatSuppressiveFireBehaviorKey_f, &DAT_142d0fec8);
    CombatSuppressiveFireBehaviorKey_f.vtable = &DAT_142d0fe88;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_2();
    CombatBlackboardManager_AddMember(manager, &CombatSuppressiveFireBehaviorKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatSuppressiveFireBehaviorKey);
}
}   // namespace f4m_142a73300

// @f4 0x142a73370
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a73380 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a73380

// @f4 0x142a73390
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142a733a0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142a733a0

// @f4 0x142a733b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a733c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a733c0

// @f4 0x142a733d0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142a733e0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142a733e0

// @f4 0x142a733f0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142a73400 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142a73400

// @f4 0x142a73410
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a73420 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a73420

// @f4 0x142a73420
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a73430 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a73430

// @f4 0x142a73440
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a73450 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a73450

// @f4 0x142a73460
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a73470 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a73470

// @f4 0x142a73480
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a73490 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a73490

// @f4 0x142a734a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatSuppressiveFireBehavior''   combattacticalutilities.cpp:65
namespace f4m_142a734b0 {
extern unsigned char DAT_145a5d0c0[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatSuppressiveFireBehavior();

void init_registerCombatSuppressiveFireBehavior()
{
    AutoRegisterCombatObject_ctor(DAT_145a5d0c0);
    atexit_f(destroy_registerCombatSuppressiveFireBehavior);
}
}   // namespace f4m_142a734b0

// @f4 0x142a734c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a734d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5d0f4;
extern float DAT_145a5d0f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5d0f4 = fBS2HkScaleSC_f;
	DAT_145a5d0f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a734d0

// @f4 0x142a734f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a73500 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5d0e4;
extern float DAT_145a5d0e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5d0e4 = fHk2BSScaleSC;
	DAT_145a5d0e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a73500

// @f4 0x142bc5db0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5dc0 {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char DAT_1458cd038[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void destroy_HandleEntries()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(DAT_1458cd038);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc5dc0

// @f4 0x142bc5e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5e20

// @f4 0x142bc5e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5e30

// @f4 0x142bc5e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5e40

// @f4 0x142bc5e40
// `dynamic atexit destructor for 'CombatSuppressiveFireBehaviorKey''
namespace f4m_142bc5e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatSuppressiveFireBehaviorKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatSuppressiveFireBehaviorKey() { CombatBlackboardMemberBase_dtor(&CombatSuppressiveFireBehaviorKey_f); }
}   // namespace f4m_142bc5e50

// @f4 0x142bc5e50
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatSuppressiveFireBehavior''
namespace f4m_142bc5e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5d0c0;

void destroy_registerCombatSuppressiveFireBehavior()
{
    DAT_145a5d0c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5e60
