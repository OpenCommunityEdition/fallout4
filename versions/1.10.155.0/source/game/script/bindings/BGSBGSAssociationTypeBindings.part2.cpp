#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>

// @f4 0x1413a5610
// GameScript::BindBGSAssociationTypeTypeToScript   bgsbgsassociationtypebindings.cpp:18
namespace f4m_1413a5620 {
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

// Reports entry 127 as "AssociationType".  src: STRING "AssociationType"
void GameScript_BindBGSAssociationTypeTypeToScript(Holder* holder)
{
    holder->sink->Report(127, "AssociationType");
}
}   // namespace f4m_1413a5620

// @f4 0x142ad64a0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad64b0 {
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
}   // namespace f4m_142ad64b0

// @f4 0x142ad64d0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad64e0 {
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
}   // namespace f4m_142ad64e0

// @f4 0x142ad6500
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad6510 {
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
}   // namespace f4m_142ad6510

// @f4 0x142ad6530
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad6540 {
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
}   // namespace f4m_142ad6540

// @f4 0x142ad6560
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad6570 {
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
}   // namespace f4m_142ad6570

// @f4 0x142bf86a0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf86b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf86b0

// @f4 0x142bf86b0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf86c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf86c0

// @f4 0x142bf86c0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf86d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf86d0

// @f4 0x142bf86d0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf86e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf86e0

// @f4 0x142bf86e0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf86f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf86f0
