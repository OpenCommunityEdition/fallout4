#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include <type_traits>
#include "BSFixedString.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411b9b40
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1411b9b50 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411b9b50

// @f4 0x1411b9b60
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1411b9b70 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411b9b70

// @f4 0x1411b9ba0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1411b9bb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411b9bb0

// @f4 0x1411b9bb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411b9bc0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411b9bc0

// @f4 0x1411b9c00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411b9c10 {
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
}   // namespace f4m_1411b9c10

// @f4 0x1411b9c50
// CombatBehaviorContextCover::CombatBehaviorContextCover   combatbehaviorusecover.cpp:228
namespace f4m_1411b9c60 {
// Stand-in for the static blackboard base; its constructor is CombatStaticBlackboard_ctor.
struct CombatStaticBlackboard_FUN_1411cabd0
{
    CombatStaticBlackboard_FUN_1411cabd0() throw();
};

struct AITimer_1411b9c60
{
    AITimer_1411b9c60() throw() : fStart(-3.402823466e+38f), fDuration(-3.402823466e+38f) {}
    float fStart;
    float fDuration;
};

struct AITimeStamp_1411b9c60
{
    AITimeStamp_1411b9c60() throw() : fTime(-3.402823466e+38f) {}
    float fTime;
};

struct SmartPtr_1411b9c60
{
    SmartPtr_1411b9c60() throw() : p(0) {}
    void* p;
};

// src: PC_PDB_2019 0x1411b9c60
struct CombatBehaviorContextCover : CombatStaticBlackboard_FUN_1411cabd0
{
    CombatBehaviorContextCover() throw();

    SmartPtr_1411b9c60 spCoverLocation;                 // 0x00
    SmartPtr_1411b9c60 spSuppressiveFireBehavior;       // 0x08
    AITimer_1411b9c60 UpdateTimer;                      // 0x10
    AITimeStamp_1411b9c60 fEnteredCoverTimeStamp;       // 0x18
    AITimeStamp_1411b9c60 fAttackedFromCoverTimeStamp;  // 0x1c
    uint8_t ucAttackFromCoverFailedCount;               // 0x20
    bool bAttackLocationThreatened;                     // 0x21
    bool bAttackLocationInvalid;                        // 0x22
};

CombatBehaviorContextCover::CombatBehaviorContextCover() throw()
    : ucAttackFromCoverFailedCount(0), bAttackLocationThreatened(false), bAttackLocationInvalid(false)
{
}
}   // namespace f4m_1411b9c60

// @f4 0x1411ba8f0
// CombatBehaviorContextCover::LeaveCoverLocation   combatbehaviorusecover.cpp:376
namespace f4m_1411ba900 {
extern void CombatCoverLocation_UnreserveCoverLocation(void* object);
extern float DAT_142c4b1f4;

class Object_1411ba900
{
public:
    virtual void unk00();
    virtual void unk08();

    int32_t refCount;
};

struct Holder_1411ba900
{
    Object_1411ba900* object;
    uint64_t field08;
    uint64_t unk10;
    uint32_t value;
};

void CombatBehaviorContextCover_LeaveCoverLocation(Holder_1411ba900* holder)
{
    Object_1411ba900* object = holder->object;
    if (object)
    {
        CombatCoverLocation_UnreserveCoverLocation(object);
        object = holder->object;
        if (object)
        {
            holder->object = 0;
            if (_InterlockedDecrement((long*)&object->refCount) == 0)
                object->unk08();
        }
    }
    float defaultValue = DAT_142c4b1f4;
    uint32_t bits = *(uint32_t*)&defaultValue;
    holder->value = bits;
}
}   // namespace f4m_1411ba900

// @f4 0x1411ba950
// CombatBehaviorContextCover::EnteredCoverLocation   combatbehaviorusecover.cpp:390
namespace f4m_1411ba960 {
struct RefObject
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
    uint8_t unknown008[0x10];
    uint32_t unknown018;
    uint32_t unknown01c;
    uint8_t unknown020;
};

extern float DAT_142c4b1f4;
extern float AITimer_fTimer;

void CombatBehaviorContextCover_EnteredCoverLocation(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (previous != source)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
    float value = DAT_142c4b1f4;
    self->unknown01c = *(uint32_t*)&value;
    value = AITimer_fTimer;
    self->unknown018 = *(uint32_t*)&value;
    self->unknown020 = 0;
}
}   // namespace f4m_1411ba960

// @f4 0x1411ba9c0
// CombatBehaviorContextCover::ChangeCoverStance   combatbehaviorusecover.cpp:403
namespace f4m_1411ba9d0 {
class HandleManager;
class CombatSuppressiveFireBehavior;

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
    // Q14: the copy constructor is written out; with the implicit one the handle value is moved through eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (ACTOR_STANCE)
// src: reasoned name (the enumerators: only the values 2, 3 and 5 are used here)
enum ACTOR_STANCE
{
    ACTOR_STANCE_2 = 2,
    ACTOR_STANCE_3 = 3,
    ACTOR_STANCE_5 = 5
};

// src: PC_PDB_2019 (ActorStance)
class ActorStance
{
public:
    uint8_t ucStance;                   // 0
    uint8_t ucStanceModifier;           // 1
    bool bMirrored;                     // 2
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140db8e40
    ActorStance GetFullStance() const;
    // src: PC_PDB_2019 0x140db8e20
    void SetStance(ACTOR_STANCE aeStance);
    // src: PC_PDB_2019 0x140e04190
    bool EnterCover(ACTOR_STANCE aeStance, bool abMirrored, const NiPoint3& arOffset, float afTime);
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by hand at the end of the function.
// With a releasing destructor the proxy owns the release and the function comes out 8 bytes shorter.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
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

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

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
    uint32_t uiFlags;                   // 150  state flags
    uint32_t unk154;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: reasoned name (the zero point)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 (AITimer; 8 bytes)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    // A new time stamp lies before every time (-FLT_MAX), as in the CombatBehaviorContextCover constructor.
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatCoverLocation)
// src: reasoned layout (the cover point at 80 and its height at b0, with the point and height used in the current
// stance at 8c and b4, as CombatCoverLocation::Initialize sets them)
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();

    // src: reasoned name (sets the point used in the current stance; a height above -FLT_MAX replaces the cover's
    // own height, as in CombatCoverLocation::Initialize)
    void SetStanceLocation(const NiPoint3& arLocation, float afHeight)
    {
        // Q14: the point is copied member by member; as one assignment the height store is placed between the
        // point stores.
        kStanceLocation.x = arLocation.x;
        kStanceLocation.y = arLocation.y;
        kStanceLocation.z = arLocation.z;
        fStanceHeight = afHeight > -FLT_MAX ? afHeight : fHeight;
    }

    uint32_t uiRefCount;                // 08
    uint32_t unkc;                      // 0c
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
    NiPoint3 kLocation;                 // 80
    NiPoint3 kStanceLocation;           // 8c
    uint32_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    float fHeight;                      // b0
    float fStanceHeight;                // b4
};

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bbdc0
    void StopAttackFromCover();
    void ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection);

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411ba9d0
void CombatBehaviorContextCover::ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection)
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Q14: the reference the lookup added is kept in a plain pointer and dropped by hand at the end; held by an
    // owning holder with a destructor, the saved registers of the actor, the holder and the new stance rotate.
    Actor* pLookedUp = spattacker.spObject.m_pObject;
    // Q14: the calls go through a local copy of the attacker; through the proxy the pointer is read again from the
    // proxy after every call.
    Actor* pAttacker = spattacker.GetPointer();
    ActorStance stance = pAttacker->GetFullStance();
    // Only the stance changes when neither stance is stance 5 and the side stays the same; otherwise the actor
    // enters the cover again in the new stance.
    if (stance.ucStance != ACTOR_STANCE_5 && aeNewStance != ACTOR_STANCE_5 && abDirection == stance.bMirrored)
        pAttacker->SetStance(aeNewStance);
    else
        pAttacker->EnterCover(aeNewStance, abDirection, NiPoint3_ZERO, -FLT_MAX);
    StopAttackFromCover();
    if (stance.ucStance != aeNewStance) {
        // A new stance starts the attack from cover over.
        bAttackLocationThreatened = false;
        fAttackedFromCoverTimeStamp = AITimeStamp();
        // Stances 2 and 3 use the cover point itself and the cover's own height.
        if (aeNewStance == ACTOR_STANCE_2 || aeNewStance == ACTOR_STANCE_3) {
            CombatCoverLocation* pCoverLocation = spCoverLocation;
            // Q14: the height goes through the select of SetStanceLocation; copied straight from fHeight it is
            // moved through an integer register and the function is 4 bytes shorter.
            pCoverLocation->SetStanceLocation(pCoverLocation->kLocation, -FLT_MAX);
        }
    }
    // Drop the reference the lookup added.
    if (pLookedUp)
        pLookedUp->DecRefCount();
}
}   // namespace f4m_1411ba9d0

// @f4 0x1411bab50
// CombatBehaviorContextCover::CalcChangeStanceChance   combatbehaviorusecover.cpp:430
namespace f4m_1411bab60 {
struct CombatCoverLocation;            // src: PDB 1.10.155
struct CombatSuppressiveFireBehavior;  // src: PDB 1.10.155

template <typename T>
struct NiPointer  // src: PDB 1.10.155
{
  T* m_pObject;
};

struct AITimer  // src: PDB 1.10.155
{
  float fStartTime;
  float fTargetTime;
};

struct AITimeStamp  // src: PDB 1.10.155
{
  float fTimeStamp;
};

// src: PDB 1.10.155
struct CombatBehaviorContextCover
{
  NiPointer<CombatCoverLocation> spCoverLocation;                     // 0x00
  NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x08
  AITimer UpdateTimer;                                                // 0x10
  AITimeStamp fEnteredCoverTimeStamp;                                 // 0x18
  AITimeStamp fAttackedFromCoverTimeStamp;                            // 0x1c
  unsigned char ucAttackFromCoverFailedCount;                         // 0x20
  bool bAttackLocationThreatened;                                     // 0x21
  bool bAttackLocationInvalid;                                        // 0x22

  float CalcChangeStanceChance();  // src: PDB 1.10.155
};

extern "C" float CombatAIFormulas_CalcCoverChangeStanceChance();  // CombatAIFormulas::CalcCoverChangeStanceChance  // src: PDB 1.10.155
extern "C" float CombatAIFormulas_Approach(float afValue, float afDesiredValue, float afPercent);  // CombatAIFormulas::Approach  // src: PDB 1.10.155

extern "C" const float DAT_142c48d60;
extern "C" float DAT_143720de0;

// CombatBehaviorContextCover::CalcChangeStanceChance  // src: PDB 1.10.155
float CombatBehaviorContextCover::CalcChangeStanceChance()
{
  float chance = 0.0f;
  if (spCoverLocation.m_pObject != nullptr && ucAttackFromCoverFailedCount <= 0)
  {
    chance = CombatAIFormulas_CalcCoverChangeStanceChance();
    if (chance > 0.0f && (bAttackLocationThreatened || bAttackLocationInvalid))
      chance = CombatAIFormulas_Approach(chance, DAT_142c48d60, DAT_143720de0);
  }
  return chance;
}
}   // namespace f4m_1411bab60

// @f4 0x1411bb140
// CombatBehaviorContextCover::CalcChangeCoverChance   combatbehaviorusecover.cpp:542
namespace f4m_1411bb150 {
float Lerp(float a, float b, float t);
extern float DAT_1437212a8;

class CombatAIFormulas
{
public:
    static float CalcCoverChangeCoverChance();
};

class CombatBehaviorContextCover
{
public:
    float CalcChangeCoverChance() const;

    void* pCoverLocation;
    char pad8[0x20 - 8];
    uint8_t uiCoverAttempts;
    uint8_t pad21;
    bool bCoverExposed;
};

// src: PC_PDB_2019 0x1411bb150
float CombatBehaviorContextCover::CalcChangeCoverChance() const
{
    float fResult = 0.0f;
    if (pCoverLocation)
    {
        float fChance = CombatAIFormulas::CalcCoverChangeCoverChance();
        if (fChance > fResult && (bCoverExposed || uiCoverAttempts > 0))
            fResult = Lerp(fChance, 1.0f, DAT_1437212a8);
        else
            fResult = fChance;
    }
    return fResult;
}
}   // namespace f4m_1411bb150

// @f4 0x1411bbba0
// CombatBehaviorContextCover::CheckAtCoverLocation   combatbehaviorusecover.cpp:699
namespace f4m_1411bbbb0 {
// Same code as 0x14042bb70 (matched). Original name unknown.

bool CombatBehaviorContextCover_CheckAtCoverLocation(void *const *block)
{
    return block[0] != 0;
}
}   // namespace f4m_1411bbbb0

// @f4 0x1411bbbb0
// CombatBehaviorContextCover::CheckShouldFail   combatbehaviorusecover.cpp:706
namespace f4m_1411bbbc0 {
struct CombatCoverState
{
    uint64_t unk00, unk08, unk10, unk18;
    uint8_t unk20;
    bool coverLost;                     // 0x21
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    CombatCoverState* coverState;       // 0x48
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorContextCover
{
public:
    bool CombatBehaviorContextCover_CheckShouldFail() const;

    uint64_t unk00, unk08, unk10, unk18;
    uint8_t coverPhase;                 // 0x20
};

// Condition of the "Check Should Fail" node of the cover behavior.
bool CombatBehaviorContextCover::CombatBehaviorContextCover_CheckShouldFail() const
{
    return coverPhase > 1 || (coverPhase != 0 && CombatBehaviorController_pCurrentThread->behavior->controller->coverState->coverLost);
}
}   // namespace f4m_1411bbbc0

// @f4 0x1411bbc00
// CombatBehaviorContextCover::StartAttackFromCover   combatbehaviorusecover.cpp:715
namespace f4m_1411bbc10 {
class Actor;

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_hNull;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long uiRefCount;
};

enum ACTOR_STANCE { ACTOR_STANCE_2 = 2, ACTOR_STANCE_3 = 3 };

class Actor {
public:
    void SetStance(ACTOR_STANCE aeStance);
    uint32_t GetStance() const { return uiFlags134 & 0x3800; }

    uint64_t pad00[4];
    BSHandleRefObject kRefObject;   // 0x20
    uint8_t pad30[0x104];
    uint32_t uiFlags134;            // 0x134
};

template <class T>
class NiPointer {
public:
    NiPointer() {}

    T* m_pObject;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arOut);
};
namespace CombatCoverActorUtilities { bool StartAttackFromCover(Actor* apActor); }

struct CachedActorRef {
    Actor* pCached;
    ActorHandle hActor;

    CachedActorRef(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached), hActor(arHandle) {}
};

struct ScopedActorPtr {
    NiPointer<Actor> spActor;
    Actor* pActor;

    ScopedActorPtr(const CachedActorRef& arRef) {
        spActor.m_pObject = 0;
        Actor* pRes = arRef.pCached;
        if (arRef.hActor.uiHandle != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pRes = spActor.m_pObject;
        }
        pActor = pRes;
    }

    Actor* const& GetPtr() const { return pActor; }
    Actor* operator->() const { return GetPtr(); }
};

struct CombatTargetLocation {
    uint8_t pad00[0x20];
    float fZ;   // 0x20
};

class CombatController {
public:
    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CachedActorRef GetAttacker() const {
        ActorHandle hLocal = GetAttackerHandle();
        Actor* pCached = pCachedAttacker;
        return CachedActorRef(pCached, pCached ? BSUntypedPointerHandle_hNull : hLocal);
    }

    uint64_t pad00[13];
    ActorHandle hAttacker;              // 0x68
    uint32_t pad6C;
    uint64_t pad70[8];
    CombatTargetLocation* pTargetLocation;  // 0xb0
    uint64_t padB8[24];
    Actor* pCachedAttacker;             // 0x178
};

class CombatBehaviorController {
public:
    uint64_t pad00[13];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread {
public:
    CombatController* GetCombatController() const { return pController->pCombatController; }

    uint64_t pad00[43];
    CombatBehaviorController* pController;  // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatCoverEdge {
    uint8_t GetCoverHeight(float afOffset) const;
    uint8_t pad00[0x44];
    float fEdgeZ;   // 0x44
};

class CombatCoverLocation {
public:
    float GetCoverWorldHeight() const;
    uint8_t pad00[0x10];
    CombatCoverEdge kEdge;      // 0x10
    uint8_t pad58[0x30];
    float fZ;                   // 0x88
    uint8_t pad8C[0x1c];
    uint32_t eType;             // 0xa8
    uint32_t padAC;
    float fOffset;              // 0xb0
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

template <class T>
class NiPointerPlain {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct AITimer { uint8_t data[8]; };
struct AITimeStamp { float fTime; };

class CombatBehaviorContextCover {
public:
    bool StartAttackFromCover();

    NiPointerPlain<CombatCoverLocation> spCoverLocation;
    NiPointerPlain<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// src: PC_PDB_2019 0x1411bbc10
bool CombatBehaviorContextCover::StartAttackFromCover()
{
    ScopedActorPtr spattacker(CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker());
    Actor* pAttacker = spattacker.pActor;
    Actor* pOwned = spattacker.spActor.m_pObject;
    CombatTargetLocation* pTarget = CombatBehaviorController_pCurrentThread->GetCombatController()->pTargetLocation;

    if (pAttacker->GetStance() == 0x1000 && pTarget) {
        CombatCoverLocation* pLoc = spCoverLocation;
        float fBase = pLoc->kEdge.fEdgeZ * 0.0f + pLoc->fZ;
        uint8_t ucHeight = pLoc->kEdge.GetCoverHeight(pLoc->fOffset);
        if (ucHeight + fBase > pTarget->fZ) {
            pAttacker->SetStance(ACTOR_STANCE_3);
            goto start;
        }
    }
    if (pAttacker->GetStance() == 0x1800 && spCoverLocation->eType == 2 && pTarget &&
        !(spCoverLocation->GetCoverWorldHeight() >= pTarget->fZ)) {
        pAttacker->SetStance(ACTOR_STANCE_2);
    }
start:
    bool bStarted = CombatCoverActorUtilities::StartAttackFromCover(pAttacker);
    if (bStarted && spSuppressiveFireBehavior) {
        spSuppressiveFireBehavior->StartedSuppression();
    }
    if (pOwned) {
        pOwned->kRefObject.DecRefCount();
    }
    return bStarted;
}
}   // namespace f4m_1411bbc10

// @f4 0x1411bbdb0
// CombatBehaviorContextCover::StopAttackFromCover   combatbehaviorusecover.cpp:736
namespace f4m_1411bbdc0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatCoverActorUtilities::StopAttackFromCover)
namespace CombatCoverActorUtilities
{
    void StopAttackFromCover(Actor* apActor) throw();
}

// src: PC_PDB_2019 (CombatBehaviorContextCover)
class CombatBehaviorContextCover
{
public:
    void StopAttackFromCover();
};

// Ends the attacker's attack from cover.
// src: PC_PDB_2019 0x1411bbdc0
void CombatBehaviorContextCover::StopAttackFromCover()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (spattacker)
        CombatCoverActorUtilities::StopAttackFromCover(spattacker);
}
}   // namespace f4m_1411bbdc0

// @f4 0x1411bbe80
// CombatBehaviorContextCover::SetAttackFromCoverResult   combatbehaviorusecover.cpp:746
namespace f4m_1411bbe90 {
extern "C" float AITimer_fTimer; // Current AI time.

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

    void Reset()
    {
        if (T* previous = object) {
            object = 0;
            previous->DecRefCount();
        }
    }

private:
    T* object;
};

class CombatCoverEdgeSegment {
public:
    bool AllowsAttackOverCover() const { return (static_cast<uint32_t>(flags) >> 2 & 1) != 0; }

private:
    uint32_t type;
    uint16_t coverRange;
    int16_t flags;
    char remainingSegmentData[0x20 - 8];
};

class CombatCoverLocation : public NiRefObject {
public:
    bool AllowsAttackFromCover() const { return (flags >> 10 & 1) != 0; }
    bool AllowsAttackOverCover() const { return segment.AllowsAttackOverCover(); }

private:
    char coverEdge[0x58];
    CombatCoverEdgeSegment segment;
    char locationData[0xac - 0x88];
    uint32_t flags;
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    void ClearSuppressor();
};

class CombatBehaviorContextCover {
public:
    void SetAttackFromCoverResult(bool success);

private:
    NiPointer<CombatCoverLocation> coverLocation;
    NiPointer<CombatSuppressiveFireBehavior> suppressiveFireBehavior;
    AITimeStamp lastStanceChangeTime;
    AITimeStamp lastPositionChangeTime;
    AITimeStamp enteredCoverTime;
    AITimeStamp lastAttackFromCoverTime;
    uint8_t consecutiveAttackFailures;
};

// src: PC_PDB_2019 0x1411bbe90
void CombatBehaviorContextCover::SetAttackFromCoverResult(bool success)
{
    consecutiveAttackFailures = success ? 0 : consecutiveAttackFailures + 1;
    lastAttackFromCoverTime = AITimeStamp(AITimer_fTimer);

    if (suppressiveFireBehavior.get() &&
        (!coverLocation.get() || !coverLocation->AllowsAttackFromCover() || coverLocation->AllowsAttackOverCover())) {
        suppressiveFireBehavior->ClearSuppressor();
        suppressiveFireBehavior.Reset();
    }
}
}   // namespace f4m_1411bbe90

// @f4 0x1411bc660
// CombatBehaviorContextCover::StopSuppressiveFireBehavior   combatbehaviorusecover.cpp:863
namespace f4m_1411bc670 {
extern "C" void CombatSuppressiveFireBehavior_ClearSuppressor(void* self);

struct RefCounted_1411bc670 {
    void* vtable;
    volatile long refCount;
};

struct Holder_1411bc670 {
    uint64_t unk00;
    RefCounted_1411bc670* ptr;
};

extern "C" void CombatBehaviorContextCover_StopSuppressiveFireBehavior(Holder_1411bc670* self)
{
    RefCounted_1411bc670* p = self->ptr;
    if (p != nullptr) {
        CombatSuppressiveFireBehavior_ClearSuppressor(p);
        RefCounted_1411bc670* q = self->ptr;
        if (q != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                typedef void (*DtorFn)(RefCounted_1411bc670*);
                DtorFn fn = reinterpret_cast<DtorFn>(vtbl[1]);
                fn(q);
            }
        }
    }
}
}   // namespace f4m_1411bc670

// @f4 0x1411bc6b0
// CombatBehaviorContextCover::SaveGame   combatbehaviorusecover.cpp:889
namespace f4m_1411bc6c0 {
extern "C" void CombatStaticBlackboard_SaveGame(void* self);
extern "C" void CombatObjectT_Save(void* self, void* value);
extern "C" void CombatObjectT_Save_2(void* self, void* value);
extern "C" void AITimeStamp_SaveGame(void* self, void* arg);
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_1411bc6c0 {
    void* field_00;
    void* field_08;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint8_t field_20;
    uint8_t field_21;
    uint8_t field_22;
};

struct Dst_1411bc6c0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatBehaviorContextCover_SaveGame(Src_1411bc6c0* src, Dst_1411bc6c0* dst)
{
    CombatStaticBlackboard_SaveGame(src);
    CombatObjectT_Save(dst, src->field_00);
    CombatObjectT_Save_2(dst, src->field_08);
    AITimeStamp_SaveGame(&src->field_18, dst);
    AITimeStamp_SaveGame(&src->field_1c, dst);
    AITimer_SaveGame(&src->field_10, dst);

    uint32_t idx = dst->size + 1;
    uint8_t b0 = src->field_20;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b0;
    dst->size = idx;

    uint8_t b1 = src->field_21;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->field_22;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;
}
}   // namespace f4m_1411bc6c0

// @f4 0x1411bc7a0
// CombatBehaviorContextCover::LoadGame   combatbehaviorusecover.cpp:907
namespace f4m_1411bc7b0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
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

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)
class CombatObjectSharedSaveLoadManager;

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
class CombatSuppressiveFireBehavior : public CombatSharedObject {
};

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// A countdown in game time.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorAccessors)
class CombatBehaviorAccessors {
};

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase : public CombatBehaviorAccessors {
};

// A context whose blackboard members follow it on the stack.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// The blackboard members of a context.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatBehaviorStaticBlackboard)
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// src: PC_PDB_2019 (CombatBehaviorContext)
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the cover behaviors.  src: PC_PDB_2019 CombatBehaviorContextCover
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// Reads the blackboard, the cover location, the suppressive fire behavior, the timers and the flags from a save game.
// src: PC_PDB_2019 0x1411bc7b0
void CombatBehaviorContextCover::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextCover>::LoadGame(apLoadGameBuffer);
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressiveFireBehavior = static_cast<CombatSuppressiveFireBehavior*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    fEnteredCoverTimeStamp.LoadGame(apLoadGameBuffer);
    fAttackedFromCoverTimeStamp.LoadGame(apLoadGameBuffer);
    UpdateTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ucAttackFromCoverFailedCount, sizeof(ucAttackFromCoverFailedCount), sizeof(ucAttackFromCoverFailedCount));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationThreatened, sizeof(bAttackLocationThreatened), sizeof(bAttackLocationThreatened));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationInvalid, sizeof(bAttackLocationInvalid), sizeof(bAttackLocationInvalid));
}
}   // namespace f4m_1411bc7b0

// @f4 0x1411bd3a0
// CombatBehaviorFindCover::Exit   combatbehaviorusecover.cpp:1059
namespace f4m_1411bd3b0 {
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatPath : public NiRefObject
{
public:
    void Fail();
};

class CombatCoverSearch : public NiRefObject {};
class CombatCoverSearchResult : public NiRefObject {};
class CombatCoverLocation : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }
};
class CombatSuppressiveFireBehavior : public NiRefObject {};

extern const float DAT_142c4b1f4;
extern float AITimer_fTimer;

class AITimer
{
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp
{
public:
    AITimeStamp() : fTime(DAT_142c4b1f4) {}
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }

    float fTime;
};

class CombatBehaviorContextCover
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorTreeNode;

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct StackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;
    uint32_t pad04;
    Frame* pHeap;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            CombatBehaviorThread* pT = pThread;
            uint64_t ullFrame = uiFrame;
            return (T*)(pT->Stack.pBuffer + pT->StackFrameArray.GetData()[static_cast<uint32_t>(ullFrame)].second);
        }

        CombatBehaviorThread* pThread;
        uint64_t uiFrame;
    };

    CombatBehaviorStack Stack;
    StackFrameArray StackFrameArray;
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eState;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Context>
class CombatBehaviorContextAction
{
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Exit();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd3b0
void CombatBehaviorFindCover::Exit()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->eState == 0)
    {
        CombatCoverLocation* pCover = spCoverLocation;
        CombatBehaviorContextCover* context = thread->ContextPtr.Get<CombatBehaviorContextCover>();
        context->spCoverLocation = pCover;
        context->fAttackedFromCoverTimeStamp = AITimeStamp();
        context->fEnteredCoverTimeStamp = AITimeStamp::Now();
        context->ucAttackFromCoverFailedCount = 0;
    }
    else if (spPath)
    {
        spPath->Fail();
    }
}
}   // namespace f4m_1411bd3b0

// @f4 0x1411bd480
// CombatBehaviorFindCover::SaveGame   combatbehaviorusecover.cpp:1108
namespace f4m_1411bd490 {
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t CombatObjectT_Save_2(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorFindCover_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    CombatObjectT_Save(arg2, value131);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    CombatObjectT_Save(arg2, value321);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    CombatObjectT_Save(arg2, value441);
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    CombatObjectT_Save(arg2, value561);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    CombatObjectT_Save_2(arg2, value681);
    AITimer_SaveGame(arg1 + 0x28, arg2);
    const float value921 = *reinterpret_cast<const float*>(arg1 + 0x30);
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value971 + 4) <= value1031)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value971 + 4));
    }
    const uint32_t value1181 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value1181) + value1211) = value921;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value971 + 4);
    return value1211;
}
}   // namespace f4m_1411bd490

// @f4 0x1411bd520
// CombatBehaviorFindCover::LoadGame   combatbehaviorusecover.cpp:1123
namespace f4m_1411bd530 {
// src: PC_PDB_2019 0x1411bd530 (declaration types; members are read and written at byte offsets)

uint8_t* CombatObjectT_Load(uint8_t*);
uint8_t* CombatObjectT_Load_2(uint8_t*);
void BGSLoadGameBuffer_LoadDataEndian(uint8_t*, uint8_t*, uint32_t, uint32_t);
void AITimer_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorFindCover_LoadGame(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    uint8_t* r12;
    uint64_t t13;
    int32_t r14;
    r0 = CombatObjectT_Load(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = CombatObjectT_Load(a1);
    t4 = *(uint64_t*)(self + 0x8);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x8) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = CombatObjectT_Load(a1);
    t7 = *(uint64_t*)(self + 0x10);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v2 = r6;
        } else {
            v2 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = CombatObjectT_Load(a1);
    t10 = *(uint64_t*)(self + 0x18);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v3 = r9;
        } else {
            v3 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    r12 = CombatObjectT_Load_2(a1);
    t13 = *(uint64_t*)(self + 0x20);
    if ((t13 != (uint64_t)r12)) {
        if (((uint64_t)r12 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r12 + 0x8));
            v4 = r12;
        } else {
            v4 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    AITimer_LoadGame((self + 0x28), a1);
    BGSLoadGameBuffer_LoadDataEndian(a1, (self + 0x30), 4, 4);
}
}   // namespace f4m_1411bd530

// @f4 0x1411be880
// CombatBehaviorCoverFlank::Update   combatbehaviorusecover.cpp:1350
namespace f4m_1411be890 {
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration)
    {
        Start(afDuration);
    }

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    static float AITimer_fTimer;

    float fStartTime;
    float fDuration;
};

template <class T>
class CombatBlackboardKey
{
public:
    uint32_t index;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

struct CombatCoverSearch
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t searchState;
    uint32_t resultState;
};

struct CombatGroupData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    CombatBlackboard* pBlackboard;
};

struct CombatController
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroupData* pGroupData;
};

struct CombatBehaviorThreadData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    CombatController* pController;
};

struct CombatBehaviorThread
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorThreadData* pData;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern float DAT_143721248;
extern CombatBlackboardKey<AITimer> CoverFlankRestrictionTimerKey_f;

namespace CombatBehaviorTreeUtils
{
    inline CombatController* GetCombatController()
    {
        return CombatBehaviorController_pCurrentThread->pData->pController;
    }

    inline CombatBlackboard* GetCombatBlackboard()
    {
        return GetCombatController()->pGroupData->pBlackboard;
    }
}

class CombatBehaviorFindCover
{
public:
    void Update();

    CombatCoverSearch* pCoverSearch;
};

class CombatBehaviorCoverFlank : public CombatBehaviorFindCover
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1411be890
void CombatBehaviorCoverFlank::Update()
{
    CombatBehaviorFindCover::Update();
    if (pCoverSearch->searchState == 2 && pCoverSearch->resultState != 2)
    {
        CombatBlackboard* blackboard = CombatBehaviorTreeUtils::GetCombatBlackboard();
        blackboard->Set(CoverFlankRestrictionTimerKey_f, AITimer(DAT_143721248));
    }
}
}   // namespace f4m_1411be890

// @f4 0x1411bf180
// CombatBehaviorCoverRush::SaveGame   combatbehaviorusecover.cpp:1453
namespace f4m_1411bf190 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatObjectT_Save_2(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorCoverRush_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatObjectT_Save_2(auiArg1, apThis->u8);
	AITimer_SaveGame(&apThis->k10, auiArg1);
}
}   // namespace f4m_1411bf190

// @f4 0x1411bf1d0
// CombatBehaviorCoverRush::LoadGame   combatbehaviorusecover.cpp:1464
namespace f4m_1411bf1e0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1411bf1e0 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_1411bf1e0* CombatObjectT_Load(void* src) throw();
extern RefObj_1411bf1e0* CombatObjectT_Load_2(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();

struct Holder_1411bf1e0 {
    RefObj_1411bf1e0* a;
    RefObj_1411bf1e0* b;
    char f10[1];
};

void CombatBehaviorCoverRush_LoadGame(Holder_1411bf1e0* self, void* src)
{
    RefObj_1411bf1e0* n = CombatObjectT_Load(src);
    RefObj_1411bf1e0* old = self->a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        self->a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load_2(src);
    old = self->b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        self->b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(self->f10, src);
}
}   // namespace f4m_1411bf1e0

// @f4 0x1411bf270
// CombatBehaviorCoverRush::StartPath   combatbehaviorusecover.cpp:1441
namespace f4m_1411bf280 {
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float DAT_142c4b1f4;

struct CombatController;
extern "C" void CombatController_ClearStance(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer& operator=(T* pOther) {
        if (m_pObject != pOther) {
            if (pOther) {
                pOther->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pOther;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(DAT_142c4b1f4);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorControllerHolder {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorControllerHolder* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void StartPath();
};

// src: PC_PDB_2019 0x1411bf280
void CombatBehaviorCoverRush::StartPath() {
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pHolder->pController);

    pPath->Start();
}
}   // namespace f4m_1411bf280

// @f4 0x1411bf9a0
// CombatBehaviorCoverPairedRush::SaveGame   combatbehaviorusecover.cpp:1553
namespace f4m_1411bf9b0 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorCoverPairedRush_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_1411bf9b0

// @f4 0x1411bf9e0
// CombatBehaviorCoverPairedRush::LoadGame   combatbehaviorusecover.cpp:1563
namespace f4m_1411bf9f0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorCoverPairedRush_LoadGame.
struct PointerAndMember_1411bf9f0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorCoverPairedRush_LoadGame(void* a_source);
};

void PointerAndMember_1411bf9f0::CombatBehaviorCoverPairedRush_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&m_member, a_source);
}
}   // namespace f4m_1411bf9f0

// @f4 0x1411bfa40
// CombatBehaviorCoverPairedRush::StartPath   combatbehaviorusecover.cpp:1541
namespace f4m_1411bfa50 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float DAT_142c4b1f4;

struct CombatController;
extern "C" void CombatController_ClearStance(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer& operator=(T* pOther) {
        if (m_pObject != pOther) {
            if (pOther) {
                pOther->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pOther;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(DAT_142c4b1f4);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorControllerHolder {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorControllerHolder* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void CombatBehaviorCoverPairedRush_StartPath();
};

// src: PC_PDB_2019 0x1411bfa50
void CombatBehaviorCoverRush::CombatBehaviorCoverPairedRush_StartPath() {
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pHolder->pController);

    pPath->Start();
}



}   // namespace f4m_1411bfa50

// @f4 0x1411c08c0
// CombatBehaviorChangeCoverPosition::Exit   combatbehaviorusecover.cpp:1764
namespace f4m_1411c08d0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void CombatController_ClearStance();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
public:
    void Fail();
};

class CombatCoverLocation : public NiRefObject {
};

class CombatSuppressiveFireBehavior;

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}

    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }

    float fTime;
};

class CombatBehaviorContextCover {
public:
    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext() { return reinterpret_cast<T*>(CombatBehaviorController_pCurrentThread->CurrentContext.Get()); }
};

class CombatBehaviorChangeCoverPosition : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Exit();

    NiPointer<CombatPath> spPath;                      // +0x00
    NiPointer<CombatCoverLocation> spCoverLocation;    // +0x08
    unsigned int uiConnectedCoverDirection;            // +0x10
    AITimer CheckCoverLocationTimer;                   // +0x14
};

// src: PC_PDB_2019 0x1411c08d0
void CombatBehaviorChangeCoverPosition::Exit()
{
    if (CombatBehaviorController_pCurrentThread->uiResult == 0) {
        CombatCoverLocation* pCoverLocation = spCoverLocation;
        CombatBehaviorContextCover* pContext = GetContext();
        pContext->spCoverLocation = pCoverLocation;
        pContext->fAttackedFromCoverTimeStamp = AITimeStamp(-FLT_MAX);
        pContext->fEnteredCoverTimeStamp = AITimeStamp::Now();
        pContext->ucAttackFromCoverFailedCount = 0;
    } else if (spPath) {
        spPath->Fail();
        if (!GetContext()->spCoverLocation) {
            CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
        }
    }
}
}   // namespace f4m_1411c08d0

// @f4 0x1411c09e0
// CombatBehaviorChangeCoverPosition::SaveGame   combatbehaviorusecover.cpp:1781
namespace f4m_1411c09f0 {
// Byte buffer: the used byte count and the capacity are both counted in bytes.
// Fields not touched by this routine are left as an opaque header.
struct ByteBuffer {
    uint64_t header;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Source record: two 64-bit values, a 32-bit tag, and a sub-object at offset 0x14.
struct Record {
    uint64_t first;
    uint64_t second;
    uint32_t tag;
    uint32_t subObject[2];
};

void CombatObjectT_Save(ByteBuffer* out, uint64_t value);
void AITimer_SaveGame(void* subObject, ByteBuffer* out);
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* out, uint32_t requiredSize);

void CombatBehaviorChangeCoverPosition_SaveGame(Record* record, ByteBuffer* out)
{
    CombatObjectT_Save(out, record->first);
    CombatObjectT_Save(out, record->second);
    AITimer_SaveGame(record->subObject, out);

    uint32_t value = record->tag;
    uint32_t newSize = out->size + 4;
    if (newSize > out->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(out, newSize);
    }
    *(uint32_t*)((uint8_t*)out->data + out->size) = value;
    out->size = newSize;
}
}   // namespace f4m_1411c09f0

// @f4 0x1411c0a60
// CombatBehaviorChangeCoverPosition::LoadGame   combatbehaviorusecover.cpp:1793
namespace f4m_1411c0a70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_1411c0a70 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_1411c0a70* CombatObjectT_Load(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(void* src, void* dst, int a, int b) throw();

struct Holder_1411c0a70 {
    RefObj_1411c0a70* a;
    RefObj_1411c0a70* b;
    uint32_t f10;
    char f14[4];
    void CombatBehaviorChangeCoverPosition_LoadGame(void* src);
};

void Holder_1411c0a70::CombatBehaviorChangeCoverPosition_LoadGame(void* src)
{
    RefObj_1411c0a70* n = CombatObjectT_Load(src);
    RefObj_1411c0a70* old = a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(src);
    old = b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(f14, src);
    BGSLoadGameBuffer_LoadDataEndian(src, &f10, 4, 4);
}
}   // namespace f4m_1411c0a70

// @f4 0x1411c1280
// CombatBehaviorAttackFromCover::ProcessEvent   combatbehaviorusecover.cpp:1912
namespace f4m_1411c1290 {
// src: PC_PDB_2019 0x1411c1290
// CombatBehaviorAttackFromCover::ProcessEvent -- handle a suppressive fire request.

extern float DAT_1437214a0;
extern float AITimer_fTimer;

class CombatController;
class Actor;
class CombatSuppressiveFireBehavior;
class CombatBehaviorContextCover;

struct CombatFlagsT {
    uint32_t value;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class A>
class BSTArray {
public:
    template <class U, class V>
    uint32_t Add(U value, V controller);
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;
    char gap0[0x18 - sizeof(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>)];
    Actor* pActor;
    char gap1[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    char gap2[4];
    CombatFlagsT Flags;
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct SuppressorEntry {
    float fScore;
    uint32_t uiPad;
    uint32_t uiOffset;
    uint32_t uiPad2;
};

struct SuppressorArray {
    void* pBase;
    uint32_t uiCount;
    uint32_t uiPad;
    uint32_t uiFlags;
    uint32_t uiPad2;
    SuppressorEntry* pEntries;
};

struct SuppressionOwner {
    char gap[0x68];
    CombatController* pController;
};

struct SuppressionState {
    char gap0[0x128];
    SuppressorArray* pArray;
    uint32_t uiIndex;
    char gap1[0x24];
    SuppressionOwner* pOwner;
};

extern __declspec(thread) SuppressionState* CombatBehaviorController_pCurrentThread;

class CombatBehaviorAttackFromCover {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);
private:
    char gap0[0xc];
    float fAttackTime;
    float fWaitTime;
};

void CombatBehaviorAttackFromCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest)
{
    const bool suppress = ((arRequest.Flags.value >> 29) & 1) != 0;
    if (suppress) {
        SuppressionState* state = CombatBehaviorController_pCurrentThread;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        if (target->StartSuppressiveFireBehavior(arRequest)) {
            arRequest.spBehavior->StartedSuppression();
            const float wait = DAT_1437214a0;
            fAttackTime = AITimer_fTimer;
            fWaitTime = wait;
        }
    } else {
        SuppressionState* state = CombatBehaviorController_pCurrentThread;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        const float score = target->CalculateSuppressiveFireScore(arRequest);
        if (score > 0.0f)
            arRequest.SuppressorArray.Add(score, CombatBehaviorController_pCurrentThread->pOwner->pController);
    }
}
}   // namespace f4m_1411c1290

// @f4 0x1411c15c0
// CombatBehaviorAttackFromCover::SaveGame   combatbehaviorusecover.cpp:1963
namespace f4m_1411c15d0 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorAttackFromCover_SaveGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_SaveGame(p + 4, arg);
    AITimer_SaveGame(p + 0xc, arg);
    CombatObjectT_Save(arg, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace f4m_1411c15d0

// @f4 0x1411c1610
// CombatBehaviorAttackFromCover::LoadGame   combatbehaviorusecover.cpp:1974
namespace f4m_1411c1620 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two floats read from a source by AITimer_LoadGame (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(FloatPair* a_pair, void* a_source);

// Two float pairs at +4 and +0xc and a reference-counted pointer at +0x18, all set from one source by CombatBehaviorAttackFromCover_LoadGame.
struct PairsAndPointer_1411c1620
{
	int                    unk00;      // 00
	FloatPair              m_first;    // 04
	FloatPair              m_second;   // 0C
	NiPointer<NiRefObject> m_pointer;  // 18

	void CombatBehaviorAttackFromCover_LoadGame(void* a_source);
};

void PairsAndPointer_1411c1620::CombatBehaviorAttackFromCover_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_first, a_source);
	AITimer_LoadGame(&m_second, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1411c1620

// @f4 0x1411c1680
// CombatBehaviorBlindFireFromCover::Enter   combatbehaviorusecover.cpp:2015
namespace f4m_1411c1690 {
// src: PC_PDB_2019 0x1411c1690
// void CombatBehaviorBlindFireFromCover::Enter() (Game/AI/Combat/CombatBehaviorUseCover.cpp): clears one of the
// thread's current combat attacker's state bits and starts the behavior's two timers from their globals.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
    char unk30[0x43c - 0x30];
    uint32_t uiBoolBits;           // 43C
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_GetSmartPointer(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

extern float AITimer_fTimer;   // starting value of the first timer
extern float DAT_143720c78;   // starting value of the second timer

// src: PC_PDB_2019 (CombatBehaviorAttackFromCover / CombatBehaviorBlindFireFromCover; 32 bytes)
class CombatBehaviorBlindFireFromCover
{
public:
    enum
    {
        kActorBoolBitBlindFire = 0x100000   // reasoned: the attacker state bit this behavior clears
    };

    void Enter() throw();

    uint32_t uiState;     // 00
    float fTimer;         // 04
    float fDuration;      // 08
};

void CombatBehaviorBlindFireFromCover::Enter() throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    spattacker.pActor->uiBoolBits &= ~kActorBoolBitBlindFire;
    float duration = DAT_143720c78;
    fTimer = AITimer_fTimer;
    fDuration = duration;
}
}   // namespace f4m_1411c1690

// @f4 0x1411c1f10
// CombatBehaviorWaitBehindCover::ProcessEvent   combatbehaviorusecover.cpp:2130
namespace f4m_1411c1f20 {
extern float AITimer_fTimer;
extern const float DAT_1437214b8;
extern const float DAT_1437214d0;

class Actor;
class CombatController;
class CombatAimController;
class CombatPath;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray {
public:
    template <class A, class B>
    unsigned int Add(A a, B b);

    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};

struct AITimer {
    float fStartTime;
    float fTimer;

    void Start(float afDuration) {
        fStartTime = AITimer_fTimer;
        fTimer = afDuration;
    }
};

template <class T>
struct CombatFlagsT {
    T iFlags;

    bool IsFlagSet(T aiFlag) const { return (static_cast<uint32_t>(iFlags) >> aiFlag) & 1; }
};

class CombatSuppressiveFireBehavior {
public:
    uint8_t unk00[0x30];
    CombatFlagsT<int> Flags; // +0x30
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray; // +0x00
    Actor* pActor;                                     // +0x18
    NiPoint3 ActorLocation;                            // +0x20
    NiPoint3 ThreatLocation;                           // +0x2c
    float fActorThreatAngle;                           // +0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior; // +0x40
    int eType;                                         // +0x48
    CombatFlagsT<int> Flags;                           // +0x4c
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct CombatBehaviorStackFrame {
    uint64_t unk00;
    uint32_t uiContextOffset; // +0x08
    uint32_t pad0c;
};

struct CombatBehaviorStack {
    char* pBuffer;                   // +0x00
    uint64_t unk08;
    uint32_t uiCapacity;             // +0x10, high bit = local storage
    uint32_t pad14;
    union {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame Local[1];
    };                               // +0x18

    CombatBehaviorStackFrame* GetFrames() {
        return (uiCapacity & 0x80000000) ? Local : pHeap;
    }
};

class CombatBehaviorController {
public:
    uint8_t unk00[0x68];
    CombatController* pCombatController; // +0x68
};

class CombatBehaviorThread {
public:
    uint8_t unk00[0x128];
    CombatBehaviorStack* pStack;          // +0x128
    uint32_t uiFrame;                     // +0x130
    uint8_t unk134[0x158 - 0x134];
    CombatBehaviorController* pController; // +0x158
};

// behavior thread running on this thread
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatBehaviorContextAction {
public:
    T* GetContext() {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        uint32_t uiFrame = pThread->uiFrame;
        CombatBehaviorStack* pStack = pThread->pStack;
        return reinterpret_cast<T*>(pStack->pBuffer + pStack->GetFrames()[uiFrame].uiContextOffset);
    }
};

template <class T, class E>
class CombatBehaviorEventSink {
};

class CombatBehaviorWaitBehindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>
    , public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);

    NiPointer<CombatAimController> spAimController; // +0x08
    NiPointer<CombatPath> spPath;                   // +0x10
    AITimer WaitTimer;                              // +0x18
};

// src: PC_PDB_2019 0x1411c1f20
void CombatBehaviorWaitBehindCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest) {
    if (arRequest.Flags.IsFlagSet(29)) {
        if (GetContext()->StartSuppressiveFireBehavior(arRequest)) {
            float fDuration;
            CombatSuppressiveFireBehavior* pBehavior = arRequest.spBehavior;
            if (pBehavior->Flags.IsFlagSet(0)) {
                if (pBehavior->Flags.IsFlagSet(2)) {
                    fDuration = DAT_1437214b8;
                } else {
                    fDuration = 0.0f;
                }
            } else {
                fDuration = DAT_1437214d0;
            }
            WaitTimer.Start(fDuration);
        }
    } else {
        float fScore = GetContext()->CalculateSuppressiveFireScore(arRequest);
        if (fScore > 0.0f) {
            arRequest.SuppressorArray.Add(fScore, CombatBehaviorController_pCurrentThread->pController->pCombatController);
        }
    }
}
}   // namespace f4m_1411c1f20

// @f4 0x1411c2050
// CombatBehaviorWaitBehindCover::SaveGame   combatbehaviorusecover.cpp:2152
namespace f4m_1411c2060 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void AITimer_SaveGame(void*);
void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatBehaviorWaitBehindCover_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_SaveGame(&apThis->k18);
	CombatObjectT_Save(auiArg1, apThis->u10);
	CombatObjectT_Save(auiArg1, apThis->u8);
}
}   // namespace f4m_1411c2060

// @f4 0x1411c20a0
// CombatBehaviorWaitBehindCover::LoadGame   combatbehaviorusecover.cpp:2163
namespace f4m_1411c20b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObj_1411c20b0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Source_1411c20b0 { char pad[1]; };

void AITimer_LoadGame(void* self) throw();
RefObj_1411c20b0* CombatObjectT_Load(Source_1411c20b0* s) throw();

class Holder_1411c20b0
{
public:
    char pad00[8];
    RefObj_1411c20b0* second;       // 0x08
    RefObj_1411c20b0* first;        // 0x10
    char pad18[8];

    void CombatBehaviorWaitBehindCover_LoadGame(Source_1411c20b0* src);
};

void Holder_1411c20b0::CombatBehaviorWaitBehindCover_LoadGame(Source_1411c20b0* src)
{
    AITimer_LoadGame(pad18);
    RefObj_1411c20b0* n = CombatObjectT_Load(src);
    RefObj_1411c20b0* old = first;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        first = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    n = CombatObjectT_Load(src);
    old = second;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        second = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1411c20b0

// @f4 0x1411c29b0
// <lambda_c899123faa479a948b86db3d950cab2a>::operator()   combatpathingrequest.h:70
namespace f4m_1411c29c0 {
struct Node_1411c29c0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411c29c0* a_node, Node_1411c29c0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1411c29c0
{
    Node_1411c29c0* node;
};

uint32_t lambda_c899123f_op_call(NodeRef_1411c29c0* a_this, Node_1411c29c0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411c29c0

// @f4 0x1411c2a20
// <lambda_0d7a2012b669a1efeae486b1d1347a0b>::operator()   combatpathingrequest.h:71
namespace f4m_1411c2a30 {
struct Node_1411c2a30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411c2a30* a_node, Node_1411c2a30* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1411c2a30
{
    Node_1411c2a30* node;
};

uint32_t lambda_0d7a2012_op_call(NodeRef_1411c2a30* a_this, Node_1411c2a30* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411c2a30

// @f4 0x1411c2a90
// <lambda_5e06a2874019c318780fa75d56356dd9>::operator()   combatpathingrequest.h:72
namespace f4m_1411c2aa0 {
struct Condition1411c2aa0;
struct Subject1411c2aa0;

typedef bool (*ConditionFunction1411c2aa0)(Condition1411c2aa0* condition, Subject1411c2aa0* subject);

extern ConditionFunction1411c2aa0** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Subject1411c2aa0 {
    uint8_t unk00[0x2];
    uint8_t type;
};

struct Condition1411c2aa0 {
    uint8_t unk00[0x2];
    uint8_t type;
    uint8_t flags;
};

// Evaluates an enabled condition for the subject; true when it passes (or is not enabled).
uint32_t lambda_5e06a287_op_call(Subject1411c2aa0** subject, Condition1411c2aa0* condition)
{
    if (condition->flags & 0x80) {
        Subject1411c2aa0* target = *subject;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->type][target->type](condition, target);
        if (result != (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1411c2aa0

// @f4 0x1411c2b00
// <lambda_e689cc455f4042a3d9dd325b2d866fd1>::operator()   aiprocess.h:1380
namespace f4m_1411c2b10 {
void BSTArray_Add(void* target);

int32_t lambda_e689cc45_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_1411c2b10

// @f4 0x1411c2b30
// <lambda_89ff3d097c303e2baec9a7de39cbd0f2>::operator()   aiprocess.h:1395
namespace f4m_1411c2b40 {
void BSTArray_Add_2(void* target);

int32_t lambda_89ff3d09_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_1411c2b40

// @f4 0x1411c3550
// CombatBehaviorMoveInCover::Initialize   combatbehaviorusecover.cpp:195
namespace f4m_1411c3560 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct CoverContext;
typedef bool (*BehaviorCallback)(const CoverContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : PredicateNode { bool inverted; };
struct SettingExpression { float (*evaluate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
template<class Value> struct ComputedValueNode : TreeNode { TreeNode* child; Value (*evaluate)(const CoverContext*); };

struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}

extern const char DAT_142d6f528;
extern const char DAT_142d79378;
bool CombatBehaviorContextCover_CheckAtCoverLocation_2(const CoverContext*);
extern const char DAT_142d78c58;
float GetGameSettingValue(GameSetting*);
extern const char DAT_142d791f8;
extern GameSetting fCombatCoverChangeCoverDistance;
float CombatBehaviorContextCover_CalcChangeCoverChance(const CoverContext*);
extern const char DAT_142d79318;
extern const char DAT_142d79198;
float CombatBehaviorContextCover_CalcChangePositionChance(const CoverContext*);
extern const char DAT_142d790d8;
float CombatBehaviorContextCover_CalcChangeStanceChance(const CoverContext*);
extern const char DAT_142d79018;
extern const char DAT_142d78f58;
extern const char DAT_142d0acd8;
float CombatBehaviorContextCover_CalcCoverAdvanceChance(const CoverContext*);
extern const char DAT_142d78e98;
float CombatBehaviorContextCover_CalcCoverFlankChance(const CoverContext*);
extern const char DAT_142d78dd8;
float CombatBehaviorContextCover_CalcCoverPairedRushChance(const CoverContext*);
extern const char DAT_142d78d18;
extern const char DAT_142d78b98;
extern const char DAT_142d0d708;
extern const char DAT_142d793d8;
bool CombatBehaviorContextCover_ShouldMoveInCover(const CoverContext*);
extern const char DAT_142d78ad8;
bool CombatBehaviorContextCover_UpdateCoverLocationData(const CoverContext*);
extern const char DAT_142d0ad98;

void CombatBehaviorMoveInCover_Initialize(BehaviorTree* tree) {
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6f528;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    ConditionNode* conditionNode;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d79378;
        storage->predicate = CombatBehaviorContextCover_CheckAtCoverLocation_2;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char forceSuccessName[260];
    FormatTextBuffer(forceSuccessName, sizeof(forceSuccessName), "ConditionalNode - %s", "Force Success");
    FixedString temporaryName;
    BSFixedString_op_assign(&conditionNode->name, BSFixedString_ctor(&temporaryName, forceSuccessName));
    BSFixedString_dtor(&temporaryName);
    CombatBehaviorTreeNode_AddChild(conditionNode, forceSuccessNode);
    TreeBranch forceSuccessBranch;
    CombatBehaviorTree_AddNode(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeNode* changeDirectionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78c58;
        changeDirectionNode = storage;
    } else {
        changeDirectionNode = 0;
    }
    SettingExpression coverDistance = {GetGameSettingValue, &fCombatCoverChangeCoverDistance};
    SettingNode* findCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = coverDistance;
        storage->dispatch = &DAT_142d791f8;
        findCoverNode = storage;
    } else {
        findCoverNode = 0;
    }
    ComputedValueNode<float>* changeCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = findCoverNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangeCoverChance;
        storage->dispatch = &DAT_142d79318;
        changeCoverNode = storage;
    } else {
        changeCoverNode = 0;
    }
    FixedString temporaryName2;
    BSFixedString_op_assign(&findCoverNode->name, BSFixedString_ctor(&temporaryName2, "Change Cover"));
    BSFixedString_dtor(&temporaryName2);
    char changeCoverName[260];
    FormatTextBuffer(changeCoverName, sizeof(changeCoverName), "ValueNode - %s", "Change Cover");
    TreeBranch changeCoverBranch;
    CombatBehaviorTree_AddNode(&changeCoverBranch, changeCoverName, changeCoverNode);
    TreeNode* changeCoverPositionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d79198;
        changeCoverPositionNode = storage;
    } else {
        changeCoverPositionNode = 0;
    }
    ComputedValueNode<float>* changeCoverPositionNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = changeCoverPositionNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangePositionChance;
        storage->dispatch = &DAT_142d79318;
        changeCoverPositionNode2 = storage;
    } else {
        changeCoverPositionNode2 = 0;
    }
    FixedString temporaryName3;
    BSFixedString_op_assign(&changeCoverPositionNode->name, BSFixedString_ctor(&temporaryName3, "Change Cover Position"));
    BSFixedString_dtor(&temporaryName3);
    char changeCoverPositionName[260];
    FormatTextBuffer(changeCoverPositionName, sizeof(changeCoverPositionName), "ValueNode - %s", "Change Cover Position");
    TreeBranch changeCoverPositionBranch;
    CombatBehaviorTree_AddNode(&changeCoverPositionBranch, changeCoverPositionName, changeCoverPositionNode2);
    TreeNode* changeCoverStanceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d790d8;
        changeCoverStanceNode = storage;
    } else {
        changeCoverStanceNode = 0;
    }
    ComputedValueNode<float>* changeCoverStanceNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = changeCoverStanceNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangeStanceChance;
        storage->dispatch = &DAT_142d79318;
        changeCoverStanceNode2 = storage;
    } else {
        changeCoverStanceNode2 = 0;
    }
    FixedString temporaryName4;
    BSFixedString_op_assign(&changeCoverStanceNode->name, BSFixedString_ctor(&temporaryName4, "Change Cover Stance"));
    BSFixedString_dtor(&temporaryName4);
    char changeCoverStanceName[260];
    FormatTextBuffer(changeCoverStanceName, sizeof(changeCoverStanceName), "ValueNode - %s", "Change Cover Stance");
    TreeBranch changeCoverStanceBranch;
    CombatBehaviorTree_AddNode(&changeCoverStanceBranch, changeCoverStanceName, changeCoverStanceNode2);
    TreeNode* rushFromCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d79018;
        rushFromCoverNode = storage;
    } else {
        rushFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d79378;
        storage->predicate = CombatBehaviorContextCover_CheckAtCoverLocation_2;
        storage->inverted = true;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char rushFromCoverName[260];
    FormatTextBuffer(rushFromCoverName, sizeof(rushFromCoverName), "ConditionalNode - %s", "Rush From Cover");
    FixedString temporaryName5;
    BSFixedString_op_assign(&conditionNode2->name, BSFixedString_ctor(&temporaryName5, rushFromCoverName));
    BSFixedString_dtor(&temporaryName5);
    CombatBehaviorTreeNode_AddChild(conditionNode2, rushFromCoverNode);
    TreeBranch rushFromCoverBranch;
    CombatBehaviorTree_AddNode(&rushFromCoverBranch, "Rush From Cover", rushFromCoverNode);
    TreeNode* advanceCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78f58;
        advanceCoverNode = storage;
    } else {
        advanceCoverNode = 0;
    }
    TreeNode* fallbackSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        fallbackSelectorNode = storage;
    } else {
        fallbackSelectorNode = 0;
    }
    ComputedValueNode<float>* advanceRushSelectorNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = fallbackSelectorNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverAdvanceChance;
        storage->dispatch = &DAT_142d79318;
        advanceRushSelectorNode = storage;
    } else {
        advanceRushSelectorNode = 0;
    }
    FixedString temporaryName6;
    BSFixedString_op_assign(&fallbackSelectorNode->name, BSFixedString_ctor(&temporaryName6, "Advance/Rush Selector"));
    BSFixedString_dtor(&temporaryName6);
    char advanceRushSelectorName[260];
    FormatTextBuffer(advanceRushSelectorName, sizeof(advanceRushSelectorName), "ValueNode - %s", "Advance/Rush Selector");
    TreeBranch advanceRushSelectorBranch;
    CombatBehaviorTree_AddNode(&advanceRushSelectorBranch, advanceRushSelectorName, advanceRushSelectorNode);
    TreeNode* coverFlankNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78e98;
        coverFlankNode = storage;
    } else {
        coverFlankNode = 0;
    }
    ComputedValueNode<float>* flankCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = coverFlankNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverFlankChance;
        storage->dispatch = &DAT_142d79318;
        flankCoverNode = storage;
    } else {
        flankCoverNode = 0;
    }
    FixedString temporaryName7;
    BSFixedString_op_assign(&coverFlankNode->name, BSFixedString_ctor(&temporaryName7, "Flank Cover"));
    BSFixedString_dtor(&temporaryName7);
    char flankCoverName[260];
    FormatTextBuffer(flankCoverName, sizeof(flankCoverName), "ValueNode - %s", "Flank Cover");
    TreeBranch flankCoverBranch;
    CombatBehaviorTree_AddNode(&flankCoverBranch, flankCoverName, flankCoverNode);
    TreeNode* coverPairedRushNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78dd8;
        coverPairedRushNode = storage;
    } else {
        coverPairedRushNode = 0;
    }
    ComputedValueNode<float>* pairedRushNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = coverPairedRushNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverPairedRushChance;
        storage->dispatch = &DAT_142d79318;
        pairedRushNode = storage;
    } else {
        pairedRushNode = 0;
    }
    FixedString temporaryName8;
    BSFixedString_op_assign(&coverPairedRushNode->name, BSFixedString_ctor(&temporaryName8, "Paired Rush"));
    BSFixedString_dtor(&temporaryName8);
    char pairedRushName[260];
    FormatTextBuffer(pairedRushName, sizeof(pairedRushName), "ValueNode - %s", "Paired Rush");
    TreeBranch pairedRushBranch;
    CombatBehaviorTree_AddNode(&pairedRushBranch, pairedRushName, pairedRushNode);
    TreeNode* moveInCoverChanceSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78d18;
        moveInCoverChanceSelectorNode = storage;
    } else {
        moveInCoverChanceSelectorNode = 0;
    }
    TreeNode* moveInCoverSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        moveInCoverSelectorNode = storage;
    } else {
        moveInCoverSelectorNode = 0;
    }
    TreeNode* changeDirectionNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78c58;
        changeDirectionNode2 = storage;
    } else {
        changeDirectionNode2 = 0;
    }
    TreeNode* ignoreChangeDirectionFailureNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78b98;
        ignoreChangeDirectionFailureNode = storage;
    } else {
        ignoreChangeDirectionFailureNode = 0;
    }
    TreeNode* childSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0d708;
        childSelectorNode = storage;
    } else {
        childSelectorNode = 0;
    }
    ComputedValueNode<bool>* checkShouldMoveInCoverNode;
    if (ComputedValueNode<bool>* storage = AllocateNode<ComputedValueNode<bool>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = childSelectorNode;
        storage->dispatch = &DAT_142d793d8;
        storage->evaluate = CombatBehaviorContextCover_ShouldMoveInCover;
        checkShouldMoveInCoverNode = storage;
    } else {
        checkShouldMoveInCoverNode = 0;
    }
    FixedString temporaryName9;
    BSFixedString_op_assign(&childSelectorNode->name, BSFixedString_ctor(&temporaryName9, "Check Should Move In Cover"));
    BSFixedString_dtor(&temporaryName9);
    char checkShouldMoveInCoverName[260];
    FormatTextBuffer(checkShouldMoveInCoverName, sizeof(checkShouldMoveInCoverName), "ValueNode - %s", "Check Should Move In Cover");
    TreeBranch checkShouldMoveInCoverBranch;
    CombatBehaviorTree_AddNode(&checkShouldMoveInCoverBranch, checkShouldMoveInCoverName, checkShouldMoveInCoverNode);
    PredicateNode* updateCoverLocationDataNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d78ad8;
        storage->predicate = CombatBehaviorContextCover_UpdateCoverLocationData;
        updateCoverLocationDataNode = storage;
    } else {
        updateCoverLocationDataNode = 0;
    }
    TreeNode* moveInCoverSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        moveInCoverSequenceNode = storage;
    } else {
        moveInCoverSequenceNode = 0;
    }
    TreeBranch changeDirectionBranch;
    TreeBranch* changeDirectionBranchResult = CombatBehaviorTree_AddNode(&changeDirectionBranch, "Change Direction", changeDirectionNode);
    TreeBranch advanceCoverBranch;
    TreeBranch* advanceCoverBranchResult = CombatBehaviorTree_AddNode(&advanceCoverBranch, "Advance Cover", advanceCoverNode);
    TreeBranch* advanceCoverBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(advanceCoverBranchResult, &rushFromCoverBranch);
    TreeBranch* advanceRushSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(&advanceRushSelectorBranch, advanceCoverBranchTree);
    TreeBranch* pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(&pairedRushBranch, &flankCoverBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(pairedRushBranchTree, advanceRushSelectorBranchTree);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(pairedRushBranchTree, &changeCoverStanceBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(pairedRushBranchTree, &changeCoverPositionBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(pairedRushBranchTree, &changeCoverBranch);
    TreeBranch moveInCoverChanceSelectorBranch;
    TreeBranch* moveInCoverChanceSelectorBranchResult = CombatBehaviorTree_AddNode(&moveInCoverChanceSelectorBranch, "Move In Cover Chance Selector", moveInCoverChanceSelectorNode);
    TreeBranch* moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(moveInCoverChanceSelectorBranchResult, pairedRushBranchTree);
    moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(moveInCoverChanceSelectorBranchTree, changeDirectionBranchResult);
    moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(moveInCoverChanceSelectorBranchTree, &forceSuccessBranch);
    TreeBranch moveInCoverSelectorBranch;
    TreeBranch* moveInCoverSelectorBranchResult = CombatBehaviorTree_AddNode(&moveInCoverSelectorBranch, "Move In Cover Selector", moveInCoverSelectorNode);
    TreeBranch* moveInCoverSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(moveInCoverSelectorBranchResult, moveInCoverChanceSelectorBranchTree);
    TreeBranch changeDirectionBranch2;
    TreeBranch* changeDirectionBranch2Result = CombatBehaviorTree_AddNode(&changeDirectionBranch2, "Change Direction", changeDirectionNode2);
    TreeBranch ignoreChangeDirectionFailureBranch;
    TreeBranch* ignoreChangeDirectionFailureBranchResult = CombatBehaviorTree_AddNode(&ignoreChangeDirectionFailureBranch, "Ignore Change Direction Failure", ignoreChangeDirectionFailureNode);
    TreeBranch* ignoreChangeDirectionFailureBranchTree = CombatBehaviorTree_TreeBuilder_op_at(ignoreChangeDirectionFailureBranchResult, changeDirectionBranch2Result);
    ignoreChangeDirectionFailureBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(ignoreChangeDirectionFailureBranchTree, moveInCoverSelectorBranchTree);
    TreeBranch* checkShouldMoveInCoverBranchTree = CombatBehaviorTree_TreeBuilder_op_at(&checkShouldMoveInCoverBranch, ignoreChangeDirectionFailureBranchTree);
    TreeBranch updateCoverLocationDataBranch;
    TreeBranch* updateCoverLocationDataBranchResult = CombatBehaviorTree_AddNode(&updateCoverLocationDataBranch, "Update Cover Location Data", updateCoverLocationDataNode);
    TreeBranch* updateCoverLocationDataBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(updateCoverLocationDataBranchResult, checkShouldMoveInCoverBranchTree);
    TreeBranch moveInCoverSequenceBranch;
    TreeBranch* moveInCoverSequenceBranchResult = CombatBehaviorTree_AddNode(&moveInCoverSequenceBranch, "Move In Cover Sequence", moveInCoverSequenceNode);
    TreeBranch* moveInCoverSequenceBranchTree = CombatBehaviorTree_TreeBuilder_op_at(moveInCoverSequenceBranchResult, updateCoverLocationDataBranchTree);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(moveInCoverSequenceBranchTree);
    CombatBehaviorTree_CreateTree(tree, root);
    moveInCoverSequenceBranch.Release();
    updateCoverLocationDataBranch.Release();
    checkShouldMoveInCoverBranch.Release();
    ignoreChangeDirectionFailureBranch.Release();
    changeDirectionBranch2.Release();
    moveInCoverSelectorBranch.Release();
    moveInCoverChanceSelectorBranch.Release();
    pairedRushBranch.Release();
    flankCoverBranch.Release();
    advanceRushSelectorBranch.Release();
    advanceCoverBranch.Release();
    rushFromCoverBranch.Release();
    changeCoverStanceBranch.Release();
    changeCoverPositionBranch.Release();
    changeCoverBranch.Release();
    changeDirectionBranch.Release();
    forceSuccessBranch.Release();
}
}   // namespace f4m_1411c3560

// @f4 0x1411c4620
// <lambda_06d5158cdce3d907b2f71d3ced7576c3>::operator()   combatbehaviorusecover.cpp:640
namespace f4m_1411c4630 {
// The weapon, equipped-item and lambda types have no shared header yet; minimal local layouts follow.

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint8_t pad000[0x110];
        union { uint32_t flags; struct { uint32_t uiLowFlags : 3; uint32_t bFlag08 : 1; } bits; };  // +0x110
    };

    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    uint8_t pad000[0x198];
    InstanceData weaponData;  // +0x198
};

struct EquippedWeaponData
{
    uint8_t pad00[0x18];
    uint32_t ammoCount;  // +0x18
};

struct EquippedItem
{
    TESObjectWEAP* pObject;                      // +0x00
    TESObjectWEAP::InstanceData* pInstanceData;  // +0x08
    void* pEquipSlot;                            // +0x10
    uint32_t equipIndex;                         // +0x18
    EquippedWeaponData* pData;                   // +0x20
};

extern SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire;

class lambda_06d5158cdce3d907b2f71d3ced7576c3
{
public:
    int operator()(const EquippedItem& arEquippedWeapon) const;

    bool* pbCanBlindFire;
};

// src: PC_PDB_2019 0x1411c4630
int lambda_06d5158cdce3d907b2f71d3ced7576c3::operator()(const EquippedItem& arEquippedWeapon) const
{
    float fMinRate;
    *pbCanBlindFire = arEquippedWeapon.pData->ammoCount > (uint32_t)iCombatCoverBlindFireMinClipCount.uValue.i
        && !(arEquippedWeapon.pInstanceData ? (bool)arEquippedWeapon.pInstanceData->bits.bFlag08 : (bool)arEquippedWeapon.pObject->weaponData.bits.bFlag08)
        && (fMinRate = fCombatCoverBlindFireMinRateOfFire.uValue.f,
            arEquippedWeapon.pObject->GetShotsPerSecond(arEquippedWeapon.pInstanceData) > fMinRate);
    return *pbCanBlindFire == false;
}
}   // namespace f4m_1411c4630

// @f4 0x1411c4720
// CombatPathingGoalPolicyFindFlankCover::CheckAngle   combatbehaviorusecover.cpp:1252
namespace f4m_1411c4730 {
// Direction of the vector (x, y) as an angle in [0, 2*pi).  src: reasoned name
extern "C" float NiPoint3_GetZAngleFromVector(float* direction);

// Shortest angular difference between two angles, in radians.  src: reasoned name
extern "C" float GetAngleDelta(float angleA, float angleB);

// The two limits multiplied into the comparison threshold.  src: reasoned name
extern "C" const float DAT_1437211d0;
extern "C" const float DEG_1_f;

// A point in world space.  src: reasoned name
struct WorldPoint {
    WorldPoint() {}
    WorldPoint(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};

// The placed object the test runs against.  src: reasoned name
struct WorldObject {
    char pad4c[0x4c];
    float x;  // +0x4c
    float y;  // +0x50
    float z;  // +0x54
};

// The holder: the tested object and a reference angle.  src: reasoned name
struct AngleTester {
    char pad08[0x08];
    WorldObject* object;  // +0x08
    float angle;          // +0x10
};

// True when the point lies outside the tested object's angular limit.
bool CombatPathingGoalPolicyFindFlankCover_CheckAngle(AngleTester* self, WorldPoint* point)
{
    WorldObject* object = self->object;

    WorldPoint delta(point->x - object->x,
                     point->y - object->y,
                     point->z - object->z);

    float direction = NiPoint3_GetZAngleFromVector(&delta.x);
    float difference = GetAngleDelta(direction, self->angle);
    float magnitude = difference < 0.0f ? -difference : difference;

    return magnitude > DEG_1_f * DAT_1437211d0;
}
}   // namespace f4m_1411c4730

// @f4 0x1411c47a0
// CombatPathingGoalPolicyFindFlankCover::IsGoal   combatbehaviorusecover.cpp:1264
namespace f4m_1411c47b0 {
extern uint64_t CombatPathingGoalPolicyFindCover_IsGoal(uint64_t, uint64_t);
extern uint64_t CombatPathingGoalPolicyFindFlankCover_CheckAngle(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyFindFlankCover_IsGoal(uint64_t argument1,int64_t argument2)
{
  char value1;
  uint64_t value2;

  if (*(char *)(argument2 + 0x26) != '\x01') {
    value1 = (char)(CombatPathingGoalPolicyFindFlankCover_CheckAngle((uint64_t)(argument1), (uint64_t)(argument2 + 0x10)));
    if (value1 == '\0') {
      return 0;
    }
  }
  value2 = CombatPathingGoalPolicyFindCover_IsGoal((uint64_t)(argument1), (uint64_t)(argument2));
  return value2;
}
}   // namespace f4m_1411c47b0

// @f4 0x1411c47f0
// CombatPathingGoalPolicyFindFlankCover::SaveGame   combatbehaviorusecover.cpp:1274
namespace f4m_1411c4800 {
uint64_t CombatPathingGoalPolicyFindCover_SaveGame();
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatPathingGoalPolicyFindFlankCover_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatPathingGoalPolicyFindCover_SaveGame();
    const float value261 = *reinterpret_cast<const float*>(arg1 + 0x10);
    const uint32_t value311 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value311 + 4) <= value371)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value311 + 4));
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value521) + value551) = value261;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value311 + 4);
    return value551;
}
}   // namespace f4m_1411c4800

// @f4 0x1411c4850
// CombatPathingGoalPolicyFindFlankCover::LoadGame   combatbehaviorusecover.cpp:1283
namespace f4m_1411c4860 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void CombatPathingGoalPolicyFindCover_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyFindFlankCover_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingGoalPolicyFindCover_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
}
}   // namespace f4m_1411c4860

// @f4 0x1411c48b0
// <lambda_8843e56172738e2a39e4ccafe3c3a3ec>::operator()   combatbehaviorusecover.cpp:1316
namespace f4m_1411c48c0 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct PositionedObject
{
    std::aligned_storage<0xd0, 8>::type referenceState;
    Point3 position;
};

struct OriginReference
{
    void* owner;
    const PositionedObject* origin;
};

extern float DAT_1437211e8;
extern float DEG_1_f;

bool Actor_IsPointInAimCone(const PositionedObject* origin, const Point3* point, float range);

struct RangeCountVisitor
{
    const OriginReference* reference;
    uint32_t* count;
    unsigned int lambda_8843e561_op_call(const PositionedObject& candidate) const;
};

unsigned int RangeCountVisitor::lambda_8843e561_op_call(const PositionedObject& candidate) const
{
    const OriginReference* context = reference;
    const float distanceScale = DEG_1_f;
    const PositionedObject* origin = context->origin;
    const Point3& position = candidate.position;
    if (Actor_IsPointInAimCone(origin, &position, distanceScale * DAT_1437211e8))
    {
        ++*count;
    }
    return 1;
}
}   // namespace f4m_1411c48c0

// @f4 0x1411c4910
// <lambda_64589acd492a2f72c50aadbdb217b222>::operator()   combatbehaviorusecover.cpp:2089
namespace f4m_1411c4920 {
// Evaluates the value for the given key.  src: traced callee
extern "C" float Actor_GetAmmoClipPercentage(void* pObject, int iKey);

// The comparison threshold.  src: data in the executable (0.75f)
extern "C" const float DAT_143720948;

// The key object.  src: reasoned name
struct Key {
    uint8_t m_pad00[0x18];
    int32_t m_iField18;   // +0x18
};

// The inner object providing the evaluation target.  src: reasoned name
struct Inner {
    void* m_pad00;
    void* m_pField08;   // +0x08
};

// The outer object.  src: reasoned name
struct Self {
    Inner* m_pField00;   // +0x00
};

// Reports whether the evaluated value reaches the threshold.
// src: reasoned name
//
// Keeping the threshold in a local holds it in xmm6 across the call, and the
// int return makes cl zero eax before the `setbe`.
int lambda_64589acd_op_call(Self* self, Key* pKey)
{
    float fThreshold = DAT_143720948;
    void* pTarget = self->m_pField00->m_pField08;

    float fValue = Actor_GetAmmoClipPercentage(pTarget, pKey->m_iField18);

    return !(fValue < fThreshold);
}
}   // namespace f4m_1411c4920

// @f4 0x1411c4960
// <lambda_8ffdb72e781d00ecdb4624e3d4043236>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411c4970 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_8ffdb72e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411c4970

// @f4 0x1411c49e0
// <lambda_16c30d48a04abedc77fcdd2a39ce3ede>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411c49f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_16c30d48_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411c49f0

// @f4 0x1411c4a70
// <lambda_efde1f3bc8c358b58b08f7e0f7405eb1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411c4a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_efde1f3b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411c4a80

// @f4 0x1411c4a90
// <lambda_efde1f3bc8c358b58b08f7e0f7405eb1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411c4aa0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_efde1f3b(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1411c4aa0

// @f4 0x1411c4ae0
// <lambda_c47b23b57922031770d2238b6818cb68>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411c4af0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1411c4af0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1411c4af0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1411c4af0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1411c4af0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c47b23b5_op_call(void* context, Entry1411c4af0** item)
{
    EntryManager1411c4af0* manager = DAT_1438ccfd0;
    Entry1411c4af0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1411c4af0

// @f4 0x1411c4b30
// <lambda_c47b23b57922031770d2238b6818cb68>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411c4b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c47b23b5(ManagedObject* const& object)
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
}   // namespace f4m_1411c4b40

// @f4 0x1411c4bd0
// <lambda_75ca4eeab6a1591b074dc5ebedb7ac42>::operator()   aiprocess.h:1441
namespace f4m_1411c4be0 {
// src: modding community (TESForm_1411c4be0, formType at 0x1A)
struct TESForm_1411c4be0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1411c4be0* const& form);

struct FormTypeFilter_1411c4be0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_75ca4eea_op_call(const FormTypeFilter_1411c4be0* filter, TESForm_1411c4be0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1411c4be0

// @f4 0x1411c4c10
// <lambda_bdea5f774f9044ce40f33b3ba51dd398>::operator()   aiprocess.h:1453
namespace f4m_1411c4c20 {
void BSTArray_Add_2(void* apArg1);

int lambda_bdea5f77_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1411c4c20

// @f4 0x1411c4cb0
// <lambda_580d7e7fd719d01623bb165d96a4c769>::operator()   aiprocess.h:1453
namespace f4m_1411c4cc0 {
// The threshold the measured value is compared against.  src: data in the executable
extern "C" float DAT_143720948;

// Measures the value for the given id.  src: traced callee
extern "C" float Actor_GetAmmoClipPercentage(void* pObject, uint32_t uId);

// The innermost object holding the measured field.  src: reasoned name
struct MeasureTarget {
    uint8_t m_pad00[8];
    void* m_pField08;   // +0x08
};

// The middle object.  src: reasoned name
struct MeasureOwner {
    MeasureTarget* m_pField00;   // +0x00
};

// The object passed to the function.  src: reasoned name
struct MeasureSelf {
    MeasureOwner* m_pField00;   // +0x00
};

// The argument record.  src: reasoned name
struct MeasureArg {
    uint8_t m_pad00[0x18];
    uint32_t m_uField18;   // +0x18
};

// Returns 1 when the measured value reaches the threshold, 0 otherwise.
// src: reasoned name
int lambda_580d7e7f_op_call(MeasureSelf* self, MeasureArg* arg)
{
    float fThreshold = DAT_143720948;
    float fValue = Actor_GetAmmoClipPercentage(self->m_pField00->m_pField00->m_pField08,
                                 arg->m_uField18);
    return !(fValue < fThreshold);
}
}   // namespace f4m_1411c4cc0

// @f4 0x1411c4d10
// <lambda_e08498161071a9855ea663ad5868ce3d>::operator()   aiprocess.h:1441
namespace f4m_1411c4d20 {
struct Form_1411c4d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411c4d20
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1411c4d20** form);

struct Functor_1411c4d20
{
    const uint8_t* formType;
    Collector_1411c4d20** collector;

    uint32_t operator()(Form_1411c4d20** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_e0849816_op_call(Functor_1411c4d20* self, Form_1411c4d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411c4d20

// @f4 0x1411c4e10
// <lambda_1639204bbfbf7da98904ff4bd9227f46>::operator()   aiprocess.h:1441
namespace f4m_1411c4e20 {
// src: reasoned
class BGSEquipIndex { public: uint32_t index; };
class Actor { public: float GetAmmoClipPercentage(BGSEquipIndex aIndex) const; };
struct ActorHolder { void* pad; Actor* pActor; };
struct ItemData { uint8_t pad[0x1a]; uint8_t type; };
struct ItemRef { ItemData* pItem; uint8_t pad[0x10]; BGSEquipIndex equipIndex; };
struct Lambda_1411c4e20 {
    const uint8_t* pType;
    ActorHolder*** ppHolder;
};
extern float DAT_143720948;
int lambda_1639204b_op_call(const Lambda_1411c4e20* self, const ItemRef* pRef)
{
    ItemData* item = pRef->pItem;
    if (item->type == *self->pType) {
        float limit = DAT_143720948;
        Actor* actor = (**self->ppHolder)->pActor;
        float pct = actor->GetAmmoClipPercentage(pRef->equipIndex);
        return !(limit > pct);
    }
    return true;
}
}   // namespace f4m_1411c4e20

// @f4 0x1411c4e80
// <lambda_e359574c45f122e8f912d693df6aa811>::operator()   combatsharedpath.inl:260
namespace f4m_1411c4e90 {
struct Object_1411c4e90 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411c4e90 handleRef;
};

struct PathSource_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411c4e90* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411c4e90 {
    Params_1411c4e90* params;
};

struct __declspec(align(16)) ReferenceHolder_1411c4e90 {
    Reference_1411c4e90* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, Reference_1411c4e90** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1411c4e90* reference, const void* points);

static inline const void* PointsOrNull_1411c4e90(const PathSource_1411c4e90* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411c4e90(const Filter_1411c4e90* self, Reference_1411c4e90* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1411c4e90(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4e90
int lambda_e359574c_op_call(Filter_1411c4e90* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411c4e90 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, &sppartner.pointer);

    Reference_1411c4e90* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411c4e90(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411c4e90

// @f4 0x1411c4f50
// <lambda_4259d04dcd6269b20a984e163ae602ac>::operator()   combatsharedpath.inl:260
namespace f4m_1411c4f60 {
struct Reference_1411c4e90;
struct Reference_140853bf0;

struct Object_1411c4f60 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411c4f60 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411c4f60 handleRef;
};

struct PathSource_1411c4f60 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411c4f60 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411c4f60* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411c4f60 {
    Params_1411c4f60* params;
};

struct __declspec(align(16)) ReferenceHolder_1411c4f60 {
    Reference_1411c4f60* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_1411c4e90**);
float CombatUtilities_CalculateDistanceSquared(Reference_1411c4e90*,const void*);

static inline const void* PointsOrNull_1411c4f60(const PathSource_1411c4f60* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411c4f60(const Filter_1411c4f60* self, Reference_1411c4f60* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1411c4e90*)((Reference_140853bf0*)reference), PointsOrNull_1411c4f60(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4f60
int lambda_4259d04d_op_call(Filter_1411c4f60* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411c4f60 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_1411c4e90**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1411c4f60* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411c4f60(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411c4f60

// @f4 0x1411c5180
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> >::operator<unsigned int> unsigned int   combatbehaviorexpression.h:63
namespace f4m_1411c5190 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c5190
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Expression.Function)();
}
}   // namespace f4m_1411c5190

// @f4 0x1411c51e0
// CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>::operator<unsigned int> unsigned int   combatbehaviorexpression.h:144
namespace f4m_1411c51f0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c51f0
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Function)();
}
}   // namespace f4m_1411c51f0

// @f4 0x1411c5460
// CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,OpNot> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_1411c5470 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextCover
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expr kExpression;   // 0x00
};

template <class E>
class CombatBehaviorExpression;

template <class Expr, class Op>
class CombatBehaviorExpression<CombatBehaviorUnaryExpression<Expr, Op> >
{
public:
    template <class T>
    operator T() const;

    CombatBehaviorUnaryExpression<Expr, Op> kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the cover context member function result.
// src: PC_PDB_2019 0x1411c5470
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.kExpression.pFunc)();
}
}   // namespace f4m_1411c5470

// @f4 0x1411c5560
// CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,OpNot>::operator<bool> bool   combatbehaviorexpression.h:50
namespace f4m_1411c5570 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextCover
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    template <class T>
    operator T() const;

    Expr kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1411c5570
template <>
template <>
CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.pFunc)();
}
}   // namespace f4m_1411c5570

// @f4 0x1411c55c0
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> >::operator<<float>   combatbehaviorexpression.h:69
namespace f4m_1411c55d0 {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    ValueField value008;
};

Value* CombatBehaviorExpression_op_shift_leftfloat(Value* object, Value* output, const float* source)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.value008.value = *source;
    output->unknown000 = result.unknown000;
    output->value008 = result.value008;
    return output;
}
}   // namespace f4m_1411c55d0

// @f4 0x1411c55f0
// CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.inl:41
namespace f4m_1411c5600 {
BSFixedString* BSFixedString_ctor(BSFixedString* str, const char* text);              // BSFixedString(const char*)
BSFixedString* BSFixedString_op_assign(BSFixedString* str, const BSFixedString* other);    // BSFixedString::operator=
void BSFixedString_dtor(BSFixedString* str);                                           // ~BSFixedString
int BSsprintf(char* buffer, size_t size, const char* format, ...);            // sprintf_s

struct CombatBehaviorConditionalNode1411c5600 {
    void* vtable;        // 00
    BSFixedString name;  // 08
};

CombatBehaviorConditionalNode1411c5600* CombatBehaviorTree_CreateConditionalNode(void* parent, bool attach);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorConditionalNode1411c5600* node, void* condition);

class CombatBehaviorTreeBuilder1411c5600 {
public:
    CombatBehaviorTreeBuilder1411c5600* AddConditionalNode(const char* name, void* parent, void* condition);
};

void CombatBehaviorTree_AddNode(CombatBehaviorTreeBuilder1411c5600* builder, const char* name, void* condition);

// src: STRING "ConditionalNode - %s" (creates a named conditional node and registers it with the builder)
CombatBehaviorTreeBuilder1411c5600* CombatBehaviorTreeBuilder1411c5600::AddConditionalNode(const char* name, void* parent,
                                                                                         void* condition)
{
    CombatBehaviorConditionalNode1411c5600* node = CombatBehaviorTree_CreateConditionalNode(parent, true);
    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    BSFixedString nodeName;
    BSFixedString_op_assign(&node->name, BSFixedString_ctor(&nodeName, buffer));
    BSFixedString_dtor(&nodeName);
    CombatBehaviorTreeNode_AddChild(node, condition);
    CombatBehaviorTree_AddNode(this, name, condition);
    return this;
}
}   // namespace f4m_1411c5600

// @f4 0x1411c58b0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1411c58c0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1411c58c0

// @f4 0x1411c58d0
// CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.h:75
namespace f4m_1411c58e0 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNodeF(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_1411c58e0

// @f4 0x1411c58f0
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_1411c5900 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d793d8;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d793d8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1411c5900

// @f4 0x1411c59e0
// CombatBehaviorTree::AddValueNodeT<float,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.inl:86
namespace f4m_1411c59f0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79318;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_op_assign(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_2(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &DAT_142d79318;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_op_assign(&owner->field_08, BSFixedString_ctor(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace f4m_1411c59f0

// @f4 0x1411c5b20
// CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >   combatbehaviorstack.inl:74
namespace f4m_1411c5b30 {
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

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A selector that falls back to another child when one fails.  src: RTTI (name); layout src: reasoned
// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class RandomChanceChildSelector {
};

template <class Selector>
class CombatBehaviorFallbackSelector : public Selector {
public:
    CombatBehaviorFallbackSelector() : count(0), child(0xFFFFFFFF) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint8_t unset[4];  // src: reasoned (not set by the constructor)
    uint32_t count;
    uint32_t child;
};

// Makes room for a CombatBehaviorFallbackSelector<RandomChanceChildSelector> on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFallbackSelector<RandomChanceChildSelector>) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFallbackSelector<RandomChanceChildSelector>;
    return object;
}
}   // namespace f4m_1411c5b30

// @f4 0x1411c5b80
// CombatBehaviorStack::Allocate<CombatBehaviorAttackFromCover>   combatbehaviorstack.inl:74
namespace f4m_1411c5b90 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    CombatBehaviorEventSink_ctor_2((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1411c5b90

// @f4 0x1411c5c00
// CombatBehaviorStack::Allocate<CombatBehaviorBlindFireFromCover>   combatbehaviorstack.inl:74
namespace f4m_1411c5c10 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

uint64_t CombatBehaviorStack_Allocate_3(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value3) + value7) + 0x1);
    CombatBehaviorEventSink_ctor_2((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1411c5c10

// @f4 0x1411c5c80
// CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverDirection>   combatbehaviorstack.inl:74
namespace f4m_1411c5c90 {
// CombatBehaviorStack_Allocate_4: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_4();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_4()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1411c5c90

// @f4 0x1411c5ce0
// CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverPosition>   combatbehaviorstack.inl:74
namespace f4m_1411c5cf0 {
// src: reasoned (a 32-byte record placed in the buffer)
struct Record_1411c5cf0
{
    Record_1411c5cf0() : unk00(NULL), unk08(NULL), minA(-FLT_MAX), minB(-FLT_MAX) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    uint32_t unk10;
    float    minA;  // 0x14
    float    minB;  // 0x18
    uint32_t unk1C;
};

struct Buffer_1411c5cf0;

// src: reasoned (a buffer and an offset into it)
struct BufferHandle_1411c5cf0
{
    BufferHandle_1411c5cf0(Buffer_1411c5cf0* b, uint32_t o) : buffer(b), offset(o) {}

    Buffer_1411c5cf0* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// src: reasoned (a growable byte buffer)
struct Buffer_1411c5cf0
{
    BufferHandle_1411c5cf0 CombatBehaviorStack_Allocate_5();
    void                   CombatBehaviorStack_CheckBuffer(uint32_t size); // grows the buffer

    uint8_t* data;     // 0x00
    uint32_t capacity; // 0x08
    uint32_t size;     // 0x0C
};

// Appends a new record to the buffer and returns its handle.
BufferHandle_1411c5cf0 Buffer_1411c5cf0::CombatBehaviorStack_Allocate_5()
{
    uint32_t newSize = size + 0x20;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = size;
    BufferHandle_1411c5cf0 handle(this, offset);
    size = newSize;
    new (data + offset) Record_1411c5cf0();
    return handle;
}
}   // namespace f4m_1411c5cf0

// @f4 0x1411c5d40
// CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverStance>   combatbehaviorstack.inl:74
namespace f4m_1411c5d50 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_6(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c5d50

// @f4 0x1411c5d90
// CombatBehaviorStack::Allocate<CombatBehaviorContextCover>   combatbehaviorstack.inl:74
namespace f4m_1411c5da0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatStaticBlackboard_ctor(void* self);

struct Cls_1411c5da0 {
    void* data;
    uint8_t unk08[4];
    uint32_t offset;
};

struct Node_1411c5da0 {
    void* unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" void* CombatBehaviorStack_Allocate_7(Cls_1411c5da0* self, void* out)
{
    void* arr = BSTSingletonImplicit_QInstance();
    uint32_t size = (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arr) + 0x18) + 3) & 0xfffffffc;
    size = (size + 0x28) & 0xfffffffc;
    size += self->offset;
    CombatBehaviorStack_CheckBuffer(self, size);
    uint32_t old = self->offset;
    self->offset = size;
    *reinterpret_cast<Cls_1411c5da0**>(out) = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = old;
    Node_1411c5da0* node = reinterpret_cast<Node_1411c5da0*>(
        reinterpret_cast<uint8_t*>(self->data) + old);
    if (node != nullptr) {
        CombatStaticBlackboard_ctor(node);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk10 = -3.402823466e38f;
        node->unk14 = -3.402823466e38f;
        node->unk00 = nullptr;
        node->unk18 = -3.402823466e38f;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk08 = nullptr;
        node->unk1c = -3.402823466e38f;
        node->unk20 = 0;
        node->unk22 = 0;
    }
    return out;
}
}   // namespace f4m_1411c5da0

// @f4 0x1411c5e20
// CombatBehaviorStack::Allocate<CombatBehaviorCoverAdvance>   combatbehaviorstack.inl:74
namespace f4m_1411c5e30 {
// A 0x38-byte record kept inside a growable byte buffer.
struct Record
{
    Record()
        : unk00(0), unk08(0), unk10(0), unk18(0), unk28(-3.402823466e+38f), unk2C(-3.402823466e+38f), unk30(-1.0f)
    {
        void** slot = &unk20;
        *slot = 0;
    }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float unk28;
    float unk2C;
    float unk30;
};

struct ByteBuffer;

// A record's position: the buffer and the byte offset into it.
struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    RecordHandle CombatBehaviorStack_Allocate_8();
};

// Appends a default-constructed record and returns where it lives.
RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_8()
{
    uint32_t newSize = used + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle;
    handle.buffer = this;
    handle.offset = used;
    used = newSize;
    new (data + handle.offset) Record();
    return handle;
}
}   // namespace f4m_1411c5e30

// @f4 0x1411c5ea0
// CombatBehaviorStack::Allocate<CombatBehaviorCoverFlank>   combatbehaviorstack.inl:74
namespace f4m_1411c5eb0 {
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

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverFlank_Enter();
    void Enter() { CombatBehaviorCoverFlank_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorCoverFlank on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverFlank>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCoverFlank) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCoverFlank;
    return object;
}
}   // namespace f4m_1411c5eb0

// @f4 0x1411c5f80
// CombatBehaviorStack::Allocate<CombatBehaviorCoverRush>   combatbehaviorstack.inl:74
namespace f4m_1411c5f90 {
// CombatBehaviorStack_Allocate_9: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_9();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_9()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1411c5f90

// @f4 0x1411c5fe0
// CombatBehaviorStack::Allocate<CombatBehaviorFindCover>   combatbehaviorstack.inl:74
namespace f4m_1411c5ff0 {
// The 0x38-byte record appended to the stack's data block: five pointer slots,
// two running minima and a weight.
struct Data {
    void* p[5];
    float minA;
    float minB;
    float weight;
    char pad[4];
    Data() throw()
    {
        minA = -3.402823466e+38f;
        minB = -3.402823466e+38f;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        weight = -1.0f;
        p[4] = 0;
    }
};

struct Stack;
struct Ref { Stack* stack; unsigned int offset; };

struct Stack {
    char* data;
    char pad[4];
    unsigned int size;
    void CombatBehaviorStack_CheckBuffer(unsigned int newSize);
    Ref CombatBehaviorStack_Allocate_10();
};

Ref Stack::CombatBehaviorStack_Allocate_10()
{
    unsigned int newSize = size + sizeof(Data);
    CombatBehaviorStack_CheckBuffer(newSize);
    Ref r;
    unsigned int off = size;
    r.stack = this;
    r.offset = off;
    size = newSize;
    new (data + off) Data;
    return r;
}
}   // namespace f4m_1411c5ff0

// @f4 0x1411c6060
// CombatBehaviorStack::Allocate<CombatBehaviorFindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >   combatbehaviorstack.inl:86
namespace f4m_1411c6070 {
struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(BlockBuffer* buffer, uint32_t size);

struct RangeEntry {
    RangeEntry() {
        minimum = -3.402823466e+38F;
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
        maximum = -3.402823466e+38F;
        unk20 = 0;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float minimum;
    float maximum;
    float value;
    uint32_t unk34;
};

struct FloatSource {
    float (*function)(void* argument);
    void* argument;
};

struct BlockBuffer {
    BlockRef CombatBehaviorStack_Allocate_11(const FloatSource* source);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Appends a range entry initialised from source and returns a reference to it.
BlockRef BlockBuffer::CombatBehaviorStack_Allocate_11(const FloatSource* source) {
    uint32_t newUsed = used + sizeof(RangeEntry);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    BlockRef ref;
    uint32_t offset = used;
    used = newUsed;
    ref.buffer = this;
    ref.offset = offset;
    void* slot = data + offset;
    if (slot) {
        float initial = source->function(source->argument);
        RangeEntry* entry = new (slot) RangeEntry();
        entry->value = initial;
    }
    return ref;
}
}   // namespace f4m_1411c6070

// @f4 0x1411c6140
// CombatBehaviorStack::Allocate<CombatBehaviorLoop>   combatbehaviorstack.inl:74
namespace f4m_1411c6150 {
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

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that runs its children again and again.  src: RTTI (name); layout src: reasoned
class CombatBehaviorLoop {
public:
    CombatBehaviorLoop() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorLoop on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorLoop) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorLoop;
    return object;
}
}   // namespace f4m_1411c6150

// @f4 0x1411c6190
// CombatBehaviorStack::Allocate<CombatBehaviorWaitBehindCover>   combatbehaviorstack.inl:74
namespace f4m_1411c61a0 {
// One 0x20-byte slot of the byte arena.  src: reasoned name
struct Element {
    char flag0;         // +0x00
    char flag1;         // +0x01
    char pad02[6];
    void* field08;      // +0x08
    void* field10;      // +0x10
    float value18;      // +0x18
    float limit1c;      // +0x1c
};

// A growable byte arena; used is a byte offset into data.  src: reasoned name
struct ByteArray {
    void* data;         // +0x00
    uint32_t capacity;  // +0x08
    uint32_t used;      // +0x0c
};

// A cursor into the arena: the array and the slot's byte offset.  src: reasoned name
struct Iterator {
    ByteArray* array;   // +0x00
    uint32_t offset;    // +0x08
    char pad0c[4];
};

extern "C" void CombatBehaviorStack_CheckBuffer(ByteArray* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_3(void* member);
extern "C" float AITimer_fTimer;

// Appends one zeroed element to the arena and returns a cursor to it.
// src: reasoned name
Iterator& CombatBehaviorStack_Allocate_13(ByteArray* self, Iterator* out)
{
    uint32_t offset = self->used;
    uint32_t newUsed = offset + 0x20;

    CombatBehaviorStack_CheckBuffer(self, newUsed);

    uint32_t old = self->used;
    self->used = newUsed;
    out->array = self;
    out->offset = old;

    Element* element = (Element*)((char*)self->data + old);
    if (element != NULL) {
        CombatBehaviorEventSink_ctor_3(&element->flag1);
        element->field08 = NULL;
        element->field10 = NULL;
        element->value18 = AITimer_fTimer;
        element->limit1c = -3.402823466e38f;
    }

    return *out;
}
}   // namespace f4m_1411c61a0

// @f4 0x1411c6200
// CombatBehaviorStack::Allocate<CombatBehaviorWaitBehindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >   combatbehaviorstack.inl:86
namespace f4m_1411c6210 {
// Appends a 32-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and initialises it from the getter's current value (the getter's function applied to its object):
// part at +1 set up by CombatBehaviorEventSink_ctor_3, no pointers, the value at +0x1c and the default from AITimer_fTimer at +0x18.
// Real names unknown.

extern const float AITimer_fTimer;

struct Getter1411c6210
{
    float operator()() const { return function(object); }

    float (*function)(void* object);   // 00
    void* object;                      // 08
};

struct Flags1411c6210
{
    void CombatBehaviorEventSink_ctor_3();
};

struct Record1411c6210
{
    void Init(const Getter1411c6210& getter)
    {
        float current = getter();
        flags.CombatBehaviorEventSink_ctor_3();
        first = 0;
        second = 0;
        weight = AITimer_fTimer;
        value = current;
    }

    uint8_t unk00;          // 00
    Flags1411c6210 flags;   // 01
    char unk02[0x08 - 0x02];
    void* first;            // 08
    void* second;           // 10
    float weight;           // 18
    float value;            // 1c
};

struct ByteBuffer1411c6210;

struct RecordRef1411c6210
{
    ByteBuffer1411c6210* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer1411c6210
{
    RecordRef1411c6210 Append(const Getter1411c6210& getter);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef1411c6210 ByteBuffer1411c6210::Append(const Getter1411c6210& getter)
{
    uint32_t newSize = size + sizeof(Record1411c6210);
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef1411c6210 ref;
    ref.buffer = this;
    ref.offset = offset;
    Record1411c6210* record = (Record1411c6210*)(data + offset);
    if (record)
        record->Init(getter);
    return ref;
}
}   // namespace f4m_1411c6210

// @f4 0x1411c6300
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_4259d04dcd6269b20a984e163ae602ac> >   bstarray.h:614
namespace f4m_1411c6310 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411c6310

// @f4 0x1411c6510
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e359574c45f122e8f912d693df6aa811> >   bstarray.h:614
namespace f4m_1411c6520 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1411c6520

// @f4 0x1411c6920
// CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>   combatpathutilities.inl:69
namespace f4m_1411c6930 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_FUN_1411c6930;

struct Flags_FUN_1411c6930
{
	uint64_t bits;
};

struct MadeVtbl_FUN_1411c6930
{
	void* slots[21];
	void (*Setup)(Made_FUN_1411c6930* self, Flags_FUN_1411c6930 flags); // 0xA8
};

struct Made_FUN_1411c6930
{
	MadeVtbl_FUN_1411c6930* vtbl;
};

struct Counted_FUN_1411c6930
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_FUN_1411c6930
{
	uint8_t pad00[0x40];
	Counted_FUN_1411c6930* counted; // 0x40
};

struct Source_FUN_1411c6930
{
	uint8_t pad00[0x328];
	Holder_FUN_1411c6930* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_FUN_1411c6930* source, Flags_FUN_1411c6930 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_FUN_1411c6930* source, Flags_FUN_1411c6930 flags);
bool TESObjectREFR_IsCellAttached(Source_FUN_1411c6930* source);
Made_FUN_1411c6930* CombatPathT_ctor(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* CombatPathT_ctor_2(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* CombatPathT_ctor_3(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);
Made_FUN_1411c6930* CombatPathT_ctor_4(void* memory, Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

Made_FUN_1411c6930* CombatPathUtilities_CreateCombatPath(Source_FUN_1411c6930* source, void* target, void* extra, Flags_FUN_1411c6930 flags)
{
	Made_FUN_1411c6930* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_2(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_4(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace f4m_1411c6930

// @f4 0x1411c6b00
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void   combatbehaviortree.inl:178
namespace f4m_1411c6b10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node).
class CombatBehaviorContextCover
{
};
struct OpLessThan;

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan> > CoverExpression_1411c6b10;

// Creates the conditional node for a cover-context "member function < value" expression.
CombatBehaviorTreeConditionalNode<CoverExpression_1411c6b10>* CombatBehaviorTree_CreateConditionalNode_2(const CoverExpression_1411c6b10& expression, bool negate)
{
    return new CombatBehaviorTreeConditionalNode<CoverExpression_1411c6b10>(expression, negate);
}
}   // namespace f4m_1411c6b10

// @f4 0x1411c6ba0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1411c6bb0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79378;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d79378;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c6bb0

// @f4 0x1411c6c30
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)c   combatbehaviortree.inl:178
namespace f4m_1411c6c40 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79258;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_3(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d79258;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c6c40

// @f4 0x1411c6cc0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextCover>   combatbehaviortree.inl:186
namespace f4m_1411c6cd0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextCover;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Create();
}   // namespace f4m_1411c6cd0

// @f4 0x1411c6e30
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>   combatpathutilities.h:59
namespace f4m_1411c6e40 {
struct CombatPath;
struct CombatPathBuilder;
struct CombatTarget;
struct FlankCoverRequest;
struct PathingSearchPolicy;
struct CombatPathDestinationNone {};

CombatPath* CombatPathUtilities_CreateGenericPath(CombatPathBuilder* builder, const CombatTarget& target,
                          const FlankCoverRequest& request, const CombatPathDestinationNone& destination,
                          const PathingSearchPolicy& policy);

CombatPath* CombatPathUtilities_CreateGenericPath_2(CombatPathBuilder* builder, const CombatTarget& target,
                       const FlankCoverRequest& request, const PathingSearchPolicy& policy)
{
    CombatPathDestinationNone destination;
    return CombatPathUtilities_CreateGenericPath(builder, target, request, destination, policy);
}
}   // namespace f4m_1411c6e40

// @f4 0x1411c6e50
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>   combatpathutilities.inl:19
namespace f4m_1411c6e60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    float m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct StackObj20
{
    Object5* m0; // +0x0
    void* m8; // +0x8
    Object4* m10; // +0x10
    float m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void* CombatPathUtilities_CreateCombatPath(float, void*, void*, void*);

void* CombatPathUtilities_CreateGenericPath(void* apArg1, Object* apArg2, Object3* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    void* value = apArg2->m0;
    tmp.m0 = 0;
    tmp.m8 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        _InterlockedIncrement((long*)&apArg2->m8->m8);
        value3 = value2;
    }
    float value4 = apArg2->m10;
    tmp.m10 = (Object4*)value3;
    void* value5 = apArg3->m0;
    tmp.m18 = value4;
    tmp.m20 = value5;
    tmp.m28 = apArg3->m8;
    tmp.m30 = apArg3->m10;
    void* result = CombatPathUtilities_CreateCombatPath(value4, &tmp, apArg4, apArg5);
    if (tmp.m10 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m10->m8) == 0)
        {
            tmp.m10->vf1();
        }
    }
    if (tmp.m0 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m0->m8) == 0)
        {
            tmp.m0->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_1411c6e60

// @f4 0x1411c6ff0
// CombatBehaviorTree::CreateObject<CombatBehaviorAttackFromCover>   combatbehaviortree.inl:100
namespace f4m_1411c7000 {
// src: RTTI vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackFromCover@@@@6B@
// The node is allocated from the combat behavior tree node memory manager, then constructed
// in place with the attack-from-cover vtable.

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_142d789b8;

void MemoryManager_UpdateInitState(void* manager, int* guard);
void* MemoryManager_Allocate(void* manager, unsigned long size, unsigned long align, unsigned long alignment);
void* CombatBehaviorTreeNode_ctor(void* node);
}

struct AttackFromCoverNode {
    void* vtable;
    unsigned char rest[0x20];
};

// Creates a combat behavior tree node for attacking from cover.
AttackFromCoverNode* CreateAttackFromCoverNode()  // src: RTTI vtable of CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    AttackFromCoverNode* node = (AttackFromCoverNode*)MemoryManager_Allocate(DAT_1438cc980, sizeof(AttackFromCoverNode), 0, 0);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d789b8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c7000

// @f4 0x1411c7060
// CombatBehaviorTree::CreateObject<CombatBehaviorBlindFireFromCover>   combatbehaviortree.inl:100
namespace f4m_1411c7070 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlindFireFromCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::Create();
}   // namespace f4m_1411c7070

// @f4 0x1411c70d0
// CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverDirection>   combatbehaviortree.inl:100
namespace f4m_1411c70e0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverDirection;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::Create();
}   // namespace f4m_1411c70e0

// @f4 0x1411c7140
// CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverPosition>   combatbehaviortree.inl:100
namespace f4m_1411c7150 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverPosition;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::Create();
}   // namespace f4m_1411c7150

// @f4 0x1411c71b0
// CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverStance>   combatbehaviortree.inl:100
namespace f4m_1411c71c0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverStance;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Create();
}   // namespace f4m_1411c71c0

// @f4 0x1411c7220
// CombatBehaviorTree::CreateObject<CombatBehaviorCoverAdvance>   combatbehaviortree.inl:100
namespace f4m_1411c7230 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverAdvance;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Create();
}   // namespace f4m_1411c7230

// @f4 0x1411c7290
// CombatBehaviorTree::CreateObject<CombatBehaviorCoverFlank>   combatbehaviortree.inl:100
namespace f4m_1411c72a0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverFlank;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Create();
}   // namespace f4m_1411c72a0

// @f4 0x1411c7300
// CombatBehaviorTree::CreateObject<CombatBehaviorCoverPairedRush>   combatbehaviortree.inl:100
namespace f4m_1411c7310 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverPairedRush;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::Create();
}   // namespace f4m_1411c7310

// @f4 0x1411c7370
// CombatBehaviorTree::CreateObject<CombatBehaviorCoverRush>   combatbehaviortree.inl:100
namespace f4m_1411c7380 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverRush;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::Create();
}   // namespace f4m_1411c7380

// @f4 0x1411c73e0
// CombatBehaviorTree::CreateObject<CombatBehaviorFindCover>   combatbehaviortree.inl:100
namespace f4m_1411c73f0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Create();
}   // namespace f4m_1411c73f0

// @f4 0x1411c7450
// CombatBehaviorTree::CreateObject<CombatBehaviorFindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >   combatbehaviortree.inl:109
namespace f4m_1411c7460 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* const DAT_142d791f8[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
    void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
    void CombatBehaviorTreeNode_ctor(void* p);
}

struct NewObj_1411c7460 {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src_1411c7460 {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone_1411c7460();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src_1411c7460::CreateClone_1411c7460()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    NewObj_1411c7460* obj = (NewObj_1411c7460*)MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (obj) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtbl = DAT_142d791f8;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace f4m_1411c7460

// @f4 0x1411c75c0
// CombatBehaviorTree::CreateObject<CombatBehaviorWaitBehindCover>   combatbehaviortree.inl:100
namespace f4m_1411c75d0 {
struct MemoryManager;
struct BehaviorNode
{
    const void* dispatch;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d787d8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* CombatBehaviorTreeNode_ctor(BehaviorNode* node);

BehaviorNode* CombatBehaviorTree_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BehaviorNode* node = static_cast<BehaviorNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(BehaviorNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d787d8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c75d0

// @f4 0x1411c7630
// CombatBehaviorTree::CreateObject<CombatBehaviorWaitBehindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >   combatbehaviortree.inl:109
namespace f4m_1411c7640 {
struct MemoryManager;
struct GameSetting;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d78838[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct WaitDurationExpression
{
    float (*evaluate)(GameSetting* setting);
    GameSetting* setting;
};

struct WaitBehindCoverNode
{
    const void** dispatch;
    const char* name;
    void* parent;
    void* children;
    uint32_t childCount;
    WaitDurationExpression duration;
};

void CombatBehaviorTreeNode_ctor(WaitBehindCoverNode* node);

WaitBehindCoverNode* CombatBehaviorTree_CreateObject_2(const WaitDurationExpression& duration)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    WaitBehindCoverNode* node = static_cast<WaitBehindCoverNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(WaitBehindCoverNode), 0, false));

    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d78838;
        node->duration = duration;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411c7640

// @f4 0x1411c76e0
// CombatBehaviorStack::Deallocate<CombatBehaviorAttackFromCover>   combatbehaviorstack.inl:138
namespace f4m_1411c76f0 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorAttackFromCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate(Object* object)
{
    CombatBehaviorAttackFromCover_dtor(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c76f0

// @f4 0x1411c7710
// CombatBehaviorStack::Deallocate<CombatBehaviorBlindFireFromCover>   combatbehaviorstack.inl:138
namespace f4m_1411c7720 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorAttackFromCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate_2(Object* object)
{
    CombatBehaviorAttackFromCover_dtor(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c7720

// @f4 0x1411c7750
// CombatBehaviorStack::Deallocate<CombatBehaviorChangeCoverPosition>   combatbehaviorstack.inl:138
namespace f4m_1411c7760 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_3(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x20)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x20;
}
}   // namespace f4m_1411c7760

// @f4 0x1411c77c0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextCover>   combatbehaviorstack.inl:138
namespace f4m_1411c77d0 {
struct Buffer
{
    uint64_t data;
    uint8_t unknown008[4];
    uint32_t used;
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* BSTSingletonImplicit_QInstance();

void CombatBehaviorContextCover_dtor(uint64_t destination);

void CombatBehaviorStack_Deallocate_4(Buffer* object)
{
    const AllocationInfo* info = BSTSingletonImplicit_QInstance();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = object->data + (object->used - block);
    CombatBehaviorContextCover_dtor(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    object->used -= shrink;
}
}   // namespace f4m_1411c77d0

// @f4 0x1411c7800
// CombatBehaviorStack::Deallocate<CombatBehaviorCoverAdvance>   combatbehaviorstack.inl:138
namespace f4m_1411c7810 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate_5(Object* object)
{
    CombatBehaviorFindCover_dtor(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7810

// @f4 0x1411c7830
// CombatBehaviorStack::Deallocate<CombatBehaviorCoverFlank>   combatbehaviorstack.inl:138
namespace f4m_1411c7840 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate_6(Object* object)
{
    CombatBehaviorFindCover_dtor(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7840

// @f4 0x1411c7860
// CombatBehaviorStack::Deallocate<CombatBehaviorCoverPairedRush>   combatbehaviorstack.inl:138
namespace f4m_1411c7870 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_7(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411c7870

// @f4 0x1411c7890
// CombatBehaviorStack::Deallocate<CombatBehaviorCoverRush>   combatbehaviorstack.inl:138
namespace f4m_1411c78a0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Obj_1411c78a0
{
    virtual void v0();
    virtual void Destroy();
    uint32_t refCount;
};

struct Elem_1411c78a0
{
    Obj_1411c78a0* a;
    Obj_1411c78a0* b;
    uint64_t extra;
};

struct Stack_1411c78a0
{
    char* data;
    uint32_t pad8;
    uint32_t size;
    void CombatBehaviorStack_Deallocate_8();
};

static inline void Release_1411c78a0(Obj_1411c78a0* o)
{
    if (o && AtomicDecrement((long*)&o->refCount) == 0)
        o->Destroy();
}

void Stack_1411c78a0::CombatBehaviorStack_Deallocate_8()
{
    Elem_1411c78a0* e = (Elem_1411c78a0*)(data + (size - 0x18));
    Release_1411c78a0(e->b);
    Release_1411c78a0(e->a);
    size -= 0x18;
}
}   // namespace f4m_1411c78a0

// @f4 0x1411c78f0
// CombatBehaviorStack::Deallocate<CombatBehaviorFindCover>   combatbehaviorstack.inl:138
namespace f4m_1411c7900 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate_9(Object* object)
{
    CombatBehaviorFindCover_dtor(object->data + (object->count - 0x38));
    object->count += -0x38;
}
}   // namespace f4m_1411c7900

// @f4 0x1411c7940
// CombatBehaviorStack::Deallocate<CombatBehaviorWaitBehindCover>   combatbehaviorstack.inl:138
namespace f4m_1411c7950 {
struct Object
{
    uint8_t* data;
    uint8_t unknown008[0x4];
    uint32_t count;
};

void CombatBehaviorWaitBehindCover_dtor(uint8_t* data);

void CombatBehaviorStack_Deallocate_10(Object* object)
{
    CombatBehaviorWaitBehindCover_dtor(object->data + (object->count - 0x20));
    object->count += -0x20;
}
}   // namespace f4m_1411c7950

// @f4 0x1411c7970
// CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >   combatbehaviortree.inl:160
namespace f4m_1411c7980 {
// Base node of a behavior tree: only its vtable pointer is used here.
struct CombatBehaviorTreeNode
{
    void* vtable;          // +0x00
    char  baseFields[0x20]; // +0x08
};

// Expression that wraps a member-function pointer to evaluate.
struct CombatBehaviorExpression
{
    void* Function; // +0x00
};

// Node that evaluates one expression.
struct CombatBehaviorEvaluateFunctionNode : CombatBehaviorTreeNode
{
    void* Value; // +0x28
};

// src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apInitState, unsigned int* apInitFence);
void* MemoryManager_Allocate(void* apAllocator, unsigned int auiSize, unsigned int auiAlignment, bool abUnused);
void CombatBehaviorTreeNode_ctor(void* apNode);

extern const unsigned char DAT_142d78ad8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 - CombatBehaviorTree::EvaluateFunction<...>
void* CombatBehaviorTree_EvaluateFunction(CombatBehaviorExpression* arFunction)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorEvaluateFunctionNode* node =
        (CombatBehaviorEvaluateFunctionNode*)MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = (void*)DAT_142d78ad8;
        node->Value = arFunction->Function;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_1411c7980

// @f4 0x1411c79f0
// Find<BSFastNavmeshEdgeHandle,<lambda_0b0249b549cfd08456a9b870d37e784c>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411c7a00 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_f(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7a00

// @f4 0x1411c7a40
// Find<BSFastNavmeshEdgeHandle,<lambda_6a6468d303237fa5386be73f25d7345f>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411c7a50 {
struct Elem_1411c7a50
{
    uint64_t pad0;
    uint16_t id;
    uint8_t pad[14];
};

struct Array_1411c7a50
{
    Elem_1411c7a50* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

int Find_2(Array_1411c7a50* arr, const uint16_t* key, uint32_t start)
{
    int found = -1;
    uint32_t i = start;
    for (; i < arr->size && found == -1; ++i)
    {
        if (arr->data[i].id == *key)
            found = i;
    }
    return found;
}
}   // namespace f4m_1411c7a50

// @f4 0x1411c7a90
// Find<BSFastNavmeshEdgeHandle,<lambda_df75f7186809a41bfd8294e16aa1a310>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411c7aa0 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_3(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7aa0

// @f4 0x1411c7ae0
// Find<BSFastNavmeshEdgeHandle,<lambda_ef8a19bd69df1d7652a51622afb17600>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411c7af0 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_4(SearchArray* array, SearchKey* wanted, unsigned int start)
{
    int found = -1;
    for (unsigned int index = start; index < array->base.size && found == -1; ++index) {
        if (array->entries()[index].key == wanted->key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1411c7af0

// @f4 0x1411c7b30
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_0d7a2012b669a1efeae486b1d1347a0b> >   bstarray.h:712
namespace f4m_1411c7b40 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_0d7a2012b669a1efeae486b1d1347a0b_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest0d7a2012b669a1efeae486b1d1347a0b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_0d7a2012b669a1efeae486b1d1347a0b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach<ShapeTest0d7a2012b669a1efeae486b1d1347a0b>(ShapeTest0d7a2012b669a1efeae486b1d1347a0b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411c7b40

// @f4 0x1411c7c00
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_1639204bbfbf7da98904ff4bd9227f46> >   bstarray.h:712
namespace f4m_1411c7c10 {
struct Form_1411c7c10
{
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
};

struct Entry_1411c7c10
{
    Form_1411c7c10* form;             // 0x00
    char pad08[0x10];
    uint32_t id;                      // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Node_1411c7c10
{
    char pad00[8];
    void* target;                     // 0x08
};

struct Holder2_1411c7c10
{
    Node_1411c7c10* node;
};

struct Query_1411c7c10
{
    const uint8_t* type;              // 0x00
    Holder2_1411c7c10** source;       // 0x08
};

struct EntryArray_1411c7c10
{
    Entry_1411c7c10* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry_1411c7c10* begin() { return size == 0 ? 0 : data; }
    Entry_1411c7c10* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_2(Query_1411c7c10* query);
};

extern float DAT_143720948;
float Actor_GetAmmoClipPercentage(void* target, uint32_t id);

int EntryArray_1411c7c10::BSTArray_ForEach_2(Query_1411c7c10* query)
{
    Entry_1411c7c10* it = begin();
    Entry_1411c7c10* last = end();
    int result = 1;
    while (it != last)
    {
        if (it->form->type == *query->type)
        {
            float limit = DAT_143720948;
            void* target = (*query->source)->node->target;
            float value = Actor_GetAmmoClipPercentage(target, it->id);
            result = !(limit > value);
        }
        else
        {
            result = 1;
        }
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1411c7c10

// @f4 0x1411c7cc0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_4a5b42d6f3a9d6cccc1f1c9533bedf2d> >   bstarray.h:712
namespace f4m_1411c7cd0 {
// BSTArray_ForEach_3: hands each item of an array whose object has the filter's type to lambda_06d5158c_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_06d5158c_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_06d5158c_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_3(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_3(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1411c7cd0

// @f4 0x1411c7d60
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_5e06a2874019c318780fa75d56356dd9> >   bstarray.h:712
namespace f4m_1411c7d70 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_5e06a2874019c318780fa75d56356dd9_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest5e06a2874019c318780fa75d56356dd9 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5e06a2874019c318780fa75d56356dd9_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_4(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_4<ShapeTest5e06a2874019c318780fa75d56356dd9>(ShapeTest5e06a2874019c318780fa75d56356dd9& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411c7d70

// @f4 0x1411c7ed0
// CombatGroup::ForEachActiveMemberT<<lambda_8843e56172738e2a39e4ccafe3c3a3ec> >   combatgroup.h:614
namespace f4m_1411c7ee0 {
struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    unsigned int m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0xaf];
    unsigned char md0;
};

struct Actor
{
    void** m0;
    int* m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* volatile m8;
};

extern float DAT_1437211e8;
extern float DEG_1_f;
void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
unsigned char Actor_IsPointInAimCone(void*, void*, float);
unsigned char Actor_IsInActiveCombat(void*);

static inline Object2* GetSmartPointer(int handle)
{
    StackObj20 tmp;
    tmp.m0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &tmp.m0);
    Object2* spmember = (Object2*)tmp.m0;
    tmp.m8 = spmember;
    return spmember;
}

int CombatGroup_ForEachActiveMemberT(Object* arFunctor, Actor* apIgnoreMember, void* apArg1)
{
    unsigned int i = 0;
    if (arFunctor->m30 > i)
    {
        do
        {
            Object2* spmember = GetSmartPointer(*(int*)((uint8_t*)arFunctor->m20 + (((unsigned __int64)i) * 3) * 8));
            if (spmember != 0)
            {
                unsigned char result2 = Actor_IsInActiveCombat(spmember);
                if (result2 != 0)
                {
                    unsigned char result3 = spmember->vf192(0);
                    if (result3 == 0 && (void*)spmember != (void*)apArg1)
                    {
                        void* hoist0 = apIgnoreMember->m0[1];
                        unsigned char result4 = Actor_IsPointInAimCone(hoist0, &spmember->md0, DEG_1_f * DAT_1437211e8);
                        if (result4 != 0)
                        {
                            ++apIgnoreMember->m8[0];
                        }
                    }
                }
                Object6* sub = (Object6*)&spmember->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
            ++i;
        } while (i < arFunctor->m30);
    }
    return 1;
}
}   // namespace f4m_1411c7ee0

// @f4 0x1411c7fe0
// AIProcess::ForEachAimModel<<lambda_e09ee06f933bb3066bf0744c59a5c937> >   aiprocess.h:1457
namespace f4m_1411c7ff0 {
void AIProcess_ForEachEquippedItem(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem(owner, 0x2b, &pointer);
}
}   // namespace f4m_1411c7ff0

// @f4 0x1411c8010
// AIProcess::ForEachEquippedItem<<lambda_559abf465c03344671711c8e157314e7> >   aiprocess.h:1438
namespace f4m_1411c8020 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall lambda_06d5158c_op_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall AIProcess_ForEachEquippedItem_2(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_06d5158c_op_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_1411c8020

// @f4 0x1411c8100
// AIProcess::ForEachEquippedItem<<lambda_580d7e7fd719d01623bb165d96a4c769> >   aiprocess.h:1438
namespace f4m_1411c8110 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_2(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_3(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_2(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1411c8110

// @f4 0x1411c82b0
// AIProcess::ForEachEquippedWeapon<<lambda_06d5158cdce3d907b2f71d3ced7576c3> >   aiprocess.h:1452
namespace f4m_1411c82c0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_2(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_2(process, 0x2b, &slot);
}
}   // namespace f4m_1411c82c0

// @f4 0x1411c82d0
// AIProcess::ForEachEquippedWeapon<<lambda_64589acd492a2f72c50aadbdb217b222> >   aiprocess.h:1452
namespace f4m_1411c82e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel1411c82e0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_2(void*, void**);

int AIProcess_ForEachEquippedWeapon_2(Rel1411c82e0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel1411c82e0* obj = (Rel1411c82e0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_2(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_1411c82e0

// @f4 0x1411c8370
// AIProcess::ForEachEquippedWeapon<<lambda_cdddbe4e7e0639be74793a73514a7316> >   aiprocess.h:1452
namespace f4m_1411c8380 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_3(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_1411c8380

// @f4 0x1411c83b0
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> const >   combatpathbuilder.inl:82
namespace f4m_1411c83c0 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath1411c83c0 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId1411c83c0()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId1411c83c0()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_1411c83c0(CombatPath1411c83c0* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId1411c83c0();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId1411c83c0();
    return GetOpenBuilderTypeId1411c83c0();
}
}   // namespace f4m_1411c83c0

// @f4 0x1411c8460
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindFlankCover>   combatpathbuilder.inl:78
namespace f4m_1411c8470 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1411c8470()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1411c8470

// @f4 0x1411c8500
// CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindFlankCover>   combatpathbuilder.h:325
namespace f4m_1411c8510 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
void BSCRC32_GenerateCRC(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindFlankCover": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindFlankCoverType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC(&typeID, "CombatPathingGoalPolicyFindFlankCover", nullptr, nullptr);
        DAT_145ada2d8 = typeID;
    }
    sink->WriteTypeID(DAT_145ada2d8);
}
}   // namespace f4m_1411c8510

// @f4 0x1411c87b0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCover>   combatbehaviorstack.h:97
namespace f4m_1411c87c0 {
// Static blackboard member array; the member size sits at offset 0x18.
struct CombatBlackboardMemberArray  // src: PDB 1.10.155
{
    char pad[0x18];
    unsigned int uiMemberSize;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase> > >::QInstance  // src: PDB 1.10.155
extern CombatBlackboardMemberArray* BSTSingletonImplicit_QInstance();

// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCover>()  // src: PDB 1.10.155
__int64 CombatBehaviorStack_GetObjectSize()
{
    CombatBlackboardMemberArray* members = BSTSingletonImplicit_QInstance();
    return ((members->uiMemberSize + 3u) & 0xFFFFFFFCu) + 40u;
}
}   // namespace f4m_1411c87c0

// @f4 0x1411c87d0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextCover>   combatbehaviorstack.h:50
namespace f4m_1411c87e0 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance();

unsigned int CombatBehaviorStackUtilities_GetObjectSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x28;
}
}   // namespace f4m_1411c87e0

// @f4 0x1411c8c00
// Shuffle<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >   bstarrayalg.inl:471
namespace f4m_1411c8c10 {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t auiMax);
}

namespace BSTArrayInternal {
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiItemSize);
}

class CombatConnectedCoverLocation {
public:
    void* pCover;
    uint32_t uiIndex;
    uint32_t uiFlags;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Swap(uint32_t auiFirst, uint32_t auiSecond)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[auiFirst], &(*this)[auiSecond], &temp, sizeof(T));
    }
};

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray);

// Shuffles the array in place: from the last element down, each one is swapped with a random element at or below it.
// src: PC_PDB_2019 0x1411c8c10
template <>
void Shuffle<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >(BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >& arArray)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        for (uint32_t i = uiSize - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            arArray.Swap(i, j);
        }
    }
}
}   // namespace f4m_1411c8c10

// @f4 0x1411c8c90
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >   combatobject.h:106
namespace f4m_1411c8ca0 {
extern char DAT_142d77e50;
extern char DAT_142d77e90;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77e50;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d77e90;
    return object;
}
}   // namespace f4m_1411c8ca0

// @f4 0x1411c8d50
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoR   combatobject.h:106
namespace f4m_1411c8d60 {
extern char DAT_142d77dd0;
extern char DAT_142d77e10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_2();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_2();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77dd0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d77e10;
    return object;
}
}   // namespace f4m_1411c8d60

// @f4 0x1411c8e10
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoRegisterComba   combatobject.h:106
namespace f4m_1411c8e20 {
extern char DAT_142d77d50;
extern char DAT_142d77d90;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_3();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_3(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_3();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77d50;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d77d90;
    return object;
}
}   // namespace f4m_1411c8e20

// @f4 0x1411c8ed0
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::AutoRegisterCombatObject   combatobject.h:106
namespace f4m_1411c8ee0 {
extern char DAT_142d77cd0;
extern char DAT_142d77d10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t CombatPathT_GetClassType_4();
FactoryRegistry* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_4(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_4();
    owner = object;
    key = id;
    object->vtable = &DAT_142d77cd0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d77d10;
    return object;
}
}   // namespace f4m_1411c8ee0

// @f4 0x1411c8f90
// AutoRegisterCombatObject<CombatChangePositionPathController>::AutoRegisterCombatObject<CombatChangePositionPathController>   combatobject.h:106
namespace f4m_1411c8fa0 {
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

extern char DAT_142d78090;
extern char DAT_142d780d0;
extern unsigned int DAT_145ada2e0;
extern unsigned int DAT_145ada2e4;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_5(Registrant* object)
{
    if ((DAT_145ada2e4 & 1) == 0) {
        DAT_145ada2e4 |= 1;
        DAT_145ada2e0 = CombatObjectBase_GenerateClassType("CombatChangePositionPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada2e0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d78090;
    Manager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d780d0;
    return object;
}
}   // namespace f4m_1411c8fa0

// @f4 0x1411c9080
// AutoRegisterCombatObject<CombatFindCoverPathSpeedController>::AutoRegisterCombatObject<CombatFindCoverPathSpeedController>   combatobject.h:106
namespace f4m_1411c9090 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char DAT_142d77b90;
extern const char DAT_142d77bd0;
extern uint32_t DAT_145ada2d0;
extern uint32_t DAT_145ada2d4;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash(FactoryTable* table);

CombatFactoryRegistration* AutoRegisterCombatObject_ctor_6(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145ada2d4 & 1))
    {
        DAT_145ada2d4 |= 1;
        key = CombatObjectBase_GenerateClassType("CombatFindCoverPathSpeedController");
        DAT_145ada2d0 = key;
    }
    else
    {
        key = DAT_145ada2d0;
    }

    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registration;
    registration->vtable = &DAT_142d77b90;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_2()->table;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
    registration->vtable = &DAT_142d77bd0;
    return registration;
}
}   // namespace f4m_1411c9090

// @f4 0x1411c9170
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPol   combatpathingrequestgeneric.h:98
namespace f4m_1411c9180 {
extern int CombatPathingRequestGeneric_GetClassType();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor(void* subobject);

extern char DAT_142d77f30;
extern char DAT_142d77f50;
extern char DAT_142d77f68;
extern char DAT_142d77f88;
extern char DAT_142d77fa8;
extern char DAT_142d77fc8;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor(&object->vtable0, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&object->vtable1, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&object->vtable2);
    object->vtable0 = &DAT_142d77f30;
    object->vtable1 = &DAT_142d77f50;
    object->vtable2 = &DAT_142d77f68;
    object->vtable3 = &DAT_142d77f88;
    object->vtable4 = &DAT_142d77fa8;
    object->vtable5 = &DAT_142d77fc8;
    return object;
}
}   // namespace f4m_1411c9180

// @f4 0x1411c9200
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGenericPath<CombatPathin
namespace f4m_1411c9210 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d77eb0;
extern char DAT_142d77ed0;
extern char DAT_142d77ef0;
extern char DAT_142d77f10;

void AutoRegisterCombatObject_ctor_4(Part* part);
void AutoRegisterCombatObject_ctor_3(Part* part);
void AutoRegisterCombatObject_ctor_2(Part* part);
void AutoRegisterCombatObject_ctor(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor(Request* object)
{
    AutoRegisterCombatObject_ctor_4(&object->part_00);
    AutoRegisterCombatObject_ctor_3(&object->part_08);
    AutoRegisterCombatObject_ctor_2(&object->part_10);
    AutoRegisterCombatObject_ctor(&object->part_18);
    object->part_00.vtable = &DAT_142d77eb0;
    object->part_08.vtable = &DAT_142d77ed0;
    object->part_10.vtable = &DAT_142d77ef0;
    object->part_18.vtable = &DAT_142d77f10;
    return object;
}
}   // namespace f4m_1411c9210

// @f4 0x1411c9280
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCre   bstcreatefactory.h:124
namespace f4m_1411c9290 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9290

// @f4 0x1411c92d0
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFact   bstcreatefactory.h:124
namespace f4m_1411c92e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c92e0

// @f4 0x1411c9320
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<u   bstcreatefactory.h:124
namespace f4m_1411c9330 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9330

// @f4 0x1411c9370
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned   bstcreatefactory.h:124
namespace f4m_1411c9380 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9380

// @f4 0x1411c93c0
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreato   bstcreatefactory.h:124
namespace f4m_1411c93d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_3();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411c93d0

// @f4 0x1411c9410
// AutoRegisterCreator<CombatChangePositionPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatChangePositionPathController,BSTCreateFactoryManager<unsi   bstcreatefactory.h:124
namespace f4m_1411c9420 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9420

// @f4 0x1411c9460
// AutoRegisterCreator<CombatFindCoverPathSpeedController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatFindCoverPathSpeedController,BSTCreateFactoryManager<unsi   bstcreatefactory.h:124
namespace f4m_1411c9470 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFindCoverPathSpeedController;
class CombatObjectBase;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411c9470

// @f4 0x1411c94b0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDesti   bstfactory.h:205
namespace f4m_1411c94c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411c94c0

// @f4 0x1411c9500
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationN   bstfactory.h:205
namespace f4m_1411c9510 {
// Template arguments of the factory (names from the RTTI of its vtable).
class CombatPath;
class CombatObjectBase;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
template <class T> class CombatSharedPathT;
template <class G, class S> class CombatPathRequestGeneric;
template <class P, class R, class D> class CombatPathT;

// Creates a Derived object as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
};

// The creator registry for one key type.  src: RTTI
template <class Key, class Base, uint32_t N>
class BSTCreateFactoryManager {
public:
    static BSTCreateFactoryManager* GetSingleton();

    uint64_t unk00;
    uint8_t factories;  // 0x08: the key -> factory map
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

CombatObjectFactoryManager* BSTSingletonImplicit_QInstance_2();
void BSTScatterTableBase_SetAtImpl(void* map, const uint32_t& key, const void* const& factory);

template <>
inline CombatObjectFactoryManager* CombatObjectFactoryManager::GetSingleton()
{
    return BSTSingletonImplicit_QInstance_2();
}

// A creator that adds itself to the factory manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const uint32_t& key);
    virtual ~AutoRegisterFactory();
};

template <class Creator, class Manager>
AutoRegisterFactory<Creator, Manager>::AutoRegisterFactory(const uint32_t& key)
{
    const void* factory = this;
    BSTScatterTableBase_SetAtImpl(&Manager::GetSingleton()->factories, key, factory);
}

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CombatPathFindFlankCover;

// src: RTTI (vtable of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<...FindFlankCover...>, CombatObjectBase>, ...>)
template AutoRegisterFactory<BSTDerivedCreator<CombatPathFindFlankCover, CombatObjectBase>, CombatObjectFactoryManager>::AutoRegisterFactory(
    const uint32_t& key);
}   // namespace f4m_1411c9510

// @f4 0x1411c9550
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatO   bstfactory.h:205
namespace f4m_1411c9560 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411c9560

// @f4 0x1411c95a0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBa   bstfactory.h:205
namespace f4m_1411c95b0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411c95b0

// @f4 0x1411c95f0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPath   bstfactory.h:205
namespace f4m_1411c9600 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_3();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_3()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1411c9600

// @f4 0x1411c9640
// AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatCha   bstfactory.h:205
namespace f4m_1411c9650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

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
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411c9650

// @f4 0x1411c9690
// AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatFin   bstfactory.h:205
namespace f4m_1411c96a0 {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_2(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall BSTScatterTableBase_SetAtImpl(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char DAT_142d77b90[]; // vftable

// AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>,
//                     BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> constructor // src: PDB 1.10.155
struct AutoRegisterFactory_1411c96a0 {
    const void* __vftable;
};

AutoRegisterFactory_1411c96a0* __fastcall AutoRegisterFactory_ctor(
    AutoRegisterFactory_1411c96a0* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)DAT_142d77b90;
    AutoRegisterFactory_1411c96a0* thisa = pThis;
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_2();
    BSTScatterTableBase_SetAtImpl(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace f4m_1411c96a0

// @f4 0x1411c96e0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<CombatP   bspathfind.h:553
namespace f4m_1411c96f0 {
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_4();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_4() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411c96f0

// @f4 0x1411c97a0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType   bstpathingfactory.h:127
namespace f4m_1411c97b0 {
extern const uint8_t DAT_142d77c38;
extern const uint8_t DAT_142d77c78;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_3(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_3(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d77c38;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_3()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    factory->vtable = &DAT_142d77c78;
    return factory;
}
}   // namespace f4m_1411c97b0

// @f4 0x1411c9860
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:43
namespace f4m_1411c9870 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1411c9870

// @f4 0x1411c9910
// BSTSmallArray<CombatConnectedCoverLocation,16>::BSTSmallArray<CombatConnectedCoverLocation,16>   bstsmallarray.inl:129
namespace f4m_1411c9920 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_1411c9920

// @f4 0x1411c9970
// CombatBehaviorContext<CombatBehaviorContextCover>::CombatBehaviorContext<CombatBehaviorContextCover>
namespace f4m_1411c9980 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1411c9980

// @f4 0x1411c9990
// CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const >::CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const >   combatbehaviorflowcontrol.inl:336
namespace f4m_1411c99a0 {
// src: PC_PDB_2019 0x1411c99a0 (CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorUseCover.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int CombatEventT_uiEventID;  // CombatActorHitEvent's combat event ID

class CombatActorHitEvent;

template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};

class CombatBehavior
{
};

class CombatBehaviorCover
{
};

class CombatBehaviorAttackFromCover : public CombatBehavior, public CombatBehaviorCover,
                                      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatDelegate<Event> delegate;
    delegate.Ptr.CombatPtr_ctor(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(CombatEventT_uiEventID, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace f4m_1411c99a0

// @f4 0x1411c9a10
// CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>::CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:336
namespace f4m_1411c9a20 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID_2;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID_2, &request);
    return object;
}
}   // namespace f4m_1411c9a20

// @f4 0x1411c9a90
// CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:336
namespace f4m_1411c9aa0 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID_2;

void CombatPtr_ctor(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_2();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_3(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction_2;
    CombatEventSource_Register(context->manager->target, CombatEventT_uiEventID_2, &request);
    return object;
}
}   // namespace f4m_1411c9aa0

// @f4 0x1411c9bc0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextCover,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextCover,CombatBehaviorContextBase>
namespace f4m_1411c9bd0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1411c9bd0

// @f4 0x1411c9be0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>,   combatbehaviortreenode.h:224
namespace f4m_1411c9bf0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d792b8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d792b8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9bf0

// @f4 0x1411c9c30
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::CombatBehaviorTreeCondition   combatbehaviortreenode.h:224
namespace f4m_1411c9c40 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d79378[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_2(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d79378;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9c40

// @f4 0x1411c9c80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op   combatbehaviortreenode.h:224
namespace f4m_1411c9c90 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d79258[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_3(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d79258;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1411c9c90

// @f4 0x1411c9cd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>
namespace f4m_1411c9ce0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78598[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78598;
    return this;
}
}   // namespace f4m_1411c9ce0

// @f4 0x1411c9d00
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::CombatBehaviorTreeNodeEvalu   combatbehaviortreenode.h:194
namespace f4m_1411c9d10 {
class CombatBehaviorContextCover {};

struct CoverConditionNode;
typedef bool (CombatBehaviorContextCover::*CoverPredicate)();

struct CoverConditionNode
{
    const void* vtable;
    CoverConditionNode* parent;
    CoverConditionNode* sibling;
    void* behavior;
    uint64_t nodeState;
    CoverPredicate predicate;

    CoverConditionNode* CombatBehaviorTreeNodeEvaluateFunction_ctor(const CoverPredicate& condition);
};

extern const void* const DAT_142d78ad8[];
void CombatBehaviorTreeNode_ctor(CoverConditionNode* node);

CoverConditionNode* CoverConditionNode::CombatBehaviorTreeNodeEvaluateFunction_ctor(const CoverPredicate& condition)
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = DAT_142d78ad8;
    predicate = condition;
    return this;
}
}   // namespace f4m_1411c9d10

// @f4 0x1411c9d40
// CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::CombatBeh   combatbehaviortreenode.h:110
namespace f4m_1411c9d50 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d791f8[];

Object* CombatBehaviorTreeNodeObject1_ctor(Object* apThis, Source* apOther)
{
	CombatBehaviorTreeNode_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d791f8;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411c9d50

// @f4 0x1411c9d80
// CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::Com   combatbehaviortreenode.h:110
namespace f4m_1411c9d90 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d78838[];

Object* CombatBehaviorTreeNodeObject1_ctor_2(Object* apThis, Source* apOther)
{
	CombatBehaviorTreeNode_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d78838;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411c9d90

// @f4 0x1411c9e20
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>::CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>
namespace f4m_1411c9e30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d789b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d789b8;
    return this;
}
}   // namespace f4m_1411c9e30

// @f4 0x1411c9e50
// CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>
namespace f4m_1411c9e60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78a78[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78a78;
    return this;
}
}   // namespace f4m_1411c9e60

// @f4 0x1411c9e80
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>
namespace f4m_1411c9e90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78c58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78c58;
    return this;
}
}   // namespace f4m_1411c9e90

// @f4 0x1411c9eb0
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>
namespace f4m_1411c9ec0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79198[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d79198;
    return this;
}
}   // namespace f4m_1411c9ec0

// @f4 0x1411c9ee0
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>
namespace f4m_1411c9ef0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d790d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d790d8;
    return this;
}
}   // namespace f4m_1411c9ef0

// @f4 0x1411c9f10
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>
namespace f4m_1411c9f20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78f58[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_8();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_8()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78f58;
    return this;
}
}   // namespace f4m_1411c9f20

// @f4 0x1411c9f40
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>
namespace f4m_1411c9f50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78e98[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_9();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_9()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78e98;
    return this;
}
}   // namespace f4m_1411c9f50

// @f4 0x1411c9f70
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>
namespace f4m_1411c9f80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78dd8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_10();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_10()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78dd8;
    return this;
}
}   // namespace f4m_1411c9f80

// @f4 0x1411c9fa0
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>
namespace f4m_1411c9fb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79018[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_11();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_11()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d79018;
    return this;
}
}   // namespace f4m_1411c9fb0

// @f4 0x1411c9fd0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>
namespace f4m_1411c9fe0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78658[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_12();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_12()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78658;
    return this;
}
}   // namespace f4m_1411c9fe0

// @f4 0x1411ca060
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>
namespace f4m_1411ca070 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d787d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_15();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_15()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d787d8;
    return this;
}
}   // namespace f4m_1411ca070

// @f4 0x1411ca0f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>
namespace f4m_1411ca100 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78958[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78958;
    return this;
}
}   // namespace f4m_1411ca100

// @f4 0x1411ca120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>
namespace f4m_1411ca130 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78a18[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_4();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_4()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78a18;
    return this;
}
}   // namespace f4m_1411ca130

// @f4 0x1411ca150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>
namespace f4m_1411ca160 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78bf8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78bf8;
    return this;
}
}   // namespace f4m_1411ca160

// @f4 0x1411ca180
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>
namespace f4m_1411ca190 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79138[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_6();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_6()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d79138;
    return this;
}
}   // namespace f4m_1411ca190

// @f4 0x1411ca1b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>
namespace f4m_1411ca1c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79078[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_7();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_7()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d79078;
    return this;
}
}   // namespace f4m_1411ca1c0

// @f4 0x1411ca1e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>
namespace f4m_1411ca1f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78ef8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_8();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_8()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78ef8;
    return this;
}
}   // namespace f4m_1411ca1f0

// @f4 0x1411ca210
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>
namespace f4m_1411ca220 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78e38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_9();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_9()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78e38;
    return this;
}
}   // namespace f4m_1411ca220

// @f4 0x1411ca240
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>
namespace f4m_1411ca250 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
};

class CombatBehaviorCoverPairedRush;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCoverPairedRush@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeNodeObjectBase();
    virtual ~CombatBehaviorTreeNodeObjectBase();
};

template <>
CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObjectBase()
{
}
}   // namespace f4m_1411ca250

// @f4 0x1411ca270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>
namespace f4m_1411ca280 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78fb8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_10();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_10()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78fb8;
    return this;
}
}   // namespace f4m_1411ca280

// @f4 0x1411ca2a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>
namespace f4m_1411ca2b0 {
// The base combat-behavior tree node constructor is resolved through its
// address placeholder (it initializes the node's fields).
namespace CombatBehaviorTreeNode_ctor {
class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual void Update() {}
};
}  // namespace CombatBehaviorTreeNode_ctor

class CombatBehaviorFindCover {};

// Node wrapper whose vtable identifies the combat behavior it drives.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode_ctor::CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>;
}   // namespace f4m_1411ca2b0

// @f4 0x1411ca330
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>
namespace f4m_1411ca340 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d78778[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_13();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_13()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d78778;
    return this;
}
}   // namespace f4m_1411ca340

// @f4 0x1411ca360
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::CombatBehaviorTreeV   combatbehaviortreenode.h:281
namespace f4m_1411ca370 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_1411ca370 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d793d8[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411ca370* ConstructCombatBehaviorTreeValueNodeT_1411ca370(CombatBehaviorTreeValueNodeT_1411ca370* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d793d8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411ca370

// @f4 0x1411ca3b0
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> > >::CombatBehaviorTreeValueNo   combatbehaviortreenode.h:281
namespace f4m_1411ca3c0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_1411ca3c0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d79318[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411ca3c0* ConstructCombatBehaviorTreeValueNodeT_1411ca3c0(CombatBehaviorTreeValueNodeT_1411ca3c0* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d79318;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411ca3c0

// @f4 0x1411ca410
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathin   combatpathbuilder.inl:203
namespace f4m_1411ca420 {
struct FlankSearch;
struct Navmesh;
struct SearchPath;
struct PathContext;

struct PathContextDispatch
{
    void* precedingMethods[8];
    bool (*prepare)(PathContext*, FlankSearch*);
};

struct PathContext
{
    const PathContextDispatch* dispatch;
};

struct PathContextPointer
{
    PathContext* context;
};

struct SearchState
{
    uint32_t status;
    FlankSearch* owner;
    SearchPath* path;
    void Begin(FlankSearch* search);
};

struct TunnelPolicy
{
    FlankSearch* owner;
    PathContext* context;
    uint32_t flags;
    bool allowUnreachable;
    float clearance;
    bool hasTunnel;
    void Begin(FlankSearch* search);

    TunnelPolicy() : owner(0), context(0), flags(0x10000), allowUnreachable(false),
        clearance(0.0f), hasTunnel(false) {}
};

struct FlankSearch
{
    const void* dispatch;
    uint8_t navmeshState[0x168];
    PathContext* context;
    uint8_t pathState[0x50];
    SearchState search;
    void* goal;
    TunnelPolicy policy;

    PathContext* Context() const { return context; }
    FlankSearch* CombatNavmeshSearchT_ctor(Navmesh* navmesh, const PathContextPointer& pathContext);
};

extern const char DAT_142d794d8;
void CombatNavmeshSearch_ctor(FlankSearch*, Navmesh*, const PathContextPointer&);
void CombatCoverSearch_SetRequest(SearchPath*, PathContext*);
void CombatPathingSearchPolicyStandard_Setup(TunnelPolicy*, FlankSearch*);
float CombatTunnelPathController_CalculateTunnelCost(PathContext*);

inline void SearchState::Begin(FlankSearch* search)
{
    owner = search;
    CombatCoverSearch_SetRequest(path, owner->context);
}

inline void TunnelPolicy::Begin(FlankSearch* search)
{
    CombatPathingSearchPolicyStandard_Setup(this, search);
    FlankSearch* attached = owner;
    PathContext* current = attached->context;
    float distance = CombatTunnelPathController_CalculateTunnelCost(current);
    hasTunnel = false;
    clearance = distance;
}
FlankSearch* FlankSearch::CombatNavmeshSearchT_ctor(Navmesh* navmesh, const PathContextPointer& pathContext)
{
    CombatNavmeshSearch_ctor(this, navmesh, pathContext);
    search.owner = 0;
    search.path = 0;
    TunnelPolicy& tunnel = policy;
    tunnel.TunnelPolicy::TunnelPolicy();

    PathContext* current = context;
    dispatch = &DAT_142d794d8;
    if (!current->dispatch->prepare(current, this))
        search.status = 2;

    search.Begin(this);
    tunnel.Begin(this);
    return this;
}
}   // namespace f4m_1411ca420

// @f4 0x1411ca4d0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_1411ca4e0 {
// CombatNavmeshSearchT_ctor_2: CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,
// CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT  // src: PDB 1.10.155

extern const unsigned char DAT_142d79478[]; // src: PDB 1.10.155 (vftable)

extern "C" void CombatNavmeshSearch_ctor(void* apThis, void* apBuilder, const void* arspRequest); // CombatNavmeshSearch ctor
extern "C" void CombatCoverSearch_SetRequest(void* apCoverSearch, void* apRequest); // CombatCoverSearch::SetRequest
extern "C" void CombatPathingSearchPolicyStandard_Setup(void* apPolicy, void* apSearch); // CombatPathingSearchPolicyStandard::Setup

typedef bool (*SetupSearchFn)(void* apRequest, void* apSearch);

struct RequestVtable
{
    char pad[0x40];
    SetupSearchFn SetupSearch;
};

struct CombatPathingRequest
{
    const RequestVtable* vtable; // +0
};

// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
struct CombatPathingSearchPolicyStandard
{
    void* pSearch;              // +0x00
    void* pRequest;             // +0x08
    bool bBackwardSearch;       // +0x10
    bool bLargeActor;           // +0x11
    bool bCanWalk;              // +0x12
    bool bCanSwim;              // +0x13
    bool bCanFloat;             // +0x14
};

// CombatNavmeshSearchT<FindFlankCover, Standard>  // src: PDB 1.10.155
struct CombatNavmeshSearchT
{
    const void* vftable;            // +0x000
    char pad0[0x168 - 0x08];
    void* pBuilder;                 // +0x168
    void* volatile spRequestPtr;    // +0x170
    char pad1[0x1c8 - 0x178];
    int eState;                     // +0x1c8
    void* volatile goalSearch;      // +0x1d0
    void* coverSearchObject;        // +0x1d8
    char pad2[0x1e8 - 0x1e0];
    CombatPathingSearchPolicyStandard standardPolicy; // +0x1e8
};

CombatNavmeshSearchT* CombatNavmeshSearchT_ctor_2(CombatNavmeshSearchT* this_, void* apBuilder, const void* arspRequest)
{
    CombatNavmeshSearch_ctor(this_, apBuilder, arspRequest);

    this_->goalSearch = nullptr;
    this_->coverSearchObject = nullptr;
    CombatPathingSearchPolicyStandard* policy = &this_->standardPolicy;
    policy->pSearch = nullptr;
    policy->pRequest = nullptr;
    policy->bBackwardSearch = false;
    policy->bLargeActor = false;
    policy->bCanWalk = true;
    policy->bCanSwim = false;
    policy->bCanFloat = false;

    CombatPathingRequest* pPtr = (CombatPathingRequest*)this_->spRequestPtr;
    this_->vftable = (const void*)DAT_142d79478;
    if (!pPtr->vtable->SetupSearch(pPtr, this_))
        this_->eState = 2;

    void* m_pObject = this_->coverSearchObject;
    CombatCoverSearch_SetRequest(m_pObject, (this_->goalSearch = this_, this_->spRequestPtr));
    CombatPathingSearchPolicyStandard_Setup(policy, this_);
    return this_;
}
}   // namespace f4m_1411ca4e0

// @f4 0x1411ca570
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>   combattunnelpath.inl:96
namespace f4m_1411ca580 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79538[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor()
{
    CombatNavmeshSearchT_ctor(this);
    vftable = DAT_142d79538;
    return this;
}
}   // namespace f4m_1411ca580

// @f4 0x1411ca5a0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,Combat   combatpathbuilder.h:175
namespace f4m_1411ca5b0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79438[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = DAT_142d79438;
    return this;
}
}   // namespace f4m_1411ca5b0

// @f4 0x1411ca6e0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedP   combatpath.h:256
namespace f4m_1411ca6f0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411ca6f0

// @f4 0x1411ca780
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedP   combatpath.h:252
namespace f4m_1411ca790 {
struct Object
{
	void** pVtable;
	char pad08[0xc8];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	char pade8[0x8];
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned int u100;
	unsigned char u104;
};
void CombatSharedPathT_ctor_3(Object* apThis);
extern void* DAT_142d78498[];

Object* CombatPathT_ctor_5(Object* apThis)
{
	CombatSharedPathT_ctor_3(apThis);
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u104 = 0;
	apThis->u100 = 0x10000;
	apThis->pVtable = DAT_142d78498;
	return apThis;
}
}   // namespace f4m_1411ca790

// @f4 0x1411ca7e0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<Co   combatpath.h:256
namespace f4m_1411ca7f0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411ca7f0

// @f4 0x1411ca880
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT<Co   combatpath.h:252
namespace f4m_1411ca890 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	char padb0[0x8];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned char ucc;
};
void CombatSharedPathT_ctor_4(Object* apThis);
extern void* DAT_142d78398[];

Object* CombatPathT_ctor_6(Object* apThis)
{
	CombatSharedPathT_ctor_4(apThis);
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->ucc = 0;
	apThis->uc8 = 0x10000;
	apThis->pVtable = DAT_142d78398;
	return apThis;
}
}   // namespace f4m_1411ca890

// @f4 0x1411ca8e0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequ   combatpath.h:256
namespace f4m_1411ca8f0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411ca8f0

// @f4 0x1411ca980
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequ   combatpath.h:252
namespace f4m_1411ca990 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	char pad90[0x8];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned int ua8;
	unsigned char uac;
};
void CombatCoveredPath_ctor_2(Object* apThis);
extern void* DAT_142d78298[];

Object* CombatPathT_ctor_7(Object* apThis)
{
	CombatCoveredPath_ctor_2(apThis);
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->uac = 0;
	apThis->ua8 = 0x10000;
	apThis->pVtable = DAT_142d78298;
	return apThis;
}
}   // namespace f4m_1411ca990

// @f4 0x1411ca9e0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatPath,CombatPathRequestGeneric<Com   combatpath.h:256
namespace f4m_1411ca9f0 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor(void* path, void* a, void* b) throw();
void CombatSharedPathT_ctor_2(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_ctor_2(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_ctor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411ca9f0

// @f4 0x1411caae0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandar   combatpathingrequestgeneric.h:59
namespace f4m_1411caaf0 {
extern "C" void CombatPathingRequest_ctor(void* self);
extern "C" uint8_t DAT_142d780f8[];

struct RefCounted_1411caaf0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct SourceA_1411caaf0 {
    void* ptr00;
    RefCounted_1411caaf0* ptr08;
    uint32_t val10;
    uint32_t unk14;
};

struct SourceB_1411caaf0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

struct Cls_1411caaf0 {
    uint8_t unk00[0x168];
    void* field_168;
    RefCounted_1411caaf0* field_170;
    uint32_t field_178;
    uint32_t unk17c;
    void* field_180;
    void* field_188;
    void* field_190;
};

extern "C" Cls_1411caaf0* CombatPathingRequestGeneric_ctor(Cls_1411caaf0* self, SourceA_1411caaf0* a, SourceB_1411caaf0* b)
{
    CombatPathingRequest_ctor(self);
    *reinterpret_cast<void**>(self) = DAT_142d780f8;
    self->field_168 = a->ptr00;
    self->field_170 = a->ptr08;
    RefCounted_1411caaf0* p = a->ptr08;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->field_170 = p;
    self->field_178 = a->val10;
    self->field_180 = b->ptr00;
    self->field_188 = b->ptr08;
    self->field_190 = b->ptr10;
    return self;
}
}   // namespace f4m_1411caaf0

// @f4 0x1411cab70
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandar   combatpathingrequestgeneric.h:58
namespace f4m_1411cab80 {
extern char DAT_142d780f8;      // ??_7?$CombatPathingRequestGeneric@...@@6B@
extern void CombatPathingRequest_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1411cab80 {
public:
    void* vtbl;                 // +0x00
    char pad1[0x160];           // Q4 debt
    uint64_t f168;              // +0x168 zeroed
    uint64_t f170;              // +0x170 zeroed
    char pad2[8];               // Q4 debt (+0x178 untouched)
    uint64_t f180;              // +0x180 zeroed
    uint64_t f188;              // +0x188 zeroed
    volatile uint32_t f190;              // +0x190 = 0x10000
    volatile uint8_t f194;               // +0x194 zeroed

    Cls1411cab80* CombatPathingRequestGeneric_ctor_2();
};

Cls1411cab80* Cls1411cab80::CombatPathingRequestGeneric_ctor_2()
{
    CombatPathingRequest_ctor(this);
    vtbl = &DAT_142d780f8;
    f168 = 0;
    f170 = 0;
    f180 = 0;
    f188 = 0;
    f194 = 0;
    f190 = 0x10000;
    return this;
}
}   // namespace f4m_1411cab80

// @f4 0x1411cabc0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,   combatblackboard.inl:580
namespace f4m_1411cabd0 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x28 is described by a layout.
struct LayoutData40 {
    char unk00[0x28];
    char block[1];  // 28
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1411cabd0

// @f4 0x1411cac40
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comba
namespace f4m_1411cac50 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1411cac50

// @f4 0x1411cac80
// CombatBehaviorAttackFromCover::CombatBehaviorAttackFromCover
namespace f4m_1411cac90 {
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

uint64_t CombatBehaviorAttackFromCover_ctor(uint64_t arg1)
{
    CombatBehaviorEventSink_ctor((arg1 + 1));
    CombatBehaviorEventSink_ctor_2(arg1 + 0x2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
    return arg1;
}
}   // namespace f4m_1411cac90

// @f4 0x1411cacd0
// CombatBehaviorBlindFireFromCover::CombatBehaviorBlindFireFromCover
namespace f4m_1411cace0 {
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

uint64_t CombatBehaviorBlindFireFromCover_ctor(uint64_t arg1)
{
    CombatBehaviorEventSink_ctor((arg1 + 1));
    CombatBehaviorEventSink_ctor_2(arg1 + 0x2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
    return arg1;
}
}   // namespace f4m_1411cace0

// @f4 0x1411cae40
// CombatBehaviorMoveInCover::CombatBehaviorMoveInCover   combatbehaviorusecover.cpp:189
namespace f4m_1411cae50 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorMoveInCover {
    const void* const* vtable;
};

// vtable of CombatBehaviorMoveInCover (src: RTTI)
extern const void* const DAT_142d77970[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "MoveInCover": constructor of CombatBehaviorMoveInCover
CombatBehaviorMoveInCover* ConstructCombatBehaviorMoveInCover(CombatBehaviorMoveInCover* tree)
{
    CombatBehaviorTree_ctor(tree, "MoveInCover");
    tree->vtable = DAT_142d77970;
    return tree;
}
}   // namespace f4m_1411cae50

// @f4 0x1411cae70
// CombatBehaviorTreeUseCover::CombatBehaviorTreeUseCover   combatbehaviorusecover.cpp:154
namespace f4m_1411cae80 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUseCover {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeUseCover (src: RTTI)
extern const void* const DAT_142d77838[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "UseCover": constructor of CombatBehaviorTreeUseCover
CombatBehaviorTreeUseCover* ConstructCombatBehaviorTreeUseCover(CombatBehaviorTreeUseCover* tree)
{
    CombatBehaviorTree_ctor(tree, "UseCover");
    tree->vtable = DAT_142d77838;
    return tree;
}
}   // namespace f4m_1411cae80

// @f4 0x1411caea0
// CombatBehaviorWaitBehindCover::CombatBehaviorWaitBehindCover   combatbehaviorusecover.h:242
namespace f4m_1411caeb0 {
void CombatBehaviorEventSink_ctor_3(void* field);

extern float AITimer_fTimer;

struct TimedValue_1411caeb0
{
    uint8_t  unk00[1];   
    void*    unk08;      
    void*    unk10;      
    float    unk18;      
    float    unk1c;      
};

TimedValue_1411caeb0* CombatBehaviorWaitBehindCover_ctor(TimedValue_1411caeb0* self, float value)
{
    CombatBehaviorEventSink_ctor_3((uint8_t*)self + 1);
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = AITimer_fTimer;
    self->unk1c = value;
    return self;
}
}   // namespace f4m_1411caeb0

// @f4 0x1411cb180
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::~BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:155
namespace f4m_1411cb190 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cb190 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1411cb190 {
    void BSTArray_dtor();

    SmallArrayAllocator_1411cb190 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cb190::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1411cb190

// @f4 0x1411cb240
// BSTSmallArray<CombatConnectedCoverLocation,16>::~BSTSmallArray<CombatConnectedCoverLocation,16>
namespace f4m_1411cb250 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cb250 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1411cb250 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1411cb250 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cb250::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1411cb250

// @f4 0x1411cb2a0
// CombatBehaviorContext<CombatBehaviorContextCover>::~CombatBehaviorContext<CombatBehaviorContextCover>
namespace f4m_1411cb2b0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorContext_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cb2b0

// @f4 0x1411cb360
// CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>::~CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:349
namespace f4m_1411cb370 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID_2;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID_2, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_1411cb370

// @f4 0x1411cb3c0
// CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::~CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>   combatbehaviorflowcontrol.inl:349
namespace f4m_1411cb3d0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_uiEventID_2;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_2(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_uiEventID_2, CombatPtr_ctor(&handle, state, object));
}
}   // namespace f4m_1411cb3d0

// @f4 0x1411cb420
// CombatBehaviorStaticBlackboard<CombatBehaviorContextCover,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextCover,CombatBehaviorContextBase>
namespace f4m_1411cb430 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cb430

// @f4 0x1411cb6f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::~CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathi
namespace f4m_1411cb700 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace f4m_1411cb700

// @f4 0x1411cb720
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>
namespace f4m_1411cb730 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor_2(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace f4m_1411cb730

// @f4 0x1411cb750
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>
namespace f4m_1411cb760 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchTunnel_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace f4m_1411cb760

// @f4 0x1411cb780
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,Comba
namespace f4m_1411cb790 {
struct Object1411cb790 {
    char pad00[0x80];
    char member[8];  // 80

    void CombatPathBuilderT_dtor();
};
// Destructor of the member at +0x80.
void CombatRayCastPath_dtor(void* member);
// Base class destructor.
void CombatPathBuilder_dtor(Object1411cb790* object);

// Destructor: destroy the member at +0x80, then the base.
void Object1411cb790::CombatPathBuilderT_dtor()
{
    CombatRayCastPath_dtor(member);
    CombatPathBuilder_dtor(this);
}
}   // namespace f4m_1411cb790

// @f4 0x1411cb7c0
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>
namespace f4m_1411cb7d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor releases the one at +0x10 first.
struct PointerPaircb7d0
{
	NiPointer<DeletedRefObject> m_first;   // 00
	void*                       unk08;     // 08
	NiPointer<NiRefObject>      m_second;  // 10

	void CombatPathRequestGeneric_dtor();
};

void PointerPaircb7d0::CombatPathRequestGeneric_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cb7d0

// @f4 0x1411cb810
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatShared   combatpath.h:257
namespace f4m_1411cb820 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78498, the vtable this teardown installs).
extern const void* DAT_142d78498;

// A combat path (shared covered path, flank-cover request): the shared-path base part (torn down by CombatSharedPathT_dtor)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathFlankCovercb820
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;         // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	uint64_t                    unkD8;      // D8
	NiPointer<NiRefObject>      m_goal;     // E0

	void CombatPathT_dtor();
	void CombatPath_Fail();
	void CombatSharedPathT_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathFlankCovercb820::CombatPathT_dtor()
{
	m_vtable = &DAT_142d78498;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_dtor();
}
}   // namespace f4m_1411cb820

// @f4 0x1411cb880
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatSharedPathT<C   combatpath.h:257
namespace f4m_1411cb890 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78398, the vtable this teardown installs).
extern const void* DAT_142d78398;

// A combat path (shared path, flank-cover request): the shared-path base part (torn down by CombatSharedPathT_dtor_2)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathFlankCoverSharedcb890
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	uint64_t                    unkA0;      // A0
	NiPointer<NiRefObject>      m_goal;     // A8

	void CombatPathT_dtor_2();
	void CombatPath_Fail();
	void CombatSharedPathT_dtor_2();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathFlankCoverSharedcb890::CombatPathT_dtor_2()
{
	m_vtable = &DAT_142d78398;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_dtor_2();
}
}   // namespace f4m_1411cb890

// @f4 0x1411cb8f0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatCoveredPath,CombatPathReq   combatpath.h:257
namespace f4m_1411cb900 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor releases the one at +0x10 first.
// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78298, the vtable this teardown installs).
extern const void* DAT_142d78298;

// A combat path (covered path, flank-cover request): the CombatCoveredPath base part up to +0x78, then two
// reference-counted pointers of the request.
struct CombatPathFlankCoverCoveredcb900
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;                              // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	uint64_t                    unk80;      // 80
	NiPointer<NiRefObject>      m_goal;     // 88

	void CombatPathT_dtor_3();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's destructor.
void CombatPathFlankCoverCoveredcb900::CombatPathT_dtor_3()
{
	m_vtable = &DAT_142d78298;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_1411cb900

// @f4 0x1411cb960
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::~CombatPathT<CombatPath,CombatPathRequestGeneric<Co   combatpath.h:257
namespace f4m_1411cb970 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78198, the vtable this teardown installs).
extern const void* DAT_142d78198;

// A combat path (plain path, flank-cover request): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathFlankCoverPlaincb970
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;                       // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	uint64_t                    unk48;      // 48
	NiPointer<NiRefObject>      m_goal;     // 50

	void CombatPathT_dtor_4();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathFlankCoverPlaincb970::CombatPathT_dtor_4()
{
	m_vtable = &DAT_142d78198;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace f4m_1411cb970

// @f4 0x1411cb9d0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStanda
namespace f4m_1411cb9e0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

void CombatPathingRequestGeneric_dtor(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace f4m_1411cb9e0

// @f4 0x1411cba00
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover   combatblackboard.inl:601
namespace f4m_1411cba10 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cba10

// @f4 0x1411cba60
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comb
namespace f4m_1411cba70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411cba70

// @f4 0x1411cbb90
// CombatBehaviorChangeCoverPosition::~CombatBehaviorChangeCoverPosition
namespace f4m_1411cbba0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorChangeCoverPosition_dtor releases both, the second first.
struct PointerPaircbba0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorChangeCoverPosition_dtor();
};

void PointerPaircbba0::CombatBehaviorChangeCoverPosition_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cbba0

// @f4 0x1411cbbe0
// CombatBehaviorContextCover::~CombatBehaviorContextCover
namespace f4m_1411cbbf0 {
struct RefObj_1411cbbf0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler_1411cbbf0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList_1411cbbf0
{
    FieldHandler_1411cbbf0** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList_1411cbbf0* BSTSingletonImplicit_QInstance();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Holder_1411cbbf0
{
    RefObj_1411cbbf0* first;
    RefObj_1411cbbf0* second;
};

void CombatBehaviorContextCover_dtor(Holder_1411cbbf0* self)
{
    RefObj_1411cbbf0* b = self->second;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    RefObj_1411cbbf0* a = self->first;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList_1411cbbf0* handlers = BSTSingletonImplicit_QInstance();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler_1411cbbf0* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace f4m_1411cbbf0

// @f4 0x1411cbca0
// CombatBehaviorCoverRush::~CombatBehaviorCoverRush
namespace f4m_1411cbcb0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorCoverRush_dtor releases both, the second first.
struct PointerPaircbcb0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorCoverRush_dtor();
};

void PointerPaircbcb0::CombatBehaviorCoverRush_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cbcb0

// @f4 0x1411cbcf0
// CombatBehaviorFindCover::~CombatBehaviorFindCover
namespace f4m_1411cbd00 {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();     // vtable slot 1
  volatile long m_uiRefCount;    // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorFindCover
{
  NiRefObject* spPath;                     // 0x00
  NiRefObject* spCoverSearch;              // 0x08
  NiRefObject* spCoverSearchResult;        // 0x10
  NiRefObject* spCoverLocation;            // 0x18
  NiRefObject* spSuppressiveFireBehavior;  // 0x20

  // CombatBehaviorFindCover::~CombatBehaviorFindCover  // src: PDB 1.10.155
  void CombatBehaviorFindCover_dtor();
};

void CombatBehaviorFindCover::CombatBehaviorFindCover_dtor()
{
  NiRefObject* object;
  long remaining;

  object = spSuppressiveFireBehavior;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverLocation;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearchResult;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearch;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spPath;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }
}
}   // namespace f4m_1411cbd00

// @f4 0x1411cbd90
// CombatBehaviorWaitBehindCover::~CombatBehaviorWaitBehindCover
namespace f4m_1411cbda0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_uiEventID_2;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +8, then posts event CombatEventT_uiEventID_2 with a handle to itself to the thread's
// queue and returns what the queue returns.
struct ReleasingEventSourcecbda0 : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* CombatBehaviorWaitBehindCover_dtor();
};

void* ReleasingEventSourcecbda0::CombatBehaviorWaitBehindCover_dtor()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	ReleasingEventSourcecbda0* source = static_cast<ReleasingEventSourcecbda0*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_uiEventID_2, *handle.CombatPtr_ctor(heap, source));
}
}   // namespace f4m_1411cbda0

// @f4 0x1411cbe30
// CombatChangePositionPathController::~CombatChangePositionPathController
namespace f4m_1411cbe40 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void CombatChangePositionPathController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_1411cbe40

// @f4 0x1411cbe60
// CombatFindCoverPathSpeedController::~CombatFindCoverPathSpeedController
namespace f4m_1411cbe70 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void CombatFindCoverPathSpeedController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_1411cbe70

// @f4 0x1411cbeb0
// CombatPathingGoalPolicyFindFlankCover::operator=
namespace f4m_1411cbec0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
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

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A word, a reference-counted pointer and a dword; CombatPathingGoalPolicyFindFlankCover_op_assign copies another one into it (the copy assignment).
struct PointerRecordcbec0
{
	void*                  m_key;      // 00
	NiPointer<NiRefObject> m_object;   // 08
	unsigned int           m_value;    // 10

	PointerRecordcbec0& CombatPathingGoalPolicyFindFlankCover_op_assign(const PointerRecordcbec0& a_other);
};

PointerRecordcbec0& PointerRecordcbec0::CombatPathingGoalPolicyFindFlankCover_op_assign(const PointerRecordcbec0& a_other)
{
	m_key = a_other.m_key;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_1411cbec0

// @f4 0x1411cbfa0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >
namespace f4m_1411cbfb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cbfb0

// @f4 0x1411cbff0
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scal
namespace f4m_1411cc000 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc000

// @f4 0x1411cc040
// AutoRegisterCombatObject<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scalar deleting
namespace f4m_1411cc050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc050

// @f4 0x1411cc090
// AutoRegisterCombatObject<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone> >::`scalar deleting destruc
namespace f4m_1411cc0a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc0a0

// @f4 0x1411cc0e0
// AutoRegisterCombatObject<CombatChangePositionPathController>::`scalar deleting destructor'
namespace f4m_1411cc0f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc0f0

// @f4 0x1411cc130
// AutoRegisterCombatObject<CombatFindCoverPathSpeedController>::`scalar deleting destructor'
namespace f4m_1411cc140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc140

// @f4 0x1411cc180
// AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1411cc190 {
extern "C" {
    extern void* DAT_142c69d00[];
    extern void* DAT_142c69d18[];
    extern void* DAT_142d096b8[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct _1411cc190_Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor_1411cc190(uint32_t flags);
};

void* _1411cc190_Creators::ScalarDtor_1411cc190(uint32_t flags) {
    v5 = DAT_142d096b8;
    v4 = DAT_142d096b8;
    v3 = DAT_142d096b8;
    v2 = DAT_142d096b8;
    v1 = DAT_142c69d00;
    v0 = DAT_142c69d18;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411cc190

// @f4 0x1411cc200
// AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1411cc210 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_destructor(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &DAT_142d096b8;
    object->baseVtable2 = &DAT_142d096b8;
    object->baseVtable1 = &DAT_142d096b8;
    object->baseVtable0 = &DAT_142d096b8;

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
}   // namespace f4m_1411cc210

// @f4 0x1411cc260
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCre
namespace f4m_1411cc270 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411cc270

// @f4 0x1411cc2b0
// AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFact
namespace f4m_1411cc2c0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411cc2c0

// @f4 0x1411cc300
// AutoRegisterCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<u
namespace f4m_1411cc310 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411cc310

// @f4 0x1411cc350
// AutoRegisterCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,BSTCreateFactoryManager<unsigned
namespace f4m_1411cc360 {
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
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc360

// @f4 0x1411cc3a0
// AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting d
namespace f4m_1411cc3b0 {
class BSPathingRequest;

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
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411cc3b0

// @f4 0x1411cc3f0
// AutoRegisterCreator<CombatChangePositionPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411cc400 {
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
//   AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatChangePositionPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc400

// @f4 0x1411cc440
// AutoRegisterCreator<CombatFindCoverPathSpeedController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411cc450 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class CombatObjectBase;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Registered creator of the cover-path speed controller (AutoRegisterCreator, RTTI).
class CoverPathSpeedControllerCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBase* Create();

    CoverPathSpeedControllerCreator* AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
CoverPathSpeedControllerCreator* CoverPathSpeedControllerCreator::AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1411cc450

// @f4 0x1411cc490
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDesti
namespace f4m_1411cc4a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc4a0

// @f4 0x1411cc4e0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationN
namespace f4m_1411cc4f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc4f0

// @f4 0x1411cc530
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatO
namespace f4m_1411cc540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc540

// @f4 0x1411cc580
// AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBa
namespace f4m_1411cc590 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc590

// @f4 0x1411cc5d0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPath
namespace f4m_1411cc5e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_destructor_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc5e0

// @f4 0x1411cc620
// AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411cc630 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc630

// @f4 0x1411cc670
// AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411cc680 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_7(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc680

// @f4 0x1411cc6c0
// AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_1411cc6d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc6d0

// @f4 0x1411cc710
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1411cc720 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cc720

// @f4 0x1411cc760
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatOb
namespace f4m_1411cc770 {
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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc770

// @f4 0x1411cc7b0
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBas
namespace f4m_1411cc7c0 {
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
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc7c0

// @f4 0x1411cc800
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::`scalar
namespace f4m_1411cc810 {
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
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc810

// @f4 0x1411cc850
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::`scalar deletin
namespace f4m_1411cc860 {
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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc860

// @f4 0x1411cc8a0
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1411cc8b0 {
class BSPathingRequest;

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
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411cc8b0

// @f4 0x1411cc8f0
// BSTDerivedCreator<CombatChangePositionPathController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1411cc900 {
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
//   BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatChangePositionPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc900

// @f4 0x1411cc940
// BSTDerivedCreator<CombatFindCoverPathSpeedController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1411cc950 {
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
//   BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatFindCoverPathSpeedController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1411cc950

// @f4 0x1411cc990
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>,
namespace f4m_1411cc9a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

struct OpLessThan;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@MUOpLessThan@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411cc9a0

// @f4 0x1411cc9f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::`scalar deleting destructor
namespace f4m_1411cca00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411cca00

// @f4 0x1411cca50
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op
namespace f4m_1411cca60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411cca60

// @f4 0x1411ccab0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::`scalar deleting destructor'
namespace f4m_1411ccac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccac0

// @f4 0x1411ccb10
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::`scalar deleting destructor
namespace f4m_1411ccb20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ccb20

// @f4 0x1411ccb70
// CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::`scalar d
namespace f4m_1411ccb80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFindCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ccb80

// @f4 0x1411ccbd0
// CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::`sc
namespace f4m_1411ccbe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorWaitBehindCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorWaitBehindCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ccbe0

// @f4 0x1411cccf0
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>::`scalar deleting destructor'
namespace f4m_1411ccd00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccd00

// @f4 0x1411ccd50
// CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::`scalar deleting destructor'
namespace f4m_1411ccd60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccd60

// @f4 0x1411ccdb0
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::`scalar deleting destructor'
namespace f4m_1411ccdc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccdc0

// @f4 0x1411cce10
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::`scalar deleting destructor'
namespace f4m_1411cce20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cce20

// @f4 0x1411cce70
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::`scalar deleting destructor'
namespace f4m_1411cce80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cce80

// @f4 0x1411cced0
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::`scalar deleting destructor'
namespace f4m_1411ccee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccee0

// @f4 0x1411ccf30
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::`scalar deleting destructor'
namespace f4m_1411ccf40 {
struct MemoryManager;
class CombatBehaviorTreeNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_8(CombatBehaviorTreeNode* node, uint32_t destructionFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1411ccf40

// @f4 0x1411ccf90
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::`scalar deleting destructor'
namespace f4m_1411ccfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ccfa0

// @f4 0x1411ccff0
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::`scalar deleting destructor'
namespace f4m_1411cd000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_10(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd000

// @f4 0x1411cd050
// CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::`scalar deleting destructor'
namespace f4m_1411cd060 {
class CombatBehaviorFindCoverNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(CombatBehaviorFindCoverNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorFindCoverNode* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_11(CombatBehaviorFindCoverNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_1411cd060

// @f4 0x1411cd170
// CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::`scalar deleting destructor'
namespace f4m_1411cd180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_destructor_14(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd180

// @f4 0x1411cd290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::`scalar deleting destructor'
namespace f4m_1411cd2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd2a0

// @f4 0x1411cd2f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::`scalar deleting destructor'
namespace f4m_1411cd300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd300

// @f4 0x1411cd350
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::`scalar deleting destructor'
namespace f4m_1411cd360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd360

// @f4 0x1411cd3b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::`scalar deleting destructor'
namespace f4m_1411cd3c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd3c0

// @f4 0x1411cd410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::`scalar deleting destructor'
namespace f4m_1411cd420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd420

// @f4 0x1411cd470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::`scalar deleting destructor'
namespace f4m_1411cd480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_8(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd480

// @f4 0x1411cd4d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::`scalar deleting destructor'
namespace f4m_1411cd4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd4e0

// @f4 0x1411cd530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::`scalar deleting destructor'
namespace f4m_1411cd540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_10(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd540

// @f4 0x1411cd590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::`scalar deleting destructor'
namespace f4m_1411cd5a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class CombatBehaviorCoverRushNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorCoverRushNode* object);

// Behavior tree node object for CombatBehaviorCoverRush.
class CombatBehaviorCoverRushNode
{
public:
    CombatBehaviorCoverRushNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_11(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
CombatBehaviorCoverRushNode* CombatBehaviorCoverRushNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_11(uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1411cd5a0

// @f4 0x1411cd5f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::`scalar deleting destructor'
namespace f4m_1411cd600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_12(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd600

// @f4 0x1411cd710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::`scalar deleting destructor'
namespace f4m_1411cd720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor_15(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cd720

// @f4 0x1411cd770
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::`scalar deleting de
namespace f4m_1411cd780 {
struct MemoryManager;
struct ProcedureState;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(ProcedureState* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ProcedureState* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(ProcedureState* state, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(state);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, state, false);
    }
    return state;
}
}   // namespace f4m_1411cd780

// @f4 0x1411cd7d0
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> > >::`scalar deleting destruct
namespace f4m_1411cd7e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411cd7e0

// @f4 0x1411cd830
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_1411cd840 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd840

// @f4 0x1411cd8b0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411cd8c0 {
// Reference-counted object: the standard interface header { vfptr, refCount }.
struct RefObject {
    void** vfptr;   // 0x00
    int refCount;   // 0x08
};

// Owner of the reference-counted object at 0x1d8.
struct RefHolder {
    char pad0[0x1d8];
    RefObject* object;   // 0x1d8
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

typedef volatile long VolatileLong;

void CombatNavmeshSearch_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int alignment);

// Releases the held object and the holder's own resources.
// src: reasoned name
void* RefHolder_DeleteThis(RefHolder* self, unsigned int flags)
{
    RefObject* object = self->object;
    if (object != 0 && _InterlockedDecrement((VolatileLong*)&object->refCount) == 0)
        ((void(__fastcall*)(RefObject*))object->vfptr[1])(object);
    CombatNavmeshSearch_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1411cd8c0

// @f4 0x1411cd930
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411cd940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd940

// @f4 0x1411cd9b0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411cd9c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cd9c0

// @f4 0x1411cda20
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destruct
namespace f4m_1411cda30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathT_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathT_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cda30

// @f4 0x1411cda80
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1411cda90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathT_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatPathT_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_1411cda90

// @f4 0x1411cdae0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1411cdaf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathT_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    CombatPathT_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_1411cdaf0

// @f4 0x1411cdb40
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'
namespace f4m_1411cdb50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathT_dtor_4(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    CombatPathT_dtor_4(apArg1, apArg2);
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
}   // namespace f4m_1411cdb50

// @f4 0x1411cdba0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411cdbb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411cdbb0

// @f4 0x1411cdc20
// CombatBehaviorAttackFromCover::`scalar deleting destructor'
namespace f4m_1411cdc30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorAttackFromCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAttackFromCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorAttackFromCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cdc30

// @f4 0x1411cdc80
// CombatBehaviorBlindFireFromCover::`scalar deleting destructor'
namespace f4m_1411cdc90 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct PooledEntry
{
    void* vtable;
};

void CombatBehaviorAttackFromCover_dtor(PooledEntry* entry);

// Runs the entry's destructor and releases its memory when the delete flag is set.
PooledEntry* CombatBehaviorBlindFireFromCover_scalar_deleting_destructor(PooledEntry* entry, unsigned int flags)
{
    CombatBehaviorAttackFromCover_dtor(entry);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_1411cdc90

// @f4 0x1411cdce0
// CombatBehaviorChangeCoverPosition::`scalar deleting destructor'
namespace f4m_1411cdcf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorChangeCoverPosition_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_1411cdcf0

// @f4 0x1411cdd70
// CombatBehaviorContextCover::`scalar deleting destructor'
namespace f4m_1411cdd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cdd80

// @f4 0x1411cddd0
// CombatBehaviorCoverAdvance::`scalar deleting destructor'
namespace f4m_1411cdde0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverAdvance_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cdde0

// @f4 0x1411cde30
// CombatBehaviorCoverFlank::`scalar deleting destructor'
namespace f4m_1411cde40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverFlank_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cde40

// @f4 0x1411cde90
// CombatBehaviorCoverPairedRush::`scalar deleting destructor'
namespace f4m_1411cdea0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* CombatBehaviorCoverPairedRush_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411cdea0

// @f4 0x1411cdf00
// CombatBehaviorCoverRush::`scalar deleting destructor'
namespace f4m_1411cdf10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverRush_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_1411cdf10

// @f4 0x1411cdf90
// CombatBehaviorFindCover::`scalar deleting destructor'
namespace f4m_1411cdfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFindCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411cdfa0

// @f4 0x1411cdff0
// CombatBehaviorWaitBehindCover::`scalar deleting destructor'
namespace f4m_1411ce000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorWaitBehindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorWaitBehindCover_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorWaitBehindCover_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411ce000

// @f4 0x1411ce050
// CombatChangePositionPathController::`scalar deleting destructor'
namespace f4m_1411ce060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class CombatChangePositionPathControllerMemberRef {
public:
    virtual ~CombatChangePositionPathControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatChangePositionPathController@@); the reference it holds at +0x10
struct CombatChangePositionPathControllerDtorView {
    void* vtable;
    void* unk08;
    CombatChangePositionPathControllerMemberRef* member;  // 10
};

// src: RTTI (slot 0 of CombatChangePositionPathController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatChangePositionPathControllerDtorView* object, unsigned int flags)
{
    CombatChangePositionPathControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ce060

// @f4 0x1411ce0c0
// CombatFindCoverPathSpeedController::`scalar deleting destructor'
namespace f4m_1411ce0d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class CombatFindCoverPathSpeedControllerMemberRef {
public:
    virtual ~CombatFindCoverPathSpeedControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatFindCoverPathSpeedController@@); the reference it holds at +0x10
struct CombatFindCoverPathSpeedControllerDtorView {
    void* vtable;
    void* unk08;
    CombatFindCoverPathSpeedControllerMemberRef* member;  // 10
};

// src: RTTI (slot 0 of CombatFindCoverPathSpeedController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFindCoverPathSpeedControllerDtorView* object, unsigned int flags)
{
    CombatFindCoverPathSpeedControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ce0d0

// @f4 0x1411ce130
// CombatBehaviorContext<CombatBehaviorContextCover>::Abort   combatbehaviorcontext.inl:23
namespace f4m_1411ce140 {
extern "C" void CombatBehaviorContext_Fail(void* self);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The thread's state object.
// src: reasoned name
struct ThreadState {
    char pad0[0x148];
    uint32_t mode;    // +0x148
    char pad14c[4];
    uint32_t flags;   // +0x150
    char pad154[0xc];
    ThreadState* sub;  // +0x160
};

// Clears the pending mode when the state allows it.
// src: reasoned name
void ClearPendingMode(void* self)
{
    ThreadState* state = static_cast<ThreadState*>(CombatBehaviorController_pCurrentThread);
    if (state->mode == 2) {
        uint32_t flags = state->flags;
        bool pending = ((flags >> 3) & 1) != 0;
        if (pending && (state->sub == NULL || state->sub->mode != 2)) {
            uint32_t cleared = flags & ~8u;
            state->mode = 0;
            state->flags = cleared;
        }
    }
    CombatBehaviorContext_Fail(self);
}
}   // namespace f4m_1411ce140

// @f4 0x1411ce1a0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1411ce1b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411ce1b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411ce1b0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411ce1b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411ce1b0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411ce1b0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411ce1b0

// @f4 0x1411ce210
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce220 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce220

// @f4 0x1411ce240
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce250

// @f4 0x1411ce270
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce280

// @f4 0x1411ce2a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce2b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce2b0

// @f4 0x1411ce2d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce2e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce2e0

// @f4 0x1411ce300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce310

// @f4 0x1411ce330
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce340

// @f4 0x1411ce360
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce370 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce370

// @f4 0x1411ce390
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce3a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce3a0

// @f4 0x1411ce3c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce3d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce3d0

// @f4 0x1411ce450
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411ce460 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411ce460

// @f4 0x1411ce480
// BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::Acquire   bstsmartpointer.h:416
namespace f4m_1411ce490 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411ce490

// @f4 0x1411cec20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411cec30 {
// src: PC_PDB_2019 0x1411cec30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (members)
template <class T>
class CombatPathingSearchPolicyTunnel : public T
{
public:
    float fTunnelCost;  // 18
    bool bTunneled;     // 1C
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411cec30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1411cec30

// @f4 0x1411ced20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::AddStartNode   combatpathbuilder.inl:219
namespace f4m_1411ced30 {
// src: PC_PDB_2019 0x1411ced30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411ced30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1411ced30

// @f4 0x1411cee20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1411cee30 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411cee30

// @f4 0x1411cee80
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1411cee90 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_2(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411cee90

// @f4 0x1411cf160
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1411cf170 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath(char* rcx)
{
    return CombatPathRequest_Build(rcx + 208, rcx);
}
}   // namespace f4m_1411cf170

// @f4 0x1411cf170
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1411cf180 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_2(char* rcx)
{
    return CombatPathRequest_Build(rcx + 152, rcx);
}
}   // namespace f4m_1411cf180

// @f4 0x1411cf180
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1411cf190 {
// src: reasoned name

void* CombatPathRequest_Build(void*, void*);

void* CombatPathT_BuildPath_3(char* rcx)
{
    return CombatPathRequest_Build(rcx + 120, rcx);
}
}   // namespace f4m_1411cf190

// @f4 0x1411cf190
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::BuildPath   combatpath.h:273
namespace f4m_1411cf1a0 {
void CombatPathRequest_Build(void *adjusted, void *original);

void CombatPathT_BuildPath_4(void *object) {
  CombatPathRequest_Build(static_cast<char *>(object) + 0x40, object);
}
}   // namespace f4m_1411cf1a0

// @f4 0x1411cf1a0
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_1411cf1b0 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cf1b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray_1411cf1b0 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_1411cf1b0 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cf1b0::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1411cf1b0

// @f4 0x1411cf1e0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::CloneRequest   combatpath.h:295
namespace f4m_1411cf1f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1411cf1f0(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
class CombatPathingGoalPolicyFindFlankCover
{
public:
    CombatPathingGoalPolicyFindFlankCover() : a(0), b(0), c(0), d(0) {}

    void* a;                        // 0x168
    void* b;                        // 0x170
    char pad178[8];
    void* c;                        // 0x180
    void* d;                        // 0x188
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : flags(0x10000), flag(0) {}

    uint32_t flags;                 // 0x190
    uint8_t flag;                   // 0x194
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) { return Allocate_1411cf1f0(size); }

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x190
};

template <class T>
class SmartPointer_1411cf1f0
{
public:
    SmartPointer_1411cf1f0& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> FlankRequest;

// src: PC_PDB_2019 0x1411cf1f0
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_1411cf1f0<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template FlankRequest* CombatPathRequest<FlankRequest>::CloneRequest();
}   // namespace f4m_1411cf1f0

// @f4 0x1411cf2e0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1411cf2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->md0);
}
}   // namespace f4m_1411cf2f0

// @f4 0x1411cf2f0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1411cf300 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_2(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m98);
}
}   // namespace f4m_1411cf300

// @f4 0x1411cf300
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1411cf310 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_3(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m78);
}
}   // namespace f4m_1411cf310

// @f4 0x1411cf310
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CloneRequest   combatpath.h:277
namespace f4m_1411cf320 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest(void*);

void CombatPathT_CloneRequest_4(Object* apArg1)
{
    CombatPathRequest_CloneRequest(&apArg1->m40);
}
}   // namespace f4m_1411cf320

// @f4 0x1411cf320
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CopyTo   combatpathingrequestgeneric.inl:14
namespace f4m_1411cf330 {
extern "C" void CombatPathingRequest_CopyTo(void* self, void* other);

struct Cls_1411cf330 {
    uint8_t unk00[0x168];
    void* unk168;
    void* unk170;
    uint32_t unk178;
    uint8_t unk17c[4];
    void* unk180;
    void* unk188;
    void* unk190;
};

struct RefCounted_1411cf330 {
    volatile long refCount;
};

extern "C" void CombatPathingRequestGeneric_CopyTo(Cls_1411cf330* self, Cls_1411cf330* other)
{
    CombatPathingRequest_CopyTo(self, other);
    void* rax = self->unk168;
    other->unk168 = rax;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* rcx = other->unk170;
    rax = self->unk170;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1411cf330*>(reinterpret_cast<uint8_t*>(rax) + 8)->refCount);
        }
        other->unk170 = rax;
        if (rcx != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_1411cf330*>(reinterpret_cast<uint8_t*>(rcx) + 8)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    other->unk178 = self->unk178;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}
}   // namespace f4m_1411cf330

// @f4 0x1411cf460
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBas   bstcreatefactory.h:110
namespace f4m_1411cf470 {
// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>,
// CombatObjectBase>, virtual slot 1: creates the flank-cover path object (shared-path base, request fields cleared,
// flags 0/1).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

class CombatObjectBase;
class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_ctor_4(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_ctor_4(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0x98 - 0x08];
};

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), unk20(0), unk28(0), flagA(0), flagB(1), done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    struct Cover { Cover() : p(0) {} void* p; } cover;   // +10
    char unk18[0x20 - 0x18];
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual ~CombatPathT();
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,
                                             CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,
                                                                      CombatPathingSearchPolicyStandard>,
                                             CombatPathDestinationNone>,
                                 CombatObjectBase>;
}   // namespace f4m_1411cf470

// @f4 0x1411cf500
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1411cf510 {
// Creates a CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<FindFlankCover,
// Standard>, DestinationNone> through its BSTDerivedCreator virtual slot 1.
// src: RTTI (BSTDerivedCreator for CoveredPath/FindFlankCover), virtual slot 1 (Create)

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern void* DAT_142d78298;   // src: RTTI (CombatPathT FindFlankCover vtable)

extern "C" void MemoryManager_UpdateInitState(void* allocator, void* state);
extern "C" void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void CombatCoveredPath_ctor_2(void* object);

struct CombatPathFlankCover {
    void* vtable;              // 0x00
    uint8_t reserved[0x70];    // 0x08
    uint64_t pathNodes;        // 0x78
    uint64_t pathPoints;       // 0x80
    uint64_t coveredData;      // 0x88
    uint64_t unused;           // 0x90
    uint64_t goalData;         // 0x98
    uint64_t searchData;       // 0xa0
    volatile uint32_t pathFlags;        // 0xa8
    uint8_t state;             // 0xac
};

void* CreateFindFlankCoverPath()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* allocated = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, 0);
    if (allocated) {
        CombatCoveredPath_ctor_2(allocated);
        CombatPathFlankCover* path = (CombatPathFlankCover*)allocated;
        path->pathNodes = 0;
        path->pathPoints = 0;
        path->coveredData = 0;
        path->goalData = 0;
        path->searchData = 0;
        path->state = 0;
        path->pathFlags = 0x10000;
        path->vtable = &DAT_142d78298;
        return path;
    }
    return nullptr;
}
}   // namespace f4m_1411cf510

// @f4 0x1411cf5a0
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1411cf5b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatPathingGoalPolicyFindFlankCover {
public:
    CombatPathingGoalPolicyFindFlankCover() : pRequest(0), pCover(0) {}
    CombatPathingRequest* pRequest;
    void* pCover;
    unsigned char flankState[8];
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
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> FlankCoverPath;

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
// src: PC_PDB_2019 0x1411cf5b0
CombatObjectBase* BSTDerivedCreator<FlankCoverPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(FlankCoverPath), 0, false);
    return new (storage) FlankCoverPath;
}
}   // namespace f4m_1411cf5b0

// @f4 0x1411cf6e0
// BSTDerivedCreator<CombatChangePositionPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1411cf6f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController : public CombatObject {
    NiPointer<NiRefObject> path;
};

class CombatChangePositionPathController : public CombatPathController {
    unsigned flags;
public:
    CombatChangePositionPathController() : flags(0) {}
    virtual ~CombatChangePositionPathController();
};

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

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411cf6f0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>::Create() const;
}   // namespace f4m_1411cf6f0

// @f4 0x1411cf750
// BSTDerivedCreator<CombatFindCoverPathSpeedController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1411cf760 {
// vftables (src: RTTI): NiRefObject and CombatFindCoverPathSpeedController.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d77ae8[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatFindCoverPathSpeedController.
struct MagicCasterScript1411cf760 {
    MagicCasterScript1411cf760()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        target = NULL;
        vftable = DAT_142d77ae8;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* target;                // 10
};

struct Creator1411cf760 {
    MagicCasterScript1411cf760* BSTDerivedCreator_Create();
};

// src: RTTI - BSTDerivedCreator<CombatFindCoverPathSpeedController, ...>, virtual function slot 1: a new controller.
MagicCasterScript1411cf760* Creator1411cf760::BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(MagicCasterScript1411cf760), 0, false);
    return memory ? new (memory) MagicCasterScript1411cf760 : NULL;
}
}   // namespace f4m_1411cf760

// @f4 0x1411cf7c0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CreateBuilder   combatpathingrequestgeneric.h:63
namespace f4m_1411cf7d0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411cf7d0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411cf7d0

// @f4 0x1411cf7e0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_1411cf7f0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>
extern char DAT_142d79538;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411cf7f0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411cf7f0
{
    void* vtbl;
    Owner_FUN_1411cf7f0* owner;
};

struct Search_FUN_1411cf7f0
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor(void* memory, PathBuilder_FUN_1411cf7f0* builder, Owner_FUN_1411cf7f0** owner);
Search_FUN_1411cf7f0* CombatNavmeshSearchT_ctor_2(void* memory, PathBuilder_FUN_1411cf7f0* builder, Owner_FUN_1411cf7f0** owner);

Search_FUN_1411cf7f0* CombatPathBuilderT_CreateNavmeshSearch(PathBuilder_FUN_1411cf7f0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x200, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411cf7f0* search = (Search_FUN_1411cf7f0*)MemoryManager_Allocate(&DAT_1438cc980, 0x208, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor(search, self, &self->owner);
                search->vtbl = &DAT_142d79538;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411cf7f0

// @f4 0x1411d0000
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::CreateRequest   combatpath.h:478
namespace f4m_1411d0010 {
struct MemoryManager;
struct RequestSource;
struct RequestDestination;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct PathRequest
{
    virtual ~PathRequest();
    long references;
};

PathRequest* CombatPathingRequestGeneric_ctor(void* storage, const RequestSource* source, const RequestDestination* destination);

struct RequestBuilder
{
    PathRequest* current;
    uint8_t sourceState[0x18];
    uint64_t destinationState;

    PathRequest* CombatPathRequestGeneric_CreateRequest();
};

PathRequest* RequestBuilder::CombatPathRequestGeneric_CreateRequest()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, 0x198, 0, false);
    PathRequest* request = storage
        ? CombatPathingRequestGeneric_ctor(storage, reinterpret_cast<const RequestSource*>(sourceState),
                        reinterpret_cast<const RequestDestination*>(&destinationState))
        : nullptr;

    PathRequest* previous = current;
    if (request != previous)
    {
        if (request)
            _InterlockedIncrement(&request->references);
        current = request;
        if (previous && !_InterlockedDecrement(&previous->references))
            delete previous;
    }
    return current;
}
}   // namespace f4m_1411d0010

// @f4 0x1411d0090
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1411d00a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->md0);
}
}   // namespace f4m_1411d00a0

// @f4 0x1411d00a0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1411d00b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_2(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m98);
}
}   // namespace f4m_1411d00b0

// @f4 0x1411d00b0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1411d00c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_3(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m78);
}
}   // namespace f4m_1411d00c0

// @f4 0x1411d00c0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CreateRequest   combatpath.h:276
namespace f4m_1411d00d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest(void*);

void CombatPathT_CreateRequest_4(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest(&apArg1->m40);
}
}   // namespace f4m_1411d00d0

// @f4 0x1411d00d0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_1411d00e0 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_1411d00e0

// @f4 0x1411d00e0
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatOb   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d00f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d00f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0100
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBas   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0110 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0110
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0120
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0130 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0130
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0140
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0150 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0150
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0160
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Destroy   bstcreatefactory.h:111
namespace f4m_1411d0170 {
// An object owned through a pointer and destroyed through its virtual destructor.
class OwnedObject
{
public:
    virtual ~OwnedObject();
};

// src: reasoned name (deletes the object it is given through its virtual destructor)
void DeleteOwnedObject(void* owner, OwnedObject* object)
{
    delete object;
}
}   // namespace f4m_1411d0170

// @f4 0x1411d0180
// BSTDerivedCreator<CombatChangePositionPathController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d0190 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d0190
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01a0
// BSTDerivedCreator<CombatFindCoverPathSpeedController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411d01b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_6(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411d01b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01c0
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_1411d01d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1411d01d0

// @f4 0x1411d0380
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1411d0390 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1411d0390

// @f4 0x1411d0420
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op   combatbehaviortreenode.inl:214
namespace f4m_1411d0430 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_2(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 == '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1411d0430

// @f4 0x1411d04c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Enter   combatbehaviortreenode.inl:260
namespace f4m_1411d04d0 {
struct Info_1411d04d0 {
    uint8_t unk00[0x18];        
    uint32_t size;              
};

struct Buffer_1411d04d0 {
    uint8_t* data;              
    uint8_t unk08[4];           
    uint32_t size;              
};

struct Element_1411d04d0 {
    float unk00;                
    float unk04;                
    float unk08;                
    float unk0c;                
    float unk10;                
    float unk14;                
    float unk18;                
    float unk1c;                
    uint16_t unk20;             
    uint8_t unk22;              
};

struct Location_1411d04d0 {
    Buffer_1411d04d0* buffer;   
    uint32_t offset;            
};

Info_1411d04d0* BSTSingletonImplicit_QInstance(void* context, Buffer_1411d04d0* buffer);
void CombatBehaviorStack_CheckBuffer(Buffer_1411d04d0* buffer, uint32_t size);
void CombatStaticBlackboard_ctor(Element_1411d04d0* element);
void CombatBehaviorTreeCreateContextNode_EnterContext(void* context, Buffer_1411d04d0* buffer, Location_1411d04d0 location);

void CombatBehaviorTreeCreateContextNode_Enter(void* context, Buffer_1411d04d0* buffer)
{
    Info_1411d04d0* info = BSTSingletonImplicit_QInstance(context, buffer);
    uint32_t alignedSize = (info->size + 3) & ~3u;
    uint32_t increment = (alignedSize + 0x28) & ~3u;
    uint32_t newSize = buffer->size + increment;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t oldSize = buffer->size;
    buffer->size = newSize;

    Location_1411d04d0 location;
    location.buffer = buffer;
    location.offset = oldSize;

    Element_1411d04d0* element = reinterpret_cast<Element_1411d04d0*>(buffer->data + oldSize);
    if (element != 0)
    {
        CombatStaticBlackboard_ctor(element);
        element->unk10 = -3.4028234663852886e+38f;
        element->unk14 = -3.4028234663852886e+38f;
        (&element->unk00)[0] = 0.0f;
        element->unk04 = 0.0f;
        element->unk18 = -3.4028234663852886e+38f;
        element->unk08 = 0.0f;
        element->unk0c = 0.0f;
        element->unk1c = -3.4028234663852886e+38f;
        element->unk20 = 0;
        element->unk22 = 0;
    }

    CombatBehaviorTreeCreateContextNode_EnterContext(context, buffer, location);
}
}   // namespace f4m_1411d04d0

// @f4 0x1411d05f0
// CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(SettingT<GameSettingCollection> *),SettingT<GameSettingCollection> *> > >::Ent   combatbehaviortreenode.inl:107
namespace f4m_1411d0600 {
// CombatBehaviorTreeNodeObject1_Enter -- CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,
// CombatBehaviorExpression<CombatBehaviorFunc1<float(SettingT<GameSettingCollection>*)>>>,
// virtual function slot 2.  src: RTTI (owner in the symbol registry).
//
// Grows a per-frame node buffer by one 0x20-byte entry and fills the new entry:
// the wait time comes from the node's behaviour callback, the remaining fields
// are zeroed or defaulted.  The final call consumes the completed buffer.

extern "C" {
    void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t required);
    void CombatBehaviorEventSink_ctor_3(void* item);
    void CombatBehaviorWaitBehindCover_Enter(void* item);
    extern float AITimer_fTimer;
}

// The 0x20-byte record appended to the buffer.
struct WaitBehindCoverNode {
    char       reserved[8];   // +0x00
    uint64_t   endTime;       // +0x08
    uint64_t   startTime;     // +0x10
    float      waitTime;      // +0x18
    float      speed;         // +0x1c
};

// The growable node buffer passed in as the second argument.
struct NodeBuffer {
    char*      data;          // +0x00
    char       reserved8[4];  // +0x08 (capacity, managed by the grow helper)
    uint32_t   used;          // +0x0c  byte offset of the next free slot
    char       reserved10[0x110];
    uint32_t   tailOffset;    // +0x120
};

// The behaviour node.  At +0x28 it holds the evaluation callback and at +0x30
// the setting object that is passed to it.
struct BehaviorNode {
    char       reserved[0x28];
    float      (*evaluate)(void* setting);  // +0x28
    void*      setting;                     // +0x30
};

void CombatBehaviorTreeNodeObject1_Enter(BehaviorNode* self, NodeBuffer* buffer)
{
    const uint32_t newUsed = buffer->used + 0x20;
    CombatBehaviorStack_CheckBuffer(buffer, newUsed);

    const uint32_t oldUsed = buffer->used;
    buffer->used = newUsed;

    char* const slot = buffer->data + oldUsed;
    if (slot != 0) {
        const float value = self->evaluate(self->setting);

        CombatBehaviorEventSink_ctor_3(slot + 1);

        WaitBehindCoverNode* node = reinterpret_cast<WaitBehindCoverNode*>(slot);
        node->endTime = 0;
        node->startTime = 0;
        const float defaultWait = AITimer_fTimer;
        node->speed = value;
        node->waitTime = defaultWait;
    }

    CombatBehaviorWaitBehindCover_Enter(buffer->data + buffer->tailOffset);
}
}   // namespace f4m_1411d0600

// @f4 0x1411d0710
// CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0720 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFallbackSelector_Enter(void* self);

struct Cls_1411d0720 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(Cls_1411d0720* self, Cls_1411d0720* self2)
{
    uint32_t newSize = self2->size + 0xC;
    CombatBehaviorStack_CheckBuffer(self2, newSize);
    uint32_t oldSize = self2->size;
    self2->size = newSize;
    uint8_t* p = self2->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xFFFFFFFF;
    }
    CombatBehaviorFallbackSelector_Enter(self2->data + self2->unk120);
}
}   // namespace f4m_1411d0720

// @f4 0x1411d0760
// CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0770 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorEventSink_ctor_2(void* self);
extern "C" void CombatBehaviorAttackFromCover_Enter(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_2(Container_1411d0770* self, Container_1411d0770* other)
{
    uint32_t newSize = other->size + 0x20;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + oldSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        CombatBehaviorEventSink_ctor_2(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    CombatBehaviorAttackFromCover_Enter(other->data + other->unk120);
}
}   // namespace f4m_1411d0770

// @f4 0x1411d07e0
// CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d07f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor(void* self);
extern "C" void CombatBehaviorEventSink_ctor_2(void* self);
extern "C" void CombatBehaviorBlindFireFromCover_Enter(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_3(Container_1411d0770* self, Container_1411d0770* other)
{
    uint32_t newSize = other->size + 0x20;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + oldSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor(p + 1);
        CombatBehaviorEventSink_ctor_2(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    CombatBehaviorBlindFireFromCover_Enter(other->data + other->unk120);
}
}   // namespace f4m_1411d07f0

// @f4 0x1411d0860
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0870 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorChangeCoverDirection_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter_4(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    CombatBehaviorChangeCoverDirection_Enter(object->base + object->unknown120);
}
}   // namespace f4m_1411d0870

// @f4 0x1411d08b0
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d08c0 {
// The node keeps a byte buffer, a byte count and an index of its active element.
struct BehaviorNode {
    uint8_t* base;
    uint8_t pad08[4];
    uint32_t count;
    uint8_t pad10[0x110];
    uint32_t active;
};

// One record in the node's buffer.
struct BehaviorRecord {
    uint64_t first;
    uint64_t second;
    uint32_t reserved;
    uint32_t minRadius;
    uint32_t maxRadius;
};

extern "C" void CombatBehaviorStack_CheckBuffer(void* node, uint32_t count);
extern "C" void CombatBehaviorChangeCoverPosition_Enter(void* record);

void CombatBehaviorTreeNodeObject_Enter_5(void* context, BehaviorNode* node) {
    uint32_t newCount = node->count + 0x20;
    CombatBehaviorStack_CheckBuffer(node, newCount);
    uint32_t oldCount = node->count;
    node->count = newCount;
    uint8_t* fresh = node->base + oldCount;
    if (fresh) {
        BehaviorRecord* record = (BehaviorRecord*)fresh;
        record->minRadius = 0xff7fffff;
        record->maxRadius = 0xff7fffff;
        record->first = 0;
        record->second = 0;
    }
    CombatBehaviorChangeCoverPosition_Enter((void*)(node->base + node->active));
}
}   // namespace f4m_1411d08c0

// @f4 0x1411d0910
// CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0920 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorChangeCoverStance {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorChangeCoverStance::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChangeCoverStance_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorChangeCoverStance::Context>();
    thread->GetObject<CombatBehaviorChangeCoverStance>()->CombatBehaviorChangeCoverStance_Enter();
}
}   // namespace f4m_1411d0920

// @f4 0x1411d0950
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0960 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that advances from cover to cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverAdvance {
public:
    CombatBehaviorCoverAdvance() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverAdvance::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverAdvance_Enter();
    void Enter() { CombatBehaviorCoverAdvance_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverAdvance))) CombatBehaviorCoverAdvance;
    thread->GetObject<CombatBehaviorCoverAdvance>()->Enter();
}
}   // namespace f4m_1411d0960

// @f4 0x1411d09c0
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d09d0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverFlank_Enter();
    void Enter() { CombatBehaviorCoverFlank_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverFlank))) CombatBehaviorCoverFlank;
    thread->GetObject<CombatBehaviorCoverFlank>()->Enter();
}
}   // namespace f4m_1411d09d0

// @f4 0x1411d0a30
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0a40 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCoverPairedRush_Enter(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_6(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    CombatBehaviorCoverPairedRush_Enter(target);
}
}   // namespace f4m_1411d0a40

// @f4 0x1411d0a90
// CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0aa0 {
struct Actor;

struct CandidateState
{
    Actor* primary;
    Actor* alternate;
    float primaryScore;
    float alternateScore;

    CandidateState() throw()
    {
        primaryScore = -FLT_MAX;
        alternateScore = -FLT_MAX;
        memset(&primary, 0, sizeof(primary));
        memset(&alternate, 0, sizeof(alternate));
    }
};

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t requiredSize);

    void* Reserve(uint32_t size)
    {
        uint32_t newSize = usedSize + size;
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }

    CandidateState* CurrentState() const
    {
        const size_t stateOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<CandidateState*>(data + *reinterpret_cast<const uint32_t*>(fields + stateOffsetSlot));
    }
};

void CombatBehaviorCoverRush_Enter(CandidateState* state);

struct BehaviorNode
{
    void CombatBehaviorTreeNodeObject_Enter_7(BehaviorArena* arena);
};

void BehaviorNode::CombatBehaviorTreeNodeObject_Enter_7(BehaviorArena* arena)
{
    new (arena->Reserve(sizeof(CandidateState))) CandidateState;
    return CombatBehaviorCoverRush_Enter(arena->CurrentState());
}
}   // namespace f4m_1411d0aa0

// @f4 0x1411d0af0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0b00 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that finds cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFindCover {
public:
    CombatBehaviorFindCover() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorFindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFindCover_Enter();
    void Enter() { CombatBehaviorFindCover_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFindCover))) CombatBehaviorFindCover;
    thread->GetObject<CombatBehaviorFindCover>()->Enter();
}
}   // namespace f4m_1411d0b00

// @f4 0x1411d0b60
// CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0b70 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that runs its child and ignores its failure.  src: RTTI (name); layout src: reasoned
class CombatBehaviorIgnoreFailure {
public:
    // Starts the behavior.  src: reasoned
    void Enter()
    {
        CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend(0);
    }
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorIgnoreFailure))) CombatBehaviorIgnoreFailure;
    thread->GetObject<CombatBehaviorIgnoreFailure>()->Enter();
}
}   // namespace f4m_1411d0b70

// @f4 0x1411d0bb0
// CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411d0bc0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_Enter(void* self);

struct FUN_1411d0bc0_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_8(FUN_1411d0bc0_Struct* self, FUN_1411d0bc0_Struct* other)
{
    uint32_t newSize = other->unk0c + 4;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldOffset = other->unk0c;
    other->unk0c = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(other->data + oldOffset);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = other->data + other->unk120;
    CombatBehaviorSequence_Enter(target);
}
}   // namespace f4m_1411d0bc0

// @f4 0x1411d0ca0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1411d0cb0 {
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

// The context CombatBehaviorContextCover behaviors run in.  src: RTTI
class CombatBehaviorContextCover {
public:
    // CombatBehaviorContextCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCover_Enter();
    void Enter() { CombatBehaviorContextCover_Enter(); }
    // CombatBehaviorContextCover::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCover_Update();
    void Update() { CombatBehaviorContextCover_Update(); }
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextCover* context = object.Get<CombatBehaviorContextCover>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1411d0cb0

// @f4 0x1411d0d70
// CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const >::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_1411d0d80 {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorAttackFromCover_ProcessEvent(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_3(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorAttackFromCover_ProcessEvent(obj, arg);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace f4m_1411d0d80

// @f4 0x1411d0dc0
// CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_1411d0dd0 {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorAttackFromCover_ProcessEvent_2(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorAttackFromCover_ProcessEvent_2(obj, arg);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace f4m_1411d0dd0

// @f4 0x1411d0e10
// CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::EvalBehaviorFunction   combatbehaviorflowcontrol.inl:329
namespace f4m_1411d0e20 {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorWaitBehindCover_ProcessEvent(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_2(void* self, void* arg)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorWaitBehindCover_ProcessEvent(obj, arg);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace f4m_1411d0e20

// @f4 0x1411d0e60
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1411d0e70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x4];
    volatile int mc;
    uint8_t pad10[0x118];
    Object3* m128;
    int m130;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" void CombatBehaviorContextCover_Exit(void*, void*);
extern "C" Object4* BSTSingletonImplicit_QInstance();
extern "C" void CombatBehaviorContextCover_dtor(void*);

void CombatBehaviorTreeCreateContextNode_Exit(void* apArg1, Object* apArg2)
{
    auto t2 = apArg2->mc;
    int offset = t2 + -0x10;
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + (int64_t)(uint32_t)offset);
    void* value2 = sub->m0;
    void* value3 = sub->m8;
    apArg2->mc = offset;

    void* value4 = &apArg2->m128->m18;
    if ((apArg2->m128->m10 & 0x80000000) != 0)
    {
        value4 = &apArg2->m128->m18;
    }
    else
    {
        value4 = *(void**)&apArg2->m128->m18;
    }

    CombatBehaviorContextCover_Exit((uint8_t*)apArg2->m128->m0 + ((uint64_t)(uint32_t)(*(int*)((uint8_t*)value4 + (((uint64_t)(uint32_t)apArg2->m130) + ((uint64_t)(uint32_t)apArg2->m130)) * 8 + 0x8))), apArg2->m128);

    Object4* singleton = BSTSingletonImplicit_QInstance();
    int aligned = (singleton->m18 + 3) & 0xfffffffc;
    int size = aligned + 0x28;
    int current = apArg2->mc;
    CombatBehaviorContextCover_dtor((uint8_t*)apArg2->m0 + (uint64_t)(uint32_t)(current - size));
    (&apArg2->mc)[0] -= (size + 3) & 0xfffffffc;
    apArg2->m128 = (Object3*)value2;
    *(void**)&apArg2->m130 = value3;
}
}   // namespace f4m_1411d0e70

// @f4 0x1411d1050
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1060 {
class CombatBehaviorChangeCoverDirection;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>:
// shrinks the child counter of the given node data by 8.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::AdjustChildCount(void* node)
{
    static_cast<CombatBehaviorNodeData*>(node)->childCount -= 8;
}
}   // namespace f4m_1411d1060

// @f4 0x1411d1060
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1070 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct CombatBehaviorChangeCoverPosition {
    NiPointer<NiRefObject> destination;
    NiPointer<NiRefObject> approach;
    unsigned char state[16];

};

struct CombatBehaviorThread {
    char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
};

extern void CombatBehaviorChangeCoverPosition_Exit(CombatBehaviorChangeCoverPosition*);

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

template<class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411d1070
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorChangeCoverPosition_Exit(reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorChangeCoverPosition);
    CombatBehaviorChangeCoverPosition* frame = reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorChangeCoverPosition();
    apThread->size -= size;
}
}   // namespace f4m_1411d1070

// @f4 0x1411d10d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d10e0 {
// add dword ptr [rdx + 0xc], -4. // src: reasoned name

void CombatBehaviorTreeNodeObjectBase_Exit_3(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)a2 + 0xc) += -4;
}
}   // namespace f4m_1411d10e0

// @f4 0x1411d10e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d10f0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_Exit_4(void* owner, FramePopStack* stack)
{
    CombatBehaviorFindCover_Exit(stack->data + stack->frame);
    CombatBehaviorFindCover_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d10f0

// @f4 0x1411d1110
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1120 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_Exit_5(void* owner, FramePopStack* stack)
{
    CombatBehaviorFindCover_Exit(stack->data + stack->frame);
    CombatBehaviorFindCover_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d1120

// @f4 0x1411d1140
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1150 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_6(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411d1150

// @f4 0x1411d11e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d11f0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack {
    uint8_t* data;          // 00
    uint32_t capacity;      // 08
    uint32_t size;          // 0C
    uint8_t unk10[0x110];
    uint32_t frame;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_Exit_7(void* owner, FramePopStack* stack)
{
    CombatBehaviorFindCover_Exit(stack->data + stack->frame);
    CombatBehaviorFindCover_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x38));
    stack->size -= 0x38;
}
}   // namespace f4m_1411d11f0

// @f4 0x1411d1230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411d1240 {
extern "C" {
    void CombatBehaviorWaitBehindCover_dtor(void* param1);
}

void CombatBehaviorTreeNodeObjectBase_Exit_9(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3]; 
    
    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));
    
    CombatBehaviorWaitBehindCover_dtor(target_ptr);
    
    arg1_uint32[3] -= 0x20;
}
}   // namespace f4m_1411d1240

// @f4 0x1411d1260
// CombatBehaviorContext<CombatBehaviorContextCover>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1411d1270 {
struct ScrapStackEntry_1411d1270
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1411d1270
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1411d1270* heap;
        ScrapStackEntry_1411d1270 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1411d1270* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1411d1270& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1411d1270
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1411d1270 entries; // 010
};

__declspec(thread) extern ScrapStack_1411d1270* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1411d1270* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1411d1270* stack);
void CombatBehaviorThread_Abort(ScrapStack_1411d1270* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1411d1270* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_1411d1270

// @f4 0x1411d12d0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_1411d12e0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1411d12e0

// @f4 0x1411d1350
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411d1360 {
struct Handler_1411d1360 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411d1360 {
    char unk00[0x170];
    Handler_1411d1360* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch(ComponentState_1411d1360* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411d1360

// @f4 0x1411d1390
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411d13a0 {
struct Handler_1411d13a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411d13a0 {
    char unk00[0x170];
    Handler_1411d13a0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_2(ComponentState_1411d13a0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411d13a0

// @f4 0x1411d13d0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::FinishedBuilding   combatpathingrequestgeneric.inl:50
namespace f4m_1411d13e0 {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void CombatPathingRequest_FinishedBuilding();
void CombatCoverSearch_FinishedPath(unsigned __int64);

void CombatPathingRequestGeneric_FinishedBuilding(Object* apThis)
{
	CombatPathingRequest_FinishedBuilding();
	CombatCoverSearch_FinishedPath(apThis->u170);
}
}   // namespace f4m_1411d13e0

// @f4 0x1411d1430
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetBuilderType   combatpathingrequestgeneric.h:62
namespace f4m_1411d1440 {
void CombatPathBuilderUtilities_GetBuilderType();

void CombatPathingRequestGeneric_GetBuilderType(void)
{
    CombatPathBuilderUtilities_GetBuilderType();
    return;
}
}   // namespace f4m_1411d1440

// @f4 0x1411d1440
// CombatBehaviorContext<CombatBehaviorContextCover>::GetClass   combatbehaviorcontext.inl:48
namespace f4m_1411d1450 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1411d1450

// @f4 0x1411d1470
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>,   combatbehaviortreenode.h:231
namespace f4m_1411d1480 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_145ada458;
extern uint32_t DAT_145ada460;
void GetClassType_2_destroy_type();
FixedString* BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());

const FixedString* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if (!(DAT_145ada460 & 1))
    {
        DAT_145ada460 |= 1;
        FixedString* typeName = &DAT_145ada458;
        BSFixedString_ctor(typeName, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return &DAT_145ada458;
}
}   // namespace f4m_1411d1480

// @f4 0x1411d14d0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_1411d14e0 {
extern int DAT_145ada470;
extern unsigned char DAT_145ada468[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_2()
{
    if ((DAT_145ada470 & 1) == 0)
    {
        DAT_145ada470 = DAT_145ada470 | 1;
        BSFixedString_ctor(DAT_145ada468, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ada468;
}
}   // namespace f4m_1411d14e0

// @f4 0x1411d1530
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op   combatbehaviortreenode.h:231
namespace f4m_1411d1540 {
extern int DAT_145ada450;
extern unsigned char DAT_145ada448[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeConditionalNode_GetClassType_3()
{
    if ((DAT_145ada450 & 1) == 0)
    {
        DAT_145ada450 = DAT_145ada450 | 1;
        BSFixedString_ctor(DAT_145ada448, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ada448;
}
}   // namespace f4m_1411d1540

// @f4 0x1411d1590
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::GetClassType   combatbehaviortreenode.h:199
namespace f4m_1411d15a0 {
extern int DAT_145ada3b0;
extern unsigned char DAT_145ada3a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType()
{
    if ((DAT_145ada3b0 & 1) == 0)
    {
        DAT_145ada3b0 = DAT_145ada3b0 | 1;
        BSFixedString_ctor(DAT_145ada3a8, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ada3a8;
}
}   // namespace f4m_1411d15a0

// @f4 0x1411d16b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d16c0 {
extern int DAT_145ada390;
extern unsigned char DAT_145ada388[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ada390 & 1) == 0)
    {
        DAT_145ada390 = DAT_145ada390 | 1;
        BSFixedString_ctor(DAT_145ada388, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ada388;
}
}   // namespace f4m_1411d16c0

// @f4 0x1411d1710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1720 {
extern int DAT_145ada3a0;
extern unsigned char DAT_145ada398[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ada3a0 & 1) == 0)
    {
        DAT_145ada3a0 = DAT_145ada3a0 | 1;
        BSFixedString_ctor(DAT_145ada398, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ada398;
}
}   // namespace f4m_1411d1720

// @f4 0x1411d1770
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1780 {
extern int DAT_145ada3d0;
extern unsigned char DAT_145ada3c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ada3d0 & 1) == 0)
    {
        DAT_145ada3d0 = DAT_145ada3d0 | 1;
        BSFixedString_ctor(DAT_145ada3c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ada3c8;
}
}   // namespace f4m_1411d1780

// @f4 0x1411d17d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d17e0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145ada438;
extern uint32_t DAT_145ada440; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void GetClassType_2_destroy_type_10();

NodeName* CombatBehaviorTreeNodeObjectBase_GetClassType_6()
{
    if (!(DAT_145ada440 & 1))
    {
        DAT_145ada440 |= 1;
        BSFixedString_ctor(&DAT_145ada438, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_10);
    }
    return &DAT_145ada438;
}
}   // namespace f4m_1411d17e0

// @f4 0x1411d1830
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1840 {
struct InternedText
{
    const char* text;
};

extern InternedText DAT_145ada428;
extern uint32_t DAT_145ada430;

void GetClassType_2_destroy_type_11();

InternedText* BSFixedString_ctor(InternedText* text, const char* value);
int atexit_f(void (*cleanup)());

const InternedText* CombatBehaviorTreeNodeObjectBase_GetClassType_7()
{
    if (!(DAT_145ada430 & 1))
    {
        DAT_145ada430 |= 1;
        InternedText* name = &DAT_145ada428;
        BSFixedString_ctor(name, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_11);

    }
    return &DAT_145ada428;
}
}   // namespace f4m_1411d1840

// @f4 0x1411d1890
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d18a0 {
extern int DAT_145ada410;
extern unsigned char DAT_145ada408[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_12();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_8()
{
    if ((DAT_145ada410 & 1) == 0)
    {
        DAT_145ada410 = DAT_145ada410 | 1;
        BSFixedString_ctor(DAT_145ada408, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_12);
    }
    return DAT_145ada408;
}
}   // namespace f4m_1411d18a0

// @f4 0x1411d18f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1900 {
extern int DAT_145ada400;
extern unsigned char DAT_145ada3f8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_9()
{
    if ((DAT_145ada400 & 1) == 0)
    {
        DAT_145ada400 = DAT_145ada400 | 1;
        BSFixedString_ctor(DAT_145ada3f8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ada3f8;
}
}   // namespace f4m_1411d1900

// @f4 0x1411d1950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1960 {
extern int DAT_145ada3f0;
extern unsigned char DAT_145ada3e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_14();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_10()
{
    if ((DAT_145ada3f0 & 1) == 0)
    {
        DAT_145ada3f0 = DAT_145ada3f0 | 1;
        BSFixedString_ctor(DAT_145ada3e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_14);
    }
    return DAT_145ada3e8;
}
}   // namespace f4m_1411d1960

// @f4 0x1411d19b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d19c0 {
extern int DAT_145ada420;
extern unsigned char DAT_145ada418[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_15();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_11()
{
    if ((DAT_145ada420 & 1) == 0)
    {
        DAT_145ada420 = DAT_145ada420 | 1;
        BSFixedString_ctor(DAT_145ada418, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_15);
    }
    return DAT_145ada418;
}
}   // namespace f4m_1411d19c0

// @f4 0x1411d1a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1a20 {
extern int DAT_145ada350;
extern unsigned char DAT_145ada348[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_16();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_12()
{
    if ((DAT_145ada350 & 1) == 0)
    {
        DAT_145ada350 = DAT_145ada350 | 1;
        BSFixedString_ctor(DAT_145ada348, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_16);
    }
    return DAT_145ada348;
}
}   // namespace f4m_1411d1a20

// @f4 0x1411d1b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1411d1b40 {
extern int DAT_145ada370;
extern unsigned char DAT_145ada368[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_19();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_15()
{
    if ((DAT_145ada370 & 1) == 0)
    {
        DAT_145ada370 = DAT_145ada370 | 1;
        BSFixedString_ctor(DAT_145ada368, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_19);
    }
    return DAT_145ada368;
}
}   // namespace f4m_1411d1b40

// @f4 0x1411d1b90
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetClassType   combatpath.h:488
namespace f4m_1411d1ba0 {
extern void BSCRC32_GenerateCRC(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t DAT_145ada2fc;
extern uint32_t DAT_145ada2f8;
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1411d1ba0()
{
    if (!(DAT_145ada2fc & 1)) {
        DAT_145ada2fc |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ada2dc & 1)) {
            DAT_145ada2dc |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC(&goalHash, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
            DAT_145ada2d8 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ada2d8;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ada2f8 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ada2f8;
}
}   // namespace f4m_1411d1ba0

// @f4 0x1411d1c70
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1411d1c80 {
extern uint32_t DAT_145ada314;
extern uint32_t DAT_145ada310;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType()
{
    if ((DAT_145ada314 & 1) == 0) {
        DAT_145ada314 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType() ^ base;
        DAT_145ada310 = id;
        return id;
    }
    return DAT_145ada310;
}
}   // namespace f4m_1411d1c80

// @f4 0x1411d1d00
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1411d1d10 {
extern uint32_t DAT_145ada30c;
extern uint32_t DAT_145ada308;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatSharedPathT_GetClassType_2();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_2()
{
    if ((DAT_145ada30c & 1) == 0) {
        DAT_145ada30c |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = CombatPathRequestGeneric_GetClassType() ^ CombatSharedPathT_GetClassType_2() ^ base;
        DAT_145ada308 = id;
        return id;
    }
    return DAT_145ada308;
}
}   // namespace f4m_1411d1d10

// @f4 0x1411d1d90
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1411d1da0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada300;
extern uint32_t DAT_145ada304;

uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_3()
{
    if ((DAT_145ada304 & 1) == 0) {
        DAT_145ada304 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada300 = CombatPathRequestGeneric_GetClassType() ^ value2 ^ value;
    }
    return DAT_145ada300;
}
}   // namespace f4m_1411d1da0

// @f4 0x1411d1e40
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetClassType   combatpath.h:260
namespace f4m_1411d1e50 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ada2f0;
extern uint32_t DAT_145ada2f4;

uint32_t CombatPathRequestGeneric_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_4()
{
    if ((DAT_145ada2f4 & 1) == 0) {
        DAT_145ada2f4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada2f0 = CombatPathRequestGeneric_GetClassType() ^ value2 ^ value;
    }
    return DAT_145ada2f0;
}
}   // namespace f4m_1411d1e50

// @f4 0x1411d1ef0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetClassType   combatpathingrequestgeneric.h:72
namespace f4m_1411d1f00 {
void BSCRC32_GenerateCRC(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_3(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ada2ec;
extern uint32_t DAT_145ada2e8;
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d77be8[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        DAT_145ada2d8 = StringHash(DAT_142d77be8);
    }
    return DAT_145ada2d8;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t CombatPathingRequestGeneric_GetClassType()
{
    if (!(DAT_145ada2ec & 1)) {
        DAT_145ada2ec |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ada2e8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ada2e8;
}
}   // namespace f4m_1411d1f00

// @f4 0x1411d2000
// CombatChangePositionPathController::GetClassType   combatbehaviorusecover.cpp:1607
namespace f4m_1411d2010 {
extern uint32_t DAT_145ada2e4, DAT_145ada2e0;
extern const char DAT_142d78040[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t CombatChangePositionPathController_GetClassType() {
    if (!(DAT_145ada2e4 & 1)) {
        DAT_145ada2e4 |= 1;
        return DAT_145ada2e0 = CombatObjectBase_GenerateClassType(DAT_142d78040);
    }
    return DAT_145ada2e0;
}
}   // namespace f4m_1411d2010

// @f4 0x1411d2040
// CombatFindCoverPathSpeedController::GetClassType   combatbehaviorusecover.cpp:942
namespace f4m_1411d2050 {
extern uint32_t DAT_145ada2d4, DAT_145ada2d0;
extern const char DAT_142d77b40[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t CombatFindCoverPathSpeedController_GetClassType() {
    if (!(DAT_145ada2d4 & 1)) {
        DAT_145ada2d4 |= 1;
        return DAT_145ada2d0 = CombatObjectBase_GenerateClassType(DAT_142d77b40);
    }
    return DAT_145ada2d0;
}
}   // namespace f4m_1411d2050

// @f4 0x1411d2080
// CombatPathingGoalPolicyFindFlankCover::GetClassType   combatbehaviorusecover.cpp:1240
namespace f4m_1411d2090 {
extern unsigned int DAT_145ada2dc;
extern unsigned int DAT_145ada2d8;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindFlankCover", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindFlankCover()
{
    if (!(DAT_145ada2dc & 1))
    {
        DAT_145ada2dc |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
        DAT_145ada2d8 = crc;
    }
    return DAT_145ada2d8;
}
}   // namespace f4m_1411d2090

// @f4 0x1411d2120
// CombatBehaviorContextChild<CombatBehaviorContextCover,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_1411d2130 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1411d2130()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1411d2130

// @f4 0x1411d2170
// CombatCoverLocation::GetCoverEdgeOffset   combatcoverutilities.h:500
namespace f4m_1411d2180 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void CombatCoverEdge_GetOffset(void*);

void CombatCoverLocation_GetCoverEdgeOffset(Object* apArg1)
{
    CombatCoverEdge_GetOffset(&apArg1->m10);
}
}   // namespace f4m_1411d2180

// @f4 0x1411d2180
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1411d2190 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d77be8[];
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
}

void* CombatNavmeshSearchT_GetGoalPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d77be8, 0, 0);
        val = tmp;
        DAT_145ada2d8 = val;
    } else {
        val = DAT_145ada2d8;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411d2190

// @f4 0x1411d2200
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1411d2210 {
extern unsigned int DAT_145ada2dc;
extern unsigned int DAT_145ada2d8;
extern void BSCRC32_GenerateCRC(unsigned int* identifier, const char* name, unsigned int flags, unsigned int category);
// src: executable string CombatPathingGoalPolicyFindFlankCover identifies the queried policy.
void* QueryFindFlankCoverPolicy(void* object, unsigned int requestedType)
{
    unsigned int identifier;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        unsigned int resolved = 0;
        BSCRC32_GenerateCRC(&resolved, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
        DAT_145ada2d8 = resolved;
        identifier = resolved;
    } else {
        identifier = DAT_145ada2d8;
    }
    if (identifier == requestedType && object)
        return static_cast<char*>(object) + 0x1d0;
    return 0;
}
}   // namespace f4m_1411d2210

// @f4 0x1411d2280
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1411d2290 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1411d2290

// @f4 0x1411d2e70
// CombatBehaviorContext<CombatBehaviorContextCover>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1411d2e80 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1411d2e80

// @f4 0x1411d2e90
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1411d2ea0 {
void CombatPathT_GetClassType();

void CombatPathT_GetObjectType(void)
{
    CombatPathT_GetClassType();
    return;
}
}   // namespace f4m_1411d2ea0

// @f4 0x1411d2ea0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1411d2eb0 {
void CombatPathT_GetClassType_2();

void CombatPathT_GetObjectType_2(void)
{
    CombatPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1411d2eb0

// @f4 0x1411d2eb0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1411d2ec0 {
void CombatPathT_GetClassType_3();

void CombatPathT_GetObjectType_3(void)
{
    CombatPathT_GetClassType_3();
    return;
}
}   // namespace f4m_1411d2ec0

// @f4 0x1411d2ec0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetObjectType   combatpath.h:259
namespace f4m_1411d2ed0 {
void CombatPathT_GetClassType_4();

void CombatPathT_GetObjectType_4(void)
{
    CombatPathT_GetClassType_4();
    return;
}
}   // namespace f4m_1411d2ed0

// @f4 0x1411d2ed0
// CombatChangePositionPathController::GetObjectType   combatbehaviorusecover.cpp:1606
namespace f4m_1411d2ee0 {
extern uint32_t DAT_145ada2e4, DAT_145ada2e0;
extern const char DAT_142d78040[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t CombatChangePositionPathController_GetObjectType() {
    if (!(DAT_145ada2e4 & 1)) {
        DAT_145ada2e4 |= 1;
        return DAT_145ada2e0 = CombatObjectBase_GenerateClassType(DAT_142d78040);
    }
    return DAT_145ada2e0;
}
}   // namespace f4m_1411d2ee0

// @f4 0x1411d2f10
// CombatFindCoverPathSpeedController::GetObjectType   combatbehaviorusecover.cpp:941
namespace f4m_1411d2f20 {
extern uint32_t DAT_145ada2d4, DAT_145ada2d0;
extern const char DAT_142d77b40[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t CombatFindCoverPathSpeedController_GetObjectType() {
    if (!(DAT_145ada2d4 & 1)) {
        DAT_145ada2d4 |= 1;
        return DAT_145ada2d0 = CombatObjectBase_GenerateClassType(DAT_142d77b40);
    }
    return DAT_145ada2d0;
}
}   // namespace f4m_1411d2f20

// @f4 0x1411d2f50
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1411d2f60 {
extern const char DAT_142d0e8d8[]; // "CombatPathDestinationNone"
extern unsigned int DAT_145a5ce30; // CombatPathDestinationNone::GetClassType class type
extern unsigned int DAT_145a5ce34; // CombatPathDestinationNone::GetClassType static guard

// CombatObjectBase::GenerateClassType
unsigned int CombatObjectBase_GenerateClassType(const char* apClassName);

// src: PDB 1.10.155
class CombatPathDestinationNone
{
public:
    char m_Data[0x108];
};

// src: PDB 1.10.155
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>
class CombatPathTFindFlankCover
{
public:
    char m_Path[0x108];
    CombatPathDestinationNone m_Destination;
};

CombatPathDestinationNone* CombatPathT_GetPathDestination(CombatPathTFindFlankCover* apThis, unsigned int auiType)
{
    unsigned int classType;

    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        classType = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
        DAT_145a5ce30 = classType;
    }
    else
    {
        classType = DAT_145a5ce30;
    }

    if (classType == auiType && apThis != nullptr)
        return &apThis->m_Destination;
    return nullptr;
}
}   // namespace f4m_1411d2f60

// @f4 0x1411d2fc0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1411d2fd0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_2(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_1411d2fd0

// @f4 0x1411d3030
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1411d3040 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* CombatPathT_GetPathDestination_3(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = CombatObjectBase_GenerateClassType(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_1411d3040

// @f4 0x1411d30a0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathDestination   combatpath.inl:45
namespace f4m_1411d30b0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_4(void* a1, int a2)
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 = DAT_145a5ce34 | 1;
        DAT_145a5ce30 = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (DAT_145a5ce30 != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace f4m_1411d30b0

// @f4 0x1411d3110
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1411d3120 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_1411d3120

// @f4 0x1411d3150
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1411d3160 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_2(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411d3160

// @f4 0x1411d3190
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1411d31a0 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_3(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1411d31a0

// @f4 0x1411d31d0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathRequest   combatpath.inl:36
namespace f4m_1411d31e0 {
int CombatPathRequestGeneric_GetClassType(void* a1);

void* CombatPathT_GetPathRequest_4(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1411d31e0

// @f4 0x1411d3210
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1411d3220 {
void CombatSharedPathT_GetClassType();

void CombatPathT_GetPathType(void)
{
    CombatSharedPathT_GetClassType();
    return;
}
}   // namespace f4m_1411d3220

// @f4 0x1411d3220
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1411d3230 {
void CombatSharedPathT_GetClassType_2();

void CombatPathT_GetPathType_2(void)
{
    CombatSharedPathT_GetClassType_2();
    return;
}
}   // namespace f4m_1411d3230

// @f4 0x1411d3230
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1411d3240 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_3() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = CombatObjectBase_GenerateClassType(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1411d3240

// @f4 0x1411d3270
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathType   combatpath.h:262
namespace f4m_1411d3280 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_4() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = CombatObjectBase_GenerateClassType(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1411d3280

// @f4 0x1411d32c0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1411d32d0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411d32d0

// @f4 0x1411d32d0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1411d32e0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411d32e0

// @f4 0x1411d32e0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1411d32f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411d32f0

// @f4 0x1411d32f0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetPathingRequest   combatpath.h:275
namespace f4m_1411d3300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411d3300

// @f4 0x1411d3300
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::GetRequest   combatpath.h:293
namespace f4m_1411d3310 {
__int64 CombatPathRequest_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411d3310

// @f4 0x1411d3310
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1411d3320 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411d3320

// @f4 0x1411d3320
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1411d3330 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_2(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411d3330

// @f4 0x1411d3330
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1411d3340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411d3340

// @f4 0x1411d3340
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequest   combatpath.h:274
namespace f4m_1411d3350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411d3350

// @f4 0x1411d3350
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1411d3360 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411d3360

// @f4 0x1411d3360
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1411d3370 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_2(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411d3370

// @f4 0x1411d3370
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1411d3380 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_3(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411d3380

// @f4 0x1411d3380
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::GetRequestType   combatpath.h:263
namespace f4m_1411d3390 {
void CombatPathRequestGeneric_GetClassType();

void CombatPathT_GetRequestType_4(void)
{
    CombatPathRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411d3390

// @f4 0x1411d3390
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1411d33a0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_1411d33a0

// @f4 0x1411d3410
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1411d3420 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_1411d3420

// @f4 0x1411d34c0
// CombatBehaviorContextCover::GetTimeInCover   combatbehaviorusecover.h:86
namespace f4m_1411d34d0 {
class CombatBehaviorContextCover
{
public:
    float CombatBehaviorContextCover_GetTimeInCover() const;

    uint64_t unk00, unk08, unk10;
    float startTime;        // 0x18
};
extern float AITimer_fTimer;     // the current combat time

// Time since the start time stored in the context.
float CombatBehaviorContextCover::CombatBehaviorContextCover_GetTimeInCover() const
{
    return AITimer_fTimer - startTime;
}
}   // namespace f4m_1411d34d0

// @f4 0x1411d34d0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>,   combatbehaviortreenode.h:230
namespace f4m_1411d34e0 {
extern int DAT_145ada460;
extern unsigned char DAT_145ada458[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_20();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ada460 & 1) == 0)
    {
        DAT_145ada460 = DAT_145ada460 | 1;
        BSFixedString_ctor(DAT_145ada458, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_20);
    }
    return DAT_145ada458;
}
}   // namespace f4m_1411d34e0

// @f4 0x1411d3530
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_1411d3540 {
extern int DAT_145ada470;
extern unsigned char DAT_145ada468[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetType_2()
{
    if ((DAT_145ada470 & 1) == 0)
    {
        DAT_145ada470 = DAT_145ada470 | 1;
        BSFixedString_ctor(DAT_145ada468, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ada468;
}
}   // namespace f4m_1411d3540

// @f4 0x1411d3590
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op   combatbehaviortreenode.h:230
namespace f4m_1411d35a0 {
extern int DAT_145ada450;
extern unsigned char DAT_145ada448[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeConditionalNode_GetType_3()
{
    if ((DAT_145ada450 & 1) == 0)
    {
        DAT_145ada450 = DAT_145ada450 | 1;
        BSFixedString_ctor(DAT_145ada448, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ada448;
}
}   // namespace f4m_1411d35a0

// @f4 0x1411d35f0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::GetType   combatbehaviortreenode.h:198
namespace f4m_1411d3600 {
extern int DAT_145ada3b0;
extern unsigned char DAT_145ada3a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType()
{
    if ((DAT_145ada3b0 & 1) == 0)
    {
        DAT_145ada3b0 = DAT_145ada3b0 | 1;
        BSFixedString_ctor(DAT_145ada3a8, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ada3a8;
}
}   // namespace f4m_1411d3600

// @f4 0x1411d3710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3720 {
extern int DAT_145ada390;
extern unsigned char DAT_145ada388[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ada390 & 1) == 0)
    {
        DAT_145ada390 = DAT_145ada390 | 1;
        BSFixedString_ctor(DAT_145ada388, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ada388;
}
}   // namespace f4m_1411d3720

// @f4 0x1411d3770
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3780 {
extern int DAT_145ada3a0;
extern unsigned char DAT_145ada398[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_8();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ada3a0 & 1) == 0)
    {
        DAT_145ada3a0 = DAT_145ada3a0 | 1;
        BSFixedString_ctor(DAT_145ada398, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_8);
    }
    return DAT_145ada398;
}
}   // namespace f4m_1411d3780

// @f4 0x1411d37d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d37e0 {
extern int DAT_145ada3d0;
extern unsigned char DAT_145ada3c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_9();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145ada3d0 & 1) == 0)
    {
        DAT_145ada3d0 = DAT_145ada3d0 | 1;
        BSFixedString_ctor(DAT_145ada3c8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_9);
    }
    return DAT_145ada3c8;
}
}   // namespace f4m_1411d37e0

// @f4 0x1411d3830
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3840 {
extern int DAT_145ada440;
extern unsigned char DAT_145ada438[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_21();

void* CombatBehaviorTreeNodeObjectBase_GetType_6()
{
    if ((DAT_145ada440 & 1) == 0)
    {
        DAT_145ada440 = DAT_145ada440 | 1;
        BSFixedString_ctor(DAT_145ada438, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_21);
    }
    return DAT_145ada438;
}
}   // namespace f4m_1411d3840

// @f4 0x1411d3890
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d38a0 {
extern int DAT_145ada430;
extern unsigned char DAT_145ada428[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_22();

void* CombatBehaviorTreeNodeObjectBase_GetType_7()
{
    if ((DAT_145ada430 & 1) == 0)
    {
        DAT_145ada430 = DAT_145ada430 | 1;
        BSFixedString_ctor(DAT_145ada428, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_22);
    }
    return DAT_145ada428;
}
}   // namespace f4m_1411d38a0

// @f4 0x1411d38f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3900 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_f(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString DAT_145ada408;
extern "C" uint32_t DAT_145ada410;
extern "C" char GetClassType_2_destroy_type_23;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* CombatBehaviorTreeNodeObjectBase_GetType_8()
{
    if ((DAT_145ada410 & 1) == 0) {
        DAT_145ada410 |= 1;
        BSFixedString_ctor(&DAT_145ada408, "CombatBehaviorTreeNodeObject");
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&GetClassType_2_destroy_type_23));
    }
    return &DAT_145ada408;
}
}   // namespace f4m_1411d3900

// @f4 0x1411d3950
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3960 {
extern int DAT_145ada400;
extern unsigned char DAT_145ada3f8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_13();

void* CombatBehaviorTreeNodeObjectBase_GetType_9()
{
    if ((DAT_145ada400 & 1) == 0)
    {
        DAT_145ada400 = DAT_145ada400 | 1;
        BSFixedString_ctor(DAT_145ada3f8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_13);
    }
    return DAT_145ada3f8;
}
}   // namespace f4m_1411d3960

// @f4 0x1411d39b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d39c0 {
extern int DAT_145ada3f0;
extern unsigned char DAT_145ada3e8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_14();

void* CombatBehaviorTreeNodeObjectBase_GetType_10()
{
    if ((DAT_145ada3f0 & 1) == 0)
    {
        DAT_145ada3f0 = DAT_145ada3f0 | 1;
        BSFixedString_ctor(DAT_145ada3e8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_14);
    }
    return DAT_145ada3e8;
}
}   // namespace f4m_1411d39c0

// @f4 0x1411d3a10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3a20 {
extern int DAT_145ada420;
extern unsigned char DAT_145ada418[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_15();

void* CombatBehaviorTreeNodeObjectBase_GetType_11()
{
    if ((DAT_145ada420 & 1) == 0)
    {
        DAT_145ada420 = DAT_145ada420 | 1;
        BSFixedString_ctor(DAT_145ada418, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_15);
    }
    return DAT_145ada418;
}
}   // namespace f4m_1411d3a20

// @f4 0x1411d3a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3a80 {
extern int DAT_145ada350;
extern unsigned char DAT_145ada348[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_16();

void* CombatBehaviorTreeNodeObjectBase_GetType_12()
{
    if ((DAT_145ada350 & 1) == 0)
    {
        DAT_145ada350 = DAT_145ada350 | 1;
        BSFixedString_ctor(DAT_145ada348, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_16);
    }
    return DAT_145ada348;
}
}   // namespace f4m_1411d3a80

// @f4 0x1411d3b90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::GetType   combatbehaviortreenode.h:91
namespace f4m_1411d3ba0 {
extern int DAT_145ada370;
extern unsigned char DAT_145ada368[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_19();

void* CombatBehaviorTreeNodeObjectBase_GetType_15()
{
    if ((DAT_145ada370 & 1) == 0)
    {
        DAT_145ada370 = DAT_145ada370 | 1;
        BSFixedString_ctor(DAT_145ada368, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_19);
    }
    return DAT_145ada368;
}
}   // namespace f4m_1411d3ba0

// @f4 0x1411d3bf0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::GetType   combatpathingrequestgeneric.h:71
namespace f4m_1411d3c00 {
void CombatPathingRequestGeneric_GetClassType();

void CombatPathingRequestGeneric_GetType(void)
{
    CombatPathingRequestGeneric_GetClassType();
    return;
}
}   // namespace f4m_1411d3c00

// @f4 0x1411d3c00
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_1411d3c10 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1411d3c10
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace f4m_1411d3c10

// @f4 0x1411d3c60
// CombatBehaviorTreeValueNodeT<float,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const> > >::GetValue   combatbehaviortreenode.h:283
namespace f4m_1411d3c70 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1411d3c70
template<>
float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace f4m_1411d3c70

// @f4 0x1411d3fd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d3fe0 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d3fe0

// @f4 0x1411d4000
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4010 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void RandomChanceChildSelector_LoadGame(void* dst, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t align);

struct Buffer_14115ae50 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Buffer_14115ae50* self, Buffer_14115ae50* src, void* value)
{
    uint32_t newSize = src->size + 0xc;
    CombatBehaviorStack_CheckBuffer(src, newSize);
    uint32_t oldSize = src->size;
    src->size = newSize;
    uint8_t* slot = src->data + oldSize;
    if (slot != nullptr) {
        *(uint32_t*)(slot + 4) = 0;
        *(uint32_t*)(slot + 8) = 0xFFFFFFFF;
    }
    uint8_t* entry = src->data + src->unk120;
    RandomChanceChildSelector_LoadGame(entry + 4, value);
    BGSLoadGameBuffer_LoadDataEndian(value, entry + 8, 4, 4);
}
}   // namespace f4m_1411d4010

// @f4 0x1411d4080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4090 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1411d4090_b5 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[4];
    uint32_t fieldc;
    uint8_t unknown10[272];
    uint32_t field120;
};

uint64_t CombatBehaviorTreeNodeObjectBase_LoadGame_3(uint64_t arg1, ObservedLayout2* typed2, uint64_t arg3)
{
    const uint32_t value151 = typed2->fieldc;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 0x20));
    const uint32_t value371 = typed2->fieldc;
    typed2->fieldc = (value151 + 0x20);
    const uint64_t value451 = typed2->field0;
    if (!((static_cast<uint64_t>(value371) + value451) == 0)) {
        CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value371) + value451) + 0x1);
        CombatBehaviorEventSink_ctor_2((static_cast<uint64_t>(value371) + value451) + 0x2);
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x4) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0xc) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x10) = 0xff7fffffu;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x18) = 0;
    }
    const uint32_t value1041 = typed2->field120;
    const uint64_t value1131 = typed2->field0;
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0x4, arg3);
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0xc, arg3);
    const uint64_t callResult1401 = CombatObjectT_Load(arg3);
    const uint64_t value1451 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18);
    if (!(value1451 == callResult1401)) {
        if (!(callResult1401 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1401)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18) = callResult1401;
        if (!(value1451 == 0)) {
            const uint32_t atomicValue1721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1451)->value));
            if (!(atomicValue1721 != 0)) {
                const uint64_t value1781 = *reinterpret_cast<const uint64_t*>(value1451);
                const uint64_t callResult1811 = reinterpret_cast<DispatchInterface1411d4090_b5*>(value1451)->Invoke();
                return callResult1811;
            } else {
                return callResult1401;
            }
        } else {
            return callResult1401;
        }
    } else {
        return callResult1401;
    }
}
}   // namespace f4m_1411d4090

// @f4 0x1411d4150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4160 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1411d4160_b5 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t CombatBehaviorEventSink_ctor(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_2(uint64_t);

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[4];
    uint32_t fieldc;
    uint8_t unknown10[272];
    uint32_t field120;
};

uint64_t CombatBehaviorTreeNodeObjectBase_LoadGame_4(uint64_t arg1, ObservedLayout2* typed2, uint64_t arg3)
{
    const uint32_t value151 = typed2->fieldc;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 0x20));
    const uint32_t value371 = typed2->fieldc;
    typed2->fieldc = (value151 + 0x20);
    const uint64_t value451 = typed2->field0;
    if (!((static_cast<uint64_t>(value371) + value451) == 0)) {
        CombatBehaviorEventSink_ctor((static_cast<uint64_t>(value371) + value451) + 0x1);
        CombatBehaviorEventSink_ctor_2((static_cast<uint64_t>(value371) + value451) + 0x2);
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x4) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0xc) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x10) = 0xff7fffffu;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x18) = 0;
    }
    const uint32_t value1041 = typed2->field120;
    const uint64_t value1131 = typed2->field0;
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0x4, arg3);
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0xc, arg3);
    const uint64_t callResult1401 = CombatObjectT_Load(arg3);
    const uint64_t value1451 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18);
    if (!(value1451 == callResult1401)) {
        if (!(callResult1401 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1401)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18) = callResult1401;
        if (!(value1451 == 0)) {
            const uint32_t atomicValue1721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1451)->value));
            if (!(atomicValue1721 != 0)) {
                const uint64_t value1781 = *reinterpret_cast<const uint64_t*>(value1451);
                const uint64_t callResult1811 = reinterpret_cast<DispatchInterface1411d4160_b5*>(value1451)->Invoke();
                return callResult1811;
            } else {
                return callResult1401;
            }
        } else {
            return callResult1401;
        }
    } else {
        return callResult1401;
    }
}
}   // namespace f4m_1411d4160

// @f4 0x1411d4220
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4230 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer_140898970 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_5(void* self, Buffer_140898970* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace f4m_1411d4230

// @f4 0x1411d4280
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4290 {
// A 32-byte record with two bounds that start at -FLT_MAX.
struct FUN_1411d4290_Record
{
    FUN_1411d4290_Record() throw() : unk00(0), unk08(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f) {}
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    float    minA; // 0x14
    float    minB; // 0x18
    uint32_t unk1C;
};

// Reasoned: a byte buffer that records are appended to.
struct FUN_1411d4290_Buffer
{
    void CombatBehaviorStack_CheckBuffer(uint32_t size); // reserves

    uint8_t* data;    // 0x00
    uint32_t unk08;
    uint32_t size;    // 0x0c
    uint8_t  unk10[0x110];
    uint32_t current; // 0x120
};

void CombatBehaviorChangeCoverPosition_LoadGame(void* record, void* value);

// The handler does not use its own state: it appends an empty record, then fills the current one.
struct FUN_1411d4290_Handler
{
    void CombatBehaviorTreeNodeObjectBase_LoadGame_6(FUN_1411d4290_Buffer* buffer, void* value);
};

void FUN_1411d4290_Handler::CombatBehaviorTreeNodeObjectBase_LoadGame_6(FUN_1411d4290_Buffer* buffer, void* value)
{
    uint32_t newSize = buffer->size + sizeof(FUN_1411d4290_Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = buffer->size;
    buffer->size = newSize;
    new (buffer->data + offset) FUN_1411d4290_Record();
    CombatBehaviorChangeCoverPosition_LoadGame(buffer->data + buffer->current, value);
}
}   // namespace f4m_1411d4290

// @f4 0x1411d42f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4300 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_7(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d4300

// @f4 0x1411d4320
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4330 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_8(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x38;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(object->base + object->unknown120, source);
}
}   // namespace f4m_1411d4330

// @f4 0x1411d43a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d43b0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_9(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x38;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(object->base + object->unknown120, source);
}
}   // namespace f4m_1411d43b0

// @f4 0x1411d44c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d44d0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCoverRush_LoadGame(void* self, void* param);

struct Container_141114990 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_10(Container_141114990* self, Container_141114990* param_rdx, void* param_r8)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* entry = (uint8_t*)param_rdx->unk00 + oldSize;
    if (entry != nullptr) {
        *(uint32_t*)(entry + 0x10) = 0xff7fffff;
        *(uint32_t*)(entry + 0x14) = 0xff7fffff;
        *(uint64_t*)(entry + 0) = 0;
        *(uint64_t*)(entry + 8) = 0;
    }
    uint8_t* target = (uint8_t*)param_rdx->unk00 + param_rdx->unk120;
    CombatBehaviorCoverRush_LoadGame(target, param_r8);
}
}   // namespace f4m_1411d44d0

// @f4 0x1411d4530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d4540 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_11(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x38;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(object->base + object->unknown120, source);
}
}   // namespace f4m_1411d4540

// @f4 0x1411d45e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411d45f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_LoadGame(void* self, void* arg);

struct Cls_1411d45f0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_13(Cls_1411d45f0* self, Cls_1411d45f0* other, void* arg)
{
    uint32_t newSize = other->size + 4;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(other->data + oldSize);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = other->data + other->offset120;
    CombatBehaviorSequence_LoadGame(target, arg);
}
}   // namespace f4m_1411d45f0

// @f4 0x1411d4760
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_1411d4770 {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class CombatCoverSearch;
class CombatNavmeshSearch;
class CombatPathingRequest;

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Goal policy: find flanking cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindFlankCover
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fThreatHeading, sizeof(fThreatHeading), sizeof(fThreatHeading));
    }

    float fThreatHeading;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown1411d4770SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1411d4770SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1411d4770
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1411d4770

// @f4 0x1411d47c0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411d47d0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d47d0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411d47d0

// @f4 0x1411d4960
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411d4970 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4970
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411d4970

// @f4 0x1411d4b00
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411d4b10 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4b10
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411d4b10

// @f4 0x1411d4c90
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411d4ca0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10
    uint8_t pad14[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4ca0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411d4ca0

// @f4 0x1411d4e20
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1411d4e30 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1411d4e30HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1411d4e30SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1411d4e30SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1411d4e30HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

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

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Goal policy: find flanking cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindFlankCover
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fThreatHeading, sizeof(fThreatHeading), sizeof(fThreatHeading));
    }

    float fThreatHeading;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1411d4e30
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1411d4e30

// @f4 0x1411d4e80
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1411d4e90 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_1411d4e90

// @f4 0x1411d4f90
// CombatChangePositionPathController::LoadGame   combatbehaviorusecover.cpp:1604
namespace f4m_1411d4fa0 {
struct Stream_1411d4fa0;

// src: RTTI (CombatChangePositionPathController, virtual slot 4)
class CombatChangePositionPathController
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void CombatChangePositionPathController_LoadGame(Stream_1411d4fa0* stream);

    char pad08[0x18 - 0x8];
    uint32_t value;   // 0x18
};

void CombatPathController_LoadGame(CombatChangePositionPathController* self, Stream_1411d4fa0* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream_1411d4fa0* stream, void* data, uint32_t size, uint32_t count);

void CombatChangePositionPathController::CombatChangePositionPathController_LoadGame(Stream_1411d4fa0* stream)
{
    CombatPathController_LoadGame(this, stream);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
}
}   // namespace f4m_1411d4fa0

// @f4 0x1411d50a0
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1411d50b0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1411d50b0 {
    SingletonArray_1411d50b0() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ada318;
extern uint32_t DAT_145ada340;
extern SingletonArray_1411d50b0 DAT_145ada320;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1411d50b0* GetSingletonArray_1411d50b0()
{
    long state = DAT_145ada318;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ada318, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ada318;
            } while (state == 1);
        }
    }
    if (!(DAT_145ada340 & 1)) {
        DAT_145ada340 |= 1;
        DAT_145ada320.SingletonArray_1411d50b0::SingletonArray_1411d50b0();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ada318 = 2;
    }
    return &DAT_145ada320;
}
}   // namespace f4m_1411d50b0

// @f4 0x1411d5200
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::Queue   combatpath.inl:112
namespace f4m_1411d5210 {
struct RefTarget;
struct Holder {
    RefTarget* target;
};

extern "C" void* DAT_145a5c770;
extern "C" bool CombatPathManager_QueuePath(void* a1, void* a2, RefTarget** a3);
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct RefTarget {
    volatile long refCount;   // +8 (vtable pointer is implicit at +0)
    virtual void Release(int destroy) = 0;
};

struct RefPtr {
    RefTarget* ptr;
    RefPtr(RefTarget* p);
    ~RefPtr();
};

inline RefPtr::RefPtr(RefTarget* p) : ptr(p)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
}

inline RefPtr::~RefPtr()
{
    RefTarget* p = ptr;
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
}

bool CombatPathRequest_Queue(Holder* self, void* arg2)
{
    RefPtr tmp(self->target);
    bool result = CombatPathManager_QueuePath(DAT_145a5c770, arg2, &tmp.ptr);
    return result;
}
}   // namespace f4m_1411d5210

// @f4 0x1411d5250
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1411d5260 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5260

// @f4 0x1411d52b0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1411d52c0 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d52c0

// @f4 0x1411d5310
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1411d5320 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5320

// @f4 0x1411d5370
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest   combatpath.h:272
namespace f4m_1411d5380 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t CombatPathT_QueueRequest_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411d5380

// @f4 0x1411d5470
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1411d5480 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextCover_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextCover_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1411d5480

// @f4 0x1411d5490
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d54a0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame()
{
}
}   // namespace f4m_1411d54a0

// @f4 0x1411d5500
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5510 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, arg3);
    AITimer_SaveGame(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save(arg3, value);
}
}   // namespace f4m_1411d5510

// @f4 0x1411d5550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5560 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_4(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, arg3);
    AITimer_SaveGame(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save(arg3, value);
}
}   // namespace f4m_1411d5560

// @f4 0x1411d55a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d55b0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_5(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d55b0

// @f4 0x1411d55c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d55d0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorChangeCoverPosition_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_6(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorChangeCoverPosition_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d55d0

// @f4 0x1411d55e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d55f0 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_7()
{
}
}   // namespace f4m_1411d55f0

// @f4 0x1411d55f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5600 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_8(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5600

// @f4 0x1411d5610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5620 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_9(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d5620

// @f4 0x1411d5630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5640 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverPairedRush {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverPairedRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverPairedRush* object = thread->GetObject<CombatBehaviorCoverPairedRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace f4m_1411d5640

// @f4 0x1411d5670
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5680 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;
// class key unknown (no RTTI)
class CombatObjectSharedSaveLoadManager;
// src: RTTI (class key)
class CombatSharedObject;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_2(BGSSaveGameBuffer* buffer, CombatSharedObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverRush {
public:
    CombatObject* combatObject00;
    CombatSharedObject* combatSharedObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverRush* object = thread->GetObject<CombatBehaviorCoverRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_2(buffer, object->combatSharedObject08);
    object->aiTimer10.AITimer_SaveGame(buffer);
}
}   // namespace f4m_1411d5680

// @f4 0x1411d56c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d56d0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_10(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1411d56d0

// @f4 0x1411d5710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411d5720 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_13(void* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;

    AITimer_SaveGame(obj + 0x18, arg3);
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(obj + 0x10));
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(obj + 0x8));
}
}   // namespace f4m_1411d5720

// @f4 0x1411d5760
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::SaveGame   combatpath.inl:175
namespace f4m_1411d5770 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace f4m_1411d5770

// @f4 0x1411d5880
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1411d5890 {
extern "C" {
void CombatSharedPathT_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame(uint8_t* self, void* arg)
{
    CombatSharedPathT_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_1411d5890

// @f4 0x1411d5950
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1411d5960 {
extern "C" {
void CombatSharedPathT_SaveGame_2(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_SaveGame_2(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_1411d5960

// @f4 0x1411d5a20
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1411d5a30 {
// The covered combat path's save step: writes the path's own data, then the
// destination block, and for pathing format 8 also hands the pathing object
// that belongs to this path to a save-game stream wrapper.
// src: RTTI (?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@,
// virtual function slot 3; slot 4 is the matching load).

class BSPathingStreamWrite;

// The destination block at +0x78 of the path.
// src: RTTI (the class's third template argument, CombatPathDestinationNone)
struct CombatPathDestination {
    void* target;       // +0x00 ref-counted target the destination save hands to the stream
    void* unk08;        // +0x08
    uint64_t unk10;     // +0x10
    float unk18;        // +0x18 written to the stream directly
    uint64_t unk20;     // +0x20 sub-object with its own save
};

// A stream writer that also remembers the write stream it serialises into.
// src: RTTI (??_7PathingStreamSaveGame@@6B@ over ??_7BSPathingStreamWrite@@6B@)
struct PathingStreamSaveGame {
    void** vtable;      // +0x00 ??_7PathingStreamSaveGame@@6B@
    void* stream;       // +0x08 the BSPathingStreamWrite it was made from
};

// A ref-counted pathing object held by the pathing manager.
// src: reasoned (the object the manager keeps per combat path)
struct PathingObject {
    long refCount;      // +0x00

    void Release();
};

void BSPathingSolution_dtor(PathingObject* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Drops one reference and frees the object with the heap guard once the count
// reaches zero.  src: reasoned (the release the neighbouring pathing code performs)
inline void PathingObject::Release()
{
    if (_InterlockedDecrement(&refCount) == 0) {
        BSPathingSolution_dtor(this);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
}

// The covered combat path.  src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@...@@6B@)
class CombatPathT {
public:
    void Save(BSPathingStreamWrite* stream);

private:
    void* vtable;                       // +0x00
    uint64_t unk08;                     // +0x08
    uint32_t unk10;                     // +0x10
    uint32_t unk14;                     // +0x14
    uint32_t unk18;                     // +0x18
    uint32_t unk1C;                     // +0x1C
    void* unk20;                        // +0x20
    uint64_t unk28;                     // +0x28
    void* unk30;                        // +0x30
    uint64_t unk38;                     // +0x38
    uint32_t mode;                      // +0x40 the path state; 8 asks for the pathing object
    uint32_t unk44;                     // +0x44
    void* unk48;                        // +0x48
    void* unk50;                        // +0x50
    void* unk58;                        // +0x58
    void* unk60;                        // +0x60
    void* unk68;                        // +0x68
    uint64_t unk70;                     // +0x70
    CombatPathDestination destination;  // +0x78
};

void CombatCoveredPath_SaveGame(CombatPathT* path, BSPathingStreamWrite* stream);
void CombatPathRequestGeneric_SaveGame(CombatPathDestination* destination, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* saveGame, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* saveGame);
bool CombatPathManager_GetPath(void* manager, CombatPathT* path, PathingObject** object);

// The pathing manager.
extern void* DAT_145a5c770;

typedef void (*PathingSaveGameWrite)(PathingStreamSaveGame* saveGame, PathingObject** object);

void CombatPathT::Save(BSPathingStreamWrite* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    CombatPathRequestGeneric_SaveGame(&this->destination, stream);

    if (this->mode != 8)
        return;

    PathingStreamSaveGame saveGame;
    PathingStreamSaveGame_ctor(&saveGame, stream);

    PathingObject* object = 0;
    CombatPathManager_GetPath(DAT_145a5c770, this, &object);
    // Slot 13 (+0x68) of the save-game stream hands the pathing object to the stream.
    ((PathingSaveGameWrite)saveGame.vtable[13])(&saveGame, &object);

    if (object)
        object->Release();

    PathingStreamSaveGame_dtor(&saveGame);
}
}   // namespace f4m_1411d5a30

// @f4 0x1411d5af0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SaveGame   combatpath.inl:53
namespace f4m_1411d5b00 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void CombatPathT_SaveGame_3(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace f4m_1411d5b00

// @f4 0x1411d5bc0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_1411d5bd0 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);
extern "C" void CombatPathingRequest_SaveGame(const void* self, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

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

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t base[0x10];
    float dist;
    uint32_t unk14;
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
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const {
    CombatPathingRequest_SaveGame(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_1411d5bd0

// @f4 0x1411d5c40
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_1411d5c50 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_1411d5c50

// @f4 0x1411d5d00
// CombatChangePositionPathController::SaveGame   combatbehaviorusecover.cpp:1603
namespace f4m_1411d5d10 {
uint64_t CombatPathController_SaveGame();
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatChangePositionPathController_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatPathController_SaveGame();
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value291 + 4) <= value351)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value291 + 4));
    }
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value501) + value531) = value261;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value291 + 4);
    return value531;
}
}   // namespace f4m_1411d5d10

// @f4 0x1411d5d50
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411d5d60 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d5d60
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411d5d60

// @f4 0x1411d6020
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411d6030 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d6030
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411d6030

// @f4 0x1411d65b0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1411d65c0 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace f4m_1411d65c0

// @f4 0x1411d65c0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1411d65d0 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_2(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace f4m_1411d65d0

// @f4 0x1411d65d0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1411d65e0 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace f4m_1411d65e0

// @f4 0x1411d65e0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupDestination   combatpath.h:269
namespace f4m_1411d65f0 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_4(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace f4m_1411d65f0

// @f4 0x1411d65f0
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard> >::SetupRequest   combatpath.h:302
namespace f4m_1411d6600 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest()
{
}
}   // namespace f4m_1411d6600

// @f4 0x1411d6600
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1411d6610 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest()
{
}
}   // namespace f4m_1411d6610

// @f4 0x1411d6610
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1411d6620 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_2()
{
}
}   // namespace f4m_1411d6620

// @f4 0x1411d6620
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1411d6630 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_3()
{
}
}   // namespace f4m_1411d6630

// @f4 0x1411d6630
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1411d6640 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_4()
{
}
}   // namespace f4m_1411d6640

// @f4 0x1411d6640
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::SetupSearch   combatpathingrequestgeneric.inl:30
namespace f4m_1411d6650 {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct RefObj_1411d6650 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};
struct SmartPtr_1411d6650 {
    RefObj_1411d6650* ptr;
    SmartPtr_1411d6650& operator=(const SmartPtr_1411d6650& rhs) {
        RefObj_1411d6650* oldObj = ptr;
        RefObj_1411d6650* newObj = rhs.ptr;
        if (oldObj != newObj) {
            if (newObj) {
                _InterlockedIncrement(&newObj->refCount);
            }
            ptr = newObj;
            if (oldObj) { long cnt = _InterlockedDecrement(&oldObj->refCount); if (cnt == 0) {
                oldObj->DeleteThis();
            } }
        }
        return *this;
    }
};
struct GoalPol_1411d6650 {
    uint64_t f00;
    SmartPtr_1411d6650 pObj;
    uint32_t f10;
};
struct SearchPol_1411d6650 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};
extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol_1411d6650* CombatNavmeshSearch_GetGoalPolicy(CombatNavmeshSearch* search);
extern "C" SearchPol_1411d6650* CombatNavmeshSearch_GetSearchPolicy(CombatNavmeshSearch* search);

struct SetupReq_1411d6650 {
    uint8_t unk00[0x168];
    GoalPol_1411d6650 goal;
    SearchPol_1411d6650 searchPol;

    bool SetupSearch_1411d6650(CombatNavmeshSearch* search);
};

bool SetupReq_1411d6650::SetupSearch_1411d6650(CombatNavmeshSearch* search) {
    bool ok = CombatPathingRequest_SetupSearch(this, search);
    if (ok) {
        GoalPol_1411d6650* dstGoal = CombatNavmeshSearch_GetGoalPolicy(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol_1411d6650* dstSearch = CombatNavmeshSearch_GetSearchPolicy(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace f4m_1411d6650

// @f4 0x1411d67f0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1411d6800 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest(char* rcx)
{
    return CombatPathRequest_Start(rcx + 208, rcx);
}
}   // namespace f4m_1411d6800

// @f4 0x1411d6800
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1411d6810 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_2(char* rcx)
{
    return CombatPathRequest_Start(rcx + 152, rcx);
}
}   // namespace f4m_1411d6810

// @f4 0x1411d6810
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1411d6820 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_3(char* rcx)
{
    return CombatPathRequest_Start(rcx + 120, rcx);
}
}   // namespace f4m_1411d6820

// @f4 0x1411d6820
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest   combatpath.h:271
namespace f4m_1411d6830 {
// src: reasoned name

void* CombatPathRequest_Start(void*, void*);

void* CombatPathT_StartRequest_4(char* rcx)
{
    return CombatPathRequest_Start(rcx + 64, rcx);
}
}   // namespace f4m_1411d6830

// @f4 0x1411d6830
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411d6840 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411d6840

// @f4 0x1411d6890
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411d68a0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_2(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411d68a0

// @f4 0x1411d68f0
// BSTArray<CombatConnectedCoverLocation,BSTSmallArrayHeapAllocator<256> >::Swap   bstarray.inl:1300
namespace f4m_1411d6900 {
class CombatCoverLocation;
class CombatConnectedCoverLocation {
    const CombatCoverLocation* location;
    float distance;
    bool forward;
};

static_assert(sizeof(CombatConnectedCoverLocation) == 0x10, "connected cover location stride");

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, uint32_t size);
}

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

protected:
    void* GetData()
    {
        return usesLocalStorage ? local : heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

public:
    void Swap(uint32_t first, uint32_t second);
};

// src: PC_PDB_2019 0x1411d6900
template <>
void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >::Swap(uint32_t first, uint32_t second)
{
    unsigned char scratch[sizeof(CombatConnectedCoverLocation)];
    BSTArrayInternal::SwapElements(&(*this)[first], &(*this)[second], scratch, sizeof(scratch));
}
}   // namespace f4m_1411d6900

// @f4 0x1411d6940
// BSTArrayInternal::SwapItems<CombatConnectedCoverLocation,16>::Swap   bstarray.inl:1231
namespace f4m_1411d6950 {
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
}   // namespace f4m_1411d6950

// @f4 0x1411d6960
// CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Update   combatbehaviorflowcontrol.inl:97
namespace f4m_1411d6970 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step
void CombatBehaviorFallbackSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorFallbackSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Ascend(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_Enter(object);
    }
}
}   // namespace f4m_1411d6970

// @f4 0x1411d69b0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::Update   combatbehaviortreenode.inl:181
namespace f4m_1411d69c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1411d69c0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_1411d69c0

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_1411d69c0(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_1411d69c0(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_1411d69c0

// @f4 0x1411d6a70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6a80 {
// CombatBehaviorTreeNodeObjectBase_Update_2: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_Enter, otherwise it runs CombatBehaviorThread_Ascend on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);
void CombatBehaviorFallbackSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update_2(RecordBuffer* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update_2(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_Enter(record);
    }
}
}   // namespace f4m_1411d6a80

// @f4 0x1411d6ad0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6ae0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6ae0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttackFromCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6ae0 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1411d6ae0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6ae0::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1411d6ae0* thread)
{
    CombatBehaviorAttackFromCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6ae0

// @f4 0x1411d6ae0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6af0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6af0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlindFireFromCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6af0 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1411d6af0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6af0::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1411d6af0* thread)
{
    CombatBehaviorBlindFireFromCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6af0

// @f4 0x1411d6af0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b00 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b00 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverDirection_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b00 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1411d6b00* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b00::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1411d6b00* thread)
{
    CombatBehaviorChangeCoverDirection_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b00

// @f4 0x1411d6b00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b10 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b10 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverPosition_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b10 {
    void CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread1411d6b10* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b10::CombatBehaviorTreeNodeObjectBase_Update_6(BehaviorThread1411d6b10* thread)
{
    CombatBehaviorChangeCoverPosition_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b10

// @f4 0x1411d6b10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b20 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b20 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverStance_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b20 {
    void CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1411d6b20* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b20::CombatBehaviorTreeNodeObjectBase_Update_7(BehaviorThread1411d6b20* thread)
{
    CombatBehaviorChangeCoverStance_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b20

// @f4 0x1411d6b20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b30 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b30 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b30 {
    void CombatBehaviorTreeNodeObjectBase_Update_8(BehaviorThread1411d6b30* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b30::CombatBehaviorTreeNodeObjectBase_Update_8(BehaviorThread1411d6b30* thread)
{
    CombatBehaviorFindCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b30

// @f4 0x1411d6b30
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b40 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b40 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverFlank_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b40 {
    void CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread1411d6b40* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b40::CombatBehaviorTreeNodeObjectBase_Update_9(BehaviorThread1411d6b40* thread)
{
    CombatBehaviorCoverFlank_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b40

// @f4 0x1411d6b40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b50 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b50 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverPairedRush_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b50 {
    void CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread1411d6b50* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b50::CombatBehaviorTreeNodeObjectBase_Update_10(BehaviorThread1411d6b50* thread)
{
    CombatBehaviorCoverPairedRush_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b50

// @f4 0x1411d6b50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b60 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b60 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverRush_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b60 {
    void CombatBehaviorTreeNodeObjectBase_Update_11(BehaviorThread1411d6b60* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b60::CombatBehaviorTreeNodeObjectBase_Update_11(BehaviorThread1411d6b60* thread)
{
    CombatBehaviorCoverRush_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b60

// @f4 0x1411d6b60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b70 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6b70 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6b70 {
    void CombatBehaviorTreeNodeObjectBase_Update_12(BehaviorThread1411d6b70* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6b70::CombatBehaviorTreeNodeObjectBase_Update_12(BehaviorThread1411d6b70* thread)
{
    CombatBehaviorFindCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6b70

// @f4 0x1411d6b70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6b80 {
uint64_t CombatBehaviorThread_SetFailed(uint64_t, uint32_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorTreeNodeObjectBase_Update_13()
{
    const uint64_t value321 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(value321, 0);
    return CombatBehaviorThread_Ascend(value321);
}
}   // namespace f4m_1411d6b80

// @f4 0x1411d6bc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::Update   combatbehaviortreenode.inl:38
namespace f4m_1411d6bd0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d6bd0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitBehindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d6bd0 {
    void CombatBehaviorTreeNodeObjectBase_Update_15(BehaviorThread1411d6bd0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d6bd0::CombatBehaviorTreeNodeObjectBase_Update_15(BehaviorThread1411d6bd0* thread)
{
    CombatBehaviorWaitBehindCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d6bd0

// @f4 0x1411d6bd0
// CombatBehaviorIgnoreFailure::Update   combatbehaviorflowcontrol.h:435
namespace f4m_1411d6be0 {
uint64_t CombatBehaviorThread_SetFailed(uint64_t, uint32_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorIgnoreFailure_Update()
{
    const uint64_t value321 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(value321, 0);
    return CombatBehaviorThread_Ascend(value321);
}
}   // namespace f4m_1411d6be0

// @f4 0x1411d6e10
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1411d6e20 {
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; // the thread's current combat behaviour node

void CombatBehaviorContextCover_Update(void* context);

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>)
struct CreateCoverContextNode_1411d6e20
{
    void CombatBehaviorTreeCreateContextNode_UpdateContext(void* node, void* context);
};

// Virtual slot 10: runs the context update with the node as the thread's current node.
void CreateCoverContextNode_1411d6e20::CombatBehaviorTreeCreateContextNode_UpdateContext(void* node, void* context)
{
    void* previous = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = node;
    CombatBehaviorContextCover_Update(context);
    CombatBehaviorController_pCurrentThread = previous;
}
}   // namespace f4m_1411d6e20

// @f4 0x1411d6e60
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1411d6e70 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1411d6e70

// @f4 0x1411d6e90
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1411d6ea0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_2(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1411d6ea0

// @f4 0x1411d6ec0
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1411d6ed0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1411d6ed0

// @f4 0x1411d6ef0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::UpdateDestination   combatpath.inl:21
namespace f4m_1411d6f00 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace f4m_1411d6f00

// @f4 0x1411d6f20
// CombatBehaviorChildSelector<RandomChoiceChildSelector>::Validate   combatbehaviorflowcontrol.inl:65
namespace f4m_1411d6f30 {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChoiceChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!RandomChoiceChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1411d6f30

// @f4 0x1411d6f60
// CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Validate   combatbehaviorflowcontrol.h:73
namespace f4m_1411d6f70 {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChanceChildSelector_Validate(void* apThis);

bool CombatBehaviorFallbackSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!RandomChanceChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1411d6f70

// @f4 0x1411d6fa0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>,   combatbehaviortreenode.inl:231
namespace f4m_1411d6fb0 {
// CombatBehaviorTreeConditionalNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fb0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate(const Other_1411d6fb0* a_other);
};

bool Object_1411d6fb0::CombatBehaviorTreeConditionalNode_Validate(const Other_1411d6fb0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fb0

// @f4 0x1411d6fb0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_1411d6fc0 {
// CombatBehaviorTreeConditionalNode_Validate_2: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fc0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_2(const Other_1411d6fc0* a_other);
};

bool Object_1411d6fc0::CombatBehaviorTreeConditionalNode_Validate_2(const Other_1411d6fc0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fc0

// @f4 0x1411d6fc0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,Op   combatbehaviortreenode.inl:231
namespace f4m_1411d6fd0 {
// CombatBehaviorTreeConditionalNode_Validate_3: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fd0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_3(const Other_1411d6fd0* a_other);
};

bool Object_1411d6fd0::CombatBehaviorTreeConditionalNode_Validate_3(const Other_1411d6fd0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fd0

// @f4 0x1411d6fd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1411d6fe0 {
// CombatBehaviorTreeCreateContextNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_1411d6fe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_1411d6fe0 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate(const Other_1411d6fe0* a_other);
};

bool Object_1411d6fe0::CombatBehaviorTreeCreateContextNode_Validate(const Other_1411d6fe0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_1411d6fe0

// @f4 0x1411d6fe0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d6ff0 {
// src: PDB 1.10.155
extern "C" bool CombatBehaviorNode_Validate(const void* apNode);
// src: PDB 1.10.155
extern "C" bool RandomChoiceChildSelector_Validate(const void* apNode);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Validate  // src: PDB 1.10.155
bool CombatBehaviorTreeNodeObjectBase_Validate(const void* unusedThis, const void* apNode)
{
    bool nodeValid = CombatBehaviorNode_Validate(apNode);
    bool childValid = RandomChoiceChildSelector_Validate(apNode);
    bool result = nodeValid;
    if (!childValid)
        return false;
    return result;
}
}   // namespace f4m_1411d6ff0

// @f4 0x1411d7020
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7030 {
// CombatBehaviorTreeNodeObjectBase_Validate_2: a filter's test of an object: true when both CombatBehaviorNode_Validate and RandomChanceChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool RandomChanceChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_2(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_2(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!RandomChanceChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_1411d7030

// @f4 0x1411d7060
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7070 {
class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d7070

// @f4 0x1411d7070
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7080 {
class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d7080

// @f4 0x1411d7080
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7090 {
class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d7090

// @f4 0x1411d7090
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70a0 {
class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_6(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70a0

// @f4 0x1411d70a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70b0 {
class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_7(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70b0

// @f4 0x1411d70b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70c0 {
class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_8(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70c0

// @f4 0x1411d70c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70d0 {
class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_9(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70d0

// @f4 0x1411d70d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70e0 {
class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70e0

// @f4 0x1411d70e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d70f0 {
class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_11(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d70f0

// @f4 0x1411d70f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7100 {
class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_12(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d7100

// @f4 0x1411d7120
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411d7130 {
class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_15(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411d7130

// @f4 0x142abfa40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abfa50 {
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
}   // namespace f4m_142abfa50

// @f4 0x142abfa70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abfa80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abfa80

// @f4 0x142abfa80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abfa90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abfa90

// @f4 0x142abfa90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abfaa0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abfaa0

// @f4 0x142abfaa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abfab0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abfab0

// @f4 0x142abfab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abfac0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abfac0

// @f4 0x142abfac0
// `dynamic initializer for 'CombatEventT<CombatActorHitEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142abfad0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID;

extern "C" uint32_t init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfad0

// @f4 0x142abfb00
// `dynamic initializer for 'CombatEventT<CombatSuppressiveFireRequest>::uiEventID''   combatevent.inl:23
namespace f4m_142abfb10 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID_2;

extern "C" uint32_t init_uiEventID_3()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_2 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfb10

// @f4 0x142abfb20
// `dynamic initializer for 'CoverFlankRestrictionTimerKey''   combatbehaviorusecover.cpp:148
namespace f4m_142abfb30 {
extern char DAT_142d77810;

struct KeyObject {
    void* vtable;
};

extern KeyObject CoverFlankRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_5();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CoverFlankRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CoverFlankRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&CoverFlankRestrictionTimerKey_f, &DAT_142d77810);
    CoverFlankRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_5();
    CombatBlackboardManager_AddMember(manager, &CoverFlankRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CoverFlankRestrictionTimerKey);
}
}   // namespace f4m_142abfb30

// @f4 0x142abfba0
// `dynamic initializer for 'CoverSearchFailedTimerKey''   combatbehaviorusecover.cpp:147
namespace f4m_142abfbb0 {
extern char DAT_142d777f8;

struct KeyObject {
    void* vtable;
};

extern KeyObject CoverSearchFailedTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_5();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CoverSearchFailedTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CoverSearchFailedTimerKey() {
    CombatBlackboardMemberBase_ctor(&CoverSearchFailedTimerKey_f, &DAT_142d777f8);
    CoverSearchFailedTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_5();
    CombatBlackboardManager_AddMember(manager, &CoverSearchFailedTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CoverSearchFailedTimerKey);
}
}   // namespace f4m_142abfbb0

// @f4 0x142abfcc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abfcd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abfcd0

// @f4 0x142abfcd0
// `dynamic initializer for 'MoveInCoverTree''   combatbehaviorusecover.cpp:224
namespace f4m_142abfce0 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorMoveInCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorMoveInCover MoveInCoverTree_f;
// vtable of CombatBehaviorMoveInCover (src: RTTI)
extern const void* const DAT_142d77970[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MoveInCoverTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "MoveInCover": dynamic initializer of the global CombatBehaviorMoveInCover
void InitCombatBehaviorMoveInCover()
{
    CombatBehaviorTree_ctor(&MoveInCoverTree_f, "MoveInCover");
    MoveInCoverTree_f.vtable = DAT_142d77970;
    atexit_f(destroy_MoveInCoverTree);
}
}   // namespace f4m_142abfce0

// @f4 0x142abfd10
// `dynamic initializer for 'UseCoverTree''   combatbehaviorusecover.cpp:183
namespace f4m_142abfd20 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUseCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUseCover UseCoverTree_f;
// vtable of CombatBehaviorTreeUseCover (src: RTTI)
extern const void* const DAT_142d77838[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_UseCoverTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "UseCover": dynamic initializer of the global CombatBehaviorTreeUseCover
void InitCombatBehaviorTreeUseCover()
{
    CombatBehaviorTree_ctor(&UseCoverTree_f, "UseCover");
    UseCoverTree_f.vtable = DAT_142d77838;
    atexit_f(destroy_UseCoverTree);
}
}   // namespace f4m_142abfd20

// @f4 0x142abfd50
// `dynamic initializer for 'autoRegisterCombatChangePositionPathController''   combatbehaviorusecover.cpp:1613
namespace f4m_142abfd60 {
struct GlobalObject;
extern GlobalObject autoRegisterCombatChangePositionPathController_f;
void AutoRegisterCombatObject_ctor_5(GlobalObject* object);
void destroy_autoRegisterCombatChangePositionPathController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_autoRegisterCombatChangePositionPathController()
{
    AutoRegisterCombatObject_ctor_5(&autoRegisterCombatChangePositionPathController_f);
    return atexit_f(destroy_autoRegisterCombatChangePositionPathController);
}
}   // namespace f4m_142abfd60

// @f4 0x142abfd70
// `dynamic initializer for 'autoRegisterCombatPathingRequestFindFlankCover''   combatbehaviorusecover.cpp:1290
namespace f4m_142abfd80 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestFindFlankCover();

extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_f;
extern StaticSlot DAT_145ada280;
extern StaticSlot DAT_145ada288;
extern StaticSlot DAT_145ada290;
extern StaticSlot DAT_145ada298;
extern StaticSlot DAT_145ada2a0;
extern char DAT_142d77f30;
extern char DAT_142d77f50;
extern char DAT_142d77f68;
extern char DAT_142d77f88;
extern char DAT_142d77fa8;
extern char DAT_142d77fc8;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindFlankCover() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingRequestFindFlankCover_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ada280, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ada288);
    autoRegisterCombatPathingRequestFindFlankCover_f.vtable = &DAT_142d77f30;
    DAT_145ada280.vtable = &DAT_142d77f50;
    DAT_145ada288.vtable = &DAT_142d77f68;
    DAT_145ada290.vtable = &DAT_142d77f88;
    DAT_145ada298.vtable = &DAT_142d77fa8;
    DAT_145ada2a0.vtable = &DAT_142d77fc8;
    atexit_f(destroy_autoRegisterCombatPathingRequestFindFlankCover);
}
}   // namespace f4m_142abfd80

// @f4 0x142abfe10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abfe20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abfe20

// @f4 0x142abfe30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abfe40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abfe40

// @f4 0x142abfe50
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abfe60 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abfe60

// @f4 0x142abfe70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abfe80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abfe80

// @f4 0x142abfe90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abfea0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abfea0

// @f4 0x142abfeb0
// `dynamic initializer for 'registerCombatFindCoverPathSpeedController''   combatbehaviorusecover.cpp:945
namespace f4m_142abfec0 {
struct GlobalObject;
extern GlobalObject registerCombatFindCoverPathSpeedController_f;
void AutoRegisterCombatObject_ctor_6(GlobalObject* object);
void destroy_registerCombatFindCoverPathSpeedController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatFindCoverPathSpeedController()
{
    AutoRegisterCombatObject_ctor_6(&registerCombatFindCoverPathSpeedController_f);
    return atexit_f(destroy_registerCombatFindCoverPathSpeedController);
}
}   // namespace f4m_142abfec0

// @f4 0x142abfed0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abfee0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada2c4;
extern float DAT_145ada2c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada2c4 = fBS2HkScaleSC_f;
	DAT_145ada2c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abfee0

// @f4 0x142abff00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abff10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada2b4;
extern float DAT_145ada2b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada2b4 = fHk2BSScaleSC;
	DAT_145ada2b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abff10

// @f4 0x142bed3d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bed3e0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bed3e0

// @f4 0x142bed430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bed440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bed440

// @f4 0x142bed440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bed450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bed450

// @f4 0x142bed450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bed460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed460

// @f4 0x142bed460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bed470

// @f4 0x142bed470
// `dynamic atexit destructor for 'CoverFlankRestrictionTimerKey''
namespace f4m_142bed480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CoverFlankRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CoverFlankRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&CoverFlankRestrictionTimerKey_f); }
}   // namespace f4m_142bed480

// @f4 0x142bed480
// `dynamic atexit destructor for 'CoverSearchFailedTimerKey''
namespace f4m_142bed490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CoverSearchFailedTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CoverSearchFailedTimerKey() { CombatBlackboardMemberBase_dtor(&CoverSearchFailedTimerKey_f); }
}   // namespace f4m_142bed490

// @f4 0x142bed490
// `dynamic atexit destructor for 'MoveInCoverTree''
namespace f4m_142bed4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MoveInCoverTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MoveInCoverTree_2() { CombatBehaviorTree_dtor(&MoveInCoverTree_f); }
}   // namespace f4m_142bed4a0

// @f4 0x142bed4a0
// `dynamic atexit destructor for 'UseCoverTree''
namespace f4m_142bed4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UseCoverTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_UseCoverTree_2() { CombatBehaviorTree_dtor(&UseCoverTree_f); }
}   // namespace f4m_142bed4b0

// @f4 0x142bed4b0
// `dynamic atexit destructor for 'autoRegisterCombatChangePositionPathController''
namespace f4m_142bed4c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* autoRegisterCombatChangePositionPathController_f;

void destroy_autoRegisterCombatChangePositionPathController()
{
    autoRegisterCombatChangePositionPathController_f = &DAT_142d096b8;
}
}   // namespace f4m_142bed4c0

// @f4 0x142bed4c0
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestFindFlankCover''
namespace f4m_142bed4d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c69d00[];
extern unsigned char DAT_142c69d18[];
extern unsigned char DAT_142d096b8[];
extern void* autoRegisterCombatPathingRequestFindFlankCover_f;
extern void* DAT_145ada280;
extern void* DAT_145ada288;
extern void* DAT_145ada290;
extern void* DAT_145ada298;
extern void* DAT_145ada2a0;

void* destroy_autoRegisterCombatPathingRequestFindFlankCover()
{
    DAT_145ada2a0 = DAT_142d096b8;
    DAT_145ada298 = DAT_142d096b8;
    DAT_145ada290 = DAT_142d096b8;
    DAT_145ada288 = DAT_142d096b8;
    DAT_145ada280 = DAT_142c69d00;
    autoRegisterCombatPathingRequestFindFlankCover_f = DAT_142c69d18;
    return DAT_142c69d18;
}
}   // namespace f4m_142bed4d0

// @f4 0x142bed500
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for '
namespace f4m_142bed510 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ada320;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ada320.heap.data) {
        BSTArray_DestructItems_2(&DAT_145ada320, 0, DAT_145ada320.base.size);
        DAT_145ada320.heap.Deallocate();
        DAT_145ada320.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ada320.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ada320.heap);
}
}   // namespace f4m_142bed510

// @f4 0x142bed560
// `dynamic atexit destructor for 'registerCombatFindCoverPathSpeedController''
namespace f4m_142bed570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* registerCombatFindCoverPathSpeedController_f;

void destroy_registerCombatFindCoverPathSpeedController()
{
    registerCombatFindCoverPathSpeedController_f = &DAT_142d096b8;
}
}   // namespace f4m_142bed570

// @f4 0x142bed570
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,float (__cdecl CombatBehaviorContextCover::*)(void)const>
namespace f4m_142bed580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada458;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_20() { BSFixedString_dtor(&DAT_145ada458); }
}   // namespace f4m_142bed580

// @f4 0x142bed580
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const> > >::GetClassType'::`2'::`dynam
namespace f4m_142bed590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada468;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ada468); }
}   // namespace f4m_142bed590

// @f4 0x142bed590
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)const>,O
namespace f4m_142bed5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada448;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ada448); }
}   // namespace f4m_142bed5a0

// @f4 0x142bed5a0
// `CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover,bool (__cdecl CombatBehaviorContextCover::*)(void)> > >::GetClassType'::`2'::`dynam
namespace f4m_142bed5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3a8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ada3a8); }
}   // namespace f4m_142bed5b0

// @f4 0x142bed5d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada388;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ada388); }
}   // namespace f4m_142bed5e0

// @f4 0x142bed5e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada398;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_8() { BSFixedString_dtor(&DAT_145ada398); }
}   // namespace f4m_142bed5f0

// @f4 0x142bed5f0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3c8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_9() { BSFixedString_dtor(&DAT_145ada3c8); }
}   // namespace f4m_142bed600

// @f4 0x142bed600
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada438;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_21() { BSFixedString_dtor(&DAT_145ada438); }
}   // namespace f4m_142bed610

// @f4 0x142bed610
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada428;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_22() { BSFixedString_dtor(&DAT_145ada428); }
}   // namespace f4m_142bed620

// @f4 0x142bed620
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada408;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_12() { BSFixedString_dtor(&DAT_145ada408); }
}   // namespace f4m_142bed630

// @f4 0x142bed630
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3f8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_13() { BSFixedString_dtor(&DAT_145ada3f8); }
}   // namespace f4m_142bed640

// @f4 0x142bed640
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada3e8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_14() { BSFixedString_dtor(&DAT_145ada3e8); }
}   // namespace f4m_142bed650

// @f4 0x142bed650
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada418;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_15() { BSFixedString_dtor(&DAT_145ada418); }
}   // namespace f4m_142bed660

// @f4 0x142bed660
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142bed670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ada348;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_16() { BSFixedString_dtor(&DAT_145ada348); }
}   // namespace f4m_142bed670
