#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <string.h>

// @f4 0x14263cf70
// ??0?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_14263cf80 {
// The heap block of a small-buffer string: used once the text outgrows the inline buffer.
struct HeapBlock {
    HeapBlock() : first(0), last(0), end(0) {}
    ~HeapBlock();
    void clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

// A string with a 500-byte inline buffer (the bnet memory logger's text buffer; name unknown).
class StringBuffer_FUN_14263cf80 {
public:
    StringBuffer_FUN_14263cf80(const StringBuffer_FUN_14263cf80& other);

    const char* data() const { return capacity() ? heap.first : inlineBuffer; }
    size_t capacity() const { return heap.end - heap.first; }
    void detail_FixedString_Append(const char* text, size_t length);   // append
    void Assign(const StringBuffer_FUN_14263cf80& o) { heap.clear(); size_t length = o.size; detail_FixedString_Append(o.data(), length); }

    HeapBlock heap;
    size_t size;
    char inlineBuffer[500];
};

StringBuffer_FUN_14263cf80::StringBuffer_FUN_14263cf80(const StringBuffer_FUN_14263cf80& other) : size(0)
{
    inlineBuffer[0] = 0;
    Assign(other);
}
}   // namespace f4m_14263cf80

// @f4 0x14263cff0
// ??0?$FixedString@D$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_14263d000 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<500,...>, named in the RTTI of its siblings):
// copy constructor. Starts empty, then assigns the other string's text (heap vector or 499-character inline buffer).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<500, true, true, bnet::_impl::StdAllocator<char> > FixedString500;

// Assigns count characters to the string (unbound member of the template).
void detail_FixedString_Append(FixedString500* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other);
        const char* c_str() const { return m_heap.capacity() != 0 ? m_heap.data() : m_local; }
        size_t length() const { return m_length; }

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<500, true, true, StdAllocator<char> >::FixedString(const FixedString& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        detail_FixedString_Append(this, other.c_str(), other.length());
    }
}
}
}   // namespace f4m_14263d000

// @f4 0x14263d070
// ??0QueryArray@bnet@@QEAA@AEBV01@@Z
namespace f4m_14263d080 {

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

struct Buffer
{
    __forceinline Buffer(const Buffer& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        const uint64_t count = other.m_length;
        const char* text = other.m_data.first;
        if (other.m_data.end == other.m_data.first)
            text = other.m_buffer;
        detail_FixedString_Append(text, count);
    }
    void detail_FixedString_Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[0x1f8];       // +0x20
};

class bnet_QueryArray_ctor
{
public:
    bnet_QueryArray_ctor(const bnet_QueryArray_ctor& arOther);

    Buffer kBuffer;
    unsigned __int64 uiValue;
    bool bFlagA;
    bool bFlagB;
};

bnet_QueryArray_ctor::bnet_QueryArray_ctor(const bnet_QueryArray_ctor& arOther)
    : kBuffer(arOther.kBuffer), uiValue(arOther.uiValue), bFlagA(arOther.bFlagA), bFlagB(arOther.bFlagB)
{
}

}   // namespace f4m_14263d080

// @f4 0x14263d330
// ??1?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14263d340 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14263d340

// @f4 0x14263d360
// ??1?$FixedString@D$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14263d370 {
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
}   // namespace f4m_14263d370

// @f4 0x14263d390
// ??1QueryArray@bnet@@QEAA@XZ
namespace f4m_14263d3a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_QueryArray_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14263d3a0

// @f4 0x14263d3c0
// ??1UgcListByEntitlementIdsRequest@bnet@@UEAA@XZ
namespace f4m_14263d3d0 {
struct Member_14263d3d0 {
    ~Member_14263d3d0();   // 0x14260c2a0
};

struct Base_14263d3d0 {
    virtual ~Base_14263d3d0();   // 0x14260c030
};

struct HttpRequest_14263d3d0 : public Base_14263d3d0 {
    char unk08[0x215d0];
    Member_14263d3d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263d3d0();
};

// src: PDB 1.10.155
HttpRequest_14263d3d0::~HttpRequest_14263d3d0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263d3d0

// @f4 0x14263d540
// ??_GUgcListByEntitlementIdsRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263d550 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263d550 {
    ~Member_14263d550();   // 0x14260c2a0
};

struct Base_14263d550 {
    virtual ~Base_14263d550();   // 0x14260c030
};

struct HttpRequest_14263d550 : public Base_14263d550 {
    char unk08[0x215d0];
    Member_14263d550 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263d550() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263d550(HttpRequest_14263d550* p, unsigned int flags) {
    p->HttpRequest_14263d550::~HttpRequest_14263d550();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263d550

// @f4 0x14263d5c0
// ?Append@?$FixedString@D$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_14263d5d0 {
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
        return diff ? (diff - 1) : 499;
    }

    void detail_FixedString_Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[500];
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
}   // namespace f4m_14263d5d0
