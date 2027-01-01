#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <utility>

// @f4 0x1413a5d90
// BSScript::Internal::BindCObject<TESQuest>   bsscripttypetraitsobject.inl:21
namespace f4m_1413a5da0 {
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
}   // namespace f4m_1413a5da0

// @f4 0x1413a60a0
// BSScript::NativeFunction0<BGSBaseAlias,TESQuest *>::StubHandler<TESQuest *,0,BSScript::NativeFunction0<BGSBaseAlias,TESQuest *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413a60b0 {
// The object the native function is bound to.
struct Self_1413a60b0;
// The object the native function returns.
struct Return_1413a60b0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413a60b0;
struct VirtualMachine_1413a60b0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413a60b0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413a60b0
{
	~Variable_1413a60b0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413a60b0& operator=(Variable_1413a60b0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413a60b0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_1413a60b0& arSelf,
	Return_1413a60b0* (*apStub)(IVirtualMachine_1413a60b0*, unsigned int, Self_1413a60b0*), VirtualMachine_1413a60b0* apVM,
	unsigned int auiStackID, Variable_1413a60b0& arRetValue)
{
	Self_1413a60b0* pSelf = static_cast<Self_1413a60b0*>(BSScript_TypeTraits_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413a60b0 kResult;
		BSScript_Internal_CreateVarFromValue(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413a60b0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413a60b0
