#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include <stddef.h>
#include <new>

// @f4 0x1413a4f30
// GameScript::BindAlchemyItemTypeToScript   bgsalchemyitembindings.cpp:20
namespace f4m_1413a4f40 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 48 as "Potion".  src: STRING "Potion"
void GameScript_BindAlchemyItemTypeToScript(Holder* holder)
{
    holder->sink->Report(48, "Potion");
}
}   // namespace f4m_1413a4f40

// @f4 0x1413a5050
// `GameScript::BindAlchemyItemToScript'::`2'::mem_Potion_IsHostile::Potion_IsHostile   bgsalchemyitembindings.cpp:29
namespace f4m_1413a5060 {
struct Record_1413a5060 { unsigned char unknown[0xb0]; int count; };

bool f_2_mem_Potion_IsHostile_Potion_IsHostile(void*, void*, const Record_1413a5060* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413a5060

// @f4 0x1413a5080
// <lambda_17d3f0b89a05e112ba4a9917d1d6b0c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a5090 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_17d3f0b8_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413a5090

// @f4 0x1413a5100
// <lambda_204079482f287718ee3d9164b2c6779d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a5110 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_20407948_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a5110

// @f4 0x1413a5190
// <lambda_4ded593508984d9f1c6c128163efbc1a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a51a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4ded5935_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a51a0

// @f4 0x1413a51b0
// <lambda_4ded593508984d9f1c6c128163efbc1a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a51c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4ded5935(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a51c0

// @f4 0x1413a51e0
// <lambda_0133b0e998e9130abb8d0ad21c99d85b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a51f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413a51f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413a51f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413a51f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1413a51f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_0133b0e9_op_call(void* context, Entry1413a51f0** item)
{
    EntryManager1413a51f0* manager = DAT_1458cd0a0;
    Entry1413a51f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413a51f0

// @f4 0x1413a5230
// <lambda_0133b0e998e9130abb8d0ad21c99d85b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a5240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0133b0e9(ManagedObject* const& object)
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
}   // namespace f4m_1413a5240

// @f4 0x1413a5290
// BSScript::NativeFunction0<AlchemyItem,bool>::NativeFunction0<AlchemyItem,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413a52a0 {
struct AlchemyItem;
struct NativeAlchemyPredicate;

typedef bool (*AlchemyPredicate)(AlchemyItem*);

extern void* DAT_142d98a38;
extern __declspec(thread) int32_t etMemContextS;

NativeAlchemyPredicate* NF_util_NativeFunctionBase_ctor(NativeAlchemyPredicate* function, const char* name,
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

struct NativeAlchemyPredicate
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
    AlchemyPredicate predicate;

    NativeAlchemyPredicate* BSScript_NativeFunction0_ctor(const char* name, const char* scriptClass, AlchemyPredicate callback);
};

NativeAlchemyPredicate* NativeAlchemyPredicate::BSScript_NativeFunction0_ctor(const char* name, const char* scriptClass,
                                                          AlchemyPredicate callback)
{
    NF_util_NativeFunctionBase_ctor(this, name, scriptClass, false, 0);
    predicate = callback;
    dispatch = &DAT_142d98a38;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413a52a0

// @f4 0x1413a5320
// BSScript::NativeFunction0<AlchemyItem,bool>::`scalar deleting destructor'
namespace f4m_1413a5330 {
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
}   // namespace f4m_1413a5330

// @f4 0x1413a5380
// BSScript::NativeFunction0<AlchemyItem,bool>::StubHandler<bool,0,BSScript::NativeFunction0<AlchemyItem,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413a5390 {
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
struct TypeInfo_1413a5390
{
	TypeInfo_1413a5390() {}
	explicit TypeInfo_1413a5390(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413a5390
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413a5390(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413a5390(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413a5390() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413a5390& operator=(Variable_1413a5390&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413a5390 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413a5390& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413a5390 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413a5390

// @f4 0x1413a5440
// BSScript::TypeTraits<AlchemyItem *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413a5450 {
struct ScriptObjectRef_1413a5450 {
    void* obj;
};

struct HandlePolicy_1413a5450 {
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

extern HandlePolicy_1413a5450* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413a5450* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413a5450(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x30)
void* UnpackScriptForm_1413a5450(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a5450(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x30u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x30u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a5450

// @f4 0x1413a5500
// BSScript::NativeFunction0<AlchemyItem,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a5510 {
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
}   // namespace f4m_1413a5510

// @f4 0x1413a5510
// BSScript::SelfTraits<AlchemyItem>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413a5520 {
// src: reasoned - non-null pointer at 0x0
bool BSScript_SelfTraits_IsValid(void* self)
{
    return (*(void**)((char*)self + 0x0)) != nullptr;
}
}   // namespace f4m_1413a5520

// @f4 0x1413a5520
// BSScript::NativeFunction0<AlchemyItem,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a5530 {
struct VMValue;
struct VMStack;
struct VirtualMachine;

// One call frame on a script stack.
struct StackFrame
{
    VMStack* stack;
};

typedef bool (*AlchemyItemCallback)();

uint32_t BSScript_Stack_GetPageForFrame(VMStack* stack, StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(VMValue* result, AlchemyItemCallback callback, VirtualMachine* vm, uint32_t stackID, void* baseValue);

// Papyrus native function binding on an AlchemyItem taking no arguments and returning a bool.
struct AlchemyItemNativeFunction
{
    uint8_t pad00[0x50];
    AlchemyItemCallback callback;  // 0x50

    bool BSScript_NativeFunction0_MarshallAndDispatch(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue, StackFrame* frame);
};

// Sets up the frame's arguments (there are none) and invokes the bound callback.
bool AlchemyItemNativeFunction::BSScript_NativeFunction0_MarshallAndDispatch(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue,
                                              StackFrame* frame)
{
    BSScript_Stack_GetPageForFrame(frame->stack, frame);
    return NativeFunction0_StubHandler_CallStub(result, callback, vm, stackID, baseValue);
}
}   // namespace f4m_1413a5530

// @f4 0x1413a5580
// BSScript::TypeTraits<AlchemyItem *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413a5590 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413a5590_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a5590_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a5590(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x30, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a5590

// @f4 0x142ad62c0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad62d0 {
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
}   // namespace f4m_142ad62d0

// @f4 0x142ad62f0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad6300 {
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
}   // namespace f4m_142ad6300

// @f4 0x142ad6320
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad6330 {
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
}   // namespace f4m_142ad6330

// @f4 0x142ad6350
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad6360 {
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
}   // namespace f4m_142ad6360

// @f4 0x142ad6380
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad6390 {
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
}   // namespace f4m_142ad6390

// @f4 0x142bf8600
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8610

// @f4 0x142bf8610
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf8620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf8620

// @f4 0x142bf8620
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf8630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf8630

// @f4 0x142bf8630
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf8640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf8640

// @f4 0x142bf8640
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf8650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf8650
