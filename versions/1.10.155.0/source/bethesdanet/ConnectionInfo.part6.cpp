#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644510
// ??4?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142644520 {
struct ByteString;

size_t impl_StringUtil_CodePointLength(const char* text);
void impl_FixedWString_Set(ByteString* string, const char* data, size_t size);

// Assigns a C string, keeping its terminator, and returns the string.
ByteString* impl_FixedWString_op_assign(ByteString* string, const char* text)
{
    impl_FixedWString_Set(string, text, impl_StringUtil_CodePointLength(text) + 1);
    return string;
}
}   // namespace f4m_142644520
