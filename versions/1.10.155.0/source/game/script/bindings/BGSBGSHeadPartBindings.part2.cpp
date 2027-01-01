#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c7830
// GameScript::BindBGSHeadPartTypeToScript   bgsbgsheadpartbindings.cpp:23
namespace f4m_1412c7840 {
// src: STRING "HeadPart" (the script object type name it passes); reasoned name. It forwards the type id 0xF and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSHeadPartTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xF, "HeadPart");
}
}   // namespace f4m_1412c7840

// @f4 0x142ad1f60
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad1f70 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad1f70

// @f4 0x142ad1f90
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad1fa0 {
// BSScript_Constants_init_sEmptyStateNameC: static initialiser for the "" node name string; schedules its
// release at exit.

extern BSFixedString sEmptyStateNameC_f;

BSFixedString* BSFixedString_ctor(BSFixedString* a_string, const char* a_text);
void BSScript_Constants_destroy_sEmptyStateNameC();
int atexit_f(void (*a_function)());

int BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(&sEmptyStateNameC_f, "");
    return atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad1fa0

// @f4 0x142ad1fc0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad1fd0 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad1fd0

// @f4 0x142ad1ff0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2000 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad2000

// @f4 0x142ad2020
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2030 {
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
}   // namespace f4m_142ad2030

// @f4 0x142bf6ca0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6cb0

// @f4 0x142bf6cb0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6cc0

// @f4 0x142bf6cc0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6cd0

// @f4 0x142bf6cd0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6ce0

// @f4 0x142bf6ce0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6cf0
