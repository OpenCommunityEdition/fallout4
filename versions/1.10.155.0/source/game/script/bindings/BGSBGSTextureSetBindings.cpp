#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b8f10
// GameScript::BindBGSTextureSetTypeToScript   bgsbgstexturesetbindings.cpp:18
namespace f4m_1413b8f20 {
// src: STRING "TextureSet" (the script object type name it passes); reasoned name. It forwards the type id 0x9 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSTextureSetTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x9, "TextureSet");
}
}   // namespace f4m_1413b8f20

// @f4 0x142ad8520
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad8530 {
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
}   // namespace f4m_142ad8530

// @f4 0x142ad8550
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad8560 {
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
}   // namespace f4m_142ad8560

// @f4 0x142ad8580
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad8590 {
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
}   // namespace f4m_142ad8590

// @f4 0x142ad85b0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad85c0 {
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
}   // namespace f4m_142ad85c0

// @f4 0x142ad85e0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad85f0 {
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
}   // namespace f4m_142ad85f0

// @f4 0x142bf92d0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf92e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf92e0

// @f4 0x142bf92e0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf92f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf92f0

// @f4 0x142bf92f0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9300

// @f4 0x142bf9300
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9310

// @f4 0x142bf9310
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9320
