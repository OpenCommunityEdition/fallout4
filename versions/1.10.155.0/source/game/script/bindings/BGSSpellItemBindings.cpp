#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e70a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413e70b0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413e70b0

// @f4 0x1413e70c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413e70d0 {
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
}   // namespace f4m_1413e70d0

// @f4 0x1413e7100
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1413e7110 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413e7110

// @f4 0x1413e7110
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e7120 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7120

// @f4 0x1413e7160
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e7170 {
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
}   // namespace f4m_1413e7170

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

// @f4 0x1413e7a60
// GameScript::BindSpellItemTypeToScript   bgsspellitembindings.cpp:225
namespace f4m_1413e7a70 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 25 as "Spell".  src: STRING "Spell"
void GameScript_BindSpellItemTypeToScript(Holder* holder)
{
    holder->sink->Report(25, "Spell");
}
}   // namespace f4m_1413e7a70

// @f4 0x1413e7a80
// GameScript::BindSpellItemToScript   bgsspellitembindings.cpp:232
namespace f4m_1413e7a90 {
class SpellItem;
class TESObjectREFR;
class Actor;
struct SpellNative;
struct PapyrusVM;
struct VMDispatch {
    void (*operations[27])();
    void (*bind)(PapyrusVM*, SpellNative*);
    void (*reserved)();
    void (*setTaskletCallable)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM { VMDispatch* methods; };

union ParameterType {
    uintptr_t value;
    unsigned rawType;
    ParameterType &operator=(const ParameterType &other) { value = other.value; return *this; }
    ParameterType() {}
    ParameterType(unsigned type) : value(0) { rawType = type; }
};
struct NativeParameter { const char* name; ParameterType type; };
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(void*, unsigned*);
extern void* MemoryManager_Allocate(void*, size_t, size_t, bool);

typedef bool (*CastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
typedef bool (*RemoteCastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
typedef bool (*HostileCallback)(PapyrusVM*, unsigned, SpellItem*);
extern bool GameScript_latentMem_Spell_Cast(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
extern bool GameScript_latentMem_Spell_RemoteCast(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
extern bool f_2_mem_Spell_IsHostile_Spell_IsHostile(PapyrusVM*, unsigned, SpellItem*);
extern void BSScript_NativeFunction2_ctor(SpellNative*, const char*, const char*, CastCallback, PapyrusVM**);
extern void BSScript_NativeFunction3_ctor(SpellNative*, const char*, const char*, RemoteCastCallback, PapyrusVM**);
extern void NF_util_NativeFunctionBase_ctor(SpellNative*, const char*, const char*, bool, unsigned);
extern const char DAT_142da36d8, DAT_142da3858, DAT_142da3928;

struct HeapContext {
    unsigned previous;
    explicit HeapContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct SpellNative {
    const void* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    struct { NativeParameter* entries; unsigned short count, total; } parameters;
    bool isStatic, isTasklet, isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
};
struct CastNative : SpellNative {
    CastCallback callback;
    CastNative(PapyrusVM** vm) throw() {
        BSScript_NativeFunction2_ctor(this, "Cast", "Spell", GameScript_latentMem_Spell_Cast, vm);
        dispatch = &DAT_142da36d8;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct RemoteCastNative : SpellNative {
    RemoteCastCallback callback;
    RemoteCastNative(PapyrusVM** vm) throw() {
        BSScript_NativeFunction3_ctor(this, "RemoteCast", "Spell", GameScript_latentMem_Spell_RemoteCast, vm);
        dispatch = &DAT_142da3858;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct HostileNative : SpellNative {
    HostileCallback callback;
    HostileNative(const char *name, HostileCallback cb) throw() {
        NF_util_NativeFunctionBase_ctor(this, name, "Spell", false, 0);
        dispatch = &DAT_142da3928;
        callback = cb;
        unsigned prior = etMemContextS;
        etMemContextS = 18;
        result = ParameterType(5);
        etMemContextS = prior;
    }
};

void GameScript_BindSpellItemToScript(PapyrusVM** machine) {
    HeapContext context(23);
    SpellNative *cast = new CastNative(machine);
    (*machine)->methods->bind(*machine, cast);
    (*machine)->methods->setTaskletCallable(*machine, "Spell", "Cast", true);
    SpellNative *remote = new RemoteCastNative(machine);
    (*machine)->methods->bind(*machine, remote);
    (*machine)->methods->setTaskletCallable(*machine, "Spell", "RemoteCast", true);
    SpellNative *hostile = new HostileNative("IsHostile", f_2_mem_Spell_IsHostile_Spell_IsHostile);
    (*machine)->methods->bind(*machine, hostile);
    context.restore();
}
}   // namespace f4m_1413e7a90

// @f4 0x1413e7ce0
// `GameScript::BindSpellItemToScript'::`2'::mem_Spell_IsHostile::Spell_IsHostile   bgsspellitembindings.cpp:236
namespace f4m_1413e7cf0 {
struct Record_1413e7cf0 { unsigned char unknown[0xb0]; int count; };

bool f_2_mem_Spell_IsHostile_Spell_IsHostile(void*, void*, const Record_1413e7cf0* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413e7cf0

// @f4 0x1413e7d10
// <lambda_ff62fa61acdb7b6e43674e487b6dd386>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e7d20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ff62fa61_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7d20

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

// @f4 0x1413e7e10
// <lambda_c9fdf504284b8ae403284218d2ececfb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e7e20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c9fdf504_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7e20

// @f4 0x1413e7ea0
// <lambda_97592cc393e51d6ef753bdaa8b25f121>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e7eb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_97592cc3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e7eb0

// @f4 0x1413e7ec0
// <lambda_97592cc393e51d6ef753bdaa8b25f121>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e7ed0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_97592cc3(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e7ed0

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

// @f4 0x1413e7f40
// <lambda_3a917b5a0512a78e7a1f991eca24fbc3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e7f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3a917b5a(ManagedObject* const& object)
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
}   // namespace f4m_1413e7f50

// @f4 0x1413e7fc0
// <lambda_5170801e040ce834d60e5fc99775428e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e7fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5170801e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e7fd0

// @f4 0x1413e8010
// <lambda_5170801e040ce834d60e5fc99775428e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e8020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5170801e(ManagedObject* const& object)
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
}   // namespace f4m_1413e8020

// @f4 0x1413e8090
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>   bgsgamescriptdelayfunctor.h:131
namespace f4m_1413e80a0 {
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, CastFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (constructor: vtable store, then registers the factory)
CastFunctorFactory* GameScript_ConcreteDelayFunctorFactory_ctor(CastFunctorFactory* factory)
{
    factory->vtable = DAT_142da35d8;
    GameScript_DelayFunctorFactory_RegisterFactory(0x15, factory);
    return factory;
}
}   // namespace f4m_1413e80a0

// @f4 0x1413e80c0
// BSScript::NativeFunction0<SpellItem,bool>::NativeFunction0<SpellItem,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413e80d0 {
extern char DAT_142da3928;
extern __declspec(thread) int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_ctor(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da3928;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413e80d0

// @f4 0x1413e8490
// BSScript::NativeLatentFunction2<SpellItem,void,TESObjectREFR *,TESObjectREFR *>::NativeLatentFunction2<SpellItem,void,TESObjectREFR *,TESObjectREFR *>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e84a0 {
extern const void* const DAT_142da36d8; // ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VSpellItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction2_1413e84a0
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction2_1413e84a0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor(BSScript::SpellItemLatentNativeFunction2_1413e84a0* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction2_1413e84a0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction2_1413e84a0::SpellItemLatentNativeFunction2_1413e84a0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor(this, name, className, callback, extra);
    vtable = &DAT_142da36d8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e84a0

// @f4 0x1413e84e0
// BSScript::NativeLatentFunction3<SpellItem,void,TESObjectREFR *,Actor *,TESObjectREFR *>::NativeLatentFunction3<SpellItem,void,TESObjectREFR *,Actor *,TESObjectREFR *>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e84f0 {
extern const void* const DAT_142da3858; // ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<SpellItem, void, ...> (vtable ??_7?$NativeLatentFunction3@VSpellItem@@XPEAVTESObjectREFR@@PEAVActor@@PEAV2@@BSScript@@6B@): a latent native member function of SpellItem.
class SpellItemLatentNativeFunction3_1413e84f0
{
public:
    typedef void* Callback;

    SpellItemLatentNativeFunction3_1413e84f0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor(BSScript::SpellItemLatentNativeFunction3_1413e84f0* function, const char* name, const char* className,
                   BSScript::SpellItemLatentNativeFunction3_1413e84f0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<SpellItem, void, ...> vtable); void is script type 0
SpellItemLatentNativeFunction3_1413e84f0::SpellItemLatentNativeFunction3_1413e84f0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction3_ctor(this, name, className, callback, extra);
    vtable = &DAT_142da3858;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e84f0

// @f4 0x1413e85b0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>::~ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>   bgsgamescriptdelayfunctor.h:132
namespace f4m_1413e85c0 {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21> (destructor: unregisters the type, then the base destructor)
void CastFunctorFactory_Destruct(CastFunctorFactory* factory)
{
    factory->vtable = DAT_142da35d8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x15);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace f4m_1413e85c0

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

// @f4 0x1413e8660
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>::`scalar deleting destructor'
namespace f4m_1413e8670 {
// GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21>
struct CastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da35d8[];  // ConcreteDelayFunctorFactory<CastFunctor, 21> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(CastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<CastFunctor,21>, virtual slot 0 (scalar deleting destructor)
CastFunctorFactory* CastFunctorFactory_ScalarDeletingDestructor(CastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da35d8;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x15);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413e8670

// @f4 0x1413e86d0
// BSScript::NativeFunction0<SpellItem,bool>::`scalar deleting destructor'
namespace f4m_1413e86e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413e86e0

// @f4 0x1413e8730
// BSScript::NativeFunction2<SpellItem,bool,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e8740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413e8740

// @f4 0x1413e8790
// BSScript::NativeFunction3<SpellItem,bool,TESObjectREFR *,Actor *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e87a0 {
// Scalar deleting destructor for a BSScript native function object: run the
// object's destructor, then release the object back to the game heap.

void NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* header);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void* BSScript_NativeFunction3_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413e87a0

// @f4 0x1413e87f0
// BSScript::NativeLatentFunction2<SpellItem,void,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e8800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413e8800

// @f4 0x1413e8850
// BSScript::NativeLatentFunction3<SpellItem,void,TESObjectREFR *,Actor *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e8860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413e8860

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

// @f4 0x1413e8940
// BSScript::NativeFunction0<SpellItem,bool>::StubHandler<bool,0,BSScript::NativeFunction0<SpellItem,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e8950 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413e8950
{
	TypeInfo_1413e8950() {}
	explicit TypeInfo_1413e8950(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e8950
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e8950(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413e8950(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e8950() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e8950& operator=(Variable_1413e8950&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413e8950 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413e8950& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e8950 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e8950

// @f4 0x1413e8a00
// BSScript::NativeFunction2<SpellItem,bool,TESObjectREFR *,TESObjectREFR *>::StubHandler<bool,TESObjectREFR *,TESObjectREFR *,0,BSScript::NativeFunction2<SpellItem,bool,TESObjectREFR *,TESObjectREFR *>:   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e8a10 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1413e8a10;

// The native function's two arguments; only passed on here.
struct Param1_1413e8a10;
struct Param2_1413e8a10;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413e8a10
{
	TypeInfo_1413e8a10() {}
	explicit TypeInfo_1413e8a10(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e8a10
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e8a10(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413e8a10(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e8a10() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e8a10& operator=(Variable_1413e8a10&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413e8a10 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction2_StubHandler_CallStub(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413e8a10*, Param2_1413e8a10*),
	Param1_1413e8a10* p1, Param2_1413e8a10* p2,
	VirtualMachine_1413e8a10* apVM, unsigned int auiStackID, Variable_1413e8a10& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e8a10 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e8a10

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

// @f4 0x1413e8c50
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::CastFunctor,21>::GetFunctorType   bgsgamescriptdelayfunctor.h:140
namespace f4m_1413e8c60 {
namespace GameScript {
namespace {
class CastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kCastFunctorTypeID = 21;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<CastFunctor, kCastFunctorTypeID>*)
{
    return kCastFunctorTypeID;
}
}
}   // namespace f4m_1413e8c60

// @f4 0x1413e8c60
// GameScript::`anonymous namespace'::CastFunctor::GetType   bgsspellitembindings.cpp:90
namespace f4m_1413e8c70 {
namespace GameScript {
namespace {
class CastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const CastFunctor*)
{
    return 21;
}
}
}   // namespace f4m_1413e8c70

// @f4 0x1413e8c70
// BSScript::NativeFunction0<SpellItem,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e8c80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e8c80

// @f4 0x1413e8c80
// BSScript::NativeFunction2<SpellItem,bool,TESObjectREFR *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e8c90 {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413e8c90

// @f4 0x1413e8c90
// BSScript::NativeFunction3<SpellItem,bool,TESObjectREFR *,Actor *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e8ca0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e8ca0

// @f4 0x1413e8ca0
// GameScript::`anonymous namespace'::CastFunctor::IsLatent   bgsspellitembindings.cpp:83
namespace f4m_1413e8cb0 {
// Always true (a trivial override).
bool GameScript_CastFunctor_IsLatent()
{
    return true;
}
}   // namespace f4m_1413e8cb0

// @f4 0x1413e8cb0
// BSScript::SelfTraits<SpellItem>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413e8cc0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413e8cc0

// @f4 0x1413e8cc0
// BSScript::NativeFunction0<SpellItem,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e8cd0 {
class SpellItem;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<SpellItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<SpellItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e8cd0

// @f4 0x1413e8d20
// BSScript::NativeFunction2<SpellItem,bool,TESObjectREFR *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e8d30 {
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<SpellItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e8d30

// @f4 0x1413e8e00
// BSScript::NativeFunction3<SpellItem,bool,TESObjectREFR *,Actor *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e8e10 {
class Actor;
class SpellItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction3_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, Actor* arg2, TESObjectREFR* arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<SpellItem, bool, TESObjectREFR*, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    Actor* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    TESObjectREFR* arg3 = 2 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page), vm) : nullptr;
    return NativeFunction3_StubHandler_CallStub(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413e8e10

// @f4 0x142ad9d10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad9d20 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad9d20

// @f4 0x142ad9d30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad9d40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad9d40

// @f4 0x142ad9d50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad9d60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad9d60

// @f4 0x142ad9d60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad9d70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad9d70

// @f4 0x142ad9d80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad9d90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad9d90

// @f4 0x142ad9da0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad9db0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad9db0

// @f4 0x142ad9dc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad9dd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad9dd0

// @f4 0x142ad9de0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9df0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad9df0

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

// @f4 0x142ad9e40
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad9e50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad9e50

// @f4 0x142ad9e70
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad9e80 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad9e80

// @f4 0x142ad9ea0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad9eb0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad9eb0

// @f4 0x142ad9ed0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad9ee0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad9ee0

// @f4 0x142ad9f00
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad9f10 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad9f10

// @f4 0x142ad9f30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad9f40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade8d4;
extern float DAT_145ade8d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade8d4 = fBS2HkScaleSC_f;
	DAT_145ade8d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad9f40

// @f4 0x142ad9f60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad9f70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade8c4;
extern float DAT_145ade8c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade8c4 = fHk2BSScaleSC;
	DAT_145ade8c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad9f70

// @f4 0x142bf9ba0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9bb0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf9bb0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf9bb0

// @f4 0x142bf9c30
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9c40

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

// @f4 0x142bf9c70
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9c80

// @f4 0x142bf9c80
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9c90

// @f4 0x142bf9c90
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9ca0

// @f4 0x142bf9ca0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9cb0

// @f4 0x142bf9cb0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9cc0
