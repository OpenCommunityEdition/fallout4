#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>

// @f4 0x14264c6e0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@_NVHttpResponseInfo@bnet@@@2@@?$UniquePtr@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@KA?AV?$UniquePtr@VBaseCallback@bnet@@@1@$$QEAV01@P6AXPEAVBas
namespace f4m_14264c6f0 {
namespace bnet {

class BaseTarget_14264c6f0 {};
class DerivedSource_14264c6f0 : public BaseTarget_14264c6f0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264c6f0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14264c6f0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264c6f0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264c6f0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264c6f0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264c6f0>(static_cast<bnet::BaseTarget_14264c6f0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264c6f0

// @f4 0x14264c710
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@_NVHttpResponseInfo@bnet@@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@_NVHttpResponseInfo@bnet@
namespace f4m_14264c720 {
struct Request14264c720;
// The completion callback.
void impl_Memory_Deleter(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14264c720* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264c720 {
    Request14264c720* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter as its callback.
Request14264c720* Request14264c720::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter, context, 0);
    return this;
}
}   // namespace f4m_14264c720

// @f4 0x14264c740
// ??0?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@_N@Z
namespace f4m_14264c750 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142625850;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142625850* self, size_t cap);
void std_vector_push_back(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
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

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void impl_JsonBuilder_ctor(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14264cb30 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14264c750 {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bool, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14264cb30*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14264c750

// @f4 0x14264c940
// ??1?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14264c950 {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();

        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264c950

// @f4 0x14264c9a0
// ??1AcceptLegalDocumentsRequest@bnet@@UEAA@XZ
namespace f4m_14264c9b0 {
// src: solved twin 0x14264c950

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequestBase_FUN_14260c030();

        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();

        char data[0x1070];
    };

    template <typename T>
    class HttpRequest_14264c9b0 : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest_14264c9b0();

        Buffer_FUN_14260c2a0 buffer;     // +0x215d8
        void* callbackContext;           // +0x22648
        void (*callbackRelease)(void*);  // +0x22650
    };

    template <typename T>
    HttpRequest_14264c9b0<T>::~HttpRequest_14264c9b0()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest_14264c9b0<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264c9b0

// @f4 0x14264ca20
// ??_G?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14264ca30 {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char DAT_1430593a8[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void op_delete(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void impl_JsonBuilder_dtor(void* self);
}

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>> layout.  // src: PDB 1.10.155
struct HttpRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>>::`scalar deleting destructor'  // src: PDB 1.10.155
HttpRequest* FUN_14264ca20(HttpRequest* self, int flags)
{
    try {
        self->vftable = DAT_1430593a8;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        impl_JsonBuilder_dtor(&self->jsonBuilder);
        __nop();
        bnet_BaseHttpRequest_dtor(self);

        if ((flags & 1) != 0)
            op_delete(self);

        return self;
    } catch (...) {
        op_delete(self);
        throw;
    }
}
}   // namespace f4m_14264ca30

// @f4 0x14264caa0
// ??_GAcceptLegalDocumentsRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14264cab0 {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        void* FUN_14264caa0(uint32_t flags);

        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template <typename T>
    void* HttpRequest<T>::FUN_14264caa0(uint32_t flags)
    {
        this->HttpRequest<T>::~HttpRequest();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace f4m_14264cab0

// @f4 0x14264cc00
// ?ApplyResponse@AcceptLegalDocumentsRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14264cc10 {
struct HttpResp_14264ce70
{
    int responseKind; // inferred
    int httpStatus;
};

namespace bnet
{
    enum BNetError : uint64_t;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
    };

    class HttpResponseInfo;
    template<class T, class Info> class Callback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool hasData;
        T added;
        BNetError result;
    };

    // The owner carries both the callback and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        ~UniquePtr();
    };

    typedef UniquePtr<BaseCallback> CallbackOwner;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N]; // Inline elements used until the container grows.
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    struct JsonLevel
    {
        int kind;
        bool needsComma;
    };

    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
        // Slot 8 reads the error recorded by the request. Method names are inferred.
        virtual BNetError GetError();
        virtual void UnknownVirtual10();
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown) = 0;
        virtual CallbackOwner FinishWithError(BNetError result) = 0;
        virtual const char* UnknownVirtual28(int httpStatus, int platformStatus);
        virtual void UnknownVirtual30(const char* pMessage);

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0; // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170; // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198; // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8; // meaning unknown
        const void* context;
        bool uiUnknown215C8; // meaning unknown
        bool uiUnknown215C9; // meaning unknown
        int64_t deadline;
    };

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        virtual CallbackOwner FinishWithError(BNetError result);
        FixedStorage<char, 4096> json;
        FixedStorage<JsonLevel, 6> levels;
        UniquePtr<C> callbackOwner;
    };

    class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown);
    };

    // The request class whose response handler reads "accepted" (vtable slot 3; class name unknown).
    class AcceptRequest_14264cc10 : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        CallbackOwner bnet_AcceptLegalDocumentsRequest_ApplyResponse(HttpResp_14264ce70& response, void* pUnknown);
    };
}

// Placeholder class from the symbol map; its handler works on the request object itself.
struct ReqHandler_14264ce70
{
    void OnHttpError(HttpResp_14264ce70* pResponse);
};
int bnet_HttpResponse_GetCode(HttpResp_14264ce70* pResponse);
bnet::BNetError bnet_StatusCodeToUslError(int httpStatus, int platformStatus);
bool bnet_HttpResponse_HasError(HttpResp_14264ce70* pResponse);
void* bnet_HttpResponse_GetData(HttpResp_14264ce70* pResponse);
int bnet_ElementNode_GetBool(void* pJson, const char* pKey, bool* pValue);

bnet::CallbackOwner impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::Callback<bool, bnet::HttpResponseInfo> >& owner);

// src: reasoned - twin of bnet::VerifyFingerprintRequest slot 3 (0x14265d1e0), reads the "accepted" flag; class name unknown.
bnet::CallbackOwner bnet::AcceptRequest_14264cc10::bnet_AcceptLegalDocumentsRequest_ApplyResponse(HttpResp_14264ce70& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler_14264ce70*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(&response));
    if (bnet_HttpResponse_HasError(&response))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        return FinishWithError(result);
    }

    bool accepted = false;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "accepted", &accepted))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"accepted\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = accepted;
    return impl_UniquePtrFactory_StaticCast(callbackOwner);
}
}   // namespace f4m_14264cc10

// @f4 0x14264cd10
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_14264cd20 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo();

void* bnet_HttpRequest_GetAdditionalInfo(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return bnet_BaseHttpRequest_GetAdditionalInfo();
}
}   // namespace f4m_14264cd20

// @f4 0x14264cd30
// ?GetAdditionalInfo@AcceptLegalDocumentsRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_14264cd40 {
struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char DAT_1430594c8[];
extern const char DAT_143059500[];
extern const char *bnet_BaseHttpRequest_GetAdditionalInfo(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return DAT_1430594c8;
  case 401:
    return DAT_143059500;
  default:
    return 0;
  }
}

const char *bnet_AcceptLegalDocumentsRequest_GetAdditionalInfo(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return bnet_BaseHttpRequest_GetAdditionalInfo(self, statusCode, errorCode);
}
}   // namespace f4m_14264cd40

// @f4 0x14264cd70
// ?GetBody@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_14264cd80 {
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
}   // namespace f4m_14264cd80

// @f4 0x14264cd90
// ?GetBodySize@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14264cda0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14264cda0

// @f4 0x14264cda0
// ?GetOperationId@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_14264cdb0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14264cdb0

// @f4 0x14264cdb0
// ?GetSetupError@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_14264cdc0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14264cdc0

// @f4 0x14264cdc0
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_14264cdd0 {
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
}   // namespace f4m_14264cdd0

// @f4 0x14264cdd0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14264cde0 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void detail_FixedString_Append(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    detail_FixedString_Append(sub);
}
}   // namespace f4m_14264cde0

// @f4 0x14264ce00
// ?SetError@?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_14264ce10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14264ce10

// @f4 0x14264ce10
// ?SetError@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14264ce20 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14264ce20

// @f4 0x14264cfb0
// ?SetSetupError@?$HttpRequest@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14264cfc0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14264cfc0

// @f4 0x14264cfc0
// ?SetStatus@?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14264cfd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m20);
}
}   // namespace f4m_14264cfd0

// @f4 0x14264cfd0
// ?get@?$UniquePtr@V?$Callback@_NVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEBAPEAV?$Callback@_NVHttpResponseInfo@bnet@@@2@XZ
namespace f4m_14264cfe0 {
struct Object_14264cfe0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_14264cfe0* object)
{
    return object->value;
}
}   // namespace f4m_14264cfe0
