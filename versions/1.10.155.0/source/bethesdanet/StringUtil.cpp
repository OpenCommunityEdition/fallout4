#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b9e0
// ?ToLower@StringUtil@_impl@bnet@@SAXPEAD_K@Z
namespace f4m_14259b9f0 {
extern "C" __declspec(dllimport) int __cdecl tolower(int c);

extern "C" void impl_StringUtil_ToLower(char* str, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        char c = *str;
        if (c == '\0') {
            break;
        }
        *str = static_cast<char>(tolower(static_cast<int>(c)));
        ++str;
    } while (--count);
}
}   // namespace f4m_14259b9f0

// @f4 0x14259ba90
// ?ToUpper@StringUtil@_impl@bnet@@SAXPEAD_K@Z
namespace f4m_14259baa0 {
extern "C" void* imp_toupper;

extern "C" void impl_StringUtil_ToUpper(char* str, uint64_t count)
{
    if (count == 0) {
        return;
    }
    do {
        char c = *str;
        if (c == '\0') {
            break;
        }
        *str = static_cast<char>(reinterpret_cast<int(__cdecl*)(int)>(imp_toupper)(static_cast<int>(c)));
        ++str;
    } while (--count);
}
}   // namespace f4m_14259baa0

// @f4 0x14259bad0
// ?WCharToChar@StringUtil@_impl@bnet@@SA_KPEAD_KPEB_W1@Z
namespace f4m_14259bae0 {
size_t impl_StringUtil_WCharToChar(char* buffer, size_t bufferSize, const wchar_t* source, size_t count)
{
    size_t bytesConverted = 0;
    if (wcsrtombs_s(&bytesConverted, buffer, bufferSize, &source, count, NULL) != 0)
        return -1;
    return bytesConverted - 1;
}
}   // namespace f4m_14259bae0

// @f4 0x14259bb20
// ?vsnprintf@StringUtil@_impl@bnet@@SAHPEAD_KPEBD0@Z
namespace f4m_14259bb30 {
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* a_buffer, size_t a_count, const char* a_format, va_list a_args);

// Formats into a fixed buffer and always terminates it (_vsnprintf leaves it unterminated when the text fills it).
void impl_StringUtil_vsnprintf(char* a_buffer, size_t a_size, const char* a_format, va_list a_args)
{
	_vsnprintf(a_buffer, a_size, a_format, a_args);
	if (a_size && a_buffer)
		a_buffer[a_size - 1] = 0;
}
}   // namespace f4m_14259bb30

// @f4 0x14259bb50
// ?vsnwprintf@StringUtil@_impl@bnet@@SAHPEA_W_KPEB_WPEAD@Z
namespace f4m_14259bb60 {
int impl_StringUtil_vsnwprintf(wchar_t* buffer, size_t bufferCount, const wchar_t* format, va_list args)
{
    int result = _vswprintf_c_l(buffer, bufferCount, format, NULL, args);
    if (bufferCount != 0 && buffer != 0)
        buffer[bufferCount - 1] = 0;
    return result;
}
}   // namespace f4m_14259bb60
