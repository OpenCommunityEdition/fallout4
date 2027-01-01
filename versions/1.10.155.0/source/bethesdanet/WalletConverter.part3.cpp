#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <vector>
#include <stddef.h>
#include <utility>

// @f4 0x1426ce180
// ??$?RV?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVMapping@
namespace f4m_1426ce190 {
struct Arg;
void ConversionUtil_ConvertArrayT_operator(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void ConversionUtil_ConvertArrayT_operator_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    ConversionUtil_ConvertArrayT_operator(a, b, c, d, false);
}
}   // namespace f4m_1426ce190

// @f4 0x1426ce320
// ??$Convert@V?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CF@$00$00V?$StdAlloc
namespace f4m_1426ce330 {
// ConversionUtil_ConvertStringT_Convert: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426ce330

// @f4 0x1426ce3b0
// ??$Convert@V?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0FA@$00$00V?$StdAlloc
namespace f4m_1426ce3c0 {
// Reads a named string field out of a bnet JSON element and reports a
// descriptive parse failure on the owning reader object.

struct JsonSubString
{
    const char* text;
    size_t length;
};

struct ElementNode;
struct FixedStringBuffer;

// src: reasoned
int bnet_ElementNode_GetString(ElementNode* node, const char* name, JsonSubString& out);
void bnet_JsonSubString_CopyTo_2(const JsonSubString& src, void* dest);
void detail_FixedString_format(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);

extern const char DAT_14306a278[];

// src: reasoned
struct JsonReader
{
    const char* readerName;
    ElementNode* node;
    unsigned __int64* status;
    FixedStringBuffer* message;
};

bool ConversionUtil_ConvertStringT_Convert_2(JsonReader* self, const char* fieldName, void* out)
{
    JsonSubString value;
    value.text = nullptr;
    value.length = 0;

    if (bnet_ElementNode_GetString(self->node, fieldName, value) == 0)
    {
        bnet_JsonSubString_CopyTo_2(value, out);
        return true;
    }

    detail_FixedString_format(self->message, DAT_14306a278, self->readerName, fieldName);
    *self->status = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426ce3c0

// @f4 0x1426ce440
// ??$CopyTo@V?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426ce450 {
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
}   // namespace f4m_1426ce450

// @f4 0x1426ce4f0
// ??$Create@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VMapping@Enti
namespace f4m_1426ce500 {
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
}   // namespace f4m_1426ce500

// @f4 0x1426ce530
// ??$Delete@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VMapping@Entitlements@bnet@@$00$00
namespace f4m_1426ce540 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ce540

// @f4 0x1426ce560
// ??$Deleter@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VMapping@Entitlements@bnet@@$00$0
namespace f4m_1426ce570 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ce570

// @f4 0x1426ce590
// ??$New@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$S
namespace f4m_1426ce5a0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_1426ce5a0 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x730];
};

// Clears the block's first four pointers.
inline Block_1426ce5a0* InitBlock_1426ce5a0(Block_1426ce5a0* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x750-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_1426ce5a0* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x750);
    return memory ? InitBlock_1426ce5a0(static_cast<Block_1426ce5a0*>(memory)) : 0;
}
}   // namespace f4m_1426ce5a0

// @f4 0x1426ce5e0
// ??$PlacementNew@VMapping@Entitlements@bnet@@@Memory@_impl@bnet@@SAPEAVMapping@Entitlements@2@PEAX@Z
namespace f4m_1426ce5f0 {
void EntitlementsType_BaseMapping_ctor(void*);

void* impl_Memory_PlacementNew(void* object)
{
    if (object != 0) {
        EntitlementsType_BaseMapping_ctor(object);
        return object;
    }
    return 0;
}
}   // namespace f4m_1426ce5f0

// @f4 0x1426ce610
// ??$PlacementNew@VMapping@Entitlements@bnet@@V123@@Memory@_impl@bnet@@SAPEAVMapping@Entitlements@2@PEAX$$QEAV342@@Z
namespace f4m_1426ce620 {
struct Obj_1426ce620;
void EntitlementsType_BaseMapping_ctor_2(Obj_1426ce620* self, const Obj_1426ce620* src);

struct Obj_1426ce620
{
    char unk000[0x728];
    void* unk728;
    Obj_1426ce620(const Obj_1426ce620& o)
    {
        EntitlementsType_BaseMapping_ctor_2(this, &o);
        unk728 = o.unk728;
    }
};

Obj_1426ce620* impl_Memory_PlacementNew_2(Obj_1426ce620* dest, const Obj_1426ce620* src)
{
    return new (dest) Obj_1426ce620(*src);
}
}   // namespace f4m_1426ce620

// @f4 0x1426ce660
// ??$UTF16toUTF8@V?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SA_KQEBD_KAEAV?$FixedString@$0CF@$00$00V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_1426ce670 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426ce670

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void detail_FixedString_Append(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t impl_StringUtil_UTF16toUTF8(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                detail_FixedString_Append(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                detail_FixedString_Append(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                detail_FixedString_Append(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            detail_FixedString_Append(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426ce670

// @f4 0x1426ce7e0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVMapping@Entitlements@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@
namespace f4m_1426ce7f0 {
typedef uint8_t SlotStorage730[0x730];
extern void EntitlementsType_BaseMapping_dtor(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            EntitlementsType_BaseMapping_dtor(begin);
        }
    }
}
}   // namespace f4m_1426ce7f0

// @f4 0x1426ce820
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVMapping@Entitlements@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@
namespace f4m_1426ce830 {
typedef uint8_t SlotStorage730[0x730];
extern void EntitlementsType_BaseMapping_dtor(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730_1426ce830(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            EntitlementsType_BaseMapping_dtor(begin);
        }
    }
}
}   // namespace f4m_1426ce830

// @f4 0x1426ce870
// ??$_Fn@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@VMapping@Entitlements@3@@_Alloc_construct@std@@SAXU_Wrap_int@1@AEAV?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@PEAVMapping@E
namespace f4m_1426ce880 {
struct Tag {};

void EntitlementsType_BaseMapping_ctor(void*);

void std_Alloc_construct_Fn(void* apArg1, void* apArg2, void* apArg3, Tag)
{
    if (apArg3 != 0)
    {
        EntitlementsType_BaseMapping_ctor(apArg3);
    }
}
}   // namespace f4m_1426ce880

// @f4 0x1426ce8a0
// ??$_Fn@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@VMapping@Entitlements@3@V453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@PEAVMapping@Entitlem
namespace f4m_1426ce8b0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void EntitlementsType_BaseMapping_ctor_2(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426ce8b0
{
    char base[0x728];
    void* tail;
    Value_1426ce8b0(const Value_1426ce8b0& other)
    {
        EntitlementsType_BaseMapping_ctor_2(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426ce8b0
{
    void std_Alloc_construct_Fn_2(void* where, Value_1426ce8b0* p, const Value_1426ce8b0& value);
};

void Allocator_1426ce8b0::std_Alloc_construct_Fn_2(void* where, Value_1426ce8b0* p, const Value_1426ce8b0& value)
{
    ::new ((void*)p) Value_1426ce8b0(value);
}
}   // namespace f4m_1426ce8b0

// @f4 0x1426ce900
// ??$_Umove@PEAVMapping@Entitlements@bnet@@@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@IEAAPEAVMapping@Entitlements@bnet@@PEAV234@00@Z
namespace f4m_1426ce910 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426ce910

// @f4 0x1426ce940
// ??$_Uninit_move@PEAVMapping@Entitlements@bnet@@PEAV123@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@V123@@std@@YAPEAVMapping@Entitlements@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VMap
namespace f4m_1426ce950 {
// src: reasoned from the record constructor and the following pointer
struct Record_1426cec80;
void EntitlementsType_BaseMapping_dtor(Record_1426cec80* record);

struct Record_1426cec80 {
    std::aligned_storage<0x728, 8>::type storage;
    Record_1426cec80(Record_1426cec80&);
    ~Record_1426cec80() { EntitlementsType_BaseMapping_dtor(this); }
};

// src: PDB 1.10.155
namespace bnet {
namespace Entitlements {
class Mapping {
public:
    Record_1426cec80 record;
    void* extra;
};
}
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

using bnet::Entitlements::Mapping;

// src: PDB 1.10.155
namespace std {
template <class Input, class Output, class Allocator, class T>
Output _Uninit_move(Input, Input, Output, _Wrap_alloc<Allocator>&, T*, _Nonscalar_ptr_iterator_tag);

template <>
Mapping* _Uninit_move(Mapping* first, Mapping* last, Mapping* dest,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<Mapping> >&, Mapping*,
    std::_Nonscalar_ptr_iterator_tag) {
    Mapping* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (dest) Mapping(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Mapping();
            }
        }
        throw;
    }
    return dest;
}
}
}   // namespace f4m_1426ce950

// @f4 0x1426ce9b0
// ??$_Uninitialized_move@PEAVMapping@Entitlements@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVMapping@Entitlements@bnet@@PEAV123@00AEAU?$_Wrap
namespace f4m_1426ce9c0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426ce9c0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426ce9c0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426ce9c0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426ce9c0

// @f4 0x1426cea00
// ??$construct@VMapping@Entitlements@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMapping@Entitlements@bnet@@$$QEAV234@@Z
namespace f4m_1426cea10 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void EntitlementsType_BaseMapping_ctor_2(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426cea10
{
    char base[0x728];
    void* tail;
    Value_1426cea10(const Value_1426cea10& other)
    {
        EntitlementsType_BaseMapping_ctor_2(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426cea10
{
    void std_Wrap_alloc_construct(Value_1426cea10* p, const Value_1426cea10& value);
};

void Allocator_1426cea10::std_Wrap_alloc_construct(Value_1426cea10* p, const Value_1426cea10& value)
{
    ::new ((void*)p) Value_1426cea10(value);
}
}   // namespace f4m_1426cea10

// @f4 0x1426cea50
// ??$construct@VMapping@Entitlements@bnet@@V123@@?$allocator_traits@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@PEAVMapp
namespace f4m_1426cea60 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void EntitlementsType_BaseMapping_ctor_2(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426cea60
{
    char base[0x728];
    void* tail;
    Value_1426cea60(const Value_1426cea60& other)
    {
        EntitlementsType_BaseMapping_ctor_2(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426cea60
{
    void std_allocator_traits_construct(Value_1426cea60* p, const Value_1426cea60& value);
};

void Allocator_1426cea60::std_allocator_traits_construct(Value_1426cea60* p, const Value_1426cea60& value)
{
    ::new ((void*)p) Value_1426cea60(value);
}
}   // namespace f4m_1426cea60

// @f4 0x1426ceae0
// ??0?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426ceaf0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (detail_FixedString_Append_2) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426ceaf0
{
public:
    FixedString_1426ceaf0(const FixedString_1426ceaf0& that);

private:
    void detail_FixedString_Append_2(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426ceaf0::FixedString_1426ceaf0(const FixedString_1426ceaf0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_2(that.c_str(), that.length());
}
}   // namespace f4m_1426ceaf0

// @f4 0x1426ceb40
// ??0?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426ceb50 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (detail_FixedString_Append_2) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426ceb50
{
public:
    FixedString_1426ceb50(const FixedString_1426ceb50& that);

private:
    void detail_FixedString_Append_2(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426ceb50::FixedString_1426ceb50(const FixedString_1426ceb50& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_2(that.c_str(), that.length());
}
}   // namespace f4m_1426ceb50

// @f4 0x1426cec70
// ??0BaseMapping@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cec80 {
extern "C" void detail_FixedString_Append_2(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_3(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_4(void*, const char*, unsigned __int64) throw(...);
extern "C" void detail_FixedString_Append_5(void*, const char*, unsigned __int64) throw(...);
extern "C" void EntitlementsType_Entitlement_ctor(void*, const void*) throw(...);

struct Entitlement
{
    struct Blob512
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[512];
    };
    struct Blob112
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[112];
    };

    Blob512 field000;
    Blob512 field220;
    Blob112 field440;

    Entitlement(const Entitlement& other);

    ~Entitlement();
};

struct DynStrA_1426cec80
{
    struct DynBufA_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufA_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufA_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[56];

    DynStrA_1426cec80(DynStrA_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        detail_FixedString_Append_2(this, text, other.length);
    }

    ~DynStrA_1426cec80();
};

struct DynStrB_1426cec80
{
    struct DynBufB_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufB_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufB_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrB_1426cec80(DynStrB_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        detail_FixedString_Append_3(this, text, other.length);
    }

    ~DynStrB_1426cec80();
};

struct DynStrC_1426cec80
{
    struct DynBufC_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufC_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufC_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrC_1426cec80(DynStrC_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        detail_FixedString_Append_4(this, text, other.length);
    }

    ~DynStrC_1426cec80();
};

struct FixedStrE_1426cec80
{
    unsigned __int64 unk00;
    unsigned __int64 length;
    char m_buffer[256];

    FixedStrE_1426cec80(FixedStrE_1426cec80& other) : length(0)
    {
        m_buffer[0] = 0;

        detail_FixedString_Append_5(this, other.m_buffer, other.length);
    }
};

// Two numbers and the name that goes with them.
struct Identifier
{
    int field00;
    int field04;
    DynStrA_1426cec80 name;

    Identifier(Identifier& other) : field00(other.field00), field04(other.field04), name(other.name)
    {
    }
    ~Identifier();
};

struct Record_1426cec80
{
    int field00;
    int unk04;
    Identifier id08;
    Entitlement entitlement68;
    DynStrB_1426cec80 str538;
    int field580;
    DynStrC_1426cec80 str588;
    DynStrC_1426cec80 str5d0;
    FixedStrE_1426cec80 str618;

    Record_1426cec80(Record_1426cec80& other);
};

// src: reasoned copy constructor matching EntitlementsType_BaseMapping_ctor_2 at 0x1426cec80
Record_1426cec80::Record_1426cec80(Record_1426cec80& other)
    : field00(other.field00),
      id08(other.id08),
      entitlement68(other.entitlement68),
      str538(other.str538),
      field580(other.field580),
      str588(other.str588),
      str5d0(other.str5d0),
      str618(other.str618)
{
}
}   // namespace f4m_1426cec80

// @f4 0x1426cee10
// ??0Category@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cee20 {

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

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cee20
{
    StringRecord_1426cee20(const StringRecord_1426cee20& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cee20::StringRecord_1426cee20(const StringRecord_1426cee20& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cee20

// @f4 0x1426cee80
// ??0Data@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cee90 {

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

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cee90
{
    StringRecord_1426cee90(const StringRecord_1426cee90& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cee90::StringRecord_1426cee90(const StringRecord_1426cee90& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cee90

// @f4 0x1426ceef0
// ??0Entitlement@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cef00 {
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
  T *allocate(size_t);
};
} // namespace _impl
} // namespace bnet
template <size_t N> struct BNetText {
  std::vector<char, bnet::_impl::StdAllocator<char>> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
  }
};
void detail_FixedString_Append_2(BNetText<50> *, const char *, size_t);
void detail_FixedString_Append_6(BNetText<200> *, const char *, size_t);
void detail_FixedString_Append_7(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  detail_FixedString_Append_2(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  detail_FixedString_Append_6(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  detail_FixedString_Append_7(this, s, n);
}
template <int kPart> struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;

  ~EntitlementIdentifier();
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void detail_FixedString_Append_5(const char *, size_t);
  BNetFixedString(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    detail_FixedString_Append_5(rhs.text, rhs.used);
  }
};
template <class T> struct RecordList {
  std::vector<T, bnet::_impl::StdAllocator<T>> records;
  size_t count;
  T local[8];
};
struct PlatformIDs;
struct Platforms;
PlatformIDs *impl_FixedVector_op_assign(PlatformIDs *, const PlatformIDs *);
Platforms *impl_FixedVector_op_assign_2(Platforms *, const Platforms *);
struct PlatformIDs : RecordList<int> {
  PlatformIDs(const PlatformIDs &src) {
    count = 0;
    impl_FixedVector_op_assign(this, &src);
  }
};
struct Platforms : RecordList<bnet::Platform> {
  Platforms(const Platforms &src) {
    count = 0;
    impl_FixedVector_op_assign_2(this, &src);
  }
};
struct Entitlement {
  Entitlement(const Entitlement &);
  EntitlementIdentifier<0> entitlementID;
  BNetText<200> description;
  EntitlementIdentifier<1> categoryID;
  EntitlementIdentifier<2> publisherID;
  EntitlementIdentifier<3> productID;
  EntitlementIdentifier<4> franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  PlatformIDs platformIDs;
  Platforms platforms;
};

// src: reasoned from the entitlement assignment and member order
Entitlement::Entitlement(const Entitlement &src)
    : entitlementID(src.entitlementID), description(src.description),
      categoryID(src.categoryID), publisherID(src.publisherID), productID(src.productID),
      franchiseID(src.franchiseID), businessID(src.businessID), inGameID(src.inGameID),
      status(src.status), stackable(src.stackable), consumable(src.consumable),
      expired(src.expired), platformIDs(src.platformIDs), platforms(src.platforms) {}
}   // namespace f4m_1426cef00

// @f4 0x1426cf230
// ??0Franchise@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cf240 {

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

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cf240
{
    StringRecord_1426cf240(const StringRecord_1426cf240& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cf240::StringRecord_1426cf240(const StringRecord_1426cf240& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cf240

// @f4 0x1426cf2a0
// ??0Mapping@Entitlements@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cf2b0 {
struct Object_1426cf2b0 {
    char pad00[0x728];
    void* extra;  // 728
};
void EntitlementsType_BaseMapping_ctor_2(Object_1426cf2b0* object, Object_1426cf2b0* other);

// Copies through EntitlementsType_BaseMapping_ctor_2, then the pointer at +0x728.
Object_1426cf2b0* Entitlements_Mapping_ctor(Object_1426cf2b0* object, Object_1426cf2b0* other)
{
    EntitlementsType_BaseMapping_ctor_2(object, other);
    object->extra = other->extra;
    return object;
}
}   // namespace f4m_1426cf2b0

// @f4 0x1426cf2e0
// ??0Mapping@Entitlements@bnet@@QEAA@XZ
namespace f4m_1426cf2f0 {
void EntitlementsType_BaseMapping_ctor(void* apThis);

void* Entitlements_Mapping_ctor_2(void* apThis)
{
	EntitlementsType_BaseMapping_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426cf2f0

// @f4 0x1426cf300
// ??0Product@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cf310 {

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

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord
{
    StringRecord(const StringRecord& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord::StringRecord(const StringRecord& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cf310

// @f4 0x1426cf370
// ??0Publisher@EntitlementsType@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426cf380 {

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

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cf380
{
    StringRecord_1426cf380(const StringRecord_1426cf380& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cf380::StringRecord_1426cf380(const StringRecord_1426cf380& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cf380

// @f4 0x1426cf3e0
// ??1?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@QEAA@XZ
namespace f4m_1426cf3f0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
void impl_FixedVector_clear(HeapVector* p);

struct Object_142672d70
{
    ~Object_142672d70();

    char m_data[0x730];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Object_142672d70* const end = last;
            for (Object_142672d70* item = first; item != end; ++item)
            {
                if (item)
                    item->~Object_142672d70();
            }
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Object_142672d70* first;
    Object_142672d70* last;
    Object_142672d70* limit;
};

// src: reasoned from the byte pattern shared with sibling destructors in
// src/f4staging/f4blk_1426c0000_o2.cpp.
struct DynArray
{
    __forceinline ~DynArray() { impl_FixedVector_clear(&items); }

    HeapVector items;
};

void impl_FixedVector_dtor(DynArray* self)
{
    self->~DynArray();
}

}   // namespace f4m_1426cf3f0

// @f4 0x1426cf4e0
// ??4?$UniquePtr@V?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426cf4f0 {
struct CallbackOwnedPointer1426cf4f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426cf4f0* MoveCallbackOwnedPointer_1426cf4f0(CallbackOwnedPointer1426cf4f0* destination, CallbackOwnedPointer1426cf4f0* source)
{
    const CallbackOwnedPointer1426cf4f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426cf4f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426cf4f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426cf4f0

// @f4 0x1426cf5d0
// ??_G?$FixedVector@VMapping@Entitlements@bnet@@$00$00V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_1426cf5e0 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426cf5d0(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426cf5e0

// @f4 0x1426cf600
// ??_GMapping@Entitlements@bnet@@QEAAPEAXI@Z
namespace f4m_1426cf610 {
void EntitlementsType_BaseMapping_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426cf600(void* apArg1, int apArg2)
{
    EntitlementsType_BaseMapping_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426cf610

// @f4 0x1426cf8b0
// ?ConvertBalance@Converter@Wallet@VCCS@bnet@@SAXAEBVElementNode@4@AEAVBalance@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426cf8c0 {
// src: string "VCCS::Wallet::ConvertBalance"

struct JsonValue;
struct Logger;

// Result code written back to the caller: the error number in the low half and its category in the high half; 0 on success.
typedef uint64_t ErrorCode;
static const ErrorCode ERROR_FIELD_NOT_FOUND = (0x20000ull << 32) | 5;

// A string returned by the JSON lookup.
struct JsonString {
    JsonString() : data(0), length(0) {}
    const char* data;
    size_t length;
};

// A wallet entry of the virtual currency service.
struct Wallet {
    uint32_t currencyId;
    uint32_t pad04;
    uint8_t externalId[0x70];
    int64_t balance;
};

// Field reader that reports missing fields against the parsing function's name.
struct JsonFieldReader {
    const char* functionName;
    const JsonValue* json;
    ErrorCode* result;
    Logger* log;
};

bool ConversionUtil_ConvertIntegerT_operator(JsonFieldReader* reader, const char* key, void* value, bool optional);
int bnet_ElementNode_GetString(const JsonValue* json, const char* key, JsonString* value);
void bnet_JsonSubString_CopyTo_2(JsonString* value, void* destination);
void detail_FixedString_format(Logger* log, const char* format, ...);

// Reads a wallet entry (currency id, external id, balance) from its JSON object.
void Wallet_Converter_ConvertBalance(const JsonValue* json, Wallet* wallet, ErrorCode* result, Logger* log)
{
    const char* functionName = "VCCS::Wallet::ConvertBalance";
    JsonFieldReader reader = { functionName, json, result, log };
    if (!ConversionUtil_ConvertIntegerT_operator(&reader, "currency_id", &wallet->currencyId, false))
        return;

    JsonString externalId;
    if (bnet_ElementNode_GetString(json, "currency_external_id", &externalId) == 0) {
        bnet_JsonSubString_CopyTo_2(&externalId, wallet->externalId);
        if (ConversionUtil_ConvertIntegerT_operator(&reader, "balance", &wallet->balance, false))
            *result = 0;
    } else {
        detail_FixedString_format(log, "%s: \"%s\" not found in JSON", functionName, "currency_external_id");
        *result = ERROR_FIELD_NOT_FOUND;
    }
}
}   // namespace f4m_1426cf8c0

// @f4 0x1426cf9b0
// ?ConvertPurchaseResult@Converter@Wallet@VCCS@bnet@@SAXAEBVElementNode@4@AEAVPurchaseResult@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426cf9c0 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return reinterpret_cast<T*>(acBytes); }
    const T* Get() const { return reinterpret_cast<const T*>(acBytes); }
};

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void impl_FixedVector_resize(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return reinterpret_cast<T**>(m_acFixed); }
    T* const* Fixed() const { return reinterpret_cast<T* const*>(m_acFixed); }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }
    T* const& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = static_cast<T**>(impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void detail_FixedString_Append_8(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        detail_FixedString_Append_8(apText, impl_StringUtil_CodePointLength(apText));
        return *this;
    }

    // char_traits length.
    static size_t impl_StringUtil_CodePointLength(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode bnet_ElementNode_GetInteger(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode bnet_ElementNode_GetString(const char* apName, struct StringRef* apValue) const;
    // Reads the named unsigned 64-bit child.
    ErrorCode bnet_ElementNode_GetUnsignedLongLong(const char* apName, uint64_t* apValue) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};



// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into the transaction id.
    void bnet_JsonSubString_CopyTo(_impl::TextBuffer<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    // Takes the object, with the SDK's default deleter.
    explicit UniquePtr(T* apObject);
    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T& operator*() const { return *m_pObject; }

    T* m_pObject;
    Deleter m_pDeleter;
};

// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_FUN_1426ce500 : public UniquePtr<T> {
public:
    explicit UniquePtrTemp_FUN_1426ce500(T* apObject);
};

namespace VCCS {
namespace Wallet {

// One entitlement mapping of a purchase (layout opaque here: filled by its parser).
struct EntitlementMapping {
    char acData[0x170];
};

typedef _impl::FixedVector<EntitlementMapping, 5, 1, _impl::StdAllocator<EntitlementMapping> > EntitlementMappingArray;

// The result of a purchase.  src: f4decomp_symbols.json (UniquePtr<PurchaseResult>), layout from the code
struct PurchaseResult {
    UniquePtr<EntitlementMappingArray> spMappings;     // 00
    _impl::TextBuffer<0x40> kTransactionId;             // 10
};

}  // namespace Wallet
}  // namespace VCCS

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown1426cf9c0ErrorText;

// What a reply parser carries: the reply's name, its root, the error and its text.
struct Unknown1426cf9c0Context {
    const char* pName;
    const bnet::ElementNode* pRoot;
    bnet::BNetError* pError;
    Unknown1426cf9c0ErrorText* pErrorText;
};

// "%s: \"%s\" not found in JSON".
extern const char DAT_14306a278[];

// Formats into the error text.
void detail_FixedString_format(Unknown1426cf9c0ErrorText* apText, const char* apFormat, ...);

typedef bool (*Unknown1426cf9c0Parser)(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText);

// Parses one entitlement mapping.
bool Entitlements_Converter_ConvertMapping(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText);

// Parses the named array of the reply with the given element parser.
bool ConversionUtil_ConvertArrayT_operator(const Unknown1426cf9c0Context& arContext, const char* apName, Unknown1426cf9c0Parser apParse,
    bnet::VCCS::Wallet::EntitlementMappingArray& arItems, bool abOptional);

// "VCCS::Wallet::ConvertPurchaseResult", "mtx_transaction_id", "entitlement_mappings".
extern const char DAT_143072ca8[];
extern const char DAT_143072cd0[];
extern const char DAT_143072ce8[];

// Reads the transaction id into the result.
inline bool ReadTransactionId(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult)
{
    bnet::StringRef kTransactionId;
    if (apRoot->bnet_ElementNode_GetString(DAT_143072cd0, &kTransactionId) != bnet::ElementNode::kOK) {
        return false;
    }
    kTransactionId.bnet_JsonSubString_CopyTo(&apResult->kTransactionId);
    return true;
}

// Reads a purchase result: its transaction id and its entitlement mappings.
// src: reasoned from the code (bnet SDK VCCS::Wallet::ConvertPurchaseResult, named by its own error text)
void Wallet_Converter_ConvertPurchaseResult(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult,
    bnet::BNetError* apError, Unknown1426cf9c0ErrorText* apErrorText)
{
    Unknown1426cf9c0Context kContext = { DAT_143072ca8, apRoot, apError, apErrorText };
    if (ReadTransactionId(apRoot, apResult)) {
        apResult->spMappings = bnet::UniquePtrTemp_FUN_1426ce500<bnet::VCCS::Wallet::EntitlementMappingArray>(
            new (bnet::_impl::impl_Memory_s_allocator(sizeof(bnet::VCCS::Wallet::EntitlementMappingArray))) bnet::VCCS::Wallet::EntitlementMappingArray);
        if (ConversionUtil_ConvertArrayT_operator(kContext, DAT_143072ce8, Entitlements_Converter_ConvertMapping, *apResult->spMappings, false)) {
            *apError = bnet::BNET_OK;
        }
    } else {
        detail_FixedString_format(apErrorText, DAT_14306a278, DAT_143072ca8, DAT_143072cd0);
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    }
}
}   // namespace f4m_1426cf9c0

// @f4 0x1426cfc50
// ?_Destroy@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@IEAAXPEAVMapping@Entitlements@bnet@@0@Z
namespace f4m_1426cfc60 {
struct Element_1426cfc60 {
    char data[0x730];
};
void EntitlementsType_BaseMapping_dtor(Element_1426cfc60* element);

// Destroys the element (when there is one).
inline void Destroy_1426cfc60(Element_1426cfc60* element)
{
    if (element) {
        EntitlementsType_BaseMapping_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy(void* allocator, Element_1426cfc60* first, Element_1426cfc60* last)
{
    for (; first != last; ++first) {
        Destroy_1426cfc60(first);
    }
}
}   // namespace f4m_1426cfc60

// @f4 0x1426d0160
// ?clear@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_1426d0170 {
struct Element730_1426d0170 {
    uint8_t unk00[0x730];
};

struct ElementRange_1426d0170 {
    Element730_1426d0170* begin;
    Element730_1426d0170* end;
};

void EntitlementsType_BaseMapping_dtor(Element730_1426d0170* element);

void std_vector_clear(ElementRange_1426d0170* range)
{
    Element730_1426d0170* end = range->end;
    Element730_1426d0170* element = range->begin;

    if (element != end)
    {
        do
        {
            if (element != 0)
                EntitlementsType_BaseMapping_dtor(element);
            element = (Element730_1426d0170*)((uint8_t*)element + 0x730);
        } while (element != end);

        range->end = range->begin;
        return;
    }

    range->end = element;
}
}   // namespace f4m_1426d0170

// @f4 0x1426d01d0
// ?construct@?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@bnet@@QEAAXPEAVMapping@Entitlements@3@$$QEAV453@@Z
namespace f4m_1426d01e0 {
struct Base_FUN_1426cec80
{
    Base_FUN_1426cec80(const Base_FUN_1426cec80& src);
    char data[0x728];
};

struct Item_1426d01e0 : Base_FUN_1426cec80
{
    Item_1426d01e0(const Item_1426d01e0& src) : Base_FUN_1426cec80(src), extra(src.extra) {}
    uint64_t extra;     // 0x728
};


void impl_StdAllocator_construct(void* unused, Item_1426d01e0* dst, const Item_1426d01e0* src)
{
    new (dst) Item_1426d01e0(*src);
}
}   // namespace f4m_1426d01e0

// @f4 0x1426d0350
// ?emplace_back@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_1426d0360 {
struct Element_1426d0360 {
    char data[0x730];
};
struct Vector_1426d0360 {
    Element_1426d0360* first;
    Element_1426d0360* last;
    Element_1426d0360* end;
};
void std_vector_Reserve(Vector_1426d0360* vector, size_t count);
void EntitlementsType_BaseMapping_ctor(Element_1426d0360* element);

// Appends a default-constructed element (EntitlementsType_BaseMapping_ctor), growing the vector by one when it is full.
void std_vector_emplace_back(Vector_1426d0360* vector)
{
    if (vector->last == vector->end) {
        std_vector_Reserve(vector, 1);
    }
    Element_1426d0360* slot = vector->last;
    if (slot) {
        EntitlementsType_BaseMapping_ctor(slot);
    }
    ++vector->last;
}
}   // namespace f4m_1426d0360

// @f4 0x1426d0400
// ?push_back@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@QEAAX$$QEAVMapping@Entitlements@bnet@@@Z
namespace f4m_1426d0410 {
struct RecordPayload {
    unsigned __int64 storage[0x728 / 8];
    void EntitlementsType_BaseMapping_ctor_2(const RecordPayload& source);
    RecordPayload(const RecordPayload& source) { EntitlementsType_BaseMapping_ctor_2(source); }
};
struct Record {
    RecordPayload payload;
    unsigned __int64 value;
};
static_assert(sizeof(Record) == 0x730, "record stride");
class RecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void std_vector_Reserve(size_t extra);
    void push_back(const Record& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void RecordVector::push_back(const Record& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            std_vector_Reserve(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace f4m_1426d0410

// @f4 0x1426d0550
// ?reserve@?$vector@VMapping@Entitlements@bnet@@V?$StdAllocator@VMapping@Entitlements@bnet@@@_impl@3@@std@@QEAAX_K@Z
namespace f4m_1426d0560 {
// std_vector_reserve std::vector-like reserve: ensure capacity for at least `count` elements.
// Each element occupies 0x730 bytes; the stored end pointers are byte addresses.
// src: MSVC std::vector<T>::reserve pattern (max_size magic and "vector<T> too long" string).

namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct VectorBytes {
    char* begin;    // +0x00
    char* last;     // +0x08
    char* endcap;   // +0x10
};

void std_vector_Reallocate(VectorBytes* self, size_t count);

void std_vector_reserve(VectorBytes* self, size_t count)
{
    ptrdiff_t capacityBytes = self->endcap - self->begin;
    size_t capacity = (size_t)(capacityBytes / (ptrdiff_t)0x730);
    if (capacity >= count)
        return;
    if (count > 0x239e0d5b450239ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate(self, count);
}
}   // namespace f4m_1426d0560
