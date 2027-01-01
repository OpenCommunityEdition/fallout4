#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>


// 1.10.163: 0x142608120
namespace f4m_142608120 {
struct StringRef
{
    const char* data;
    size_t length;
};

struct FixedString
{
    uint64_t unk00;
    size_t length;
    char buffer[0x200];

    void Append(char c)
    {
        size_t available = 0x1ff - length;
        size_t copied = std::min(available, static_cast<size_t>(1));
        memcpy(buffer + length, &c, copied);
        length += copied;
        buffer[length] = 0;
    }
};

size_t FUN_142609350(const char* text, size_t length, FixedString& out);
char FUN_14260e980(char c);

void FUN_142608120(const StringRef& text, FixedString& out)
{
    const char* end = text.data + text.length;
    bool escaped = false;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                const char* start = p - 1;
                size_t consumed = FUN_142609350(start, 6, out);
                // continue after the decoded escape sequence
                p += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = FUN_14260e980(*p);
        }
        else
        {
            if (*p == '\\')
            {
                escaped = true;
                continue;
            }
            c = *p;
        }
        out.Append(c);
    }
}
}   // namespace f4m_142608120
