#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <utility>
#include <stdint.h>

// @f4 0x141447f60
// BSScript::Internal::CreateVarFromValue<TESQuest>   bsscripttypetraitsobject.inl:44
namespace f4m_141447f70 {
struct _141447f70_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141447f70_TypePtr {
    _141447f70_TypeInfo* ptr;
    _141447f70_TypePtr() : ptr(0) {}
    ~_141447f70_TypePtr() {
        _141447f70_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141447f70_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141447f70_Variable {
    _141447f70_VarType type;
    uint64_t value;
};

struct _141447f70_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141447f70_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141447f70_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141447f70_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141447f70_VarType* BSScript_TypeInfo_ctor(_141447f70_VarType* out, _141447f70_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141447f70_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject(void** objPtr, void* obj, _141447f70_Policy* pol, _141447f70_VM* vm);
_141447f70_VarType* BSScript_TypeInfo_ctor_2(_141447f70_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141447f70_Variable* v);
void BSScript_Variable_FromObject(_141447f70_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141447f70() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141447f70_ObjPtr {
    void* ptr;
    _141447f70_ObjPtr() : ptr(0) {}
    ~_141447f70_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141447f70(), p, false);
        }
    }
};

static inline void InitType_141447f70(_141447f70_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141447f70(_141447f70_Variable* v, const _141447f70_VarType& t) {
    _141447f70_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x50 and stores it in the output variable.
// src: reasoned name
_141447f70_Variable* BindScriptObject_141447f70(_141447f70_Variable* out, void* obj, _141447f70_VM* vm) {
    InitType_141447f70(&out->type);
    out->value = 0;
    if (obj) {
        _141447f70_VarType vt;
        {
            _141447f70_TypePtr tp;
            _141447f70_VarType tmp;
            _141447f70_VarType def;
            _141447f70_VarType* p;
            if (vm->ResolveType(0x50, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141447f70_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x50, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141447f70_VarType tmp2;
            ResetVar_141447f70(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141447f70

// @f4 0x141448190
// BSScript::Internal::CreateVarFromValue<TESPackage>   bsscripttypetraitsobject.inl:44
namespace f4m_1414481a0 {
struct _1414481a0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1414481a0_TypePtr {
    _1414481a0_TypeInfo* ptr;
    _1414481a0_TypePtr() : ptr(0) {}
    ~_1414481a0_TypePtr() {
        _1414481a0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1414481a0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1414481a0_Variable {
    _1414481a0_VarType type;
    uint64_t value;
};

struct _1414481a0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1414481a0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1414481a0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1414481a0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1414481a0_VarType* BSScript_TypeInfo_ctor(_1414481a0_VarType* out, _1414481a0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1414481a0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, _1414481a0_Policy* pol, _1414481a0_VM* vm);
_1414481a0_VarType* BSScript_TypeInfo_ctor_2(_1414481a0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1414481a0_Variable* v);
void BSScript_Variable_FromObject(_1414481a0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1414481a0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1414481a0_ObjPtr {
    void* ptr;
    _1414481a0_ObjPtr() : ptr(0) {}
    ~_1414481a0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1414481a0(), p, false);
        }
    }
};

static inline void InitType_1414481a0(_1414481a0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1414481a0(_1414481a0_Variable* v, const _1414481a0_VarType& t) {
    _1414481a0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x52 and stores it in the output variable.
// src: reasoned name
_1414481a0_Variable* BindScriptObject_1414481a0(_1414481a0_Variable* out, void* obj, _1414481a0_VM* vm) {
    InitType_1414481a0(&out->type);
    out->value = 0;
    if (obj) {
        _1414481a0_VarType vt;
        {
            _1414481a0_TypePtr tp;
            _1414481a0_VarType tmp;
            _1414481a0_VarType def;
            _1414481a0_VarType* p;
            if (vm->ResolveType(0x52, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1414481a0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x52, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1414481a0_VarType tmp2;
            ResetVar_1414481a0(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1414481a0

// @f4 0x141448440
// BSScript::Internal::BindCObject<TESQuest>   bsscripttypetraitsobject.inl:21
namespace f4m_141448450 {
// BSScript_Internal_BindCObject: binds a script object to the game object it stands for: looks up the type id of the object's script
// type, takes the object's handle from the handle policy, and binds when the handle is of that type or is the empty
// handle. Names after CommonLibF4 (BSScript.h: Object, ObjectTypeInfo, IObjectHandlePolicy, IVirtualMachine,
// ObjectBindPolicy; BSTSmartPointer.h); private stand-ins until include/ has them, unnamed slots by offset.

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    uint8_t unknown00c[0x4];
    BSFixedString name;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : _ptr(0)
    {
        if (other._ptr)
        {
            _ptr = other._ptr;
            _InterlockedIncrement(&_ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (_ptr && _InterlockedDecrement(&_ptr->refCount) == 0)
            delete _ptr;
    }

    T* operator->() const { return _ptr; }

    T* _ptr;
};

class Object
{
public:
    uint8_t unknown000[0x8];
    BSTSmartPointer<ObjectTypeInfo> type;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, size_t handle) const;
    virtual bool GetHandleType(size_t handle, uint32_t& type) const;
    virtual bool IsHandleLoaded(size_t handle) const;
    virtual bool IsHandleObjectAvailable(size_t handle) const;
    virtual bool ShouldAttemptToCleanHandle(size_t handle) const;
    virtual size_t EmptyHandle() const;
    virtual size_t GetHandleForObject(uint32_t type, const void* object) const;
};

class ObjectBindPolicy
{
public:
    void BSScript_ObjectBindPolicy_BindObject(const BSTSmartPointer<Object>& object, size_t handle);   // BindObject (src: CommonLibF4 id 709728)
};
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, uint32_t& typeID) const;
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual ObjectBindPolicy& GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject(const BSTSmartPointer<Object>& object, const void* source, IObjectHandlePolicy& policy,
                   IVirtualMachine& vm)
{
    uint32_t typeID = 0;
    BSTSmartPointer<ObjectTypeInfo> typeInfo(object->type);
    if (vm.GetTypeIDForScriptObject(typeInfo->name, typeID))
    {
        size_t handle = policy.GetHandleForObject(0x50, source);   // kQUST (CommonLibF4 TESForms.h)
        if (policy.HandleIsType(typeID, handle) || handle == policy.EmptyHandle())
            vm.GetObjectBindPolicy().BSScript_ObjectBindPolicy_BindObject(object, handle);
    }
}
}   // namespace f4m_141448450

// @f4 0x1414488d0
// BSScript::NativeFunction0<TESPackage,TESQuest *>::StubHandler<TESQuest *,0,BSScript::NativeFunction0<TESPackage,TESQuest *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1414488e0 {
// The object the native function is bound to.
struct Self_1414488e0;
// The object the native function returns.
struct Return_1414488e0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1414488e0;
struct VirtualMachine_1414488e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1414488e0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414488e0
{
	~Variable_1414488e0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414488e0& operator=(Variable_1414488e0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414488e0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_1414488e0& arSelf,
	Return_1414488e0* (*apStub)(IVirtualMachine_1414488e0*, unsigned int, Self_1414488e0*), VirtualMachine_1414488e0* apVM,
	unsigned int auiStackID, Variable_1414488e0& arRetValue)
{
	Self_1414488e0* pSelf = static_cast<Self_1414488e0*>(BSScript_TypeTraits_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414488e0 kResult;
		BSScript_Internal_CreateVarFromValue(&kResult, apStub(reinterpret_cast<IVirtualMachine_1414488e0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1414488e0

// @f4 0x141448970
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::StubHandler<TESPackage const *,0,BSScript::NativeFunction0<TESPackage,TESPackage const *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_141448980 {
// The object the native function is bound to.
struct Self_141448980;
// The object the native function returns.
struct Return_141448980;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141448980;
struct VirtualMachine_141448980;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_141448980
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141448980
{
	~Variable_141448980() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141448980& operator=(Variable_141448980&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141448980 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_2(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_141448980& arSelf,
	Return_141448980* (*apStub)(IVirtualMachine_141448980*, unsigned int, Self_141448980*), VirtualMachine_141448980* apVM,
	unsigned int auiStackID, Variable_141448980& arRetValue)
{
	Self_141448980* pSelf = reinterpret_cast<Self_141448980*>(BSScript_TypeTraits_ExtractFromVariable(reinterpret_cast<const void*>(&arSelf), reinterpret_cast<void*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141448980 kResult;
		BSScript_Internal_CreateVarFromValue_2(&kResult, apStub(reinterpret_cast<IVirtualMachine_141448980*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141448980
