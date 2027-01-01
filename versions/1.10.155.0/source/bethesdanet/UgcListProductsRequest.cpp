#include "f4_common.h"
#include <new>
#include <xutility>
#include <vector>
#include <memory>
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x142634c90
// ??$CopyTo@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142634ca0 {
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
}   // namespace f4m_142634ca0

// @f4 0x142634d40
// ??$Create@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet
namespace f4m_142634d50 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142634d50

// @f4 0x142634d80
// ??$Delete@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet
namespace f4m_142634d90 {
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

// Stand-in for std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char> >, StdAllocator<...> >
// (callee_names): its _Tidy (std_vector_Tidy) is not in the symbol map, so the real <vector> cannot bind it.
struct FixedStringVector_142634d90
{
    ~FixedStringVector_142634d90() { std_vector_Tidy(); }
    bool empty() const { return _Myfirst == _Mylast; }
    void std_vector_clear();       // clear
    void std_vector_Tidy();       // _Tidy

    void* _Myfirst;             // 0x00
    void* _Mylast;              // 0x08
    void* _Myend;               // 0x10
};

// bnet small-buffer vector of FixedString<128> (0xa0-byte elements): heap std::vector + count +
// inline element storage (same layout idea as bnet::_impl::_detail::FixedString).
struct FixedVector_142634d90
{
    ~FixedVector_142634d90() { clear(); }

    void clear()
    {
        if (m_data.empty())
            impl_FixedVector_ClearStaticBuffer();    // destroys the inline elements
        else
            m_data.std_vector_clear();
        m_size = 0;
    }
    void impl_FixedVector_ClearStaticBuffer();

    FixedStringVector_142634d90 m_data;     // 0x00
    size_t m_size;                          // 0x18
    char m_buffer[0xa0];                    // 0x20
};

void impl_Memory_Delete(FixedVector_142634d90* p)
{
    if (p)
    {
        p->~FixedVector_142634d90();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142634d90

// @f4 0x142634dd0
// ??$Deleter@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bne
namespace f4m_142634de0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142634de0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142634de0() { std_vector_Tidy(this); }
};

struct Obj_142634de0
{
    Vector_142634de0 items;
    unsigned __int64 count;
    ~Obj_142634de0();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142634de0* self);

inline Obj_142634de0::~Obj_142634de0()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Deleter(Obj_142634de0* p)
{
    if (p)
    {
        p->~Obj_142634de0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142634de0

// @f4 0x142634e20
// ??$New@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@@
namespace f4m_142634e30 {
// The allocation hook this code uses.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;

// The header of a 0x520-byte block; it starts out cleared.
struct LargeBlock {
    LargeBlock() : unk00(0), unk08(0), unk10(0), unk18(0) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Allocates a 0x520-byte block from the hook and clears its header.
LargeBlock* impl_Memory_New() {
    return new (impl_Memory_s_allocator(0x520)) LargeBlock;
}
}   // namespace f4m_142634e30

// @f4 0x142634e90
// ??$PlacementNew@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@Memory@_impl@bnet@@SAPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@12@PEAX$$QEAV312@@Z
namespace f4m_142634ea0 {
class Object_142634ea0;
void detail_FixedString_ctor(Object_142634ea0* self);

class Object_142634ea0
{
public:
    Object_142634ea0() { detail_FixedString_ctor(this); }
};

Object_142634ea0* impl_Memory_PlacementNew(void* memory, void* unused)
{
    return new (memory) Object_142634ea0;
}
}   // namespace f4m_142634ea0

// @f4 0x142634ed0
// ??$SetData@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@
namespace f4m_142634ee0 {
struct MovePair_142634ee0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142634ee0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142634ee0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142634ee0 pair;

    void bnet_Callback_SetData(MovePair_142634ee0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142634ee0::bnet_Callback_SetData(MovePair_142634ee0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142634ee0

// @f4 0x142634f20
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAll
namespace f4m_142634f30 {
namespace bnet {

class BaseTarget_142634f30 {};
class DerivedSource_142634f30 : public BaseTarget_142634f30 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142634f30> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142634f30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142634f30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142634f30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142634f30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142634f30>(static_cast<bnet::BaseTarget_142634f30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142634f30

// @f4 0x142634f50
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAll
namespace f4m_142634f60 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142634f60

// @f4 0x142635140
// ??$_Fn@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@23@V423@@_Alloc_construct@std@@SAXHAEA
namespace f4m_142635150 {
class Object_142635150;
void detail_FixedString_ctor(Object_142635150* self, void* arg);

class Object_142635150
{
public:
    Object_142635150(void* arg) { detail_FixedString_ctor(this, arg); }
};

void std_Alloc_construct_Fn(void* unused0, void* unused1, Object_142635150* where, void* arg)
{
    ::new (where) Object_142635150(arg);
}
}   // namespace f4m_142635150

// @f4 0x1426353c0
// ??$_Umove@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00
namespace f4m_1426353d0 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426353d0

// @f4 0x142635400
// ??$_Uninit_def_fill_n@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KV?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAXP
namespace f4m_142635410 {
extern "C" void std_Wrap_alloc_destroy(void*, void*);

struct Buffer_142635410
{
    void* first;
    void* last;
    void* end;
    Buffer_142635410() : first(0), last(0), end(0) {}
    ~Buffer_142635410();
};

struct String_142635410
{
    Buffer_142635410 buffer;
    void* extra;
    char flags;
    char storage[0x7f];
    String_142635410() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator_142635410
{
    void construct(String_142635410* p) { ::new ((void*)p) String_142635410(); }
    void destroy(String_142635410* p) { std_Wrap_alloc_destroy(this, p); }
};

void std_Uninit_def_fill_n(String_142635410* first, unsigned __int64 count, Allocator_142635410& allocator)
{
    String_142635410* next = first;
    try
    {
        for (; 0 < count; --count, ++first)
            allocator.construct(first);
    }
    catch (...)
    {
        for (; next != first; ++next)
            allocator.destroy(next);
        throw;
    }
}
}   // namespace f4m_142635410

// @f4 0x142635460
// ??$_Uninit_move@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAPE
namespace f4m_142635470 {
// src: PDB 1.10.155

struct Elem_142635470 {
    uint8_t unk00[0xa0];
    __forceinline Elem_142635470(Elem_142635470& o);
    ~Elem_142635470();
};
void detail_FixedString_ctor(Elem_142635470* dst, Elem_142635470* src);
inline Elem_142635470::Elem_142635470(Elem_142635470& o) { detail_FixedString_ctor(this, &o); }

struct Alloc_142635470 {
    // src: rollback invokes the allocator with the element slot.
    void destroy_FUN_14258af10(Elem_142635470* p);
};

Elem_142635470* UninitMove_142635470(Elem_142635470* _First, Elem_142635470* _Last, Elem_142635470* _Dest, Alloc_142635470& _Al) {
    Elem_142635470* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_142635470(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy_FUN_14258af10(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_142635470

// @f4 0x1426354d0
// ??$_Uninitialized_default_fill_n@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl
namespace f4m_1426354e0 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1426354e0

// @f4 0x1426354f0
// ??$_Uninitialized_move@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bne
namespace f4m_142635500 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142635500 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142635500 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142635500 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142635500

// @f4 0x142635560
// ??$construct@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@
namespace f4m_142635570 {
// src: PC_PDB_2019 0x142635570 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142635570

// @f4 0x142635590
// ??$construct@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$allocator_traits@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@b
namespace f4m_1426355a0 {
// src: placeholder name std_allocator_traits_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void std_allocator_traits_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426355a0

// @f4 0x142635620
// ??$str@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_142635630 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct impl_FixedString_dtor
{
    impl_FixedString_dtor() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~impl_FixedString_dtor();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef impl_FixedString_dtor String_1426500f0;

class Object_1426500f0
{
public:
    String_1426500f0 bnet_JsonSubString_str() const;
    void bnet_JsonSubString_CopyTo(String_1426500f0& out) const;
};

String_1426500f0 Object_1426500f0::bnet_JsonSubString_str() const
{
    String_1426500f0 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_142635630

// @f4 0x142635670
// ??$transform@PEAVJsonSubString@bnet@@PEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@V<lambda_1223f4f8e2d959026120d86c5f9d0e68>@@@std@@YAPEAV?$FixedString@$0IA@$00$00V?$StdAllocato
namespace f4m_142635680 {
struct Tag {};

void* std_Transform(void*, void*, void*);

void* std_transform(void* a, void* b, void* c, Tag)
{
    if (a != b) {
        return std_Transform(a, b, c);
    }
    return c;
}
}   // namespace f4m_142635680

// @f4 0x142635690
// ??0?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426356a0 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426356a0

// @f4 0x1426356b0
// ??0?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426356c0 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426356c0

// @f4 0x142635760
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bn
namespace f4m_142635770 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142635770;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142635770* self, size_t cap);
void std_vector_push_back(SmallVec_142635770* self, const char* const* val);

struct SmallVec_142635770 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142635770 {
    uint8_t unk00[0x18];
    ~CbSlot_142635770();
};

struct CbBase_142635770 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142635770 Clone() const;
};

struct Member215d8_142635770;
void impl_JsonBuilder_ctor(Member215d8_142635770* self);
struct Member215d8_142635770 {
    uint8_t unk00[0x1070];
    Member215d8_142635770() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142635770();
};

struct HttpRequestBase_142635770;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142635770* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142635770 {
    virtual ~HttpRequestBase_142635770();
    uint8_t unk08[0x1158];
    SmallVec_142635770 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142635770(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142635e10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142635770 {
public:
    Member215d8_142635770 m_215d8;
    CbSlot_142635770 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142635770& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 8, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142635770& cb, bool a7)
    : HttpRequestBase_142635770(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142635e10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142635770

// @f4 0x142635890
// ??0ListProductsRequest@Ugc@bnet@@QEAA@AEBVGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedStr
namespace f4m_1426358a0 {
struct Request;

void bnet_BaseHttpRequest_AddBNETKey(Request* request);
void bnet_HttpRequest_ctor(Request* request, int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post);
void bnet_BaseHttpRequest_AddFingerprint(Request* request);

// src: RTTI ListProductsRequest
extern void* DAT_143055c38[];

// A bnet web request.  src: reasoned name
struct Request {
    void** vtable;
    Request(int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post)
    {
        bnet_HttpRequest_ctor(this, method, client, path, flags, callback, post);
    }
    ~Request();
};

// src: RTTI ListProductsRequest
struct ListProductsHead : Request {
    ListProductsHead(void* client, void* callback)
        : Request(6, client, "/ugc-static/list/products", 0, callback, false)
    {
        vtable = DAT_143055c38;
    }
};

// src: RTTI ListProductsRequest
struct ListProductsRequest : Request {
    ListProductsRequest(void* client, void* callback);
};

ListProductsRequest::ListProductsRequest(void* client, void* callback)
    : Request(6, client, "/ugc-static/list/products", 0, callback, false)
{
    vtable = DAT_143055c38;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}
}   // namespace f4m_1426358a0

// @f4 0x142635900
// ??1?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA@X
namespace f4m_142635910 {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142635910
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142635910() { std_vector_Tidy(this); }
};

struct Obj_142635910
{
    Vector_142635910 items;
    unsigned __int64 count;
    ~Obj_142635910();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142635910* self);

Obj_142635910::~Obj_142635910()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}
}   // namespace f4m_142635910

// @f4 0x142635940
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bn
namespace f4m_142635950 {
struct Member_142635950 {
    ~Member_142635950();   // 0x14260c2a0
};

struct Base_142635950 {
    virtual ~Base_142635950();   // 0x14260c030
};

struct HttpRequest_142635950 : public Base_142635950 {
    char unk08[0x215d0];
    Member_142635950 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142635950();
};

// src: PDB 1.10.155
HttpRequest_142635950::~HttpRequest_142635950() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142635950

// @f4 0x1426359a0
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet
namespace f4m_1426359b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426359b0

// @f4 0x1426359e0
// ??1?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl
namespace f4m_1426359f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426359f0

// @f4 0x142635a20
// ??1ListProductsRequest@Ugc@bnet@@UEAA@XZ
namespace f4m_142635a30 {
struct Member_142635a30 {
    ~Member_142635a30();   // 0x14260c2a0
};

struct Base_142635a30 {
    virtual ~Base_142635a30();   // 0x14260c030
};

struct HttpRequest_142635a30 : public Base_142635a30 {
    char unk08[0x215d0];
    Member_142635a30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142635a30();
};

// src: PDB 1.10.155
HttpRequest_142635a30::~HttpRequest_142635a30() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142635a30

// @f4 0x142635a80
// ??4?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142635a90 {
struct SmallBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineData[1];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        end = begin;
    }

    SmallBuffer* impl_FixedString_op_assign(SmallBuffer& source);
};

void std_vector_op_assign(SmallBuffer* destination, SmallBuffer* source);
void detail_FixedString_Append(SmallBuffer* destination, const char* data, size_t size);

SmallBuffer* SmallBuffer::impl_FixedString_op_assign(SmallBuffer& source)
{
    Clear();
    if (source.limit - source.begin != 0)
    {
        std_vector_op_assign(this, &source);
        size = source.size;
    }
    else
    {
        detail_FixedString_Append(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace f4m_142635a90

// @f4 0x142635af0
// ??4?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142635b00 {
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
}   // namespace f4m_142635b00

// @f4 0x142635b60
// ??4?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl
namespace f4m_142635b70 {
struct CallbackOwnedPointer142635b70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142635b70* MoveCallbackOwnedPointer_142635b70(CallbackOwnedPointer142635b70* destination, CallbackOwnedPointer142635b70* source)
{
    const CallbackOwnedPointer142635b70::Release sourceRelease = source->release;
    const CallbackOwnedPointer142635b70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142635b70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142635b70

// @f4 0x142635ca0
// ??_G?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAAP
namespace f4m_142635cb0 {
extern void impl_FixedVector_ClearStaticBuffer(void*);
extern void std_vector_clear(void*);
extern void std_vector_Tidy(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            impl_FixedVector_ClearStaticBuffer(this);
        } else {
            std_vector_clear(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142635ca0(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142635cb0

// @f4 0x142635d00
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@b
namespace f4m_142635d10 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142635d10 {
    ~Member_142635d10();   // 0x14260c2a0
};

struct Base_142635d10 {
    virtual ~Base_142635d10();   // 0x14260c030
};

struct HttpRequest_142635d10 : public Base_142635d10 {
    char unk08[0x215d0];
    Member_142635d10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142635d10() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142635d10(HttpRequest_142635d10* p, unsigned int flags) {
    p->HttpRequest_142635d10::~HttpRequest_142635d10();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142635d10

// @f4 0x142635d80
// ??_GListProductsRequest@Ugc@bnet@@UEAAPEAXI@Z
namespace f4m_142635d90 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142635d90 {
    ~Member_142635d90();   // 0x14260c2a0
};

struct Base_142635d90 {
    virtual ~Base_142635d90();   // 0x14260c030
};

struct HttpRequest_142635d90 : public Base_142635d90 {
    char unk08[0x215d0];
    Member_142635d90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142635d90() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142635d90(HttpRequest_142635d90* p, unsigned int flags) {
    p->HttpRequest_142635d90::~HttpRequest_142635d90();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142635d90

// @f4 0x142636640
// ?_Reallocate@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_142636650 {
// src: reasoned name (STL vector reallocation instantiated for the engine's block allocator)
//
// The engine's block allocate/free pair, held in global function pointers.
extern "C" void* (*impl_Memory_s_allocator)(size_t size);
extern "C" void (*DAT_1465a34c0)(void* memory);

// The stateless block allocator this array is instantiated with.
class BlockAllocator
{
};

// The 1-byte pointer-category tag the move helper dispatches on.
struct NonscalarTag
{
};

// Out-of-line move-construct loop: (first, last, dest, allocator, value type, tag).
extern void* std_Uninit_move(void* first, void* last, void* dest,
                           BlockAllocator& allocator, void* valueType, BlockAllocator tag);

// One element: a block-backed array in its first 0x18 bytes plus inline payload.
struct Item
{
    void* begin;
    void* end;
    void* cap;
    char storage[0x88];

    ~Item()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

// Destroy the elements of [first, last).
inline void destroyItems(Item* first, Item* last)
{
    for (; first != last; ++first)
        if (first)
            first->~Item();
}

// An array of items, with the allocator as an empty base.
struct ItemArray : public BlockAllocator
{
    Item* first;
    Item* last;
    Item* end;

    BlockAllocator& getAllocator() { return *this; }

    // Move-construct the live elements into a raw block.
    Item* moveItems(Item* from, Item* to, Item* dest)
    {
        BlockAllocator allocator(getAllocator());
        return (Item*)std_Uninit_move(from, to, dest, allocator, 0, allocator);
    }

    void reallocate(size_t count);
};

void ItemArray::reallocate(size_t count)
{
    Item* block = (Item*)impl_Memory_s_allocator(count * sizeof(Item));

    try {
        moveItems(this->first, this->last, block);
    }
    catch (...) {
        DAT_1465a34c0(block);
        throw;
    }

    size_t size = (size_t)(this->last - this->first);
    if (this->first) {
        destroyItems(this->first, this->last);
        DAT_1465a34c0(this->first);
    }

    this->end = block + count;
    this->last = block + size;
    this->first = block;
}
}   // namespace f4m_142636650

// @f4 0x142636750
// ?_Reserve@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_142636760 {
namespace std
{
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

struct ReservedElement160 {
    char data[160];
};

class ReservedElementVector;
size_t std_vector_Grow_to(const ReservedElementVector* vector, size_t count); // _Grow_to
void std_vector_Reallocate(ReservedElementVector* vector, size_t count);         // _Reallocate

class ReservedElementVector
{
public:
    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(ReservedElement160); }
    size_t UnusedCapacity() const { return end - last; }

    void Reserve(size_t count);

    ReservedElement160* first;
    ReservedElement160* last;
    ReservedElement160* end;
};

// src: reasoned name (std::vector<T>::_Reserve for a 160-byte element; STRING "vector<T> too long")
void ReservedElementVector::Reserve(size_t count)
{
    if (UnusedCapacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(this, std_vector_Grow_to(this, size() + count));
    }
}
}   // namespace f4m_142636760

// @f4 0x142636820
// ?_Xlen@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBAXXZ
namespace f4m_142636830 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142636830

// @f4 0x1426368f0
// ?clear@?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QE
namespace f4m_142636900 {
void impl_FixedVector_ClearStaticBuffer();
void std_vector_clear(void* a1);

void impl_FixedVector_clear(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142636900

// @f4 0x142636930
// ?construct@?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@QEAAXPEAV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@23@$$QEAV423@@Z
namespace f4m_142636940 {
// src: placeholder name impl_StdAllocator_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142636940

// @f4 0x142636aa0
// ?push_back@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX$$QEAV?$Fix
namespace f4m_142636ab0 {
namespace bnet {
namespace _impl {
template <class T>
class StdAllocator {
};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char buf[0xa0];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

class ReservedElementVector {
public:
    void Reserve(size_t count);
};

struct FixedStringVector {
    FixedString128* first;
    FixedString128* last;
    FixedString128* end;

    bool Inside(const FixedString128* p) const { return p < last && first <= p; }
    void Construct(FixedString128* p, FixedString128&& v) { ::new ((void*)p) FixedString128(static_cast<FixedString128&&>(v)); }

    void std_vector_push_back_2(FixedString128&& v);
};

void FixedStringVector::std_vector_push_back_2(FixedString128&& v)
{
    if (Inside(&v)) {
        size_t idx = &v - first;
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(first[idx]));
        ++last;
    } else {
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(v));
        ++last;
    }
}
}   // namespace f4m_142636ab0

// @f4 0x142636b70
// ?reserve@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_142636b80 {
struct _142636b80_Item {
    uint8_t data[0xa0];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);


struct _142636b80_Vec {
    _142636b80_Item* first;
    _142636b80_Item* last;
    _142636b80_Item* end;

    // src: reasoned name
    void Reserve_142636b80(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _142636b80_Vec::Reserve_142636b80(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x199999999999999ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, n);
    }
}
}   // namespace f4m_142636b80

// @f4 0x142636bd0
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@
namespace f4m_142636be0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142636be0

// @f4 0x142636c10
// ?reset@?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_
namespace f4m_142636c20 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142636c20

// @f4 0x142636c50
// ?resize@?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@Q
namespace f4m_142636c60 {
namespace bnet
{
namespace _impl
{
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
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString128
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];
};
}

typedef std::vector<bnet::FixedString128, bnet::_impl::StdAllocator<bnet::FixedString128> > StringVec;

struct DynArray_1426361d0 : StringVec
{
    void MigrateToDynamic(unsigned __int64 count);
    void std_vector_resize(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString128Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];

    FixedString128Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector8 : DynArray_1426361d0
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1280];

    void impl_FixedVector_resize(size_t _Newsize);
};

void FixedStringVector8::impl_FixedVector_resize(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 8)
        {
            MigrateToDynamic(_Newsize);
            std_vector_resize(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString128Slot*)m_buffer)[i]) FixedString128Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString128Slot*)m_buffer)[i].~FixedString128Slot();
    }
    m_size = _Newsize;
}
}   // namespace f4m_142636c60

// @f4 0x142636dc0
// ?resize@?$vector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_142636dd0 {
struct NonscalarPtrIteratorTag {};

struct AllocWrap {
    char unused;
};

struct FixedVectorImpl {
    char* first;
    char* last;
    char* allocatedEnd;

    unsigned __int64 size() const { return (last - first) / 0xa0; }
};

extern "C" {
void std_vector_Tidy(FixedVectorImpl* self);
void std_vector_clear(FixedVectorImpl* self);
char* std_Move(char* first, char* last, char* dest, NonscalarPtrIteratorTag tag);
void std_vector_Destroy(FixedVectorImpl* self, char* first, char* last);
void std_vector_Reserve(FixedVectorImpl* self, unsigned __int64 extra);
void std_Uninit_def_fill_n(char* dest, unsigned __int64 count, AllocWrap* alloc, char* value, NonscalarPtrIteratorTag tag);
}

static inline void UninitDefFillN(char* first, unsigned __int64 count, char* val, AllocWrap& alloc)
{
    NonscalarPtrIteratorTag tag;
    std_Uninit_def_fill_n(first, count, &alloc, val, tag);
}

// src: reasoned (std::vector resize with 0xa0-byte element stride and _Tidy std_vector_Tidy on unwind)
void std_vector_resize(FixedVectorImpl* self, unsigned __int64 newSize)
{
    unsigned __int64 curSize = self->size();

    if (newSize < curSize) {
        char* newLast = self->first + 0xa0 * newSize;
        if (newLast == self->first) {
            std_vector_clear(self);
        } else if (newLast != self->last) {
            NonscalarPtrIteratorTag tag;
            char* result = std_Move(self->last, self->last, newLast, tag);
            std_vector_Destroy(self, result, self->last);
            self->last = result;
        }
    } else if (curSize < newSize) {
        std_vector_Reserve(self, newSize - curSize);
        AllocWrap alloc;
        try {
            UninitDefFillN(self->last, newSize - self->size(), nullptr, alloc);
        } catch (...) {
            std_vector_Tidy(self);
            throw;
        }
        self->last = self->last + 0xa0 * (newSize - self->size());
    }
}
}   // namespace f4m_142636dd0
