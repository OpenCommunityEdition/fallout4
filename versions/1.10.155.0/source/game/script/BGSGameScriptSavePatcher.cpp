#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141353a60
// GameScript::SavePatcher::~SavePatcher   bgsgamescriptsavepatcher.cpp:17
namespace f4m_141353a70 {
struct DispatchObject141353a70 { const void* dispatch; };
extern const char DAT_142d90fd8[];
void BSScript_ISavePatcherInterface_dtor(DispatchObject141353a70* self);

void GameScript_SavePatcher_dtor(DispatchObject141353a70* self)
{
    self->dispatch = DAT_142d90fd8;
    BSScript_ISavePatcherInterface_dtor(self);
}
}   // namespace f4m_141353a70

// @f4 0x141353a80
// GameScript::SavePatcher::PatchStackFrame   bgsgamescriptsavepatcher.cpp:23
namespace f4m_141353a90 {
// Does nothing (an empty override or callback).
void GameScript_SavePatcher_PatchStackFrame()
{
}
}   // namespace f4m_141353a90

// @f4 0x141353a90
// GameScript::SavePatcher::`scalar deleting destructor'
namespace f4m_141353aa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSScript_ISavePatcherInterface_dtor(void* object);

namespace GameScript
{
// src: RTTI (GameScript::SavePatcher, vtable slot 0 is its scalar deleting destructor)
	class SavePatcher
	{
	public:
		virtual ~SavePatcher() { BSScript_ISavePatcherInterface_dtor(this); }

		void* GameScript_SavePatcher_scalar_deleting_destructor(unsigned int flags);
	};

	void* SavePatcher::GameScript_SavePatcher_scalar_deleting_destructor(unsigned int flags)
	{
		this->SavePatcher::~SavePatcher();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_141353aa0

// @f4 0x142ad43c0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad43d0 {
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
}   // namespace f4m_142ad43d0

// @f4 0x142ad43f0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad4400 {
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
}   // namespace f4m_142ad4400

// @f4 0x142ad4420
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad4430 {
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
}   // namespace f4m_142ad4430

// @f4 0x142ad4450
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad4460 {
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
}   // namespace f4m_142ad4460

// @f4 0x142ad4480
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad4490 {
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
}   // namespace f4m_142ad4490

// @f4 0x142bf7990
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf79a0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf79a0

// @f4 0x142bf79a0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf79b0 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf79b0

// @f4 0x142bf79b0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf79c0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf79c0

// @f4 0x142bf79c0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf79d0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf79d0

// @f4 0x142bf79d0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf79e0 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf79e0
