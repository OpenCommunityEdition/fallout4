#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1413a5690
// GameScript::`anonymous namespace'::mem_Alias_StartObjectProfiling   bgsbgsbasealiasbindings.cpp:26
namespace f4m_1413a56a0 {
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

struct ProfileSource_1413a56a0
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

	void GameScript_mem_Alias_StartObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_RegisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource_1413a56a0::GameScript_mem_Alias_StartObjectProfiling(unsigned int a_stack, void* a_name)
{
	void* entry = GameVM_GetProfiler(DAT_1458d3308);
	if (entry) {
		GameScript_Profiler_RegisterObjectForProfile(entry, GetTarget()->Query(0xA0, a_name));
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
}   // namespace f4m_1413a56a0

// @f4 0x1413a5760
// GameScript::`anonymous namespace'::mem_Alias_StopObjectProfiling   bgsbgsbasealiasbindings.cpp:44
namespace f4m_1413a5770 {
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

struct ProfileSource_1413a5770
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

	void GameScript_mem_Alias_StopObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_UnregisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource_1413a5770::GameScript_mem_Alias_StopObjectProfiling(unsigned int a_stack, void* a_name)
{
	void* entry = GameVM_GetProfiler(DAT_1458d3308);
	if (entry) {
		GameScript_Profiler_UnregisterObjectForProfile(entry, GetTarget()->Query(0xA0, a_name));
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
}   // namespace f4m_1413a5770
