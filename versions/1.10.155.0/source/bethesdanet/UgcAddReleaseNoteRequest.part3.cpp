#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x14263e2f0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@KA?AV?$UniquePtr@VBaseCallba
namespace f4m_14263e300 {
namespace bnet {

class BaseTarget_14263e300 {};
class DerivedSource_14263e300 : public BaseTarget_14263e300 {};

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
bnet::UniquePtr<bnet::BaseTarget_14263e300> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14263e300>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14263e300*))
{
    bnet::UniquePtr<bnet::DerivedSource_14263e300> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14263e300>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14263e300>(static_cast<bnet::BaseTarget_14263e300*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14263e300

// @f4 0x14263e320
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@VUgcRelea
namespace f4m_14263e330 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_14263e330

// @f4 0x14263e380
// ??0?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@1
namespace f4m_14263e390 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14263e390;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14263e390* self, size_t cap);
void std_vector_push_back(SmallVec_14263e390* self, const char* const* val);

struct SmallVec_14263e390 {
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

struct CbSlot_14263e390 {
    uint8_t unk00[0x18];
    ~CbSlot_14263e390();
};

struct CbBase_14263e390 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14263e390 Clone() const;
};

struct Member215d8_14263e390;
void impl_JsonBuilder_ctor(Member215d8_14263e390* self);
struct Member215d8_14263e390 {
    uint8_t unk00[0x1070];
    Member215d8_14263e390() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14263e390();
};

struct HttpRequestBase_14263e390;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14263e390* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14263e390 {
    virtual ~HttpRequestBase_14263e390();
    uint8_t unk08[0x1158];
    SmallVec_14263e390 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14263e390(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14263eb00 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcReleaseNote;
template <class Cb>
class HttpRequest : public HttpRequestBase_14263e390 {
public:
    Member215d8_14263e390 m_215d8;
    CbSlot_14263e390 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263e390& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcReleaseNote, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263e390& cb, bool a7)
    : HttpRequestBase_14263e390(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14263eb00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14263e390

// @f4 0x14263e480
// ??0UgcAddReleaseNoteRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2W4Platform@1@AEBV?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14263e490 {
// bnet::UgcAddReleaseNoteRequest constructor: sets up the "add release note" UGC
// request and serialises content_id, note and platform into the JSON body.
// src: RTTI (vftable ??_7UgcAddReleaseNoteRequest@bnet@@6B@)

namespace bnet
{
    enum Platform
    {
        PLATFORM_UNKNOWN
    };

    const char* PlatformEnumToString(Platform platform);
}

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddFingerprint(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void bnet_BaseHttpRequest_AddUserToken(void* request, const void* session, bool authenticate);
void impl_JsonBuilder_ObjectBegin(void* json);
void impl_JsonBuilder_AddKeyValue(void* json, const char* name, const char* value);
void impl_JsonBuilder_ObjectEnd(void* json);

extern void* DAT_143057218[];              // the request object's vftable
extern const char DAT_143057008[];         // "/ugc-content/add-release-note"
extern const char DAT_1430501f8[];         // "application/json"
extern const char DAT_143052db8[];         // "content_id"
extern const char DAT_143057288[];         // "note"
extern const char DAT_1430567e8[];         // "platform"

class _FUN_14263e390
{
public:
    _FUN_14263e390(int method, void* callback, const char* path, int version,
                   void* platform, bool authenticate);
    ~_FUN_14263e390();

    void* m_vftable;                           // +0x0000
    unsigned char m_requestState[0x215D0];     // +0x0008
    unsigned char m_jsonWriter[0x1070];        // +0x215D8
    void* m_completionContext;                 // +0x22648
};

namespace bnet
{
    class UgcAddReleaseNoteRequest : public _FUN_14263e390
    {
    public:
        UgcAddReleaseNoteRequest(const void* session, void* callback, const char* contentId,
                                 const char* note, Platform platform, void* platformInterface);
    };
}

bnet::UgcAddReleaseNoteRequest::UgcAddReleaseNoteRequest(const void* session, void* callback,
                                                         const char* contentId, const char* note,
                                                         Platform platform, void* platformInterface)
    : _FUN_14263e390(6, callback, DAT_143057008, 2, platformInterface, false)
{
    m_vftable = DAT_143057218;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);
    bnet_BaseHttpRequest_AddUserToken(this, session, true);
    impl_JsonBuilder_ObjectBegin(m_jsonWriter);
    impl_JsonBuilder_AddKeyValue(m_jsonWriter, DAT_143052db8, contentId);
    impl_JsonBuilder_AddKeyValue(m_jsonWriter, DAT_143057288, note);
    impl_JsonBuilder_AddKeyValue(m_jsonWriter, DAT_1430567e8, bnet::PlatformEnumToString(platform));
    impl_JsonBuilder_ObjectEnd(m_jsonWriter);
}
}   // namespace f4m_14263e490

// @f4 0x14263e590
// ??1?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14263e5a0 {
struct Member_14263e5a0 {
    ~Member_14263e5a0();   // 0x14260c2a0
};

struct Base_14263e5a0 {
    virtual ~Base_14263e5a0();   // 0x14260c030
};

struct HttpRequest_14263e5a0 : public Base_14263e5a0 {
    char unk08[0x215d0];
    Member_14263e5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263e5a0();
};

// src: PDB 1.10.155
HttpRequest_14263e5a0::~HttpRequest_14263e5a0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e5a0

// @f4 0x14263e5f0
// ??1?$UniquePtr@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14263e600 {
// A resource pointer with the function that releases it.
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);  // 0x08

    void bnet_UniquePtr_dtor();
};

// Releases the resource, if a release function is set, and clears the pointer.
void OwnedResource::bnet_UniquePtr_dtor()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_14263e600

// @f4 0x14263e630
// ??1UgcAddReleaseNoteRequest@bnet@@UEAA@XZ
namespace f4m_14263e640 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Member_14263e5a0 {
    ~Member_14263e5a0();   // 0x14260c2a0
};

struct Base_14263e5a0 {
    virtual ~Base_14263e5a0();   // 0x14260c030
};

struct HttpRequest_14263e640 : public Base_14263e5a0 {
    char unk08[0x215d0];
    Member_14263e5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263e640();
};

// src: PDB 1.10.155
HttpRequest_14263e640::~HttpRequest_14263e640() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e640

// @f4 0x14263e690
// ??4?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14263e6a0 {
struct BnetBuffer_14263e6a0;
void detail_FixedString_Append(BnetBuffer_14263e6a0* self, const char* data, size_t size);
struct BnetBuffer_14263e6a0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e6a0& Assign(const BnetBuffer_14263e6a0& o);
};
BnetBuffer_14263e6a0& BnetBuffer_14263e6a0::Assign(const BnetBuffer_14263e6a0& o) { Clear(); size_t n = o.size; detail_FixedString_Append(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e6a0

// @f4 0x14263e6e0
// ??4?$FixedString@$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14263e6f0 {
struct BnetBuffer_14263e6f0;
void detail_FixedString_Append_2(BnetBuffer_14263e6f0* self, const char* data, size_t size);
struct BnetBuffer_14263e6f0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e6f0& Assign(const BnetBuffer_14263e6f0& o);
};
BnetBuffer_14263e6f0& BnetBuffer_14263e6f0::Assign(const BnetBuffer_14263e6f0& o) { Clear(); size_t n = o.size; detail_FixedString_Append_2(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e6f0

// @f4 0x14263e730
// ??4?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@AEBV012@@Z
namespace f4m_14263e740 {
struct BnetBuffer_14263e740;
void detail_FixedString_Append_3(BnetBuffer_14263e740* self, const char* data, size_t size);
struct BnetBuffer_14263e740 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e740& Assign(const BnetBuffer_14263e740& o);
};
BnetBuffer_14263e740& BnetBuffer_14263e740::Assign(const BnetBuffer_14263e740& o) { Clear(); size_t n = o.size; detail_FixedString_Append_3(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e740

// @f4 0x14263e780
// ??4?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14263e790 {
struct BnetBuffer_14263e790;
void detail_FixedString_Append(BnetBuffer_14263e790* self, const char* data, size_t size);
struct BnetBuffer_14263e790 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e790& Assign(const BnetBuffer_14263e790& o);
};
BnetBuffer_14263e790& BnetBuffer_14263e790::Assign(const BnetBuffer_14263e790& o) { Clear(); size_t n = o.size; detail_FixedString_Append(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e790

// @f4 0x14263e7d0
// ??4?$FixedString@D$0CAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14263e7e0 {
struct BnetBuffer_14263e7e0;
void detail_FixedString_Append_2(BnetBuffer_14263e7e0* self, const char* data, size_t size);
struct BnetBuffer_14263e7e0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e7e0& Assign(const BnetBuffer_14263e7e0& o);
};
BnetBuffer_14263e7e0& BnetBuffer_14263e7e0::Assign(const BnetBuffer_14263e7e0& o) { Clear(); size_t n = o.size; detail_FixedString_Append_2(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e7e0

// @f4 0x14263e820
// ??4?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_14263e830 {
struct BnetBuffer_14263e830;
void detail_FixedString_Append_3(BnetBuffer_14263e830* self, const char* data, size_t size);
struct BnetBuffer_14263e830 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14263e830& Assign(const BnetBuffer_14263e830& o);
};
BnetBuffer_14263e830& BnetBuffer_14263e830::Assign(const BnetBuffer_14263e830& o) { Clear(); size_t n = o.size; detail_FixedString_Append_3(this, o.Data(), n); return *this; }
}   // namespace f4m_14263e830

// @f4 0x14263e870
// ??4UgcReleaseNote@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_14263e880 {
// src: reasoned -- bnet::_impl::_detail::FixedString family, f4blk_142630000.
// The function is the memberwise copy assignment of a request object: three
// templated FixedStrings (capacity 10, 32, 512) interleaved with a dword each,
// followed by two DynFixedString_14263ebe0 members.

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
private:
    void Append(const CharT* str, unsigned __int64 len);

public:
    std::vector<CharT, Allocator> m_dynamicBuffer;   // +0x00
    unsigned __int64 m_length;                       // +0x18
    CharT m_buffer[N];                               // +0x20

    FixedString& operator=(const FixedString& other)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
        const unsigned __int64 len = other.m_length;
        const CharT* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
            ? other.m_dynamicBuffer._Myfirst
            : other.m_buffer;
        Append(str, len);
        return *this;
    }
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// +0x00 data, +0x08 alias, +0x10 end, +0x18 length, +0x20 inline buffer.
struct DynFixedString_14263ebe0 {
    char* m_pData;             // +0x00
    char* m_pAlias;            // +0x08
    char* m_pEnd;              // +0x10
    unsigned __int64 m_length; // +0x18
    char m_buffer[40];         // +0x20   (0x48 total)

    DynFixedString_14263ebe0& operator=(const DynFixedString_14263ebe0& other);
};

extern "C" void detail_FixedString_Append_3(DynFixedString_14263ebe0* self, const char* str, unsigned __int64 len);

DynFixedString_14263ebe0& DynFixedString_14263ebe0::operator=(const DynFixedString_14263ebe0& other)
{
    m_length = 0;
    m_buffer[0] = 0;
    m_pAlias = m_pData;
    const unsigned __int64 len = other.m_length;
    const char* str = (other.m_pEnd != other.m_pData) ? other.m_pData : other.m_buffer;
    detail_FixedString_Append_3(this, str, len);
    return *this;
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >  FS10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >  FS32;
typedef bnet::_impl::_detail::FixedString<char, 512, 1, 0, bnet::_impl::StdAllocator<char> > FS512;

struct Obj_14263e880 {
    FS10                     m_a;   // +0x000 .. +0x02f
    unsigned int             m_b;   // +0x030
    unsigned char            m_p0[4];// +0x034
    FS32                     m_c;   // +0x038 .. +0x077
    FS512                    m_d;   // +0x078 .. +0x297
    unsigned int             m_e;   // +0x298
    unsigned char            m_p1[4];// +0x29c
    DynFixedString_14263ebe0 m_f;   // +0x2a0 .. +0x2e7
    DynFixedString_14263ebe0 m_g;   // +0x2e8 .. +0x32f
};

// bnet_UgcReleaseNote_op_assign: memberwise copy assignment.
Obj_14263e880* bnet_UgcReleaseNote_op_assign(Obj_14263e880* dest, const Obj_14263e880* src)
{
    dest->m_a = src->m_a;
    dest->m_b = src->m_b;
    dest->m_c = src->m_c;
    dest->m_d = src->m_d;
    dest->m_e = src->m_e;
    dest->m_f = src->m_f;
    dest->m_g = src->m_g;
    return dest;
}
}   // namespace f4m_14263e880

// @f4 0x14263e9f0
// ??_G?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14263ea00 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263ea00 {
    ~Member_14263ea00();   // 0x14260c2a0
};

struct Base_14263ea00 {
    virtual ~Base_14263ea00();   // 0x14260c030
};

struct HttpRequest_14263ea00 : public Base_14263ea00 {
    char unk08[0x215d0];
    Member_14263ea00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263ea00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263ea00(HttpRequest_14263ea00* p, unsigned int flags) {
    p->HttpRequest_14263ea00::~HttpRequest_14263ea00();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263ea00

// @f4 0x14263ea70
// ??_GUgcAddReleaseNoteRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263ea80 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263ea80 {
    ~Member_14263ea80();   // 0x14260c2a0
};

struct Base_14263ea80 {
    virtual ~Base_14263ea80();   // 0x14260c030
};

struct HttpRequest_14263ea80 : public Base_14263ea80 {
    char unk08[0x215d0];
    Member_14263ea80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263ea80() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263ea80(HttpRequest_14263ea80* p, unsigned int flags) {
    p->HttpRequest_14263ea80::~HttpRequest_14263ea80();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263ea80

// @f4 0x14263ebd0
// ?Append@?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_14263ebe0 {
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
        return diff ? (diff - 1) : 32;
    }

    void detail_FixedString_Append_3(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[33];
};

void FixedString::detail_FixedString_Append_3(const char* src, size_t count) {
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
}   // namespace f4m_14263ebe0

// @f4 0x14263f310
// ?SetError@?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14263f320 {
uint64_t impl_UniquePtrFactory_StaticCast(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x348) = arg3;
    impl_UniquePtrFactory_StaticCast(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_14263f320

// @f4 0x14263f4c0
// ?SetSetupError@?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14263f4d0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14263f4d0

// @f4 0x14263f4d0
// ?SetStatus@?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14263f4e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x350];
    unsigned char m350; // +0x350
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m350);
}
}   // namespace f4m_14263f4e0

// @f4 0x14263f4e0
// ?capacity@?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_14263f4f0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr20(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x20;
}
}   // namespace f4m_14263f4f0

// @f4 0x14263f500
// ?get@?$UniquePtr@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@2@XZ
namespace f4m_14263f510 {
__int64 bnet_UniquePtr_get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14263f510

// @f4 0x14263f510
// ?length@?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_14263f520 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockF {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* detail_FixedString_length(OwnedBlockF* self)
{
    return self->unk18;
}
}   // namespace f4m_14263f520

// @f4 0x14263f520
// ?reset@?$UniquePtr@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14263f530 {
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
}   // namespace f4m_14263f530
