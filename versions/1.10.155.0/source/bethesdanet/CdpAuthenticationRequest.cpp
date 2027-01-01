#include "f4_common.h"
#include <new>
#include <xmemory>
#include <memory>
#include <vector>
#include <type_traits>
#include <intrin.h>

// @f4 0x1426dbd30
// ??$CopyTo@V?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426dbd40 {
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
}   // namespace f4m_1426dbd40

// @f4 0x1426dbde0
// ??$Create@VCdpAuthenticationResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VCdpAuthenticationResult@bnet@@@2@PEAVCdpAuthenticationResult@2@@Z
namespace f4m_1426dbdf0 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void impl_Memory_Deleter(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_1426dbdf0(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, impl_Memory_Deleter);
}
}   // namespace f4m_1426dbdf0

// @f4 0x1426dbe20
// ??$Delete@VCdpAuthenticationResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpAuthenticationResult@2@@Z
namespace f4m_1426dbe30 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void impl_Memory_Delete(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426dbe30

// @f4 0x1426dbe60
// ??$Deleter@VCdpAuthenticationResult@bnet@@@Memory@_impl@bnet@@SAXPEAVCdpAuthenticationResult@2@@Z
namespace f4m_1426dbe70 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void impl_Memory_Deleter(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426dbe70

// @f4 0x1426dbea0
// ??$New@VCdpAuthenticationResult@bnet@@VCdpAccessToken@2@@Memory@_impl@bnet@@SAPEAVCdpAuthenticationResult@2@$$QEAVCdpAccessToken@2@@Z
namespace f4m_1426dbeb0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct FixedString_1426dc1d0 { FixedString_1426dc1d0(FixedString_1426dc1d0&&); };
struct StringOwner { FixedString_1426dc1d0 value; StringOwner(StringOwner&& other):value(static_cast<FixedString_1426dc1d0&&>(other.value)){} };
StringOwner* impl_Memory_New(StringOwner&& parameter) { return new(impl_Memory_s_allocator(0x728)) StringOwner(static_cast<StringOwner&&>(parameter)); }
}   // namespace f4m_1426dbeb0

// @f4 0x1426dbf00
// ??$SetData@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VCdpAuthenticationResult@
namespace f4m_1426dbf10 {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void bnet_Callback_SetData(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace f4m_1426dbf10

// @f4 0x1426dbf50
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHtt
namespace f4m_1426dbf60 {
namespace bnet {

class BaseTarget_1426dbf60 {};
class DerivedSource_1426dbf60 : public BaseTarget_1426dbf60 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426dbf60> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426dbf60>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426dbf60*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426dbf60> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426dbf60>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426dbf60>(static_cast<bnet::BaseTarget_1426dbf60*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426dbf60

// @f4 0x1426dbf80
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Un
namespace f4m_1426dbf90 {
struct Request1426dbf90;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426dbf90* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426dbf90 {
    Request1426dbf90* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request1426dbf90* Request1426dbf90::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_1426dbf90

// @f4 0x1426dc150
// ??$str@V?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426dc160 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1800, 1, 1, StdAllocator<char>>, named after its destructor.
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
    char local[1800];
};
typedef impl_FixedString_dtor FixedString1800;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo(FixedString1800& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426dc160
template <>
FixedString1800 bnet::JsonSubString::str<FixedString1800>() const
{
    FixedString1800 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_1426dc160

// @f4 0x1426dc1a0
// ??0?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426dc1b0 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426dc1b0

// @f4 0x1426dc1c0
// ??0?$FixedString@D$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426dc1d0 {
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

void detail_FixedString_Append(void* self, const char* s, size_t n);

struct FixedString_1426dc1d0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426dc1d0(FixedString_1426dc1d0&& other);
};

FixedString_1426dc1d0::FixedString_1426dc1d0(FixedString_1426dc1d0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426dc1d0

// @f4 0x1426dc250
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VC
namespace f4m_1426dc260 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426dc260;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426dc260* self, size_t cap);
void std_vector_push_back(SmallVec_1426dc260* self, const char* const* val);

struct SmallVec_1426dc260 {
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

struct CbSlot_1426dc260 {
    uint8_t unk00[0x18];
    ~CbSlot_1426dc260();
};

struct CbBase_1426dc260 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426dc260 Clone() const;
};

struct Member215d8_1426dc260;
void impl_JsonBuilder_ctor(Member215d8_1426dc260* self);
struct Member215d8_1426dc260 {
    uint8_t unk00[0x1070];
    Member215d8_1426dc260() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426dc260();
};

struct HttpRequestBase_1426dc260;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426dc260* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426dc260 {
    virtual ~HttpRequestBase_1426dc260();
    uint8_t unk08[0x1158];
    SmallVec_1426dc260 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426dc260(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426dc6f0 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpAuthenticationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426dc260 {
public:
    Member215d8_1426dc260 m_215d8;
    CbSlot_1426dc260 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dc260& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpAuthenticationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dc260& cb, bool a7)
    : HttpRequestBase_1426dc260(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426dc6f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426dc260

// @f4 0x1426dc360
// ??0CdpAccessToken@bnet@@AEAA@$$QEAV?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426dc370 {
void detail_FixedString_ctor(void* apThis);

void* bnet_CdpAccessToken_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426dc370

// @f4 0x1426dc380
// ??0CdpAccessToken@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426dc390 {
void detail_FixedString_ctor(void* apThis);

void* bnet_CdpAccessToken_ctor_2(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426dc390

// @f4 0x1426dc3a0
// ??0CdpAuthenticationRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDW4Platform@1@AEBV?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426dc3b0 {
struct CbBase_1426dc260;
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
    void impl_JsonBuilder_ObjectEnd();
};
extern const char* bnet_CdpAuthenticationRequest_ENDPOINT;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class CdpAuthenticationResult;
typedef UniquePtr<CdpAuthenticationResult> CdpAuthenticationResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426dc260&, bool);
    virtual ~HttpRequest();

};
typedef HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > CdpAuthenticationResultRequestBase;
class CdpAuthenticationRequest : public CdpAuthenticationResultRequestBase {
public:
    CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase_1426dc260& callback);
private:
    unsigned char storage[0x215d8 - sizeof(CdpAuthenticationResultRequestBase)];
    RequestBodyWriter writer;
    void bnet_CdpUtil_AddCommonHeaders(const void* service, unsigned mode);
};

// src: bnet::CdpAuthenticationRequest RTTI and the bound HTTP base constructor.
CdpAuthenticationRequest::CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase_1426dc260& callback)
    : CdpAuthenticationResultRequestBase(5, service, bnet_CdpAuthenticationRequest_ENDPOINT, 1, callback, false)
{
    bnet_CdpUtil_AddCommonHeaders(service, mode);
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_AddKeyValue("access_token", token);
    writer.impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace f4m_1426dc3b0

// @f4 0x1426dc460
// ??0CdpAuthenticationResult@bnet@@QEAA@$$QEAVCdpAccessToken@1@@Z
namespace f4m_1426dc470 {
void detail_FixedString_ctor(void* apThis);

void* bnet_CdpAuthenticationResult_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1426dc470

// @f4 0x1426dc480
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426dc490 {
struct Member_1426dc490 {
    ~Member_1426dc490();   // 0x14260c2a0
};

struct Base_1426dc490 {
    virtual ~Base_1426dc490();   // 0x14260c030
};

struct HttpRequest_1426dc490 : public Base_1426dc490 {
    char unk08[0x215d0];
    Member_1426dc490 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dc490();
};

// src: PDB 1.10.155
HttpRequest_1426dc490::~HttpRequest_1426dc490() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dc490

// @f4 0x1426dc4e0
// ??1CdpAuthenticationRequest@bnet@@UEAA@XZ
namespace f4m_1426dc4f0 {
struct Member_1426dc4f0 {
    ~Member_1426dc4f0();   // 0x14260c2a0
};

struct Base_1426dc4f0 {
    virtual ~Base_1426dc4f0();   // 0x14260c030
};

struct HttpRequest_1426dc4f0 : public Base_1426dc4f0 {
    char unk08[0x215d0];
    Member_1426dc4f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dc4f0();
};

// src: PDB 1.10.155
HttpRequest_1426dc4f0::~HttpRequest_1426dc4f0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dc4f0

// @f4 0x1426dc540
// ??1CdpAuthenticationResult@bnet@@QEAA@XZ
namespace f4m_1426dc550 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void bnet_CdpAuthenticationResult_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426dc550

// @f4 0x1426dc590
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426dc5a0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426dc5a0 {
    ~Member_1426dc5a0();   // 0x14260c2a0
};

struct Base_1426dc5a0 {
    virtual ~Base_1426dc5a0();   // 0x14260c030
};

struct HttpRequest_1426dc5a0 : public Base_1426dc5a0 {
    char unk08[0x215d0];
    Member_1426dc5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dc5a0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dc5a0(HttpRequest_1426dc5a0* p, unsigned int flags) {
    p->HttpRequest_1426dc5a0::~HttpRequest_1426dc5a0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426dc5a0

// @f4 0x1426dc610
// ??_GCdpAuthenticationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426dc620 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426dc620 {
    ~Member_1426dc620();   // 0x14260c2a0
};

struct Base_1426dc620 {
    virtual ~Base_1426dc620();   // 0x14260c030
};

struct HttpRequest_1426dc620 : public Base_1426dc620 {
    char unk08[0x215d0];
    Member_1426dc620 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426dc620() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dc620(HttpRequest_1426dc620* p, unsigned int flags) {
    p->HttpRequest_1426dc620::~HttpRequest_1426dc620();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426dc620

// @f4 0x1426dc690
// ??_GCdpAuthenticationResult@bnet@@QEAAPEAXI@Z
namespace f4m_1426dc6a0 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_1426dc690(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1426dc6a0

// @f4 0x1426dc9b0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426dc9c0 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* GetData();
};

void* DataContainer::GetData()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_1426dc9c0

// @f4 0x1426dc9d0
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426dc9e0 {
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
}   // namespace f4m_1426dc9e0

// @f4 0x1426dc9f0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426dca00 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426dca00

// @f4 0x1426dca00
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426dca10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426dca10

// @f4 0x1426dca10
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426dca20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426dca20

// @f4 0x1426dca20
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426dca30 {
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
}   // namespace f4m_1426dca30

// @f4 0x1426dca30
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426dca40 {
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
}   // namespace f4m_1426dca40

// @f4 0x1426dca60
// ?SetError@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426dca70 {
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
}   // namespace f4m_1426dca70

// @f4 0x1426dca70
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426dca80 {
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
}   // namespace f4m_1426dca80

// @f4 0x1426dcc10
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426dcc20 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426dcc20

// @f4 0x1426dcc20
// ?SetStatus@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426dcc30 {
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
}   // namespace f4m_1426dcc30

// @f4 0x1426dcc30
// ?append@?$FixedString@D$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426dcc40 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426dcc40
