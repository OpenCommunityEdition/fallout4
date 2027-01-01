#include "f4_common.h"
#include <new>
#include <xmemory>
#include <memory>
#include <vector>
#include <type_traits>

// @f4 0x1426dac80
// ??$CopyTo@V?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426dac90 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_1426dac90

// @f4 0x1426dad30
// ??$PlacementNew@VLegalDocument@bnet@@V12@@Memory@_impl@bnet@@SAPEAVLegalDocument@2@PEAX$$QEAV32@@Z
namespace f4m_1426dad40 {
namespace bnet_LegalDocument_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_LegalDocument_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const bnet_LegalDocument_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_LegalDocument_ctor::Entitlement(value);
}
}   // namespace f4m_1426dad40

// @f4 0x1426daef0
// ??$_Fn@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@VLegalDocument@3@V43@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@PEAVLegalDocument@4@$$QEAV54@@Z
namespace f4m_1426daf00 {
// src: placeholder name std_Alloc_construct_Fn (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_LegalDocument_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_LegalDocument_ctor(this, &other); }
};

void std_Alloc_construct_Fn(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426daf00

// @f4 0x1426daf20
// ??$_Umove@PEAVLegalDocument@bnet@@@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@IEAAPEAVLegalDocument@bnet@@PEAV23@00@Z
namespace f4m_1426daf30 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426daf30

// @f4 0x1426daf60
// ??$_Uninit_move@PEAVLegalDocument@bnet@@PEAV12@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@V12@@std@@YAPEAVLegalDocument@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@
namespace f4m_1426daf70 {
// Uninitialized copy of 0x128-byte elements with exception rollback via bnet_LegalDocument_dtor.

struct Elem_1426daf70;
extern void bnet_LegalDocument_ctor(Elem_1426daf70* self, const Elem_1426daf70* other);
extern void bnet_LegalDocument_dtor(Elem_1426daf70* self);

struct Elem_1426daf70
{
    Elem_1426daf70(const Elem_1426daf70& other) { bnet_LegalDocument_ctor(this, &other); }
    char pad00[0x128];
};

Elem_1426daf70* std_Uninit_move(Elem_1426daf70* first, Elem_1426daf70* last, Elem_1426daf70* dest)
{
    Elem_1426daf70* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            new (static_cast<void*>(dest)) Elem_1426daf70(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                bnet_LegalDocument_dtor(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426daf70

// @f4 0x1426dafc0
// ??$_Uninitialized_move@PEAVLegalDocument@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVLegalDocument@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@
namespace f4m_1426dafd0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426dafd0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426dafd0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426dafd0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426dafd0

// @f4 0x1426db000
// ??$construct@VLegalDocument@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@std@@QEAAXPEAVLegalDocument@bnet@@$$QEAV23@@Z
namespace f4m_1426db010 {
// src: PC_PDB_2019 0x1426db010 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_LegalDocument_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_LegalDocument_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426db010

// @f4 0x1426db030
// ??$construct@VLegalDocument@bnet@@V12@@?$allocator_traits@V?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@PEAVLegalDocument@4@$$QEAV54@@
namespace f4m_1426db040 {
// std_allocator_traits_construct: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426db1b0.
struct _FUN_1426db1b0
{
    int unk00;

    _FUN_1426db1b0(const _FUN_1426db1b0& src);
};

void std_allocator_traits_construct(void* unused, _FUN_1426db1b0* dest, const _FUN_1426db1b0* src)
{
    new (dest) _FUN_1426db1b0(*src);
}
}   // namespace f4m_1426db040

// @f4 0x1426db090
// ??$str@V?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426db0a0 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<70, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    impl_FixedString_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor();

    TextStorage storage;
    uint64_t length;
    char local[70];
};
typedef impl_FixedString_dtor FixedString70;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo(FixedString70& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426db0a0
template <>
FixedString70 bnet::JsonSubString::str<FixedString70>() const
{
    FixedString70 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_1426db0a0

// @f4 0x1426db110
// ??0LegalDocument@bnet@@AEAA@H$$QEAV?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@$$QEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@31@$$QEAV?$FixedString@$0CI@$00$00V?$St
namespace f4m_1426db120 {
struct FixedString_1426a9130 {
    uint64_t align;
    uint8_t data[0x60];
    FixedString_1426a9130(FixedString_1426a9130&&);
    ~FixedString_1426a9130();
};

struct FixedString_1426a90a0 {
    uint64_t align;
    uint8_t data[0x40];
    FixedString_1426a90a0(FixedString_1426a90a0&&);
    ~FixedString_1426a90a0();
};

namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};

namespace _detail {
template <typename CharT, int Capacity, int A, int B, typename Alloc>
class FixedString {
public:
    uint64_t align;
    uint8_t data[0x18 + Capacity];
    FixedString(FixedString&&);
    ~FixedString();
};
} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: reasoned name 0x1426db120
struct _FUN_1426db120 {
    uint32_t m_unk00;
    FixedString_1426a9130 m_str08;
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > m_str70;
    FixedString_1426a90a0 m_strB0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint8_t m_unk108;
    uint64_t m_unk110;
    uint64_t m_unk118;
    uint64_t m_unk120;

    _FUN_1426db120(
        uint32_t a1,
        FixedString_1426a9130&& a2,
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
        FixedString_1426a90a0&& a4);
};

_FUN_1426db120::_FUN_1426db120(
    uint32_t a1,
    FixedString_1426a9130&& a2,
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
    FixedString_1426a90a0&& a4)
    : m_unk00(a1)
    , m_str08(static_cast<FixedString_1426a9130&&>(a2))
    , m_str70(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(a3))
    , m_strB0(static_cast<FixedString_1426a90a0&&>(a4))
    , m_unkF8(0)
    , m_unk100(0)
    , m_unk108(0)
    , m_unk110(0)
    , m_unk118(0)
    , m_unk120(0)
{
}
}   // namespace f4m_1426db120

// @f4 0x1426db1a0
// ??0LegalDocument@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426db1b0 {
// A record's move constructor: three strings moved through their (out-of-line) base move constructors, two owned
// buffers handed over, the rest copied. bnet's strings are thin derived types whose inline move constructor forwards
// to the base; that forwarding is what makes cl set up the destination before the source.
// src: reasoned names (Record_1426db1b0, Moved_1426db1b0, Buffer_1426db1b0); the string move constructors are from
// the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x40 / 8]; }; }
template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public: FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {} };
} }
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a90a0 { __int64 data[0x48 / 8]; FixedString_1426a90a0(FixedString_1426a90a0&& other); ~FixedString_1426a90a0(); };
struct Buffer_1426db1b0 { void* begin; void* end;
  Buffer_1426db1b0(Buffer_1426db1b0&& other) : begin(other.begin), end(other.end) { other.begin = 0; other.end = 0; } };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426db1b0 : Base {
  Moved_1426db1b0(Moved_1426db1b0&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426db1b0(T& v) { return static_cast<T&&>(v); }
struct Record_1426db1b0 {
  int id;
  Moved_1426db1b0<FixedString_1426a9130> name;
  bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > tag;
  Moved_1426db1b0<FixedString_1426a90a0> path;
  Buffer_1426db1b0 first;
  bool flag;
  Buffer_1426db1b0 second;
  __int64 extra;
  Record_1426db1b0(Record_1426db1b0&& other);
};
Record_1426db1b0::Record_1426db1b0(Record_1426db1b0&& other)
  : id(other.id), name(move_1426db1b0(other.name)), tag(move_1426db1b0(other.tag)), path(move_1426db1b0(other.path)),
    first(move_1426db1b0(other.first)), flag(other.flag), second(move_1426db1b0(other.second)), extra(other.extra)
{
}
}   // namespace f4m_1426db1b0

// @f4 0x1426db270
// ?CopyStaticToDynamic@?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426db280 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426db280 {
    uint8_t raw[0x128];
};

struct DynArray_1426db280;
extern void std_vector_Reallocate(DynArray_1426db280* self, size_t count);
extern void std_vector_push_back(DynArray_1426db280* self, const Elem_1426db280& val);
extern void bnet_LegalDocument_dtor(Elem_1426db280* elem);

struct DynArray_1426db280 {
    Elem_1426db280* m_first;
    Elem_1426db280* m_last;
    Elem_1426db280* m_end;
    size_t m_inlineSize;
    Elem_1426db280 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426db280::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xdd67c8a60dd67cULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_LegalDocument_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426db280

// @f4 0x1426db7b0
// ?_Reallocate@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426db7c0 {
// std_vector_Reallocate: reserve-like operation on a three-pointer vector.
// src: reasoned from staging obj f4blk_1426d0000_o2.cpp (bnet::HttpRequestSlot vector reserve).
extern "C" {
    extern void* (*impl_Memory_s_allocator)(unsigned long long);
    extern void (*DAT_1465a34c0)(void*);
}

namespace bnet { namespace _impl {
class HttpRequestSlot {
public:
    HttpRequestSlot(HttpRequestSlot&&);
    ~HttpRequestSlot();
    char pad[0x128];
};
}}

namespace std_Uninit_move {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}

struct Vec { char* m0; char* m1; char* m2; };
typedef bnet::_impl::HttpRequestSlot Elem;
typedef std_Uninit_move::StdAllocator<Elem> ElemAlloc;
typedef std::_Wrap_alloc<ElemAlloc> ElemWrap;

extern template Elem* std::_Uninit_move<Elem*, Elem*, ElemAlloc, Elem>(
    Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);

template <class OutIt, class Alloc>
OutIt MoveRange(Elem* first, Elem* last, OutIt dst, Alloc& al, Elem* end, std::_Nonscalar_ptr_iterator_tag tag)
{
    return std::_Uninit_move(first, last, dst, al, end, tag);
}

void std_vector_Reallocate(Vec* v, long long count)
{
    long long bytes = count * 0x128;
    char* p = (char*)impl_Memory_s_allocator(bytes);
    std::_Nonscalar_ptr_iterator_tag tag;
    ElemWrap al;
    try {
        MoveRange((Elem*)v->m0, (Elem*)v->m1, (Elem*)p, al, (Elem*)0, tag);
    } catch (...) {
        DAT_1465a34c0(p);
        throw;
    }
    char* last = v->m1;
    char* first = v->m0;
    long long n = (last - first) / 0x128;
    if (first) {
        if (first != last) {
            Elem* cur = (Elem*)first;
            Elem* end = (Elem*)last;
            do {
                if (cur) cur->~HttpRequestSlot();
                ++cur;
            } while (cur != end);
        }
        DAT_1465a34c0(v->m0);
    }
    v->m2 = (char*)(count * 0x128 + (size_t)p);
    v->m1 = (char*)(p + n * 0x128);
    v->m0 = p;
}

template Elem* MoveRange<Elem*, ElemWrap>(Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1426db7c0

// @f4 0x1426db8a0
// ?_Reserve@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426db8b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426dbca0 {
    char data[0x128];
};
struct Vector_1426dbca0 {
    Element_1426dbca0* first;
    Element_1426dbca0* last;
    Element_1426dbca0* end;
};
size_t std_vector_Grow_to(Vector_1426dbca0* vector, size_t count);
void std_vector_Reallocate(Vector_1426dbca0* vector, size_t capacity);

// Makes room for count more 0x128-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_1426dbca0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xDD67C8A60DD67C - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_1426db8b0

// @f4 0x1426db970
// ?_Xlen@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426db980 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426db980

// @f4 0x1426dba40
// ?construct@?$StdAllocator@VLegalDocument@bnet@@@_impl@bnet@@QEAAXPEAVLegalDocument@3@$$QEAV43@@Z
namespace f4m_1426dba50 {
void bnet_LegalDocument_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_LegalDocument_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426dba50
void impl_StdAllocator_construct(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426dba50

// @f4 0x1426dbab0
// ?push_back@?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVLegalDocument@3@@Z
namespace f4m_1426dbac0 {
struct Item_1426dbb80;
void bnet_LegalDocument_ctor(Item_1426dbb80* dest, const Item_1426dbb80* src);
struct Item_1426dbb80 {
    unsigned __int64 storage[37];
    Item_1426dbb80(const Item_1426dbb80& src) {
        bnet_LegalDocument_ctor(this, &src);
    }
};
class Vec_1426dbb80 {
public:
    void push_back(const Item_1426dbb80& item);
    Item_1426dbb80* first;
    Item_1426dbb80* last;
    Item_1426dbb80* limit;
};
template<class T> static void ConstructAt(T* dest, const T& item) { new (dest) T(item); }
class DynArray_1426db280 {
public:
    void MigrateToDynamic(size_t required);
    void impl_FixedVector_push_back(const Item_1426dbb80& item);
private:
    Vec_1426dbb80 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Item_1426dbb80), __alignof(Item_1426dbb80)>::type slots[5];
};

void DynArray_1426db280::impl_FixedVector_push_back(const Item_1426dbb80& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Item_1426dbb80*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426dbac0

// @f4 0x1426dbb70
// ?push_back@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@QEAAX$$QEAVLegalDocument@bnet@@@Z
namespace f4m_1426dbb80 {
// src: PDB 1.10.155

struct Item_1426dbb80;
void bnet_LegalDocument_ctor(Item_1426dbb80* dst, const Item_1426dbb80* src);
void std_vector_Reserve(void* self, size_t count);

struct Item_1426dbb80 {
    uint8_t unk00[0x128];
    Item_1426dbb80(const Item_1426dbb80& o) { bnet_LegalDocument_ctor(this, &o); }
};

struct Vec_1426dbb80 {
    Item_1426dbb80* _Myfirst;
    Item_1426dbb80* _Mylast;
    Item_1426dbb80* _Myend;

    void construct(Item_1426dbb80* _Ptr, const Item_1426dbb80& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426dbb80(_Val);
    }
    void push_back(const Item_1426dbb80& _Val);
};

void Vec_1426dbb80::push_back(const Item_1426dbb80& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        const Item_1426dbb80& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426dbb80

// @f4 0x1426dbc90
// ?reserve@?$vector@VLegalDocument@bnet@@V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426dbca0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426dbca0 {
    char data[0x128];
};
struct Vector_1426dbca0 {
    Element_1426dbca0* first;
    Element_1426dbca0* last;
    Element_1426dbca0* end;
};
void std_vector_Reallocate(Vector_1426dbca0* vector, size_t count);

// Reserves room for count 0x128-byte elements.
void std_vector_reserve(Vector_1426dbca0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xDD67C8A60DD67C) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426dbca0
