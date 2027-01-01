#include "f4_common.h"
#include <new>
#include <vector>
#include <stdlib.h>
#include <string.h>
#include <random>
#include <algorithm>
#include <thr/xtimec.h>
#include <stdint.h>
#include <stdexcept>
#include <windows.h>
#include <stdio.h>

// @f4 0x14267d390
// ??$?0AEAPEBD@?$Optional@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$00@bnet@@QEAA@AEAPEBDPEAX@Z
namespace f4m_14267d3a0 {
void detail_FixedString_Append(void* self, const char* text);

struct Vec_14267d3a0 {
    char* first;
    char* last;
    char* end;
    Vec_14267d3a0() : first(0), last(0), end(0) {}
    ~Vec_14267d3a0();
    void clear() { last = first; }
};

struct FixedString128_14267d3a0 {
    Vec_14267d3a0 m_vec;
    size_t m_len;
    char m_buf[0x80];

    void Clear() {
        m_len = 0;
        m_buf[0] = 0;
        m_vec.clear();
    }

    FixedString128_14267d3a0(const char* text) : m_vec() {
        Clear();
        detail_FixedString_Append(this, text);
    }
};

struct OptionalString_14267d3a0 {
    unsigned char storage[0xa0];
    bool initialized;
    OptionalString_14267d3a0* bnet_Optional_ctor(const char* const& text, void*);
};

OptionalString_14267d3a0* OptionalString_14267d3a0::bnet_Optional_ctor(const char* const& text, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) FixedString128_14267d3a0(text);
    return this;
}
}   // namespace f4m_14267d3a0

// @f4 0x14267d3e0
// ??$?0AEAPEBD@?$Optional@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@detail@bnet@@QEAA@AEAPEBDPEAX@Z
namespace f4m_14267d3f0 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    FixedString(const C* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(s);
    }

    void Append(const C* ptr, size_t len);
    void Append(const C* ptr);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const char* s) : _detail::FixedString<char, N, A, B, Alloc>(s) {}
    FixedString(const FixedString& that)
    {
        this->Append(that.c_str(), that.length());
    }
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > String128_14267d3f0;
// bnet optional-style holder: raw storage for a FixedString<128> + engaged flag (neutral stand-in name;
// layout from the stores: string 0x00..0x9f, flag at 0xa0).
struct Optional_14267d3f0
{
    Optional_14267d3f0(const char* const& value, void* unused);

    char m_storage[sizeof(String128_14267d3f0)];    // 0x00
    bool m_valid;                                   // 0xa0
};

Optional_14267d3f0::Optional_14267d3f0(const char* const& value, void* unused)
{
    m_valid = true;
    void* where = m_storage;
    new (where) String128_14267d3f0(value);
}
}   // namespace f4m_14267d3f0

// @f4 0x14267d4a0
// ??$?RVrandom_device@std@@@?$uniform_real@N@std@@QEBANAEAVrandom_device@1@@Z
namespace f4m_14267d4b0 {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern "C" {
    extern const double DAT_142d20df0;
    extern const double DAT_142c5ac18;
}

struct RandomRange {
    double minValue;
    double maxValue;
};

double std_uniform_real_operator(RandomRange* self)
{
    const unsigned int r = std::_Random_device();
    const double divisor = DAT_142d20df0 - 0.0 + DAT_142c5ac18;
    return self->minValue + (self->maxValue - self->minValue) * (static_cast<double>(r) / divisor);
}
}   // namespace f4m_14267d4b0

// @f4 0x14267d910
// ??$PlacementNew@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@AEAPEBD@Memory@_impl@bnet@@SAPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@12@PEAXAEAPEBD@Z
namespace f4m_14267d920 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};

namespace _detail {

struct CharVec_14267d920 {
    char* first;
    char* last;
    char* end;

    CharVec_14267d920() : first(0), last(0), end(0) {}
    ~CharVec_14267d920();
    void clear() { last = first; }
};

template <class T, int N, bool A, bool B, class Alloc>
class FixedString {
public:
    FixedString(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        Append(str);
    }

private:
    void Append(const T* str);

    CharVec_14267d920 vec;
    unsigned long long length;
    T buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true, bnet::_impl::StdAllocator<char> > FixedStringA128_14267d920;

FixedStringA128_14267d920* impl_Memory_PlacementNew(void* mem, const char** str)
{
    return new (mem) FixedStringA128_14267d920(*str);
}
}   // namespace f4m_14267d920

// @f4 0x14267d980
// ??$_Copy_impl@PEAPEB_WPEAPEB_W@std@@YAPEAPEB_WPEAPEB_W00@Z
namespace f4m_14267d990 {
extern void* (*imp_memmove)(void* destination, const void* source, uint64_t count);

uint64_t* std_Copy_impl(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    imp_memmove(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}
}   // namespace f4m_14267d990

// @f4 0x14267d9c0
// ??$_Copy_impl@PEAPEB_WPEAPEB_W@std@@YAPEAPEB_WPEAPEB_W00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14267d9d0 {
extern void* (*imp_memmove)(void* dest, const void* src, size_t n);

uint64_t* std_Copy_impl_2(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    size_t count = last - first;
    imp_memmove(dest, first, count * sizeof(uint64_t));
    return dest + count;
}
}   // namespace f4m_14267d9d0

// @f4 0x14267da50
// ??$_Nrand@Vrandom_device@std@@IN@std@@YANAEAVrandom_device@0@IN@Z
namespace f4m_14267da60 {
// std::_Nrand<std::random_device,uint,double>  // src: modding community (Buffout 4 PDB)
template double std::_Nrand<std::random_device, unsigned int, double>(std::random_device&, unsigned int, double);
}   // namespace f4m_14267da60

// @f4 0x14267daa0
// ??$_Ucopy@PEAPEB_W@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEAAPEAPEB_WPEAPEB_W00@Z
namespace f4m_14267dab0 {
// The result block the callee fills in; this caller does not read it.
struct Result7dab0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag7dab0
{
};

int std_Uninit_copy(void* a_first, void* a_second, void* a_third, Result7dab0* a_result, Tag7dab0 a_tag);

// Drops its first argument and calls std_Uninit_copy with the other three, a local result block and a tag.
int std_vector_Ucopy(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result7dab0 result;
	return std_Uninit_copy(a_first, a_second, a_third, &result, Tag7dab0());
}
}   // namespace f4m_14267dab0

// @f4 0x14267dad0
// ??$_Uninit_copy@PEAPEB_WPEAPEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_14267dae0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_copy(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_14267dae0

// @f4 0x14267db10
// ??$_Uninit_copy@PEAPEB_WPEAPEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_14267db20 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_2(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14267db20

// @f4 0x14267db30
// ??$_Uninitialized_copy@PEAPEB_WPEAPEB_WU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@std@@@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@@Z
namespace f4m_14267db40 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14267db40

// @f4 0x14267dba0
// ??0?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14267dbb0 {
void std_vector_op_assign(void* dst, void* src);
void detail_FixedString_Append_2(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW2000 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[2000];

    FixedStringW2000(FixedStringW2000&& other);
};

FixedStringW2000::FixedStringW2000(FixedStringW2000&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_op_assign(this, &other);
        length = other.length;
    } else {
        detail_FixedString_Append_2(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14267dbb0

// @f4 0x14267dc30
// ??0?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_14267dc40 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct GrowingBuffer
{
    GrowingBuffer() : first(0), last(0), end(0) {}
    ~GrowingBuffer();

    void* first;
    void* last;
    void* end;
};

struct Buf;
void detail_FixedString_Append_3(Buf* state, void* arg);

struct Buf
{
    __forceinline Buf(void* arg) : unk18(0), unk20(0)
    {
        buffer.last = buffer.first;
        detail_FixedString_Append_3(this, arg);
    }

    GrowingBuffer buffer;
    void* unk18;
    unsigned short unk20;
};

Buf* detail_FixedString_ctor(Buf* state, void* arg)
{
    state->Buf::Buf(arg);
    return state;
}

}   // namespace f4m_14267dc40

// @f4 0x14267dc80
// ??0?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14267dc90 {
// src: PC_PDB_2019 0x14267dc90
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14267dc90 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14267dc90(void* apFirst, void* apLast);
};

void impl_FixedVector_op_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14267dc90::FixedVectorImpl_14267dc90(void* apFirst, void* apLast)
{
	m_p3 = 0;
	impl_FixedVector_op_assign(this, apFirst, apLast);
}
}   // namespace f4m_14267dc90

// @f4 0x14267dd00
// ??0?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14267dd10 {
void detail_FixedString_ctor_2(void* apThis);

void* impl_FixedWString_ctor(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14267dd10

// @f4 0x14267dd20
// ??0?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14267dd30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267dd30
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267dd30() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267dd30();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267dd30 : public WideStringBase_14267dd30
{
public:
    WideString_14267dd30(const wchar_t* text);
    void impl_FixedWString_Set(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267dd30::WideString_14267dd30(const wchar_t* text)
{
    impl_FixedWString_Set(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14267dd30

// @f4 0x14267dd80
// ??0?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_14267dd90 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct RecordBuffer
{
    RecordBuffer() : first(0), last(0), end(0) {}
    ~RecordBuffer();

    void* first;
    void* last;
    void* end;
};

struct RecordSlots;
void detail_FixedString_Append_3(RecordSlots* record);

struct RecordSlots
{
	__forceinline RecordSlots() : pEnd(0), uiFlags(0)
	{
		buffer.last = buffer.first;
		detail_FixedString_Append_3(this);
	}

	RecordBuffer buffer;
	void* pEnd;
	unsigned short uiFlags;
};

// src: PC_PDB_2019 0x14267dd90
// Clears the record, hands the head pointer to the tail and runs the block's setup routine. If
// that setup throws, the record is released here and the exception carries on to the caller.
RecordSlots* impl_FixedWString_ctor_2(RecordSlots* record)
{
	record->RecordSlots::RecordSlots();
	return record;
}

}   // namespace f4m_14267dd90

// @f4 0x14267ddd0
// ??0?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14267dde0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267dde0
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267dde0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267dde0();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267dde0 : public WideStringBase_14267dde0
{
public:
    WideString_14267dde0(const wchar_t* text);
    void impl_FixedWString_Set_2(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267dde0::WideString_14267dde0(const wchar_t* text)
{
    impl_FixedWString_Set_2(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14267dde0

// @f4 0x14267de30
// ??0?$NetString@$0HNA@$00$00@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14267de40 {
void detail_FixedString_ctor_2(void* apThis);

void* bnet_NetString_ctor(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14267de40

// @f4 0x14267de50
// ??0?$NetString@$0HNA@$00$00@bnet@@QEAA@PEBD@Z
namespace f4m_14267de60 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267de60
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267de60() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267de60();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267de60 : public WideStringBase_14267de60
{
public:
    WideString_14267de60(const wchar_t* text);
    void impl_FixedWString_Set(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267de60::WideString_14267de60(const wchar_t* text)
{
    impl_FixedWString_Set(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14267de60

// @f4 0x14267deb0
// ??0?$NetString@$0HNA@$00$00@bnet@@QEAA@PEB_W@Z
namespace f4m_14267dec0 {
void detail_FixedString_Append_3(void* self);

struct Buffer_14267dec0
{
    void* first;
    void* last;
    void* end;
    Buffer_14267dec0() : first(0), last(0), end(0) {}
    ~Buffer_14267dec0();
};

struct Obj_14267dec0
{
    Buffer_14267dec0 buffer;
    void* extra;
    short flags;
    Obj_14267dec0();
};

Obj_14267dec0::Obj_14267dec0() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    detail_FixedString_Append_3(this);
}
}   // namespace f4m_14267dec0

// @f4 0x14267df00
// ??0?$NetString@$0IA@$00$00@bnet@@QEAA@PEBD@Z
namespace f4m_14267df10 {
size_t impl_StringUtil_CodePointLength(const char* str);
void impl_FixedWString_Set_2(void* self, const char* str, size_t len);

struct StringBufferBase {
    char* begin;
    char* end;
    uint64_t field10;
    uint64_t field18;
    uint16_t field20;

    StringBufferBase() {
        memset(this, 0, 0x22);
        end = begin;
    }

    ~StringBufferBase();
};

// src: reasoned (string buffer constructor from C string)
struct StringBuffer : StringBufferBase {
    explicit StringBuffer(const char* str);
};

StringBuffer::StringBuffer(const char* str) {
    size_t len = impl_StringUtil_CodePointLength(str);
    impl_FixedWString_Set_2(this, str, len + 1);
}
}   // namespace f4m_14267df10

// @f4 0x14267e070
// ??0BaseHttpRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDG1W4HttpMethod@1@_N@Z
namespace f4m_14267e080 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void detail_FixedString_Append(void* dst, const char* src) throw(...);
    void bnet_GlobalInfo_GetNetworkPlatformInfo(void* ctx);
    uint8_t* bnet_HttpConnection_ctor(void* p) throw(...);
    size_t impl_StringUtil_CodePointLength(const char* s);
    void impl_FixedWString_Set(void* dst, const char* s, size_t lenWithNull) throw(...);
    void bnet_BaseHttpRequest_CheckForFailureOrDelay(void* self) throw(...);
}

struct BaseSub8_14267e080 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8_14267e080(uint8_t b) : f4(b) {}
    ~BaseSub8_14267e080() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct FixedStr128Base_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    char buf[0x80];

    FixedStr128Base_14267e080() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedStr128Base_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedStr128_14267e080 {
    FixedStr128Base_14267e080 base;
    FixedStr128_14267e080(const char* s) : base() {
        base.buf[0] = 0;
        base.cur = base.ptr;
        detail_FixedString_Append(this, s);
    }
    ~FixedStr128_14267e080() {}
};

template <typename T>
struct Optional_14267e080 {
    uint8_t storage[sizeof(T)];
    uint8_t active;
    uint8_t pad[7];

    Optional_14267e080() : active(0) {}
    template <typename Arg>
    Optional_14267e080(const Arg& a) {
        active = 1;
        void* p = storage;
        ::new (p) T(a);
    }
    ~Optional_14267e080() {
        if (active) {
            reinterpret_cast<T*>(storage)->~T();
            active = 0;
        }
    }
};

struct Sub178_14267e080 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178_14267e080(void* alloc) {
        bnet_HttpConnection_ctor(this);
    }
    ~Sub178_14267e080() {
        if (f8) {
            DAT_1465a34c0(f8);
            f8 = 0;
        }
        if (f0) {
            DAT_1465a34c0(f0);
            f0 = 0;
        }
    }
};

struct FixedWStrBase_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStrBase_14267e080() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedWStrBase_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedWStr_14267e080 : public FixedWStrBase_14267e080 {
    FixedWStr_14267e080(const char* s) : FixedWStrBase_14267e080() {
        buf[0] = 0;
        cur = ptr;
        impl_FixedWString_Set(this, s, impl_StringUtil_CodePointLength(s) + 1);
    }
    ~FixedWStr_14267e080() {}
};

struct FixedVec1160_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160_14267e080() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1198_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198_14267e080() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8_14267e080 m8;
    Optional_14267e080<FixedStr128_14267e080> m10;
    uint16_t mB8;
    uint8_t padBA[6];
    Optional_14267e080<FixedStr128_14267e080> mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178_14267e080 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr_14267e080 m1A0;
    FixedVec1160_14267e080 m1160;
    FixedVec1198_14267e080 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b);
};
}

// Initializes a BaseHttpRequest with an explicit host, port, path, flags, and completion flag.
// src: PC_PDB_2019 0x14267e080
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b)
    : m8(0),
      m10(host),
      mB8(port),
      mC0(),
      m168(0),
      m178((bnet_GlobalInfo_GetNetworkPlatformInfo(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0(path),
      m1160(),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace f4m_14267e080

// @f4 0x14267e1e0
// ??0BaseHttpRequest@bnet@@QEAA@AEBVGlobalInfo@1@W4BNetServer@1@PEBDW4HttpMethod@1@AEBV?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@1@_N@Z
namespace f4m_14267e1f0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void* bnet_GlobalInfo_GetConnectionProvider(void* ctx);
    void bnet_GlobalInfo_GetNetworkPlatformInfo(void* ctx);
    uint8_t* bnet_HttpConnection_ctor(void* p) throw(...);
    void bnet_BaseHttpRequest_FullEndpointPath(void* dst, void* p, uint32_t a, const char* s) throw(...);
    void impl_FixedVector_op_assign(void* dst, const void* arg) throw(...);
    void bnet_BaseHttpRequest_CheckForFailureOrDelay(void* self) throw(...);
}

struct BaseSub8_14267e1f0 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8_14267e1f0(uint32_t a, uint8_t b) : f4(b) { f0 = a; }
    ~BaseSub8_14267e1f0() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct OptFixedStr128_14267e1f0 {
    uint8_t storage[0xa0];
    uint8_t active;
    uint8_t padA1[7];

    OptFixedStr128_14267e1f0() : active(0) {}
    ~OptFixedStr128_14267e1f0() {
        if (active) {
            if (*reinterpret_cast<void**>(storage)) {
                DAT_1465a34c0(*reinterpret_cast<void**>(storage));
                *reinterpret_cast<void**>(storage) = 0;
                reinterpret_cast<void**>(storage)[1] = 0;
                reinterpret_cast<void**>(storage)[2] = 0;
            }
            active = 0;
        }
    }
};

struct Sub178_14267e1f0 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178_14267e1f0(void* alloc) {
        bnet_HttpConnection_ctor(this);
    }
    ~Sub178_14267e1f0() {
        if (f8) {
            DAT_1465a34c0(f8);
            f8 = 0;
        }
        if (f0) {
            DAT_1465a34c0(f0);
            f0 = 0;
        }
    }
};

struct FixedWStr_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStr_14267e1f0(int) {}
    ~FixedWStr_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160Base_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160Base_14267e1f0() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160Base_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160_14267e1f0 : public FixedVec1160Base_14267e1f0 {
    FixedVec1160_14267e1f0(const void* arg) : FixedVec1160Base_14267e1f0() {
        impl_FixedVector_op_assign(this, arg);
    }
    ~FixedVec1160_14267e1f0() {}
};

struct FixedVec1198_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198_14267e1f0() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8_14267e1f0 m8;
    OptFixedStr128_14267e1f0 m10;
    uint16_t mB8;
    uint8_t padBA[6];
    OptFixedStr128_14267e1f0 mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178_14267e1f0 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr_14267e1f0 m1A0;
    FixedVec1160_14267e1f0 m1160;
    FixedVec1198_14267e1f0 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b);
};
}

// Initializes a BaseHttpRequest from a context, method, path, flags, header list, and completion flag.
// src: PC_PDB_2019 0x14267e1f0
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b)
    : m8(method, 1),
      m10(),
      mB8(0),
      mC0(),
      m168(bnet_GlobalInfo_GetConnectionProvider(ctx)),
      m178((bnet_GlobalInfo_GetNetworkPlatformInfo(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0((bnet_BaseHttpRequest_FullEndpointPath(&m1A0, bnet_GlobalInfo_GetConnectionProvider(ctx), method, path), 0)),
      m1160(headers),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace f4m_14267e1f0

// @f4 0x14267e310
// ??0BaseHttpRequest@bnet@@QEAA@AEBVGlobalInfo@1@W4BNetServer@1@PEBDW4HttpMethod@1@_N@Z
namespace f4m_14267e320 {
unsigned char* InitializeFields0And8And10_14267d1c0(unsigned char* pFields);

namespace bnet
{
    class Context;  // owner passed to every request (type name is a guess)

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedString
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline characters used until the string grows.

        ~FixedString();
    };

    template<class T, size_t N> struct FixedVector
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline elements used until the container grows.

        FixedVector() : first(0), last(0), limit(0), length(0) {}
        ~FixedVector();
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;

        OptionalValue() : present(false) {}
        ~OptionalValue();
        OptionalValue(const T& kValue)
        {
            present = true;
            value = kValue;
        }
    };

    struct HttpHeader
    {
        FixedString<wchar_t, 48> name;
        FixedString<wchar_t, 4048> value;
    };

    // Open handles of the request; zeroed by its own out-of-line constructor.
    struct HttpConnection
    {
        void* session;
        void* connection;
        bool secure;

        HttpConnection() { InitializeFields0And8And10_14267d1c0(reinterpret_cast<unsigned char*>(this)); }
        ~HttpConnection();
    };

    // Provider of the HTTP connection; the request notifies it when it is created.
    struct ProviderRef
    {
        void* pProvider;
        uint64_t uiUnknown08;  // meaning unknown

        ProviderRef(Context* pContext);
    };

    struct HttpStringBuffer
    {
        char* first;
        char* last;
        char* limit;
        size_t length;
        char local[128];  // Inline characters used until the string grows (real fixed buffer).
    };

    class BaseHttpRequest
    {
    public:
        BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown);
        virtual ~BaseHttpRequest();

        OptionalValue<unsigned> service;
        OptionalValue<HttpStringBuffer> host;
        uint16_t port;
        OptionalValue<HttpStringBuffer> uiUnknownC0;  // meaning unknown
        ProviderRef kProvider;
        HttpConnection kConnection;
        uint64_t connectionResult;
        unsigned uiUnknown198;  // meaning unknown
        FixedString<wchar_t, 2000> url;
        FixedVector<const wchar_t*, 3> acceptedTypes;
        FixedVector<HttpHeader, 16> headers;
        bool uiUnknown215B8;  // meaning unknown
        Context* context;
        bool uiUnknown215C8;  // meaning unknown
        bool uiUnknown215C9;  // meaning unknown
        int64_t deadline;
    };
}

void* bnet_GlobalInfo_GetConnectionProvider(bnet::Context* pContext);
void bnet_GlobalInfo_GetNetworkPlatformInfo(bnet::Context* pContext);
bnet::FixedString<wchar_t, 2000> bnet_BaseHttpRequest_FullEndpointPath(void* pProvider, unsigned uiService, const char* pPath);
void bnet_BaseHttpRequest_CheckForFailureOrDelay(bnet::BaseHttpRequest* pRequest);

inline bnet::ProviderRef::ProviderRef(Context* pContext) :
    pProvider(bnet_GlobalInfo_GetConnectionProvider(pContext))
{
    bnet_GlobalInfo_GetNetworkPlatformInfo(pContext);
}

// src: RTTI bnet::BaseHttpRequest (vtable ??_7BaseHttpRequest@bnet@@6B@ stored here)
bnet::BaseHttpRequest::BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown) :
    service(uiService),
    port(0),
    kProvider(pContext),
    connectionResult(0),
    uiUnknown198(uiUnknown),
    url(bnet_BaseHttpRequest_FullEndpointPath(bnet_GlobalInfo_GetConnectionProvider(pContext), uiService, pPath)),
    uiUnknown215B8(bUnknown),
    context(pContext),
    uiUnknown215C8(false),
    uiUnknown215C9(false),
    deadline(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace f4m_14267e320

// @f4 0x14267e440
// ??0random_device@std@@QEAA@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z
namespace f4m_14267e450 {
namespace std{__declspec(dllimport) unsigned _Random_device();}struct Object{Object* std_random_device_ctor();};Object* Object::std_random_device_ctor(){std::_Random_device();return this;}
}   // namespace f4m_14267e450

// @f4 0x14267e460
// ??4?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEB_W@Z
namespace f4m_14267e470 {
void detail_FixedString_Append_4(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* detail_FixedString_op_assign(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    detail_FixedString_Append_4(self);
    return self;
}
}   // namespace f4m_14267e470

// @f4 0x14267e490
// ??4?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14267e4a0 {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void std_vector_op_assign_2(InlineArray* self, const InlineArray* src);

InlineArray* impl_FixedVector_op_assign(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    std_vector_op_assign_2(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace f4m_14267e4a0

// @f4 0x14267e510
// ??4?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEB_W@Z
namespace f4m_14267e520 {
void detail_FixedString_Append_4(void*);

void* impl_FixedWString_op_assign(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    detail_FixedString_Append_4(apArg1);
    return apArg1;
}
}   // namespace f4m_14267e520

// @f4 0x14267e540
// ??4?$NetString@$0PNA@$00$00@bnet@@QEAAAEAV01@PEB_W@Z
namespace f4m_14267e550 {
void detail_FixedString_Append_4(void*);

void* bnet_NetString_op_assign(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    detail_FixedString_Append_4(apArg1);
    return apArg1;
}
}   // namespace f4m_14267e550

// @f4 0x14267e570
// ??4?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@QEAAAEAV01@AEBV01@@Z
namespace f4m_14267e580 {
// src: PDB 1.10.155
namespace bnet {
namespace _impl {
    template <class T> class StdAllocator {};
}
}

namespace std {
    template <class T, class Alloc> class vector;
}

typedef const wchar_t* StringPtr;
typedef bnet::_impl::StdAllocator<StringPtr> StringAlloc;
typedef std::vector<StringPtr, StringAlloc> StringVector;

// src: reasoned from the uninitialized copy arguments
struct CopyTag {};

extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    StringPtr* std_Copy_impl(StringPtr*, StringPtr*, StringPtr*) throw(...);
    StringPtr* std_Uninit_copy(StringPtr*, StringPtr*, StringPtr*, const StringAlloc&, CopyTag) throw(...);
    void std_vector_Tidy(StringVector*);  // src: reasoned from _Tidy on copy failure
    bool std_vector_Buy(StringVector*, size_t) throw(...);
}

// src: PDB 1.10.155
namespace std {
    template <> class vector<StringPtr, StringAlloc> {
    public:
        vector& operator=(const vector& _Right);

    private:
        StringPtr* _Myfirst;
        StringPtr* _Mylast;
        StringPtr* _Myend;

        size_t size() const { return _Mylast - _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        bool empty() const { return _Myfirst == _Mylast; }
        void clear() { _Mylast = _Myfirst; }
        StringAlloc _Getal() const { return StringAlloc(); }

    };
}

inline StringPtr* copy_impl(StringPtr* _First, StringPtr* _Last, StringPtr* _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(StringPtr));
    return _Dest + _Count;
}

// src: PDB 1.10.155
StringVector& StringVector::operator=(const StringVector& _Right) {
    if (this != &_Right) {
        if (_Right.empty()) {
            clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, _Myfirst);
                _Mylast = _Myfirst + _Right.size();
            } else if (rsize <= capacity()) {
                StringPtr* _Ptr = _Right._Myfirst + size();
                std_Copy_impl(_Right._Myfirst, _Ptr, _Myfirst);
                _Mylast = std_Uninit_copy(_Ptr, _Right._Mylast, _Mylast, _Getal(), CopyTag());
            } else {
                if (_Myfirst != 0) {
                    DAT_1465a34c0(_Myfirst);
                }
                if (std_vector_Buy(this, _Right.size())) {
                    try {
                        _Mylast = std_Uninit_copy(_Right._Myfirst, _Right._Mylast, _Myfirst, _Getal(), CopyTag());
                    } catch (...) {
                        std_vector_Tidy(this);
                        throw;
                    }
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_14267e580

// @f4 0x14267e6c0
// ??Y?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14267e6d0 {
namespace bnet {
namespace _impl {
namespace _detail {

// Callee detail_FixedString_Append_2 logs "Appending FixedString with nullptr" with inline capacity 2000 wchar_t elements.
struct FixedStringW2000 {
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    void detail_FixedString_Append_2(const wchar_t* data, size_t count);

    size_t Capacity() const {
        return end - begin;
    }

    size_t Length() const {
        return len;
    }

    const wchar_t* Data() const {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& operator+=(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::operator+=(const FixedStringW2000& other) {
    detail_FixedString_Append_2(other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_14267e6d0

// @f4 0x14267e700
// ?AddApplicationId@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e710 {
extern "C" void* bnet_GlobalInfo_GetProduct(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader(void* self, void* a, void* b);
extern "C" float DAT_1438bb3d0;

struct Cls_14267e710 {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void bnet_BaseHttpRequest_AddApplicationId(Cls_14267e710* self)
{
    void* p = bnet_GlobalInfo_GetProduct(self->ptr215c0);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1f0) != nullptr) {
        void* q = bnet_GlobalInfo_GetProduct(self->ptr215c0);
        void* arg = reinterpret_cast<uint8_t*>(q) + 0x1f8;
        bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb3d0, &arg);
    }
}
}   // namespace f4m_14267e710

// @f4 0x14267e750
// ?AddBEAMKey@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e760 {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void bnet_BaseHttpRequest_AddBEAMKey();
};

extern const ResourceCommand DAT_1438bb370;

bool bnet_GlobalInfo_HasBeamKey(ResourceQueue* queue);
ResourceEntries* bnet_GlobalInfo_GetBeamKey(ResourceQueue* queue);
void bnet_BaseHttpRequest_AddHeader(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::bnet_BaseHttpRequest_AddBEAMKey()
{
    if (bnet_GlobalInfo_HasBeamKey(Queue()))
    {
        ResourceEntries* entries = bnet_GlobalInfo_GetBeamKey(Queue());
        bnet_BaseHttpRequest_AddHeader(this, DAT_1438bb370, entries);
    }
}
}   // namespace f4m_14267e760

// @f4 0x14267e7a0
// ?AddBEAMPlatform@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e7b0 {
extern "C" int bnet_GetCurrentPlatform(void* self);
extern "C" void* bnet_PlatformEnumToString(int id);
extern "C" void bnet_BaseHttpRequest_AddHeader_2(void* self, void* key, void** value);
extern "C" char DAT_1438bb390;

extern "C" void bnet_BaseHttpRequest_AddBEAMPlatform(void* self)
{
    int id = bnet_GetCurrentPlatform(self);
    void* name;
    if (id == 3) {
        name = const_cast<char*>("Windows");
    } else if (id == 5) {
        name = const_cast<char*>("Linux");
    } else {
        name = bnet_PlatformEnumToString(id);
    }
    void* value = name;
    bnet_BaseHttpRequest_AddHeader_2(self, &DAT_1438bb390, &value);
}
}   // namespace f4m_14267e7b0

// @f4 0x14267e7f0
// ?AddBNETKey@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e800 {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void bnet_BaseHttpRequest_AddBNETKey();
};

extern const ResourceCommand DAT_1438bb368;

bool bnet_GlobalInfo_HasBNETKey(ResourceQueue* queue);
ResourceEntries* bnet_GlobalInfo_GetBNETKey(ResourceQueue* queue);
void bnet_BaseHttpRequest_AddHeader(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::bnet_BaseHttpRequest_AddBNETKey()
{
    if (bnet_GlobalInfo_HasBNETKey(Queue()))
    {
        ResourceEntries* entries = bnet_GlobalInfo_GetBNETKey(Queue());
        bnet_BaseHttpRequest_AddHeader(this, DAT_1438bb368, entries);
    }
}
}   // namespace f4m_14267e800

// @f4 0x14267e840
// ?AddBNETorBEAMKey@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e850 {
// Callee declarations by address (provenance: pack callee list).
extern "C" {
bool bnet_GlobalInfo_HasBNETKey(void* obj);
uint64_t bnet_GlobalInfo_GetBNETKey(void* obj);
bool bnet_GlobalInfo_HasBeamKey(void* obj);
uint64_t bnet_GlobalInfo_GetBeamKey(void* obj);
void bnet_BaseHttpRequest_AddHeader(void* self, const void* data, void* value);
}

extern char DAT_1438bb368;
extern char DAT_1438bb370;

struct Inner;

struct Outer {
    char pad[0x215c0];
    Inner* ptr;
};

// bnet_BaseHttpRequest_AddBNETorBEAMKey: reports two state changes on the object at offset 0x215c0.
void bnet_BaseHttpRequest_AddBNETorBEAMKey(Outer* self)
{
    if (bnet_GlobalInfo_HasBNETKey(self->ptr))
    {
        uint64_t value = bnet_GlobalInfo_GetBNETKey(self->ptr);
        bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb368, &value);
    }
    if (bnet_GlobalInfo_HasBeamKey(self->ptr))
    {
        uint64_t value = bnet_GlobalInfo_GetBeamKey(self->ptr);
        bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb370, &value);
    }
}
}   // namespace f4m_14267e850

// @f4 0x14267e8c0
// ?AddContentType@BaseHttpRequest@bnet@@QEAAXPEBD@Z
namespace f4m_14267e8d0 {
void bnet_BaseHttpRequest_AddHeader_2(void* object, const char* format, void** destination);

extern char DAT_1438bb3b0[];

void bnet_BaseHttpRequest_AddContentType(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_2(object, DAT_1438bb3b0, &destination);
}
}   // namespace f4m_14267e8d0

// @f4 0x14267e8e0
// ?AddFingerprint@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e8f0 {
extern "C" void* bnet_GlobalInfo_GetFingerprint(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader_3(void* self, void* a, void* b);
extern "C" float DAT_1438bb388;

extern "C" void bnet_BaseHttpRequest_AddFingerprint(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* r = bnet_GlobalInfo_GetFingerprint(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t local = reinterpret_cast<uint64_t>(r);
    bnet_BaseHttpRequest_AddHeader_3(self, &DAT_1438bb388, &local);
}
}   // namespace f4m_14267e8f0

// @f4 0x14267e920
// ?AddFirstPartyToken@BaseHttpRequest@bnet@@QEAAXPEBD@Z
namespace f4m_14267e930 {
void bnet_BaseHttpRequest_AddHeader_2(void* object, const char* format, void** destination);

extern char DAT_1438bb3b8[];

void bnet_BaseHttpRequest_AddFirstPartyToken(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_2(object, DAT_1438bb3b8, &destination);
}
}   // namespace f4m_14267e930

// @f4 0x14267e940
// ?AddLanguage@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e950 {
extern "C" uint32_t bnet_GlobalInfo_GetLanguage(void* self);
extern "C" uint64_t bnet_LanguageEnumToString(uint32_t value);
extern "C" void bnet_BaseHttpRequest_AddHeader(void* self, float* value, uint64_t* out);
extern "C" float DAT_1438bb398;

extern "C" void bnet_BaseHttpRequest_AddLanguage(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = bnet_GlobalInfo_GetLanguage(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = bnet_LanguageEnumToString(r);
    uint64_t out = v;
    bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb398, &out);
}
}   // namespace f4m_14267e950

// @f4 0x14267e980
// ?AddPlatform@BaseHttpRequest@bnet@@QEAAXPEBD@Z
namespace f4m_14267e990 {
void bnet_BaseHttpRequest_AddHeader_2(void* object, const char* format, void** destination);

extern char DAT_1438bb390[];

void bnet_BaseHttpRequest_AddPlatform(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_2(object, DAT_1438bb390, &destination);
}
}   // namespace f4m_14267e990

// @f4 0x14267e9a0
// ?AddPlatform@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267e9b0 {
extern "C" uint32_t bnet_GetCurrentPlatform(void* self);
extern "C" void* bnet_PlatformEnumToString(uint32_t id);
extern "C" void bnet_BaseHttpRequest_AddHeader(void* self, void* a, void** b);
extern "C" float DAT_1438bb390;

extern "C" void bnet_BaseHttpRequest_AddPlatform_2(void* self)
{
    uint32_t id = bnet_GetCurrentPlatform(self);
    void* p = bnet_PlatformEnumToString(id);
    void* local = p;
    bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb390, &local);
}
}   // namespace f4m_14267e9b0

// @f4 0x14267e9e0
// ?AddServerToken@BaseHttpRequest@bnet@@QEAAXW4BNetServer@2@@Z
namespace f4m_14267e9f0 {
extern "C" void* bnet_GlobalInfo_GetServerToken(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader_2(void* self, void* name, void** value);
extern "C" float DAT_1438bb3a8;

struct Cls_14267e9f0 {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void bnet_BaseHttpRequest_AddServerToken(Cls_14267e9f0* self)
{
    void* result = bnet_GlobalInfo_GetServerToken(self->ptr215c0);
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        bnet_BaseHttpRequest_AddHeader_2(self, &DAT_1438bb3a8, &result);
    }
}
}   // namespace f4m_14267e9f0

// @f4 0x14267ead0
// ?AddStandardPlatform@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267eae0 {
struct Platform_14267eae0
{
    void bnet_BaseHttpRequest_AddStandardPlatform();
};

int bnet_GetCurrentPlatform(Platform_14267eae0* self);
void bnet_BaseHttpRequest_AddHeader(Platform_14267eae0* self, void* key, const char** name);
extern char DAT_1438bb390;

void Platform_14267eae0::bnet_BaseHttpRequest_AddStandardPlatform()
{
    const char* name;
    switch (bnet_GetCurrentPlatform(this))
    {
    case 0:
        name = "GOOGLEPLAY";
        break;
    case 1:
        name = "XBOXLIVE";
        break;
    case 2:
        name = "PLAYSTATIONNETWORK";
        break;
    case 4:
        name = "APPLEGAMECENTER";
        break;
    case 7:
        name = "NINTENDONETWORK";
        break;
    default:
        name = "BNET";
        break;
    }
    bnet_BaseHttpRequest_AddHeader(this, &DAT_1438bb390, &name);
}
}   // namespace f4m_14267eae0

// @f4 0x14267eb50
// ?AddUserToken@BaseHttpRequest@bnet@@QEAAXAEBVInternalUser@2@@Z
namespace f4m_14267eb60 {
extern const char* DAT_1438bb380;
extern const char DAT_143067610[];

// Dynamic heap buffer backing a bnet FixedString when capacity is non-zero.
struct FixedStringHeap
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }
};

// Small-buffer-optimized string storing inline text when heap capacity is zero.
struct FixedString
{
    FixedStringHeap heap;
    size_t length;
    char inlineBuffer[0x450];

    const char* CStr() const
    {
        if (heap.Capacity() != 0)
        {
            return heap.first;
        }
        return inlineBuffer;
    }
};

// Serializable record carrying a status code and an embedded message string.
struct ResponseRecord
{
    uint8_t header[0x100];
    FixedString message;
    int32_t statusCode;
};

// Streaming writer interface used to emit serialized response fields.
class ResponseWriter
{
public:
    virtual void Reset();
    virtual void BeginObject();
    virtual void EndObject();
    virtual void BeginArray();
    virtual void EndArray();
    virtual void WriteKey(const char* key);
    virtual void WriteString(const char* value);
    virtual void WriteInt(int32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void WriteInt64(int64_t value);
    virtual void WriteUInt64(uint64_t value);
    virtual void WriteDouble(double value);
    virtual void WriteBool(bool value);
    virtual void WriteRawTag(uint64_t tag);
};

void bnet_BaseHttpRequest_AddHeader(ResponseWriter* writer, const char* const& key, const char* const& value);

// Writes a response record as either a tagged sentinel string (for status 6)
// or a key-value pair holding the record's message string.
void bnet_BaseHttpRequest_AddUserToken(ResponseWriter* writer, const ResponseRecord* record)
{
    if (record->statusCode != 6)
    {
        bnet_BaseHttpRequest_AddHeader(writer, DAT_1438bb380, record->message.CStr());
        return;
    }

    writer->WriteRawTag(0x1000000000001ull);
    writer->WriteString(DAT_143067610);
}
}   // namespace f4m_14267eb60

// @f4 0x14267ebc0
// ?AddUserToken@BaseHttpRequest@bnet@@QEAAXAEBVUser@2@@Z
namespace f4m_14267ebd0 {
struct TextSource;
struct TextLabel;

struct TextBuffer
{
    const char* heapBegin;
    const char* heapCursor;
    const char* heapEnd;
    size_t length;
    char inlineText[1];

    const char* GetText() const
    {
        const char* text = heapBegin;
        if (heapEnd == text)
            text = inlineText;
        return text;
    }
};

struct PrimaryText
{
    TextBuffer buffer;

    const char* GetText() const
    {
        const char* text = buffer.heapBegin;
        const size_t heapCapacity = reinterpret_cast<uintptr_t>(buffer.heapEnd) - reinterpret_cast<uintptr_t>(text);
        if (heapCapacity == 0)
            text = buffer.inlineText;
        return text;
    }

    uint32_t GetType() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x470);
    }
};

struct TextOutput
{
    const uintptr_t* dispatch;

    void SetFormat(uint64_t format)
    {
        typedef void (*SetFormatFn)(TextOutput*, uint64_t);
        reinterpret_cast<SetFormatFn>(dispatch[13])(this, format);
    }

    void Write(const char* text)
    {
        typedef void (*WriteFn)(TextOutput*, const char*);
        return reinterpret_cast<WriteFn>(dispatch[6])(this, text);
    }
};

extern const TextLabel DAT_1438bb378;
extern const TextLabel DAT_1438bb380;
extern const char DAT_143067610[];
TextBuffer* bnet_User_GetSessionToken(TextSource* source);
PrimaryText* bnet_User_GetAccessToken(TextSource* source);
void bnet_BaseHttpRequest_AddHeader(TextOutput* output, const TextLabel* label, const char* const& text);

void bnet_BaseHttpRequest_AddUserToken_2(TextOutput* output, TextSource* source)
{
    if (bnet_User_GetSessionToken(source)->length > 0)
    {
        const char* text = bnet_User_GetSessionToken(source)->GetText();
        bnet_BaseHttpRequest_AddHeader(output, &DAT_1438bb378, text);
    }
    else if (bnet_User_GetAccessToken(source)->GetType() != 6)
    {
        const char* text = bnet_User_GetAccessToken(source)->GetText();
        bnet_BaseHttpRequest_AddHeader(output, &DAT_1438bb380, text);
    }
    else
    {
        const uint64_t textFormat = (uint64_t(1) << 48) | 1;
        output->SetFormat(textFormat);
        return output->Write(DAT_143067610);
    }
}
}   // namespace f4m_14267ebd0

// @f4 0x14267ec90
// ?AddUserToken@BaseHttpRequest@bnet@@QEAAXAEBVUser@2@_N@Z
namespace f4m_14267eca0 {
// src: reasoned names from the token storage and authentication error paths
struct AuthenticationContext;

struct AuthenticationToken
{
    const char* data;
    const char* storageLimit;
    const char* end;
    size_t length;
    char inlineStorage[0x450];
    int status;

    const char* GetString() const
    {
        const char* value = data;
        if (end - value == 0)
        {
            value = inlineStorage;
        }
        return value;
    }
};

// src: reasoned names from the header and error operations
struct AuthenticationRequest
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetErrorMessage(const char* message);
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void SetErrorCode(uint64_t code);

    void bnet_BaseHttpRequest_AddHeader(const char* const& header, const char* const& value);
    void bnet_BaseHttpRequest_AddUserToken_3(AuthenticationContext* context, bool requireBeamToken);
};

extern const char* const DAT_1438bb378;
extern const char* const DAT_1438bb380;
extern const char DAT_1430675d8[]; // src: string "Access token required. Need Beam authentication"
extern const char DAT_143067610[];

const AuthenticationToken* bnet_User_GetAccessToken(AuthenticationContext* context);
const AuthenticationToken* bnet_User_GetSessionToken(AuthenticationContext* context);

void AuthenticationRequest::bnet_BaseHttpRequest_AddUserToken_3(AuthenticationContext* context, bool requireBeamToken)
{
    // src: reasoned names from the token status checks and error report
    const int missingToken = 6;
    const uint64_t authenticationRequired = 0x1000000000001ULL;

    const char* errorMessage;
    if (requireBeamToken)
    {
        if (bnet_User_GetAccessToken(context)->status != missingToken)
        {
            goto useBeamToken;
        }
        SetErrorCode(authenticationRequired);
        errorMessage = DAT_1430675d8;
        goto reportError;
    }

    if (bnet_User_GetSessionToken(context)->length > 0)
    {
        const char* value = bnet_User_GetSessionToken(context)->GetString();
        bnet_BaseHttpRequest_AddHeader(DAT_1438bb378, value);
        return;
    }

    if (bnet_User_GetAccessToken(context)->status != missingToken)
    {
    useBeamToken:
        const char* value = bnet_User_GetAccessToken(context)->GetString();
        bnet_BaseHttpRequest_AddHeader(DAT_1438bb380, value);
        return;
    }

    SetErrorCode(authenticationRequired);
    errorMessage = DAT_143067610;
reportError:
    SetErrorMessage(errorMessage);
}
}   // namespace f4m_14267eca0

// @f4 0x14267ed90
// ?AddUserToken@BaseHttpRequest@bnet@@QEAAXPEBD_N@Z
namespace f4m_14267eda0 {
// bnet_BaseHttpRequest_AddUserToken_4: 43 bytes.
// Selector forwarder: calls bnet_BaseHttpRequest_AddHeader_2 with the object, the
// address of the caller's value argument, and one of two
// neighbouring data entries -- DAT_1438bb378 when the flag is
// clear, DAT_1438bb380 when it is set. The data entries
// themselves are not modelled; the shared headers do not define
// them yet.

extern const char DAT_1438bb378;
extern const char DAT_1438bb380;

void bnet_BaseHttpRequest_AddHeader_2(void* object, const void* entry, void** valueAddress);

void bnet_BaseHttpRequest_AddUserToken_4(void* object, void* value, bool flag)
{
    if (!flag)
        bnet_BaseHttpRequest_AddHeader_2(object, &DAT_1438bb378, &value);
    else
        bnet_BaseHttpRequest_AddHeader_2(object, &DAT_1438bb380, &value);
}
}   // namespace f4m_14267eda0

// @f4 0x14267edc0
// ?AddVCCSLanguage@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267edd0 {
extern "C" uint32_t bnet_GlobalInfo_GetLanguage(void* self);
extern "C" uint64_t bnet_LanguageEnumToString(uint32_t value);
extern "C" void bnet_BaseHttpRequest_AddHeader(void* self, float* value, uint64_t* out);
extern "C" float DAT_1438bb3a0;

extern "C" void bnet_BaseHttpRequest_AddVCCSLanguage(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = bnet_GlobalInfo_GetLanguage(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = bnet_LanguageEnumToString(r);
    uint64_t out = v;
    bnet_BaseHttpRequest_AddHeader(self, &DAT_1438bb3a0, &out);
}
}   // namespace f4m_14267edd0

// @f4 0x14267ee00
// ?AddVCCSPlatform@BaseHttpRequest@bnet@@QEAAXXZ
namespace f4m_14267ee10 {
// src: PC_PDB_2019 0x14267ee10
// bnet::BaseHttpRequest::AddVCCSPlatform — map the platform id to its platform name.

extern "C" int bnet_GetCurrentPlatform();
extern "C" void bnet_BaseHttpRequest_AddHeader(void* self, const char* platformTag, const char** nameOut);
extern "C" const char DAT_14303b0e0[];
extern "C" const char DAT_14303b0e8[];
extern "C" const char DAT_14303b0f8[];
extern "C" const char DAT_14303b100[];
extern "C" const char DAT_14303b104[];
extern "C" const char DAT_143055648[];
extern "C" const char DAT_1430675a8[];
extern "C" const char DAT_1438bb390[];

class BaseHttpRequest
{
public:
    void AddVCCSPlatform();
};

void BaseHttpRequest::AddVCCSPlatform()
{
    int platform = bnet_GetCurrentPlatform();
    const char* name;
    if (platform != 3)
    {
        switch (platform)
        {
        case 0:  name = DAT_14303b0f8; break;
        case 1:  name = DAT_14303b100; break;
        case 2:  name = DAT_14303b104; break;
        case 4:  name = DAT_143055648; break;
        case 7:  name = DAT_14303b0e8; break;
        default: name = DAT_14303b0e0; break;
        }
    }
    else
    {
        name = DAT_1430675a8;
    }
    bnet_BaseHttpRequest_AddHeader(this, DAT_1438bb390, &name);
}
}   // namespace f4m_14267ee10

// @f4 0x14267ee90
// ?Append@?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEB_W@Z
namespace f4m_14267eea0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength_2(const char* str);
void detail_FixedString_Append_2(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength_2(src);
    detail_FixedString_Append_2(self, src, len);
}
}   // namespace f4m_14267eea0

// @f4 0x14267f1d0
// ?CheckRandom@?A0xb637a78d@bnet@@YA_NN@Z
namespace f4m_14267f1e0 {
// FUN_14267f1d0  // src: reasoned

extern "C" double DAT_142d20df0;
extern "C" double DAT_142c5ac18;
extern "C" double DAT_1438bb3f8;
extern "C" double DAT_1438bb400;

bool FUN_14267f1d0(double x)
{
    unsigned int r = std::_Random_device();
    double denom = DAT_142d20df0 - 0.0 + DAT_142c5ac18;
    double value = (double)r / denom * (DAT_1438bb400 - DAT_1438bb3f8) + DAT_1438bb3f8;
    return x >= value;
}
}   // namespace f4m_14267f1e0

// @f4 0x14267f870
// ?OnConnectionFailure@BaseHttpRequest@bnet@@QEAA?AW4BNetError@2@K@Z
namespace f4m_14267f880 {
extern "C" void bnet_Logger_Log_2(int level, const char* message);
extern "C" void bnet_HttpConnection_Close(void* self);
extern "C" uint64_t bnet_BaseHttpRequest_GetOrCreateConnection(void* self, int a);
extern "C" void* bnet_Logger_s_logFct;
extern "C" int bnet_Logger_s_minSeverity;
extern "C" int bnet_Logger_s_maxDetail;

struct Cls_14267f880 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d[0xa3];
    uint8_t unk_b0;
    uint8_t unk_b1[0xb7];
    void* unk_168;
    uint8_t unk_170[8];
    uint8_t unk_178[0x18];
    uint64_t unk_190;
};

extern "C" uint64_t bnet_BaseHttpRequest_OnConnectionFailure(Cls_14267f880* self, int a)
{
    void* provider = self->unk_168;
    if (provider != nullptr && self->unk0c != 0) {
        void** vtbl = *reinterpret_cast<void***>(provider);
        uint32_t r8d = self->unk08;
        return reinterpret_cast<uint64_t(*)(void*, int, uint32_t)>(vtbl[4])(provider, a, r8d);
    }
    if (self->unk_b0 == 0) {
        if (bnet_Logger_s_logFct != nullptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_2(5, "No connection provider or Url provided");
        }
        return 0x1000000000003ULL;
    }
    bnet_HttpConnection_Close(self->unk_178);
    self->unk_190 = 0;
    bnet_BaseHttpRequest_GetOrCreateConnection(self, a);
    return self->unk_190;
}
}   // namespace f4m_14267f880
