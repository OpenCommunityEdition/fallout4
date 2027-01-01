#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14276d700
// BSScript::Internal::AutoPropGetFunction::GetParam   bsscriptpropertytypeinfo.cpp:71
namespace f4m_14276d710 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_f(void (__cdecl* function)(void));

// An 8-byte script value: a 4-byte type tag and the payload behind it.
// src: reasoned name (BSScript value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };

    // An unset value.
    BSScriptVariable() : typeAndFlags(0) { type = 0; }
};

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor(BSFixedString* self, const char* name);

// Assigns a fixed string, keeping the interned entry alive.  src: reasoned name
extern "C" BSFixedString* BSFixedString_op_assign(BSFixedString* self, const BSFixedString* other);

// The one-time empty name, its construction flag and the destructor the exit handler runs.
extern "C" BSFixedString DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;
extern "C" char QEmptyString_2_destroy_empty;

namespace BSScript {
namespace Internal {

// The automatic property getter of a script object.  src: RTTI
class AutoPropGetFunction {
public:
    // Virtual function slot 6.  src: RTTI
    void GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const;
};

// A property getter declares no parameters, so the caller's slots are filled
// with the shared empty name and an unset value and nothing is reported.
// src: reasoned name (the setter twin's slot reports its single argument)
void AutoPropGetFunction::GetParam(uint32_t index, BSFixedString* name, BSScriptVariable* value) const
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(reinterpret_cast<void (__cdecl*)(void)>(&QEmptyString_2_destroy_empty));
    }
    BSFixedString_op_assign(name, &DAT_1458d4170);
    *value = BSScriptVariable();
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_14276d710

// @f4 0x14276db20
// BSScript::Internal::AutoPropSetFunction::GetParam   bsscriptpropertytypeinfo.cpp:255
namespace f4m_14276db30 {
extern "C" {
void BSFixedString_op_assign(void* dest, const void* src);
void BSFixedString_ctor(void* dest, const void* src);
void atexit_f(void* arg);
extern char sDefaultAutoSetParamNameC_f[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern unsigned int DAT_1458d4178;
extern char QEmptyString_2_destroy_empty[];
}

namespace BSScript { namespace Internal {

struct AutoPropSetFunction {
    char unk00[0x20];
    unsigned __int64 value;

    // Invoke the auto-property setter. src: RTTI vtable of AutoPropSetFunction, slot 6.
    void Invoke(int switchVal, void* dest, unsigned __int64* out);
};

} }

void BSScript::Internal::AutoPropSetFunction::Invoke(int switchVal, void* dest, unsigned __int64* out)
{
    if (!switchVal) {
        BSFixedString_op_assign(dest, sDefaultAutoSetParamNameC_f);
        *out = this->value;
        return;
    }
    unsigned int guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(dest, DAT_1458d4170);
    union { unsigned __int64 value; unsigned int tag; } result;
    result.value = 0;
    result.tag = 0;
    *out = result.value;
}
}   // namespace f4m_14276db30

// @f4 0x142b48ec0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sDefaultAutoSetParamNameC''   bsscriptpropertytypeinfo.cpp:25
namespace f4m_142b48ed0 {
class BSFixedString;

extern BSFixedString sDefaultAutoSetParamNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sDefaultAutoSetParamNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sDefaultAutoSetParamNameC()
{
    BSFixedString_ctor(&sDefaultAutoSetParamNameC_f, "value");
    atexit_f(BSScript_destroy_sDefaultAutoSetParamNameC);
}
}   // namespace f4m_142b48ed0

// @f4 0x142b48f20
// BSScript::`anonymous namespace'::`dynamic initializer for 'sNativeC''   bsscriptpropertytypeinfo.cpp:24
namespace f4m_142b48f30 {
class BSFixedString;

extern BSFixedString sNativeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sNativeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sNativeC()
{
    BSFixedString_ctor(&sNativeC_f, "native");
    atexit_f(BSScript_destroy_sNativeC);
}
}   // namespace f4m_142b48f30

// @f4 0x142c07ac0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sNativeC''
namespace f4m_142c07ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sNativeC() { BSFixedString_dtor(&sNativeC_f); }
}   // namespace f4m_142c07ad0
