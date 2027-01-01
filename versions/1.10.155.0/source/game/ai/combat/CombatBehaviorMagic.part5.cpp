#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <emmintrin.h>

// @f4 0x14115e6b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14115e6c0 {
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
}   // namespace f4m_14115e6c0

// @f4 0x14115e6d0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14115e6e0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14115e6e0

// @f4 0x14115e710
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14115e720 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14115e720

// @f4 0x14115e720
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14115e730 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115e730

// @f4 0x14115e770
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14115e780 {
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
}   // namespace f4m_14115e780

// @f4 0x14115e7c0
// CombatBehaviorContextMagic::CombatBehaviorContextMagic   combatbehaviormagic.cpp:87
namespace f4m_14115e7d0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
void CombatStaticBlackboard_ctor(Object* apThis);

Object* CombatBehaviorContextMagic_ctor(Object* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_14115e7d0

// @f4 0x14115ebc0
// CombatBehaviorContextMagic::~CombatBehaviorContextMagic   combatbehaviormagic.cpp:118
namespace f4m_14115ebd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
    Object2* m18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    uint8_t pad8[0x8];
    unsigned int m10;
};

Object4* BSTSingletonImplicit_QInstance();

void CombatBehaviorContextMagic_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    Object4* result3 = BSTSingletonImplicit_QInstance();
    if (result3->m10 != 0)
    {
        for (unsigned int cur = 0; cur < result3->m10; cur = cur + 1)
        {
            Object5* sub = ((Object5**)result3->m0)[cur];
            sub->vf4((uint8_t*)apArg1 + sub->m10);
        }
    }
}
}   // namespace f4m_14115ebd0

// @f4 0x14115f140
// CombatBehaviorContextMagic::StopCast   combatbehaviormagic.cpp:224
namespace f4m_14115f150 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
void MagicCaster_InterruptCast(uint64_t, uint64_t);

void CombatBehaviorContextMagic_StopCast(uint64_t *argument1)

{
  uint32_t *destination1;
  MagicCaster_InterruptCast((uint64_t)(*argument1),(uint64_t)(0));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)argument1[2] + 0x60)))((uint64_t)((int64_t *)argument1[2]), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  if (argument1[3] != 0) {
    destination1 = (uint32_t *)(argument1[3] + 0x34);
    *destination1 = *destination1 & 0xfffffebf;
  }
  return;
}
}   // namespace f4m_14115f150

// @f4 0x14115f1b0
// CombatBehaviorContextMagic::GetTarget   combatbehaviormagic.cpp:235
namespace f4m_14115f1c0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorContextMagic_GetTarget(int64_t argument1,uint64_t argument2)

{
  (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  return argument2;
}
}   // namespace f4m_14115f1c0

// @f4 0x14115f200
// CombatBehaviorContextMagic::GetCastingType   combatbehaviormagic.cpp:189
namespace f4m_14115f210 {
class MagicSystem
{
public:
    enum CastingType : int;
};
class MagicItem
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual void unkVirtual08();
    virtual void unkVirtual09();
    virtual void unkVirtual0a();
    virtual void unkVirtual0b();
    virtual void unkVirtual0c();
    virtual void unkVirtual0d();
    virtual void unkVirtual0e();
    virtual void unkVirtual0f();
    virtual void unkVirtual10();
    virtual void unkVirtual11();
    virtual void unkVirtual12();
    virtual void unkVirtual13();
    virtual void unkVirtual14();
    virtual void unkVirtual15();
    virtual void unkVirtual16();
    virtual void unkVirtual17();
    virtual void unkVirtual18();
    virtual void unkVirtual19();
    virtual void unkVirtual1a();
    virtual void unkVirtual1b();
    virtual void unkVirtual1c();
    virtual void unkVirtual1d();
    virtual void unkVirtual1e();
    virtual void unkVirtual1f();
    virtual void unkVirtual20();
    virtual void unkVirtual21();
    virtual void unkVirtual22();
    virtual void unkVirtual23();
    virtual void unkVirtual24();
    virtual void unkVirtual25();
    virtual void unkVirtual26();
    virtual void unkVirtual27();
    virtual void unkVirtual28();
    virtual void unkVirtual29();
    virtual void unkVirtual2a();
    virtual void unkVirtual2b();
    virtual void unkVirtual2c();
    virtual void unkVirtual2d();
    virtual void unkVirtual2e();
    virtual void unkVirtual2f();
    virtual void unkVirtual30();
    virtual void unkVirtual31();
    virtual void unkVirtual32();
    virtual void unkVirtual33();
    virtual void unkVirtual34();
    virtual void unkVirtual35();
    virtual void unkVirtual36();
    virtual void unkVirtual37();
    virtual void unkVirtual38();
    virtual void unkVirtual39();
    virtual void unkVirtual3a();
    virtual void unkVirtual3b();
    virtual void unkVirtual3c();
    virtual void unkVirtual3d();
    virtual void unkVirtual3e();
    virtual void unkVirtual3f();
    virtual void unkVirtual40();
    virtual void unkVirtual41();
    virtual void unkVirtual42();
    virtual void unkVirtual43();
    virtual void unkVirtual44();
    virtual void unkVirtual45();
    virtual void unkVirtual46();
    virtual void unkVirtual47();
    virtual void unkVirtual48();
    virtual void unkVirtual49();
    virtual void unkVirtual4a();
    virtual void unkVirtual4b();
    virtual void unkVirtual4c();
    virtual void unkVirtual4d();
    virtual void unkVirtual4e();
    virtual void unkVirtual4f();
    virtual void unkVirtual50();
    virtual void unkVirtual51();
    virtual void unkVirtual52();
    virtual void unkVirtual53();
    virtual void unkVirtual54();
    virtual void unkVirtual55();
    virtual void unkVirtual56();
    virtual void unkVirtual57();
    virtual void unkVirtual58();
    virtual void unkVirtual59();
    virtual void unkVirtual5a();
    virtual void unkVirtual5b();
    virtual void unkVirtual5c();
    virtual void unkVirtual5d();
    virtual void unkVirtual5e();
    virtual void unkVirtual5f();
    virtual void unkVirtual60();
    virtual void unkVirtual61();
    virtual void unkVirtual62();
    virtual void unkVirtual63();
    virtual void unkVirtual64();
    virtual void unkVirtual65();
    virtual void unkVirtual66();
    virtual void unkVirtual67();
    virtual void unkVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105
};
class CombatBehaviorContextMagic
{
public:
    MagicSystem::CastingType CombatBehaviorContextMagic_GetCastingType() const;

    uint64_t unk00;
    MagicItem* magicItem;       // 0x08
};

// Selector of the "Casting Type Selector" node.
MagicSystem::CastingType CombatBehaviorContextMagic::CombatBehaviorContextMagic_GetCastingType() const
{
    return magicItem->GetCastingType();
}
}   // namespace f4m_14115f210

// @f4 0x14115f3b0
// CombatBehaviorContextMagic::CheckDetection   combatbehaviormagic.cpp:274
namespace f4m_14115f3c0 {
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

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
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

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatState: whether the target is detected at 0x22; name assumed)
class CombatState
{
public:
    char cData[0x22];
    bool bTargetDetected;   // 0x22
};

// src: PC_PDB_2019 (CombatController: pCombatState 0x48, hAttacker 0x68, hTarget 0x6c, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x48];
    CombatState* pCombatState;              // 0x48
    char cControllerData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    BSPointerHandle<Actor> hTarget;         // 0x6c
    char cControllerData2[0x178 - 0x70];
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

// src: PC_PDB_2019 (CombatMagicCaster: slot 10 gives the target of the spell; its name assumed)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual CombatTargetPtrProxy GetTarget(CombatController* apController) const;   // slot 10
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic, 32 bytes: spCaster at 0x10)
class CombatBehaviorContextMagic
{
public:
    bool CheckDetection() const;

    char cContextData[0x10];
    NiPointer<CombatMagicCaster> spCaster;   // 0x10
};

// Whether the target can be cast at: true unless it is the controller's target and is not detected.
// src: PC_PDB_2019 0x14115f3c0
bool CombatBehaviorContextMagic::CheckDetection() const
{
    bool bDetected = true;
    const CombatTargetPtrProxy kTarget = spCaster->GetTarget(CombatBehaviorController_pCurrentThread->pContext->pController);
    CombatTargetPtr sptarget(kTarget);
    CombatController* pController = CombatBehaviorController_pCurrentThread->pContext->pController;
    if (sptarget.pActor)
    {
        const unsigned int uiTarget = pController->hTarget.kHandle.uiBits;
        if (sptarget->GetHandle().kHandle.uiBits == uiTarget)
            bDetected = pController->pCombatState->bTargetDetected;
    }
    return bDetected;
}
}   // namespace f4m_14115f3c0

// @f4 0x14115f4a0
// CombatBehaviorContextMagic::CheckAim   combatbehaviormagic.cpp:287
namespace f4m_14115f4b0 {
// src: PC_PDB_2019 0x14115f4b0

class Actor;
class HandleManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

struct ActorLayout {
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    operator T*() const { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw()
{
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle const& handle, NiPointer<Actor>& out) throw();
};

struct PlayerHolder {
    char m_pad00[0x6c];
    unsigned int m_handle;
    char m_pad01[0x180 - 0x70];
    void* m_pDirect;
};

struct PlayerInner {
    char m_pad00[0x68];
    PlayerHolder* m_pHolder;
};

struct PlayerManager {
    char m_pad00[0x158];
    PlayerInner* m_pInner;
};

extern "C" __declspec(thread) PlayerManager* CombatBehaviorController_pCurrentThread;

struct TargetResult {
    void* m_p00;
    ActorPtrHandle m_handle;
};

class CombatMagicCaster {
public:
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
    virtual void GetTarget(TargetResult& out, PlayerHolder* holder);
};

class CombatProjectileAimController {
public:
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
    virtual bool CheckAim(float angle);
};

class CombatBehaviorContextMagic {
public:
    void* m_p00;
    void* m_p08;
    CombatMagicCaster* m_spCaster;
    CombatProjectileAimController* m_spAimController;

    bool CheckAim(float afMaxAngle) const throw();
};

// src: PC_PDB_2019 0x14115f4b0
bool CombatBehaviorContextMagic::CheckAim(float afMaxAngle) const throw()
{
    bool result = true;
    if (m_spAimController)
    {
        TargetResult target;
        PlayerHolder* holder = CombatBehaviorController_pCurrentThread->m_pInner->m_pHolder;
        m_spCaster->GetTarget(target, holder);

        NiPointer<Actor> sptarget;
        if (target.m_handle.m_handle.m_handle)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.m_handle, sptarget);

        Actor* pTarget = sptarget.m_pObject;
        result = m_spAimController->CheckAim(afMaxAngle);
        if (pTarget)
            releaseActor(pTarget);
    }
    return result;
}
}   // namespace f4m_14115f4b0

// @f4 0x14115f570
// CombatBehaviorContextMagic::CalcCastMagicChance   combatbehaviormagic.cpp:302
namespace f4m_14115f580 {
class CombatController;
class CombatMagicCaster
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual bool CheckCast(CombatController* controller);       // slot 8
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

class CombatBehaviorContextMagic
{
public:
    bool CombatBehaviorContextMagic_CalcCastMagicChance() const;

    uint64_t unk00, unk08;
    CombatMagicCaster* caster;          // 0x10
};

// Asks the caster with the combat controller of the behavior that runs now.
bool CombatBehaviorContextMagic::CombatBehaviorContextMagic_CalcCastMagicChance() const
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->behavior->controller;
    return caster->CheckCast(controller);
}
}   // namespace f4m_14115f580

// @f4 0x14115f5b0
// CombatBehaviorContextMagic::CalcDualCastMagicChance   combatbehaviormagic.cpp:309
namespace f4m_14115f5c0 {
// Per-thread object holding the world state (TLS offset 0x8f0).  src: reasoned name
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// Scale applied to the sampled value.  src: reasoned name
extern "C" float DAT_143721da0;

// Virtual table of the first object.  src: reasoned name
struct FirstVtbl {
    void* pad000[0x16];                 // +0x00 .. +0xaf
    int (*isReady)(void* self);         // +0xb0
};

struct First {
    FirstVtbl* vtable;
};

// Virtual table of the second object.  src: reasoned name
struct SecondVtbl {
    void* pad000[8];                            // +0x00 .. +0x3f
    float (*sample)(void* self, void* context); // +0x40
};

struct Second {
    SecondVtbl* vtable;
};

// Object sampled by this function.  src: reasoned name
struct Sampler {
    First* first;       // +0
    char pad008[8];
    Second* second;     // +0x10
};

// Returns the scaled sample from the thread's world state.  src: reasoned name
float CombatBehaviorContextMagic_CalcDualCastMagicChance(Sampler* self)
{
    First* first = self->first;
    if (!first->vtable->isReady(first)) {
        float scale = DAT_143721da0;
        Second* second = self->second;
        void* world = CombatBehaviorController_pCurrentThread;
        void* holder = *(void**)((char*)world + 0x158);
        void* context = *(void**)((char*)holder + 0x68);
        return second->vtable->sample(second, context) * scale;
    }
    return 0.0f;
}
}   // namespace f4m_14115f5c0

// @f4 0x14115f880
// CombatBehaviorContextMagic::SaveGame   combatbehaviormagic.cpp:347
namespace f4m_14115f890 {
struct SaveStream;
struct SavedReference;
struct SavedPathA;
struct SavedPathB;

// Object with a numeric ID at virtual slot 22.
class IdentifiedObject
{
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual uint32_t GetID();
};

void BGSSaveGameBuffer_SaveDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t count, uint32_t flags);
void BGSSaveGameBuffer_SaveFormID(SaveStream* stream, SavedReference* reference, uint32_t flags);
void CombatObjectT_Save(SaveStream* stream, SavedPathA* path);
void CombatObjectT_Save_2(SaveStream* stream, SavedPathB* path);

struct PathSaveState
{
    IdentifiedObject* owner;
    SavedReference* reference;  // 0x08
    SavedPathA* firstPath;      // 0x10
    SavedPathB* secondPath;     // 0x18

    void CombatBehaviorContextMagic_SaveGame(SaveStream* stream);
};

void CombatStaticBlackboard_SaveGame(PathSaveState* state, SaveStream* stream);

// Writes the base state, the owner ID, the reference and both paths.
void PathSaveState::CombatBehaviorContextMagic_SaveGame(SaveStream* stream)
{
    CombatStaticBlackboard_SaveGame(this, stream);
    uint32_t ownerID = owner->GetID();
    BGSSaveGameBuffer_SaveDataEndian(stream, &ownerID, 4, 4, 0);
    BGSSaveGameBuffer_SaveFormID(stream, reference, 0);
    CombatObjectT_Save(stream, firstPath);
    CombatObjectT_Save_2(stream, secondPath);
}
}   // namespace f4m_14115f890

// @f4 0x14115fab0
// CombatBehaviorCastImmediateSpell::Enter   combatbehaviormagic.cpp:380
namespace f4m_14115fac0 {
class CombatController;

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    bool CheckRange() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic: the aim controller at 0x18)
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const throw();
    bool CastSpell(bool abImmediate) const throw();

    char cContextData[0x18];
    CombatProjectileAimController* pAimController;   // 0x18
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStackEntries
{
    unsigned int uiAllocSize;
    unsigned int uiPad04;
    union
    {
        CombatBehaviorStackEntry* pHeap;
        CombatBehaviorStackEntry kLocal[1];
    };

    const CombatBehaviorStackEntry* GetData() const { return (uiAllocSize & 0x80000000) ? kLocal : pHeap; }
};

struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    CombatBehaviorStackEntries kEntries;

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        return reinterpret_cast<T*>(pBuffer + kEntries.GetData()[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130, the tree context at 0x158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { unsigned int i = uiStackIndex; return pStack->GetContext<T>(i); }
    void SetFailed(bool abFailed) throw();
    void Ascend() throw();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
    char cThreadData2[0x158 - 0x134];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorCastImmediateSpell: its cast flag at 0x8)
class CombatBehaviorCastImmediateSpell
{
public:
    void Enter();

    char cBehaviorData[8];
    bool bDualCast;   // 0x08
};

// Casts the spell at once when the target is in range and the cast can start; else fails the behavior.
// src: PC_PDB_2019 0x14115fac0
void CombatBehaviorCastImmediateSpell::Enter()
{
    CombatBehaviorContextMagic* pContext = CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextMagic>();
    CombatProjectileAimController* pAimController = pContext->pAimController;
    if ((!pAimController || pAimController->CheckRange()) && pContext->CheckStartCast() && pContext->CastSpell(bDualCast))
        return;
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14115fac0

// @f4 0x14115fb70
// CombatBehaviorCastImmediateSpell::Update   combatbehaviormagic.cpp:397
namespace f4m_14115fb80 {
// CombatBehaviorThread and the small-array frame stack of the behaviour tree.
// src: PDB 1.10.155
struct CombatBehaviorThread;

struct CombatBehaviorStack
{
    unsigned __int8* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

struct CombatBehaviorObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;     // 0x08
        unsigned __int64 uiStackIndexAndPad;
    };
};

struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned __int8 InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame   // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    unsigned __int8 InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                       // 0x108
};

struct CombatController;

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned __int8 gapResourceAndThreadArrays[0x68];  // ResourceMap, ThreadArray, CurrentThreadStack, pDefaultThread
    CombatController* pCombatController;               // 0x68
};

struct CombatBehaviorThread   // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    unsigned int uiStackPosition;                  // 0x120
    unsigned int uiReserved;                       // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    unsigned __int8 gapAfterContext[0x158 - 0x138];
    CombatBehaviorController* pController;         // 0x158
};

// src: PDB 1.10.155
struct MagicCaster
{
    enum State
    {
        NO_SPELL = 0x0,
        REQUEST = 0x1,
        CHARGE = 0x2,
        CAST = 0x4,
        RELEASE = 0x5,
        FIND_TARGETS = 0x6,
        ERR_SPELL_DISABLED = 0x7,
        ERR_ALREADY_CASTING = 0x8,
        ERR_CANNOT_CAST = 0x9,
    };

    void* vftable;                    // 0x00
    BSTArrayHeapAllocator hSounds;    // 0x08
    BSTArrayBase hSoundsBase;         // 0x18
    unsigned int hDesiredTarget;      // 0x20
    unsigned int uiReserved;          // 0x24
    void* pCurrentSpell;              // 0x28  (MagicItem *)
    State eState;                     // 0x30
};

struct CombatMagicCaster;

// src: PDB 1.10.155 (entries of CombatMagicCaster's vtable up to CalcMagicHoldTime)
struct CombatMagicCasterVtbl
{
    void (__fastcall* Destroy)(CombatMagicCaster*);
    void (__fastcall* DeleteThis)(CombatMagicCaster*);
    unsigned int (__fastcall* GetObjectType)(CombatMagicCaster*);
    void (__fastcall* SaveGame)(CombatMagicCaster*, void*);
    void (__fastcall* LoadGame)(CombatMagicCaster*, void*);
    int (__fastcall* GetCategory)(CombatMagicCaster*);
    bool (__fastcall* CheckStartCast)(CombatMagicCaster*, const CombatController*);
    bool (__fastcall* CheckStopCast)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcCastMagicChance)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcMagicHoldTime)(CombatMagicCaster*, const CombatController*);
};

struct CombatMagicCaster   // src: PDB 1.10.155
{
    CombatMagicCasterVtbl* vftable;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155 (its bases are empty, so pMagicCaster is the first member)
struct CombatBehaviorContextMagic
{
    MagicCaster* pMagicCaster;                        // 0x00
    void* pMagic;                                     // 0x08  (MagicItem *)
    NiPointer<CombatMagicCaster> spCaster;            // 0x10
    NiPointer<void> spAimController;                  // 0x18
};

struct AITimer   // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 0x14115fb80
struct CombatBehaviorCastImmediateSpell
{
    void Update();

    AITimer HoldTimer;   // 0x00
    bool bDualCast;      // 0x08
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the running behaviour thread
extern float AITimer_fTimer;                                      // AITimer::fTimer
extern float DAT_143721d40;                                      // fCombatMagicProjectileFiringArc
extern const float DAT_142c4b1f4;                                // -FLT_MAX

void CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread);                             // CombatBehaviorThread::Ascend
void CombatBehaviorThread_SetFailed(CombatBehaviorThread* pThread, bool bFailed);               // CombatBehaviorThread::SetFailed
void CombatBehaviorContextMagic_ReadyCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReadyCast
void CombatBehaviorContextMagic_ReleaseCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReleaseCast
void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::StopCast
bool CombatBehaviorContextMagic_CheckDetection(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::CheckDetection
bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fFiringArc);    // CombatBehaviorContextMagic::CheckAim

// src: PC_PDB_2019 0x14115fb80
void CombatBehaviorCastImmediateSpell::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
    CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
        pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

    if (!(HoldTimer.fTargetTime > DAT_142c4b1f4))
    {
        MagicCaster::State eState = pContext->pMagicCaster->eState;
        if (eState == (MagicCaster::CHARGE | MagicCaster::REQUEST))
        {
            CombatBehaviorContextMagic_ReadyCast(pContext);

            CombatMagicCaster* pCaster = pContext->spCaster.m_pObject;
            const CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            float fHoldTime = pCaster->vftable->CalcMagicHoldTime(pCaster, pCombatController);

            HoldTimer.fStartTime = AITimer_fTimer;
            HoldTimer.fTargetTime = fHoldTime;
        }
        else if (eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
    }
    else if (AITimer_fTimer - HoldTimer.fStartTime >= HoldTimer.fTargetTime)
    {
        if (pContext->pMagicCaster->eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorThread_SetFailed(pThread, true);
            CombatBehaviorThread_Ascend(pThread);
        }
        else if (CombatBehaviorContextMagic_CheckDetection(pContext) && CombatBehaviorContextMagic_CheckAim(pContext, DAT_143721d40))
        {
            CombatBehaviorContextMagic_ReleaseCast(pContext);
            HoldTimer.fStartTime = -FLT_MAX;
            HoldTimer.fTargetTime = -FLT_MAX;
        }
        else
        {
            float fCurrentTime = AITimer_fTimer;
            HoldTimer.fTargetTime = 0.25f;
            HoldTimer.fStartTime = fCurrentTime;
        }
    }
}
}   // namespace f4m_14115fb80

// @f4 0x14115fd40
// CombatBehaviorCastImmediateSpell::SaveGame   combatbehaviormagic.cpp:442
namespace f4m_14115fd50 {
// The source object whose byte value is appended.  src: reasoned name
struct Source {
    char pad00[8];
    uint8_t value;        // +0x08
};

// A growable array of bytes.  src: reasoned name
struct ByteArray {
    char pad00[8];
    uint8_t* data;        // +0x08
    uint32_t capacity;    // +0x10
    uint32_t count;       // +0x14
};

extern "C" void AITimer_SaveGame(Source* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(ByteArray* array, uint32_t count);

// Appends the source's byte value to the array, growing it when full.
// src: reasoned name
void CombatBehaviorCastImmediateSpell_SaveGame(Source* self, ByteArray* array)
{
    AITimer_SaveGame(self);

    uint8_t value = self->value;
    uint32_t newCount = array->count + 1;

    if (newCount > array->capacity)
        BGSSaveGameBuffer_ExpandBuffer(array, newCount);

    array->data[array->count] = value;
    array->count = newCount;
}
}   // namespace f4m_14115fd50

// @f4 0x14115fda0
// CombatBehaviorCastImmediateSpell::LoadGame   combatbehaviormagic.cpp:452
namespace f4m_14115fdb0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastImmediateSpell_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_14115fdb0

// @f4 0x14115fde0
// CombatBehaviorCastConcentrationSpell::Enter   combatbehaviormagic.cpp:476
namespace f4m_14115fdf0 {
// The per-thread holder whose indexed entry is inspected here (TLS offset 0x8f0).
// src: reasoned name
struct TlsHolder;

// The resolved display object.  src: reasoned name
struct DisplayObject {
    uint8_t pad000[0x18];
    void* m_pLinked;            // 0x18
};

// The container that owns the indexed entry table.  src: reasoned name
struct EntryContainer {
    uint8_t* m_pBase;           // 0x00
    uint8_t pad008[0x8];
    uint32_t m_uiFlags;         // 0x10
    uint8_t pad014[0x4];
    void* m_pInline;            // 0x18
};

// One entry of the container's index table: the byte offset of the object.
struct Entry {
    uint8_t pad000[0x8];
    uint32_t m_uiOffset;        // 0x08
    uint8_t pad00c[0x4];
};

struct TlsHolder {
    uint8_t pad000[0x128];
    EntryContainer* m_pContainer;   // 0x128
    uint32_t m_uiIndex;             // 0x130
};

// The two-value result written on success.  src: reasoned name
struct PointResult {
    float m_fX;                 // 0x00
    float m_fY;                 // 0x04
    uint8_t m_bMode;            // 0x08
};

// Threshold and result constants.  src: reasoned name
extern "C" float DAT_143721d40;
extern "C" float AITimer_fTimer;

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
extern "C" __declspec(thread) TlsHolder* CombatBehaviorController_pCurrentThread;

extern "C" bool CombatProjectileAimController_CheckRange(void* linked);
extern "C" bool CombatBehaviorContextMagic_CheckStartCast(DisplayObject* object);
extern "C" bool CombatBehaviorContextMagic_CheckDetection(DisplayObject* object);
extern "C" bool CombatBehaviorContextMagic_CheckAim(DisplayObject* object, float limit);
extern "C" bool CombatBehaviorContextMagic_CastSpell(DisplayObject* object, uint8_t mode);
extern "C" void CombatBehaviorThread_SetFailed(TlsHolder* holder, bool flag);
extern "C" void CombatBehaviorThread_Ascend(TlsHolder* holder);

// Resolves the current entry and writes its position when it is displayable.
// src: reasoned name
void CombatBehaviorCastConcentrationSpell_Enter(PointResult* result)
{
    TlsHolder* holder = CombatBehaviorController_pCurrentThread;
    EntryContainer* container = holder->m_pContainer;
    Entry* pEntries = (container->m_uiFlags & 0x80000000) ? (Entry*)&container->m_pInline : (Entry*)container->m_pInline;
    DisplayObject* object = (DisplayObject*)(holder->m_pContainer->m_pBase + pEntries[holder->m_uiIndex].m_uiOffset);

    if ((object->m_pLinked == 0 || CombatProjectileAimController_CheckRange(object->m_pLinked))
        && CombatBehaviorContextMagic_CheckStartCast(object)
        && CombatBehaviorContextMagic_CheckDetection(object)
        && CombatBehaviorContextMagic_CheckAim(object, DAT_143721d40)
        && CombatBehaviorContextMagic_CastSpell(object, result->m_bMode))
    {
        result->m_fX = AITimer_fTimer;
        result->m_fY = 1.0f;
    }
    else
    {
        TlsHolder* current = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(current, 1);
        CombatBehaviorThread_Ascend(current);
    }
}
}   // namespace f4m_14115fdf0

// @f4 0x14115fed0
// CombatBehaviorCastConcentrationSpell::Update   combatbehaviormagic.cpp:496
namespace f4m_14115fee0 {
// CombatBehaviorCastConcentrationSpell::Update  // src: PC_PDB_2019 0x14115fee0
// A concentration spell that is already casting is stopped and the behaviour thread
// leaves the context when the caster is done, the target is out of range or out of the
// firing arc; otherwise the check timer is restarted.

struct CombatController;
struct CombatProjectileAimController;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;   // 0x00
    float fTargetTime;  // 0x04
};

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// Combat caster state; 0 = the caster holds no spell.  // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char pad00[0x30];
    int eState;  // 0x30
};

// src: PDB 1.10.155 (CombatMagicCaster_vtbl)
struct CombatMagicCaster
{
    virtual void Destructor();                                              // 0x00
    virtual void DeleteThis();                                              // 0x08
    virtual unsigned int GetObjectType();                                   // 0x10
    virtual void SaveGame(void* pBuffer);                                   // 0x18
    virtual void LoadGame(void* pBuffer);                                   // 0x20
    virtual int GetCategory();                                              // 0x28
    virtual bool CheckStartCast(const CombatController* pCombatController); // 0x30
    virtual bool CheckStopCast(const CombatController* pCombatController);  // 0x38
};

// src: PDB 1.10.155
struct CombatBehaviorContextMagic
{
    ActorMagicCaster* pMagicCaster;                            // 0x00
    void* pMagic;                                              // 0x08
    NiPointer<CombatMagicCaster> spCaster;                     // 0x10
    NiPointer<CombatProjectileAimController> spAimController;  // 0x18
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;      // 0x00
    unsigned int uiBufferSize;   // 0x08
    unsigned int uiSize;         // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorObjectPtr
{
    struct CombatBehaviorThread* pThread;  // 0x00
    unsigned int uiStackIndex;             // 0x08
};

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;   // 0x00
    unsigned int uiOffset;  // 0x08
    unsigned int uiPad;     // 0x0c
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;  // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                       // 0x108
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;  // 0x68

    CombatController* GetCombatController() const { return pCombatController; }
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                      // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;  // 0x010
    unsigned int uiStackPosition;                   // 0x120
    unsigned int uiReserved;                        // 0x124
    CombatBehaviorObjectPtr ContextPtr;             // 0x128
    const void* pCurrentNode;                       // 0x138
    const void* pPreviousNode;                      // 0x140
    int eStatus;                                    // 0x148
    int eState;                                     // 0x14c
    int Flags;                                      // 0x150
    unsigned int uiThreadID;                        // 0x154
    CombatBehaviorController* pController;          // 0x158
};

// src: PC_PDB_2019 0x14115fee0
struct CombatBehaviorCastConcentrationSpell
{
    AITimer CheckCastTimer;  // 0x00
    bool bDualCast;          // 0x08

    void Update();
};

extern float AITimer_fTimer;  // AITimer::fTimer  // src: PDB 1.10.155
extern float DAT_143721d40;  // fCombatMagicProjectileFiringArc, 30 degrees  // src: PDB 1.10.155
extern float DAT_143721e00;  // fCombatMagicConcentrationFiringArcMult, 1.5  // src: PDB 1.10.155

// behaviour thread of the calling thread  // src: reasoned
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CombatProjectileAimController::CheckRange  // src: PDB 1.10.155
extern "C" bool CombatProjectileAimController_CheckRange(CombatProjectileAimController* pAimController);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread);
// CombatBehaviorContextMagic::StopCast  // src: PDB 1.10.155
extern "C" void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);
// CombatBehaviorContextMagic::CheckAim  // src: PDB 1.10.155
extern "C" bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fArc);

// src: PC_PDB_2019 0x14115fee0
void CombatBehaviorCastConcentrationSpell::Update()
{
    if ( AITimer_fTimer - CheckCastTimer.fStartTime >= CheckCastTimer.fTargetTime )
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* pFrames =
            pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
                : reinterpret_cast<CombatBehaviorStackFrame*>(
                      pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
        CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
            pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

        if ( pContext->pMagicCaster->eState == 0
             || pContext->spCaster.m_pObject->CheckStopCast(pThread->pController->GetCombatController())
             || (pContext->spAimController.m_pObject != NULL
                 && !CombatProjectileAimController_CheckRange(pContext->spAimController.m_pObject))
             || !CombatBehaviorContextMagic_CheckAim(pContext, DAT_143721d40 * DAT_143721e00) )
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }

        float fTimerNow = AITimer_fTimer;
        CheckCastTimer.fTargetTime = 0.25f;
        CheckCastTimer.fStartTime = fTimerNow;
    }
}
}   // namespace f4m_14115fee0

// @f4 0x141160040
// CombatBehaviorCastConcentrationSpell::SaveGame   combatbehaviormagic.cpp:523
namespace f4m_141160050 {
// Growable byte buffer that values are appended to.
struct WriteBuffer
{
    void* owner;        // 0x00
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14

    void Write(uint8_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(WriteBuffer* buffer, uint32_t newCapacity);

inline void WriteBuffer::Write(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    data[size] = value;
    size = newSize;
}

struct SavedRecord
{
    void* vtable;    // 0x00
    uint8_t value;   // 0x08

    void CombatBehaviorCastConcentrationSpell_SaveGame(WriteBuffer* buffer);
};

void AITimer_SaveGame(SavedRecord* record, WriteBuffer* buffer);

// Writes the base record, then appends the one-byte value.
void SavedRecord::CombatBehaviorCastConcentrationSpell_SaveGame(WriteBuffer* buffer)
{
    AITimer_SaveGame(this, buffer);
    buffer->Write(value);
}
}   // namespace f4m_141160050

// @f4 0x1411600a0
// CombatBehaviorCastConcentrationSpell::LoadGame   combatbehaviormagic.cpp:533
namespace f4m_1411600b0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastConcentrationSpell_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_1411600b0

// @f4 0x141161220
// <lambda_14e183bb93086cf8079ed4318bee2428>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141161230 {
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
bool lambda_14e183bb_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141161230

// @f4 0x1411612a0
// <lambda_3013e347a258a046719787041e501acb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411612b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3013e347_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411612b0

// @f4 0x141161320
// <lambda_877a01e6c80f66ed176beaeca6907bcb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141161330 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_877a01e6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141161330

// @f4 0x1411613b0
// <lambda_3ff2979185baaa1d2bc2d42dee49ee37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411613c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3ff29791_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411613c0

// @f4 0x1411613d0
// <lambda_3ff2979185baaa1d2bc2d42dee49ee37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411613e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_3ff29791(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411613e0

// @f4 0x141161420
// <lambda_bb457d993c3733ec3aada70a1e70c897>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141161430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb457d99_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141161430

// @f4 0x141161470
// <lambda_bb457d993c3733ec3aada70a1e70c897>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141161480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb457d99(ManagedObject* const& object)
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
}   // namespace f4m_141161480

// @f4 0x1411614d0
// <lambda_50634135e113d68ccce77dee5da6b754>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411614e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50634135_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411614e0

// @f4 0x141161520
// <lambda_50634135e113d68ccce77dee5da6b754>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141161530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50634135(ManagedObject* const& object)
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
}   // namespace f4m_141161530

// @f4 0x141161750
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const> >::operator<CombatInventoryItem    combatbehaviorexpression.h:63
namespace f4m_141161760 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x141161760
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace f4m_141161760

// @f4 0x1411617b0
// CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const>::operator<CombatInventoryItem *> CombatInventoryItem *   combatbehaviorexpression.h:144
namespace f4m_1411617c0 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x1411617c0
template <>
template <>
EquipItemFunc::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace f4m_1411617c0

// @f4 0x141161810
// CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl CombatBehaviorContextMagic::*)(void)cons   combatbehaviorexpression.h:63
namespace f4m_141161820 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x141161820
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace f4m_141161820

// @f4 0x141161870
// CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl CombatBehaviorContextMagic::*)(void)const> > >::operator<bool> bo   combatbehaviorexpression.h:99
namespace f4m_141161880 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

// src: PC_PDB_2019 0x141161880
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> >::operator bool() const;
}   // namespace f4m_141161880

// @f4 0x141161a20
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,enum MagicSystem::CastingType (__cdecl CombatBehaviorContextMagic::*)(void)c   combatbehaviortree.inl:86
namespace f4m_141161a30 {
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
extern char DAT_142d71338;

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
        memory->vtable = &DAT_142d71338;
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
}   // namespace f4m_141161a30

// @f4 0x141161b10
// CombatBehaviorTree::AddValueNodeT<unsigned int,enum MagicSystem::CastingType>   combatbehaviortree.inl:86
namespace f4m_141161b20 {
// CombatBehaviorTreeNode base (8 bytes: vftable pointer) // src: PDB 1.10.155
// The allocated block is 0x38 bytes: node at offset 0, then a second struct at offset 0x8
// with vtable slot at +0x28 (offset 0x28 from node base = offset 0x20 from second struct)
// and value at +0x30 (offset 0x28 from second struct)
struct CombatBehaviorTreeNode {
    void* vftable;
};

// CombatBehaviorTree::TreeBuilder // src: PDB 1.10.155
struct TreeBuilder;

// --- Forward declarations ---

extern const char DAT_142d0bf80[];
extern const unsigned char DAT_142d71398[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(char* pInitialized, uint32_t* puiinitFence);
void* MemoryManager_Allocate(void* pBuffer, uint32_t size, uint32_t alignment, bool zeroInit);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* thisptr);
BSFixedString* BSFixedString_ctor(BSFixedString* thisptr, const char* apName);
void BSFixedString_dtor(BSFixedString* thisptr);
BSFixedString* BSFixedString_op_assign(BSFixedString* thisptr, const BSFixedString* src);
void BSsprintf(char* buf, uint32_t bufSize, const char* fmt, ...);
void CombatBehaviorTree_AddNode(TreeBuilder* builder, const char* name, CombatBehaviorTreeNode* node);

// CombatBehaviorTree::AddValueNodeT<unsigned int,enum MagicSystem::CastingType> // src: PDB 1.10.155
TreeBuilder* CombatBehaviorTree_AddValueNodeT_2(TreeBuilder* result, const char* apName, uint32_t* arValue, const unsigned char* apNode)
{
    CombatBehaviorTreeNode* node;
    char pname[272];

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    }

    void* pAlloc = MemoryManager_Allocate((void*)&DAT_1438cc980, 0x38, 0, false);
    node = (CombatBehaviorTreeNode*)pAlloc;

    if (pAlloc != nullptr) {
        CombatBehaviorTreeNode_ctor(node);
        *(const unsigned char**)((char*)node + 0x28) = apNode;
        node->vftable = (void*)&DAT_142d71398;
        *(uint32_t*)((char*)node + 0x30) = *arValue;
    } else {
        node = nullptr;
    }

    BSFixedString v13;
    BSFixedString* pStr = BSFixedString_ctor(&v13, apName);
    BSFixedString_op_assign((BSFixedString*)((char*)apNode + 8), pStr);
    BSFixedString_dtor(&v13);

    BSsprintf(pname, 0x104, DAT_142d0bf80, apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace f4m_141161b20

// @f4 0x141161da0
// CombatBehaviorStack::Allocate<CombatBehaviorContextMagic>   combatbehaviorstack.inl:74
namespace f4m_141161db0 {
struct PayloadLayout
{
    void* fields;
    uint64_t field08;
    uint32_t fieldCount;
    uint32_t field14;
    uint32_t payloadSize;
};

struct Entry
{
    uint64_t field00;
    uint64_t field08;
    void* owner;
    void* next;
};

struct EntryArena;
struct EntryHandle
{
    EntryArena* arena;
    uint32_t offset;
};

struct EntryArena
{
    uint8_t* storage;
    uint32_t capacity;
    uint32_t used;

    EntryHandle CombatBehaviorStack_Allocate_2();
};

const PayloadLayout* BSTSingletonImplicit_QInstance();
void CombatBehaviorStack_CheckBuffer(EntryArena* arena, uint32_t capacity);
void CombatStaticBlackboard_ctor(Entry* entry);

inline uint32_t AlignToWord(uint32_t size)
{
    return (size + 3) & ~3u;
}

EntryHandle EntryArena::CombatBehaviorStack_Allocate_2()
{
    const uint32_t payloadSize = AlignToWord(BSTSingletonImplicit_QInstance()->payloadSize);
    const uint32_t newSize = used + AlignToWord(sizeof(Entry) + payloadSize);
    CombatBehaviorStack_CheckBuffer(this, newSize);

    const uint32_t offset = used;
    used = newSize;
    EntryHandle handle = { this, offset };

    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(storage) + offset);
    if (entry)
    {
        CombatStaticBlackboard_ctor(entry);
        entry->owner = 0;
        entry->next = 0;
    }
    return handle;
}
}   // namespace f4m_141161db0

// @f4 0x141161e10
// CombatBehaviorStack::Allocate<CombatBehaviorContextMagic,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEqui   combatbehaviorstack.inl:86
namespace f4m_141161e20 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_3(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextMagic_ctor_2(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_3(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextMagic_ctor_2(ptr, *res);
    }
    return r;
}
}   // namespace f4m_141161e20

// @f4 0x141162330
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_e857d47e3fb7b7f719d709f13b01afab> >   bstarray.h:712
namespace f4m_141162340 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141162340

// @f4 0x1411623b0
// BGSEquipSlot::ForEachBaseSlot<<lambda_5aee167e9cbf1ef06527c3325c8d300a>,<lambda_a905c00a712e84709c8cc4879fce312c> >   bgsequipslot.h:126
namespace f4m_1411623c0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1411623c0

// @f4 0x141162650
// CombatBehaviorContext<CombatBehaviorContextMagic>::CombatBehaviorContext<CombatBehaviorContextMagic>
namespace f4m_141162660 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141162660

// @f4 0x1411626e0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>
namespace f4m_1411626f0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1411626f0

// @f4 0x141162a00
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,   combatblackboard.inl:580
namespace f4m_141162a10 {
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

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor(LayoutData20* object)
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
}   // namespace f4m_141162a10

// @f4 0x141162af0
// CombatBehaviorTreeMagic::CombatBehaviorTreeMagic   combatbehaviormagic.cpp:43
namespace f4m_141162b00 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const DAT_142d70dc8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Magic": constructor of CombatBehaviorTreeMagic
CombatBehaviorTreeMagic* ConstructCombatBehaviorTreeMagic(CombatBehaviorTreeMagic* tree)
{
    CombatBehaviorTree_ctor(tree, "Magic");
    tree->vtable = DAT_142d70dc8;
    return tree;
}
}   // namespace f4m_141162b00

// @f4 0x141162b30
// CombatBehaviorContext<CombatBehaviorContextMagic>::~CombatBehaviorContext<CombatBehaviorContextMagic>
namespace f4m_141162b40 {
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
}   // namespace f4m_141162b40

// @f4 0x141162b90
// CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextMagic,CombatBehaviorContextBase>
namespace f4m_141162ba0 {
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
}   // namespace f4m_141162ba0

// @f4 0x141163330
// CombatBehaviorContext<CombatBehaviorContextMagic>::Abort   combatbehaviorcontext.inl:23
namespace f4m_141163340 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_Abort();
    void CombatBehaviorContext_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_Fail();
}
}   // namespace f4m_141163340

// @f4 0x141163480
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat   combatbehaviortreenode.inl:214
namespace f4m_141163490 {
struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;

struct TraversalState
{
    uint8_t traversalData[0x148];
    uint32_t skipChildren;
};

void CombatBehaviorThread_Ascend(TraversalState* traversal);
void CombatBehaviorThread_Descend(TraversalState* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void CombatBehaviorTreeConditionalNode_Enter(TraversalState* traversal);
};

void TraversalVisitor::CombatBehaviorTreeConditionalNode_Enter(TraversalState* traversal)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return CombatBehaviorThread_Descend(traversal, 0);

    if (skipChildren)
        traversal->skipChildren = 1;
    return CombatBehaviorThread_Ascend(traversal);
}
}   // namespace f4m_141163490

// @f4 0x141163960
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141163970 {
struct SpellCastState {
    unsigned char castingData[0x30];
    unsigned active;
};
struct SpellContext {
    SpellCastState* cast;
};
extern void CombatBehaviorContextMagic_StopCast(SpellContext*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorCastConcentrationSpell {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141163970
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    SpellContext* context = reinterpret_cast<SpellContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->cast->active)
        CombatBehaviorContextMagic_StopCast(context);
    apThread->stack.uiSize -= sizeof(CombatBehaviorCastConcentrationSpell);
}
}   // namespace f4m_141163970

// @f4 0x1411639d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411639e0 {
struct CombatAction
{
    uint64_t actionData[6];
    uint32_t activeCount;
};

struct CombatSpellRecord
{
    CombatAction* action;
};

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    const RecordEntry* Entries() const
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint64_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContextMagic_StopCast(CombatSpellRecord* spell);

struct TraversalState
{
    void* data;
    uint32_t depth;
    uint32_t byteOffset;
};

struct ImmediateSpellBehavior
{
    void CombatBehaviorTreeNodeObjectBase_Exit(TraversalState& traversal);
};

void ImmediateSpellBehavior::CombatBehaviorTreeNodeObjectBase_Exit(TraversalState& traversal)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    const uint64_t index = cursor->index;
    CombatSpellRecord* spell = reinterpret_cast<CombatSpellRecord*>(
        storage->data + storage->Entries()[static_cast<uint32_t>(index)].offset);
    if (spell->action->activeCount != 0)
        CombatBehaviorContextMagic_StopCast(spell);

    traversal.byteOffset -= 12;
}
}   // namespace f4m_1411639e0

// @f4 0x141163fb0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,enum MagicSystem::CastingType (__cdecl CombatBehaviorContextMagic::*)(void)const>   combatbehaviortreenode.h:283
namespace f4m_141163fc0 {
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
struct MagicSystem { public: enum CastingType { kCastingType }; };
class CombatBehaviorContextMagic {};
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
// src: PC_PDB_2019 0x141163fc0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextMagic>()->*Value.Expression.Function)();
}
}   // namespace f4m_141163fc0

// @f4 0x1411640f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141164100 {
struct CombatController;

// The state of the concentration-spell behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorCastConcentrationSpell {
    CombatBehaviorCastConcentrationSpell() : unk00(-FLT_MAX), unk04(-FLT_MAX), unk08(false) {}

    void AITimer_LoadGame(CombatController* controller);

    float unk00;
    float unk04;
    bool unk08;
};

void BGSLoadGameBuffer_LoadDataEndian(CombatController* controller, bool* flag, uint32_t unknown1, uint32_t unknown2);

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    // Makes room for one more object on the stack and returns where it goes.
    template <class Type>
    Type* Push()
    {
        uint32_t newSize = size + sizeof(Type);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<Type*>(buffer + offset);
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

struct CombatBehaviorTreeNodeObject {
    void CombatBehaviorTreeNodeObjectBase_LoadGame(CombatBehaviorThread* thread, CombatController* controller);
};

// Enters the node: builds the behavior object on the thread's stack, then starts the current object and reports
// its flag to the controller.
void CombatBehaviorTreeNodeObject::CombatBehaviorTreeNodeObjectBase_LoadGame(CombatBehaviorThread* thread, CombatController* controller)
{
    new (thread->Push<CombatBehaviorCastConcentrationSpell>()) CombatBehaviorCastConcentrationSpell;

    CombatBehaviorCastConcentrationSpell* object =
        reinterpret_cast<CombatBehaviorCastConcentrationSpell*>(thread->buffer + thread->current);
    object->AITimer_LoadGame(controller);
    BGSLoadGameBuffer_LoadDataEndian(controller, &object->unk08, 1, 1);
}
}   // namespace f4m_141164100

// @f4 0x141164170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141164180 {
struct ScriptStack;
void CombatBehaviorStack_CheckBuffer(ScriptStack* stack, uint32_t size);

struct StackBounds {
    __forceinline StackBounds() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f), valid(false) {}

    float minimum;
    float maximum;
    bool valid;
};

struct ScriptStack {
    uint8_t* base;
    uint32_t unk08;
    uint32_t top;
    uint8_t unk10[0x110];
    uint32_t frameOffset;
};

struct StackFrame;
struct ScriptArgs;
void AITimer_LoadGame(StackFrame* frame, ScriptArgs* args);
void BGSLoadGameBuffer_LoadDataEndian(ScriptArgs* args, void* data, uint32_t a, uint32_t b);

struct BoundsPusher {
    void CombatBehaviorTreeNodeObjectBase_LoadGame_2(ScriptStack* stack, ScriptArgs* args);
};

// Pushes empty bounds and binds the arguments to the current frame.
void BoundsPusher::CombatBehaviorTreeNodeObjectBase_LoadGame_2(ScriptStack* stack, ScriptArgs* args) {
    uint32_t newTop = stack->top + sizeof(StackBounds);
    CombatBehaviorStack_CheckBuffer(stack, newTop);
    uint32_t offset = stack->top;
    stack->top = newTop;
    new (stack->base + offset) StackBounds();
    StackFrame* frame = reinterpret_cast<StackFrame*>(stack->base + stack->frameOffset);
    AITimer_LoadGame(frame, args);
    BGSLoadGameBuffer_LoadDataEndian(args, reinterpret_cast<uint8_t*>(frame) + 8, 1, 1);
}
}   // namespace f4m_141164180

// @f4 0x141164220
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141164230 {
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
}   // namespace f4m_141164230

// @f4 0x141164470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141164480 {
struct ByteBuffer;
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t size);

struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct SavedField {
    uint64_t unk00;
    uint8_t value;
};

void AITimer_SaveGame(SavedField* field, ByteBuffer* buffer);

struct SavedRecord {
    uint8_t* base;
    uint8_t unk008[0x118];
    uint32_t fieldOffset;
};

// Writes the record's field header, then its one-byte value.
void CombatBehaviorTreeNodeObjectBase_SaveGame(void* unused, SavedRecord* record, ByteBuffer* buffer) {
    SavedField* field = reinterpret_cast<SavedField*>(record->base + record->fieldOffset);
    AITimer_SaveGame(field, buffer);
    uint8_t value = field->value;
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}
}   // namespace f4m_141164480

// @f4 0x1411644d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411644e0 {
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
    AITimer_SaveGame((static_cast<uint64_t>(value151) + value241), arg3);
    const uint8_t value381 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(value151) + value241) + 0x8);
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value421 + 1) <= value471)) {
        BGSSaveGameBuffer_ExpandBuffer(arg3, (value421 + 1));
    }
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value621) + value651) = static_cast<uint8_t>(static_cast<uint32_t>(value381));
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value421 + 1);
    return value651;
}
}   // namespace f4m_1411644e0

// @f4 0x142abe230
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abe240 {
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
}   // namespace f4m_142abe240

// @f4 0x142abe260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abe270 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abe270

// @f4 0x142abe270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abe280 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abe280

// @f4 0x142abe280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abe290 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abe290

// @f4 0x142abe290
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abe2a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abe2a0

// @f4 0x142abe2a0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142abe2b0 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142abe2b0

// @f4 0x142abe2f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abe300 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abe300

// @f4 0x142abe300
// `dynamic initializer for 'MagicTree''   combatbehaviormagic.cpp:83
namespace f4m_142abe310 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMagic MagicTree_f;
// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const DAT_142d70dc8[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_MagicTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Magic": dynamic initializer of the global CombatBehaviorTreeMagic
void InitCombatBehaviorTreeMagic()
{
    CombatBehaviorTree_ctor(&MagicTree_f, "Magic");
    MagicTree_f.vtable = DAT_142d70dc8;
    atexit_f(destroy_MagicTree);
}
}   // namespace f4m_142abe310

// @f4 0x142abe340
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abe350 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abe350

// @f4 0x142abe360
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abe370 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abe370

// @f4 0x142abe380
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abe390 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abe390

// @f4 0x142abe3a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abe3b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abe3b0

// @f4 0x142abe3c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abe3d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9954;
extern float DAT_145ad9958;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9954 = fBS2HkScaleSC_f;
	DAT_145ad9958 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abe3d0

// @f4 0x142abe3f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abe400 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9944;
extern float DAT_145ad9948;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9944 = fHk2BSScaleSC;
	DAT_145ad9948 = fHk2BSScaleSC;
}
}   // namespace f4m_142abe400

// @f4 0x142bec900
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bec910 {
// A slot in the global registration table: an object pointer plus bookkeeping.
struct TableEntry {
    void* obj;
    uint64_t unk08;
};

// Registered objects carry an atomic reference count and a virtual table.
struct RegisteredObject {
    virtual void unk00();
    virtual void onReleased();
    long refcount;
};

extern char DAT_1458cd038;

// Walks the registration table backwards, releasing every live entry.
void destroy_HandleEntries() {
    int i = 0x1fffff;
    TableEntry* cursor = reinterpret_cast<TableEntry*>(&DAT_1458cd038);
    for (; i >= 0; --i) {
        TableEntry* entry = --cursor;
        RegisteredObject* object = reinterpret_cast<RegisteredObject*>(entry->obj);
        if (object) {
            if ((_InterlockedDecrement(&object->refcount) & 0x3ff) == 0)
                object->onReleased();
        }
    }
}
}   // namespace f4m_142bec910

// @f4 0x142bec960
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bec970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bec970

// @f4 0x142bec970
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bec980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bec980

// @f4 0x142bec980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bec990

// @f4 0x142bec990
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bec9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437df100;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437df100); }
}   // namespace f4m_142bec9a0

// @f4 0x142bec9a0
// `dynamic atexit destructor for 'MagicTree''
namespace f4m_142bec9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_MagicTree_2() { CombatBehaviorTree_dtor(&MagicTree_f); }
}   // namespace f4m_142bec9b0
