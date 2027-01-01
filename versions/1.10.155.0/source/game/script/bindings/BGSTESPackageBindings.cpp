#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x141447bb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141447bc0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141447bc0

// @f4 0x141447c00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141447c10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141447c10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141447c10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141447c10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141447c10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry141447c10** item)
{
    EntryManager141447c10* manager = DAT_1458cd0a0;
    Entry141447c10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141447c10

// @f4 0x141447c60
// <lambda_d0d92363ec162ebc79e7e2f7a00b1adb>::operator()   aiprocess.h:1380
namespace f4m_141447c70 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d0d92363_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141447c70

// @f4 0x141447c90
// <lambda_2e5344d4bde8c105705995317119a589>::operator()   aiprocess.h:1395
namespace f4m_141447ca0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2e5344d4_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141447ca0

// @f4 0x141447cb0
// <lambda_6446c9552ff3bbe0ba7be2c38d505b87>::operator()   bgsbasealias.h:166
namespace f4m_141447cc0 {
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
int lambda_6446c955_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141447cc0

// @f4 0x141447ce0
// <lambda_6446c9552ff3bbe0ba7be2c38d505b87>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141447cf0 {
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
int lambda_6446c955(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141447cf0

// @f4 0x141447d10
// GameScript::`anonymous namespace'::mem_Package_GetTemplate   bgstespackagebindings.cpp:27
namespace f4m_141447d20 {
// src: reasoned layout: the looked-up record keeps a pointer at +0x30
struct Record_141447d20 {
    void* unk00[6];
    void* value;  // 30
};

Record_141447d20* TESPackage_GetCustomPackageData(void* key);

// src: reasoned; looks up the third argument and returns the record's +0x30 pointer, or null. Name unknown.
void* GameScript_mem_Package_GetTemplate(void* unused0, void* unused1, void* key)
{
    Record_141447d20* record = TESPackage_GetCustomPackageData(key);
    return record ? record->value : 0;
}
}   // namespace f4m_141447d20

// @f4 0x141447d40
// GameScript::BindTESPackageTypeToScript   bgstespackagebindings.cpp:41
namespace f4m_141447d50 {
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

// Reports entry 82 as "Package".  src: STRING "Package"
void GameScript_BindTESPackageTypeToScript(Holder* holder)
{
    holder->sink->Report(82, "Package");
}
}   // namespace f4m_141447d50

// @f4 0x141447f30
// `GameScript::BindTESPackageToScript'::`2'::mem_Package_GetOwningQuest::Package_GetOwningQuest   bgstespackagebindings.cpp:50
namespace f4m_141447f40 {
struct Record_141447f40
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

unsigned __int64 f_2_mem_Package_GetOwningQuest_Package_GetOwningQuest(void*, void*, const Record_141447f40* self)
{
    return self->value;
}
}   // namespace f4m_141447f40

// @f4 0x1414483e0
// <lambda_e533509d2ce0f295d1bd1c2069404d70>::operator()   aiprocess.h:1441
namespace f4m_1414483f0 {
struct EntryFilter1414483f0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_e533509d_op_call(const EntryFilter1414483f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1414483f0

// @f4 0x141448420
// <lambda_76b393aa276114bb06488c8e9708036a>::operator()   aiprocess.h:1453
namespace f4m_141448430 {
void BSTArray_Add_2(void* apArg1);

int lambda_76b393aa_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141448430

// @f4 0x141448510
// BSScript::Internal::BindCObject<TESPackage>   bsscripttypetraitsobject.inl:21
namespace f4m_141448520 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Resolve(uint64_t* key, uint32_t* id);
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace f4m_141448520

// @f4 0x141448600
// <lambda_fcadbb6b6687b1716634b95cd5386003>::operator()   aiprocess.h:1441
namespace f4m_141448610 {
struct Form_141448610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141448610
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141448610** form);

struct Functor_141448610
{
    const uint8_t* formType;
    Collector_141448610** collector;

    uint32_t operator()(Form_141448610** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_fcadbb6b_op_call(Functor_141448610* self, Form_141448610** form)
{
    return (*self)(form);
}
}   // namespace f4m_141448610

// @f4 0x141448810
// BSScript::NativeFunction0<TESPackage,TESQuest *>::`scalar deleting destructor'
namespace f4m_141448820 {
struct MemoryManager;
struct NativePackageFunction;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void NF_util_NativeFunctionBase_dtor(NativePackageFunction* function);

struct NativePackageFunction
{
    NativePackageFunction* BSScript_NativeFunction0_scalar_deleting_destructor(uint32_t deleteFlags);
};

NativePackageFunction* NativePackageFunction::BSScript_NativeFunction0_scalar_deleting_destructor(uint32_t deleteFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141448820

// @f4 0x141448870
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::`scalar deleting destructor'
namespace f4m_141448880 {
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
}   // namespace f4m_141448880

// @f4 0x141448a10
// BSScript::TypeTraits<TESPackage *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_141448a20 {
struct ScriptObjectRef_141448a20 {
    void* obj;
};

struct HandlePolicy_141448a20 {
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

extern HandlePolicy_141448a20* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_141448a20* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_141448a20(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x52)
void* UnpackScriptForm_141448a20(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_141448a20(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x52u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x52u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141448a20

// @f4 0x141448ad0
// BSScript::NativeFunction0<TESPackage,TESQuest *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141448ae0 {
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
}   // namespace f4m_141448ae0

// @f4 0x141448ae0
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141448af0 {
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
}   // namespace f4m_141448af0

// @f4 0x141448af0
// BSScript::SelfTraits<TESPackage>::IsValid   bsscripttypetraits.h:94
namespace f4m_141448b00 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_141448b00

// @f4 0x141448b00
// BSScript::NativeFunction0<TESPackage,TESQuest *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141448b10 {
class TESPackage;
class TESQuest;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, TESQuest*>::Callback callback,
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

template bool NativeFunction0<TESPackage, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b10

// @f4 0x141448b60
// BSScript::NativeFunction0<TESPackage,TESPackage const *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141448b70 {
class TESPackage;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESPackage, const TESPackage*>::Callback callback,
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

template bool NativeFunction0<TESPackage, const TESPackage*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141448b70

// @f4 0x141448bc0
// BSScript::TypeTraits<TESPackage *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_141448bd0 {
struct ScriptVariable;
struct ScriptObject;

struct ObjectHandlePolicy
{
    virtual ~ObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* BSScript_Object_pHandlePolicy;

uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* value);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptVariable* value);
uint64_t BSScript_Object_GetHandle(const ScriptObject* object);

inline bool IsScriptObject(const ScriptVariable* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_TypeMatches(const ScriptVariable* value)
{
    const bool isObject = IsScriptObject(value);
    if (isObject)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(value);
        if (object && BSScript_Object_pHandlePolicy->IsType(0x52, BSScript_Object_GetHandle(object)))
        {
            return true;
        }
        return false;
    }
    return isObject;
}
}   // namespace f4m_141448bd0

// @f4 0x142adc7b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142adc7c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142adc7c0

// @f4 0x142adc7c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142adc7d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142adc7d0

// @f4 0x142adc7d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adc7e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adc7e0

// @f4 0x142adc7f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adc800 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adc800

// @f4 0x142adc810
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142adc820 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142adc820

// @f4 0x142adc830
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adc840 {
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
}   // namespace f4m_142adc840

// @f4 0x142adc860
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adc870 {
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
}   // namespace f4m_142adc870

// @f4 0x142adc890
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adc8a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString sSelfVarNameC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void BSScript_Constants_destroy_sSelfVarNameC();

// Dynamic initializer: interns "self" and registers its release at exit.
void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adc8a0

// @f4 0x142adc8c0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adc8d0 {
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
}   // namespace f4m_142adc8d0

// @f4 0x142adc8f0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adc900 {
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
}   // namespace f4m_142adc900

// @f4 0x142bfae20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bfae30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfae30

// @f4 0x142bfae30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bfae40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bfae40

// @f4 0x142bfae40
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfae50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfae50

// @f4 0x142bfae50
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfae60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfae60

// @f4 0x142bfae60
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfae70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC_2() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfae70

// @f4 0x142bfae70
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfae80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfae80

// @f4 0x142bfae80
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfae90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfae90
