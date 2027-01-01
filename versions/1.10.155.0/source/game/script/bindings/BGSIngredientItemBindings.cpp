#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <utility>

// @f4 0x1413ced00
// GameScript::BindIngredientItemTypeToScript   bgsingredientitembindings.cpp:20
namespace f4m_1413ced10 {
// src: STRING "Ingredient" (the script object type name it passes); reasoned name. It forwards the type id 0x21 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindIngredientItemTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x21, "Ingredient");
}
}   // namespace f4m_1413ced10

// @f4 0x1413ced20
// GameScript::BindIngredientItemToScript   bgsingredientitembindings.cpp:27
namespace f4m_1413ced30 {
class IngredientItem;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9f3a8, DAT_142d9f468, DAT_142d9f538, DAT_142d9f608;
extern void NF_util_NativeFunctionBase_ctor(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

extern bool f_2_mem_Ingredient_IsHostile_Ingredient_IsHostile(PapyrusVM*, unsigned, IngredientItem*);
extern void f_3_mem_Ingredient_LearnEffect_Ingredient_LearnEffect(PapyrusVM*, unsigned, IngredientItem*, unsigned);
extern unsigned f_4_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect(PapyrusVM*, unsigned, IngredientItem*);
extern void f_5_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects(PapyrusVM*, unsigned, IngredientItem*);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<unsigned> { enum { id = 3 }; };
template <> struct ScriptType<bool> { enum { id = 5 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        NF_util_NativeFunctionBase_ctor(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*, Arg);
    Callback callback;
public:
    NativeFunction1(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

void GameScript_BindIngredientItemToScript(PapyrusVM** machine)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, bool>("IsHostile", "Ingredient", f_2_mem_Ingredient_IsHostile_Ingredient_IsHostile, DAT_142d9f3a8));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction1<IngredientItem, void, unsigned>("LearnEffect", "Ingredient", f_3_mem_Ingredient_LearnEffect_Ingredient_LearnEffect, DAT_142d9f468));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, unsigned>("LearnNextEffect", "Ingredient", f_4_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect, DAT_142d9f538));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, void>("LearnAllEffects", "Ingredient", f_5_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects, DAT_142d9f608));
    registration.restore();
}
}   // namespace f4m_1413ced30

// @f4 0x1413cf010
// `GameScript::BindIngredientItemToScript'::`2'::mem_Ingredient_IsHostile::Ingredient_IsHostile   bgsingredientitembindings.cpp:29
namespace f4m_1413cf020 {
struct Record_1413cf020 { unsigned char unknown[0xb0]; int count; };

bool f_2_mem_Ingredient_IsHostile_Ingredient_IsHostile(void*, void*, const Record_1413cf020* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413cf020

// @f4 0x1413cf030
// `GameScript::BindIngredientItemToScript'::`3'::mem_Ingredient_LearnEffect::Ingredient_LearnEffect   bgsingredientitembindings.cpp:30
namespace f4m_1413cf040 {
class IngredientItem { public: void SetIngredientEffectLearned(unsigned); };

void f_3_mem_Ingredient_LearnEffect_Ingredient_LearnEffect(void*, void*, IngredientItem* item, unsigned index)
{
    item->SetIngredientEffectLearned(index);
}
}   // namespace f4m_1413cf040

// @f4 0x1413cf050
// `GameScript::BindIngredientItemToScript'::`4'::mem_Ingredient_LearnNextEffect::Ingredient_LearnNextEffect   bgsingredientitembindings.cpp:31
namespace f4m_1413cf060 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void IngredientItem_LearnNextIngredientEffect(void*, void*, void*);

void f_4_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect(void* apArg1, void* apArg2, void* apArg3)
{
    IngredientItem_LearnNextIngredientEffect(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413cf060

// @f4 0x1413cf060
// `GameScript::BindIngredientItemToScript'::`5'::mem_Ingredient_LearnAllEffects::Ingredient_LearnAllEffects   bgsingredientitembindings.cpp:32
namespace f4m_1413cf070 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void IngredientItem_LearnAllIngredientEffects(void*, void*, void*);

void f_5_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects(void* apArg1, void* apArg2, void* apArg3)
{
    IngredientItem_LearnAllIngredientEffects(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413cf070

// @f4 0x1413cf080
// <lambda_8e8510b746095b6dc874e1b5d8a28dbd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413cf090 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8e8510b7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cf090

// @f4 0x1413cf100
// <lambda_391dff728af2b8ebb6664f7ba91bd025>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413cf110 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_391dff72_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413cf110

// @f4 0x1413cf190
// <lambda_f321cf96d39e4227efebe3e787729b59>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413cf1a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f321cf96_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413cf1a0

// @f4 0x1413cf1b0
// <lambda_f321cf96d39e4227efebe3e787729b59>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413cf1c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f321cf96(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413cf1c0

// @f4 0x1413cf1e0
// <lambda_5dbea6d9bc36a9431a6027f5d3643a2d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413cf1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5dbea6d9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413cf1f0

// @f4 0x1413cf230
// <lambda_5dbea6d9bc36a9431a6027f5d3643a2d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413cf240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5dbea6d9(ManagedObject* const& object)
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
}   // namespace f4m_1413cf240

// @f4 0x1413cf290
// BSScript::NativeFunction0<IngredientItem,unsigned int>::NativeFunction0<IngredientItem,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413cf2a0 {
// BSScript::NativeFunction0<IngredientItem,unsigned int>::NativeFunction0  // src: PDB 1.10.155

// BSScript::NativeFunction0<IngredientItem,unsigned int> vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142d9f538[];

// Per-thread initialization flag of the script runtime.  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;

// BSScript::NF_util::NativeFunctionBase::NativeFunctionBase  // src: PDB 1.10.155
extern void NF_util_NativeFunctionBase_ctor(void* self, const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiNumParams);

// Parameter classes of the registered stub.  // src: PDB 1.10.155
struct IngredientItem;
struct IVirtualMachine;

// A native function stub: the VM calls it with the running machine, the stack id and the self object.
typedef unsigned int (__fastcall* NativeStubFn)(IVirtualMachine* a_vm, unsigned int a_stackID, IngredientItem* a_self);

// BSScript::TypeInfo  // src: PDB 1.10.155
struct TypeInfo {
    union {
        void* pComplexTypeInfo;      // a complex type, or a raw-type code
        unsigned int rawType;
    } uData;

    TypeInfo() { uData.pComplexTypeInfo = nullptr; }
};

// Holds the thread-local initialization flag while the return type is set up.  // src: PDB 1.10.155
struct InitStateScope {
    int saved;

    InitStateScope() : saved(etMemContextS) {}
    ~InitStateScope() { etMemContextS = saved; }
};

// BSScript::NativeFunction0<IngredientItem,unsigned int>  // src: PDB 1.10.155
struct NativeFunction0UInt {
    const unsigned char* vftable;    // 0x00
    char pad08[0x20];                // 0x08: NativeFunctionBase fields
    TypeInfo kRetType;               // 0x28
    char pad30[0x20];                // 0x30: NativeFunctionBase fields
    NativeStubFn pStub;              // 0x50
};

NativeFunction0UInt* BSScript_NativeFunction0_ctor(NativeFunction0UInt* self, const char* asName, const char* asObjName, NativeStubFn apStub)
{
    NF_util_NativeFunctionBase_ctor(self, asName, asObjName, false, 0);
    self->pStub = apStub;
    self->vftable = DAT_142d9f538;
    {
        InitStateScope scope;
        TypeInfo retType;
        retType.uData.rawType = 3;       // UInt
        self->kRetType = retType;
    }
    return self;
}
}   // namespace f4m_1413cf2a0

// @f4 0x1413cf310
// BSScript::NativeFunction0<IngredientItem,void>::NativeFunction0<IngredientItem,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413cf320 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f608[];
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

NativeFunction* BSScript_NativeFunction0_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9f608;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413cf320

// @f4 0x1413cf390
// BSScript::NativeFunction0<IngredientItem,bool>::NativeFunction0<IngredientItem,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413cf3a0 {
extern char DAT_142d9f3a8;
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
Function* BSScript_NativeFunction0_ctor_3(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d9f3a8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413cf3a0

// @f4 0x1413cf410
// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::NativeFunction1<IngredientItem,void,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413cf420 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f468[];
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
	apThis->vptr = DAT_142d9f468;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413cf420

// @f4 0x1413cf4f0
// BSScript::NativeFunction0<IngredientItem,unsigned int>::`scalar deleting destructor'
namespace f4m_1413cf500 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Destroys the object, then frees its memory when the low flag bit is set.
void* BSScript_NativeFunction0_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1413cf500

// @f4 0x1413cf550
// BSScript::NativeFunction0<IngredientItem,void>::`scalar deleting destructor'
namespace f4m_1413cf560 {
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
}   // namespace f4m_1413cf560

// @f4 0x1413cf5b0
// BSScript::NativeFunction0<IngredientItem,bool>::`scalar deleting destructor'
namespace f4m_1413cf5c0 {
struct MemoryManager;
struct NativeIngredientFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void NF_util_NativeFunctionBase_dtor(NativeIngredientFunction* function);

struct NativeIngredientFunction
{
    NativeIngredientFunction* BSScript_NativeFunction0_scalar_deleting_destructor_3(uint32_t deleteFlags);
};

NativeIngredientFunction* NativeIngredientFunction::BSScript_NativeFunction0_scalar_deleting_destructor_3(uint32_t deleteFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1413cf5c0

// @f4 0x1413cf610
// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::`scalar deleting destructor'
namespace f4m_1413cf620 {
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
}   // namespace f4m_1413cf620

// @f4 0x1413cf730
// BSScript::NativeFunction0<IngredientItem,void>::StubHandler<void,0,BSScript::NativeFunction0<IngredientItem,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413cf740 {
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

typedef void (*NativeFunction1413cf740)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413cf740(void* stack, NativeFunction1413cf740 function, void* vm, uint32_t stackID, PapyrusVariable* result)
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
}   // namespace f4m_1413cf740

// @f4 0x1413cf810
// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::StubHandler<void,unsigned int,0,BSScript::NativeFunction1<IngredientItem,void,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413cf820 {
namespace BSScript {

struct IComplexType;
struct IngredientItem;
struct VirtualMachine;

struct Variable {
    union TypeData {
        int eRawType;
        IComplexType* pComplexTypeInfo;
    } VarType;
    unsigned __int64 uiValue;
};

}

using BSScript::IngredientItem;
using BSScript::Variable;
using BSScript::VirtualMachine;

extern Variable DAT_145a69250;
extern unsigned DAT_145a69260;

extern "C" {
IngredientItem* BSScript_TypeTraits_ExtractFromVariable(Variable* arSelf, VirtualMachine* apVM);
void BSScript_Variable_Cleanup(Variable* value);
void BSScript_Variable_Assign(Variable* dest, const Variable& source);
void atexit_f(void(__fastcall* fn)());
void QNoneValue_2_destroy_noneVar();
}

typedef void(__fastcall* StubProc)(VirtualMachine*, unsigned int, IngredientItem*, unsigned int);

static inline void swapVariables(Variable* a, Variable* b)
{
    Variable::TypeData t = a->VarType;
    a->VarType = b->VarType;
    b->VarType = t;
    unsigned __int64 v = a->uiValue;
    a->uiValue = b->uiValue;
    b->uiValue = v;
}

// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::StubHandler<unsigned int,unsigned int,0,DummyStruct>::CallStub  // src: PDB 1.10.155
bool NativeFunction1_StubHandler_CallStub(Variable* arSelf, StubProc apStub, unsigned int p1, VirtualMachine* apVM, unsigned int auiStackID, Variable* arRetValue)
{
    bool bStubCalled = true;
    IngredientItem* pItem = BSScript_TypeTraits_ExtractFromVariable(arSelf, apVM);
    if (pItem != nullptr)
        apStub(apVM, auiStackID, pItem, p1);
    else
        bStubCalled = false;

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69250.VarType.pComplexTypeInfo = nullptr;
        DAT_145a69250.VarType.eRawType = 0;
        DAT_145a69250.uiValue = 0;
        DAT_145a69260 |= 1;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }

    Variable result;
    result.VarType.pComplexTypeInfo = nullptr;
    result.VarType.eRawType = 0;
    result.uiValue = 0;
    BSScript_Variable_Assign(&result, DAT_145a69250);

    swapVariables(&result, arRetValue);

    BSScript_Variable_Cleanup(&result);
    return bStubCalled;
}
}   // namespace f4m_1413cf820

// @f4 0x1413cf8f0
// BSScript::NativeFunction0<IngredientItem,bool>::StubHandler<bool,0,BSScript::NativeFunction0<IngredientItem,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413cf900 {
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
struct TypeInfo_1413cf900
{
	TypeInfo_1413cf900() {}
	explicit TypeInfo_1413cf900(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413cf900
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413cf900(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413cf900(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413cf900() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413cf900& operator=(Variable_1413cf900&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413cf900 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413cf900& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413cf900 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413cf900

// @f4 0x1413cf9b0
// BSScript::TypeTraits<IngredientItem *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413cf9c0 {
struct ScriptObjectRef_1413cf9c0 {
    void* obj;
};

struct HandlePolicy_1413cf9c0 {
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

extern HandlePolicy_1413cf9c0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413cf9c0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413cf9c0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x21)
void* UnpackScriptForm_1413cf9c0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cf9c0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x21u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x21u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cf9c0

// @f4 0x1413cfa70
// BSScript::NativeFunction0<IngredientItem,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cfa80 {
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
}   // namespace f4m_1413cfa80

// @f4 0x1413cfa80
// BSScript::NativeFunction0<IngredientItem,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cfa90 {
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
}   // namespace f4m_1413cfa90

// @f4 0x1413cfa90
// BSScript::NativeFunction0<IngredientItem,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cfaa0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cfaa0

// @f4 0x1413cfaa0
// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cfab0 {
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
}   // namespace f4m_1413cfab0

// @f4 0x1413cfab0
// BSScript::SelfTraits<IngredientItem>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413cfac0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413cfac0

// @f4 0x1413cfac0
// BSScript::NativeFunction0<IngredientItem,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cfad0 {
class IngredientItem;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, unsigned int>::Callback callback,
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

template bool NativeFunction0<IngredientItem, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cfad0

// @f4 0x1413cfb20
// BSScript::NativeFunction0<IngredientItem,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cfb30 {
struct ScriptStack;
struct ScriptValue;
struct VirtualMachine;
struct IngredientItem;

typedef void (*IngredientCallback)(VirtualMachine*, uint32_t, IngredientItem*);

struct StackFrame
{
    ScriptStack* stack;
};

uint32_t BSScript_Stack_GetPageForFrame(ScriptStack* stack, const StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_3(const ScriptValue* base, IngredientCallback callback,
                  VirtualMachine* vm, uint32_t stackId, ScriptValue& result);

struct IngredientNativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    IngredientCallback callback;

    bool BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue* base, VirtualMachine* vm, uint32_t stackId,
                      ScriptValue& result, const StackFrame& frame);
};

bool IngredientNativeFunction::BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue* base, VirtualMachine* vm,
                                           uint32_t stackId, ScriptValue& result,
                                           const StackFrame& frame)
{
    BSScript_Stack_GetPageForFrame(frame.stack, &frame);
    return NativeFunction0_StubHandler_CallStub_3(base, callback, vm, stackId, result);
}
}   // namespace f4m_1413cfb30

// @f4 0x1413cfb80
// BSScript::NativeFunction0<IngredientItem,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cfb90 {
class IngredientItem;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, bool>::Callback callback,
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

template bool NativeFunction0<IngredientItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cfb90

// @f4 0x1413cfbe0
// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cfbf0 {
struct ScriptVM;

struct ScriptValue {
    uint64_t type;
    int32_t intValue;
};

struct ScriptStack {
    ScriptVM* vm;
    void* owner;
    void* frame;
    void* caller;
    void* state;
    void* locals;
    void* args;
    uint32_t argCount;
};

struct IngredientNative {
    void* vtable;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* function;
};

extern uint32_t BSScript_Stack_GetPageForFrame(ScriptVM* vm, ScriptStack* stack);
extern ScriptValue* BSScript_Stack_GetStackFrameVariable(ScriptVM* vm, ScriptStack* stack, uint32_t a, uint32_t b);
extern int BSScript_TypeInfo_GetRawType(ScriptValue* v);
extern void NativeFunction1_StubHandler_CallStub(void* a, void* b, int32_t n, void* c, uint32_t d, void* e);

static int32_t GetCount(ScriptStack* stack)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(stack->vm, stack);
    if (stack->argCount > 0) {
        ScriptValue* v = BSScript_Stack_GetStackFrameVariable(stack->vm, stack, 0, index);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t n = v->intValue;
            if (n < 0)
                n = 0;
            return n;
        }
    }
    return 0;
}

void BSScript_NativeFunction1_MarshallAndDispatch(IngredientNative* self, void* a, void* b, uint32_t c, void* d, ScriptStack* stack)
{
    int32_t n = GetCount(stack);
    NativeFunction1_StubHandler_CallStub(a, self->function, n, b, c, d);
}
}   // namespace f4m_1413cfbf0

// @f4 0x1413cfc90
// BSScript::TypeTraits<IngredientItem *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413cfca0 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413cfca0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cfca0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cfca0(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x21, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cfca0

// @f4 0x142ad9050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad9060 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad9060

// @f4 0x142ad9060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad9070 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad9070

// @f4 0x142ad9070
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9080 {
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
}   // namespace f4m_142ad9080

// @f4 0x142ad90a0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad90b0 {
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
}   // namespace f4m_142ad90b0

// @f4 0x142ad90d0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad90e0 {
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
}   // namespace f4m_142ad90e0

// @f4 0x142ad9100
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad9110 {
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
}   // namespace f4m_142ad9110

// @f4 0x142ad9130
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad9140 {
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
}   // namespace f4m_142ad9140

// @f4 0x142bf9740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf9750

// @f4 0x142bf9750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf9760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf9760

// @f4 0x142bf9760
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf9770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf9770

// @f4 0x142bf9770
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf9780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf9780

// @f4 0x142bf9780
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9790

// @f4 0x142bf9790
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf97a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf97a0

// @f4 0x142bf97a0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf97b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf97b0
