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
