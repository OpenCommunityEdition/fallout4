#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1412c7870
// GameScript::`anonymous namespace'::mem_InstanceNamingRules_MergeWith   bgsbgsinstancenamingrulesbindings.cpp:33
namespace f4m_1412c7880 {
// The base error-message constructor and destructor.  src: traced callee
extern "C" void BSScript_ICachedErrorMessage_ctor(void* pError);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* pError);
// The name half of the message block, constructed and destroyed in place.
// src: traced callee
extern "C" void* BSFixedString_ctor(void* pName);

// The concrete "const char*" error message vtable.  src: RTTI
extern "C" char DAT_142d8dce0[];
// "Cannot merge an InstanceNamingRules form with a None object".
// src: string in the executable
extern "C" char DAT_142d8dcf0[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* pError, int32_t iId, int32_t iFlags);  // +0x1e0
};

// A cached error message: the vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* m_pVtable;       // +0x00
    const char* m_pText;   // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;     // +0x00
    char name[8];          // +0x10
};

// Merges another rule set into this one.  src: string ("Cannot merge an
// InstanceNamingRules form with a None object")
extern "C" void BGSInstanceNamingRules_MergeWith(void* pTarget, void* pSource);

// Merges the other rule set, or reports the None argument as an error.
// src: string ("Cannot merge an InstanceNamingRules form with a None object")
void GameScript_mem_InstanceNamingRules_MergeWith(void* self, uint32_t uiId, void* pTarget, void* pSource)
{
    if (pSource != NULL)
    {
        BGSInstanceNamingRules_MergeWith(pTarget, pSource);
    }
    else
    {
        ErrorBlock block;
        BSScript_ICachedErrorMessage_ctor(&block.error);
        block.error.m_pVtable = DAT_142d8dce0;
        block.error.m_pText = DAT_142d8dcf0;
        BSFixedString_ctor(block.name);

        (*(TargetVtbl**)self)->send(self, &block.error, uiId, 2);
        ((BSFixedString*)block.name)->~BSFixedString();
        BSScript_ICachedErrorMessage_dtor(&block.error);
    }
}
}   // namespace f4m_1412c7880

// @f4 0x1412c7910
// GameScript::BindBGSInstanceNamingRulesTypeToScript   bgsbgsinstancenamingrulesbindings.cpp:49
namespace f4m_1412c7920 {
// src: STRING "InstanceNamingRules" (the script object type name it passes); reasoned name. It forwards the type id 0x93 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSInstanceNamingRulesTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x93, "InstanceNamingRules");
}
}   // namespace f4m_1412c7920

// @f4 0x1412c79f0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [60]>   bsscriptivirtualmachine.h:548
namespace f4m_1412c7a00 {
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

namespace BSScript {

// The interface base is novtable: its out-of-line constructor installs the vptr.
struct __declspec(novtable) ICachedErrorMessage {
    virtual void GetMessage() = 0;
    ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
};

namespace Internal {

// The reference-counted message storage subobject.
struct CachedErrorMessageStorage {
    void* holder;
    uint64_t reserved;
    CachedErrorMessageStorage() { BSFixedString_ctor(this); }
};

// src: RTTI (??_7?$CachedErrorMessageImpl@PEBD@Internal@BSScript@@6B@)
template <typename T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    virtual void GetMessage() {}
    CachedErrorMessageImpl(T text) : message(text) {}
    T message;
    CachedErrorMessageStorage storage;
};

} // namespace Internal
} // namespace BSScript

// The reporting interface; reportError is virtual slot 0x1e0 / 8 = 60.
class ScriptErrorReporter {
public:
    virtual void diagnostic00() = 0;
    virtual void diagnostic01() = 0;
    virtual void diagnostic02() = 0;
    virtual void diagnostic03() = 0;
    virtual void diagnostic04() = 0;
    virtual void diagnostic05() = 0;
    virtual void diagnostic06() = 0;
    virtual void diagnostic07() = 0;
    virtual void diagnostic08() = 0;
    virtual void diagnostic09() = 0;
    virtual void diagnostic10() = 0;
    virtual void diagnostic11() = 0;
    virtual void diagnostic12() = 0;
    virtual void diagnostic13() = 0;
    virtual void diagnostic14() = 0;
    virtual void diagnostic15() = 0;
    virtual void diagnostic16() = 0;
    virtual void diagnostic17() = 0;
    virtual void diagnostic18() = 0;
    virtual void diagnostic19() = 0;
    virtual void diagnostic20() = 0;
    virtual void diagnostic21() = 0;
    virtual void diagnostic22() = 0;
    virtual void diagnostic23() = 0;
    virtual void diagnostic24() = 0;
    virtual void diagnostic25() = 0;
    virtual void diagnostic26() = 0;
    virtual void diagnostic27() = 0;
    virtual void diagnostic28() = 0;
    virtual void diagnostic29() = 0;
    virtual void diagnostic30() = 0;
    virtual void diagnostic31() = 0;
    virtual void diagnostic32() = 0;
    virtual void diagnostic33() = 0;
    virtual void diagnostic34() = 0;
    virtual void diagnostic35() = 0;
    virtual void diagnostic36() = 0;
    virtual void diagnostic37() = 0;
    virtual void diagnostic38() = 0;
    virtual void diagnostic39() = 0;
    virtual void diagnostic40() = 0;
    virtual void diagnostic41() = 0;
    virtual void diagnostic42() = 0;
    virtual void diagnostic43() = 0;
    virtual void diagnostic44() = 0;
    virtual void diagnostic45() = 0;
    virtual void diagnostic46() = 0;
    virtual void diagnostic47() = 0;
    virtual void diagnostic48() = 0;
    virtual void diagnostic49() = 0;
    virtual void diagnostic50() = 0;
    virtual void diagnostic51() = 0;
    virtual void diagnostic52() = 0;
    virtual void diagnostic53() = 0;
    virtual void diagnostic54() = 0;
    virtual void diagnostic55() = 0;
    virtual void diagnostic56() = 0;
    virtual void diagnostic57() = 0;
    virtual void diagnostic58() = 0;
    virtual void diagnostic59() = 0;
    virtual void reportError(BSScript::ICachedErrorMessage* error, int code, int subcode) = 0;

    void BSScript_IVirtualMachine_PostErrorToLogger(const char* text, int code, int subcode);
};

void ScriptErrorReporter::BSScript_IVirtualMachine_PostErrorToLogger(const char* text, int code, int subcode) {
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    reportError(&error, code, subcode);
    BSFixedString_dtor(&error.storage);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_1412c7a00

// @f4 0x1412c7a80
// BSScript::Internal::CachedErrorMessageImpl<char const *>::CachedErrorMessageImpl<char const *>   bsscripterrorlogger.h:211
namespace f4m_1412c7a90 {
extern char DAT_142d8dce0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8dce0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412c7a90

// @f4 0x1412c7bc0
// BSScript::Internal::CachedErrorMessageImpl<char const *>::~CachedErrorMessageImpl<char const *>
namespace f4m_1412c7bd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1412c7bd0

// @f4 0x1412c7c00
// BSScript::Internal::CachedErrorMessageImpl<char const *>::`scalar deleting destructor'
namespace f4m_1412c7c10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412c7c10 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412c7c10* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412c7c10* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412c7c10* CachedErrorMessageImpl1412c7c10::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412c7c10

// @f4 0x1412c7c70
// BSScript::NativeFunction1<BGSInstanceNamingRules,void,BGSInstanceNamingRules const *>::`scalar deleting destructor'
namespace f4m_1412c7c80 {
struct Resource;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NF_util_NativeFunctionBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Resource* BSScript_NativeFunction1_scalar_deleting_destructor(Resource* resource, uint32_t destructionFlags)
{
    NF_util_NativeFunctionBase_dtor(resource);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
    return resource;
}
}   // namespace f4m_1412c7c80

// @f4 0x1412c7cd0
// BSScript::NativeFunction1<BGSInstanceNamingRules,void,BGSInstanceNamingRules const *>::StubHandler<void,BGSInstanceNamingRules const *,0,BSScript::NativeFunction1<BGSInstanceNamingRules,void,BGSInstan   bsscriptnativefunctionimpl.inl:112
namespace f4m_1412c7ce0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction1_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1412c7ce0

// @f4 0x1412c7db0
// BSScript::TypeTraits<void>::CreateVarFromValue   bsscripttypetraits.h:135
namespace f4m_1412c7dc0 {
struct Object_1412c7dc0
{
    union
    {
        uint64_t unk00;        
        uint32_t unk04;        
    };                         
    uint64_t unk08;            
    uint32_t unk10;            
};

extern Object_1412c7dc0 DAT_145a69250;
extern uint8_t QNoneValue_2_destroy_noneVar_2;

void atexit_f(void* arg);
void BSScript_Variable_Assign(Object_1412c7dc0* entry, Object_1412c7dc0* state);

Object_1412c7dc0* BSScript_TypeTraits_CreateVarFromValue(Object_1412c7dc0* entry)
{
    uint32_t flags = DAT_145a69250.unk10;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk04 = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69250.unk10 = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar_2);
    }
    entry->unk00 = 0;
    (&entry->unk04)[0] = 0;
    entry->unk08 = 0;
    BSScript_Variable_Assign(entry, &DAT_145a69250);
    return entry;
}
}   // namespace f4m_1412c7dc0

// @f4 0x1412c7e20
// BSScript::TypeTraits<BGSInstanceNamingRules *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1412c7e30 {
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
void* UnpackScriptForm_1412c7e30(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x93u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c7e30

// @f4 0x1412c7ee0
// BSScript::TypeTraits<BGSInstanceNamingRules const *>::ExtractFromVariable   bsscripttypetraitsobject.inl:402
namespace f4m_1412c7ef0 {
struct ScriptObjectRef_1412c7ef0 {
    void* obj;
};

struct HandlePolicy_1412c7ef0 {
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

extern HandlePolicy_1412c7ef0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1412c7ef0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1412c7ef0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* UnpackScriptForm_1412c7ef0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7ef0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x93u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x93u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c7ef0

// @f4 0x1412c7fa0
// BSScript::Internal::CachedErrorMessageImpl<char const *>::GetErrorMsg   bsscripterrorlogger.h:216
namespace f4m_1412c7fb0 {
void BSFixedString_ctor_2(char**, char*);
void atexit_f(char*);
void BSFixedString_op_shift_left(char*, char*);
void BSFixedString_op_assign(char*, char*);
extern char QEmptyString_2_destroy_empty[];
extern char DAT_142c4bb83[];
extern char* DAT_1458d4170;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_CachedErrorMessageImpl_GetErrorMsg(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1458d4178;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_1458d4178 = value2;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSFixedString_op_shift_left((arg0 + 0x10), value8);
    }
    BSFixedString_op_assign(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1412c7fb0

// @f4 0x1412c8020
// BSScript::TypeTraits<BGSInstanceNamingRules const *>::GetFromStackFrame   bsscripttypetraitsobject.inl:424
namespace f4m_1412c8030 {
// BSScript_TypeTraits_GetFromStackFrame: when a_index is within range, looks up the element and hands a_arg to it;
// otherwise returns 0.

struct ElementStore;
struct IndexedElement;

IndexedElement* BSScript_Stack_GetStackFrameVariable(ElementStore* a_store, void* a_owner, uint32_t a_index, uint32_t a_flags);
int BSScript_TypeTraits_ExtractFromVariable_2(IndexedElement* a_element, void* a_arg);

struct IndexedOwner
{
    int BSScript_TypeTraits_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg);

    ElementStore* store;
    unsigned char pad08[0x30];
    uint32_t count;
};

int IndexedOwner::BSScript_TypeTraits_GetFromStackFrame(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
    if (a_index < count) {
        return BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(store, this, a_index, a_flags), a_arg);
    }
    return 0;
}
}   // namespace f4m_1412c8030

// @f4 0x1412c8080
// BSScript::NativeFunction1<BGSInstanceNamingRules,void,BGSInstanceNamingRules const *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1412c8090 {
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
}   // namespace f4m_1412c8090

// @f4 0x1412c8090
// BSScript::SelfTraits<BGSInstanceNamingRules>::IsValid   bsscripttypetraits.h:94
namespace f4m_1412c80a0 {
struct Self1412c80a0 {
    void* value;
};

// src: reasoned — true when the pointer field is non-null
bool BSScript_SelfTraits_IsValid(Self1412c80a0* self)
{
    return self->value != 0;
}
}   // namespace f4m_1412c80a0

// @f4 0x1412c80a0
// BSScript::NativeFunction1<BGSInstanceNamingRules,void,BGSInstanceNamingRules const *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1412c80b0 {
class BGSInstanceNamingRules;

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
const BGSInstanceNamingRules* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::Callback callback, const BGSInstanceNamingRules* arg1,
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

template bool NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1412c80b0

// @f4 0x1412c81f0
// BSScript::TypeTraits<BGSInstanceNamingRules *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1412c8200 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1412c8200_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8200_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1412c8200(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x93, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412c8200

// @f4 0x1412c8250
// BSScript::TypeTraits<BGSInstanceNamingRules const *>::TypeMatches   bsscripttypetraitsobject.inl:383
namespace f4m_1412c8260 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1412c8260_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8260_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1412c8260(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x93, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412c8260

// @f4 0x142ad2140
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad2150 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad2150

// @f4 0x142ad2170
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2180 {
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
}   // namespace f4m_142ad2180

// @f4 0x142ad21a0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad21b0 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad21b0

// @f4 0x142ad21d0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad21e0 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad21e0

// @f4 0x142ad2200
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2210 {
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
}   // namespace f4m_142ad2210

// @f4 0x142bf6d40
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6d50

// @f4 0x142bf6d50
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6d60

// @f4 0x142bf6d60
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6d70

// @f4 0x142bf6d70
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6d80

// @f4 0x142bf6d80
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6d90
