#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <utility>

// @f4 0x1413d35b0
// GameScript::BindListFormTypeToScript   bgslistformbindings.cpp:22
namespace f4m_1413d35c0 {
// src: STRING "FormList" (the script object type name it passes); reasoned name. It forwards the type id 0x5E and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindListFormTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x5E, "FormList");
}
}   // namespace f4m_1413d35c0

// @f4 0x1413d35d0
// GameScript::`anonymous namespace'::mem_FormList_Find   bgslistformbindings.cpp:34
namespace f4m_1413d35e0 {
uint32_t GameScript_LogFormError(char*, const char*, char*, uint32_t, uint32_t);
uint32_t BGSListForm_GetItemIndex(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_mem_FormList_Find(char* arg0, uint32_t arg1, char* arg2, char* arg3)
{
    if (arg3 != 0) {
        return BGSListForm_GetItemIndex(arg2, arg3);
    }
    uint32_t result1 = GameScript_LogFormError(arg2, "Cannot find a None form", arg0, arg1, 0x2);
    uint32_t value2 = result1 | 0xffffffff;
    return value2;
}
}   // namespace f4m_1413d35e0

// @f4 0x1413d3620
// GameScript::`anonymous namespace'::mem_FormList_GetSize   bgslistformbindings.cpp:47
namespace f4m_1413d3630 {
int BGSListForm_QSizeOfArray(void* node);

struct Child_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    int value;
};

struct Node_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Child_1413d3630* child;
};

int GameScript_mem_FormList_GetSize(Node_1413d3630* node, Node_1413d3630* other, Node_1413d3630* target)
{
    int extra;
    if (target->child != 0)
        extra = target->child->value;
    else
        extra = 0;
    return BGSListForm_QSizeOfArray(target) + extra;
}
}   // namespace f4m_1413d3630

// @f4 0x1413d3660
// GameScript::BindListFormToScript   bgslistformbindings.cpp:58
namespace f4m_1413d3670 {
class BGSListForm;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142da0088, DAT_142da0238;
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
}

class TESForm;
extern void f_2_mem_FormList_AddForm_FormList_AddForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor(void*, const char*, const char*, void (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern int GameScript_mem_FormList_Find(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor_2(void*, const char*, const char*, int (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern TESForm* f_3_mem_FormList_GetAt_FormList_GetAt(PapyrusVM*, unsigned, BGSListForm*, unsigned);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor_3(void*, const char*, const char*, TESForm* (*)(PapyrusVM*, unsigned, BGSListForm*, unsigned), PapyrusVM**) throw();
extern unsigned GameScript_mem_FormList_GetSize(PapyrusVM*, unsigned, BGSListForm*);
extern bool f_4_mem_FormList_HasForm_FormList_HasForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor_4(void*, const char*, const char*, bool (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern void f_5_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern void f_6_mem_FormList_Revert_FormList_Revert(PapyrusVM*, unsigned, BGSListForm*);

void GameScript_BindListFormToScript(PapyrusVM** machine) {
    typedef BSScript::NativeFunction0<BGSListForm, void> Command;
    typedef BSScript::NativeFunction0<BGSListForm, unsigned> SizeGetter;
    const char* object = "FormList";
    MemoryContext registration(NativeRegistration);
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_ctor(storage, "AddForm", object, f_2_mem_FormList_AddForm_FormList_AddForm, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_ctor_2(storage, "Find", object, GameScript_mem_FormList_Find, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_ctor_3(storage, "GetAt", object, f_3_mem_FormList_GetAt_FormList_GetAt, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new SizeGetter("GetSize", object, GameScript_mem_FormList_GetSize, DAT_142da0088));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_ctor_4(storage, "HasForm", object, f_4_mem_FormList_HasForm_FormList_HasForm, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction1_ctor(storage, "RemoveAddedForm", object, f_5_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new Command("Revert", object, f_6_mem_FormList_Revert_FormList_Revert, DAT_142da0238));
    registration.restore();
}
}   // namespace f4m_1413d3670

// @f4 0x1413d3a10
// `GameScript::BindListFormToScript'::`2'::mem_FormList_AddForm::FormList_AddForm   bgslistformbindings.cpp:60
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a20 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

void f_2_mem_FormList_AddForm_FormList_AddForm(void*, void*, BGSListForm* list, TESForm* form)
{
    list->AddScriptAddedForm(form);
}
}   // namespace f4m_1413d3a20
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a30
// `GameScript::BindListFormToScript'::`3'::mem_FormList_GetAt::FormList_GetAt   bgslistformbindings.cpp:62
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a40 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

TESForm* f_3_mem_FormList_GetAt_FormList_GetAt(void*, void*, BGSListForm* list, unsigned index)
{
    return list->GetItemAtIndex(index);
}
}   // namespace f4m_1413d3a40
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a50
// `GameScript::BindListFormToScript'::`4'::mem_FormList_HasForm::FormList_HasForm   bgslistformbindings.cpp:64
namespace f4m_1413d3a60 {
int BGSListForm_GetItemIndex(void* c, void* d);

bool f_4_mem_FormList_HasForm_FormList_HasForm(void* a, void* b, void* c, void* d)
{
    return BGSListForm_GetItemIndex(c, d) >= 0;
}
}   // namespace f4m_1413d3a60

// @f4 0x1413d3a70
// `GameScript::BindListFormToScript'::`5'::mem_FormList_RemoveAddedForm::FormList_RemoveAddedForm   bgslistformbindings.cpp:65
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a80 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

void f_5_mem_FormList_RemoveAddedForm_FormList_RemoveAddedForm(void*, void*, BGSListForm* list, TESForm* form)
{
    list->RemoveScriptAddedForm(form);
}
}   // namespace f4m_1413d3a80
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a90
// `GameScript::BindListFormToScript'::`6'::mem_FormList_Revert::FormList_Revert   bgslistformbindings.cpp:66
namespace f4m_1413d3aa0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSListForm_RemoveAllScriptAddedForms(void*, void*, void*);

void f_6_mem_FormList_Revert_FormList_Revert(void* apArg1, void* apArg2, void* apArg3)
{
    BGSListForm_RemoveAllScriptAddedForms(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413d3aa0

// @f4 0x1413d3cd0
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_1413d3ce0 {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    const char* name;
};

class ScriptObject
{
public:
    uint64_t unk00;
    ObjectTypeInfo* type;
};

struct ScriptObjectPtr
{
    ScriptObject* object;
};

class HandlePolicy
{
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(uint32_t typeID, uint64_t handle);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* object);
};

class BindPolicy
{
public:
    void BSScript_ObjectBindPolicy_BindObject(ScriptObjectPtr& object, uint64_t handle);
};

class VirtualMachine
{
public:
    virtual ~VirtualMachine();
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
    virtual bool GetTypeIDForScriptObject(const char* const& name, uint32_t& typeID);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual BindPolicy* GetObjectBindPolicy();
};

struct TypeInfoPtr
{
    ObjectTypeInfo* object;

    void Release()
    {
        ObjectTypeInfo* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

// Binds the script object to the handle of the given game object when the handle has the script's type.
void BSScript_Internal_BindCObject(ScriptObjectPtr& object, const void* gameObject, HandlePolicy* policy, VirtualMachine* vm)
{
    uint32_t typeID = 0;
    TypeInfoPtr type;
    type.object = 0;
    if (object.object->type) {
        type.object = object.object->type;
        _InterlockedIncrement(&type.object->refCount);
    }
    if (vm->GetTypeIDForScriptObject(type.object->name, typeID)) {
        uint64_t handle = policy->GetHandleForObject(0, gameObject);
        if (policy->HandleIsType(typeID, handle) || handle == policy->EmptyHandle())
            vm->GetObjectBindPolicy()->BSScript_ObjectBindPolicy_BindObject(object, handle);
    }
    type.Release();
}
}   // namespace f4m_1413d3ce0

// @f4 0x1413d3da0
// BSScript::NativeFunction0<BGSListForm,unsigned int>::NativeFunction0<BGSListForm,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d3db0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da0088[];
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
	apThis->vptr = DAT_142da0088;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413d3db0

// @f4 0x1413d3e20
// BSScript::NativeFunction0<BGSListForm,void>::NativeFunction0<BGSListForm,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413d3e30 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da0238[];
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
	apThis->vptr = DAT_142da0238;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413d3e30

// @f4 0x1413d4310
// BSScript::NativeFunction0<BGSListForm,unsigned int>::`scalar deleting destructor'
namespace f4m_1413d4320 {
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
}   // namespace f4m_1413d4320

// @f4 0x1413d4370
// BSScript::NativeFunction0<BGSListForm,void>::`scalar deleting destructor'
namespace f4m_1413d4380 {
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
}   // namespace f4m_1413d4380

// @f4 0x1413d43d0
// BSScript::NativeFunction1<BGSListForm,int,TESForm *>::`scalar deleting destructor'
namespace f4m_1413d43e0 {
struct MemoryManager;
struct ScriptObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NF_util_NativeFunctionBase_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeScriptObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

ScriptObject* BSScript_NativeFunction1_scalar_deleting_destructor(ScriptObject* object, uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
        FreeScriptObject(object);
    return object;
}
}   // namespace f4m_1413d43e0

// @f4 0x1413d4430
// BSScript::NativeFunction1<BGSListForm,TESForm *,unsigned int>::`scalar deleting destructor'
namespace f4m_1413d4440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d4440

// @f4 0x1413d4490
// BSScript::NativeFunction1<BGSListForm,void,TESForm *>::`scalar deleting destructor'
namespace f4m_1413d44a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d44a0

// @f4 0x1413d44f0
// BSScript::NativeFunction1<BGSListForm,bool,TESForm *>::`scalar deleting destructor'
namespace f4m_1413d4500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1413d4500

// @f4 0x1413d4770
// BSScript::NativeFunction0<BGSListForm,void>::StubHandler<void,0,BSScript::NativeFunction0<BGSListForm,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413d4780 {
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

typedef void (*NativeFunction1413d4780)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413d4780(void* stack, NativeFunction1413d4780 function, void* vm, uint32_t stackID, PapyrusVariable* result)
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
}   // namespace f4m_1413d4780

// @f4 0x1413d4850
// BSScript::NativeFunction1<BGSListForm,void,TESForm *>::StubHandler<void,TESForm *,0,BSScript::NativeFunction1<BGSListForm,void,TESForm *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413d4860 {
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

typedef void (*NativeFunction1413d4860)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413d4860(void* stack, NativeFunction1413d4860 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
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
}   // namespace f4m_1413d4860

// @f4 0x1413d4930
// BSScript::NativeFunction1<BGSListForm,bool,TESForm *>::StubHandler<bool,TESForm *,0,BSScript::NativeFunction1<BGSListForm,bool,TESForm *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413d4940 {
// The object the native function is bound to.
struct Self_1413d4940;
// The native function's one argument; only passed on by reference here.
struct Param_1413d4940;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413d4940;
struct VirtualMachine_1413d4940;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413d4940
{
	TypeInfo_1413d4940() {}
	explicit TypeInfo_1413d4940(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413d4940
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413d4940(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413d4940(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413d4940() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413d4940& operator=(Variable_1413d4940&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413d4940 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_ExtractFromVariable(const void* apVariable, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub(Variable_1413d4940& arSelf,
	bool (*apStub)(IVirtualMachine_1413d4940*, unsigned int, Self_1413d4940*, const Param_1413d4940&), const Param_1413d4940& p1,
	VirtualMachine_1413d4940* apVM, unsigned int auiStackID, Variable_1413d4940& arRetValue)
{
	Self_1413d4940* pSelf = static_cast<Self_1413d4940*>(BSScript_TypeTraits_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413d4940 kResult(apStub(reinterpret_cast<IVirtualMachine_1413d4940*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413d4940

// @f4 0x1413d4a00
// BSScript::NativeFunction0<BGSListForm,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a10 {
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
}   // namespace f4m_1413d4a10

// @f4 0x1413d4a10
// BSScript::NativeFunction0<BGSListForm,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a20 {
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
}   // namespace f4m_1413d4a20

// @f4 0x1413d4a20
// BSScript::NativeFunction1<BGSListForm,int,TESForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a30 {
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
}   // namespace f4m_1413d4a30

// @f4 0x1413d4a30
// BSScript::NativeFunction1<BGSListForm,TESForm *,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a40 {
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
}   // namespace f4m_1413d4a40

// @f4 0x1413d4a40
// BSScript::NativeFunction1<BGSListForm,void,TESForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d4a50

// @f4 0x1413d4a50
// BSScript::NativeFunction1<BGSListForm,bool,TESForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413d4a60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d4a60

// @f4 0x1413d4a60
// BSScript::SelfTraits<BGSListForm>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413d4a70 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413d4a70

// @f4 0x1413d4a70
// BSScript::NativeFunction0<BGSListForm,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4a80 {
class BGSListForm;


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

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSListForm, uint32_t>::Callback callback,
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

template bool NativeFunction0<BGSListForm, uint32_t>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d4a80

// @f4 0x1413d4ad0
// BSScript::NativeFunction0<BGSListForm,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4ae0 {
class BGSListForm;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSListForm, void>::Callback callback,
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

template bool NativeFunction0<BGSListForm, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d4ae0

// @f4 0x1413d4b30
// BSScript::NativeFunction1<BGSListForm,int,TESForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4b40 {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, int, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSListForm, int, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d4b40

// @f4 0x1413d4bd0
// BSScript::NativeFunction1<BGSListForm,TESForm *,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4be0 {
// BSScript::Variable: the raw type word comes first, the integer payload at 0x8.
struct Variable
{
    uint32_t VarType;  // 0x00
    uint32_t uiFlags;  // 0x04
    int uiValue;       // 0x08
};

// BSScript::StackFrame: the owning stack comes first, the argument count at 0x38.
struct StackFrame
{
    __int64 rkParent;       // 0x00
    uint8_t ucUnk08[0x30];  // 0x08
    uint32_t uiSize;        // 0x38
};

// BSScript::NativeFunction1<...>: the stub callable sits at offset 0x50.
struct NativeFunction
{
    uint8_t ucUnk00[0x50];  // 0x00
    const void* pStub;      // 0x50
};

int BSScript_TypeInfo_GetRawType(const void* apVarType);                              // BSScript::TypeInfo::GetRawType
unsigned int BSScript_Stack_GetPageForFrame(__int64 aParent, const void* arStackFrame);  // BSScript::Stack::GetPageForFrame
Variable* BSScript_Stack_GetStackFrameVariable(__int64 aParent, const void* arStackFrame, unsigned int auiIndex, unsigned int auiPageHint);  // BSScript::Stack::GetStackFrameVariable
bool NativeFunction1_StubHandler_CallStub_3(Variable* arSelf, const void* apStub, int aiValue, __int64 arVM, unsigned int auiStackID, Variable* arRetVal);  // StubHandler::CallStub

// BSScript::NativeFunction1<BGSListForm,TESForm *,unsigned int>::MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch(NativeFunction* pThis, Variable* arSelf, __int64 arVM, unsigned int auiStackID, Variable* arRetVal, const StackFrame* arStackFrame)
{
    unsigned int uiPage = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    Variable* pArg;
    int iValue;
    if (arStackFrame->uiSize > 0
        && (pArg = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uiPage),
            BSScript_TypeInfo_GetRawType(&pArg->VarType) == 3))
    {
        iValue = pArg->uiValue;
        iValue = iValue < 0 ? 0 : iValue;
    }
    else
        iValue = 0;
    return NativeFunction1_StubHandler_CallStub_3(arSelf, pThis->pStub, iValue, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413d4be0

// @f4 0x1413d4c80
// BSScript::NativeFunction1<BGSListForm,void,TESForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4c90 {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSListForm, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d4c90

// @f4 0x1413d4d20
// BSScript::NativeFunction1<BGSListForm,bool,TESForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413d4d30 {
class BGSListForm;
class TESForm;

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
TESForm* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSListForm, bool, TESForm*>::Callback callback, TESForm* arg1,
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

template bool NativeFunction1<BGSListForm, bool, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d4d30

// @f4 0x142ad93f0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9400 {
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
}   // namespace f4m_142ad9400

// @f4 0x142ad9420
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad9430 {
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
}   // namespace f4m_142ad9430

// @f4 0x142ad9450
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad9460 {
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
}   // namespace f4m_142ad9460

// @f4 0x142ad9480
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad9490 {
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
}   // namespace f4m_142ad9490

// @f4 0x142ad94b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad94c0 {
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
}   // namespace f4m_142ad94c0

// @f4 0x142ad94e0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad94f0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad94f0

// @f4 0x142bf9890
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf98a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf98a0

// @f4 0x142bf98a0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf98b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf98b0

// @f4 0x142bf98b0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf98c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf98c0

// @f4 0x142bf98c0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf98d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf98d0

// @f4 0x142bf98d0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf98e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf98e0

// @f4 0x142bf98e0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf98f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf98f0
