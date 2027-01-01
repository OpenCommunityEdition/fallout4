#include "f4_common.h"
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413d4f30
// GameScript::`anonymous namespace'::st_Math_atan   bgsmathbindings.cpp:54
namespace f4m_1413d4f40 {
extern float RAD_TO_DEG;
float atanf(float);

// src: PDB 1.10.155 -- GameScript::`anonymous namespace'::st_Math_atan
float GameScript_st_Math_atan(void* apVM, unsigned int auiStackID, void* formal, float arg1)
{
    return atanf(arg1) * RAD_TO_DEG;
}
}   // namespace f4m_1413d4f40

// @f4 0x1413d5040
// GameScript::`anonymous namespace'::st_Math_DegreesToRadians   bgsmathbindings.cpp:94
namespace f4m_1413d5050 {
extern const float DEG_TO_RAD;

float GameScript_st_Math_DegreesToRadians(void*, void*, void*, float value)
{
    return DEG_TO_RAD * value;
}
}   // namespace f4m_1413d5050

// @f4 0x1413d5110
// GameScript::`anonymous namespace'::st_Math_RadiansToDegrees   bgsmathbindings.cpp:134
namespace f4m_1413d5120 {
extern const float RAD_TO_DEG;

float GameScript_st_Math_RadiansToDegrees(void*, void*, void*, float value)
{
    return RAD_TO_DEG * value;
}
}   // namespace f4m_1413d5120

// @f4 0x1413d5290
// GameScript::BindMathToScript   bgsmathbindings.cpp:176
namespace f4m_1413d52a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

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

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

extern const void* const DAT_142da03d8[]; // float(float)
extern const void* const DAT_142da04c8[]; // int(float)
extern const void* const DAT_142da05b8[]; // float(float, float)

void f_2_st_Math_abs_Math_abs();
void GameScript_st_Math_acos();
void GameScript_st_Math_asin();
void GameScript_st_Math_atan();
void GameScript_st_Math_Ceiling();
void GameScript_st_Math_cos();
void GameScript_st_Math_DegreesToRadians_2();
void GameScript_st_Math_Floor();
void GameScript_st_Math_pow();
void GameScript_st_Math_RadiansToDegrees_2();
void GameScript_st_Math_sin();
void f_3_st_Math_sqrt_Math_sqrt();
void GameScript_st_Math_tan();

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

// Registers the native Math functions and enables each for tasklets.
void GameScript_BindMathToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x12);

    machine->BindNativeMethod(NewFunction1("abs", "Math", f_2_st_Math_abs_Math_abs, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "abs", true);
    machine->BindNativeMethod(NewFunction1("acos", "Math", GameScript_st_Math_acos, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "acos", true);
    machine->BindNativeMethod(NewFunction1("asin", "Math", GameScript_st_Math_asin, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "asin", true);
    machine->BindNativeMethod(NewFunction1("atan", "Math", GameScript_st_Math_atan, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "atan", true);
    machine->BindNativeMethod(NewFunction1("Ceiling", "Math", GameScript_st_Math_Ceiling, DAT_142da04c8,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Ceiling", true);
    machine->BindNativeMethod(NewFunction1("cos", "Math", GameScript_st_Math_cos, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "cos", true);
    machine->BindNativeMethod(NewFunction1("DegreesToRadians", "Math", GameScript_st_Math_DegreesToRadians_2, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "DegreesToRadians", true);
    machine->BindNativeMethod(NewFunction1("Floor", "Math", GameScript_st_Math_Floor, DAT_142da04c8,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Floor", true);
    machine->BindNativeMethod(NewFunction2("pow", "Math", GameScript_st_Math_pow, DAT_142da05b8,
                                           ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "pow", true);
    machine->BindNativeMethod(NewFunction1("RadiansToDegrees", "Math", GameScript_st_Math_RadiansToDegrees_2, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "RadiansToDegrees", true);
    machine->BindNativeMethod(NewFunction1("sin", "Math", GameScript_st_Math_sin, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sin", true);
    machine->BindNativeMethod(NewFunction1("sqrt", "Math", f_3_st_Math_sqrt_Math_sqrt, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sqrt", true);
    machine->BindNativeMethod(NewFunction1("tan", "Math", GameScript_st_Math_tan, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "tan", true);
    context.Leave();
}
}   // namespace f4m_1413d52a0

// @f4 0x1413d5de0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::NativeFunction1<BSScript::StaticFunctionTag,int,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d5df0 {
class TESFaction;
typedef void (*StaticFloatCallback)(TESFaction*, uint32_t);

extern void* DAT_142da04c8;
extern __declspec(thread) int32_t etMemContextS;

struct NativeFloatFunction;
void NF_util_NativeFunctionBase_ctor(NativeFloatFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kInteger = 3, kFloat = 4 };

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

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct NativeFloatFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    StaticFloatCallback callback;

    NativeFloatFunction* BSScript_NativeFunction1_ctor(const char* name, const char* scriptClass, StaticFloatCallback function);
};

NativeFloatFunction* NativeFloatFunction::BSScript_NativeFunction1_ctor(const char* name, const char* scriptClass,
                                                            StaticFloatCallback function)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, true, 1);
    callback = function;
    dispatch = &DAT_142da04c8;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kInteger);
    parameters[0].type = ScriptType(ScriptType::kFloat);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413d5df0

// @f4 0x1413d5e80
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,float>::NativeFunction1<BSScript::StaticFunctionTag,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d5e90 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da03d8[];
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

NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da03d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413d5e90

// @f4 0x1413d5f20
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,float,float,float>::NativeFunction2<BSScript::StaticFunctionTag,float,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d5f30 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da05b8[];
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

NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da05b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413d5f30

// @f4 0x1413d6010
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::`scalar deleting destructor'
namespace f4m_1413d6020 {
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
}   // namespace f4m_1413d6020

// @f4 0x1413d6070
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,float>::`scalar deleting destructor'
namespace f4m_1413d6080 {
// BSScript_NativeFunction1_scalar_deleting_destructor_2: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* BSScript_NativeFunction1_scalar_deleting_destructor_2(unsigned int a_flags);

    void NF_util_NativeFunctionBase_dtor();
};

CombatValueNode* CombatValueNode::BSScript_NativeFunction1_scalar_deleting_destructor_2(unsigned int a_flags)
{
    NF_util_NativeFunctionBase_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1413d6080

// @f4 0x1413d60d0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,float,float,float>::`scalar deleting destructor'
namespace f4m_1413d60e0 {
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
}   // namespace f4m_1413d60e0

// @f4 0x1413d6130
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::StubHandler<int,float,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413d6140 {
// src: PC_PDB_2019 BSScript::Variable
struct Variable;

struct TypeFields_1413d6140 {
    uint32_t rawType;                     
    uint32_t unk04;                       
};

union TypeInfo_1413d6140 {
    uint64_t bits;                        
    TypeFields_1413d6140 fields;          
};

struct Variable_1413d6140 {
    TypeInfo_1413d6140 type;              
    uint64_t value;                       
};

extern uint32_t BSScript_TypeInfo_GetRawType(const TypeInfo_1413d6140* info);
void BSScript_Variable_Cleanup(Variable*);

typedef int (*StubProc_1413d6140)(void* vm, uint32_t stackId, void* unused, float arg);

// src: PC_PDB_2019 0x1413d6140
bool NativeFunction1_StubHandler_CallStub(
    void* formal,
    StubProc_1413d6140 stub,
    float p1,
    void* vm,
    uint32_t stackId,
    Variable_1413d6140* retValue)
{
    int result = stub(vm, stackId, 0, p1);

    TypeInfo_1413d6140 info = {};
    info.fields.rawType = 3;
    Variable_1413d6140 local;
    local.type = info;
    (&local.value)[0] = 0;

    uint64_t packed;
    if (BSScript_TypeInfo_GetRawType(&local.type) == 3)
        packed = (uint32_t)result;
    else
        packed = local.value;

    uint64_t oldType = retValue->type.bits;
    retValue->type.bits = local.type.bits;
    uint64_t oldValue = retValue->value;
    local.type.bits = oldType;
    local.value = oldValue;
    retValue->value = packed;
    BSScript_Variable_Cleanup((Variable*)&local);

    return true;
}
}   // namespace f4m_1413d6140

// @f4 0x1413d62f0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d6300 {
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
}   // namespace f4m_1413d6300

// @f4 0x1413d6300
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d6310 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d6310

// @f4 0x1413d6310
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d6320 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d6320

// @f4 0x1413d6320
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d6330 {
namespace BSScript {
struct StaticFunctionTag;
}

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

bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::Callback callback, float arg1,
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

template bool NativeFunction1<BSScript::StaticFunctionTag, int, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d6330

// @f4 0x1413d63c0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d63d0 {
namespace BSScript {
struct StaticFunctionTag;
}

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

bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, float, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d63d0

// @f4 0x1413d6460
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d6470 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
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
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413d6470 (StaticFunctionTag float specialization; stub dispatch bound by address)
extern "C" bool NativeFunction2_StubHandler_CallStub(Variable& arSelf, void* apStub, float a1, float a2,
                               Internal::VirtualMachine* apVM, uint32_t auiStackID,
                               Variable& arResultValue);

template <>
bool NativeFunction2<StaticFunctionTag, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return NativeFunction2_StubHandler_CallStub(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413d6470

// @f4 0x142ad9510
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9520 {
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
}   // namespace f4m_142ad9520

// @f4 0x142ad9540
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad9550 {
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
}   // namespace f4m_142ad9550

// @f4 0x142ad9570
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad9580 {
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
}   // namespace f4m_142ad9580

// @f4 0x142ad95a0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad95b0 {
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
}   // namespace f4m_142ad95b0

// @f4 0x142ad95d0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad95e0 {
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
}   // namespace f4m_142ad95e0

// @f4 0x142bf98f0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9900

// @f4 0x142bf9900
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9910

// @f4 0x142bf9910
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9920

// @f4 0x142bf9920
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9930

// @f4 0x142bf9930
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9940
