#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>

// @f4 0x1413b78c0
// GameScript::`anonymous namespace'::mem_SoundCategory_Pause   bgsbgssoundcategorybindings.cpp:27
namespace f4m_1413b78d0 {
struct EventSource;
struct SourceScope {
    uint64_t unk00;
};
void BSSoundCategoryHandle_ctor(SourceScope* scope, EventSource* source);
void BSSoundCategoryHandle_Pause(SourceScope* scope, void* a, void* b);

struct SourceOwnerBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct EventSource {
    uint64_t unk00;
};

struct SourceOwner : SourceOwnerBase, EventSource {
};

// Opens a scope on owner's event source and fires it with no arguments.
void GameScript_mem_SoundCategory_Pause(void* unused1, void* unused2, SourceOwner* owner) {
    SourceScope scope;
    BSSoundCategoryHandle_ctor(&scope, owner);
    BSSoundCategoryHandle_Pause(&scope, 0, 0);
}
}   // namespace f4m_1413b78d0

// @f4 0x1413b7900
// GameScript::`anonymous namespace'::mem_SoundCategory_UnPause   bgsbgssoundcategorybindings.cpp:41
namespace f4m_1413b7910 {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee
extern "C" void BSSoundCategoryHandle_Unpause(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name
//
// The unused first two parameters are what put the live argument in r8; the
// 8-byte local is then allocated in r8's home slot (`lea rcx,[rsp+0x40]`).
void GameScript_mem_SoundCategory_UnPause(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Unpause(&kWrapper, NULL, NULL);
}
}   // namespace f4m_1413b7910

// @f4 0x1413b7940
// GameScript::`anonymous namespace'::mem_SoundCategory_Mute   bgsbgssoundcategorybindings.cpp:54
namespace f4m_1413b7950 {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee (sibling of
// BSSoundCategoryHandle_Unpause)
extern "C" void BSSoundCategoryHandle_Mute(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name (sibling of 0x1413b7910; differs only in the finisher)
void GameScript_mem_SoundCategory_Mute(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Mute(&kWrapper, NULL, NULL);
}
}   // namespace f4m_1413b7950

// @f4 0x1413b7980
// GameScript::`anonymous namespace'::mem_SoundCategory_UnMute   bgsbgssoundcategorybindings.cpp:67
namespace f4m_1413b7990 {
// Stores the object pointer in the holder.  src: reasoned name
extern "C" void* BSSoundCategoryHandle_ctor(void* aHolder, void* aObject);

// Applies the holder's state to its object.  src: reasoned name
extern "C" void BSSoundCategoryHandle_Unmute(void* aHolder, unsigned char aFlag, unsigned short aMode);

// The temporary holder.  src: reasoned name
struct Holder
{
    void* m_pObject;  // 0x00
};

// Builds a temporary reference to the owner's sub-object.
// src: reasoned name
void GameScript_mem_SoundCategory_UnMute(void* a1, void* a2, void* a3)
{
    Holder holder;
    BSSoundCategoryHandle_ctor(&holder, a3 != NULL ? (char*)a3 + 0x30 : NULL);
    BSSoundCategoryHandle_Unmute(&holder, 0, 0);
}
}   // namespace f4m_1413b7990

// @f4 0x1413b79c0
// GameScript::`anonymous namespace'::mem_SoundCategory_SetVolume   bgsbgssoundcategorybindings.cpp:81
namespace f4m_1413b79d0 {
struct Object_1413b79d0;

struct Object_1413b79d0
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSSoundCategoryHandle_ctor(void*, void*, Object_1413b79d0*);
void BSSoundCategoryHandle_SetVolume(void*, float);

void GameScript_mem_SoundCategory_SetVolume(void* apArg1, void* apArg2, Object_1413b79d0* apArg3, float apArg4)
{
    __int64 tmp;
    void* value;
    if (apArg3 != 0)
    {
        value = &apArg3->m30;
    }
    else
    {
        value = 0;
    }
    BSSoundCategoryHandle_ctor(&tmp, value, apArg3);
    BSSoundCategoryHandle_SetVolume(&tmp, apArg4);
}
}   // namespace f4m_1413b79d0

// @f4 0x1413b7a00
// GameScript::`anonymous namespace'::mem_SoundCategory_SetFrequency   bgsbgssoundcategorybindings.cpp:95
namespace f4m_1413b7a10 {
// Interface part of the holder, at offset 0x30.
struct Target1413b7a10 {
    void* vtbl;
};

struct Holder1413b7a10 {
    char pad00[0x30];
    Target1413b7a10 target;
};

// Small handle built on the stack around a target.
struct TargetHandle1413b7a10 {
    void* ref;

    void BSSoundCategoryHandle_ctor(Target1413b7a10* target);
    void BSSoundCategoryHandle_SetFrequency(float value);
};

// Wraps the holder's target in a handle (none for a null holder) and passes the value to it.
// src: reasoned (FUN_ placeholder until the owning class is known)
void GameScript_mem_SoundCategory_SetFrequency(void* unused0, void* unused1, Holder1413b7a10* holder, float value)
{
    TargetHandle1413b7a10 handle;
    handle.BSSoundCategoryHandle_ctor(holder ? &holder->target : 0);
    handle.BSSoundCategoryHandle_SetFrequency(value);
}
}   // namespace f4m_1413b7a10

// @f4 0x1413b7a40
// GameScript::BindBGSSoundCategoryTypeToScript   bgsbgssoundcategorybindings.cpp:108
namespace f4m_1413b7a50 {
// src: STRING "SoundCategory" (the script object type name it passes); reasoned name. It forwards the type id 0x86 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSoundCategoryTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x86, "SoundCategory");
}
}   // namespace f4m_1413b7a50

// @f4 0x1413b7e60
// BSScript::NativeFunction0<BGSSoundCategory,void>::NativeFunction0<BGSSoundCategory,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413b7e70 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9ba38[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9ba38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b7e70

// @f4 0x1413b7ee0
// BSScript::NativeFunction1<BGSSoundCategory,void,float>::NativeFunction1<BGSSoundCategory,void,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413b7ef0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9bb18[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9bb18;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413b7ef0

// @f4 0x1413b7fa0
// BSScript::NativeFunction0<BGSSoundCategory,void>::`scalar deleting destructor'
namespace f4m_1413b7fb0 {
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
}   // namespace f4m_1413b7fb0

// @f4 0x1413b8000
// BSScript::NativeFunction1<BGSSoundCategory,void,float>::`scalar deleting destructor'
namespace f4m_1413b8010 {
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
}   // namespace f4m_1413b8010

// @f4 0x1413b8060
// BSScript::NativeFunction0<BGSSoundCategory,void>::StubHandler<void,0,BSScript::NativeFunction0<BGSSoundCategory,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413b8070 {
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

typedef void (*NativeFunction1413b8070)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b8070(void* stack, NativeFunction1413b8070 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (argument)
        function(vm, stackID, argument);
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
}   // namespace f4m_1413b8070

// @f4 0x1413b8140
// BSScript::NativeFunction1<BGSSoundCategory,void,float>::StubHandler<void,float,0,BSScript::NativeFunction1<BGSSoundCategory,void,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413b8150 {
struct BSScriptValue;

extern "C" void BSScript_Variable_Assign(BSScriptValue* self, const BSScriptValue* other);
extern "C" void BSScript_Variable_Cleanup(BSScriptValue* self);

// A 16-byte script value: the first word is the tagged representation (a small
// immediate value or a tagged pointer) and the second the payload that the tag
// describes.  The destructor and the assignment are the engine's own routines.
// src: reasoned name (tagged script value, tagged-immediate shape in the code)
struct BSScriptValue {
    union {
        uint64_t representation;
        uint32_t type;
    };
    void* payload;

    BSScriptValue() {
        representation = 0;
        type = 0;
        payload = 0;
    }

    BSScriptValue& operator=(const BSScriptValue& other) {
        BSScript_Variable_Assign(this, &other);
        return *this;
    }

    void swap(BSScriptValue& other) {
        uint64_t tag = representation;
        uint64_t otherTag = other.representation;
        other.representation = tag;
        void* otherData = other.payload;
        representation = otherTag;
        void* data = payload;
        payload = otherData;
        other.payload = data;
    }

    ~BSScriptValue() { BSScript_Variable_Cleanup(this); }
};

extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* a1, void* a4, float value);
extern "C" void atexit_f(void* registration);

extern "C" BSScriptValue DAT_145a69250;
extern "C" uint32_t DAT_145a69260;
extern "C" uint8_t QNoneValue_2_destroy_noneVar_2;

typedef void (*VisitFunc)(void* context, int mode, void* hit, float value);

// Looks the hit up, reports it through the visitor and hands the caller a copy
// of the cached script value.
extern "C" bool NativeFunction1_StubHandler_CallStub(void* a1, VisitFunc visit, float value, void* a4, int mode,
                              BSScriptValue* out) {
    bool ok = true;
    void* hit = BSScript_TypeTraits_ExtractFromVariable(a1, a4, value);
    if (hit)
        visit(a4, mode, hit, value);
    else
        ok = false;

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        new (static_cast<void*>(&DAT_145a69250)) BSScriptValue();
        atexit_f(&QNoneValue_2_destroy_noneVar_2);
    }

    BSScriptValue temp;
    temp = DAT_145a69250;
    temp.swap(*out);
    return ok;
}
}   // namespace f4m_1413b8150

// @f4 0x1413b8220
// BSScript::TypeTraits<BGSSoundCategory *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413b8230 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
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

extern HandlePolicy_1412c7e30* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1412c7e30* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x86u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x86u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b8230

// @f4 0x1413b82e0
// BSScript::NativeFunction0<BGSSoundCategory,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b82f0 {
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
}   // namespace f4m_1413b82f0

// @f4 0x1413b82f0
// BSScript::NativeFunction1<BGSSoundCategory,void,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b8300 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b8300

// @f4 0x1413b8300
// BSScript::SelfTraits<BGSSoundCategory>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413b8310 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413b8310

// @f4 0x1413b8310
// BSScript::NativeFunction0<BGSSoundCategory,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b8320 {
class BGSSoundCategory;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategory, void>::Callback callback,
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

template bool NativeFunction0<BGSSoundCategory, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8320

// @f4 0x1413b8370
// BSScript::NativeFunction1<BGSSoundCategory,void,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b8380 {
class BGSSoundCategory;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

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

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategory, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundCategory, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8380

// @f4 0x1413b8410
// BSScript::TypeTraits<BGSSoundCategory *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413b8420 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413b8420_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b8420_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b8420(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x86, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b8420

// @f4 0x142ad8060
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad8070 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad8070

// @f4 0x142ad8090
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad80a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad80a0

// @f4 0x142ad80c0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad80d0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad80d0

// @f4 0x142ad80f0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad8100 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad8100

// @f4 0x142ad8120
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad8130 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad8130

// @f4 0x142bf90d0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf90e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf90e0

// @f4 0x142bf90e0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf90f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf90f0

// @f4 0x142bf90f0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9100

// @f4 0x142bf9100
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9110

// @f4 0x142bf9110
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9120
