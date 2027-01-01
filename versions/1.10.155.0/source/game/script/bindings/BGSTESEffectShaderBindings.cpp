#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e8f90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413e8fa0 {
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
}   // namespace f4m_1413e8fa0

// @f4 0x1413e8fb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413e8fc0 {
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
}   // namespace f4m_1413e8fc0

// @f4 0x1413e9160
// GameScript::`anonymous namespace'::mem_EffectShader_Stop   bgsteseffectshaderbindings.cpp:58
namespace f4m_1413e9170 {
struct FixedString_1413e9170
{
    const char* data;
};

void BSFixedString_ctor(FixedString_1413e9170* self) throw();
void BSFixedString_dtor(FixedString_1413e9170* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413e9170 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413e9170
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Log(Internal::CachedErrorMessageImpl<const char*>* msg, uint32_t a, uint32_t severity);
    void GameScript_mem_EffectShader_Stop(uint32_t id, void* unused, void* object);
};

}

extern const char DAT_142da3aa8[];
extern void* DAT_1458cee98;
void ProcessLists_FinishShaderEffect(void* a, void* b);
void BSScript::Logger_1413e9170::GameScript_mem_EffectShader_Stop(uint32_t id, void* unused, void* object)
{
    if (object)
    {
        ProcessLists_FinishShaderEffect(DAT_1458cee98, object);
        return;
    }
    {
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg(DAT_142da3aa8);
    Log(&msg, id, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
    }
}
}   // namespace f4m_1413e9170

// @f4 0x1413e9200
// GameScript::BindTESEffectShaderTypeToScript   bgsteseffectshaderbindings.cpp:69
namespace f4m_1413e9210 {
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

// Reports entry 88 as "EffectShader".  src: STRING "EffectShader"
void GameScript_BindTESEffectShaderTypeToScript(Holder* holder)
{
    holder->sink->Report(88, "EffectShader");
}
}   // namespace f4m_1413e9210

// @f4 0x1413e9370
// <lambda_7ca041664d21d0bb5bc356c1b5f3ece7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e9380 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7ca04166_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9380

// @f4 0x1413e93f0
// <lambda_0bc39e61fc5e1368e2cb219a5163bc0c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413e9400 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0bc39e61_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e9400

// @f4 0x1413e9480
// <lambda_405d0fc3e4e794113184a218d7625700>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e9490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_405d0fc3_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e9490

// @f4 0x1413e94d0
// <lambda_405d0fc3e4e794113184a218d7625700>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e94e0 {
// An entry of the store. Only the kind word this unit reads is named; the
// entry's class sits in bits 28-30 of that word.
struct StoreEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t kind;   // 0x0c
};

// The global store the entry is filed in. Only the table that starts at 0x100
// is named; the rest of the store is not touched here.
struct EntryStore {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t table;   // 0x100
};

extern "C" EntryStore* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(void* table, StoreEntry* entry);

// Files the entry in the store when its kind word says it belongs to one of the
// shared classes, then re-checks the word before reporting success.
// src: reasoned name (the kind check and the store lookup are shared by the
// whole family of functors around this block).
bool lambda_405d0fc3(StoreEntry** slot)
{
    EntryStore* store = DAT_1438ccfd0;
    StoreEntry* entry = *slot;

    switch (entry->kind & 0x70000000u) {
    case 0x10000000u:
    case 0x20000000u:
        BSResource_EntryDBBase_ForceLoadEntry(&store->table, entry);
        if (entry->kind & 0x70000000u) {
            if (entry->kind)
                return true;
        }
        break;
    }
    return true;
}
}   // namespace f4m_1413e94e0

// @f4 0x1413e9550
// <lambda_b2925ff1dcff80fd936a12a63c771c21>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413e9560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b2925ff1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e9560

// @f4 0x1413e9570
// <lambda_b2925ff1dcff80fd936a12a63c771c21>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413e9580 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_b2925ff1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e9580

// @f4 0x1413e97e0
// BSScript::NativeFunction1<TESEffectShader,void,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e97f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e97f0

// @f4 0x1413e9840
// BSScript::NativeFunction2<TESEffectShader,void,TESObjectREFR *,float>::`scalar deleting destructor'
namespace f4m_1413e9850 {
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
}   // namespace f4m_1413e9850

// @f4 0x1413e98a0
// BSScript::NativeFunction1<TESEffectShader,void,TESObjectREFR *>::StubHandler<void,TESObjectREFR *,0,BSScript::NativeFunction1<TESEffectShader,void,TESObjectREFR *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e98b0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e98b0)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e98b0(void* stack, NativeFunction1413e98b0 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace f4m_1413e98b0

// @f4 0x1413e9980
// BSScript::NativeFunction2<TESEffectShader,void,TESObjectREFR *,float>::StubHandler<void,TESObjectREFR *,float,0,BSScript::NativeFunction2<TESEffectShader,void,TESObjectREFR *,float>::DummyStruct>::Cal   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e9990 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction2_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* extra, float secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e9990

// @f4 0x1413e9a80
// BSScript::TypeTraits<TESEffectShader *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413e9a90 {
// Forward declarations from PDB 1.10.155
struct TESEffectShader; // src: PDB 1.10.155

struct BSScriptVariable // src: PDB 1.10.155
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject // src: PDB 1.10.155
{
};

struct ObjectReference // src: PDB 1.10.155
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(BSScriptVariable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

// BSScript::TypeTraits<TESEffectShader * __ptr64>::ExtractFromVariable  // src: PDB 1.10.155
TESEffectShader* BSScript_TypeTraits_ExtractFromVariable(BSScriptVariable* akVar, void* arVM)
{
    TESEffectShader* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0x58, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = (TESEffectShader*)((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0x58, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1413e9a90

// @f4 0x1413e9b40
// BSScript::NativeFunction1<TESEffectShader,void,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e9b50 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413e9b50

// @f4 0x1413e9b50
// BSScript::NativeFunction2<TESEffectShader,void,TESObjectREFR *,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e9b60 {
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
}   // namespace f4m_1413e9b60

// @f4 0x1413e9b60
// BSScript::SelfTraits<TESEffectShader>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413e9b70 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413e9b70

// @f4 0x1413e9b70
// BSScript::NativeFunction1<TESEffectShader,void,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e9b80 {
class TESEffectShader;
class TESObjectREFR;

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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESEffectShader, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e9b80

// @f4 0x1413e9c10
// BSScript::NativeFunction2<TESEffectShader,void,TESObjectREFR *,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e9c20 {
class TESEffectShader;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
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
bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    float arg2 = 1 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : 0.0f;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e9c20

// @f4 0x1413e9d00
// BSScript::TypeTraits<TESEffectShader *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413e9d10 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413e9d10_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413e9d10_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413e9d10(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x58, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413e9d10

// @f4 0x142ada2c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ada2d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ada2d0

// @f4 0x142ada2d0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ada2e0 {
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
}   // namespace f4m_142ada2e0

// @f4 0x142ada300
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ada310 {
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
}   // namespace f4m_142ada310

// @f4 0x142ada330
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ada340 {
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
}   // namespace f4m_142ada340

// @f4 0x142ada360
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ada370 {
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
}   // namespace f4m_142ada370

// @f4 0x142ada390
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ada3a0 {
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
}   // namespace f4m_142ada3a0

// @f4 0x142ada3c0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ada3d0 {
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
}   // namespace f4m_142ada3d0

// @f4 0x142bf9db0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9dc0 {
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
}   // namespace f4m_142bf9dc0

// @f4 0x142bf9e30
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9e40

// @f4 0x142bf9e40
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9e50

// @f4 0x142bf9e50
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9e60

// @f4 0x142bf9e60
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9e70

// @f4 0x142bf9e70
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9e80

// @f4 0x142bf9e80
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9e90
