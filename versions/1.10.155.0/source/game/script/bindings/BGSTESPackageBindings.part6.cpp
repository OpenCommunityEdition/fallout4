#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x141447d10
// GameScript::`anonymous namespace'::mem_Package_GetTemplate   bgstespackagebindings.cpp:27
namespace f4m_141447d20 {
// src: reasoned layout: the looked-up record keeps a pointer at +0x30
struct Record_141447d20 {
    void* unk00[6];
    void* value;  // 30
};

Record_141447d20* TESPackage_GetCustomPackageData(void* key);

// src: reasoned; looks up the third argument and returns the record's +0x30 pointer, or null. Name unknown.
void* GameScript_mem_Package_GetTemplate(void* unused0, void* unused1, void* key)
{
    Record_141447d20* record = TESPackage_GetCustomPackageData(key);
    return record ? record->value : 0;
}
}   // namespace f4m_141447d20

// @f4 0x141447d40
// GameScript::BindTESPackageTypeToScript   bgstespackagebindings.cpp:41
namespace f4m_141447d50 {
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

// Reports entry 82 as "Package".  src: STRING "Package"
void GameScript_BindTESPackageTypeToScript(Holder* holder)
{
    holder->sink->Report(82, "Package");
}
}   // namespace f4m_141447d50

// @f4 0x141447f30
// `GameScript::BindTESPackageToScript'::`2'::mem_Package_GetOwningQuest::Package_GetOwningQuest   bgstespackagebindings.cpp:50
namespace f4m_141447f40 {
struct Record_141447f40
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

unsigned __int64 f_2_mem_Package_GetOwningQuest_Package_GetOwningQuest(void*, void*, const Record_141447f40* self)
{
    return self->value;
}
}   // namespace f4m_141447f40

// @f4 0x141448510
// BSScript::Internal::BindCObject<TESPackage>   bsscripttypetraitsobject.inl:21
namespace f4m_141448520 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Resolve(uint64_t* key, uint32_t* id);
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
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
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_141448520

// @f4 0x141448810
// BSScript::NativeFunction0<TESPackage,TESQuest *>::`scalar deleting destructor'
namespace f4m_141448820 {
struct MemoryManager;
struct NativePackageFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void NF_util_NativeFunctionBase_dtor(NativePackageFunction* function);

struct NativePackageFunction
{
    NativePackageFunction* BSScript_NativeFunction0_scalar_deleting_destructor(uint32_t deleteFlags);
};

NativePackageFunction* NativePackageFunction::BSScript_NativeFunction0_scalar_deleting_destructor(uint32_t deleteFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141448820

// @f4 0x141448870
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::`scalar deleting destructor'
namespace f4m_141448880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_141448880

// @f4 0x141448a10
// BSScript::TypeTraits<TESPackage *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_141448a20 {
struct ScriptObjectRef_141448a20 {
    void* obj;
};

struct HandlePolicy_141448a20 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_141448a20* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_141448a20* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_141448a20(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x52)
void* UnpackScriptForm_141448a20(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_141448a20(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x52u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x52u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141448a20

// @f4 0x141448ad0
// BSScript::NativeFunction0<TESPackage,TESQuest *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141448ae0 {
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
}   // namespace f4m_141448ae0

// @f4 0x141448ae0
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141448af0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141448af0

// @f4 0x141448b00
// BSScript::NativeFunction0<TESPackage,TESQuest *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141448b10 {
class TESPackage;
class TESQuest;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, TESQuest*>::Callback callback,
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

template bool NativeFunction0<TESPackage, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b10

// @f4 0x141448b60
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141448b70 {
class TESPackage;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, const TESPackage*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_2(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESPackage, const TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b70

// @f4 0x141448bc0
// BSScript::TypeTraits<TESPackage *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_141448bd0 {
struct ScriptVariable;
struct ScriptObject;

struct ObjectHandlePolicy
{
    virtual ~ObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* BSScript_Object_pHandlePolicy;

uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* value);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptVariable* value);
uint64_t BSScript_Object_GetHandle(const ScriptObject* object);

inline bool IsScriptObject(const ScriptVariable* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_TypeMatches(const ScriptVariable* value)
{
    const bool isObject = IsScriptObject(value);
    if (isObject)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(value);
        if (object && BSScript_Object_pHandlePolicy->IsType(0x52, BSScript_Object_GetHandle(object)))
        {
            return true;
        }
        return false;
    }
    return isObject;
}
}   // namespace f4m_141448bd0

// @f4 0x142adc810
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142adc820 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142adc820
