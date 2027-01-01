#include "f4_common.h"
#include <new>
#include <stdexcept>
#include <vector>
#include <memory>
#include <stdint.h>
#include <utility>
#include <type_traits>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <intrin.h>

// @f4 0x142630f20
// ??$CopyTo@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142630f30 {
// A borrowed run of characters.
struct EscapedStringView {
    const char* data;
    size_t length;
};

size_t impl_StringUtil_UTF16toUTF8(const char* sequence, size_t length, void* out);
char bnet_JsonSubString_GetSpecialChar(char escape);
void detail_FixedString_Append(void* out, const char* chars, size_t count);

// src: reasoned name (copies text into out, resolving backslash escapes; \u sequences decode as six characters)
void UnescapeString(const EscapedStringView* text, void* out)
{
    const char* cur = text->data;
    const char* end = cur + text->length;
    bool escaped = false;
    for (; cur != end; ++cur) {
        char ch;
        if (escaped) {
            if (*cur == 'u') {
                size_t consumed = impl_StringUtil_UTF16toUTF8(cur - 1, 6, out);
                cur += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(*cur);
        } else {
            if (*cur == '\\') {
                escaped = true;
                continue;
            }
            ch = *cur;
        }
        detail_FixedString_Append(out, &ch, 1);
    }
}
}   // namespace f4m_142630f30

// @f4 0x142630fd0
// ??$Create@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bn
namespace f4m_142630fe0 {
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
}   // namespace f4m_142630fe0

// @f4 0x142631010
// ??$Delete@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bn
namespace f4m_142631020 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142631070
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142631070() { std_vector_Tidy(this); }
};

struct Obj_142631070
{
    Vector_142631070 items;
    unsigned __int64 count;
    ~Obj_142631070();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142631070* self);

inline Obj_142631070::~Obj_142631070()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Delete(Obj_142631070* p)
{
    if (p)
    {
        p->~Obj_142631070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142631020

// @f4 0x142631060
// ??$Deleter@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@b
namespace f4m_142631070 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_142631070
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_142631070() { std_vector_Tidy(this); }
};

struct Obj_142631070
{
    Vector_142631070 items;
    unsigned __int64 count;
    ~Obj_142631070();
};

void impl_FixedVector_ClearStaticBuffer(Obj_142631070* self);

inline Obj_142631070::~Obj_142631070()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Deleter(Obj_142631070* p)
{
    if (p)
    {
        p->~Obj_142631070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142631070

// @f4 0x1426310b0
// ??$GetSubStringArray@V?$FixedVector@VJsonSubString@bnet@@$0BA@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@VJsonSubString
namespace f4m_1426310c0 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ShortResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[16];
  void std_vector_Reallocate(size_t capacity);
  void std_vector_Reserve(size_t additional);
  void impl_FixedVector_CopyStaticToDynamic(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 16) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 16) {
        impl_FixedVector_CopyStaticToDynamic(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray(const ResponseNode *root, const char *key,
                  ShortResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_1426310c0

// @f4 0x1426312c0
// ??$New@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@
namespace f4m_1426312d0 {
struct BufferBlock
{
    void* owner;
    BufferBlock* next;
    uint8_t* readPosition;
    uint8_t* writePosition;
    uint8_t storage[0x400];

    BufferBlock() : owner(0), next(0), readPosition(0), writePosition(0) {}
};

extern void* (*impl_Memory_s_allocator)(size_t bytes);

BufferBlock* impl_Memory_New()
{
    void* storage = impl_Memory_s_allocator(sizeof(BufferBlock));
    return storage ? new (storage) BufferBlock : 0;
}
}   // namespace f4m_1426312d0

// @f4 0x142631330
// ??$PlacementNew@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@Memory@_impl@bnet@@SAPEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@12@PEAX$$QEAV312@@Z
namespace f4m_142631340 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is detail_FixedString_ctor.
struct FixedString32_142631340;

FixedString32_142631340* detail_FixedString_ctor(FixedString32_142631340* a_this, FixedString32_142631340& a_source);

struct FixedString32_142631340 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32_142631340(FixedString32_142631340&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString32_142631340* impl_Memory_PlacementNew(void* a_memory, FixedString32_142631340&& a_source)
{
    return new (a_memory) FixedString32_142631340(static_cast<FixedString32_142631340&&>(a_source));
}
}   // namespace f4m_142631340

// @f4 0x142631370
// ??$SetData@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@
namespace f4m_142631380 {
struct MovePair_142631380 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142631380& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142631380 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142631380 pair;

    void bnet_Callback_SetData(MovePair_142631380* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142631380::bnet_Callback_SetData(MovePair_142631380* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142631380

// @f4 0x1426313c0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdA
namespace f4m_1426313d0 {
namespace bnet {

class BaseTarget_1426313d0 {};
class DerivedSource_1426313d0 : public BaseTarget_1426313d0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426313d0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426313d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426313d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426313d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426313d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426313d0>(static_cast<bnet::BaseTarget_1426313d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426313d0

// @f4 0x1426313f0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdA
namespace f4m_142631400 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142631400

// @f4 0x1426315e0
// ??$_Fn@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@23@V423@@_Alloc_construct@std@@SAXHAEA
namespace f4m_1426315f0 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is detail_FixedString_ctor.
struct FixedString32_142631340;

FixedString32_142631340* detail_FixedString_ctor(FixedString32_142631340* a_this, FixedString32_142631340& a_source);

struct FixedString32_142631340 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32_142631340(FixedString32_142631340&& a_source) { detail_FixedString_ctor(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_1426315f0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn(std::_Wrap_int, StringAllocator_1426315f0&, FixedString32_142631340* a_where, FixedString32_142631340&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString32_142631340(std::forward<FixedString32_142631340>(a_value));
}
}   // namespace f4m_1426315f0

// @f4 0x142631700
// ??$_Umove@PEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00
namespace f4m_142631710 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142631710

// @f4 0x142631740
// ??$_Uninit_def_fill_n@PEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KV?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAXP
namespace f4m_142631750 {
void std_Wrap_alloc_destroy(void*, uint64_t*);

void std_Uninit_def_fill_n(uint64_t* first, uint64_t count, void* alloc)
{
    uint64_t* last = first;
    try
    {
        for (; 0 < count; first = first + 8, --count)
        {
            if (first != 0)
            {
                *first = 0;
                first[1] = 0;
                first[2] = 0;
                first[3] = 0;
                *(uint8_t*)(first + 4) = 0;
                *(first + 1) = *first;
            }
        }
    }
    catch (...)
    {
        for (; last != first; last = last + 8)
        {
            std_Wrap_alloc_destroy(alloc, last);
        }
        throw;
    }
}
}   // namespace f4m_142631750

// @f4 0x1426317a0
// ??$_Uninit_move@PEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAPE
namespace f4m_1426317b0 {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: names from shared map: bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char>> move ctor; reasoned: std_Uninit_move
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
} }
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > Str;
void std_Wrap_alloc_destroy(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new ((void*)where) Str(static_cast<Str&&>(v)); }

Str* std_Uninit_move(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426317b0

// @f4 0x142631800
// ??$_Uninitialized_default_fill_n@PEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl
namespace f4m_142631810 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_142631810

// @f4 0x142631820
// ??$_Uninitialized_move@PEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bne
namespace f4m_142631830 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142631830 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142631830 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142631830 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142631830

// @f4 0x142631890
// ??$construct@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@
namespace f4m_1426318a0 {
class Value_FUN_14261ae50
{
public:
    Value_FUN_14261ae50(const Value_FUN_14261ae50& other);
    char data[0x40];
};

class Allocator_1426318a0
{
public:
    void std_Wrap_alloc_construct(Value_FUN_14261ae50* p, const Value_FUN_14261ae50& v);
};

void Allocator_1426318a0::std_Wrap_alloc_construct(Value_FUN_14261ae50* p, const Value_FUN_14261ae50& v)
{
    ::new (p) Value_FUN_14261ae50(v);
}
}   // namespace f4m_1426318a0

// @f4 0x1426318c0
// ??$construct@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$allocator_traits@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@b
namespace f4m_1426318d0 {
namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};
namespace _detail {
template <typename CharT, int N, int A, int B, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
};
}
}
}

void std_allocator_traits_construct(void*, bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >* dest,
                   bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& src) {
    ::new (static_cast<void*>(dest)) bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(src));
}
}   // namespace f4m_1426318d0

// @f4 0x142631960
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@
namespace f4m_142631970 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142631970;
void impl_FixedVector_CopyStaticToDynamic_2(SmallVec_142631970* self, size_t cap);
void std_vector_push_back(SmallVec_142631970* self, const char* const* val);

struct SmallVec_142631970 {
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
                impl_FixedVector_CopyStaticToDynamic_2(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142631970 {
    uint8_t unk00[0x18];
    ~CbSlot_142631970();
};

struct CbBase_142631970 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142631970 Clone() const;
};

struct Member215d8_142631970;
void impl_JsonBuilder_ctor(Member215d8_142631970* self);
struct Member215d8_142631970 {
    uint8_t unk00[0x1070];
    Member215d8_142631970() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142631970();
};

struct HttpRequestBase_142631970;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142631970* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142631970 {
    virtual ~HttpRequestBase_142631970();
    uint8_t unk08[0x1158];
    SmallVec_142631970 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142631970(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142632090 { void AddUserAgentHeader(const void* globalInfo); };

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
class HttpRequest : public HttpRequestBase_142631970 {
public:
    Member215d8_142631970 m_215d8;
    CbSlot_142631970 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142631970& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142631970& cb, bool a7)
    : HttpRequestBase_142631970(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142632090*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142631970

// @f4 0x142631b60
// ??1?$FixedVector@VJsonSubString@bnet@@$0BA@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142631b70 {
// impl_FixedVector_dtor: releases a buffer-backed vector: empties it, resets its counter and frees its
// storage through the installed free callback.

extern void (*DAT_1465a34c0)(void* a_block);

struct CallbackVector
{
    void impl_FixedVector_dtor();

    char* begin;
    char* end;
    char* capacityEnd;
    unsigned long long counter;
};

void CallbackVector::impl_FixedVector_dtor()
{
    char* first = begin;
    if (first != end) {
        end = first;
    }
    counter = 0;
    if (first) {
        DAT_1465a34c0(first);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_142631b70

// @f4 0x142631bb0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@
namespace f4m_142631bc0 {
struct Member_142631bc0 {
    ~Member_142631bc0();   // 0x14260c2a0
};

struct Base_142631bc0 {
    virtual ~Base_142631bc0();   // 0x14260c030
};

struct HttpRequest_142631bc0 : public Base_142631bc0 {
    char unk08[0x215d0];
    Member_142631bc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142631bc0();
};

// src: PDB 1.10.155
HttpRequest_142631bc0::~HttpRequest_142631bc0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142631bc0

// @f4 0x142631c10
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bn
namespace f4m_142631c20 {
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
}   // namespace f4m_142631c20

// @f4 0x142631c50
// ??1?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_im
namespace f4m_142631c60 {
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
}   // namespace f4m_142631c60

// @f4 0x142631c90
// ??1UgcListDlcRequest@bnet@@UEAA@XZ
namespace f4m_142631ca0 {
struct Member_142631ca0 {
    ~Member_142631ca0();   // 0x14260c2a0
};

struct Base_142631ca0 {
    virtual ~Base_142631ca0();   // 0x14260c030
};

struct HttpRequest_142631ca0 : public Base_142631ca0 {
    char unk08[0x215d0];
    Member_142631ca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142631ca0();
};

// src: PDB 1.10.155
HttpRequest_142631ca0::~HttpRequest_142631ca0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142631ca0

// @f4 0x142631cf0
// ??4?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142631d00 {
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

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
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
}   // namespace f4m_142631d00

// @f4 0x142631d60
// ??4?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142631d70 {
struct InlineBuffer;

void std_vector_op_assign(InlineBuffer* destination, InlineBuffer* source);
void detail_FixedString_Append(InlineBuffer* destination, const char* data, size_t size);

struct InlineBuffer
{
    char* allocationBegin;
    char* cursor;
    char* allocationEnd;
    size_t size;
    char inlineData[32];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        cursor = allocationBegin;
    }

    InlineBuffer* detail_FixedString_op_assign(InlineBuffer& source);
};

InlineBuffer* InlineBuffer::detail_FixedString_op_assign(InlineBuffer& source)
{
    Clear();
    if (source.allocationEnd - source.allocationBegin != 0)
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
}   // namespace f4m_142631d70

// @f4 0x142631dd0
// ??4?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_im
namespace f4m_142631de0 {
struct ManagedCallbackValue {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
ManagedCallbackValue* TransferManagedCallbackValue(ManagedCallbackValue* destination, ManagedCallbackValue* source)
{
    const ManagedCallbackValue::Release sourceRelease = source->release;
    const ManagedCallbackValue::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const ManagedCallbackValue::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142631de0

// @f4 0x142631f20
// ??_G?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEA
namespace f4m_142631f30 {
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

void* FUN_142631f20(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142631f30

// @f4 0x142631f80
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl
namespace f4m_142631f90 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142631f90 {
    ~Member_142631f90();   // 0x14260c2a0
};

struct Base_142631f90 {
    virtual ~Base_142631f90();   // 0x14260c030
};

struct HttpRequest_142631f90 : public Base_142631f90 {
    char unk08[0x215d0];
    Member_142631f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142631f90() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142631f90(HttpRequest_142631f90* p, unsigned int flags) {
    p->HttpRequest_142631f90::~HttpRequest_142631f90();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142631f90

// @f4 0x142632000
// ??_GUgcListDlcRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142632010 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142632010 {
    ~Member_142632010();   // 0x14260c2a0
};

struct Base_142632010 {
    virtual ~Base_142632010();   // 0x14260c030
};

struct HttpRequest_142632010 : public Base_142632010 {
    char unk08[0x215d0];
    Member_142632010 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142632010() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142632010(HttpRequest_142632010* p, unsigned int flags) {
    p->HttpRequest_142632010::~HttpRequest_142632010();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142632010

// @f4 0x1426323c0
// ?BuildUrl@?A0x113c8786@bnet@@YA?AVUrl@2@AEBVGlobalInfo@2@@Z
namespace f4m_1426323d0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListDlcFile
{
// src: PDB 1.10.155 0x1426323d0
Url BuildUrl(const GlobalInfo& info)
{
    Url url("/ugc-static/list/dlc/");
    bnet_Url_AppendPath(&url, bnet_GlobalInfo_GetProduct(info));
    return url;
}
}
}
}   // namespace f4m_1426323d0

// @f4 0x142632430
// ?CopyStaticToDynamic@?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23
namespace f4m_142632440 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_142632440 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x28];
};

struct DynArray_142632440;
extern void std_vector_Reallocate_2(DynArray_142632440* self, size_t count);
extern void std_vector_push_back_2(DynArray_142632440* self, const Elem_142632440& val);

struct DynArray_142632440 {
    Elem_142632440* m_first;
    Elem_142632440* m_last;
    Elem_142632440* m_end;
    size_t m_inlineSize;
    Elem_142632440 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142632440::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_2(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_142632440

// @f4 0x142632980
// ?_Reallocate@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_142632990 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}

// The packet's move helper calls the fixed string constructor with 32 inline chars.
typedef bnet::_impl::FixedString<32,true,true,bnet::_impl::StdAllocator<char> > Element;
static_assert(sizeof(Element) == 64, "string stride");
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin,end,out,alloc,nullptr,tag);
}
struct Vector_142632990 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_2(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142632990::std_vector_Reallocate_2(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_142632990

// @f4 0x142632a60
// ?_Reserve@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_142632a70 {
extern "C" void std_vector_Reallocate_2(void* vec, uint64_t newCap);

struct _142632a70_Elem { uint8_t bytes[64]; };

struct _VectorBuffer_142632a70 {
    _142632a70_Elem* first;
    _142632a70_Elem* last;
    _142632a70_Elem* end;

    void ReserveCapacity_142632a70(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_142632a70::ReserveCapacity_142632a70(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3ffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate_2(this, cap);
    }
}
}   // namespace f4m_142632a70

// @f4 0x142632b00
// ?_Xlen@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBAXXZ
namespace f4m_142632b10 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142632b10

// @f4 0x142632b40
// ?append@?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142632b50 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_142632b50

// @f4 0x142632be0
// ?construct@?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@QEAAXPEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@23@$$QEAV423@@Z
namespace f4m_142632bf0 {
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
}   // namespace f4m_142632bf0

// @f4 0x142632d40
// ?push_back@?$FixedVector@VJsonSubString@bnet@@$0BA@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBVJsonSubString@3@@Z
namespace f4m_142632d50 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_3(void* vector, const PairItem* item);

// A vector that keeps up to 16 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector16 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[16];

    void impl_FixedVector_CopyStaticToDynamic(size_t needed);
    void impl_FixedVector_push_back(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector16::impl_FixedVector_push_back(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 16) {
            impl_FixedVector_CopyStaticToDynamic(needed);
            std_vector_push_back_3(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_3(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_142632d50

// @f4 0x142632dc0
// ?push_back@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX$$QEAV?$Fix
namespace f4m_142632dd0 {
struct Elem_FUN_14261ae50
{
    Elem_FUN_14261ae50(const Elem_FUN_14261ae50& src);
    char data[0x40];
};

inline void Construct_142632dd0(Elem_FUN_14261ae50* where, const Elem_FUN_14261ae50& v)
{
    new ((void*)where) Elem_FUN_14261ae50(v);
}

struct _VectorBuffer_142632a70
{
    void ReserveCapacity_142632a70(size_t n);
    void std_vector_push_back_2(const Elem_FUN_14261ae50& v);

    Elem_FUN_14261ae50* first;
    Elem_FUN_14261ae50* last;
    Elem_FUN_14261ae50* end;
};

void _VectorBuffer_142632a70::std_vector_push_back_2(const Elem_FUN_14261ae50& v)
{
    if (&v < last && first <= &v)
    {
        size_t offset = (const char*)&v - (const char*)first;
        if (last == end)
            ReserveCapacity_142632a70(1);
        const Elem_FUN_14261ae50* src = (const Elem_FUN_14261ae50*)((char*)first + (offset & ~(size_t)0x3f));
        Construct_142632dd0(last, *src);
    }
    else
    {
        if (last == end)
            ReserveCapacity_142632a70(1);
        Construct_142632dd0(last, v);
    }
    ++last;
}
}   // namespace f4m_142632dd0

// @f4 0x142632e70
// ?reserve@?$FixedVector@VJsonSubString@bnet@@$0BA@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142632e80 {
// 16-byte-element vector block: begin, end, capend (signed so the stride shift is sar).
struct Vec206 {
    int64_t f00;            // +0x00 begin
    int64_t f08;            // +0x08 end
    int64_t f10;            // +0x10 capend
};

extern uint64_t std_vector_Reallocate(void*, uint64_t);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

uint64_t impl_FixedVector_reserve(Vec206* v, uint64_t n)
{
    uint64_t cap;
    if (v->f00 != v->f08) {
        cap = (uint64_t)((v->f10 - v->f00) >> 4);
    } else {
        cap = 0x10;
    }
    if (n <= cap) {
        return cap;
    }
    uint64_t cap2 = (uint64_t)((v->f10 - v->f00) >> 4);
    if (cap2 >= n) {
        return cap2;
    }
    if (n > 0x0FFFFFFFFFFFFFFFull) {
        std::_Xlength_error("vector<T> too long");
    }
    return std_vector_Reallocate(v, n);
}
}   // namespace f4m_142632e80

// @f4 0x142632ed0
// ?reserve@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_142632ee0 {
uint64_t std_vector_Reallocate_2();

extern unsigned char DAT_142c67f50[];

uint64_t std_vector_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6)) >= arg2)) {
        if (!(arg2 <= 0x3ffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return std_vector_Reallocate_2();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6));
}
}   // namespace f4m_142632ee0

// @f4 0x142632f10
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_imp
namespace f4m_142632f20 {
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
}   // namespace f4m_142632f20

// @f4 0x142632f50
// ?reset@?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@
namespace f4m_142632f60 {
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
}   // namespace f4m_142632f60

// @f4 0x142632f90
// ?resize@?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@
namespace f4m_142632fa0 {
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

struct FixedString32
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];
};
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;

struct StringVector : StringVec
{
    void std_vector_clear();
    void std_vector_Destroy(bnet::FixedString32* first, bnet::FixedString32* last);
    void std_vector_Reallocate_2(size_t count);
    void std_vector_resize(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString32Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];

    FixedString32Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector16 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1024];

    void impl_FixedVector_CopyStaticToDynamic_3(size_t count);
    void impl_FixedVector_resize(size_t _Newsize);
};

void FixedStringVector16::impl_FixedVector_resize(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 16)
        {
            impl_FixedVector_CopyStaticToDynamic_3(_Newsize);
            std_vector_resize(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString32Slot*)m_buffer)[i]) FixedString32Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString32Slot*)m_buffer)[i].~FixedString32Slot();
    }
    m_size = _Newsize;
}
}   // namespace f4m_142632fa0

// @f4 0x1426330d0
// ?resize@?$vector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_1426330e0 {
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

namespace _impl
{
// src: PDB 1.10.155
template <int Capacity, int, int, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}
typedef _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > FixedString32;
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString32> > StringAlloc;

bnet::FixedString32* std_Move(bnet::FixedString32* first, bnet::FixedString32* last, bnet::FixedString32* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n(bnet::FixedString32* first, size_t count, StringAlloc& al, bnet::FixedString32* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString32* first, size_t count, StringAlloc& al)
{
    std_Uninit_def_fill_n(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct StringVector : StringVec
{
    void std_vector_Tidy(); // src: reasoned name: vector storage cleanup (_Tidy)
    void std_vector_clear();
    void std_vector_Destroy(bnet::FixedString32* first, bnet::FixedString32* last);
    void std_vector_Reallocate_2(size_t count);
    void resize(size_t _Newsize);
};

// src: PDB 1.10.155
void StringVector::resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString32* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear();
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString32* ptr = std_Move(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_Reallocate_2(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1426330e0
