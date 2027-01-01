#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413e5e90
// GameScript::BindScrollItemToScript   bgsscrollitembindings.cpp:182
namespace f4m_1413e5ea0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void GameScript_latentMem_Scroll_Cast();
void* BSScript_NativeFunction2_ctor(void* obj, const char* fnName, const char* clsName, void (*cb)(), void* vmHolder);
extern void* DAT_142da32e8[];
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t lo;
    };
    explicit TypeInfo(uint32_t kind) : raw(0) { lo = kind; }
};

struct ParamEntry {
    uint64_t name;
    TypeInfo type;
};

struct NativeFn {
    void* vtbl;
    uint8_t pad08[0x20];
    TypeInfo retType;
    ParamEntry* params;
    uint8_t pad38[0x0a];
    uint8_t isLatent;
    uint8_t pad43[0x0d];
    void (*callback)();
};

struct IVirtualMachine {
    virtual void Pad0() = 0; virtual void Pad1() = 0; virtual void Pad2() = 0; virtual void Pad3() = 0;
    virtual void Pad4() = 0; virtual void Pad5() = 0; virtual void Pad6() = 0; virtual void Pad7() = 0;
    virtual void Pad8() = 0; virtual void Pad9() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void RegisterFunction(NativeFn* fn) = 0;
    virtual void Pad28() = 0;
    virtual void SetFunctionFlag(const char* clsName, const char* fnName, bool flag) = 0;
};

struct VMHolder {
    IVirtualMachine* vm;
};

// Registers ScrollItem native functions with the Papyrus virtual machine.
// src: PC_PDB_2019 0x1413e5ea0
void BindScrollItemToScript_1413e5ea0(VMHolder* holder) {
    AutoTag guard(0x17);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    NativeFn* obj0 = reinterpret_cast<NativeFn*>(MemoryManager_Allocate(DAT_1438cc980, 0x58, 0, false));
    if (obj0) {
        BSScript_NativeFunction2_ctor(obj0, "Cast", "Scroll", &GameScript_latentMem_Scroll_Cast, holder);
        obj0->vtbl = DAT_142da32e8;
        obj0->retType = TypeInfo(0);
        obj0->isLatent = 1;
    } else {
        obj0 = 0;
    }
    holder->vm->RegisterFunction(obj0);
    holder->vm->SetFunctionFlag("Scroll", "Cast", true);
}
}   // namespace f4m_1413e5ea0

// @f4 0x1413e6360
// BSScript::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>::NativeFunction2<ScrollItem,bool,TESObjectREFR *,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413e6370 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413e6370
{
	int m_savedState;

	ScriptStateScope_1413e6370()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413e6370
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413e6370() {}
	explicit ScriptTypeInfo_1413e6370(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413e6370 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413e6370
{
	virtual ~ScriptObjectTypeInfo_1413e6370();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413e6370
{
	ScriptObjectTypeInfo_1413e6370* m_object;

	ScriptObjectTypePtr_1413e6370() : m_object(0) {}
	~ScriptObjectTypePtr_1413e6370()
	{
		ScriptObjectTypeInfo_1413e6370* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413e6370
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413e6370& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413e6370
{
	void* m_name;
	ScriptTypeInfo_1413e6370 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413e6370
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413e6370 m_returnType;
	ScriptParameter_1413e6370* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413e6370* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da3228;

static ScriptTypeInfo_1413e6370 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413e6370(a_rawType + 10) : ScriptTypeInfo_1413e6370(a_rawType);
}

static ScriptTypeInfo_1413e6370 ObjectParameterType(ScriptVirtualMachine_1413e6370* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413e6370 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413e6370(1);
}

// A native function of two parameters on a scroll item returning bool (TESObjectREFR*, TESObjectREFR*).
struct ScriptNativeFunction2_1413e6370 : ScriptNativeFunctionBase_1413e6370
{
	void* m_callback;

	ScriptNativeFunction2_1413e6370* BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413e6370** a_vm);
};

ScriptNativeFunction2_1413e6370* ScriptNativeFunction2_1413e6370::BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413e6370** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142da3228;
	ScriptStateScope_1413e6370 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	m_parameters[1].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413e6370
