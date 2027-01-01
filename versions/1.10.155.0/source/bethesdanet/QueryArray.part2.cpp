#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x1426b53f0
// ??$HexEncode@V?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SAXDAEAV?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_1426b5400 {
extern const char* impl_StringUtil_HEX_DIGITS; // "0123456789ABCDEF"

void detail_FixedString_Append(void* stream, const char* text, uint32_t length);

// Writes the byte as two hex digits.
void impl_StringUtil_HexEncode(char value, void* stream)
{
    detail_FixedString_Append(stream, impl_StringUtil_HEX_DIGITS + ((uint8_t)value >> 4), 1);
    detail_FixedString_Append(stream, impl_StringUtil_HEX_DIGITS + (value & 0xF), 1);
}
}   // namespace f4m_1426b5400

// @f4 0x1426b5450
// ??$PercentEncode@V?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SAXPEBDAEAV?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_1426b5460 {
// src: reasoned name
// Percent-encodes a zero terminated string into a string builder, leaving
// URL-unreserved characters intact and writing others as %HH.

bool IsUrlUnreservedCharacter(char c);
void detail_FixedString_Append(void* dst, const char* src, uint32_t len);

extern const char* impl_StringUtil_HEX_DIGITS;

void impl_StringUtil_PercentEncode(const char* src, void* dst)
{
    if (!src)
        return;

    for (const char* p = src; *p; ++p)
    {
        if (IsUrlUnreservedCharacter((unsigned char)*p))
        {
            detail_FixedString_Append(dst, p, 1);
        }
        else
        {
            detail_FixedString_Append(dst, "%", 1);
            char c = *p;
            detail_FixedString_Append(dst, impl_StringUtil_HEX_DIGITS + ((unsigned char)c >> 4), 1);
            detail_FixedString_Append(dst, impl_StringUtil_HEX_DIGITS + (c & 0xF), 1);
        }
    }
}
}   // namespace f4m_1426b5460

// @f4 0x1426b54f0
// ?Close@QueryArray@bnet@@QEAAXXZ
namespace f4m_1426b5500 {
extern char DAT_142d38004[];
struct Writer_1426b5500 {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void detail_FixedString_Append(Writer_1426b5500* writer, const char* text, uint32_t count);

// Closes one nesting level, writing the newline at 0x142d38004 when pretty-printing.
void bnet_QueryArray_Close(Writer_1426b5500* writer)
{
    if (writer->depth) {
        if (writer->pretty) {
            detail_FixedString_Append(writer, DAT_142d38004, 1);
        }
        --writer->depth;
    }
}
}   // namespace f4m_1426b5500

// @f4 0x1426b5530
// ?Open@QueryArray@bnet@@QEAAXXZ
namespace f4m_1426b5540 {
extern char DAT_142db955c[];
extern char DAT_14306e7fc[];
struct Writer_1426b5500 {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void detail_FixedString_Append(Writer_1426b5500* writer, const char* text, uint32_t count);

// Opens one nesting level, writing the separator (1 or 2 characters) first when pretty-printing.
void bnet_QueryArray_Open(Writer_1426b5500* writer)
{
    if (writer->pretty) {
        if (writer->pad220) {
            detail_FixedString_Append(writer, DAT_142db955c, 1);
        } else {
            detail_FixedString_Append(writer, DAT_14306e7fc, 2);
        }
    }
    ++writer->depth;
    writer->pad220 = 1;
}
}   // namespace f4m_1426b5540

// @f4 0x1426b5580
// ?Push@QueryArray@bnet@@QEAAXAEBV12@@Z
namespace f4m_1426b5590 {
struct Writer;

// The separator written between entries.  src: reasoned name
extern const char DAT_142c5aa80[];

void detail_FixedString_Append(Writer* writer, const char* text, uint64_t length);

// src: reasoned name
struct Writer {
    char unknown000[0x218];
    void* stream;
    bool first;
};

// A small string: heap pointer, end, inline storage.  src: reasoned name
struct Text {
    const char* data;
    char unknown008[8];
    const char* end;
    uint64_t length;
    char buffer[0x10];
};

// Writes a separator (unless first) and then the text.  src: reasoned name
void bnet_QueryArray_Push(Writer* writer, Text* text)
{
    if (!writer->stream)
        return;
    if (!writer->first)
        detail_FixedString_Append(writer, DAT_142c5aa80, 1);
    writer->first = false;
    uint64_t length = text->length;
    detail_FixedString_Append(writer, text->end != text->data ? text->data : text->buffer, length);
}
}   // namespace f4m_1426b5590

// @f4 0x1426b55e0
// ?Push@QueryArray@bnet@@QEAAXPEBD@Z
namespace f4m_1426b55f0 {
// JSON-style writer: writes a value as a quoted item, preceded by a comma unless it is the first item.

struct JsonWriter;

struct WritableValue
{
	void impl_StringUtil_PercentEncode(JsonWriter* a_writer);  // writes the value's text
};

struct JsonWriter
{
	void detail_FixedString_Append(const char* a_text, uint32_t a_length);  // raw write
	void bnet_QueryArray_Push_2(WritableValue* a_value);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	void* output;       // 218
	bool firstItem;     // 220
};

void JsonWriter::bnet_QueryArray_Push_2(WritableValue* a_value)
{
	if (!output || !a_value)
		return;
	if (!firstItem)
		detail_FixedString_Append(",", 1);
	firstItem = false;
	detail_FixedString_Append("\"", 1);
	a_value->impl_StringUtil_PercentEncode(this);
	detail_FixedString_Append("\"", 1);
}
}   // namespace f4m_1426b55f0

// @f4 0x1426b5670
// ?Push@QueryArray@bnet@@QEAAXPEBDUNoQuotesT@2@@Z
namespace f4m_1426b5680 {
extern char DAT_142c5aa80[];
struct Writer_1426b5500 {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void detail_FixedString_Append(Writer_1426b5500* writer, const char* text, uint32_t count);
void impl_StringUtil_PercentEncode(void* value, Writer_1426b5500* writer);

// Writes the value (impl_StringUtil_PercentEncode) inside an open level, with the separator at 0x142c5aa80 before all but the first.
void bnet_QueryArray_Push_3(Writer_1426b5500* writer, void* value)
{
    if (writer->depth && value) {
        if (!writer->pad220) {
            detail_FixedString_Append(writer, DAT_142c5aa80, 1);
        }
        writer->pad220 = 0;
        impl_StringUtil_PercentEncode(value, writer);
    }
}
}   // namespace f4m_1426b5680

// @f4 0x1426b56d0
// ?Push@QueryArray@bnet@@QEAAXPEBD_N@Z
namespace f4m_1426b56e0 {
struct Object;

struct Object
{
	char pad00[0x218];
	unsigned __int64 u218;
	unsigned char u220;
};

extern char DAT_142c5aa80[];
extern char DAT_142db94f8[];
void detail_FixedString_Append(Object*, void*, unsigned int);
void impl_StringUtil_PercentEncode(unsigned __int64, Object*);

void bnet_QueryArray_Push_4(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	if (apThis->u218)
	{
	if (auiArg1)
	{
	if (!apThis->u220)
	{
	detail_FixedString_Append(apThis, DAT_142c5aa80, 1);
	}
	apThis->u220 = 0;
	if ((unsigned char)((unsigned char)auiArg2))
	{
	detail_FixedString_Append(apThis, DAT_142db94f8, 1);
	impl_StringUtil_PercentEncode(auiArg1, apThis);
	detail_FixedString_Append(apThis, DAT_142db94f8, 1);
	return;
	}
	impl_StringUtil_PercentEncode(auiArg1, apThis);
	}
	}
}
}   // namespace f4m_1426b56e0

// @f4 0x1426b5780
// ?append@?$FixedString@D$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426b5790 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426b5790
