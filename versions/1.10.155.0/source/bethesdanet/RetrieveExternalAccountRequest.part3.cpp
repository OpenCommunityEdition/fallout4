#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>

// @f4 0x1426c6880
// ??$Create@VExternalAccountInfo@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VExternalAccountInfo@bnet@@@2@PEAVExternalAccountInfo@2@@Z
namespace f4m_1426c6890 {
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
}   // namespace f4m_1426c6890

// @f4 0x1426c68c0
// ??$Delete@VExternalAccountInfo@bnet@@@Memory@_impl@bnet@@SAXPEAVExternalAccountInfo@2@@Z
namespace f4m_1426c68d0 {
extern void* DAT_1465a34c0;

void bnet_ExternalAccountInfo_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_ExternalAccountInfo_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c68d0

// @f4 0x1426c68f0
// ??$Deleter@VExternalAccountInfo@bnet@@@Memory@_impl@bnet@@SAXPEAVExternalAccountInfo@2@@Z
namespace f4m_1426c6900 {
extern void* DAT_1465a34c0;

void bnet_ExternalAccountInfo_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_ExternalAccountInfo_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c6900

// @f4 0x1426c6920
// ??$New@VExternalAccountInfo@bnet@@@Memory@_impl@bnet@@SAPEAVExternalAccountInfo@2@XZ
namespace f4m_1426c6930 {
extern void* (*impl_Memory_s_allocator)(int);

void bnet_ExternalAccountInfo_ctor(void*);

void impl_Memory_New()
{
    void* result = impl_Memory_s_allocator(264);
    if (result != 0) {
        bnet_ExternalAccountInfo_ctor(result);
    }
}
}   // namespace f4m_1426c6930

// @f4 0x1426c6960
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpRespons
namespace f4m_1426c6970 {
namespace bnet {

class BaseTarget_1426c6970 {};
class DerivedSource_1426c6970 : public BaseTarget_1426c6970 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426c6970> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426c6970>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c6970*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c6970> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c6970>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c6970>(static_cast<bnet::BaseTarget_1426c6970*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c6970

// @f4 0x1426c6990
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Unique
namespace f4m_1426c69a0 {
struct Request1426c69a0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426c69a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426c69a0 {
    Request1426c69a0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request1426c69a0* Request1426c69a0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_1426c69a0

// @f4 0x1426c69c0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VExter
namespace f4m_1426c69d0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426c69d0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426c69d0* self, size_t cap);
void std_vector_push_back(SmallVec_1426c69d0* self, const char* const* val);

struct SmallVec_1426c69d0 {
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

struct CbSlot_1426c69d0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c69d0();
};

struct CbBase_1426c69d0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c69d0 Clone() const;
};

struct Member215d8_1426c69d0;
void impl_JsonBuilder_ctor(Member215d8_1426c69d0* self);
struct Member215d8_1426c69d0 {
    uint8_t unk00[0x1070];
    Member215d8_1426c69d0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426c69d0();
};

struct HttpRequestBase_1426c69d0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426c69d0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c69d0 {
    virtual ~HttpRequestBase_1426c69d0();
    uint8_t unk08[0x1158];
    SmallVec_1426c69d0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c69d0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c6ee0 { void AddUserAgentHeader(const void* globalInfo); };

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
class ExternalAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c69d0 {
public:
    Member215d8_1426c69d0 m_215d8;
    CbSlot_1426c69d0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c69d0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::ExternalAccountInfo>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c69d0& cb, bool a7)
    : HttpRequestBase_1426c69d0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c6ee0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426c69d0

// @f4 0x1426c6b90
// ??0RetrieveExternalAccountRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBUExternalAuthInfo@1@AEBV?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c6ba0 {
// src: RTTI (??_7RetrieveExternalAccountRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<ExternalAccountInfo>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/retrieve_external_account" path to the HttpRequest
// base (request kind 1), sets the JSON content type, then writes the request body.

struct CbBase_1426c69d0;

namespace bnet
{
    class ExternalAccountInfo;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddContentType(BaseHttpRequest* apThis, const char* apContentType);
    void bnet_BaseHttpRequest_AddPlatform(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase_1426c69d0& akCallback, bool abFlag);
    };

    class RetrieveExternalAccountRequest : public HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >
    {
    public:
        RetrieveExternalAccountRequest(const void* apSession, const void* apAccount, const CbBase_1426c69d0& akCallback);
        virtual ~RetrieveExternalAccountRequest();
    };

    void bnet_RetrieveExternalAccountRequest_DoBody(RetrieveExternalAccountRequest* apThis, const void* apAccount);

    RetrieveExternalAccountRequest::RetrieveExternalAccountRequest(const void* apSession, const void* apAccount,
        const CbBase_1426c69d0& akCallback) :
        HttpRequest<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> >(1, apSession, "/accounts/retrieve_external_account", 1, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddContentType(this, "application/json");
        bnet_BaseHttpRequest_AddPlatform(this);
        bnet_RetrieveExternalAccountRequest_DoBody(this, apAccount);
    }
}
}   // namespace f4m_1426c6ba0

// @f4 0x1426c6c20
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426c6c30 {
struct Member_1426c6c30 {
    ~Member_1426c6c30();   // 0x14260c2a0
};

struct Base_1426c6c30 {
    virtual ~Base_1426c6c30();   // 0x14260c030
};

struct HttpRequest_1426c6c30 : public Base_1426c6c30 {
    char unk08[0x215d0];
    Member_1426c6c30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c6c30();
};

// src: PDB 1.10.155
HttpRequest_1426c6c30::~HttpRequest_1426c6c30() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c6c30

// @f4 0x1426c6c80
// ??1ExternalAccountInfo@bnet@@QEAA@XZ
namespace f4m_1426c6c90 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426c6c90 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x28];
    void* unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58[0x28];
    void* unk80;
    void* unk88;
    void* unk90;
    uint8_t unk98[0x28];
    void* unk_c0;
    void* unk_c8;
    void* unk_d0;
    uint8_t unk_d8[0x2c];
    uint8_t unk104;
};

extern "C" void bnet_ExternalAccountInfo_dtor(Cls_1426c6c90* self)
{
    if (self->unk104 != 0) {
        self->unk104 = 0;
    }
    if (self->unk_c0 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk_c0);
        self->unk_c0 = nullptr;
        self->unk_c8 = nullptr;
        self->unk_d0 = nullptr;
    }
    if (self->unk80 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk80);
        self->unk80 = nullptr;
        self->unk88 = nullptr;
        self->unk90 = nullptr;
    }
    if (self->unk40 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk40);
        self->unk40 = nullptr;
        self->unk48 = nullptr;
        self->unk50 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1426c6c90

// @f4 0x1426c6d30
// ??1RetrieveExternalAccountRequest@bnet@@UEAA@XZ
namespace f4m_1426c6d40 {
struct Member_1426c6d40 {
    ~Member_1426c6d40();   // 0x14260c2a0
};

struct Base_1426c6d40 {
    virtual ~Base_1426c6d40();   // 0x14260c030
};

struct HttpRequest_1426c6d40 : public Base_1426c6d40 {
    char unk08[0x215d0];
    Member_1426c6d40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c6d40();
};

// src: PDB 1.10.155
HttpRequest_1426c6d40::~HttpRequest_1426c6d40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c6d40

// @f4 0x1426c6da0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426c6db0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c6db0 {
    ~Member_1426c6db0();   // 0x14260c2a0
};

struct Base_1426c6db0 {
    virtual ~Base_1426c6db0();   // 0x14260c030
};

struct HttpRequest_1426c6db0 : public Base_1426c6db0 {
    char unk08[0x215d0];
    Member_1426c6db0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c6db0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c6db0(HttpRequest_1426c6db0* p, unsigned int flags) {
    p->HttpRequest_1426c6db0::~HttpRequest_1426c6db0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c6db0

// @f4 0x1426c6e20
// ??_GExternalAccountInfo@bnet@@QEAAPEAXI@Z
namespace f4m_1426c6e30 {
void bnet_ExternalAccountInfo_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426c6e20(void* apArg1, int apArg2)
{
    bnet_ExternalAccountInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426c6e30

// @f4 0x1426c6e50
// ??_GRetrieveExternalAccountRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c6e60 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c6e60 {
    ~Member_1426c6e60();   // 0x14260c2a0
};

struct Base_1426c6e60 {
    virtual ~Base_1426c6e60();   // 0x14260c030
};

struct HttpRequest_1426c6e60 : public Base_1426c6e60 {
    char unk08[0x215d0];
    Member_1426c6e60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c6e60() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c6e60(HttpRequest_1426c6e60* p, unsigned int flags) {
    p->HttpRequest_1426c6e60::~HttpRequest_1426c6e60();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c6e60

// @f4 0x1426c71c0
// ?DoBody@RetrieveExternalAccountRequest@bnet@@AEAAXAEBUExternalAuthInfo@2@@Z
namespace f4m_1426c71d0 {
extern const char DAT_142c4bb83[];
extern const char DAT_14305c60c[];
extern const char DAT_14305c608[];

void impl_JsonBuilder_ObjectBegin(void* writer);
void impl_JsonBuilder_AddKeyValue(void* writer, const char* key, const char* value);
void impl_JsonBuilder_ObjectBegin_2(void* writer, const char* key);
void impl_JsonBuilder_ObjectEnd(void* writer);

struct Payload_1426c71d0
{
    uint8_t unk00[0x8];
    int scheme;          
    uint8_t unk0c[0x4];
    const char* tokenPtr;   
    uint8_t unk18[0x8];
    const char* tokenEnd;   
    uint8_t unk28[0x8];
    char tokenInline[0x10]; 
};

void bnet_RetrieveExternalAccountRequest_DoBody(uint8_t* base, Payload_1426c71d0* payload)
{
    uint8_t* writer = base + 0x215d8;
    impl_JsonBuilder_ObjectBegin(writer);

    const char* schemeName;
    switch (payload->scheme)
    {
    case 0: schemeName = DAT_14305c608; break;
    case 1: schemeName = DAT_14305c60c; break;
    case 2: schemeName = "steam"; break;
    case 3: schemeName = "google"; break;
    default: schemeName = DAT_142c4bb83; break;
    }
    impl_JsonBuilder_AddKeyValue(writer, "scheme", schemeName);

    impl_JsonBuilder_ObjectBegin_2(writer, "payload");

    const char* token = payload->tokenPtr;
    if (payload->tokenEnd == token)
        token = payload->tokenInline;
    impl_JsonBuilder_AddKeyValue(writer, "token", token);

    impl_JsonBuilder_ObjectEnd(writer);
    impl_JsonBuilder_ObjectEnd(writer);
}
}   // namespace f4m_1426c71d0

// @f4 0x1426c7270
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c7280 {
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
}   // namespace f4m_1426c7280

// @f4 0x1426c7290
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426c72a0 {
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
}   // namespace f4m_1426c72a0

// @f4 0x1426c72b0
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c72c0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c72c0

// @f4 0x1426c72c0
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c72d0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c72d0

// @f4 0x1426c72d0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426c72e0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c72e0

// @f4 0x1426c72e0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426c72f0 {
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
}   // namespace f4m_1426c72f0

// @f4 0x1426c72f0
// ?OnBodyDone@RetrieveExternalAccountRequest@bnet@@AEAAXXZ
namespace f4m_1426c7300 {
// Does nothing (an empty override or callback).
void bnet_RetrieveExternalAccountRequest_OnBodyDone()
{
}
}   // namespace f4m_1426c7300

// @f4 0x1426c7300
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426c7310 {
void detail_FixedString_Append(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append(apArg1);
}
}   // namespace f4m_1426c7310

// @f4 0x1426c7330
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426c7340 {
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
}   // namespace f4m_1426c7340

// @f4 0x1426c7360
// ?SetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAX_K@Z
namespace f4m_1426c7370 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void bnet_HttpRequest_SetOperationId(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c7370

// @f4 0x1426c74c0
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426c74d0 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void bnet_HttpRequest_SetSetupError(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426c74d0

// @f4 0x1426c74d0
// ?SetStatus@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426c74e0 {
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
}   // namespace f4m_1426c74e0
