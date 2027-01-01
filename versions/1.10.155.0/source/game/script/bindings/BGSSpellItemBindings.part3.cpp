#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e71b0
// GameScript::`anonymous namespace'::CastHelper   bgsspellitembindings.cpp:33
namespace f4m_1413e71c0 {
// Papyrus Spell.Cast helper: checks the source reference and casts the spell through its magic caster.
// src: strings "Cannot cast a spell from a None source", "Ref does not have capacity to cast spells."

struct CastVM;
struct CastSpell;
struct CastRef;
struct CastCaster;
struct CastCell;

struct CachedErrorMessage
{
    void* vtable;
    const char* text;
    void* cached;
};

struct CastVMVtbl
{
    void* pad[0x3c];
    void (*PostError)(CastVM* vm, CachedErrorMessage* message, uint32_t stackId, int severity);
};

struct CastVM
{
    CastVMVtbl* vt;
};

struct CastSpellVtbl
{
    void* pad[0x67];
    uint32_t (*GetCastingType)(CastSpell* spell);
};

struct CastSpell
{
    CastSpellVtbl* vt;
};

struct CastRefVtbl
{
    void* pad[0x7c];
    CastCaster* (*GetMagicCaster)(CastRef* ref, int source);
};

struct CastRef
{
    CastRefVtbl* vt;
    char pad08[0xb8 - 0x08];
    CastCell* parentCell;
};

struct CastCasterVtbl
{
    void* pad[2];
    void (*CastSpellImmediate)(CastCaster* caster, CastSpell* spell, bool noHitEffectArt, CastRef* target,
        float effectiveness, bool hostileOnly, float magnitude, void* blame);
};

struct CastCaster
{
    CastCasterVtbl* vt;
};

extern void* DAT_142d8dce0;
extern void* tes_f;
extern const char DAT_142da3540[];
extern const char DAT_142da34d0[];
extern const char DAT_142da3508[];
extern const char DAT_142da31d0[];
extern const float DAT_142c48d60;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(void** cached);
void BSFixedString_dtor(void** cached);
void GameScript_LogFormError(void* object, const char* text, CastVM* vm, uint32_t stackId, int severity);
bool TES_IsCellLoaded(void* manager, CastCell* cell, bool flag);
void MagicCaster_InterruptCast(CastCaster* caster, int value);

void GameScript_CastHelper(CastSpell* spell, CastRef* source, CastRef* target, void* blame, CastVM* vm, uint32_t stackId)
{
    if (source)
    {
        uint32_t type = spell->vt->GetCastingType(spell);
        if (type == 1 || type == 4 || type == 10)
        {
            GameScript_LogFormError(spell, DAT_142da3540, vm, stackId, 2);
            return;
        }
        CastCaster* caster = source->vt->GetMagicCaster(source, 3);
        if (caster)
        {
            CastCell* cell = source->parentCell;
            if (cell && TES_IsCellLoaded(tes_f, cell, true) && TES_IsCellLoaded(tes_f, cell, false))
            {
                MagicCaster_InterruptCast(caster, 0);
                caster->vt->CastSpellImmediate(caster, spell, false, target, DAT_142c48d60, false, 0.0f, blame);
            }
            else
            {
                GameScript_LogFormError(source, DAT_142da34d0, vm, stackId, 1);
            }
        }
        else
        {
            GameScript_LogFormError(source, DAT_142da3508, vm, stackId, 2);
        }
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = DAT_142da31d0;
        BSFixedString_ctor(&message.cached);
        vm->vt->PostError(vm, &message, stackId, 2);
        BSFixedString_dtor(&message.cached);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413e71c0

// @f4 0x1413e7680
// GameScript::`anonymous namespace'::CastFunctor::LoadImpl   bgsspellitembindings.cpp:159
namespace f4m_1413e7690 {
class BSStorage;

class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR;

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    unsigned int handle;
};

class Actor : public TESForm {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript {
namespace Internal {
class VirtualMachine {
public:
    virtual ~VirtualMachine();
    volatile long uiRefCount;
};
}
}

class GameVM {
public:
    uint8_t pad00[0xB0];
    BSScript::Internal::VirtualMachine* pVM;
};

extern GameVM* DAT_1458d3308;

namespace GameScript {

bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& arFormID);
bool LoadObjectReferenceHandle(const BSStorage& aStorage, BSPointerHandle<TESObjectREFR>& arHandle, bool& arDataValid);

namespace {

class CastFunctor {
public:
    virtual ~CastFunctor();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid);

    uint8_t pad08[0x08];
    TESForm* pSpell;
    BSPointerHandle<TESObjectREFR> hCaster;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<Actor> hBlameActor;
    BSScript::Internal::VirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1413e7690
bool CastFunctor::LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid) {
    (void)auiVersion;
    unsigned int formID = 0;
    bool bLoaded;
    if (ReadFormIDFromSave(aStorage, formID)) {
        if (formID != 0) {
            TESForm* pForm = TESForm::GetFormByNumericID(formID);
            bool bValid;
            if (pForm && pForm->formType == 0x19) {
                bValid = true;
                pSpell = pForm;
            } else {
                bValid = false;
            }
            arDataValid = arDataValid && bValid;
        }
        bLoaded = LoadObjectReferenceHandle(aStorage, hCaster, arDataValid) &&
            LoadObjectReferenceHandle(aStorage, hTarget, arDataValid);
    } else {
        bLoaded = false;
    }

    formID = 0;
    bool bResult = bLoaded && ReadFormIDFromSave(aStorage, formID);
    if (bResult && formID != 0) {
        TESForm* pForm = TESForm::GetFormByNumericID(formID);
        bool bValid;
        if (pForm && pForm->formType == 0x41) {
            bValid = true;
            hBlameActor = static_cast<Actor*>(pForm)->GetActorHandle();
        } else {
            bValid = false;
        }
        arDataValid = arDataValid && bValid;
    }

    BSScript::Internal::VirtualMachine* pNewVM = DAT_1458d3308->pVM;
    BSScript::Internal::VirtualMachine* pOldVM = pVM;
    if (pNewVM != pOldVM) {
        if (pNewVM) {
            _InterlockedIncrement(&pNewVM->uiRefCount);
        }
        pVM = pNewVM;
        if (pOldVM && _InterlockedDecrement(&pOldVM->uiRefCount) == 0) {
            delete pOldVM;
        }
    }

    return bResult;
}

} // namespace

} // namespace GameScript
}   // namespace f4m_1413e7690

// @f4 0x1413e7910
// GameScript::`anonymous namespace'::latentMem_Spell_RemoteCast   bgsspellitembindings.cpp:216
namespace f4m_1413e7920 {
extern "C" {
    extern MemoryManager DAT_1438cc980;
    extern int DAT_1438cce00;
    extern void* DAT_1458d3308;
    extern void* DAT_142da3598[];
    void MemoryManager_UpdateInitState(void* heap, int* state);
    uint32_t* Actor_GetActorHandle(void* arg, uint32_t* out);
    uint32_t* TESObjectREFR_GetHandle(void* arg, uint32_t* out);
}

struct Shared_1413e7920 {
    uint64_t unk00;              
    uint32_t refCount;           
};

class Functor_1413e7920 {
public:
    virtual void unk00(uint32_t flags) = 0;

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            unk00(1);
    }

    uint32_t refCount;           
    uint32_t id;                 
    void* arg3;                  
    uint32_t valueFromArg4;      
    uint32_t valueFromArg6;      
    uint32_t valueFromArg5;      
    uint32_t unk24;              
    Shared_1413e7920* source;    
};

struct FunctorHeader_1413e7920 {
    void** vtbl;                 
};

struct FunctorRef_1413e7920 {
    FunctorRef_1413e7920(Functor_1413e7920* target) : object(target) {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
    }
    ~FunctorRef_1413e7920() {
        if (object)
            object->DecRef();
    }

    Functor_1413e7920* object;   
};

extern "C" bool GameVM_QueueRenderSafeCall(void* manager, Functor_1413e7920** ref);

bool GameScript_latentMem_Spell_RemoteCast(Shared_1413e7920* source, uint32_t id, void* arg3, void* arg4, void* arg5, void* arg6)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Functor_1413e7920* functor = (Functor_1413e7920*)DAT_1438cc980.Allocate(0x30, 0, false);
    if (functor != 0) {
        uint32_t local1;
        uint32_t local2;
        uint32_t local3;
        uint32_t* p5 = Actor_GetActorHandle(arg5, &local1);
        uint32_t* p6 = TESObjectREFR_GetHandle(arg6, &local2);
        uint32_t* p4 = TESObjectREFR_GetHandle(arg4, &local3);
        functor->refCount = 0;
        functor->id = id;
        functor->arg3 = arg3;
        reinterpret_cast<FunctorHeader_1413e7920*>(functor)->vtbl = DAT_142da3598;
        functor->valueFromArg4 = *p4;
        functor->valueFromArg6 = *p6;
        functor->valueFromArg5 = *p5;
        functor->source = source;
        if (source)
            _InterlockedIncrement(reinterpret_cast<long*>(&source->refCount));
    } else {
        functor = 0;
    }

    FunctorRef_1413e7920 held(functor);
    bool result = GameVM_QueueRenderSafeCall(DAT_1458d3308, &held.object);
    return result;
}
}   // namespace f4m_1413e7920

// @f4 0x1413e7d90
// <lambda_01a851c7955d4cac3b9254e1c225f520>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e7da0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_01a851c7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7da0

// @f4 0x1413e7ef0
// <lambda_3a917b5a0512a78e7a1f991eca24fbc3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e7f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a917b5a_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e7f00

// @f4 0x1413e8630
// GameScript::`anonymous namespace'::CastFunctor::~CastFunctor
namespace f4m_1413e8640 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x28.  src: reasoned name
struct Holder {
    char unknown000[0x28];
    RefObject* object;

    void GameScript_CastFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::GameScript_CastFunctor_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace f4m_1413e8640

// @f4 0x1413e88b0
// GameScript::`anonymous namespace'::CastFunctor::`scalar deleting destructor'
namespace f4m_1413e88c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* memory, bool aligned);

struct RefCountedObject {
    virtual void Destroy(uint32_t flags);
    volatile long referenceCount;
};

struct ScriptDelayFunctor {
    const void* dispatch;
    uint64_t requestState[4];
    RefCountedObject* object;

    void GameScript_DelayFunctor_dtor();
    ScriptDelayFunctor* GameScript_CastFunctor_scalar_deleting_destructor(uint32_t flags);
};

ScriptDelayFunctor* ScriptDelayFunctor::GameScript_CastFunctor_scalar_deleting_destructor(uint32_t flags)
{
    RefCountedObject* retained = object;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        retained->Destroy(1);

    GameScript_DelayFunctor_dtor();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e88c0

// @f4 0x1413e8bb0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_1413e8bc0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

class PointerFunctorBase : public DelayFunctor
{
public:
    PointerFunctorBase() {}
    ObjectPointer kUnk10;
};

namespace
{
class CastFunctor : public PointerFunctorBase
{
public:
    CastFunctor() : uiUnk20(0), pUnk28(0) {}
    virtual ~CastFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectPointer kUnk18;
    unsigned int uiUnk20;
    void* pUnk28;
};
}

// src: PC_PDB_2019 0x1413e8bc0
template class ConcreteDelayFunctorFactory<CastFunctor, 21>;
}
}   // namespace f4m_1413e8bc0

// @f4 0x142ad9e10
// GameScript::`anonymous namespace'::`dynamic initializer for 'sCastFunctorFactory''   bgsspellitembindings.cpp:108
namespace f4m_142ad9e20 {
// GameScript::`anonymous namespace'::`dynamic initializer for 'sCastFunctorFactory' // src: PDB 1.10.155

extern unsigned char sCastFunctorFactory_f[];                       // sCastFunctorFactory
void GameScript_DelayFunctorFactory_RegisterFactory(int, __int64);                           // GameScript::DelayFunctorFactory::RegisterFactory // src: PDB 1.10.155
__int64 atexit_f(__int64);                             // atexit
void GameScript_destroy_sCastFunctorFactory();                                       // atexit destructor for sCastFunctorFactory

__int64 GameScript_init_sCastFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x15, (__int64)sCastFunctorFactory_f);
    return atexit_f((__int64)&GameScript_destroy_sCastFunctorFactory);
}
}   // namespace f4m_142ad9e20

// @f4 0x142bf9c40
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sCastFunctorFactory''
namespace f4m_142bf9c50 {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable
extern CastFunctorFactory sCastFunctorFactory_f;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (exit-time destructor of the global factory instance)
void CastFunctorFactory_DestroyGlobal()
{
    sCastFunctorFactory_f.vtable = DAT_142da35d8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x15);
    GameScript_DelayFunctorFactory_dtor(&sCastFunctorFactory_f);
}
}   // namespace f4m_142bf9c50
