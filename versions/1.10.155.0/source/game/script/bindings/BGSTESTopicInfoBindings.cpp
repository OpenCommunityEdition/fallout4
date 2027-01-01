#include "f4_common.h"
#include <utility>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x14144ed30
// <lambda_bd2a90c310ed6872f4601f060bca044d>::operator()   bgsbasealias.h:166
namespace f4m_14144ed40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_bd2a90c3_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14144ed40

// @f4 0x14144ed60
// <lambda_bd2a90c310ed6872f4601f060bca044d>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14144ed70 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_bd2a90c3(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14144ed70

// @f4 0x14144ed90
// GameScript::`anonymous namespace'::mem_TopicInfo_GetOwningQuest   bgstestopicinfobindings.cpp:27
namespace f4m_14144eda0 {
namespace BSScript { class IVirtualMachine; }
class TESQuest;

class TESTopic : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    TESQuest* pOwnerQuest;   // 0x40
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;   // 0x20
};

namespace GameScript {

// src: STRING "GetOwningQuest" (native function of the script class TopicInfo)
TESQuest* mem_TopicInfo_GetOwningQuest(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apTopicInfo)
{
    return apTopicInfo->pParentTopic ? apTopicInfo->pParentTopic->pOwnerQuest : nullptr;
}

}
}   // namespace f4m_14144eda0

// @f4 0x14144edb0
// GameScript::BindTESTopicInfoTypeToScript   bgstestopicinfobindings.cpp:41
namespace f4m_14144edc0 {
// The "TopicInfo" form type name, kept as a plain data blob in the game.  src: string in the executable
extern "C" char DAT_142cbe110[];

// The registry that receives a form type and its name.  src: reasoned name
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void RegisterType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.  src: reasoned name
struct FormTypeOwner
{
    FormTypeRegistry* m_pRegistry;  // 0x00
};

// Registers the TopicInfo form type (0x4F) with the registry.  src: reasoned name
void RegisterTopicInfoType(FormTypeOwner* pOwner)
{
    pOwner->m_pRegistry->RegisterType(0x4F, DAT_142cbe110);
}
}   // namespace f4m_14144edc0

// @f4 0x14144efe0
// `GameScript::BindTESTopicInfoToScript'::`2'::mem_TopicInfo_HasBeenSaid::TopicInfo_HasBeenSaid   bgstestopicinfobindings.cpp:51
namespace f4m_14144eff0 {
namespace BSScript { class IVirtualMachine; }
class TESTopicInfo : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    unsigned int unk40;
    unsigned short usInfoFlags;   // 0x44
    bool QSaid() const { return (usInfoFlags & 0x4000) ? true : false; }
};

namespace GameScript {

// src: STRING "HasBeenSaid" (native function of the script class TopicInfo)
bool mem_TopicInfo_HasBeenSaid(BSScript::IVirtualMachine*, unsigned int, TESTopicInfo* apTopicInfo)
{
    return apTopicInfo->QSaid();
}

}
}   // namespace f4m_14144eff0

// @f4 0x14144f300
// BSScript::NativeFunction0<TESTopicInfo,TESQuest *>::NativeFunction0<TESTopicInfo,TESQuest *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144f310 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class TESTopicInfo;
class TESQuest;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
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
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void NF_util_NativeFunctionBase_ctor(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                NF_util_NativeFunctionBase_ctor(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<TESTopicInfo, TESQuest*>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, false, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0x50, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<TESTopicInfo, TESQuest*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
}   // namespace f4m_14144f310

// @f4 0x14144f3e0
// BSScript::NativeFunction0<TESTopicInfo,bool>::NativeFunction0<TESTopicInfo,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_14144f3f0 {
struct TopicInfo;
struct NativeTopicPredicate;

typedef bool (*TopicPredicate)(TopicInfo*);

extern void* DAT_142db27e8;
extern __declspec(thread) int32_t etMemContextS;

NativeTopicPredicate* NF_util_NativeFunctionBase_ctor(NativeTopicPredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeTopicPredicate
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    TopicPredicate predicate;

    NativeTopicPredicate* BSScript_NativeFunction0_ctor(const char* name, const char* scriptClass, TopicPredicate callback);
};

NativeTopicPredicate* NativeTopicPredicate::BSScript_NativeFunction0_ctor(const char* name, const char* scriptClass,
                                                          TopicPredicate callback)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 0);
    predicate = callback;
    dispatch = &DAT_142db27e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_14144f3f0

// @f4 0x14144f480
// BSScript::NativeFunction0<TESTopicInfo,TESQuest *>::`scalar deleting destructor'
namespace f4m_14144f490 {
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
}   // namespace f4m_14144f490

// @f4 0x14144f4e0
// BSScript::NativeFunction0<TESTopicInfo,bool>::`scalar deleting destructor'
namespace f4m_14144f4f0 {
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
}   // namespace f4m_14144f4f0

// @f4 0x14144f5e0
// BSScript::NativeFunction0<TESTopicInfo,bool>::StubHandler<bool,0,BSScript::NativeFunction0<TESTopicInfo,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_14144f5f0 {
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
struct TypeInfo_14144f5f0
{
	TypeInfo_14144f5f0() {}
	explicit TypeInfo_14144f5f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144f5f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_14144f5f0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_14144f5f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_14144f5f0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144f5f0& operator=(Variable_14144f5f0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_14144f5f0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_14144f5f0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144f5f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_14144f5f0

// @f4 0x14144f6a0
// BSScript::TypeTraits<TESTopicInfo *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_14144f6b0 {
struct ScriptObjectRef_14144f6b0 {
    void* obj;
};

struct HandlePolicy_14144f6b0 {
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

extern HandlePolicy_14144f6b0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_14144f6b0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_14144f6b0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4f)
void* UnpackScriptForm_14144f6b0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_14144f6b0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x4fu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x4fu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_14144f6b0

// @f4 0x14144f760
// BSScript::NativeFunction0<TESTopicInfo,TESQuest *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144f770 {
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
}   // namespace f4m_14144f770

// @f4 0x14144f770
// BSScript::NativeFunction0<TESTopicInfo,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_14144f780 {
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
}   // namespace f4m_14144f780

// @f4 0x14144f780
// BSScript::SelfTraits<TESTopicInfo>::IsValid   bsscripttypetraits.h:94
namespace f4m_14144f790 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_14144f790

// @f4 0x14144f790
// BSScript::NativeFunction0<TESTopicInfo,TESQuest *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144f7a0 {
class TESQuest;
class TESTopicInfo;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, TESQuest*>::Callback callback,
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

template bool NativeFunction0<TESTopicInfo, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144f7a0

// @f4 0x14144f7f0
// BSScript::NativeFunction0<TESTopicInfo,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_14144f800 {
class TESTopicInfo;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopicInfo, bool>::Callback callback,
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

template bool NativeFunction0<TESTopicInfo, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14144f800

// @f4 0x14144f850
// BSScript::TypeTraits<TESTopicInfo *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_14144f860 {
// BSScript::TypeTraits<TESTopicInfo *>::TypeMatches  // src: PDB 1.10.155
struct BSScriptVariable
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject
{
};

struct ObjectReference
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
};

bool BSScript_TypeTraits_TypeMatches(BSScriptVariable* akVar, void* arVM)
{
    bool result = false;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 79, handle))
                return true;
        }
    }
    return result;
}
}   // namespace f4m_14144f860

// @f4 0x142add1f0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142add200 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142add200

// @f4 0x142add220
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142add230 {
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
}   // namespace f4m_142add230

// @f4 0x142add250
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142add260 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142add260

// @f4 0x142add280
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142add290 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142add290

// @f4 0x142add2b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142add2c0 {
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
}   // namespace f4m_142add2c0

// @f4 0x142bfb190
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfb1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfb1a0

// @f4 0x142bfb1a0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfb1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfb1b0

// @f4 0x142bfb1b0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfb1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfb1c0

// @f4 0x142bfb1c0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfb1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfb1d0

// @f4 0x142bfb1d0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfb1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfb1e0
