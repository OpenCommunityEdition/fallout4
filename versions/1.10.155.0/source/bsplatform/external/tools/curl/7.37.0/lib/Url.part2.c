#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <new>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>

// @f4 0x142683e50
// ??$HexEncode@V?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SAXDAEAV?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_142683e60 {
extern char* impl_StringUtil_HEX_DIGITS;
void detail_FixedString_Append(void* a, char* b, int c);

void impl_StringUtil_HexEncode(char a, void* p)
{
    detail_FixedString_Append(p, impl_StringUtil_HEX_DIGITS + ((unsigned char)a >> 4), 1);
    detail_FixedString_Append(p, impl_StringUtil_HEX_DIGITS + (a & 0x0f), 1);
}
}   // namespace f4m_142683e60

// @f4 0x142683f70
// ??0?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_142683f80 {
void detail_FixedString_ctor();

void *impl_FixedString_ctor(void *object) {
  detail_FixedString_ctor();
  return object;
}
}   // namespace f4m_142683f80

// @f4 0x142683f90
// ??0?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142683fa0 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);

    DynFixedString_142684670() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString_142684670(const DynFixedString_142684670& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142683fa0 (stand-in name)
DynFixedString_142684670::DynFixedString_142684670(const DynFixedString_142684670& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    uint64_t length = other.count;
    const char* text = other.buffer.end - other.buffer.first != 0 ? other.buffer.first : other.buf;
    Append(text, length);
}
}   // namespace f4m_142683fa0

// @f4 0x142683ff0
// ??0?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142684000 {
// src: PC_PDB_2019 0x142684000
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142684000 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142684000();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_142684000::FixedVectorImpl2_142684000()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142684000

// @f4 0x142684050
// ??0?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_142684060 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& right);
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);

    DynFixedString_142684670() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString_142684670(DynFixedString_142684670&& other);

    void Clear() throw()
    {
        count = 0;
        buf[0] = 0;
        buffer.last = buffer.first;
    }

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142684060 (stand-in name)
DynFixedString_142684670::DynFixedString_142684670(DynFixedString_142684670&& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    if (other.buffer.end - other.buffer.first != 0)
    {
        buffer = (std::vector<char, bnet::_impl::StdAllocator<char> >&&)other.buffer;
        count = other.count;
    }
    else
    {
        Append(other.buf, other.count);
    }
    other.Clear();
}
}   // namespace f4m_142684060

// @f4 0x1426840e0
// ??0?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426840f0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_142684670 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[4000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue4000 : public DynFixedString_142684670 {
public:
    InlineStringValue4000(const InlineStringValue4000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue4000::InlineStringValue4000(const InlineStringValue4000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_1426840f0

// @f4 0x142684140
// ??0?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142684150 {
// src: PC_PDB_2019 0x142684150
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142684150 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142684150();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_142684150::FixedVectorImpl2_142684150()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_142684150

// @f4 0x1426841a0
// ??0Url@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426841b0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

struct Object
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

void detail_FixedString_ctor();

Object* bnet_Url_ctor(Object* apThis, Arg1* apArg1)
{
	detail_FixedString_ctor();
	apThis->ufc0 = (unsigned char)apArg1->ufc0;
	apThis->ufc1 = (unsigned char)apArg1->ufc1;
	return apThis;
}
}   // namespace f4m_1426841b0

// @f4 0x1426841e0
// ??0Url@bnet@@QEAA@AEBV01@@Z
namespace f4m_1426841f0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

struct DynFixedString_142684670
{
    __forceinline DynFixedString_142684670(const DynFixedString_142684670& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        const uint64_t count = other.m_length;
        const char* text = other.m_data.first;
        if (other.m_data.end == other.m_data.first)
            text = other.m_buffer;
        Append(text, count);
    }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[0xfa0];       // +0x20
};

struct UrlRecord_1426841f0
{
    UrlRecord_1426841f0(const UrlRecord_1426841f0& other);

    DynFixedString_142684670 m_text;
    bool m_flagA;
    bool m_flagB;
};

UrlRecord_1426841f0::UrlRecord_1426841f0(const UrlRecord_1426841f0& other)
    : m_text(other.m_text), m_flagA(other.m_flagA), m_flagB(other.m_flagB)
{
}

}   // namespace f4m_1426841f0

// @f4 0x142684260
// ??0Url@bnet@@QEAA@PEBD@Z
namespace f4m_142684270 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

struct Body_142684270;
void detail_FixedString_Append_2(Body_142684270* a_object);

struct Body_142684270
{
    __forceinline Body_142684270() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        detail_FixedString_Append_2(this);
    }

    TextBuffer m_data;
    uint64_t m_length;
    char m_buffer[0xFC0 - 0x20];
};

struct Object_142684270
{
    Object_142684270();

    Body_142684270 m_body;
    unsigned short m_lowFC0 : 8;
    unsigned short m_highFC0 : 8;
};

Object_142684270::Object_142684270()
{
    m_lowFC0 = 0;
    m_highFC0 = 0x3B;
}

}   // namespace f4m_142684270

// @f4 0x1426842b0
// ??0Url@bnet@@QEAA@PEBDW4QuerySeparator@1@@Z
namespace f4m_1426842c0 {
struct DynFixedString
{
    std::vector<char> m_heap;
    size_t m_len;
    char m_buf[4000];

    DynFixedString(const char* text)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = '\0';
        m_heap.clear();
        detail_FixedString_Append_2(this, text);
    }

    static void detail_FixedString_Append_2(DynFixedString* str, const char* text);
};

struct bnet_Url_ctor_2
{
    DynFixedString m_str;
    uint8_t m_unkFC0;
    uint8_t m_unkFC1;

    bnet_Url_ctor_2(const char* text, uint8_t flag);
};

bnet_Url_ctor_2::bnet_Url_ctor_2(const char* text, uint8_t flag)
    : m_str(text)
    , m_unkFC0(0)
    , m_unkFC1(flag)
{
}
}   // namespace f4m_1426842c0

// @f4 0x142684370
// ??4?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142684380 {
struct Move_142684380 {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};
void std_vector_op_assign(Move_142684380* self, Move_142684380* other);
void detail_FixedString_Append(Move_142684380* self, void* buf, void* count);
Move_142684380* impl_FixedString_op_assign(Move_142684380* self, Move_142684380* other)
{
    self->Clear();
    if (other->p10 - other->begin != 0) {
        std_vector_op_assign(self, other);
        self->count = other->count;
    } else {
        detail_FixedString_Append(self, other->buf, other->count);
    }
    other->Clear();
    return self;
}
}   // namespace f4m_142684380

// @f4 0x1426843e0
// ??4?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_1426843f0 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426843f0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append(const char* a_text, unsigned long long a_length);
	TextBuffer_1426843f0* impl_FixedString_op_assign_2(const TextBuffer_1426843f0& a_other);
};

TextBuffer_1426843f0* TextBuffer_1426843f0::impl_FixedString_op_assign_2(const TextBuffer_1426843f0& a_other)
{
	Clear();
	detail_FixedString_Append(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426843f0

// @f4 0x142684430
// ??4?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142684440 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142684440

// @f4 0x1426844a0
// ??4?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426844b0 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426844b0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void detail_FixedString_Append(const char* a_text, unsigned long long a_length);
	TextBuffer_1426844b0* detail_FixedString_op_assign_2(const TextBuffer_1426844b0& a_other);
};

TextBuffer_1426844b0* TextBuffer_1426844b0::detail_FixedString_op_assign_2(const TextBuffer_1426844b0& a_other)
{
	Clear();
	detail_FixedString_Append(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426844b0

// @f4 0x1426844f0
// ??4Url@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142684500 {
// src: PDB 1.10.155
// A fixed-capacity string: short text lives in the inline buffer below, longer text in a heap vector whose
// three pointers sit at the start of the object. The class name comes from the mangled name of its Append
// method, which the shared symbol map binds at 0x142684670.
struct DynFixedString_142684670
{
    char* mData;                        // 0x000: inline buffer address, or the heap vector's begin
    char* mEnd;                         // 0x008: end of the vector / write position
    char* mCapacity;                    // 0x010: capacity pointer; equals mData while inline
    unsigned long long mLength;         // 0x018: character count
    char mInline[0xfa0];                // 0x020: storage for a short string

    void Append(const char* data, unsigned long long count);
};

namespace bnet
{
struct Url : DynFixedString_142684670
{
    bool mHeapAllocated;                // 0xfc0
    bool mOwnsBuffer;                   // 0xfc1

    Url& operator=(Url&& other);
};
}

// The heap vector's move assignment; the vector is the three pointers at the start of the object.
void std_vector_op_assign(void* self, void* other);

bnet::Url& bnet::Url::operator=(Url&& other)
{
    mLength = 0;
    mInline[0] = 0;
    mEnd = mData;

    if (other.mCapacity - other.mData != 0)
    {
        std_vector_op_assign(this, &other);
        mLength = other.mLength;
    }
    else
    {
        Append(other.mInline, other.mLength);
    }

    other.mLength = 0;
    other.mInline[0] = 0;
    other.mEnd = other.mData;
    mHeapAllocated = other.mHeapAllocated;
    mOwnsBuffer = other.mOwnsBuffer;
    return *this;
}
}   // namespace f4m_142684500

// @f4 0x142684580
// ??4Url@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142684590 {
struct FixedText
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    size_t length;
    char inlineText[4000];
    bool truncated;
    bool formatError;

    const char* Data() const
    {
        const char* heapText = heapBegin;
        return heapCapacityEnd == heapText ? inlineText : heapText;
    }
};

void detail_FixedString_Append(FixedText* text, const char* input, size_t length);

FixedText* bnet_Url_op_assign(FixedText* destination, const FixedText& source)
{
    destination->length = 0;
    destination->inlineText[0] = '\0';
    destination->heapEnd = destination->heapBegin;

    detail_FixedString_Append(destination, source.Data(), source.length);
    destination->truncated = source.truncated;
    destination->formatError = source.formatError;
    return destination;
}
}   // namespace f4m_142684590

// @f4 0x1426845f0
// ?Append@?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_142684600 {
struct FixedString;
struct Logger;
extern Logger* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];

void bnet_Logger_Log(int32_t severity, const char* channel, const char* message, ...);
size_t impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append(FixedString* destination, const char* text, size_t length);

void detail_FixedString_Append_2(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        {
            return bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
    else
    {
        detail_FixedString_Append(destination, text, impl_StringUtil_CodePointLength(text));
    }
}
}   // namespace f4m_142684600

// @f4 0x1426847c0
// ?AppendKey@Url@bnet@@AEAA_NPEBD@Z
namespace f4m_1426847d0 {
uint64_t detail_FixedString_Append(uint64_t, uint64_t, uint32_t);
uint64_t detail_FixedString_Append_2(uint64_t, uint64_t);

extern unsigned char DAT_142c4c170[];
extern unsigned char DAT_142c9e97c[];

uint8_t bnet_Url_AppendKey(uint64_t arg1, uint64_t arg2)
{
    uint8_t result;
    if (!(arg2 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg2);
        if (!(value211 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(arg1 + 0xfc0);
            if (!(value261 != 0)) {
                const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                *reinterpret_cast<uint8_t*>(arg1 + 0xfc0) = 1;
                if (!(value351 <= 0)) {
                    const uint64_t callResult711 = detail_FixedString_Append(arg1, reinterpret_cast<uintptr_t>(DAT_142c9e97c), 1);
                }
            } else {
                const uint64_t callResult711 = detail_FixedString_Append(arg1, arg1 + 0xfc1, 1);
            }
            detail_FixedString_Append_2(arg1, arg2);
            detail_FixedString_Append(arg1, reinterpret_cast<uintptr_t>(DAT_142c4c170), 1);
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1426847d0

// @f4 0x142684850
// ?AppendPath@Url@bnet@@QEAAXPEBD@Z
namespace f4m_142684860 {
// src: reasoned name. Appends one percent-encoded path segment to a URL being built in a fixed-capacity string:
// adds the '/' separator unless the URL already ends with one, then encodes the segment (callee impl_StringUtil_PercentEncode
// escapes every character that is not URL-unreserved). Does nothing once the string has overflowed or for an
// empty segment.

// src: shared symbol map (DynFixedString_142684670: a fixed 4000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_142684670
{
public:
    void Append(const char* str, size_t len);

    char Back() const { return GetString()[uiLength - 1]; }
    const char* GetString() const { return (pHeapCapacityEnd - pHeapBegin) != 0 ? pHeapBegin : cBuffer; }

    const char* pHeapBegin;         // +000  heap vector: first
    const char* pHeapLast;          // +008  heap vector: last
    const char* pHeapCapacityEnd;   // +010  heap vector: end of storage
    size_t uiLength;                // +018
    char cBuffer[4000];             // +020
    bool bOverflow;                 // +FC0
};

void impl_StringUtil_PercentEncode(const char* str, DynFixedString_142684670* url);   // append str URL-encoded

void AppendUrlPathSegment(DynFixedString_142684670* url, const char* segment)
{
    if (!url->bOverflow && segment && *segment) {
        size_t length = url->uiLength;
        if (!length || url->Back() != '/') {
            url->Append("/", 1);
        }
        impl_StringUtil_PercentEncode(segment, url);
    }
}
}   // namespace f4m_142684860

// @f4 0x1426848c0
// ?AppendQuery@Url@bnet@@QEAAXPEBD0@Z
namespace f4m_1426848d0 {
void impl_StringUtil_PercentEncode(void*, void*);
uint8_t bnet_Url_AppendKey();

void bnet_Url_AppendQuery(void* object, void*, void* object2)
{
    if (object2 != 0) {
        if (bnet_Url_AppendKey() != 0) {
            impl_StringUtil_PercentEncode(object2, object);
        }
    }
}
}   // namespace f4m_1426848d0

// @f4 0x142684900
// ?AppendQuery@Url@bnet@@QEAAXPEBDAEBVQueryArray@2@@Z
namespace f4m_142684910 {
// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR

extern void detail_FixedString_Append(uint64_t, int64_t, uint64_t);
extern int8_t bnet_Url_AppendKey(void);

void bnet_Url_AppendQuery_2(uint64_t url, uint64_t key, uint64_t* query) {
    if (bnet_Url_AppendKey()) {
        uint64_t length = query[3];
        uint64_t value;
        value = query[0];
        if (query[0x2] != query[0]) {
            value = query[0];
        } else {
            value = (uint64_t)((char*)query + 0x20);
        }
        detail_FixedString_Append(url, value, length);
    }
}
}   // namespace f4m_142684910

// @f4 0x1426849a0
// ?append@?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD@Z
namespace f4m_1426849b0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426849b0

// @f4 0x1426849c0
// ?append@?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426849d0 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426849d0
