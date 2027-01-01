#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>
#include <stdint.h>
#include <memory>
#include <vector>

// @f4 0x14262b440
// ??$?0AEAVCreationClubAuthorData@Ugc@bnet@@@UgcCreationResult@bnet@@AEAA@H$$QEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@AEAVCreationClubAuthorData@Ugc@1@@Z
namespace f4m_14262b450 {
// An entry built from an id, a moved name, and a moved value that is held in an optional slot.
// src: reasoned names (Entry_14262b450, Optional_14262b450); the value's move constructor is Ugc_CreationClubAuthorData_ctor (unnamed).
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x30 / 8]; }; } } }
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > Name_14262b450;
struct Value_FUN_14262bdc0 { __int64 data[0x128 / 8]; Value_FUN_14262bdc0(Value_FUN_14262bdc0&& other); ~Value_FUN_14262bdc0(); };
template <class T> inline T&& move_14262b450(T& v) { return static_cast<T&&>(v); }
inline void construct(Value_FUN_14262bdc0* where, Value_FUN_14262bdc0&& value) { ::new ((void*)where) Value_FUN_14262bdc0(move_14262b450(value)); }
struct Optional_14262b450 {
  union { __int64 storage[0x128 / 8]; };
  bool set;
  Optional_14262b450(Value_FUN_14262bdc0&& value) : set(true) { construct((Value_FUN_14262bdc0*)storage, move_14262b450(value)); }
  ~Optional_14262b450() { if (set) ((Value_FUN_14262bdc0*)storage)->~Value_FUN_14262bdc0(); }
};
struct Entry_14262b450 {
  int id;
  Name_14262b450 name;
  Optional_14262b450 value;
  Entry_14262b450(int id, Name_14262b450&& name, Value_FUN_14262bdc0&& value);
};
Entry_14262b450::Entry_14262b450(int id, Name_14262b450&& name, Value_FUN_14262bdc0&& value)
  : id(id), name(move_14262b450(name)), value(move_14262b450(value))
{
}
}   // namespace f4m_14262b450

// @f4 0x14262b4a0
// ??$?0VCreationClubAuthorData@Ugc@bnet@@@?$Optional@VCreationClubAuthorData@Ugc@bnet@@$00@bnet@@QEAA@$$QEAVCreationClubAuthorData@Ugc@1@PEAX@Z
namespace f4m_14262b4b0 {
void Ugc_CreationClubAuthorData_ctor(void* dest, const void* src);

struct MetadataSlot_14262b4b0 {
    MetadataSlot_14262b4b0(const void* src) { Ugc_CreationClubAuthorData_ctor(this, src); }
};

struct OptionalMetadata_14262b4b0 {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata_14262b4b0* bnet_Optional_ctor(const void* src, void* unused);
};

OptionalMetadata_14262b4b0* OptionalMetadata_14262b4b0::bnet_Optional_ctor(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot_14262b4b0(src);
    return this;
}
}   // namespace f4m_14262b4b0

// @f4 0x14262b4e0
// ??$?0VCreationClubAuthorData@Ugc@bnet@@@?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@QEAA@$$QEAVCreationClubAuthorData@Ugc@2@PEAX@Z
namespace f4m_14262b4f0 {
void Ugc_CreationClubAuthorData_ctor(void* dest, const void* src);

struct MetadataSlot_14262b4f0 {
    MetadataSlot_14262b4f0(const void* src) { Ugc_CreationClubAuthorData_ctor(this, src); }
};

struct OptionalMetadata_14262b4f0 {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata_14262b4f0* detail_Optional_ctor(const void* src, void* unused);
};

OptionalMetadata_14262b4f0* OptionalMetadata_14262b4f0::detail_Optional_ctor(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot_14262b4f0(src);
    return this;
}
}   // namespace f4m_14262b4f0

// @f4 0x14262b5c0
// ??$CopyTo@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_14262b5d0 {
// bnet_JsonSubString_CopyTo: copies a text into an output buffer, resolving backslash escapes: "\u" escapes (six characters with
// the backslash) are decoded by impl_StringUtil_UTF16toUTF8, any other escaped character is mapped by bnet_JsonSubString_GetSpecialChar. The text
// and the buffer are private stand-ins.

struct TextSpan
{
    const char* data;
    uint64_t length;
};

class TextBuffer;

uint64_t impl_StringUtil_UTF16toUTF8(const char* escape, uint64_t length, TextBuffer& output);
char bnet_JsonSubString_GetSpecialChar(char escaped);
void detail_FixedString_Append(TextBuffer& output, const char* text, uint64_t length);

void bnet_JsonSubString_CopyTo(const TextSpan& text, TextBuffer& output)
{
    bool escaped = false;
    const char* end = text.data + text.length;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                p += impl_StringUtil_UTF16toUTF8(p - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = bnet_JsonSubString_GetSpecialChar(*p);
        }
        else if (*p == '\\')
        {
            escaped = true;
            continue;
        }
        else
        {
            c = *p;
        }
        detail_FixedString_Append(output, &c, 1);
    }
}
}   // namespace f4m_14262b5d0

// @f4 0x14262b670
// ??$Create@VUgcCreationResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcCreationResult@bnet@@@2@PEAVUgcCreationResult@2@@Z
namespace f4m_14262b680 {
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
}   // namespace f4m_14262b680

// @f4 0x14262b770
// ??$Log@VUgcLogT@bnet@@@Logger@bnet@@SAXW4LoggerSeverity@1@PEBDZZ
namespace f4m_14262b780 {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_UgcLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_UgcLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "UGC" channel when it is enabled.  src: STRING "UGC"
void bnet_Logger_Log_2(int32_t level, const char* format, ...)
{
    if (bnet_UgcLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_UgcLogT_s_channel, "UGC", format, args);
    }
}
}   // namespace f4m_14262b780

// @f4 0x14262b7b0
// ??$New@VUgcCreationResult@bnet@@AEAHV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@AEAVCreationClubAuthorData@Ugc@2@@Memory@_impl@bnet@@SAPEAVUgcCreationResult@2@AEAH$$QEAV?$FixedStrin
namespace f4m_14262b7c0 {
extern "C" void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
};

namespace _detail {

template <typename CharT, size_t InlineCap, bool Flag1, bool Flag2, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString();

private:
    char m_inlineBuf[16];
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    uint64_t m_extra;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

namespace Ugc_CreationClubAuthorData_ctor {
struct InnerData {
    InnerData(const InnerData& arOther);
    ~InnerData();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint64_t m_fields[0x128 / 8];
};
} // namespace Ugc_CreationClubAuthorData_ctor

namespace bnet {

typedef Ugc_CreationClubAuthorData_ctor::InnerData InnerData;

template <typename T>
class Optional {
public:
    explicit Optional(const T& arValue) {
        m_hasData = true;
        Construct(arValue);
    }

    void Construct(const T& arValue) {
        void* p = m_storage;
        new (p) T(arValue);
    }

private:
    char m_storage[sizeof(T)];
    bool m_hasData;
};

struct AllocatedEntry {
    typedef _impl::_detail::FixedString<char, 10, true, true, _impl::StdAllocator<char> > ShortString;

    AllocatedEntry(const uint32_t& arId, ShortString&& arName, const InnerData& arData)
        : m_id(arId)
        , m_name(static_cast<ShortString&&>(arName))
        , m_data(arData) {
    }
    ~AllocatedEntry();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint32_t m_id;
    ShortString m_name;
    Optional<InnerData> m_data;
};

} // namespace bnet

bnet::AllocatedEntry* impl_Memory_New(
    const uint32_t& arId,
    bnet::AllocatedEntry::ShortString&& arName,
    const bnet::InnerData& arData) {
    void* pMem = impl_Memory_s_allocator(sizeof(bnet::AllocatedEntry));
    return new (pMem) bnet::AllocatedEntry(arId, static_cast<bnet::AllocatedEntry::ShortString&&>(arName), arData);
}
}   // namespace f4m_14262b7c0

// @f4 0x14262b850
// ??$PlacementNew@VCreationClubAuthorData@Ugc@bnet@@V123@@Memory@_impl@bnet@@SAPEAVCreationClubAuthorData@Ugc@2@PEAX$$QEAV342@@Z
namespace f4m_14262b860 {
namespace Ugc_CreationClubAuthorData_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Ugc_CreationClubAuthorData_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const Ugc_CreationClubAuthorData_ctor::Entitlement& value)
{
    return ::new (ptr) Ugc_CreationClubAuthorData_ctor::Entitlement(value);
}
}   // namespace f4m_14262b860

// @f4 0x14262b920
// ??$SetData@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcCreationResult@bnet@@@1@@Z
namespace f4m_14262b930 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner14262b930 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer14262b930 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner14262b930 inner;         // 0x18
};

void bnet_Callback_SetData(Outer14262b930* self, Inner14262b930* other)
{
    self->hasValue = true;

    Inner14262b930& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner14262b930* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_14262b930

// @f4 0x14262b970
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInf
namespace f4m_14262b980 {
namespace bnet {

class BaseTarget_14262b980 {};
class DerivedSource_14262b980 : public BaseTarget_14262b980 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262b980> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14262b980>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262b980*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262b980> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262b980>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262b980>(static_cast<bnet::BaseTarget_14262b980*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262b980

// @f4 0x14262b9a0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePt
namespace f4m_14262b9b0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14262b9b0

// @f4 0x14262bba0
// ??$str@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_14262bbb0 {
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
}   // namespace f4m_14262bbb0

// @f4 0x14262bbf0
// ??0?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14262bc00 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14262bc00

// @f4 0x14262bc10
// ??0?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14262bc20 {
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
bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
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
}   // namespace f4m_14262bc20

// @f4 0x14262bca0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VUgcCrea
namespace f4m_14262bcb0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14262bcb0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14262bcb0* self, size_t cap);
void std_vector_push_back(SmallVec_14262bcb0* self, const char* const* val);

struct SmallVec_14262bcb0 {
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

struct CbSlot_14262bcb0 {
    uint8_t unk00[0x18];
    ~CbSlot_14262bcb0();
};

struct CbBase_14262bcb0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262bcb0 Clone() const;
};

struct Member215d8_14262bcb0;
void impl_JsonBuilder_ctor(Member215d8_14262bcb0* self);
struct Member215d8_14262bcb0 {
    uint8_t unk00[0x1070];
    Member215d8_14262bcb0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14262bcb0();
};

struct HttpRequestBase_14262bcb0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14262bcb0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262bcb0 {
    virtual ~HttpRequestBase_14262bcb0();
    uint8_t unk08[0x1158];
    SmallVec_14262bcb0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262bcb0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262cc50 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcCreationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262bcb0 {
public:
    Member215d8_14262bcb0 m_215d8;
    CbSlot_14262bcb0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262bcb0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262bcb0& cb, bool a7)
    : HttpRequestBase_14262bcb0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262cc50*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14262bcb0

// @f4 0x14262bdb0
// ??0CreationClubAuthorData@Ugc@bnet@@QEAA@AEBV012@@Z
namespace f4m_14262bdc0 {
namespace bnet {
namespace _impl {

template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind
    {
        typedef StdAllocator<Other> other;
    };

    void deallocate(Char* storage, size_t count);
};

namespace _detail {

template <class Char, size_t Capacity, int StoragePolicy, int OverflowPolicy, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& source) : m_size(0)
    {
        m_inlineData[0] = 0;
        m_storage.clear();
        Append(source.Data(), source.m_size);
    }

    ~FixedString();

private:
    const Char* Data() const
    {
        if (m_storage.capacity() == 0)
            return m_inlineData;
        return m_storage.data();
    }

    void Append(const Char* text, size_t length);

    std::vector<Char, Allocator> m_storage;
    size_t m_size;
    Char m_inlineData[Capacity];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > MetadataString;

struct MetadataValue
{
    MetadataString first;
    MetadataString second;
    MetadataString third;
    uint32_t type;

    MetadataValue(const MetadataValue& source);
};

MetadataValue::MetadataValue(const MetadataValue& source)
    : first(source.first), second(source.second), third(source.third), type(source.type)
{
}
}   // namespace f4m_14262bdc0

// @f4 0x14262c890
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14262c8a0 {
struct Member_14262c8a0 {
    ~Member_14262c8a0();   // 0x14260c2a0
};

struct Base_14262c8a0 {
    virtual ~Base_14262c8a0();   // 0x14260c030
};

struct HttpRequest_14262c8a0 : public Base_14262c8a0 {
    char unk08[0x215d0];
    Member_14262c8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262c8a0();
};

// src: PDB 1.10.155
HttpRequest_14262c8a0::~HttpRequest_14262c8a0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262c8a0

// @f4 0x14262c8f0
// ??1?$Optional@VCreationClubAuthorData@Ugc@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_14262c900 {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void Ugc_CreationClubAuthorData_dtor(TargetObject* self);
}

void bnet_Optional_dtor(TargetObject* self) {
    if (self->flag_128 != 0) {
        Ugc_CreationClubAuthorData_dtor(self);
        self->flag_128 = 0;
    }
}
}   // namespace f4m_14262c900

// @f4 0x14262c920
// ??1?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_14262c930 {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void Ugc_CreationClubAuthorData_dtor(TargetObject* self);
}

void detail_Optional_dtor(TargetObject* self) {
    if (self->flag_128 != 0) {
        Ugc_CreationClubAuthorData_dtor(self);
        self->flag_128 = 0;
    }
}
}   // namespace f4m_14262c930

// @f4 0x14262c950
// ??1CreationClubAuthorData@Ugc@bnet@@QEAA@XZ
namespace f4m_14262c960 {
extern "C" void (*DAT_1465a34c0)(void* ptr);

struct FUN_14262c960_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
};

extern "C" void Ugc_CreationClubAuthorData_dtor(FUN_14262c960_Struct* self)
{
    void* ptr = reinterpret_cast<void*>(self->unkC0);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unkC0 = 0;
        self->unkC8 = 0;
        self->unkD0 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk60);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unk60 = 0;
        self->unk68 = 0;
        self->unk70 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk00);
    if (ptr != nullptr) {
        DAT_1465a34c0(ptr);
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}
}   // namespace f4m_14262c960

// @f4 0x14262c9d0
// ??1UgcCreationRequest@bnet@@UEAA@XZ
namespace f4m_14262c9e0 {
struct Member_14262c9e0 {
    ~Member_14262c9e0();   // 0x14260c2a0
};

struct Base_14262c9e0 {
    virtual ~Base_14262c9e0();   // 0x14260c030
};

struct HttpRequest_14262c9e0 : public Base_14262c9e0 {
    char unk08[0x215d0];
    Member_14262c9e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262c9e0();
};

// src: PDB 1.10.155
HttpRequest_14262c9e0::~HttpRequest_14262c9e0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262c9e0

// @f4 0x14262ca30
// ??1UgcCreationResult@bnet@@QEAA@XZ
namespace f4m_14262ca40 {
extern void(*DAT_1465a34c0)(void*);

struct Worker_14262ca40;
void Ugc_CreationClubAuthorData_dtor(Worker_14262ca40*);

struct Block_14262ca40 {
    void Release() {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct Worker_14262ca40 {
    void Stop() {
        if (active) {
            Ugc_CreationClubAuthorData_dtor(this);
            active = false;
        }
    }

    char body[0x128];
    bool active;
};

struct Owner_14262ca40 {
    char pad0[8];
    Block_14262ca40 block;
    char pad20[0x18];
    Worker_14262ca40 worker;
};

void bnet_UgcCreationResult_dtor(Owner_14262ca40* apOwner) {
    apOwner->worker.Stop();
    apOwner->block.Release();
}
}   // namespace f4m_14262ca40

// @f4 0x14262caa0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14262cab0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262cab0 {
    ~Member_14262cab0();   // 0x14260c2a0
};

struct Base_14262cab0 {
    virtual ~Base_14262cab0();   // 0x14260c030
};

struct HttpRequest_14262cab0 : public Base_14262cab0 {
    char unk08[0x215d0];
    Member_14262cab0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262cab0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262cab0(HttpRequest_14262cab0* p, unsigned int flags) {
    p->HttpRequest_14262cab0::~HttpRequest_14262cab0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262cab0

// @f4 0x14262cb20
// ??_GCreationClubAuthorData@Ugc@bnet@@QEAAPEAXI@Z
namespace f4m_14262cb30 {
void Ugc_CreationClubAuthorData_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14262cb20(void* apArg1, int apArg2)
{
    Ugc_CreationClubAuthorData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14262cb30

// @f4 0x14262cb50
// ??_GUgcCreationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14262cb60 {

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct HttpRequestLayout : HttpRequestBase {
    virtual ~HttpRequestLayout()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

void* FUN_14262cb50(HttpRequestLayout* self, unsigned int flags)
{
    self->HttpRequestLayout::~HttpRequestLayout();
    if (flags & 1)
        operator delete(self);
    return self;
}

}   // namespace f4m_14262cb60

// @f4 0x14262cff0
// ?DestroyData@?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@AEAAXXZ
namespace f4m_14262d000 {
// An object with a byte flag at +0x128.  src: reasoned name
struct Object {
    char unknown000[0x128];
    uint8_t flag;

    void detail_Optional_DestroyData();
};

void Ugc_CreationClubAuthorData_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::detail_Optional_DestroyData()
{
    Ugc_CreationClubAuthorData_dtor(this);
    flag = 0;
}
}   // namespace f4m_14262d000

// @f4 0x14262d010
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_14262d020 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_14262d020

// @f4 0x14262d030
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14262d040 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14262d040

// @f4 0x14262d050
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262d060 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262d060

// @f4 0x14262d060
// ?GetData@?$Optional@_N@detail@bnet@@QEBA_NXZ
namespace f4m_14262d070 {
struct Object_14262d070
{
    uint8_t value; // 0x00
};

// Returns the 8-bit field at offset 0x0.
uint32_t detail_Optional_GetData(const Object_14262d070* object)
{
    return object->value;
}
}   // namespace f4m_14262d070

// @f4 0x14262d070
// ?GetName@UgcLogT@bnet@@SAPEBDXZ
namespace f4m_14262d080 {
extern char DAT_143054290;

class BGSProcedureRangeExecState
{
public:
    const void* bnet_UgcLogT_GetName() const;
};

const void* BGSProcedureRangeExecState::bnet_UgcLogT_GetName() const
{
    return &DAT_143054290;
}
}   // namespace f4m_14262d080

// @f4 0x14262d080
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262d090 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262d090

// @f4 0x14262d090
// ?GetRefData@?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@AEAAAEAVCreationClubAuthorData@Ugc@3@XZ
namespace f4m_14262d0a0 {
void* detail_Optional_GetRefData(void* value)
{
    return value;
}
}   // namespace f4m_14262d0a0

// @f4 0x14262d0a0
// ?GetRefData@?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@AEBAAEBVCreationClubAuthorData@Ugc@3@XZ
namespace f4m_14262d0b0 {
void* detail_Optional_GetRefData_2(void* value)
{
    return value;
}
}   // namespace f4m_14262d0b0

// @f4 0x14262d0b0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14262d0c0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262d0c0

// @f4 0x14262d0c0
// ?HasData@?$Optional@VCreationClubAuthorData@Ugc@bnet@@@detail@bnet@@QEBA_NXZ
namespace f4m_14262d0d0 {
uint32_t detail_Optional_HasData(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x128);
}
}   // namespace f4m_14262d0d0

// @f4 0x14262d0d0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14262d0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_14262d0e0

// @f4 0x14262d0e0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14262d0f0 {
void detail_FixedString_Append_2(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append_2(apArg1);
}
}   // namespace f4m_14262d0f0

// @f4 0x14262d110
// ?SetError@?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14262d120 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262d120

// @f4 0x14262d120
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14262d130 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262d130

// @f4 0x14262d2c0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14262d2d0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262d2d0

// @f4 0x14262d2d0
// ?SetStatus@?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14262d2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m30);
}
}   // namespace f4m_14262d2e0

// @f4 0x14262d2e0
// ?StaticBuffer@?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl
namespace f4m_14262d2f0 {
struct FUN_14262d2f0_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct FUN_14262d2f0_Table
{
    FUN_14262d2f0_Entry* impl_FixedVector_StaticBuffer(uint64_t index);

    uint8_t      unk00[0x20];
    FUN_14262d2f0_Entry entries[1]; // 0x20
};

FUN_14262d2f0_Entry* FUN_14262d2f0_Table::impl_FixedVector_StaticBuffer(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_14262d2f0

// @f4 0x14262d2f0
// ?ToString@bnet@@YAPEBDW4Platform@1@@Z
namespace f4m_14262d300 {
void bnet_PlatformEnumToString();

void bnet_ToString(void)
{
    bnet_PlatformEnumToString();
    return;
}
}   // namespace f4m_14262d300

// @f4 0x14262d300
// ?append@?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14262d310 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_14262d310
