#include "f4_common.h"
#include <memory>
#include <new>
#include <atomic>

// @f4 0x142629160
// ??$Create@VUgcContent@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcContent@bnet@@@2@PEAVUgcContent@2@@Z
namespace f4m_142629170 {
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
}   // namespace f4m_142629170

// @f4 0x1426291a0
// ??$Delete@VUgcContent@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcContent@2@@Z
namespace f4m_1426291b0 {
extern void* DAT_1465a34c0;

void bnet_UgcContent_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcContent_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426291b0

// @f4 0x1426291d0
// ??$Deleter@VUgcContent@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcContent@2@@Z
namespace f4m_1426291e0 {
extern void* DAT_1465a34c0;

void bnet_UgcContent_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcContent_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426291e0

// @f4 0x142629200
// ??$New@VUgcContent@bnet@@@Memory@_impl@bnet@@SAPEAVUgcContent@2@XZ
namespace f4m_142629210 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_142629670 { public: _FUN_142629670(); };
_FUN_142629670* impl_Memory_New() { return new(impl_Memory_s_allocator(0xbfe0)) _FUN_142629670; }
}   // namespace f4m_142629210

// @f4 0x142629250
// ??$SetData@V?$UniquePtr@VUgcContent@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcContent@bnet@@@1@@Z
namespace f4m_142629260 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142629260 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142629260 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142629260 inner;         // 0x18
};

void bnet_Callback_SetData(Outer142629260* self, Inner142629260* other)
{
    self->hasValue = true;

    Inner142629260& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142629260* src = other;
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
}   // namespace f4m_142629260

// @f4 0x1426292a0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bn
namespace f4m_1426292b0 {
namespace bnet {

class BaseTarget_1426292b0 {};
class DerivedSource_1426292b0 : public BaseTarget_1426292b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426292b0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426292b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426292b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426292b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426292b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426292b0>(static_cast<bnet::BaseTarget_1426292b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426292b0

// @f4 0x1426292d0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Ca
namespace f4m_1426292e0 {
struct Request1426292e0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426292e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426292e0 {
    Request1426292e0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request1426292e0* Request1426292e0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_1426292e0

// @f4 0x1426293d0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VUgcContent@bne
namespace f4m_1426293e0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426293e0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426293e0* self, size_t cap);
void std_vector_push_back(SmallVec_1426293e0* self, const char* const* val);

struct SmallVec_1426293e0 {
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

struct CbSlot_1426293e0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426293e0();
};

struct CbBase_1426293e0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426293e0 Clone() const;
};

struct Member215d8_1426293e0;
void impl_JsonBuilder_ctor(Member215d8_1426293e0* self);
struct Member215d8_1426293e0 {
    uint8_t unk00[0x1070];
    Member215d8_1426293e0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426293e0();
};

struct HttpRequestBase_1426293e0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426293e0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426293e0 {
    virtual ~HttpRequestBase_1426293e0();
    uint8_t unk08[0x1158];
    SmallVec_1426293e0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426293e0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142629ce0 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcContent;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426293e0 {
public:
    Member215d8_1426293e0 m_215d8;
    CbSlot_1426293e0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426293e0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcContent>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426293e0& cb, bool a7)
    : HttpRequestBase_1426293e0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142629ce0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426293e0

// @f4 0x142629660
// ??0UgcContent@bnet@@QEAA@XZ
namespace f4m_142629670 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    const char* bnet_LanguageEnumToString(int idx);
    void detail_FixedString_Append(void* dst, const char* src) throw(...);
}

struct CharBlock
{
    void* ptr;
    void* cur;
    void* cap;

    CharBlock() : ptr(0), cur(0), cap(0) {}
    ~CharBlock();
};

template <int kPart>
struct BNetStr_142629670 {
    CharBlock block;
    uint64_t len;
    uint8_t flag;
    uint8_t pad[7];

    BNetStr_142629670() : len(0) {
        flag = 0;
        block.cur = block.ptr;
    }

    BNetStr_142629670(const char* s) : len(0) {
        flag = 0;
        block.cur = block.ptr;
        detail_FixedString_Append(this, s);
    }

    ~BNetStr_142629670();
};

template <int kBytes>
struct BNetVec4_142629670 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;

    BNetVec4_142629670() : f0(0), f8(0), f10(0), f18(0) {}
    ~BNetVec4_142629670();
};

struct BNetSub21D0_142629670 {
    int64_t f0;
    int32_t f8;
    uint32_t padC;
    uint64_t f10;
    BNetStr_142629670<1> s18;

    BNetSub21D0_142629670() : f0(-1), f8(-1), f10(0), s18() {}
};

struct BNetPayload_142629670 {
    BNetStr_142629670<2> s0;
    uint8_t pad28[8];
    BNetStr_142629670<3> s30;
    uint8_t pad58[0x78];
    BNetStr_142629670<4> sd0;
    uint8_t padf8[0x1f8];
    BNetStr_142629670<5> s2f0;
    uint8_t pad318[0x78];
    BNetStr_142629670<6> s390;
    uint8_t pad3b8[0x20];
    BNetStr_142629670<7> s3d8;
    uint8_t pad400[0x20];
    BNetVec4_142629670<1> v420;
    uint8_t pad440[0xf00];
    BNetVec4_142629670<2> v1340;
    uint8_t pad1360[0x300];
    BNetVec4_142629670<3> v1660;
    uint8_t pad1680[0xa00];
    BNetStr_142629670<8> s2080;
    uint8_t pada8[0x30];
    BNetVec4_142629670<4> v20d8;
    uint8_t pad20f8[0x30];
    BNetStr_142629670<9> s2128;
    uint8_t pad2150[0x20];
    BNetStr_142629670<10> s2170;
    uint8_t pad2198[0x38];
    BNetSub21D0_142629670 sub21d0;
    uint8_t pad2210[0xf8];
    BNetVec4_142629670<5> v2308;
    BNetStr_142629670<11> s2328;
    uint8_t pad2350[0x20];
    uint8_t b2370;
    uint8_t pad2371[3];
    uint32_t dw2374;
    uint32_t dw2378;
    uint8_t b237c;
    uint8_t pad237d[3];
    BNetVec4_142629670<6> v2380;
    uint8_t pad23a0[0x3160];
    BNetVec4_142629670<7> v5500;
    uint8_t pad5520[0x1180];
    BNetVec4_142629670<8> v66a0;
    uint8_t pad66c0[0x1fe0];
    BNetVec4_142629670<9> v86a0;
    uint8_t pad86c0[0x28];
    BNetVec4_142629670<10> v86e8;
    uint8_t pad8708[0x28];
    uint8_t b8730;
    uint8_t pad8731[3];
    int32_t dw8734;
    BNetVec4_142629670<11> v8738;
    uint8_t pad8758[0x3880];
    uint8_t bbfd8;
    uint8_t padbfd9[7];

    BNetPayload_142629670();
};

// Initializes a BNet payload structure with empty buffers, vectors, and default sentinel fields.
// src: reasoned name
BNetPayload_142629670::BNetPayload_142629670()
    : s0(), s30(), sd0(), s2f0(), s390(), s3d8(), v420(), v1340(), v1660(),
      s2080(bnet_LanguageEnumToString(2)), v20d8(), s2128(), s2170(), sub21d0(),
      v2308(), s2328(), b2370(0), dw2374(0), dw2378(0), b237c(1),
      v2380(), v5500(), v66a0(), v86a0(), v86e8(),
      b8730(0), dw8734(-1), v8738(), bbfd8(0)
{
}
}   // namespace f4m_142629670

// @f4 0x142629af0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142629b00 {
struct Member_142629b00 {
    ~Member_142629b00();   // 0x14260c2a0
};

struct Base_142629b00 {
    virtual ~Base_142629b00();   // 0x14260c030
};

struct HttpRequest_142629b00 : public Base_142629b00 {
    char unk08[0x215d0];
    Member_142629b00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142629b00();
};

// src: PDB 1.10.155
HttpRequest_142629b00::~HttpRequest_142629b00() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142629b00

// @f4 0x142629b50
// ??1UgcContentRequest@bnet@@UEAA@XZ
namespace f4m_142629b60 {
struct Member_142629b60 {
    ~Member_142629b60();   // 0x14260c2a0
};

struct Base_142629b60 {
    virtual ~Base_142629b60();   // 0x14260c030
};

struct HttpRequest_142629b60 : public Base_142629b60 {
    char unk08[0x215d0];
    Member_142629b60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142629b60();
};

// src: PDB 1.10.155
HttpRequest_142629b60::~HttpRequest_142629b60() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142629b60

// @f4 0x142629bd0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142629be0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142629be0 {
    ~Member_142629be0();   // 0x14260c2a0
};

struct Base_142629be0 {
    virtual ~Base_142629be0();   // 0x14260c030
};

struct HttpRequest_142629be0 : public Base_142629be0 {
    char unk08[0x215d0];
    Member_142629be0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142629be0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629be0(HttpRequest_142629be0* p, unsigned int flags) {
    p->HttpRequest_142629be0::~HttpRequest_142629be0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142629be0

// @f4 0x142629c50
// ??_GUgcContentRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142629c60 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142629c60 {
    ~Member_142629c60();   // 0x14260c2a0
};

struct Base_142629c60 {
    virtual ~Base_142629c60();   // 0x14260c030
};

struct HttpRequest_142629c60 : public Base_142629c60 {
    char unk08[0x215d0];
    Member_142629c60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142629c60() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629c60(HttpRequest_142629c60* p, unsigned int flags) {
    p->HttpRequest_142629c60::~HttpRequest_142629c60();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142629c60

// @f4 0x142629fb0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142629fc0 {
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
}   // namespace f4m_142629fc0

// @f4 0x142629fd0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142629fe0 {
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
}   // namespace f4m_142629fe0

// @f4 0x142629ff0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262a000 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262a000

// @f4 0x14262a000
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14262a010 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262a010

// @f4 0x14262a010
// ?GetQuery@UgcContentRequest@bnet@@CA?AV?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@PEBD@Z
namespace f4m_14262a020 {
extern const char* bnet_UgcContentRequest_ENDPOINT;
extern void (*DAT_1465a34c0)(void*);

// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
            DAT_1465a34c0(first);
    }
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    impl_FixedString_dtor(const char* text) : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
        detail_FixedString_Append_2(text);
    }
    ~impl_FixedString_dtor();

    // Appends text.
    void detail_FixedString_Append_2(const char* text);

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef impl_FixedString_dtor FixedString1024;

namespace bnet
{
class UgcContentRequest
{
private:
    static FixedString1024 GetQuery(const char* contentId);
};
}

// src: PDB 1.10.155 0x14262a020
FixedString1024 bnet::UgcContentRequest::GetQuery(const char* contentId)
{
    FixedString1024 query(bnet_UgcContentRequest_ENDPOINT);
    query.detail_FixedString_Append_2(contentId);
    return query;
}
}   // namespace f4m_14262a020

// @f4 0x14262a080
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14262a090 {
// Virtual slot 1 of bnet::UgcContentRequest / bnet::HttpRequest<...> (src: RTTI).
// Returns the request's response value stored at offset 0x22660.
struct UgcContentRequestData
{
    char reserved[0x22660];
    __int64 responseValue;
};

__int64 bnet_HttpRequest_GetSetupError(UgcContentRequestData* self)
{
    return self->responseValue;
}
}   // namespace f4m_14262a090

// @f4 0x14262a090
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14262a0a0 {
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
}   // namespace f4m_14262a0a0

// @f4 0x14262a0a0
// ?Reset@?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@IEAAXXZ
namespace f4m_14262a0b0 {
struct Cls_14262a0b0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void detail_FixedString_Reset(Cls_14262a0b0* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* v = self->unk00;
    self->unk08 = v;
}
}   // namespace f4m_14262a0b0

// @f4 0x14262a0c0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14262a0d0 {
void detail_FixedString_Append_3(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append_3(apArg1);
}
}   // namespace f4m_14262a0d0

// @f4 0x14262a0f0
// ?SetError@?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14262a100 {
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
}   // namespace f4m_14262a100

// @f4 0x14262a100
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14262a110 {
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
}   // namespace f4m_14262a110

// @f4 0x14262a2a0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14262a2b0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262a2b0

// @f4 0x14262a2b0
// ?SetStatus@?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14262a2c0 {
void* __cdecl bnet_HttpResponseInfo_op_assign(void* destination, const void* source);

struct HttpRequestHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardHttpRequestPayload(HttpRequestHolder* holder, const void* source)
{
    return bnet_HttpResponseInfo_op_assign(&holder->payload, source);
}
}   // namespace f4m_14262a2c0

// @f4 0x14262a2c0
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@2@XZ
namespace f4m_14262a2d0 {
__int64 bnet_UniquePtr_get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14262a2d0
