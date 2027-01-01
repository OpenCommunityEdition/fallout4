#include "f4_common.h"
#include <bitset>
#include <type_traits>
#include <vector>
#include <atomic>
#include <utility>
#include <stdexcept>
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <algorithm>
#include <windows.h>
#include <Windows.h>
#include <intrin.h>

// @f4 0x142647f40
// ??0?$FixedString@$0DB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142647f50 {
// src: PC_PDB_2019 0x142647f50
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142647f50 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142647f50();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142647f50::FixedVectorImpl2_142647f50()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142647f50

// @f4 0x142647f80
// ??0?$FixedString@D$0DB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142647f90 {
// src: PC_PDB_2019 0x142647f90
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142647f90 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142647f90();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142647f90::FixedVectorImpl2_142647f90()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142647f90

// @f4 0x142647fc0
// ??0?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_142647fd0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

class detail_FixedString_ctor;
void detail_FixedString_Append_2(detail_FixedString_ctor* self, const wchar_t* text);

class detail_FixedString_ctor
{
public:
    detail_FixedString_ctor(const wchar_t* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

detail_FixedString_ctor::detail_FixedString_ctor(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append_2(this, text);
}

}   // namespace f4m_142647fd0

// @f4 0x142648010
// ??0?$FixedString@_W$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142648020 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (detail_FixedString_Append_3) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648020
{
public:
    FixedWString_142648020(const FixedWString_142648020& that);

private:
    void detail_FixedString_Append_3(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648020::FixedWString_142648020(const FixedWString_142648020& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_3(that.c_str(), that.length());
}
}   // namespace f4m_142648020

// @f4 0x1426480a0
// ??0?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_1426480b0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

class impl_FixedWString_ctor;
void detail_FixedString_Append_2(impl_FixedWString_ctor* self, const wchar_t* text);

class impl_FixedWString_ctor
{
public:
    impl_FixedWString_ctor(const wchar_t* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

// src: PDB 1.10.155 0x1426480b0
// Constructor: zero the fixed header, point the write cursor at the start,
// then append the initial text.
impl_FixedWString_ctor::impl_FixedWString_ctor(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append_2(this, text);
}

}   // namespace f4m_1426480b0

// @f4 0x1426480f0
// ??0?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142648100 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (detail_FixedString_Append_3) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648100
{
public:
    FixedWString_142648100(const FixedWString_142648100& that);

private:
    void detail_FixedString_Append_3(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648100::FixedWString_142648100(const FixedWString_142648100& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_3(that.c_str(), that.length());
}
}   // namespace f4m_142648100

// @f4 0x142648180
// ??0?$NetString@$0DB@$00$00@bnet@@QEAA@AEBV01@@Z
namespace f4m_142648190 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (detail_FixedString_Append_3) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142648190
{
public:
    FixedWString_142648190(const FixedWString_142648190& that);

private:
    void detail_FixedString_Append_3(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142648190::FixedWString_142648190(const FixedWString_142648190& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_3(that.c_str(), that.length());
}
}   // namespace f4m_142648190

// @f4 0x142648210
// ??0Fingerprint@bnet@@QEAA@AEBV01@@Z
namespace f4m_142648220 {

struct Key
{
    Key();
    ~Key();

    uint64_t value;
};

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};

struct Text
{
    __forceinline Text(const Text& other) : length(0)
    {
        fixed[0] = 0;
        buffer.last = buffer.first;
        const uint64_t count = other.length;
        const uint16_t* first = other.buffer.first;
        const int64_t size = (reinterpret_cast<int64_t>(other.buffer.end) - reinterpret_cast<int64_t>(first)) >> 1;
        detail_FixedString_Append_3(size != 0 ? first : other.fixed, count);
    }
    void detail_FixedString_Append_3(const uint16_t* text, uint64_t length);

    TextBuffer buffer;
    uint64_t length;
    uint16_t fixed[1];
};

struct Entry
{
    __forceinline Entry(const Entry& source) : unk08(0), unk10(0), unk18(0), text(source.text) {}

    Key key;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    Text text;          // +0x20
};

__int64 bnet_Fingerprint_ctor(Entry* dest, const Entry& source, __int64 a2)
{
    dest->Entry::Entry(source);
    return reinterpret_cast<__int64>(dest);
}

}   // namespace f4m_142648220

// @f4 0x142648360
// ??1?$FixedString@$0DB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142648370 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void impl_FixedString_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142648370

// @f4 0x142648390
// ??1?$FixedString@D$0DB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426483a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426483a0

// @f4 0x1426483c0
// ??4?$FixedString@_W$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426483d0 {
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

    TextWriter& detail_FixedString_op_assign(const WideText& text);
};

void detail_FixedString_Append_3(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::detail_FixedString_op_assign(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    detail_FixedString_Append_3(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_1426483d0

// @f4 0x142648410
// ??4?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_142648420 {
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

    TextWriter& impl_FixedWString_op_assign(const WideText& text);
};

void detail_FixedString_Append_3(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::impl_FixedWString_op_assign(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    detail_FixedString_Append_3(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_142648420

// @f4 0x142648460
// ??4?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142648470 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedWString_op_assign_2(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_142648470

// @f4 0x1426484a0
// ??4?$NetString@$0DB@$00$00@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1426484b0 {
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

void detail_FixedString_Append_3(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_NetString_op_assign(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    detail_FixedString_Append_3(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_1426484b0

// @f4 0x1426484f0
// ??4?$NetString@$0DB@$00$00@bnet@@QEAAAEAV01@PEBD@Z
namespace f4m_142648500 {
// Returns the length of a zero-terminated string.  src: reasoned name
extern "C" size_t impl_StringUtil_CodePointLength(const char* text);
// Assigns a character range to the string object.  src: reasoned name
extern "C" void impl_FixedWString_Set(void* self, const char* text, size_t size);

// Assigns a zero-terminated string to the object and returns the object.
// src: reasoned name
void* bnet_NetString_op_assign_2(void* self, const char* text)
{
    size_t length = impl_StringUtil_CodePointLength(text);
    impl_FixedWString_Set(self, text, length + 1);
    return self;
}
}   // namespace f4m_142648500

// @f4 0x142648530
// ??4Fingerprint@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142648540 {
// A UTF-16 string with a small inline buffer: it uses its heap range when one is set, the inline buffer otherwise.
struct InlineWString {
    // copies the other string: starts empty on the inline buffer, then appends its characters

    unsigned __int64 Capacity() const { unsigned __int64 uiCap = pEnd - pBegin; return uiCap; }
    bool IsHeap() const { return Capacity() > 0; }
    const unsigned short* Data() const
    {
        if (IsHeap()) {
            return pBegin;
        }
        return Buffer;
    }
    InlineWString(const InlineWString& arOther) : uiLength(0)
    {
        Buffer[0] = 0;
        pCurrent = pBegin;
        const unsigned __int64 uiCount = arOther.uiLength;
        detail_FixedString_Append_3(arOther.Data(), uiCount);
    }
    void detail_FixedString_Append_3(const unsigned short* apData, unsigned __int64 auiCount);

    unsigned short* pBegin;
    unsigned short* pCurrent;
    unsigned short* pEnd;
    unsigned __int64 uiLength;
    unsigned short Buffer[0x30];
};

struct FUN_142648540_Owner {
    FUN_142648540_Owner(const FUN_142648540_Owner& arOther);

    void* pFirst;
    void* pSecond;
    void* pThird;
    bool bFlag;
    InlineWString Text;
};

// bnet_Fingerprint_op_assign: the copy constructor of the owner.
FUN_142648540_Owner::FUN_142648540_Owner(const FUN_142648540_Owner& arOther)
    : pSecond(0), pThird(0), bFlag(false), Text(arOther.Text)
{
}
}   // namespace f4m_142648540

// @f4 0x142648590
// ??Y?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEB_W@Z
namespace f4m_1426485a0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426485a0

// @f4 0x1426485b0
// ?Append@?$FixedString@D$0DB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_1426485c0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 48;
    }

    void detail_FixedString_Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[49];
};

void FixedString::detail_FixedString_Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426485c0

// @f4 0x1426487a0
// ?Append@?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEB_W@Z
namespace f4m_1426487b0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength_2(const char* str);
void detail_FixedString_Append_4(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_2(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength_2(src);
    detail_FixedString_Append_4(self, src, len);
}
}   // namespace f4m_1426487b0

// @f4 0x142648b10
// ?Set@?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_142648b20 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedWString_Set(void* object, void* source, uint64_t count);

uint64_t impl_FixedWString_Set_2(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedWString_Set(object, source, count + 1);
}
}   // namespace f4m_142648b20

// @f4 0x142648cf0
// ?allocateBSTR@Fingerprint@bnet@@AEAAPEA_WPEB_W@Z
namespace f4m_142648d00 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize);

// Allocates a length-prefixed copy of a UTF-16 string: a byte count header, the characters and a terminator.
struct FUN_142648d00_Owner {
    wchar_t* bnet_Fingerprint_allocateBSTR(const wchar_t* apString);
};

wchar_t* FUN_142648d00_Owner::bnet_Fingerprint_allocateBSTR(const wchar_t* apString)
{
    const unsigned __int64 uiLength = wcslen(apString);
    unsigned short* pBlock = (unsigned short*)impl_Memory_s_allocator(uiLength * 2 + 6);
    const unsigned short uiBytes = (unsigned short)(uiLength * 2);
    pBlock[0] = uiBytes;
    pBlock[1] = uiBytes >> 8;
    for (unsigned __int64 i = 0; i < uiLength; ++i) {
        pBlock[2 + i] = apString[i];
    }
    pBlock[2 + uiLength] = 0;
    return (wchar_t*)(pBlock + 2);
}
}   // namespace f4m_142648d00

// @f4 0x142648fa0
// ?getWMIQueryResultDataStartAndSize@Fingerprint@bnet@@AEAA_NAEBUtagVARIANT@@AEAPEBEAEAI@Z
namespace f4m_142648fb0 {
extern "C" __declspec(dllimport) int __stdcall lstrlenW(const wchar_t* apString);

struct VariantValue
{
    uint16_t vt;
    uint16_t reserved[3];
    union
    {
        int32_t lVal;
        wchar_t* bstrVal;
    };
};

struct VariantReader
{
    bool bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const;
};

bool VariantReader::bnet_Fingerprint_getWMIQueryResultDataStartAndSize(const VariantValue& arValue, const void*& arpData, uint32_t& arSize) const
{
    switch (arValue.vt)
    {
    case 0:
    case 1:
        return false;
    case 3:
        arpData = &arValue.lVal;
        arSize = 4;
        return true;
    case 8:
        arpData = arValue.bstrVal;
        arSize = lstrlenW(arValue.bstrVal) * 2;
        return true;
    }
    return false;
}
}   // namespace f4m_142648fb0

// @f4 0x142649290
// ?initCOM@Fingerprint@bnet@@AEAA_NXZ
namespace f4m_1426492a0 {
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* reserved, uint32_t coinit);
extern "C" __declspec(dllimport) long __stdcall CoInitializeSecurity(void* secDesc, long cAuthSvc, void* asAuthSvc, void* reserved1, uint32_t authnLevel, uint32_t impLevel, void* authList, uint32_t capabilities, void* reserved3);

struct Cls_1426492a0 {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern "C" bool bnet_Fingerprint_initCOM(Cls_1426492a0* self)
{
    long hr = CoInitializeEx(nullptr, 0);
    if (hr == static_cast<long>(0x80010106)) {
        hr = CoInitializeEx(nullptr, 2);
    }
    if (static_cast<uint32_t>(hr) > 1) {
        return false;
    }
    self->unk18 = 1;
    long hr2 = CoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0, 3, nullptr, 0, nullptr);
    unsigned int test = static_cast<unsigned int>(hr2) + 0x80000000U;
    if ((test & 0x80000000U) == 0 && hr2 != static_cast<long>(0x80010119)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1426492a0

// @f4 0x142649330
// ?queryWMI@Fingerprint@bnet@@AEAA_NPEB_WPEAPEAUIEnumWbemClassObject@@@Z
namespace f4m_142649340 {
struct IEnumWbemClassObject;
struct IWbemContext;

// Local view of the Windows WMI interface: ExecQuery is vtable slot 20.
struct IWbemServices
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual long __stdcall ExecQuery(wchar_t* language, wchar_t* query, long flags, IWbemContext* context, IEnumWbemClassObject** result);
};

extern void* (*impl_Memory_s_allocator)(size_t bytes);
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet
{
    class Fingerprint
    {
    private:
        void* unk00;
        void* unk08;
        IWbemServices* services;

        wchar_t* bnet_Fingerprint_allocateBSTR(const wchar_t* source);

        static wchar_t* AllocString(const wchar_t* source)
        {
            size_t length = wcslen(source);
            unsigned short bytes = static_cast<unsigned short>(length) * 2;
            wchar_t* block = static_cast<wchar_t*>(impl_Memory_s_allocator(length * 2 + 6));
            block[0] = bytes;
            block[1] = bytes >> 8;
            for (size_t i = 0; i < length; ++i)
                block[i + 2] = source[i];
            block[length + 2] = 0;
            return block + 2;
        }

        static void FreeString(wchar_t* text)
        {
            DAT_1465a34c0(text - 2);
        }

        bool queryWMI(const wchar_t* query, IEnumWbemClassObject** results);
    };

    // src: symbol bnet::Fingerprint::queryWMI
    bool Fingerprint::queryWMI(const wchar_t* query, IEnumWbemClassObject** results)
    {
        wchar_t* language = AllocString(L"WQL");
        wchar_t* text = bnet_Fingerprint_allocateBSTR(query);
        long status = services->ExecQuery(language, text, 0x30, 0, results);
        FreeString(language);
        FreeString(text);
        if (status < 0)
            return false;
        return true;
    }
}
}   // namespace f4m_142649340

// @f4 0x142649410
// ?queryWMIValues@Fingerprint@bnet@@AEAA_NXZ
namespace f4m_142649420 {
extern uint8_t DAT_143058730;
extern uint8_t DAT_143058750;
extern uint8_t DAT_143058768;
extern uint8_t DAT_143058780;
extern uint8_t DAT_143058790;
extern uint8_t DAT_1430587b0;
extern uint8_t DAT_1430587d0;
extern uint8_t DAT_1430587e8;
extern uint8_t DAT_143058810;
extern uint8_t DAT_143058838;
extern uint8_t DAT_143058858;
extern uint8_t DAT_143058870;
extern uint8_t DAT_143058880;
extern uint8_t DAT_1430588a0;
extern uint8_t DAT_1430588b0;
extern uint8_t DAT_1430588c8;
extern uint8_t DAT_1430588e0;
extern uint8_t DAT_143058900;
extern uint8_t DAT_143058930;
extern uint8_t DAT_143058950;
extern uint8_t DAT_143058970;
extern uint8_t DAT_143058980;
extern uint8_t DAT_143058998;

bool bnet_Fingerprint_handleWMIQueryResult(void* object, void* first, void* second);

struct Object_142649420
{
    void* first;                      
    void* second;                     
};

bool bnet_Fingerprint_queryWMIValues(void* object)
{
    Object_142649420 entries[25] = {
        { &DAT_143058730, &DAT_143058750 },
        { &DAT_143058730, &DAT_143058768 },
        { &DAT_143058730, &DAT_143058780 },
        { &DAT_143058730, &DAT_143058790 },
        { &DAT_143058730, &DAT_1430587b0 },
        { &DAT_1430587d0, &DAT_143058790 },
        { &DAT_1430587d0, &DAT_1430587e8 },
        { &DAT_1430587d0, &DAT_143058810 },
        { &DAT_1430587d0, &DAT_143058838 },
        { &DAT_1430587d0, &DAT_143058858 },
        { &DAT_1430587d0, &DAT_143058870 },
        { &DAT_143058880, &DAT_1430588a0 },
        { &DAT_143058880, &DAT_143058790 },
        { &DAT_143058880, &DAT_1430588b0 },
        { &DAT_143058880, &DAT_1430588c8 },
        { &DAT_1430588e0, &DAT_1430588a0 },
        { &DAT_1430588e0, &DAT_143058790 },
        { &DAT_1430588e0, &DAT_143058780 },
        { &DAT_1430588e0, &DAT_143058838 },
        { &DAT_143058900, &DAT_143058930 },
        { &DAT_143058900, &DAT_143058780 },
        { &DAT_143058900, &DAT_143058950 },
        { &DAT_143058900, &DAT_143058970 },
        { &DAT_143058900, &DAT_143058980 },
        { &DAT_143058900, &DAT_143058998 },
    };

    for (uint32_t i = 0; i < 25; ++i)
    {
        if (!bnet_Fingerprint_handleWMIQueryResult(object, entries[i].first, entries[i].second))
            return false;
    }
    return true;
}
}   // namespace f4m_142649420

// @f4 0x142649600
// ?resize@?$FixedString@_W$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142649610 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 48-char inline buffer.
// Neutral stand-in name: this instantiation is not in the symbol map.
class FixedWString_142649610
{
public:
    void detail_FixedString_resize(size_t newLength);       // Resize

private:
    void std_vector_resize_2(size_t count);           // grows/reserves the heap storage

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[0x30];         // 0x20
};

void FixedWString_142649610::detail_FixedString_resize(size_t newLength)
{
    if (m_data.capacity() > 0)
    {
        std_vector_resize_2(newLength + 1);
    }
    else if (newLength > 0x30)
    {
        std_vector_resize_2(newLength + 1);
        memcpy(&m_data[0], m_buffer, m_length + 1);
    }
    else if (newLength > m_length)
    {
        memset(&m_buffer[m_length], 0, newLength - m_length + 1);
    }
    else
    {
        m_buffer[newLength] = 0;
    }
    m_length = newLength;
}
}   // namespace f4m_142649610

// @f4 0x1426496b0
// ?retrieveDeviceInformation@Fingerprint@bnet@@AEAA_NXZ
namespace f4m_1426496c0 {
struct Interface_1426496c0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Context_1426496c0
{
    uint64_t unk00;                     
    Interface_1426496c0* unk08;         
    Interface_1426496c0* unk10;         
    uint8_t unk18;                      
};

bool bnet_Fingerprint_initCOM(Context_1426496c0* context);
bool bnet_Fingerprint_connectWMI(Context_1426496c0* context);
bool bnet_Fingerprint_queryWMIValues(void*);
bool bnet_Fingerprint_retrieveDeviceInformationFallback(Context_1426496c0* context);

bool bnet_Fingerprint_retrieveDeviceInformation(Context_1426496c0* context)
{
    if (!bnet_Fingerprint_initCOM(context))
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);

    if (!bnet_Fingerprint_connectWMI(context)) {
        if (context->unk08) {
            context->unk08->unk10();
            context->unk08 = 0;
        }
        if (context->unk10) {
            context->unk10->unk10();
            context->unk10 = 0;
        }
        if (context->unk18)
            CoUninitialize();
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);
    }

    bool result = bnet_Fingerprint_queryWMIValues((void*)context);
    if (context->unk08) {
        context->unk08->unk10();
        context->unk08 = 0;
    }
    if (context->unk10) {
        context->unk10->unk10();
        context->unk10 = 0;
    }
    if (context->unk18)
        CoUninitialize();
    return result;
}
}   // namespace f4m_1426496c0

// @f4 0x1426498c0
// ?retrieveMacAddress@Fingerprint@bnet@@AEAAXXZ
namespace f4m_1426498d0 {
// Forward declaration for the adapter structure; only the AdapterName field is used in this function.
// The original accesses AdapterName at offset 0x10, so we pad accordingly.
struct IP_ADAPTER_ADDRESSES_LH {
    char pad[0x10];
    char *AdapterName;
};

// The original code uses these as function pointers (global .data variables holding code addresses).
extern unsigned __int64 (__fastcall *impl_Memory_s_allocator)(unsigned __int64 size);
extern unsigned __int64 (__fastcall *DAT_1465a34c0)(struct IP_ADAPTER_ADDRESSES_LH *adapter);

// External functions as called from the disassembly.
extern int GetAdaptersAddresses(int a, int b, int c, unsigned __int64 d, unsigned __int64 e);
extern int impl_StringUtil_CodePointLength(char *a1);
extern int CryptLibrary_Hasher_AddData(unsigned __int64 *rcx, unsigned __int64 *rdx, int r8d);

int __fastcall bnet_Fingerprint_retrieveMacAddress(unsigned __int64 *a1)
{
    unsigned long result;
    unsigned long SizePointer = 0;

    // First call to GetAdaptersAddresses (get adapter list size?)
    result = GetAdaptersAddresses(0, 0x20u, 0, 0, (unsigned __int64)&SizePointer);

    if (result == 111) // 0x6f – the original treats this as “need to allocate”
    {
        // Obtain a pointer from the executable’s static data at address DAT_1465A34B8,
        // offset by 448 * SizePointer bytes (the game stores an array of IP_ADAPTER_ADDRESSES_LH there).
        struct IP_ADAPTER_ADDRESSES_LH *v3 = (struct IP_ADAPTER_ADDRESSES_LH *)impl_Memory_s_allocator(448LL * SizePointer);

        // Second call: actually query the adapter list into the allocated buffer.
        if (GetAdaptersAddresses(0, 0x20u, 0, (unsigned __int64)v3, (unsigned __int64)&SizePointer) == 0)
        {
            // Process the adapter name extracted from the returned structure.
            int ret = impl_StringUtil_CodePointLength(v3->AdapterName);
            // Pass the original argument a1, the adapter name, and the return value of the previous call.
            CryptLibrary_Hasher_AddData(a1, (unsigned __int64 *)v3->AdapterName, ret);
        }
        // Return the value stored at DAT_1465A34C0, indexed/translated through v3.
        return (int)DAT_1465a34c0(v3);
    }
    // If the first call did not return 0x6f, just propagate the result.
    return (int)result;
}
}   // namespace f4m_1426498d0

// @f4 0x142649a60
// ?uninitCOM@Fingerprint@bnet@@AEAA_NXZ
namespace f4m_142649a70 {
extern "C" void* imp_CoUninitialize;

struct Cls_142649a70 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint8_t flag18;
};

extern "C" bool bnet_Fingerprint_uninitCOM(Cls_142649a70* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)p + 0x10))(p);
        self->ptr08 = nullptr;
    }
    void* q = self->ptr10;
    if (q != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)q + 0x10))(q);
        self->ptr10 = nullptr;
    }
    if (self->flag18 != 0) {
        reinterpret_cast<void(*)()>(imp_CoUninitialize)();
    }
    return true;
}
}   // namespace f4m_142649a70
