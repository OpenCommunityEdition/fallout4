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

// @f4 0x1411619e0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,enum MagicSystem::CastingType (__cdecl CombatBehaviorContextMagic::*)(void)const> > >   combatbehaviortree.h:72
namespace f4m_1411619f0 {
struct FUN_1411619f0_Object;

void CombatBehaviorTree_AddValueNodeT(FUN_1411619f0_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
FUN_1411619f0_Object* CombatBehaviorTree_AddValueNode(FUN_1411619f0_Object* object)
{
    CombatBehaviorTree_AddValueNodeT(object);
    return object;
}
}   // namespace f4m_1411619f0

// @f4 0x141161a00
// CombatBehaviorTree::AddValueNode<enum MagicSystem::CastingType>   combatbehaviortree.h:72
namespace f4m_141161a10 {
void CombatBehaviorTree_AddValueNodeT_2(void* apThis);

void* CombatBehaviorTree_AddValueNode_2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_2(apThis);
	return apThis;
}
}   // namespace f4m_141161a10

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

// @f4 0x141161c00
// CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>   combatbehaviorstack.inl:74
namespace f4m_141161c10 {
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

// A behavior that casts a concentration spell.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastConcentrationSpell {
public:
    CombatBehaviorCastConcentrationSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastConcentrationSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastConcentrationSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastConcentrationSpell;
    return object;
}
}   // namespace f4m_141161c10

// @f4 0x141161c60
// CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell,bool>   combatbehaviorstack.inl:86
namespace f4m_141161c70 {
// Allocates a concentration-spell casting behavior on a combat behavior stack: the stack's buffer is made big enough,
// the new object's position is taken and the size advanced, the behavior is built in place (its cast timer unset, the
// dual-cast flag from the argument), and a pointer object (stack and position) is returned.
// Names from the PDB (src: PDB 1.10.155): CombatBehaviorStack with Allocate, CheckBuffer (in a comment), pBuffer,
// uiBufferSize and uiSize, its ObjectPtr with pStack, uiPosition and QPosition, CombatBehaviorCastConcentrationSpell
// with CheckCastTimer and bDualCast, AITimer with its members. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (members and constructor)
class CombatBehaviorCastConcentrationSpell
{
public:
    CombatBehaviorCastConcentrationSpell(bool dualCast) : bDualCast(dualCast) {}

    AITimer CheckCastTimer;
    bool    bDualCast;
};

// src: PDB 1.10.155 (class, members and methods)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        uint32_t QPosition() const { return uiPosition; }

        const CombatBehaviorStack* pStack;
        uint32_t                   uiPosition;
    };

    template <class T, class Data1>
    ObjectPtr Allocate(const Data1& data1);

    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // CheckBuffer (src: PDB 1.10.155)

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell, bool>(
    const bool& data1)
{
    uint32_t newSize = uiSize + sizeof(CombatBehaviorCastConcentrationSpell);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object(this, uiSize);
    uiSize = newSize;
    new (pBuffer + object.QPosition()) CombatBehaviorCastConcentrationSpell(data1);
    return object;
}
}   // namespace f4m_141161c70

// @f4 0x141161cd0
// CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>   combatbehaviorstack.inl:74
namespace f4m_141161ce0 {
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

// A behavior that casts a spell at once.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastImmediateSpell {
public:
    CombatBehaviorCastImmediateSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastImmediateSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastImmediateSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastImmediateSpell;
    return object;
}
}   // namespace f4m_141161ce0

// @f4 0x141161d30
// CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell,bool>   combatbehaviorstack.inl:86
namespace f4m_141161d40 {
struct BehaviorBuffer;

struct SampleHandle
{
    BehaviorBuffer* buffer;
    uint32_t offset;
};

struct SampleState
{
    float minimum;
    float maximum;
    uint8_t mode;

    explicit SampleState(uint8_t sampleMode)
        : minimum(-FLT_MAX), maximum(-FLT_MAX), mode(sampleMode) {}
};

struct BehaviorBuffer
{
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;

    SampleHandle CombatBehaviorStack_Allocate(const uint8_t& mode);
};

void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t requiredCapacity);

SampleHandle BehaviorBuffer::CombatBehaviorStack_Allocate(const uint8_t& mode)
{
    const uint32_t newSize = size + sizeof(SampleState);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = size;
    SampleHandle result = { this, offset };
    size = newSize;
    new (bytes + offset) SampleState(mode);
    return result;
}
}   // namespace f4m_141161d40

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

// @f4 0x141161ed0
// CombatBehaviorStack::Allocate<CombatBehaviorPrepareDualCast>   combatbehaviorstack.inl:74
namespace f4m_141161ee0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_4(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_141161ee0

// @f4 0x141161f20
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdec   combatbehaviortree.inl:178
namespace f4m_141161f30 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d713f8[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = DAT_142d713f8;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_141161f30

// @f4 0x141161fc0
// CombatBehaviorTree::CreateContext<CombatBehaviorContextMagic,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehavior   combatbehaviortree.inl:195
namespace f4m_141161fd0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70fd8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d70fd8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141161fd0

// @f4 0x141162070
// CombatBehaviorTree::CreateObject<CombatBehaviorCastConcentrationSpell>   combatbehaviortree.inl:100
namespace f4m_141162080 {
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

class CombatBehaviorCastConcentrationSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Create();
}   // namespace f4m_141162080

// @f4 0x141162160
// CombatBehaviorTree::CreateObject<CombatBehaviorCastImmediateSpell>   combatbehaviortree.inl:100
namespace f4m_141162170 {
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

class CombatBehaviorCastImmediateSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Create();
}   // namespace f4m_141162170

// @f4 0x1411621d0
// CombatBehaviorTree::CreateObject<CombatBehaviorCastImmediateSpell,bool>   combatbehaviortree.inl:109
namespace f4m_1411621e0 {
// src: PC_PDB_2019 0x1411621e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d71158[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatBehaviorTree_CreateObject(uint8_t* a0)
{
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    uint8_t* r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        CombatBehaviorTreeNode_ctor(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d71158;
        *(uint8_t*)(r0 + 0x28) = (uint8_t)*(uint8_t*)(a0);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace f4m_1411621e0

// @f4 0x141162250
// CombatBehaviorTree::CreateObject<CombatBehaviorPrepareDualCast>   combatbehaviortree.inl:100
namespace f4m_141162260 {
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

class CombatBehaviorPrepareDualCast;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Create();
}   // namespace f4m_141162260

// @f4 0x1411622e0
// CombatBehaviorStack::Deallocate<CombatBehaviorContextMagic>   combatbehaviorstack.inl:138
namespace f4m_1411622f0 {
struct Header
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t size;
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* BSTSingletonImplicit_QInstance();

void CombatBehaviorContextMagic_dtor(void* buffer);

void CombatBehaviorStack_Deallocate(Header* object)
{
    Info* info = BSTSingletonImplicit_QInstance();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = object->base + (object->size - blockSize);
    CombatBehaviorContextMagic_dtor(buffer);
    object->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace f4m_1411622f0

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

// @f4 0x1411625a0
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMagic>   combatbehaviorstack.h:97
namespace f4m_1411625b0 {
struct UnkStruct_14089c270 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14089c270* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_14089c270* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace f4m_1411625b0

// @f4 0x1411625c0
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMagic>   combatbehaviorstack.h:50
namespace f4m_1411625d0 {
struct UnkStruct_14089c270 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14089c270* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_14089c270* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace f4m_1411625d0

// @f4 0x141162600
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Load<CombatMagicCaster>   combatobject.h:47
namespace f4m_141162610 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141162610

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

// @f4 0x141162700
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat   combatbehaviortreenode.h:224
namespace f4m_141162710 {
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

extern void* DAT_142d713f8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d713f8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141162710

// @f4 0x141162750
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.h:351
namespace f4m_141162760 {
extern void* DAT_142d70fd8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d70fd8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141162760

// @f4 0x141162790
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>
namespace f4m_1411627a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70f78[];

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
    vftable = DAT_142d70f78;
    return this;
}
}   // namespace f4m_1411627a0

// @f4 0x1411627c0
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell,bool>::CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell,bool>   combatbehaviortreenode.h:110
namespace f4m_1411627d0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* DAT_142d71278[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_ctor(Object* apThis, Arg1* apArg1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d71278;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace f4m_1411627d0

// @f4 0x141162800
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell,bool>::CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell,bool>   combatbehaviortreenode.h:110
namespace f4m_141162810 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* DAT_142d71158[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_ctor_2(Object* apThis, Arg1* apArg1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = DAT_142d71158;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace f4m_141162810

// @f4 0x141162840
// CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>
namespace f4m_141162850 {
struct DispatchObject141162850 { const void* dispatch; };
extern const char DAT_142d712d8[];
void CombatBehaviorTreeNode_ctor(DispatchObject141162850* self);

DispatchObject141162850* CombatBehaviorTreeNodeObject_ctor(DispatchObject141162850* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d712d8;
    return self;
}
}   // namespace f4m_141162850

// @f4 0x141162870
// CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>
namespace f4m_141162880 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d711b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d711b8;
    return this;
}
}   // namespace f4m_141162880

// @f4 0x1411628a0
// CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>
namespace f4m_1411628b0 {
struct DispatchObject1411628b0 { const void* dispatch; };
extern const char DAT_142d71098[];
void CombatBehaviorTreeNode_ctor(DispatchObject1411628b0* self);

DispatchObject1411628b0* CombatBehaviorTreeNodeObject_ctor_3(DispatchObject1411628b0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d71098;
    return self;
}
}   // namespace f4m_1411628b0

// @f4 0x1411628d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>
namespace f4m_1411628e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71218[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d71218;
    return this;
}
}   // namespace f4m_1411628e0

// @f4 0x141162900
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>
namespace f4m_141162910 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142d710f8[];

// CombatBehaviorCastImmediateSpell  // src: PDB 1.10.155
class CombatBehaviorCastImmediateSpell;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
class CombatBehaviorTreeNode
{
public:
    const void* __vftable;  // 0x00
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* this_);

// CombatBehaviorTreeNodeObjectBase<T>  // src: PDB 1.10.155
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
    CombatBehaviorTreeNode_ctor(this);
    this->__vftable = DAT_142d710f8;
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>;
}   // namespace f4m_141162910

// @f4 0x141162930
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>
namespace f4m_141162940 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71038[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d71038;
    return this;
}
}   // namespace f4m_141162940

// @f4 0x141162960
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,enum MagicSystem::CastingType (__cdecl CombatBehaviorContextMagic::*)(void)const>   combatbehaviortreenode.h:281
namespace f4m_141162970 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141162970 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d71338[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBA?AW4CastingType@MagicSystem@@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_141162970* ConstructCombatBehaviorTreeValueNodeT_141162970(CombatBehaviorTreeValueNodeT_141162970* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d71338;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141162970

// @f4 0x1411629b0
// CombatBehaviorTreeValueNodeT<unsigned int,enum MagicSystem::CastingType>::CombatBehaviorTreeValueNodeT<unsigned int,enum MagicSystem::CastingType>   combatbehaviortreenode.h:281
namespace f4m_1411629c0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142d71398[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d71398;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1411629c0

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

// @f4 0x141162a80
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comba
namespace f4m_141162a90 {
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
}   // namespace f4m_141162a90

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

// @f4 0x141162cc0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic   combatblackboard.inl:601
namespace f4m_141162cd0 {
struct FUN_141162cd0_Owner;

struct FUN_141162cd0_Member {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Visit(void* target);

    uint64_t reserved;
    uint32_t offset;
};

struct FUN_141162cd0_List {
    FUN_141162cd0_Member** data;
    uint64_t capacity;
    uint32_t size;
};

FUN_141162cd0_List* BSTSingletonImplicit_QInstance(FUN_141162cd0_Owner* owner);

// Visits every registered member of the owner with the address of its field inside the owner.
void CombatStaticBlackboard_dtor(FUN_141162cd0_Owner* owner)
{
    FUN_141162cd0_List* list = BSTSingletonImplicit_QInstance(owner);
    if (list->size) {
        for (uint32_t i = 0; i < list->size; ++i) {
            FUN_141162cd0_Member* member = list->data[i];
            member->Visit((char*)owner + member->offset);
        }
    }
}
}   // namespace f4m_141162cd0

// @f4 0x141162d20
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<Comb
namespace f4m_141162d30 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141162d30

// @f4 0x141162d90
// NiPointer<CombatMagicCaster>::operator=   nismartpointer.h:155
namespace f4m_141162da0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer& NiPointer_op_assign(RefCountedObject* replacement);
};

ObjectPointer& ObjectPointer::NiPointer_op_assign(RefCountedObject* replacement)
{
    RefCountedObject* previous = object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_141162da0

// @f4 0x141162df0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat
namespace f4m_141162e00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBAMXZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object, unsigned int flags)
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
}   // namespace f4m_141162e00

// @f4 0x141162e50
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav
namespace f4m_141162e60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextMagic@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_141162e60

// @f4 0x141162eb0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::`scalar deleting destructor'
namespace f4m_141162ec0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMagic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object, unsigned int flags)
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
}   // namespace f4m_141162ec0

// @f4 0x141162f10
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell,bool>::`scalar deleting destructor'
namespace f4m_141162f20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastConcentrationSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object, unsigned int flags)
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
}   // namespace f4m_141162f20

// @f4 0x141162f70
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell,bool>::`scalar deleting destructor'
namespace f4m_141162f80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastImmediateSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object, unsigned int flags)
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
}   // namespace f4m_141162f80

// @f4 0x141162fd0
// CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::`scalar deleting destructor'
namespace f4m_141162fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastConcentrationSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object, unsigned int flags)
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
}   // namespace f4m_141162fe0

// @f4 0x141163030
// CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::`scalar deleting destructor'
namespace f4m_141163040 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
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
}   // namespace f4m_141163040

// @f4 0x141163090
// CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::`scalar deleting destructor'
namespace f4m_1411630a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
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
}   // namespace f4m_1411630a0

// @f4 0x1411630f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::`scalar deleting destructor'
namespace f4m_141163100 {
struct BehaviorObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void CombatBehaviorTreeNode_dtor(BehaviorObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BehaviorObject* CombatBehaviorTreeNodeObjectBase_scalar_deleting_destructor(BehaviorObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141163100

// @f4 0x141163150
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::`scalar deleting destructor'
namespace f4m_141163160 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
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
}   // namespace f4m_141163160

// @f4 0x1411631b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::`scalar deleting destructor'
namespace f4m_1411631c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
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
}   // namespace f4m_1411631c0

// @f4 0x141163210
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,enum MagicSystem::CastingType (__cdecl CombatBehaviorContextMagic::*)(void)const>
namespace f4m_141163220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141163220

// @f4 0x141163270
// CombatBehaviorTreeValueNodeT<unsigned int,enum MagicSystem::CastingType>::`scalar deleting destructor'
namespace f4m_141163280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_141163280

// @f4 0x1411632d0
// CombatBehaviorContextMagic::`scalar deleting destructor'
namespace f4m_1411632e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextMagic_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMagic_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMagic_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411632e0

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

// @f4 0x1411633a0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1411633b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411633b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411633b0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411633b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411633b0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1411633b0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411633b0

// @f4 0x1411633b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411633c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411633c0

// @f4 0x1411633e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1411633f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411633f0

// @f4 0x141163410
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Abort   combatbehaviortreenode.inl:48
namespace f4m_141163420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_141163420

// @f4 0x141163440
// NiPointer<CombatMagicCaster>::Acquire   nismartpointer.h:72
namespace f4m_141163450 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* NiPointer_Acquire(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_141163450

// @f4 0x141163450
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase>::AllocateBuffer   combatblackboard.inl:697
namespace f4m_141163460 {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void memset_f(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer(Obj* self, int a) { memset_f(self->m_arr, 0, a); }
}   // namespace f4m_141163460

// @f4 0x141163460
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase>::DeallocateBuffer   combatblackboard.inl:706
namespace f4m_141163470 {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer()
{
}
}   // namespace f4m_141163470

// @f4 0x141163470
// CombatBehaviorContext<CombatBehaviorContextMagic>::Enter   combatbehaviorcontext.h:54
namespace f4m_141163480 {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_Enter()
{
}
}   // namespace f4m_141163480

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

// @f4 0x141163520
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,NiPointer<CombatInventoryItem> const & (__cdecl CombatBehav   combatbehaviortreenode.inl:379
namespace f4m_141163530 {
// src: PC_PDB_2019 0x141163530

class CombatBehaviorThread;
class CombatInventoryItem;
class CombatBehaviorContextMagic;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class CombatBehaviorEquipContext;

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    Func pFunc;
};

template <class Func>
class CombatBehaviorExpression
{
public:
    Func Function;
};

// The byte stack the contexts of a behaviour thread live on.
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class Context, class Arg>
    ObjectPtr Allocate(const Arg& arArg);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = (T*)(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiPosition) : pThread(apThread), uiPosition(auiPosition) {}

        CombatBehaviorThread* pThread;
        unsigned int uiPosition;
    };

    void Descend(unsigned int auiFlags);

    CombatBehaviorStack Stack;
    char StackFrameArray[0x108];
    unsigned int uiStackFrameCount;
    unsigned int unk11c;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pCurrentNode;
    const void* pPreviousNode;
    int eStatus;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Unk1() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    char unk08[0x20];
};

template <class Context, class Arg>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    Arg Argument;
};

template <class Context, class Arg>
void CombatBehaviorTreeCreateContextNode1<Context, Arg>::Enter(CombatBehaviorThread* apThread) const
{
    {
        CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<Context>(Argument);
    }
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

typedef const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*EquipItemFunc)() const;

template class CombatBehaviorTreeCreateContextNode1<
    CombatBehaviorContextMagic,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, EquipItemFunc> > >;
}   // namespace f4m_141163530

// @f4 0x141163670
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell,bool>::Enter   combatbehaviortreenode.inl:107
namespace f4m_141163680 {
// The behavior stack the node appends its state to.  src: reasoned name
struct BehaviorStack
{
    uint8_t* m_pData;        // 0x00
    uint32_t m_uiCapacity;   // 0x08
    uint32_t m_uiSize;       // 0x0c
    uint8_t m_auGap10[0x110];
    uint32_t m_uiOffset120;  // 0x120
};

// One appended stack element: two coordinates and the node type.
// src: reasoned name
struct StackEntry
{
    float m_fA;        // 0x00
    float m_fB;        // 0x04
    uint8_t m_ucType;  // 0x08
    uint8_t m_auGap09[3];
};

// The behavior node whose type is pushed.  src: reasoned name
struct BehaviorNode
{
    uint8_t m_auGap00[0x28];
    uint8_t m_ucType;  // 0x28
};

// Grows the stack's data buffer to at least the requested size.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);

// Processes the stack's active element.  src: reasoned name
extern "C" void CombatBehaviorCastConcentrationSpell_Enter(uint8_t* element);

// src: reasoned name — pushes the node's state onto the behavior stack.
void CombatBehaviorTreeNodeObject1_Enter(BehaviorNode* self, BehaviorStack* stack)
{
    uint32_t newSize = stack->m_uiSize + 12;
    CombatBehaviorStack_CheckBuffer(stack, newSize);

    StackEntry* entry = (StackEntry*)(stack->m_pData + stack->m_uiSize);
    stack->m_uiSize = newSize;

    if (entry != NULL)
    {
        entry->m_ucType = self->m_ucType;
        entry->m_fA = -FLT_MAX;
        entry->m_fB = -FLT_MAX;
    }

    CombatBehaviorCastConcentrationSpell_Enter(stack->m_pData + stack->m_uiOffset120);
}
}   // namespace f4m_141163680

// @f4 0x1411636e0
// CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell,bool>::Enter   combatbehaviortreenode.inl:107
namespace f4m_1411636f0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCastImmediateSpell_Enter(void* self);

struct Cls_1411636f0 {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Cls_1411636f0_b {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_2(Cls_1411636f0* self, Cls_1411636f0_b* other)
{
    uint32_t ebx = other->unk0c + 0xc;
    CombatBehaviorStack_CheckBuffer(other, ebx);
    uint32_t edx = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rdx = static_cast<uint8_t*>(other->unk00) + edx;
    if (rdx != nullptr) {
        uint8_t al = self->unk28;
        *reinterpret_cast<uint32_t*>(rdx) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rdx + 4) = 0xff7fffff;
        rdx[8] = al;
    }
    uint32_t ecx = other->unk120;
    void* rcx = static_cast<uint8_t*>(other->unk00) + ecx;
    CombatBehaviorCastImmediateSpell_Enter(rcx);
}
}   // namespace f4m_1411636f0

// @f4 0x141163750
// CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141163760 {
struct ConcentrationSpellFrame {
    float startTime;
    float updateTime;
    bool started;

    ConcentrationSpellFrame() : startTime(-FLT_MAX), updateTime(-FLT_MAX), started(false)
    {}
};

struct BehaviorStack {
    unsigned char* storage;
    uint32_t unknown08;
    uint32_t usedBytes;
};

class CombatBehaviorCastConcentrationSpell;

template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(BehaviorStack& stack);
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t bytes);
void CombatBehaviorCastConcentrationSpell_Enter(void* behaviorData);

// src: RTTI (owning behavior type) and the creation of its active frame.
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter(BehaviorStack& stack)
{
    const uint32_t end = stack.usedBytes + sizeof(ConcentrationSpellFrame);
    CombatBehaviorStack_CheckBuffer(&stack, end);

    const uint32_t frameOffset = stack.usedBytes;
    stack.usedBytes = end;
    ::new (stack.storage + frameOffset) ConcentrationSpellFrame();

    const uint32_t behaviorDataOffset = *reinterpret_cast<const uint32_t*>(
        reinterpret_cast<unsigned char*>(&stack) + 0x120);
    CombatBehaviorCastConcentrationSpell_Enter(stack.storage + behaviorDataOffset);
}
}   // namespace f4m_141163760

// @f4 0x1411637b0
// CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1411637c0 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorCastImmediateSpell_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0xc;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0;
    }
    CombatBehaviorCastImmediateSpell_Enter(object->base + object->unknown120);
}
}   // namespace f4m_1411637c0

// @f4 0x141163810
// CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter   combatbehaviortreenode.inl:95
namespace f4m_141163820 {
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
class CombatBehaviorPrepareDualCast {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPrepareDualCast::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorPrepareDualCast_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorPrepareDualCast::Context>();
    thread->GetObject<CombatBehaviorPrepareDualCast>()->CombatBehaviorPrepareDualCast_Enter();
}
}   // namespace f4m_141163820

// @f4 0x141163850
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_141163860 {
class CombatBehaviorThread;

class CombatBehaviorStack
{
public:
    // A position inside a behavior stack.
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;  // 00
        unsigned int uiPosition;            // 08
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;          // 00
    unsigned int uiCapacity; // 08
    unsigned int uiSize;    // 0C
};

class CombatBehaviorThread
{
public:
    // A position inside the thread's stack frames.
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiFrame) : pThread(apThread), uiFrame(auiFrame) {}

        CombatBehaviorThread* pThread;  // 00
        unsigned int uiFrame;           // 08
    };

    enum STATUS { STATUS_ZERO = 0, STATUS_ONE = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;                  // 000
    char StackFrameArrayHead[0x118 - 0x10];     // 010 BSTSmallArray<...,16> (capacity + inline frames)
    unsigned int uiFrameCount;                  // 118 StackFrameArray size
    unsigned int pad11c;
    unsigned int uiStackPosition;               // 120
    unsigned int pad124;
    ObjectPtr ContextPtr;                       // 128
    const void* pCurrentNode;                   // 138
    const void* pPreviousNode;                  // 140
    STATUS eStatus;                             // 148
};

class CombatBehaviorContextMagic;

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    char pad00[0x28];
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141163860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext(CombatBehaviorThread* apThread,
                                                                                  CombatBehaviorStack::ObjectPtr apContextPtr) const
{
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiFrameCount - 1);
    if (apThread->eStatus != CombatBehaviorThread::STATUS_ONE)
        apThread->Descend(0);
}
}   // namespace f4m_141163860

// @f4 0x1411638e0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1411638f0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextMagic
{
public:
    ~CombatBehaviorContextMagic();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x20;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411638f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextMagic>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1411638f0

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

// @f4 0x141163a40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Exit   combatbehaviortreenode.inl:25
namespace f4m_141163a50 {
// Virtual function slot 3 of the combat behavior tree node object base used
// with CombatBehaviorPrepareDualCast (RTTI): lowers the signed child counter
// at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_2(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_2(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_141163a50

// @f4 0x141163a50
// CombatBehaviorContext<CombatBehaviorContextMagic>::Fail   combatbehaviorcontext.inl:35
namespace f4m_141163a60 {
struct ScrapStackEntry_141163a60
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141163a60
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141163a60* heap;
        ScrapStackEntry_141163a60 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141163a60* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141163a60& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_141163a60
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141163a60 entries; // 010
};

__declspec(thread) extern ScrapStack_141163a60* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_141163a60* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_141163a60* stack);
void CombatBehaviorThread_Abort(ScrapStack_141163a60* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_141163a60* stack = CombatBehaviorController_pCurrentThread;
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
}   // namespace f4m_141163a60

// @f4 0x141163ac0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_141163ad0 {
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
}   // namespace f4m_141163ad0

// @f4 0x141163b80
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat   combatbehaviortreenode.h:231
namespace f4m_141163b90 {
extern int DAT_145ad99c8;
extern unsigned char DAT_145ad99c0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad99c8 & 1) == 0)
    {
        DAT_145ad99c8 = DAT_145ad99c8 | 1;
        BSFixedString_ctor(DAT_145ad99c0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad99c0;
}
}   // namespace f4m_141163b90

// @f4 0x141163be0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141163bf0 {
extern int DAT_145ad99b8;
extern unsigned char DAT_145ad99b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad99b8 & 1) == 0)
    {
        DAT_145ad99b8 = DAT_145ad99b8 | 1;
        BSFixedString_ctor(DAT_145ad99b0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad99b0;
}
}   // namespace f4m_141163bf0

// @f4 0x141163c40
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141163c50 {
extern int DAT_145ad99a8;
extern unsigned char DAT_145ad99a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad99a8 & 1) == 0)
    {
        DAT_145ad99a8 = DAT_145ad99a8 | 1;
        BSFixedString_ctor(DAT_145ad99a0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad99a0;
}
}   // namespace f4m_141163c50

// @f4 0x141163ca0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_141163cb0 {
extern int DAT_145ad9998;
extern unsigned char DAT_145ad9990[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad9998 & 1) == 0)
    {
        DAT_145ad9998 = DAT_145ad9998 | 1;
        BSFixedString_ctor(DAT_145ad9990, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad9990;
}
}   // namespace f4m_141163cb0

// @f4 0x141163df0
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_141163e00 {
struct Data141163e00 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data141163e00* BSTSingletonImplicit_QInstance(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize(void* object)
{
    return BSTSingletonImplicit_QInstance(object)->value;
}
}   // namespace f4m_141163e00

// @f4 0x141163e10
// CombatBehaviorContext<CombatBehaviorContextMagic>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_141163e20 {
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
}   // namespace f4m_141163e20

// @f4 0x141163e30
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat   combatbehaviortreenode.h:230
namespace f4m_141163e40 {
extern int DAT_145ad99c8;
extern unsigned char DAT_145ad99c0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad99c8 & 1) == 0)
    {
        DAT_145ad99c8 = DAT_145ad99c8 | 1;
        BSFixedString_ctor(DAT_145ad99c0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad99c0;
}
}   // namespace f4m_141163e40

// @f4 0x141163e90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::GetType   combatbehaviortreenode.h:91
namespace f4m_141163ea0 {
extern int DAT_145ad99b8;
extern unsigned char DAT_145ad99b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad99b8 & 1) == 0)
    {
        DAT_145ad99b8 = DAT_145ad99b8 | 1;
        BSFixedString_ctor(DAT_145ad99b0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad99b0;
}
}   // namespace f4m_141163ea0

// @f4 0x141163ef0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::GetType   combatbehaviortreenode.h:91
namespace f4m_141163f00 {
extern int DAT_145ad99a8;
extern unsigned char DAT_145ad99a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad99a8 & 1) == 0)
    {
        DAT_145ad99a8 = DAT_145ad99a8 | 1;
        BSFixedString_ctor(DAT_145ad99a0, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad99a0;
}
}   // namespace f4m_141163f00

// @f4 0x141163f50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::GetType   combatbehaviortreenode.h:91
namespace f4m_141163f60 {
extern int DAT_145ad9998;
extern unsigned char DAT_145ad9990[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad9998 & 1) == 0)
    {
        DAT_145ad9998 = DAT_145ad9998 | 1;
        BSFixedString_ctor(DAT_145ad9990, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad9990;
}
}   // namespace f4m_141163f60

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

// @f4 0x141164000
// CombatBehaviorTreeValueNodeT<unsigned int,enum MagicSystem::CastingType>::GetValue   combatbehaviortreenode.h:283
namespace f4m_141164010 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141164010

// @f4 0x141164010
// CombatBehaviorContext<CombatBehaviorContextMagic>::LoadGame   combatbehaviorcontext.inl:84
namespace f4m_141164020 {
void CombatStaticBlackboard_LoadGame();

void CombatBehaviorContext_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame();
    return;
}
}   // namespace f4m_141164020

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

// @f4 0x1411641f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141164200 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_141164200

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

// @f4 0x141164340
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_141164350 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141164350 {
    SingletonArray_141164350() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9960;
extern uint32_t DAT_145ad9988;
extern SingletonArray_141164350 DAT_145ad9968;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141164350* GetSingletonArray_141164350()
{
    long state = DAT_145ad9960;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9960, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9960;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9988 & 1)) {
        DAT_145ad9988 |= 1;
        DAT_145ad9968.SingletonArray_141164350::SingletonArray_141164350();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9960 = 2;
    }
    return &DAT_145ad9968;
}
}   // namespace f4m_141164350

// @f4 0x141164450
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_141164460 {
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
void CombatBehaviorContextMagic_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextMagic_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141164460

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

// @f4 0x141164530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141164540 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_3()
{
}
}   // namespace f4m_141164540

// @f4 0x141164540
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_141164550 {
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
}   // namespace f4m_141164550

// @f4 0x141164610
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Update   combatbehaviortreenode.inl:38
namespace f4m_141164620 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164620 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastConcentrationSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164620 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141164620* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164620::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread141164620* thread)
{
    CombatBehaviorCastConcentrationSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164620

// @f4 0x141164620
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Update   combatbehaviortreenode.inl:38
namespace f4m_141164630 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164630 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastImmediateSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164630 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread141164630* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164630::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread141164630* thread)
{
    CombatBehaviorCastImmediateSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164630

// @f4 0x141164630
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Update   combatbehaviortreenode.inl:38
namespace f4m_141164640 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164640 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPrepareDualCast_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164640 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141164640* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164640::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread141164640* thread)
{
    CombatBehaviorPrepareDualCast_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164640

// @f4 0x141164640
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_141164650 {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Magic_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace f4m_141164650

// @f4 0x141164670
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Combat   combatbehaviortreenode.inl:231
namespace f4m_141164680 {
// CombatBehaviorTreeConditionalNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141164680 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141164680 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate(const Other_141164680* a_other);
};

bool Object_141164680::CombatBehaviorTreeConditionalNode_Validate(const Other_141164680* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141164680

// @f4 0x141164680
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Validate   combatbehaviortreenode.inl:319
namespace f4m_141164690 {
// CombatBehaviorTreeCreateContextNode_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141164690 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141164690 {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate(const Other_141164690* a_other);
};

bool Object_141164690::CombatBehaviorTreeCreateContextNode_Validate(const Other_141164690* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141164690

// @f4 0x141164690
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411646a0 {
class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411646a0

// @f4 0x1411646a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411646b0 {
class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1411646b0

// @f4 0x1411646b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::Validate   combatbehaviortreenode.h:89
namespace f4m_1411646c0 {
class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace f4m_1411646c0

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

// @f4 0x142abe2b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abe2c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abe2c0

// @f4 0x142abe2d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abe2e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abe2e0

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

// @f4 0x142bec9b0
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destructor for '
namespace f4m_142bec9c0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad9968;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad9968.heap.data) {
        BSTArray_DestructItems(&DAT_145ad9968, 0, DAT_145ad9968.base.size);
        DAT_145ad9968.heap.Deallocate();
        DAT_145ad9968.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad9968.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad9968.heap);
}
}   // namespace f4m_142bec9c0

// @f4 0x142beca10
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic,float (__cdecl Comba
namespace f4m_142beca20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad99c0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad99c0); }
}   // namespace f4m_142beca20

// @f4 0x142beca20
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beca30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad99b0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad99b0); }
}   // namespace f4m_142beca30

// @f4 0x142beca30
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beca40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad99a0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad99a0); }
}   // namespace f4m_142beca40

// @f4 0x142beca40
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beca50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad9990;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad9990); }
}   // namespace f4m_142beca50
