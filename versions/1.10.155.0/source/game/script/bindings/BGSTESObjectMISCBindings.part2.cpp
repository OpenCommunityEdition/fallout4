#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1413faba0
// GameScript::`anonymous namespace'::mem_MiscObject_GetObjectComponentCount   bgstesobjectmiscbindings.cpp:27
namespace f4m_1413fabb0 {
// src: PC_PDB_2019 0x1413fabb0

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSComponent : public TESForm
{
public:
    enum { kTypeID = 8 };
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T>
class ComponentArray
{
public:
    struct const_iterator
    {
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        const T& operator*() const { return *pEntry; }
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : pData + size); }

    template <class F>
    void ForEach(const F& arFunctor) const
    {
        for (const_iterator it = begin(), last = end(); it != last; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                break;
        }
    }

    T* pData;
    uint64_t uiCapacity;
    uint32_t size;
};

class TESObjectMISC
{
public:
    template <class F>
    void ForEachComponent(F&& arFunctor) const
    {
        if (pComponentDataA)
        {
            pComponentDataA->ForEach(
                [&](const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arEntry) -> BSContainer::ForEachResult
                {
                    if (arEntry.first->cFormType == BGSComponent::kTypeID)
                    {
                        return arFunctor(static_cast<BGSComponent*>(arEntry.first), arEntry.second.i);
                    }
                    return BSContainer::kContinue;
                });
        }
    }

    uint8_t pad00[0x158];
    ComponentArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pComponentDataA;
};

namespace BSScript
{
    namespace ErrorLogger { enum Severity { kInfo = 0, kWarning = 1, kError = 2 }; }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T apMsg) : pMsg(apMsg) {}
            virtual void GetErrorMsg(BSFixedString& arMsg) const;
            T pMsg;
            BSFixedString kCached;
        };
    }

    class IVirtualMachine
    {
    public:
        virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
        virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
        virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
        virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
        virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
        virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
        virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
        virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
        virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
        virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
        virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
        virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
        virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
        virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
        virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
        virtual void PostError(const ICachedErrorMessage& arMsg, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

unsigned int GameScript_mem_MiscObject_GetObjectComponentCount(
    BSScript::IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectMISC* apSelf,
    BGSComponent* apComponent)
{
    unsigned int retVal = 0;
    if (apComponent)
    {
        apSelf->ForEachComponent(
            [&](BGSComponent* apEntryComponent, uint32_t auiCount) -> BSContainer::ForEachResult
            {
                if (apEntryComponent == apComponent)
                    retVal = auiCount;
                return BSContainer::kContinue;
            });
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot check for a None component");
        apVM->PostError(msg, auiStackID, BSScript::ErrorLogger::kError);
    }
    return retVal;
}
}   // namespace f4m_1413fabb0

// @f4 0x1413facf0
// GameScript::BindTESObjectMISCToScript   bgstesobjectmiscbindings.cpp:60
namespace f4m_1413fad00 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

extern const char DAT_142da6be0[]; // "GetObjectComponentCount"
extern const char DAT_142da6b08[]; // "MiscObject"

class VirtualMachine_1413fad00;
class NativeFunction_1413fad00;

void GameScript_mem_MiscObject_GetObjectComponentCount(); // the native: MiscObject.GetObjectComponentCount

// src: Papyrus native function (constructor out of line)
class NativeFunction_1413fad00
{
public:
    NativeFunction_1413fad00* BSScript_NativeFunction1_ctor(const char* name, const char* className, void (*callback)(),
                                             VirtualMachine_1413fad00** vm) throw();
    uint8_t data[0x58];
};

// src: Papyrus virtual machine interface (RegisterFunction is virtual 0xd8)
class VirtualMachine_1413fad00
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A();
    virtual void RegisterFunction(NativeFunction_1413fad00* function); // 0xd8
};

// Reasoned: registers MiscObject.GetObjectComponentCount with the virtual machine.
void GameScript_BindTESObjectMISCToScript(VirtualMachine_1413fad00** vm)
{
    MemoryContextScope context(0x17);
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(NativeFunction_1413fad00), 0, false);
    NativeFunction_1413fad00* function =
        memory ? static_cast<NativeFunction_1413fad00*>(memory)->BSScript_NativeFunction1_ctor(DAT_142da6be0, DAT_142da6b08, GameScript_mem_MiscObject_GetObjectComponentCount, vm) : NULL;
    (*vm)->RegisterFunction(function);
}
}   // namespace f4m_1413fad00

// @f4 0x1413faea0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [34]>   bsscriptivirtualmachine.h:548
namespace f4m_1413faeb0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413faeb0

// @f4 0x1413faf30
// BSScript::NativeFunction1<TESObjectMISC,unsigned int,BGSComponent *>::NativeFunction1<TESObjectMISC,unsigned int,BGSComponent *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413faf40 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413faf40
{
	int m_savedState;

	ScriptStateScope_1413faf40()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413faf40
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413faf40() {}
	explicit ScriptTypeInfo_1413faf40(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413faf40 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413faf40
{
	virtual ~ScriptObjectTypeInfo_1413faf40();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413faf40
{
	ScriptObjectTypeInfo_1413faf40* m_object;

	ScriptObjectTypePtr_1413faf40() : m_object(0) {}
	~ScriptObjectTypePtr_1413faf40()
	{
		ScriptObjectTypeInfo_1413faf40* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413faf40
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413faf40& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413faf40
{
	void* m_name;
	ScriptTypeInfo_1413faf40 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413faf40
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413faf40 m_returnType;
	ScriptParameter_1413faf40* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413faf40* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da6b28;

static ScriptTypeInfo_1413faf40 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413faf40(a_rawType + 10) : ScriptTypeInfo_1413faf40(a_rawType);
}

static ScriptTypeInfo_1413faf40 ObjectParameterType(ScriptVirtualMachine_1413faf40* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413faf40 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413faf40(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VTESObjectMISC@@IPEAVBGSComponent@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x8.
struct ScriptNativeFunction1_1413faf40 : ScriptNativeFunctionBase_1413faf40
{
	void* m_callback;

	ScriptNativeFunction1_1413faf40* BSScript_NativeFunction1_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413faf40** a_vm);
};

ScriptNativeFunction1_1413faf40* ScriptNativeFunction1_1413faf40::BSScript_NativeFunction1_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413faf40** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142da6b28;
	ScriptStateScope_1413faf40 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x8);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413faf40

// @f4 0x1413fb0a0
// BSScript::NativeFunction1<TESObjectMISC,unsigned int,BGSComponent *>::StubHandler<unsigned int,BGSComponent *,0,BSScript::NativeFunction1<TESObjectMISC,unsigned int,BGSComponent *>::DummyStruct>::Call   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413fb0b0 {
// src: PC_PDB_2019 0x1413fb0b0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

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

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::StubHandler<unsigned int, BGSComponent *, false, NativeFunction1<TESObjectMISC, unsigned int, BGSComponent *>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, TESObjectMISC*, BGSComponent *), BGSComponent *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413fb0b0
