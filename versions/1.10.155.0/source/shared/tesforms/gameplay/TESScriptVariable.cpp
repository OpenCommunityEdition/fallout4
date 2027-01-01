#include "f4_common.h"
#include <stdint.h>

// @f4 0x140558140
// ScriptVariable::ScriptVariable   tesscriptvariable.cpp:27
namespace f4m_140558150 {
struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned int u18;
};


Object* ScriptVariable_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140558150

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

// @f4 0x140558210
// ScriptVariable::Load   tesscriptvariable.cpp:75
namespace f4m_140558220 {
uint32_t TESFile_GetTESChunk(void*);
void TESFile_GetChunkData(void*, void*, uint32_t);

void ScriptVariable_Load(void* object, void* object2)
{
    if (object2 != 0) {
        if (TESFile_GetTESChunk(object2) == 0x44534c53) {
            TESFile_GetChunkData(object2, object, 12);
        }
    }
}
}   // namespace f4m_140558220

// @f4 0x140558270
// BSStringT<char,-1,DynamicMemoryManagementPol>::operator==   bsstring.h:563
namespace f4m_140558280 {
// Compares two nullable text pointers without regard to case. A null right-hand text
// matches only a null left-hand text; an empty right-hand text matches any left-hand text.
// src: reasoned name (no RTTI, symbol or string in the executable names this helper)

inline int CompareNullableText(const char* const* lhs, const char* rhs)
{
    const char* safe = *lhs ? *lhs : "";
    if (rhs)
        return _stricmp(safe, rhs);
    return *lhs != 0;
}

bool CompareNullableTextEqual(const char* const* lhs, const char* const* rhs)
{
    return CompareNullableText(lhs, *rhs ? *rhs : "") == 0;
}
}   // namespace f4m_140558280

// @f4 0x1405582d0
// BSStringT<char,-1,DynamicMemoryManagementPol>::operator!=   bsstring.h:569
namespace f4m_1405582e0 {
struct FixedString1405582e0 {
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

// Whether two fixed strings differ, ignoring case.
bool BSStringT_op_differs(const FixedString1405582e0* left, const FixedString1405582e0* right)
{
    const char* rightText = right->c_str();
    const char* leftText = left->c_str();
    int result;
    if (rightText)
        result = _stricmp(leftText, rightText);
    else
        result = left->data != 0;
    return result != 0;
}
}   // namespace f4m_1405582e0
