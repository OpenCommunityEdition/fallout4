#include "f4_common.h"
#include <stdint.h>

// @f4 0x140558160
// ScriptVariable::ScriptVariable   tesscriptvariable.cpp:31
namespace f4m_140558170 {
struct DestString {
    char* data;
    unsigned int length;
};

struct Dest {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    DestString text;
};

struct Src {
    int a;
    int b;
    char c;
    char unk09;
    short unk0a;
    int unk0c;
    const char* text;
};

void BSStringT_Set(DestString* str, const char* text, unsigned int length);

extern const char DAT_142c4bb83;

// Initializes a destination record from a source record and its text.
Dest* ScriptVariable_ctor_2(Dest* dest, const Src* src) {
    dest->a = 0;
    dest->b = 0;
    dest->c = 0;
    DestString& text = dest->text;
    text.data = 0;
    text.length = 0;
    dest->a = src->a;
    dest->b = src->b;
    dest->c = src->c;
    const char* name = src->text ? src->text : &DAT_142c4bb83;
    BSStringT_Set(&dest->text, name, 0);
    return dest;
}
}   // namespace f4m_140558170
