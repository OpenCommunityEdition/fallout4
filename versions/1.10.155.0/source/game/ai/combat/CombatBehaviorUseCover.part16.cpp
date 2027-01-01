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

// @f4 0x142bed490
// `dynamic atexit destructor for 'MoveInCoverTree''
namespace f4m_142bed4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MoveInCoverTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MoveInCoverTree_2() { CombatBehaviorTree_dtor(&MoveInCoverTree_f); }
}   // namespace f4m_142bed4a0
