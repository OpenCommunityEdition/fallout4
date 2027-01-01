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
