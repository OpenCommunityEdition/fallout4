#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x141384740
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141384750 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141384750

// @f4 0x141384790
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413847a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413847a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413847a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413847a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1413847a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1413847a0** item)
{
    EntryManager1413847a0* manager = DAT_1458cd0a0;
    Entry1413847a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413847a0

// @f4 0x1413847e0
// GameScript::`anonymous namespace'::mem_ActiveMagicEffect_GetCasterActor   bgsactiveeffectbindings.cpp:29
namespace f4m_1413847f0 {
struct Payload_1413847f0 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
};

struct RefSubObject_1413847f0 {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* key, Payload_1413847f0** out);

Payload_1413847f0* GameScript_mem_ActiveMagicEffect_GetCasterActor(void* unused, void* unused2, uint8_t* source)
{
    uint32_t key = *(uint32_t*)(source + 0x38);
    Payload_1413847f0* payload = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&key, &payload);

    if (payload != 0) {
        RefSubObject_1413847f0* sub = (RefSubObject_1413847f0*)((uint8_t*)payload + 0x20);
        if ((_InterlockedDecrement(&sub->refCount) & 0x3ff) == 0) {
            sub->unk08();
        }
    }
    return payload;
}
}   // namespace f4m_1413847f0

// @f4 0x141384840
// GameScript::`anonymous namespace'::mem_ActiveMagicEffect_GetTargetActor   bgsactiveeffectbindings.cpp:43
namespace f4m_141384850 {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};
class ActiveEffect
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    MagicTarget* pTarget;   // 0x58
};

namespace GameScript {

// src: STRING "GetTargetActor" (native function of the script class ActiveMagicEffect)
Actor* GetTargetActor(BSScript::IVirtualMachine*, unsigned int, ActiveEffect* apEffect)
{
    return apEffect->pTarget ? apEffect->pTarget->GetTargetAsActor() : 0;
}

}
}   // namespace f4m_141384850

// @f4 0x141384860
// GameScript::`anonymous namespace'::mem_ActiveMagicEffect_StartObjectProfiling   bgsactiveeffectbindings.cpp:58
namespace f4m_141384870 {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct ProfileTarget
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct ProfileSource
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32();
	virtual ProfileTarget* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void GameScript_mem_ActiveMagicEffect_StartObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_RegisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource::GameScript_mem_ActiveMagicEffect_StartObjectProfiling(unsigned int a_stack, void* a_name)
{
	void* entry = GameVM_GetProfiler(DAT_1458d3308);
	if (entry) {
		GameScript_Profiler_RegisterObjectForProfile(entry, GetTarget()->Query(0xA3, a_name));
	} else {
		CachedErrorMessage message;
		BSScript_ICachedErrorMessage_ctor(&message);
		message.m_vtable = DAT_142d8dce0;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		BSFixedString_ctor(&message.m_converted);
		TraceError(message, a_stack, 1);
		BSFixedString_dtor(&message.m_converted);
		BSScript_ICachedErrorMessage_dtor(&message);
	}
}
}   // namespace f4m_141384870

// @f4 0x141384930
// GameScript::`anonymous namespace'::mem_ActiveMagicEffect_StopObjectProfiling   bgsactiveeffectbindings.cpp:76
namespace f4m_141384940 {
// The object the virtual machine asks for the value.  src: reasoned name
struct ScriptValueHost;

struct ScriptValueHostVtable {
    unsigned char unused[0x38];
    void* (*GetValue)(ScriptValueHost* self, uint32_t kind, void* arg);   // 0x38
};

struct ScriptValueHost {
    ScriptValueHostVtable* vtable;   // 0x00
};

// The virtual machine object whose two virtual functions this call uses.
// src: reasoned name (BSScript::Internal::VirtualMachine)
struct VirtualMachine;

struct VirtualMachineVtable {
    unsigned char unused0[0x198];
    ScriptValueHost* (*GetValueHost)(VirtualMachine* self);               // 0x198
    unsigned char unused1[0x1e0 - 0x1a0];
    void (*ReportError)(VirtualMachine* self, void* error, uint32_t arg, uint32_t mode);  // 0x1e0
};

struct VirtualMachine {
    VirtualMachineVtable* vtable;    // 0x00
};

// The local error value handed to ReportError.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<const char*>)
struct CachedErrorMessage {
    void* vtable;                    // 0x00
    const char* message;             // 0x08
    void* text;                      // 0x10 (BSFixedString)
};

extern "C" void* DAT_1458d3308;      // the script system singleton
extern "C" void* DAT_142d8dce0[];    // CachedErrorMessageImpl<const char*> vtable

extern "C" void* GameVM_GetProfiler(void* apSystem);
extern "C" void GameScript_Profiler_UnregisterObjectForProfile(void* apTarget, void* apValue);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* apError);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* apError);
extern "C" void BSFixedString_ctor(void* apString);
extern "C" void BSFixedString_dtor(void* apString);

// Profiles the script request when profiling is enabled, otherwise reports
// that it is disabled.  src: reasoned name
void GameScript_mem_ActiveMagicEffect_StopObjectProfiling(VirtualMachine* self, uint32_t arg, void* value)
{
    void* profiler = GameVM_GetProfiler(DAT_1458d3308);

    if (profiler) {
        ScriptValueHost* host = self->vtable->GetValueHost(self);
        GameScript_Profiler_UnregisterObjectForProfile(profiler, host->vtable->GetValue(host, 0xa3, value));
    } else {
        CachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = DAT_142d8dce0;
        error.message = "Script profiling is disabled - profiling request ignored";
        BSFixedString_ctor(&error.text);

        self->vtable->ReportError(self, &error, arg, 1);

        BSFixedString_dtor(&error.text);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}   // namespace f4m_141384940

// @f4 0x141384a00
// GameScript::BindActiveEffectTypeToScript   bgsactiveeffectbindings.cpp:94
namespace f4m_141384a10 {
// src: STRING "ActiveMagicEffect" (the script object type name it passes); reasoned name. It forwards the type id 0xA3 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindActiveEffectTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA3, "ActiveMagicEffect");
}
}   // namespace f4m_141384a10

// @f4 0x141384a20
// GameScript::BindActiveEffectToScript   bgsactiveeffectbindings.cpp:101
namespace f4m_141384a30 {
class ActiveEffect;
class Actor;
class EffectSetting;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d936b8;
extern void NF_util_NativeFunctionBase_ctor(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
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

typedef Actor* (*ActorGetter)(PapyrusVM*, unsigned, ActiveEffect*);
typedef EffectSetting* (*EffectGetter)(PapyrusVM*, unsigned, ActiveEffect*);
extern void f_2_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel(PapyrusVM*, unsigned, ActiveEffect*);
extern void GameScript_mem_ActiveMagicEffect_StartObjectProfiling(PapyrusVM*, unsigned, ActiveEffect*);
extern void GameScript_mem_ActiveMagicEffect_StopObjectProfiling(PapyrusVM*, unsigned, ActiveEffect*);
extern EffectSetting* f_3_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* GameScript_mem_ActiveMagicEffect_GetCasterActor(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* GameScript_mem_ActiveMagicEffect_GetTargetActor(PapyrusVM*, unsigned, ActiveEffect*);
extern NativeFunctionBase* BSScript_NativeFunction0_ctor(void*, const char*, const char*, EffectGetter, PapyrusVM**);
extern NativeFunctionBase* BSScript_NativeFunction0_ctor_2(void*, const char*, const char*, ActorGetter, PapyrusVM**);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };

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

void GameScript_BindActiveEffectToScript(PapyrusVM** machine)
{
    typedef BSScript::NativeFunction0<ActiveEffect, void> Command;
    const char* object = "ActiveMagicEffect";
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine, new Command("Dispel", object, f_2_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel, DAT_142d936b8));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ctor(storage, "GetBaseObject", object, f_3_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ctor_2(storage, "GetCasterActor", object, GameScript_mem_ActiveMagicEffect_GetCasterActor, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ctor_2(storage, "GetTargetActor", object, GameScript_mem_ActiveMagicEffect_GetTargetActor, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new Command("StartObjectProfiling", object, GameScript_mem_ActiveMagicEffect_StartObjectProfiling, DAT_142d936b8));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StartObjectProfiling", true);
    (*machine)->methods->bindNativeMethod(*machine, new Command("StopObjectProfiling", object, GameScript_mem_ActiveMagicEffect_StopObjectProfiling, DAT_142d936b8));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StopObjectProfiling", true);
    registration.restore();
}
}   // namespace f4m_141384a30

// @f4 0x141384dc0
// `GameScript::BindActiveEffectToScript'::`2'::mem_ActiveMagicEffect_Dispel::ActiveMagicEffect_Dispel   bgsactiveeffectbindings.cpp:103
namespace f4m_141384dd0 {
class ActiveEffect { public: void Dispel(bool); };

void f_2_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel(void*, void*, ActiveEffect* effect)
{
    effect->Dispel(false);
}
}   // namespace f4m_141384dd0

// @f4 0x141384dd0
// `GameScript::BindActiveEffectToScript'::`3'::mem_ActiveMagicEffect_GetBaseObject::ActiveMagicEffect_GetBaseObject   bgsactiveeffectbindings.cpp:104
namespace f4m_141384de0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void ActiveEffect_QEffectSetting(void*, void*, void*);

void f_3_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject(void* apArg1, void* apArg2, void* apArg3)
{
    ActiveEffect_QEffectSetting(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141384de0

// @f4 0x141384df0
// <lambda_b34020f803769dde5ebfd03569cee5d8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141384e00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b34020f8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384e00

// @f4 0x141384e70
// <lambda_20fd89123af0d54866560a8652b870c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141384e80 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_20fd8912_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384e80

// @f4 0x141384ef0
// <lambda_d4100f5748188eced09c62e8dce6281c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141384f00 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d4100f57_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141384f00

// @f4 0x141384f80
// <lambda_577769ef53daf7d6c637475cf6ec5c46>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141384f90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_577769ef_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141384f90

// @f4 0x141384fa0
// <lambda_577769ef53daf7d6c637475cf6ec5c46>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141384fb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_577769ef(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141384fb0

// @f4 0x141384ff0
// <lambda_eaedf73742bd1e6a2a18aa504f0387e7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141385000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eaedf737_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141385000

// @f4 0x141385040
// <lambda_eaedf73742bd1e6a2a18aa504f0387e7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141385050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eaedf737(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141385050

// @f4 0x1413850a0
// <lambda_1271dd50db0a7dc95b6b019e4a34e0ce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413850b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413850b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413850b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413850b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1413850b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_1271dd50_op_call(void* context, Entry1413850b0** item)
{
    EntryManager1413850b0* manager = DAT_1458cd0a0;
    Entry1413850b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413850b0

// @f4 0x1413850f0
// <lambda_1271dd50db0a7dc95b6b019e4a34e0ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141385100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1271dd50(ManagedObject* const& object)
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
}   // namespace f4m_141385100

// @f4 0x141385150
// BSScript::Internal::CreateVarFromValue<EffectSetting>   bsscripttypetraitsobject.inl:44
namespace f4m_141385160 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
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
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x15: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x15, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x15, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141385160

// @f4 0x1413855b0
// BSScript::Internal::BindCObject<EffectSetting>   bsscripttypetraitsobject.inl:21
namespace f4m_1413855c0 {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct _1413855c0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413855c0_Holder {
    void* f00;
    _1413855c0_Ref* ref;
};

struct _1413855c0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413855c0_Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1413855c0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413855c0_Self {
    _1413855c0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413855c0_Ctx* ctx, _1413855c0_Target* tgt);
};

void __fastcall _1413855c0_Self::ApplyValue(void* key, _1413855c0_Ctx* ctx, _1413855c0_Target* tgt) {
    _1413855c0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x15, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413855c0

// @f4 0x141385680
// BSScript::Internal::BindCObject<Actor>   bsscripttypetraitsobject.inl:21
namespace f4m_141385690 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_2(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_141385690

// @f4 0x1413859a0
// BSScript::NativeFunction0<ActiveEffect,void>::NativeFunction0<ActiveEffect,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413859b0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d936b8[];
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

NativeFunction* BSScript_NativeFunction0_ctor_3(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d936b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413859b0

// @f4 0x141385a50
// BSScript::NativeFunction0<ActiveEffect,Actor *>::`scalar deleting destructor'
namespace f4m_141385a60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141385a60

// @f4 0x141385ab0
// BSScript::NativeFunction0<ActiveEffect,EffectSetting *>::`scalar deleting destructor'
namespace f4m_141385ac0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_2(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141385ac0

// @f4 0x141385b10
// BSScript::NativeFunction0<ActiveEffect,void>::`scalar deleting destructor'
namespace f4m_141385b20 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_destructor_3(Obj* self, int flag)
{
    NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141385b20

// @f4 0x141385b70
// BSScript::NativeFunction0<ActiveEffect,Actor *>::StubHandler<Actor *,0,BSScript::NativeFunction0<ActiveEffect,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_141385b80 {
// src: RTTI
class Actor;
// src: RTTI
class ActiveEffect;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_141385b80;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word.
struct TypeInfo_141385b80
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141385b80
{
	~Variable_141385b80() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141385b80& operator=(Variable_141385b80&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_141385b80 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
ActiveEffect* BSScript_TypeTraits_ExtractFromVariable(const Variable_141385b80& arVariable, IVirtualMachine_141385b80& arVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
Variable_141385b80 BSScript_Internal_CreateVarFromValue_2(Actor* apValue, BSScript::Internal::VirtualMachine* apVM);

namespace BSScript
{
	// src: PC_PDB_2019 0x141385b80
	template <class SelfType, class ReturnType>
	class NativeFunction0
	{
	public:
		struct DummyStruct;

		// src: PC_PDB_2019 0x141385b80
		template <class StubReturnType, int Unused, class Dummy>
		class StubHandler
		{
		public:
			static bool CallStub(Variable_141385b80& arSelf,
				StubReturnType (*apStub)(IVirtualMachine_141385b80*, unsigned int, SelfType*),
				Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_141385b80& arRetValue);
		};
	};

	// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
	// Returns false when the object cannot be resolved.
	// src: PC_PDB_2019 0x141385b80
	template <>
	template <>
	bool NativeFunction0<ActiveEffect, Actor*>::StubHandler<Actor*, 0,
		NativeFunction0<ActiveEffect, Actor*>::DummyStruct>::CallStub(Variable_141385b80& arSelf,
		Actor* (*apStub)(IVirtualMachine_141385b80*, unsigned int, ActiveEffect*), Internal::VirtualMachine* apVM,
		unsigned int auiStackID, Variable_141385b80& arRetValue)
	{
		ActiveEffect* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_141385b80*>(apVM));
		bool bSuccess = false;
		if (pSelf) {
			bSuccess = true;
			Variable_141385b80 kResult(BSScript_Internal_CreateVarFromValue_2(apStub(reinterpret_cast<IVirtualMachine_141385b80*>(apVM), auiStackID, pSelf), apVM));
			arRetValue = std::move(kResult);
		}
		return bSuccess;
	}
}
}   // namespace f4m_141385b80

// @f4 0x141385cb0
// BSScript::NativeFunction0<ActiveEffect,void>::StubHandler<void,0,BSScript::NativeFunction0<ActiveEffect,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_141385cc0 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target);

extern ScriptValue DAT_145a69250;
extern uint32_t DAT_145a69260;

ScriptObject* BSScript_TypeTraits_ExtractFromVariable(const ScriptValue* receiver, ScriptVm* vm);
void QNoneValue_2_destroy_noneVar();
int atexit_f(void (*cleanup)());
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool NativeFunction0_StubHandler_CallStub(const ScriptValue* receiver, NativeCallback callback,
    ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_ExtractFromVariable(receiver, vm);
    if (target)
        callback(vm, stackId, target);
    else
        invoked = false;

    const uint32_t flags = DAT_145a69260;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        DAT_145a69250.type.encoding = 0;
        DAT_145a69250.type.tag = 0;
        DAT_145a69250.payload = 0;
        DAT_145a69260 = flags | 1;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }

    ScriptValue temporary;
    BSScript_Variable_Assign(&temporary, &DAT_145a69250);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace f4m_141385cc0

// @f4 0x141385d90
// BSScript::TypeTraits<Actor *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_141385da0 {
void BSScript_Internal_CreateVarFromValue_2(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_2(apThis);
	return apThis;
}
}   // namespace f4m_141385da0

// @f4 0x141385db0
// BSScript::TypeTraits<EffectSetting *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_141385dc0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_141385dc0

// @f4 0x141385dd0
// BSScript::TypeTraits<ActiveEffect *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_141385de0 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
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

extern HandlePolicy_1412c7e30* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1412c7e30* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa3u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa3u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141385de0

// @f4 0x141385e90
// BSScript::NativeFunction0<ActiveEffect,Actor *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141385ea0 {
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
}   // namespace f4m_141385ea0

// @f4 0x141385ea0
// BSScript::NativeFunction0<ActiveEffect,EffectSetting *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141385eb0 {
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
}   // namespace f4m_141385eb0

// @f4 0x141385eb0
// BSScript::NativeFunction0<ActiveEffect,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_141385ec0 {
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
}   // namespace f4m_141385ec0

// @f4 0x141385ec0
// BSScript::SelfTraits<ActiveEffect>::IsValid   bsscripttypetraits.h:94
namespace f4m_141385ed0 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_141385ed0

// @f4 0x141385ed0
// BSScript::NativeFunction0<ActiveEffect,Actor *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141385ee0 {
class ActiveEffect;
class Actor;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, Actor*>::Callback callback,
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

template bool NativeFunction0<ActiveEffect, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141385ee0

// @f4 0x141385f30
// BSScript::NativeFunction0<ActiveEffect,EffectSetting *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141385f40 {
class ActiveEffect;
class EffectSetting;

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
bool NativeFunction0_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, EffectSetting*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_3(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<ActiveEffect, EffectSetting*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141385f40

// @f4 0x141385f90
// BSScript::NativeFunction0<ActiveEffect,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141385fa0 {
class ActiveEffect;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, void>::Callback callback,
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

template bool NativeFunction0<ActiveEffect, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141385fa0

// @f4 0x141385ff0
// BSScript::TypeTraits<Actor *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_141386000 {
extern "C" void* BSScript_TypeInfo_ctor(void* dst, void* src, int flag);

// One tagged script value, stored as a 64-bit word.  src: reasoned name
struct Variable {
    uint32_t type;   // +0x00
    uint32_t pad;    // +0x04
};

// A reference-counted object; releases itself through slot 0.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);
    volatile long refCount;   // +0x08
};

// The interface used to read a value out of a source object.  src: reasoned name
struct SourceVtbl {
    void* unused[9];
    bool (*getValue)(void* self, uint32_t type, RefCounted** value);
};

// Drops one reference and releases the object when it was the last one.  src: reasoned name
static inline void ReleaseRef(RefCounted* p)
{
    if (p != NULL && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}

// Converts a source value into a tagged script value.  src: reasoned name
Variable* BSScript_TypeTraits_QTypeInfo(Variable* out, void* source)
{
    RefCounted* tmp = NULL;
    Variable* value;

    if ((*(SourceVtbl**)source)->getValue(source, 0x41, &tmp)) {
        Variable storage;
        value = (Variable*)BSScript_TypeInfo_ctor(&storage, &tmp, 0);
    } else {
        uint64_t none = 0;
        Variable* empty = (Variable*)&none;
        empty->type = 1;
        value = empty;
    }

    *out = *value;
    ReleaseRef(tmp);
    return out;
}
}   // namespace f4m_141386000

// @f4 0x1413860f0
// BSScript::TypeTraits<ActiveEffect *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_141386100 {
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

inline bool IsObject(const ScriptVariable* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_TypeMatches(const ScriptVariable* value)
{
    const bool isObject = IsObject(value);
    if (isObject)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(value);
        if (object && BSScript_Object_pHandlePolicy->IsType(0xa3, BSScript_Object_GetHandle(object)))
            return true;
        return false;
    }
    return isObject;
}
}   // namespace f4m_141386100

// @f4 0x142ad5ad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad5ae0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ad5ae0

// @f4 0x142ad5b00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad5b10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad5b10

// @f4 0x142ad5b10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad5b20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad5b20

// @f4 0x142ad5b20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad5b30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad5b30

// @f4 0x142ad5b30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ad5b40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ad5b40

// @f4 0x142ad5b40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad5b50 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad5b50

// @f4 0x142ad5b60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad5b70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad5b70

// @f4 0x142ad5b80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad5b90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad5b90

// @f4 0x142ad5b90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad5ba0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad5ba0

// @f4 0x142ad5bb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad5bc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad5bc0

// @f4 0x142ad5bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad5be0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad5be0

// @f4 0x142ad5bf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad5c00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad5c00

// @f4 0x142ad5c10
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad5c20 {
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
}   // namespace f4m_142ad5c20

// @f4 0x142ad5c40
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad5c50 {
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
}   // namespace f4m_142ad5c50

// @f4 0x142ad5c70
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad5c80 {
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
}   // namespace f4m_142ad5c80

// @f4 0x142ad5ca0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad5cb0 {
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
}   // namespace f4m_142ad5cb0

// @f4 0x142ad5cd0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad5ce0 {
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
}   // namespace f4m_142ad5ce0

// @f4 0x142ad5d00
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad5d10 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad5d10

// @f4 0x142ad5d30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad5d40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145addbc4;
extern float DAT_145addbc8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145addbc4 = fBS2HkScaleSC_f;
	DAT_145addbc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad5d40

// @f4 0x142ad5d60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad5d70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145addbb4;
extern float DAT_145addbb8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145addbb4 = fHk2BSScaleSC;
	DAT_145addbb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad5d70

// @f4 0x142bf82a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf82b0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf82b0

// @f4 0x142bf8300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf8310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf8310

// @f4 0x142bf8310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf8320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf8320

// @f4 0x142bf8320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf8330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf8330

// @f4 0x142bf8330
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8340

// @f4 0x142bf8340
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf8350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf8350

// @f4 0x142bf8350
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf8360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf8360

// @f4 0x142bf8360
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf8370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf8370

// @f4 0x142bf8370
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf8380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf8380

// @f4 0x142bf8380
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf8390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf8390
