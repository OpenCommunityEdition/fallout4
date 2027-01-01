#include "f4_common.h"
#include <vector>

// @f4 0x142674f20
// ??0ToValue@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142674f30 {
extern const char DAT_142db94f8[];
extern void (__cdecl* DAT_1465a34c0)(void* pBlock);   // allocator's deallocate entry

unsigned __int64 impl_StringUtil_CodePointLength(const char*);
void detail_FixedString_Append(void*, const char*, unsigned __int64);
void detail_FixedString_Append_2(void*, const char*, unsigned __int64);
void detail_ToValue_GetJsonChar(const char*, char**, unsigned __int64*);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <class Character, int Size, int Flag1, int Flag2, class Allocator>
struct FixedString
{
    struct DynamicBuffer
    {
        Character* _Myfirst;
        Character* _Mylast;
        Character* _Myend;

        DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
        {
        }
    } m_dynamicBuffer;

    unsigned __int64 m_length;
    Character m_buffer[Size];

    FixedString() : m_dynamicBuffer(), m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }

    ~FixedString()
    {
        if (m_dynamicBuffer._Myfirst)
            DAT_1465a34c0(m_dynamicBuffer._Myfirst);
    }
};

namespace _detail {

// src: PDB 1.10.155
struct ToValue : FixedString<char, 1800, 1, 0, StdAllocator>
{
    ToValue(char* text);
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

bnet::_impl::_detail::ToValue::ToValue(char* text)
{
    FixedString<char, 4000, 1, 1, StdAllocator> tmp;

    while (*text)
    {
        char* token = text;
        unsigned __int64 tokenLength = 1;
        detail_ToValue_GetJsonChar(text, &token, &tokenLength);
        detail_FixedString_Append_2(&tmp, token, tokenLength);
        ++text;
    }

    char* data = tmp.m_dynamicBuffer._Myfirst;
    char* end = tmp.m_dynamicBuffer._Myend;
    unsigned __int64 length = tmp.m_length;

    detail_FixedString_Append(this, DAT_142db94f8, impl_StringUtil_CodePointLength(DAT_142db94f8));
    detail_FixedString_Append(this, end - data ? data : tmp.m_buffer, length);
    detail_FixedString_Append(this, DAT_142db94f8, impl_StringUtil_CodePointLength(DAT_142db94f8));
}
}   // namespace f4m_142674f30
