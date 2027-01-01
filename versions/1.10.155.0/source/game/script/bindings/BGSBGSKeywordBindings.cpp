#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <stddef.h>
#include "BSFixedString.h"

// @f4 0x1413a8290
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413a82a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413a82a0

// @f4 0x1413a82b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413a82c0 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413a82c0

// @f4 0x1413a82f0
// GameScript::`anonymous namespace'::mem_Keyword_SendStoryEvent   bgsbgskeywordbindings.cpp:35
namespace f4m_1413a8300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj40
{
    void* m0;
    const char* m8;
};

extern Object* DAT_1458d0778;
extern int BGSScriptEvent_uiIndex;
extern unsigned char DAT_142d8dce0[];
extern char DAT_142d99050[];
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* BGSScriptEvent_ctor(void*, void*, void*, void*, void*, int, int);
extern "C" void* BGSStoryEventManager_AddEvent(void*, int, void*);
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*) throw();
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Keyword_SendStoryEvent(Object2* apArg1, int apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, int apArg7, int apArg8)
{
    Object* global = DAT_1458d0778;
    void* arg4 = apArg4;
    void* arg3 = apArg3;
    int arg2 = apArg2;
    Object2* arg1 = apArg1;
    if (global->md0 != 0)
    {
        unsigned char scriptEvent[12];
        BGSScriptEvent_ctor(scriptEvent, arg3, arg4, apArg5, apArg6, apArg7, apArg8);
        void* result2 = BSTSingletonImplicit_QInstance();
        BGSStoryEventManager_AddEvent(result2, BGSScriptEvent_uiIndex, scriptEvent);
        return;
    }
    else
    {
        StackObj40 errorMsg;
        unsigned char errorText[16];
        BSScript_ICachedErrorMessage_ctor(&errorMsg);
        errorMsg.m0 = DAT_142d8dce0;
        errorMsg.m8 = DAT_142d99050;
        BSFixedString_ctor(errorText);
        arg1->vf60(&errorMsg, arg2, 2);
        BSFixedString_dtor(errorText);
        BSScript_ICachedErrorMessage_dtor(&errorMsg);
    }
}
}   // namespace f4m_1413a8300

// @f4 0x1413a8550
// GameScript::BindBGSKeywordTypeToScript   bgsbgskeywordbindings.cpp:80
namespace f4m_1413a8560 {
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

// Reports entry 4 as "Keyword".  src: STRING "Keyword"
void GameScript_BindBGSKeywordTypeToScript(Holder* holder)
{
    holder->sink->Report(4, "Keyword");
}
}   // namespace f4m_1413a8560

// @f4 0x1413a86e0
// <lambda_72a7cca95e9da96e3dc43a110f879d8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a86f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_72a7cca9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a86f0

// @f4 0x1413a8760
// <lambda_a8dc0ae76835ddbe90ce61d07b218498>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413a8770 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a8dc0ae7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a8770

// @f4 0x1413a87f0
// <lambda_f43d32c9d3c2691f0955d1fce998fe0b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a8800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f43d32c9_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413a8800

// @f4 0x1413a8840
// <lambda_f43d32c9d3c2691f0955d1fce998fe0b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a8850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f43d32c9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413a8850

// @f4 0x1413a88c0
// <lambda_e1a8e113995675c6fe384cdf52b3dbfd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413a88d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e1a8e113_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a88d0

// @f4 0x1413a88e0
// <lambda_e1a8e113995675c6fe384cdf52b3dbfd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413a88f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e1a8e113(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a88f0

// @f4 0x1413a8cf0
// BSScript::NativeLatentFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::NativeLatentFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectR   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413a8d00 {
extern const void* const DAT_142d99238; // BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t>: a latent native member function of BGSKeyword.
class BGSKeywordLatentNativeFunction5
{
public: // members
    typedef void* Callback;

    BGSKeywordLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction5_ctor(BSScript::BGSKeywordLatentNativeFunction5* function, const char* name, const char* className,
                   BSScript::BGSKeywordLatentNativeFunction5::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable); bool is script type 5
BGSKeywordLatentNativeFunction5::BGSKeywordLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction5_ctor(this, name, className, callback, extra);
    vtable = &DAT_142d99238;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413a8d00

// @f4 0x1413a8d70
// BSScript::NativeFunction5<BGSKeyword,void,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::`scalar deleting destructor'
namespace f4m_1413a8d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a8d80

// @f4 0x1413a8dd0
// BSScript::NativeFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::`scalar deleting destructor'
namespace f4m_1413a8de0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject
{
    void NF_util_NativeFunctionBase_dtor();
};

ManagedObject* BSScript_NativeFunction5_scalar_deleting_destructor_2(ManagedObject* object, uint32_t deletionFlags)
{
    object->NF_util_NativeFunctionBase_dtor();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1413a8de0

// @f4 0x1413a8e30
// BSScript::NativeLatentFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::`scalar deleting destructor'
namespace f4m_1413a8e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction5_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413a8e40

// @f4 0x1413a8e90
// BSScript::NativeFunction5<BGSKeyword,void,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::StubHandler<void,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413a8ea0 {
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

typedef void (*NativeFunction1413a8ea0)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction_1413a8ea0(void* stack, NativeFunction1413a8ea0 function, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third, fourth, fifth);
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
}   // namespace f4m_1413a8ea0

// @f4 0x1413a90b0
// BSScript::TypeTraits<BGSLocation *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413a90c0 {
struct ScriptObjectRef_1413a90c0 {
    void* obj;
};

struct HandlePolicy_1413a90c0 {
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

extern HandlePolicy_1413a90c0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413a90c0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413a90c0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6b)
void* UnpackScriptForm_1413a90c0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a90c0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6bu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6bu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a90c0

// @f4 0x1413a9170
// BSScript::TypeTraits<BGSLocation *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413a9180 {
// Private stand-in for BSScript_TypeTraits_GetFromStackFrame (Q5 debt until shared headers land).
struct ElementHolder {
    void* lookup;                // 0x00
    char pad0008[0x30];
    unsigned int count;          // 0x38
};

void* BSScript_Stack_GetStackFrameVariable(void* lookup, void* holder, unsigned int index, unsigned int extra);
void* BSScript_TypeTraits_ExtractFromVariable_2(void* found, void* link);

// Bounds-checks the index, locates the entry through the lookup side, then
// hands it to the shared completion step along with the caller's link.
void* BSScript_TypeTraits_GetFromStackFrame(ElementHolder* self, unsigned int index, unsigned int extra, void* link)
{
    if (index < self->count) {
        return BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(self->lookup, self, index, extra), link);
    }

    return NULL;
}
}   // namespace f4m_1413a9180

// @f4 0x1413a91b0
// BSScript::NativeFunction5<BGSKeyword,void,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a91c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a91c0

// @f4 0x1413a91c0
// BSScript::NativeFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413a91d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a91d0

// @f4 0x1413a91d0
// BSScript::SelfTraits<BGSKeyword>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413a91e0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413a91e0

// @f4 0x1413a91e0
// BSScript::NativeFunction5<BGSKeyword,void,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a91f0 {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool NativeFunction5_StubHandler_CallStub(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a91f0
template <>
bool NativeFunction5<BGSKeyword, void, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return NativeFunction5_StubHandler_CallStub(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413a91f0

// @f4 0x1413a9380
// BSScript::NativeFunction5<BGSKeyword,bool,BGSLocation *,TESObjectREFR *,TESObjectREFR *,unsigned int,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413a9390 {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool NativeFunction5_StubHandler_CallStub_2(BSScript::Variable& arSelf, bool (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a9390
template <>
bool NativeFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return NativeFunction5_StubHandler_CallStub_2(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413a9390

// @f4 0x1413a9520
// BSScript::TypeTraits<BGSLocation *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_1413a9530 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 107, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a9530

// @f4 0x1413a95a0
// BSScript::TypeTraits<BGSLocation *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413a95b0 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413a95b0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a95b0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a95b0(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6b, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a95b0

// @f4 0x142ad6cf0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad6d00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad6d00

// @f4 0x142ad6d00
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad6d10 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad6d10

// @f4 0x142ad6d30
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad6d40 {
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
}   // namespace f4m_142ad6d40

// @f4 0x142ad6d60
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad6d70 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad6d70

// @f4 0x142ad6d90
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad6da0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad6da0

// @f4 0x142ad6dc0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad6dd0 {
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
}   // namespace f4m_142ad6dd0

// @f4 0x142bf8980
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8990

// @f4 0x142bf8990
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf89a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf89a0

// @f4 0x142bf89a0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf89b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf89b0

// @f4 0x142bf89b0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf89c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf89c0

// @f4 0x142bf89c0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf89d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf89d0
