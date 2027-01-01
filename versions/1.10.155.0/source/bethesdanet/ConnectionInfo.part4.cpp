#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644570
// ??4?$NetString@$0IA@$00$00@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142644580 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& bnet_NetString_op_assign(const WideText& text);
};

void detail_FixedString_Append(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_NetString_op_assign(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    detail_FixedString_Append(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_142644580
